// ---------------------------------------------------------------------------------------------------------------
// Levres synchronisees par le moteur du jeu (issue #1, notes de heavy-chassis, GTA VI 1.0.2.1)
// ---------------------------------------------------------------------------------------------------------------
// Le mod utilise la voie de PLAY_FACIAL_ANIM avec son propre clip, sans demarrer de voix
// du jeu ni modifier les appels du moteur. Activation limitee au code verifie de 1.0.2.1.
//
// L'animation est faite de vraies poses du jeu : au premier lancement, le mod lit quelques dizaines d'animations de
// repliques dans audio.rpf (le fichier du joueur, rien n'est livre avec le mod), garde leurs images (30 par seconde)
// et les classe par ouverture de la bouche. Pour chaque image de la voix IA, il prend la pose dont l'ouverture suit
// le volume de la voix, en continuant une vraie sequence quand elle colle.
//
// Format (decodeur repris de SixNG, GPL-3.0, crates/sixng-core/src/anim.rs) : une page systeme, pointeurs
// 0x5xxxxxxx ; animation a +0x2e30 d'un modele : images u16 +0x24, (images-1)|15 u16 +0x26, duree f32 +0x28, taille
// du bloc u32 +0x48, blocs +0x50, pistes +0x60 ; clip : fin f32 +0x94. Le bloc : en-tete 0x20, descripteurs par
// classe (2 = constante, 4 = quantifiee par image), donnees des images, puis le nombre d'emplacements par classe et
// leurs indices.
namespace lips {

constexpr uint32_t kBlockMap = 0x4EFC8C0, kRelocPush = 0x50F7620, kDictInit = 0x23C460, kRelocPop = 0x50F7570;
constexpr uint32_t kLock = 0x4B40, kUnlock = 0x4D9DAB0;
constexpr uint32_t kLeaLock = 0x2A9B9B5, kLeaName = 0x2A9BAC9, kLeaVtbl = 0x2A9BAF7;
constexpr int kFps = 30;
constexpr uint64_t kAudioRpfHint = 0x306966000ull;  // banques de repliques avec animation (1.0.2.1)

struct Bad : std::exception {};
struct Page {
    const uint8_t* b = nullptr;
    size_t n = 0;
    void need(size_t o, size_t k) const {
        if (o > n || k > n - o) throw Bad{};
    }
    uint16_t u16(size_t o) const { need(o, 2); uint16_t v; memcpy(&v, b + o, 2); return v; }
    uint32_t u32(size_t o) const { need(o, 4); uint32_t v; memcpy(&v, b + o, 4); return v; }
    float f32(size_t o) const { need(o, 4); float v; memcpy(&v, b + o, 4); return v; }
    size_t ptr(size_t o) const {
        need(o, 8);
        uint64_t v;
        memcpy(&v, b + o, 8);
        const size_t off = size_t(v & 0xfffffff);
        if ((v >> 28) != 5 || off >= n) throw Bad{};
        return off;
    }
    bool isPtr(size_t o) const {
        if (o + 8 > n) return false;
        uint64_t v;
        memcpy(&v, b + o, 8);
        return (v >> 28) == 5 && (v & 0xfffffff) < n;
    }
};

uint32_t bitsAt(const uint8_t* b, size_t len, size_t bit, int n) {
    uint32_t v = 0;
    for (int i = 0; i < n; ++i) {
        const size_t p = bit + size_t(i);
        if ((p >> 3) >= len) throw Bad{};
        if ((b[p >> 3] >> (p & 7)) & 1) v |= 1u << i;
    }
    return v;
}

std::vector<float> class10(size_t frames, const uint8_t* raw, size_t rawLen) {
    Page R{raw, rawLen};
    const size_t dw = R.u32(0);
    const size_t b4 = raw[4], b5 = raw[5], b6 = raw[6];
    const float q = R.f32(8), off = R.f32(12);
    if (dw < 4 || dw * 4 > rawLen || 4 + 8 * b6 > dw) throw Bad{};
    const size_t npref = dw - 4 - 8 * b6;
    const uint8_t* pref = raw + 16;
    const size_t prefLen = 4 * npref;
    const size_t laneBase = 16 + 4 * npref;
    std::vector<std::vector<uint8_t>> lanes(8);
    for (size_t l = 0; l < 8; ++l)
        for (size_t s = 0; s < b6; ++s) {
            R.need(laneBase + 4 * (8 * s + l), 4);
            lanes[l].insert(lanes[l].end(), raw + laneBase + 4 * (8 * s + l), raw + laneBase + 4 * (8 * s + l) + 4);
        }
    const size_t nsuper = (frames + 63) / 64;
    std::vector<uint32_t> offsets(nsuper);
    std::vector<int32_t> anchors(nsuper);
    for (size_t i = 0; i < nsuper; ++i) offsets[i] = bitsAt(pref, prefLen, i * b4, int(b4));
    for (size_t i = 0; i < nsuper; ++i) anchors[i] = int32_t(bitsAt(pref, prefLen, nsuper * b4 + i * b5, int(b5)));
    size_t top = 0;
    for (size_t i = prefLen; i-- > 0;)
        if (pref[i]) {
            int hb = 0;
            for (int k = 7; k >= 0; --k)
                if (pref[i] >> k & 1) { hb = k + 1; break; }
            top = 8 * i + size_t(hb);
            break;
        }
    const size_t ngroups = frames > 1 ? (frames - 1 + 7) / 8 : 0;
    std::vector<int> runs;
    size_t p = nsuper * (b4 + b5);
    while (p < top) {
        int z = 0;
        while (p < top && bitsAt(pref, prefLen, p, 1) == 0) ++z, ++p;
        if (p < top) ++p, runs.push_back(z);
    }
    if (runs.size() != ngroups) throw Bad{};
    std::vector<int32_t> d;
    size_t bp = 0;
    for (int w : runs) {
        for (auto& lane : lanes) {
            const uint32_t u = bitsAt(lane.data(), lane.size(), bp, w);
            d.push_back(int32_t(u >> 1) ^ -int32_t(u & 1));
        }
        bp += size_t(w);
    }
    std::vector<int32_t> v(frames, 0);
    for (size_t sb = 0; sb < nsuper; ++sb) {
        const size_t t0 = 64 * sb;
        uint32_t pos = uint32_t(anchors[sb]), vel = 0;
        v[t0] = int32_t(pos);
        for (size_t t = t0 + 1; t < std::min(frames, t0 + 64); ++t) {
            vel += uint32_t(t - 1 < d.size() ? d[t - 1] : 0);
            pos += vel;
            v[t] = int32_t(pos);
        }
    }
    std::vector<float> out(frames);
    for (size_t i = 0; i < frames; ++i) out[i] = off + float(v[i]) * q;
    return out;
}

struct Decoded {
    size_t nf = 0;
    std::vector<std::vector<float>> slots;  // [emplacement][image]
    std::vector<int> used;                  // emplacements decrits par le bloc
};

Decoded decodeBlock(const Page& P, size_t o, size_t ntracks) {
    const size_t size = P.u32(o + 4), dataOff = P.u32(o + 0xc), indexEnd = P.u32(o + 0x10);
    const size_t nf = P.u16(o + 0x16), stride = P.u16(o + 0x18), bpf = P.u16(o + 0x1c);
    P.need(o, 0x20 + size);
    if (P.b[o + 0x1e] != 11) throw Bad{};
    const Page B{P.b + o, 0x20 + size};
    const size_t countsAt = 0x20 + dataOff + nf * stride;
    size_t counts[11], ip = countsAt + 22;
    std::vector<int> idx[11];
    for (int c = 0; c < 11; ++c) counts[c] = B.u16(countsAt + 2 * size_t(c));
    for (int c = 0; c < 11; ++c)
        if (counts[c]) {
            for (size_t k = 0; k < counts[c]; ++k) idx[c].push_back(B.u16(ip + 2 * k));
            ip += 2 * ((counts[c] + 3) & ~size_t(3));
        }
    if (ip != indexEnd) throw Bad{};
    size_t nslots = 4 * ntracks;
    for (auto& l : idx)
        for (int m : l) nslots = std::max(nslots, size_t((m + 4) & ~3));
    Decoded D;
    D.nf = nf;
    D.slots.assign(nslots, std::vector<float>(nf, 0.f));
    for (auto& l : idx) D.used.insert(D.used.end(), l.begin(), l.end());
    std::sort(D.used.begin(), D.used.end());
    size_t pos = 0x20;
    for (int s : idx[0]) {
        const float x = B.f32(pos), y = B.f32(pos + 4), z = B.f32(pos + 8);
        pos += 12;
        const float w = std::sqrt(std::max(0.f, 1.f - (x * x + y * y + z * z)));
        const float vals[4] = {x, y, z, w};
        for (int k = 0; k < 4; ++k)
            if (size_t(s + k) < nslots) std::fill(D.slots[size_t(s + k)].begin(), D.slots[size_t(s + k)].end(), vals[k]);
    }
    for (int s : idx[1]) {
        for (int k = 0; k < 3; ++k)
            if (size_t(s + k) < nslots) std::fill(D.slots[size_t(s + k)].begin(), D.slots[size_t(s + k)].end(), B.f32(pos + 4 * size_t(k)));
        pos += 12;
    }
    for (int s : idx[2]) {
        std::fill(D.slots[size_t(s)].begin(), D.slots[size_t(s)].end(), B.f32(pos));
        pos += 4;
    }
    struct Q4 { uint32_t n; float q, off; };
    std::vector<Q4> q4;
    for (size_t k = 0; k < idx[4].size(); ++k) q4.push_back({B.u32(pos), B.f32(pos + 4), B.f32(pos + 8)}), pos += 12;
    size_t sum = 0;
    for (auto& x : q4) sum += x.n;
    if (sum != bpf) throw Bad{};
    struct C5 { uint32_t n; std::vector<float> lut; };
    std::vector<C5> c5;
    for (size_t k = 0; k < idx[5].size(); ++k) {
        const uint32_t ib = B.u32(pos), vb = B.u32(pos + 4), dw = B.u32(pos + 8);
        const float q = B.f32(pos + 12), off = B.f32(pos + 16);
        B.need(pos + 20, 4 * size_t(dw));
        C5 c{ib, {}};
        if (vb)
            for (size_t i = 0; i < 32 * size_t(dw) / vb; ++i) c.lut.push_back(off + float(bitsAt(B.b + pos + 20, 4 * dw, i * vb, int(vb))) * q);
        c5.push_back(std::move(c));
        pos += 20 + 4 * size_t(dw);
    }
    for (int s : idx[10]) {
        const size_t dw = B.u32(pos);
        B.need(pos, 4 * dw);
        D.slots[size_t(s)] = class10(nf, B.b + pos, 4 * dw);
        pos += 4 * dw;
    }
    if (pos != 0x20 + dataOff) throw Bad{};
    const size_t base = 0x20 + dataOff;
    for (size_t f = 0; f < nf; ++f) {
        const uint8_t* fr = B.b + base + f * stride;
        size_t bp = 0;
        for (size_t k = 0; k < q4.size(); ++k) {
            D.slots[size_t(idx[4][k])][f] = q4[k].off + float(bitsAt(fr, stride, bp, int(q4[k].n))) * q4[k].q;
            bp += q4[k].n;
        }
        for (size_t k = 0; k < c5.size(); ++k) {
            const uint32_t u = bitsAt(fr, stride, bp, int(c5[k].n));
            bp += c5[k].n;
            if (u < c5[k].lut.size()) D.slots[size_t(idx[5][k])][f] = c5[k].lut[u];
        }
    }
    for (int s : idx[7]) {  // composante abandonnee d'un quaternion
        const size_t b0 = size_t(s) & ~size_t(3), k = size_t(s) & 3;
        if (b0 + 3 >= nslots) continue;
        for (size_t f = 0; f < nf; ++f) {
            const float a = D.slots[b0][f], b2 = D.slots[b0 + 1][f], c = D.slots[b0 + 2][f];
            const float r = std::sqrt(std::max(0.f, 1.f - (a * a + b2 * b2 + c * c)));
            float qv[4] = {a, b2, c, r};
            if (k == 0) qv[0] = r, qv[1] = a, qv[2] = b2, qv[3] = c;
            else if (k == 1) qv[0] = a, qv[1] = r, qv[2] = b2, qv[3] = c;
            else if (k == 2) qv[0] = a, qv[1] = b2, qv[2] = r, qv[3] = c;
            const float nn = std::sqrt(qv[0] * qv[0] + qv[1] * qv[1] + qv[2] * qv[2] + qv[3] * qv[3]);
            for (int i = 0; i < 4; ++i) D.slots[b0 + size_t(i)][f] = nn > 1e-8f ? qv[i] / nn : qv[i];
        }
    }
    return D;
}

// Une animation de replique (RSC8 complet, en-tete de 16 octets compris).
struct Clip {
    std::vector<uint8_t> raw;
    size_t blockOff = 0, tailStart = 0, animOff = 0, clipOff = 0;
    std::vector<uint32_t> tracks;  // os, type, valeur (3 par piste)
    Decoded dec;
};

bool parseClip(const uint8_t* rsc, size_t len, Clip& c) {
    try {
        if (len < 32 || memcmp(rsc, "RSC8", 4) != 0 || rsc[4] != 0x41) return false;
        uint32_t d0, d1;
        memcpy(&d0, rsc + 8, 4), memcpy(&d1, rsc + 12, 4);
        if ((d0 & 0x7fff0000) || (d1 & 0xfff0)) return false;  // une seule page systeme
        const size_t pageLen = d0 & 0xfff0;
        if (pageLen == 0 || 16 + pageLen > len) return false;
        c.raw.assign(rsc, rsc + 16 + pageLen);
        const Page P{c.raw.data() + 16, pageLen};
        const size_t arr = P.ptr(0x70);
        if (P.u16(0x78) != 1) return false;
        const size_t ad = P.ptr(arr);
        const size_t buckets = P.ptr(ad + 0x48);
        size_t ao = SIZE_MAX;
        for (size_t i = 0; i < P.u16(ad + 0x50) && ao == SIZE_MAX; ++i)
            if (P.isPtr(buckets + 8 * i)) ao = P.ptr(P.ptr(buckets + 8 * i) + 8);
        if (ao == SIZE_MAX || P.u16(ao + 0x58) != 1) return false;
        const size_t ntracks = P.u16(ao + 0x68), tr = P.ptr(ao + 0x60);
        for (size_t t = 0; t < ntracks; ++t)
            for (int k = 0; k < 3; ++k) c.tracks.push_back(P.u32(tr + 12 * t + 4 * size_t(k)));
        const size_t bo = P.ptr(P.ptr(ao + 0x50));
        c.blockOff = bo;
        c.tailStart = (bo + 0x20 + P.u32(bo + 4) + 15) & ~size_t(15);
        c.animOff = ao;
        const size_t cb = P.ptr(0x48);
        size_t co = SIZE_MAX;
        for (size_t i = 0; i < P.u16(0x50) && co == SIZE_MAX; ++i)
            if (P.isPtr(cb + 8 * i)) co = P.ptr(P.ptr(cb + 8 * i) + 8);
        if (co == SIZE_MAX || ao < c.tailStart || co < c.tailStart || bo != 0xB0) return false;
        c.clipOff = co;
        c.dec = decodeBlock(P, bo, ntracks);
        return c.dec.nf >= 8;
    } catch (...) {
        return false;
    }
}

// ---- Bibliotheque de poses ----
struct Library {
    Clip tmpl;                    // modele : tout sauf le bloc d'animation
    std::vector<int> used;        // emplacements de l'animation
    std::vector<int> vary;        // ceux qui bougent (classe 4 dans nos blocs)
    std::vector<float> fixedVal;  // valeur des autres (classe 2), par emplacement
    std::vector<float> lo, q;     // quantification 8 bits des emplacements qui bougent
    std::vector<uint8_t> frames;  // [image][vary]
    std::vector<float> open;      // ouverture de la bouche par image
    std::vector<int> clipEnd;     // fin (exclue) de la sequence de chaque image
    std::vector<int> byOpen;      // images triees par ouverture
    size_t count() const { return open.size(); }
};
std::shared_ptr<const Library> g_lib;  // lue par le crochet (autre fil) : copie atomique du pointeur
std::mutex g_libM;
std::atomic<int> g_libState{0};  // 0 rien, 1 en cours, 2 prete, 3 echec

std::shared_ptr<const Library> library() {
    std::lock_guard<std::mutex> l(g_libM);
    return g_lib;
}

std::shared_ptr<Library> buildLibrary(std::vector<Clip>& clips) {
    if (clips.empty()) return nullptr;
    auto L = std::make_shared<Library>();
    L->tmpl = clips[0];
    L->used = clips[0].dec.used;
    std::vector<const Clip*> ok;
    for (auto& c : clips)
        if (c.tracks == clips[0].tracks && c.dec.used == L->used) ok.push_back(&c);
    // images a 30 par seconde (les repliques sont a 60)
    std::vector<std::vector<float>> rows;  // [image][used]
    for (const Clip* c : ok) {
        const size_t start = rows.size();
        for (size_t f = 0; f < c->dec.nf; f += 2) {
            std::vector<float> r(L->used.size());
            for (size_t k = 0; k < L->used.size(); ++k) r[k] = c->dec.slots[size_t(L->used[k])][f];
            rows.push_back(std::move(r));
        }
        for (size_t i = start; i < rows.size(); ++i) L->clipEnd.push_back(int(rows.size()));
    }
    if (rows.size() < 200) return nullptr;
    const size_t nu = L->used.size();
    std::vector<double> mean(nu, 0), var(nu, 0);
    for (auto& r : rows)
        for (size_t k = 0; k < nu; ++k) mean[k] += r[k];
    for (auto& m : mean) m /= double(rows.size());
    for (auto& r : rows)
        for (size_t k = 0; k < nu; ++k) var[k] += (r[k] - mean[k]) * (r[k] - mean[k]);
    std::vector<int> varyK;
    L->fixedVal.assign(nu, 0.f);
    for (size_t k = 0; k < nu; ++k) {
        L->fixedVal[k] = float(mean[k]);
        if (std::sqrt(var[k] / double(rows.size())) > 0.004) varyK.push_back(int(k));
    }
    for (int k : varyK) L->vary.push_back(int(k));  // indices dans used
    std::vector<float> lo(varyK.size(), 1e9f), hi(varyK.size(), -1e9f);
    for (auto& r : rows)
        for (size_t j = 0; j < varyK.size(); ++j) lo[j] = std::min(lo[j], r[size_t(varyK[j])]), hi[j] = std::max(hi[j], r[size_t(varyK[j])]);
    L->lo = lo;
    L->q.resize(varyK.size());
    for (size_t j = 0; j < varyK.size(); ++j) L->q[j] = std::max(1e-6f, (hi[j] - lo[j]) / 255.f);
    L->frames.resize(rows.size() * varyK.size());
    for (size_t i = 0; i < rows.size(); ++i)
        for (size_t j = 0; j < varyK.size(); ++j)
            L->frames[i * varyK.size() + j] = uint8_t(std::clamp(std::lround((rows[i][size_t(varyK[j])] - lo[j]) / L->q[j]), 0L, 255L));
    // ouverture : les 4 emplacements qui bougent le plus (machoire et levres), ramenes a 0..1
    std::vector<std::pair<double, size_t>> sd;
    for (size_t j = 0; j < varyK.size(); ++j) sd.push_back({var[size_t(varyK[j])], j});
    std::sort(sd.rbegin(), sd.rend());
    const size_t nOpen = std::min<size_t>(4, sd.size());
    L->open.assign(rows.size(), 0.f);
    for (size_t i = 0; i < rows.size(); ++i) {
        float s = 0;
        for (size_t m = 0; m < nOpen; ++m) s += float(L->frames[i * varyK.size() + sd[m].second]) / 255.f;
        L->open[i] = nOpen ? s / float(nOpen) : 0.f;
    }
    L->byOpen.resize(rows.size());
    for (size_t i = 0; i < rows.size(); ++i) L->byOpen[i] = int(i);
    std::sort(L->byOpen.begin(), L->byOpen.end(), [&](int a, int b) { return L->open[size_t(a)] < L->open[size_t(b)]; });
    return L;
}

// Lit audio.rpf (fichier du joueur) et garde jusqu'a 40 animations de repliques.
std::vector<Clip> carveAudio(const std::wstring& path) {
    std::vector<Clip> out;
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (f == INVALID_HANDLE_VALUE) return out;
    LARGE_INTEGER sz{};
    GetFileSizeEx(f, &sz);
    const size_t kChunk = 64u << 20, kOver = 8u << 20;
    std::vector<uint8_t> buf(kChunk + kOver);
    auto scan = [&](uint64_t from, uint64_t to) {
        for (uint64_t at = from; at < to && out.size() < 40; at += kChunk) {
            LARGE_INTEGER li;
            li.QuadPart = LONGLONG(at);
            SetFilePointerEx(f, li, nullptr, FILE_BEGIN);
            DWORD got = 0;
            if (!ReadFile(f, buf.data(), DWORD(buf.size()), &got, nullptr) || got < 64) break;
            const uint8_t* d = buf.data();
            for (size_t p = 0; p + 16 < std::min<size_t>(got, kChunk) && out.size() < 40; p += 16) {  // les banques sont alignees
                if (memcmp(d + p, "ADAT", 4) != 0) continue;
                uint32_t flags, n, hl;
                memcpy(&flags, d + p + 4, 4), memcpy(&n, d + p + 8, 4), memcpy(&hl, d + p + 12, 4);
                if (flags >> 24 != 0xFF || (flags & 0xFFFF) != 1 || n == 0 || n > 20000 || hl < 16 || hl > (4u << 20) || p + hl > got) continue;
                size_t q = p + 16;
                if (flags & 0x400000) q += 4;
                if (flags & 0x10000) q += 2 * size_t(n);
                if (flags & 0x200000) q += 4 * (size_t(n) + 1);
                size_t total = 0;
                std::vector<uint32_t> cnt(n);
                for (uint32_t i = 0; i < n; ++i) {
                    uint32_t e;
                    memcpy(&e, d + q + 4 * i, 4);
                    cnt[i] = e >> 29, total += cnt[i];
                }
                q += 4 * size_t(n);
                if (q - p + 8 * total != hl) continue;
                for (uint32_t i = 0; i < n && out.size() < 40; ++i)
                    for (uint32_t k = 0; k < cnt[i]; ++k) {
                        uint64_t r;
                        memcpy(&r, d + q, 8);
                        q += 8;
                        const uint8_t kind = uint8_t(r >> 56);
                        const size_t csz = size_t((r >> 28) & 0xFFFFFFF), coff = size_t(r & 0xFFFFFFF);
                        if (kind != 0x5C || csz < 64 || csz > 0xFFF0 + 16 || p + coff + csz > got) continue;
                        Clip c;
                        if (parseClip(d + p + coff, csz, c)) out.push_back(std::move(c));
                    }
            }
        }
    };
    if (uint64_t(sz.QuadPart) > kAudioRpfHint) scan(kAudioRpfHint, std::min<uint64_t>(uint64_t(sz.QuadPart), kAudioRpfHint + (3ull << 30)));
    if (out.size() < 8) out.clear(), scan(0, uint64_t(sz.QuadPart));
    CloseHandle(f);
    return out;
}

// ---- Voix des PNJ : enveloppe (volume a 30 images par seconde) ----
struct Line {
    uint64_t start = 0;  // GetTickCount64 du debut
    std::vector<float> env;
};
std::mutex g_m;
std::unordered_map<uint64_t, Line> g_lines;       // tag de la voix -> replique en cours
void onVoice(uint64_t tag, const int16_t* pcm, size_t n, int rate) {
    if (!tag || !n || rate < kFps || g_libState.load() != 2) return;
    const size_t hop = size_t(rate / kFps);
    std::vector<float> rms;
    for (size_t i = 0; i + hop <= n; i += hop) {
        double s = 0;
        for (size_t k = 0; k < hop; ++k) s += double(pcm[i + k]) * pcm[i + k];
        rms.push_back(float(std::sqrt(s / double(hop)) / 32768.0));
    }
    if (rms.empty()) return;
    std::vector<float> sorted = rms;
    std::sort(sorted.begin(), sorted.end());
    const float ref = std::max(0.02f, sorted[sorted.size() * 95 / 100]);
    const float floorv = sorted[sorted.size() / 10];
    Line ln;
    ln.start = GetTickCount64();
    float s = 0;
    for (float v : rms) {
        float e = std::clamp((v - floorv * 1.2f) / (ref - floorv * 1.2f + 1e-6f), 0.f, 1.f);
        s += (e - s) * (e > s ? 0.7f : 0.45f);  // ouvre vite, ferme un peu plus lentement
        ln.env.push_back(s);
    }
    // la bouche precede le son d'environ 60 ms
    if (ln.env.size() > 2) ln.env.erase(ln.env.begin(), ln.env.begin() + 2), ln.env.push_back(0.f), ln.env.push_back(0.f);
    std::lock_guard<std::mutex> l(g_m);
    for (auto it = g_lines.begin(); it != g_lines.end();)
        it = ln.start - it->second.start > 60000 ? g_lines.erase(it) : std::next(it);
    g_lines[tag] = std::move(ln);
}

// ---- Fabrication de l'animation ----
std::vector<uint8_t> makeClip(const Library& L, const std::vector<float>& env, size_t from, uint32_t sig) {
    const size_t nv = L.vary.size();
    const size_t stride = ((8 * nv + 31) / 32) * 4;
    const size_t tailLen = L.tmpl.raw.size() - 16 - L.tmpl.tailStart;
    // assez court pour une page de 0xFFF0 octets
    const size_t fixedCost = 0xB0 + 0x20 + 4 * (L.used.size() - nv) + 12 * nv + 22 + 2 * (L.used.size() + 8) + tailLen + 64;
    const size_t maxFrames = (0xFFF0 - fixedCost) / stride;
    size_t nf = std::min(env.size() - from, maxFrames);
    if (nf < 4) return {};
    // choix des poses
    std::vector<int> pick(nf);
    thread_local std::mt19937 rng{12345};
    int prev = -1;
    const size_t cnt = L.count();
    for (size_t i = 0; i < nf; ++i) {
        const float e = env[from + i];
        const float target = L.open[size_t(L.byOpen[size_t(std::clamp(0.03f + 0.94f * e, 0.f, 1.f) * float(cnt - 1))])];
        if (prev >= 0 && prev + 1 < L.clipEnd[size_t(prev)] && std::fabs(L.open[size_t(prev + 1)] - target) < 0.06f) {
            pick[i] = prev + 1;
        } else {
            auto it = std::lower_bound(L.byOpen.begin(), L.byOpen.end(), target, [&](int a, float t) { return L.open[size_t(a)] < t; });
            const long at = long(it - L.byOpen.begin());
            const long lo = std::max(0L, at - 10), hi = std::min(long(cnt) - 1, at + 10);
            pick[i] = L.byOpen[size_t(lo + long(rng() % unsigned(hi - lo + 1)))];
        }
        prev = pick[i];
    }
    // bloc
    std::vector<int> fixedSlots, varySlots;
    std::vector<char> isVary(L.used.size(), 0);
    for (int k : L.vary) isVary[size_t(k)] = 1;
    for (size_t k = 0; k < L.used.size(); ++k) (isVary[k] ? varySlots : fixedSlots).push_back(L.used[k]);
    std::vector<uint8_t> blk(0x20);
    auto put32 = [&](uint32_t v) { blk.insert(blk.end(), reinterpret_cast<uint8_t*>(&v), reinterpret_cast<uint8_t*>(&v) + 4); };
    auto putf = [&](float v) { blk.insert(blk.end(), reinterpret_cast<uint8_t*>(&v), reinterpret_cast<uint8_t*>(&v) + 4); };
    auto put16 = [&](uint16_t v) { blk.insert(blk.end(), reinterpret_cast<uint8_t*>(&v), reinterpret_cast<uint8_t*>(&v) + 2); };
    for (size_t k = 0; k < L.used.size(); ++k)
        if (!isVary[k]) putf(L.fixedVal[k]);
    for (size_t j = 0; j < nv; ++j) put32(8), putf(L.q[j]), putf(L.lo[j]);
    const size_t dataOff = blk.size() - 0x20;
    // images, avec un peu de lissage aux sauts (pas de pose qui claque)
    std::vector<float> cur(nv, 0.f);
    for (size_t i = 0; i < nf; ++i) {
        const uint8_t* fr = &L.frames[size_t(pick[i]) * nv];
        const bool jump = i > 0 && pick[i] != pick[i - 1] + 1;
        const size_t at = blk.size();
        blk.resize(at + stride, 0);
        for (size_t j = 0; j < nv; ++j) {
            cur[j] = i == 0 || !jump ? float(fr[j]) : cur[j] * 0.35f + float(fr[j]) * 0.65f;
            blk[at + j] = uint8_t(std::clamp(std::lround(cur[j]), 0L, 255L));
        }
    }
    uint16_t counts[11] = {};
    counts[2] = uint16_t(fixedSlots.size()), counts[4] = uint16_t(varySlots.size());
    for (uint16_t c : counts) put16(c);
    for (auto* list : {&fixedSlots, &varySlots}) {
        for (int s : *list) put16(uint16_t(s));
        for (size_t pad = list->size(); pad % 4; ++pad) put16(0);
    }
    const uint32_t indexEnd = uint32_t(blk.size());
    const uint32_t size = indexEnd - 0x20;
    memcpy(&blk[0], &sig, 4);
    memcpy(&blk[4], &size, 4);
    const uint32_t doff = uint32_t(dataOff);
    memcpy(&blk[0xc], &doff, 4);
    memcpy(&blk[0x10], &indexEnd, 4);
    const uint16_t two = 2, nf16 = uint16_t(nf), st16 = uint16_t(stride), bpf = uint16_t(8 * nv);
    memcpy(&blk[0x14], &two, 2), memcpy(&blk[0x16], &nf16, 2), memcpy(&blk[0x18], &st16, 2), memcpy(&blk[0x1c], &bpf, 2);
    blk[0x1e] = 11;
    // page : debut du modele + notre bloc + fin du modele, pointeurs de la fin decales
    const Clip& T = L.tmpl;
    const uint8_t* tp = T.raw.data() + 16;
    const size_t oldLen = T.raw.size() - 16;
    const size_t newTail = (0xB0 + blk.size() + 15) & ~size_t(15);
    const long long delta = (long long)newTail - (long long)T.tailStart;
    std::vector<uint8_t> page(newTail + tailLen, 0);
    memcpy(page.data(), tp, 0xB0);
    memcpy(page.data() + 0xB0, blk.data(), blk.size());
    memcpy(page.data() + newTail, tp + T.tailStart, tailLen);
    const Page OP{tp, oldLen};
    for (size_t o = 0; o + 8 <= oldLen; o += 8) {
        if (o >= 0xB0 && o < T.tailStart) continue;
        if (!OP.isPtr(o)) continue;
        uint64_t v;
        memcpy(&v, tp + o, 8);
        const size_t t = size_t(v & 0xfffffff);
        if (t >= T.tailStart) v += uint64_t(delta);
        memcpy(page.data() + (o >= T.tailStart ? size_t((long long)o + delta) : o), &v, 8);
    }
    if (page.size() > 0xFFF0) return {};
    const size_t ao = size_t((long long)T.animOff + delta), co = size_t((long long)T.clipOff + delta);
    const float dur = float(nf - 1) / float(kFps);
    const uint16_t fr16 = uint16_t(nf), frm = uint16_t((nf - 1) | 15);
    const uint32_t bsz = uint32_t(blk.size());
    memcpy(&page[ao + 0x24], &fr16, 2), memcpy(&page[ao + 0x26], &frm, 2), memcpy(&page[ao + 0x28], &dur, 4), memcpy(&page[ao + 0x48], &bsz, 4);
    memcpy(&page[co + 0x94], &dur, 4);
    std::vector<uint8_t> rsc(16 + page.size());
    memcpy(rsc.data(), T.raw.data(), 8);
    const uint32_t d0 = uint32_t(page.size()) | 4, d1 = 1;
    memcpy(&rsc[8], &d0, 4), memcpy(&rsc[12], &d1, 4);
    memcpy(rsc.data() + 16, page.data(), page.size());
    return rsc;
}

// ---- Dans le jeu ----
uint8_t* g_base = nullptr;
using BlockMapFn = void (*)(uint64_t, void*);
using RelocPushFn = void (*)(void*, void*, const void*, uint64_t);
using DictInitFn = void (*)(void*, void*);
using RelocPopFn = void (*)(void*);
using LockFn = void (*)(void*);

BlockMapFn g_blockMap;
RelocPushFn g_relocPush;
DictInitFn g_dictInit;
RelocPopFn g_relocPop;
LockFn g_lockFn, g_unlockFn;
void* g_loaderLock = nullptr;
const void* g_name = nullptr;
uint64_t g_vtbl = 0;
struct Made {
    void* page;
    uint64_t at;
    size_t offset;
};
constexpr int32_t kPin = 0x1000;
std::vector<Made> g_made;  // nos animations ; rendues quand le jeu a lache la sienne (compteur revenu a l'epingle)

void* leaTarget(uint32_t rva) {  // 48/4c 8d 0d/05 rel32
    int32_t rel;
    memcpy(&rel, g_base + rva + 3, 4);
    return g_base + rva + 7 + rel;
}

void* createDict(const std::vector<uint8_t>& rsc) {
    uint64_t flags;
    memcpy(&flags, rsc.data() + 8, 8);
    const size_t len = rsc.size() - 16;
    auto* page = static_cast<uint8_t*>(VirtualAlloc(nullptr, len, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!page) return nullptr;
    memcpy(page, rsc.data() + 16, len);
    alignas(16) uint8_t map[0x100] = {};
    alignas(16) uint8_t ctx[0x80] = {};
    bool pushed = false, ok = false;
    g_lockFn(g_loaderLock);
    __try {
        g_blockMap(flags, map);
        uint64_t blockLen;
        memcpy(&blockLen, map + 0x20, 8);
        if (map[0] == 1 && blockLen == len) {
            memcpy(map + 0x18, &page, 8);
            memcpy(map + 0x08, &page, 8);
            g_relocPush(ctx, map, g_name, 0);
            pushed = true;
            g_dictInit(page, ctx);
            memcpy(page, &g_vtbl, 8);
            memcpy(page + 0x10, &kPin, 4);
            ok = true;
        }
    } __finally {
        __try {
            if (pushed) {
                void* top;
                memcpy(&top, ctx + 0x10, 8);
                g_relocPop(top);
            }
        } __finally {
            g_unlockFn(g_loaderLock);
            if (!ok) VirtualFree(page, 0, MEM_RELEASE);
        }
    }
    return ok ? page : nullptr;
}

// Garder la page tant que le moteur conserve une reference sur le clip ou son dictionnaire.
void freeOld(uint64_t now) {
    for (auto it = g_made.begin(); it != g_made.end();) {
        auto* page = static_cast<uint8_t*>(it->page);
        if (now - it->at > 60000 && *reinterpret_cast<volatile long*>(page + 0x10) == kPin &&
            *reinterpret_cast<volatile long*>(page + it->offset + 0x10) == kPin) {
            VirtualFree(page, 0, MEM_RELEASE);
            it = g_made.erase(it);
        } else ++it;
    }
}

void* createDictSafe(const std::vector<uint8_t>& rsc) {
    __try {
        return createDict(rsc);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
}

bool codeIs(uint32_t rva, const char* hex) { return codeMatches(g_base + rva, hex); }

// Verifier les appels du chargeur et de PLAY_FACIAL_ANIM avant toute utilisation.
bool install() {
    static int state = 0;
    if (state) return state == 1;
    state = 2;
    g_base = reinterpret_cast<uint8_t*>(gameModule());
    if (!g_base) return false;
    const bool ok = codeIs(0x4BD34EF, "48 8d 0d ea 0f f0 05 e8 45 16 43 fb") &&
                    codeIs(0x526E340, "56 48 83 ec 20 e8 86 8f 1c fb 48 85 c0 74") &&
                    codeIs(0x50BCCA0, "89 c8 25 00 00 3e 00 3d 00 00 06 00 75 3a") &&
                    codeIs(0x4BE5F8E, "e8 cd 4a 1b 01 eb 64") &&
                    codeIs(0x5D9AA60, "41 57 41 56 41 54 56 57 55 53 48 83 ec 20") &&
                    codeIs(kBlockMap, "48 83 ec 28 48 8d 44 24 20 48 89 08") && codeIs(kRelocPush, "56 57 53 48 83 ec 20 48 89 11 44 89") &&
                    codeIs(kDictInit, "41 57 41 56 41 55 41 54 56 57 53 48") && codeIs(kRelocPop, "56 48 83 ec 20 8b 05") &&
                    codeIs(kLock, "41 57 41 56 56 57 55 53 48 83 ec 28 8b 69 1c 48") && codeIs(kUnlock, "48 8b 01 ff 49 10 75 2a") &&
                    codeIs(kLeaLock, "48 8d 0d") && codeIs(kLeaName, "4c 8d 05") && codeIs(kLeaVtbl, "48 8d 05");
    if (!ok) {
        logf("levres du jeu : code different (pas la version 1.0.2.1), methode d'avant");
        return false;
    }
    g_blockMap = reinterpret_cast<BlockMapFn>(g_base + kBlockMap);
    g_relocPush = reinterpret_cast<RelocPushFn>(g_base + kRelocPush);
    g_dictInit = reinterpret_cast<DictInitFn>(g_base + kDictInit);
    g_relocPop = reinterpret_cast<RelocPopFn>(g_base + kRelocPop);
    g_lockFn = reinterpret_cast<LockFn>(g_base + kLock);
    g_unlockFn = reinterpret_cast<LockFn>(g_base + kUnlock);
    g_loaderLock = leaTarget(kLeaLock);
    g_name = leaTarget(kLeaName);
    g_vtbl = uint64_t(leaTarget(kLeaVtbl));
    if (memcmp(g_name, "Viseme animation data", 21) != 0) {
        logf("levres du jeu : donnees inattendues, methode d'avant");
        return false;
    }
    state = 1;
    return true;
}

// Bibliotheque : depuis le cache, sinon lue dans audio.rpf (fil a part, une fois).
std::wstring cachePath() { return g_dir + L"\\LeonidaVoices-lips.bin"; }

void saveCache(const std::vector<Clip>& clips) {
    FILE* f = nullptr;
    if (_wfopen_s(&f, cachePath().c_str(), L"wb") || !f) return;
    const uint32_t magic = 0x5350494C, n = uint32_t(clips.size());  // "LIPS"
    fwrite(&magic, 4, 1, f), fwrite(&n, 4, 1, f);
    for (auto& c : clips) {
        const uint32_t len = uint32_t(c.raw.size());
        fwrite(&len, 4, 1, f), fwrite(c.raw.data(), 1, len, f);
    }
    fclose(f);
}

std::vector<Clip> loadCache() {
    std::vector<Clip> out;
    FILE* f = nullptr;
    if (_wfopen_s(&f, cachePath().c_str(), L"rb") || !f) return out;
    uint32_t magic = 0, n = 0;
    if (fread(&magic, 4, 1, f) == 1 && magic == 0x5350494C && fread(&n, 4, 1, f) == 1 && n <= 64)
        for (uint32_t i = 0; i < n; ++i) {
            uint32_t len = 0;
            if (fread(&len, 4, 1, f) != 1 || len > 0x20000) break;
            std::vector<uint8_t> b(len);
            if (fread(b.data(), 1, len, f) != len) break;
            Clip c;
            if (parseClip(b.data(), b.size(), c)) out.push_back(std::move(c));
        }
    fclose(f);
    return out;
}

void prepare() {
    int expected = 0;
    if (!g_libState.compare_exchange_strong(expected, 1)) return;
    std::thread([] {
        std::vector<Clip> clips = loadCache();
        const bool cached = !clips.empty();
        if (!cached) {
            wchar_t exe[MAX_PATH] = {};
            GetModuleFileNameW(nullptr, exe, MAX_PATH);
            std::wstring dir = exe;
            dir.resize(dir.find_last_of(L"\\/") + 1);
            const uint64_t t0 = GetTickCount64();
            std::wstring archive = dir + L"audio.rpf";
            FILE* config = nullptr;
            if (!_wfopen_s(&config, (dir + L"launcher-config.json").c_str(), L"rb") && config) {
                std::string data(1024 * 1024, 0);
                data.resize(fread(data.data(), 1, data.size(), config));
                fclose(config);
                Json cfg;
                if (parseJson(data, cfg)) {
                    const auto folder = widen(cfg["paths"]["gameDir"].str());
                    if (!folder.empty()) archive = folder + L"\\audio.rpf";
                }
            }
            if (GetFileAttributesW(archive.c_str()) == INVALID_FILE_ATTRIBUTES) {
                archive = L"audio.rpf";
                if (HMODULE title = GetModuleHandleW(L"game_scarlett_master.exe")) {
                    if (GetModuleFileNameW(title, exe, MAX_PATH)) {
                        std::wstring path = exe;
                        archive = path.substr(0, path.find_last_of(L"\\/") + 1) + L"audio.rpf";
                    }
                }
            }
            clips = carveAudio(archive);
            logf("levres du jeu : %zu animations lues dans audio.rpf en %.1f s", clips.size(), double(GetTickCount64() - t0) / 1000.0);
            if (!clips.empty()) saveCache(clips);
        }
        auto L = buildLibrary(clips);
        if (!L) {
            g_libState = 3;
            logf("levres du jeu : pas de bibliotheque de poses, methode d'avant");
            return;
        }
        logf("levres du jeu : %zu poses, %zu controles du visage dont %zu qui bougent%s", L->count(), L->used.size(), L->vary.size(), cached ? " (cache)" : "");
        {
            std::lock_guard<std::mutex> l(g_libM);
            g_lib = std::move(L);
        }
        g_libState = 2;
    }).detach();
}

bool ready() { return g_libState.load() == 2 && install(); }
// Meme verrou, resolution du PNJ et composant facial que PLAY_FACIAL_ANIM.
// Le clip existe deja, il ne passe pas par la recherche par nom.
int playFace(Ped ped, uint8_t* clip) {
    alignas(16) Ped ref = ped;
    alignas(16) float params[12] = {0.06f, 0.1f, 0.f, 0.f, 1.f, 1.f, 1.f};
    void* lock = leaTarget(0x4BD34EF);
    int result = -1;
    __try {
        g_lockFn(lock);
        __try {
            auto* entity = reinterpret_cast<uint8_t* (*)(Ped*)>(g_base + 0x526E340)(&ref);
            if (entity) {
                uint32_t handle;
                memcpy(&handle, entity + 0x9c, 4);
                void* face = reinterpret_cast<void* (*)(uint32_t)>(g_base + 0x50BCCA0)(handle);
                result = -2;
                if (face) {
                    using Play = int (*)(void*, void*, void*, int, int);
                    result = reinterpret_cast<Play>(g_base + 0x5D9AA60)(face, clip, params, 0, 1);
                }
            }
        } __finally {
            g_unlockFn(lock);
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        result = -3;
    }
    return result;
}

bool playLine(Ped ped, uint64_t tag, uint64_t& last) {
    if (!ready()) return false;
    Line line;
    {
        std::lock_guard<std::mutex> l(g_m);
        auto it = g_lines.find(tag);
        if (it == g_lines.end()) return false;
        if (last == it->second.start) return true;
        last = it->second.start;
        line = it->second;
    }
    uint64_t t = GetTickCount64();
    const size_t from = size_t((t - line.start) * kFps / 1000);
    if (from + 8 > line.env.size()) return false;
    freeOld(t);
    if (g_made.size() >= 256) return false;
    static uint32_t sig = 0x4C560000;
    auto lib = library();
    if (!lib) return false;
    auto rsc = makeClip(*lib, line.env, from, sig++);
    Clip check;
    if (rsc.empty() || !parseClip(rsc.data(), rsc.size(), check) ||
        check.clipOff + 0x98 > rsc.size() - 16 || check.tracks != lib->tmpl.tracks) {
        logf("levres PCM : animation invalide");
        return false;
    }
    auto* page = static_cast<uint8_t*>(createDictSafe(rsc));
    if (!page) {
        logf("levres PCM : chargement impossible");
        g_libState = 3;
        return false;
    }
    auto* clip = page + check.clipOff;
    memcpy(clip + 0x10, &kPin, 4);
    g_made.push_back({page, t, check.clipOff});
    int result = playFace(ped, clip);
    logf("levres PCM : %u images, retour visage %d", unsigned(check.dec.nf), result);
    if (result == -3) g_libState = 3;
    return result != 0 && result != -1 && result != -2 && result != -3;
}

int state() { return g_libState.load(); }

}  // namespace lips
