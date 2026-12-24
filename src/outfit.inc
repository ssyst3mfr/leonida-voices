// Vetements des gens : cagoule de braqueur, meme tenue que quelqu'un. Listes et habillage par les collections de tenue du jeu
// (methode de ViceNET, MIT) ; les masques sont cherches dans la table des vetements du jeu 1.0.2.1 (idee et adresses de
// mod-crime-syndicate, GPL-3.0). Rien n'est tente si le jeu n'est pas exactement cette version. Inclus apres possible.inc.
namespace outfit {

constexpr uint64_t kTask = 0xAF22FD63D109E336ull;  // type de tache "tenue" (celui des gens plante le jeu ici)
bool valid(uint32_t c) { return c && (c & 0xFFFF) != 0xFFFF; }

// Pieces d'une collection : hash (32 bits bas) et variante (32 bits hauts). flags 1 : corps compris, 0 : vetements seulement.
std::vector<uint64_t> pieces(uint32_t c, int flags) {
    std::vector<uint64_t> out;
    alignas(16) uint64_t buf[4] = {};
    if (!safe<bool>(id::OUTFIT_LIST, c, reinterpret_cast<uint64_t>(buf), flags)) return out;
    const uint64_t arr = buf[0];
    if (!arr || !readable(arr, 0x28)) return out;
    const uint32_t n = rd32(arr + 8);
    if (n > 256 || (n && !readable(arr + 0x28, size_t(n) * 8))) return out;
    for (uint32_t i = 0; i < n; ++i)
        if (const uint64_t it = rd64(arr + 0x28 + i * 8ull); uint32_t(it)) out.push_back(it);
    return out;
}
bool wornBy(const Ped& p, std::vector<uint64_t>* all, std::vector<uint64_t>* clothes) {
    if (!exists(p)) return false;
    const uint32_t c = safe<uint32_t>(id::OUTFIT_NEW);
    if (!valid(c)) return false;
    if (safe<bool>(id::OUTFIT_FROM_PED, p, c)) *all = pieces(c, 1), *clothes = pieces(c, 0);
    safe<void>(id::OUTFIT_FREE, c);
    return all->size() >= 3;  // moins que ca : lu trop tot, on ne touche a rien
}

// Attend la fin d'une tache du jeu. late : elle tourne encore, il ne faut rien liberer.
bool finish(uint64_t task, bool* late) {
    if (!readable(task, 0x40)) return false;
    uint64_t holder[4] = {};
    reinterpret_cast<vspawn::PinFn>(vspawn::g_imgLo + vspawn::kPinRva)(holder, reinterpret_cast<void*>(task));
    if (!uint32_t(holder[0])) return false;
    for (int f = 0; f < 600; ++f) {
        const uint64_t at = vspawn::resolveStrong(uint32_t(holder[0]));
        if (at && readable(at, 0x40)) {
            const uint64_t* q = reinterpret_cast<const uint64_t*>(at);
            const uint32_t st = uint32_t((q[2] >> 16) & 0xFF);
            const bool ok = st == 5 && q[4] == 0;
            if (st >= 5) {
                reinterpret_cast<vspawn::PinFn>(vspawn::g_imgLo + vspawn::kUnpinRva)(holder, nullptr);
                return ok;
            }
        }
        WAIT(0);
    }
    *late = true;
    return false;
}

// Habille p : `base` (corps compris), puis jusqu'a `want` pieces de `extra`, dans l'ordre (le jeu refuse celles qui ne lui vont pas).
// Rien ne change si moins de `least` pieces passent. Attend le jeu : fibre longue seulement.
bool dress(const Ped& p, const std::vector<uint64_t>& base, const std::vector<uint64_t>& extra, int want, int least) {
    std::string why;
    if (!vspawn::ready(&why)) return false;
    auto token = [] {
        const uint64_t prog = vspawn::currentProgram();
        return prog ? vspawn::tokenFor(prog, kTask) : 0u;
    };
    const uint32_t t1 = token(), c = t1 ? safe<uint32_t>(id::OUTFIT_NEW) : 0;
    if (!valid(c)) return logf("tenue : le jeu n'est pas pret"), false;
    int kept = 0, added = 0;
    for (uint64_t it : base) kept += safe<bool>(id::OUTFIT_PUT, c, it);
    for (uint64_t it : extra)
        if (added < want) added += safe<bool>(id::OUTFIT_PUT, c, it);
    bool late = false, ok = kept >= int(base.size()) - 2 && added >= least;
    if (ok) ok = finish(safe<uint64_t>(id::OUTFIT_LOAD, c, 0, uint64_t(t1)), &late);
    const uint32_t t2 = ok && alive(p) ? token() : 0;
    if (ok) ok = t2 && finish(safe<uint64_t>(id::OUTFIT_DRESS, p, c, 0, uint64_t(t2)), &late);
    if (!late) safe<void>(id::OUTFIT_FREE, c);
    logf("tenue : %d/%zu gardee(s), %d ajoutee(s) : %s", kept, base.size(), added, ok ? "habille" : late ? "trop long" : "refuse");
    return ok;
}

// Lecture de la memoire du jeu, sans jamais toucher une page absente.
struct Peek {
    uint64_t lo = 0, hi = 0;
    bool ok(uint64_t at, size_t len) {
        if (at < 0x10000 || at + len > 0x7FFFFFFE0000ull) return false;
        for (uint64_t p = at; p < at + len; p = hi) {
            if (p >= lo && p < hi) continue;
            MEMORY_BASIC_INFORMATION m;
            if (!VirtualQuery(reinterpret_cast<void*>(p), &m, sizeof(m)) || m.State != MEM_COMMIT || (m.Protect & PAGE_GUARD) || !(m.Protect & 0xEE)) return false;
            lo = uint64_t(m.BaseAddress), hi = lo + m.RegionSize;
        }
        return true;
    }
    template <class T>
    T get(uint64_t at) {
        T v{};
        if (ok(at, sizeof(T))) memcpy(&v, reinterpret_cast<void*>(at), sizeof(T));
        return v;
    }
};

constexpr uint32_t kMasks = 0x7505EF42u, kBandanas = 0xB8F8D0AEu;                                  // genres de piece
constexpr uint32_t kBalaclava = 0xE22A77DCu, kFacemask = 0xAA25D3FEu, kBandana = 0xB99973F7u;      // etiquettes
std::vector<std::pair<int, uint64_t>> g_masks;  // (note, piece), les vraies cagoules d'abord

void readMasks() {
    std::string why;
    if (!vspawn::ready(&why)) return;
    const uint64_t t0 = now(), img = vspawn::g_imgLo;
    Peek m;
    // ces instructions du jeu lisent la table : si elles ont bouge, ce n'est plus le meme jeu
    static const struct {
        uint32_t rva;
        uint8_t code[7];
    } kProof[] = {{0x011D6061, {0x0f, 0xb7, 0x15, 0x98, 0x07, 0x98, 0x09}}, {0x011D606D, {0x4c, 0x8b, 0x05, 0x84, 0x07, 0x98, 0x09}},
                  {0x041A8CA2, {0x48, 0x8b, 0x0d, 0x67, 0x60, 0x85, 0x05}}, {0x03E46589, {0x48, 0x8b, 0x35, 0x30, 0x01, 0xd1, 0x06}}};
    for (const auto& s : kProof)
        if (!m.ok(img + s.rva, 7) || memcmp(reinterpret_cast<void*>(img + s.rva), s.code, 7) != 0) return logf("masques : table des vetements introuvable");
    const uint64_t table = m.get<uint64_t>(img + 0x0AB566C0), recs = m.get<uint64_t>(table + 0x10), groups = m.get<uint64_t>(table + 0x20);
    const uint32_t n = m.get<uint32_t>(table + 0x18) & 0x0FFFFFFF;
    if (m.get<uint8_t>(table + 0x28) != 1 || !n || (n & (n - 1)) || n > 65536) return logf("masques : table des vetements illisible");
    std::unordered_map<uint32_t, uint64_t> all;  // nom -> fiche
    for (uint32_t g = 0; g < n; ++g) {
        const uint64_t at = groups + g * 0xD0ull;
        if (!m.ok(at, 0xD0)) continue;
        for (int i = 0; i < 16; ++i) {
            if (m.get<uint8_t>(at + i) >= 0x80) continue;  // case vide
            const uint32_t name = m.get<uint32_t>(at + 0x10 + 12 * i), index = m.get<uint32_t>(at + 0x14 + 12 * i);
            const uint64_t rec = recs + index * 0x58ull;
            if (index < n * 16 && m.get<uint32_t>(rec) == name) all[name] = rec;
        }
    }
    auto parent = [&](uint64_t rec) {
        const auto it = all.find(m.get<uint32_t>(rec + 0x04));
        return it == all.end() ? 0ull : it->second;
    };
    auto kindOf = [&](uint64_t rec) {
        for (int up = 0; rec && up < 8; ++up, rec = parent(rec))
            if (const uint32_t k = m.get<uint32_t>(rec + 0x18)) return k;
        return 0u;
    };
    for (const auto& [name, first] : all) {
        const uint32_t kind = kindOf(first);
        if ((kind != kMasks && kind != kBandanas) || name == 0x8D68149Du || name == 0xDC0F0754u) continue;  // ces deux-la sont des modeles vides
        int score = kind == kMasks ? 80 : 60;
        uint32_t dflt = 0;
        std::vector<uint32_t> variants;
        uint64_t rec = first;
        for (int up = 0; rec && up < 8 && kindOf(rec) == kind; ++up, rec = parent(rec)) {  // sa fiche, puis celles dont elle herite
            const uint32_t nv = m.get<uint32_t>(rec + 0x0C);
            const uint64_t vars = m.get<uint64_t>(rec + 0x10), props = m.get<uint64_t>(rec + 0x30);
            for (uint32_t i = 0; vars && nv <= 256 && i < nv; ++i)
                if (const uint32_t v = m.get<uint32_t>(vars + i * 0xB8ull); v && v != 0xE8CDDF6Bu) variants.push_back(v);
            const uint16_t np = m.get<uint16_t>(rec + 0x38);
            for (int i = 0; props && np <= 64 && i < np; ++i) {
                const uint64_t q = props + i * 24ull, vals = m.get<uint64_t>(q + 16);
                const uint32_t count = std::min(m.get<uint32_t>(q + 12), 12u);
                if (!vals) continue;
                if (!dflt && count && m.get<uint32_t>(q) == 0x1C65C1AAu) dflt = m.get<uint32_t>(vals);  // variante par defaut
                for (uint32_t j = 0; j < count; ++j) {
                    const uint32_t w = m.get<uint32_t>(vals + 4ull * j);
                    score = std::max(score, w == kBalaclava ? 100 : w == kFacemask ? 90 : w == kBandana ? 70 : 0);
                }
            }
        }
        if (variants.empty()) continue;
        auto has = [&](uint32_t v) { return std::find(variants.begin(), variants.end(), v) != variants.end(); };
        const uint32_t v = has(dflt) ? dflt : has(0x44E21C90u) ? 0x44E21C90u : variants.front();
        g_masks.push_back({score, (uint64_t(v) << 32) | name});
    }
    std::sort(g_masks.begin(), g_masks.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first > b.first : a.second < b.second; });
    logf("masques : %zu dans le jeu (%zu vetements lus, %llu ms)", g_masks.size(), all.size(), (unsigned long long)(now() - t0));
}

std::vector<std::pair<Ped, std::vector<uint64_t>>> g_before;  // tenue d'avant le masque

bool maskOn(const Ped& p, int pick) {
    std::vector<uint64_t> all, clothes, tries;
    if (!wornBy(p, &all, &clothes)) return false;
    size_t full = 0;
    while (full < g_masks.size() && g_masks[full].first >= 80) ++full;  // les masques entiers, sinon les bandanas
    const size_t top = full ? full : g_masks.size();
    for (size_t i = 0; i < std::min<size_t>(top, 14); ++i) tries.push_back(g_masks[(size_t(pick) + i) % top].second);
    for (size_t i = top; i < g_masks.size() && tries.size() < 20; ++i) tries.push_back(g_masks[i].second);
    if (!dress(p, all, tries, 1, 1)) return false;
    g_before.erase(std::remove_if(g_before.begin(), g_before.end(), [&](const auto& b) { return b.first == p || !exists(b.first); }), g_before.end());
    g_before.push_back({p, all});
    return true;
}
bool masked(const Ped& p) {
    for (const auto& b : g_before)
        if (b.first == p) return true;
    return false;
}
bool maskOff(const Ped& p) {
    for (size_t i = 0; i < g_before.size(); ++i)
        if (g_before[i].first == p) {
            const std::vector<uint64_t> was = g_before[i].second;
            g_before.erase(g_before.begin() + long(i));
            return dress(p, was, {}, 0, 0);
        }
    return false;
}
// Met les vetements de `from` (son corps reste le sien).
bool sameAs(const Ped& p, const Ped& from) {
    std::vector<uint64_t> all, clothes, fromAll, fromClothes;
    if (!wornBy(p, &all, &clothes) || !wornBy(from, &fromAll, &fromClothes) || fromClothes.empty()) return false;
    std::vector<uint64_t> body;
    for (uint64_t it : all)
        if (std::find(clothes.begin(), clothes.end(), it) == clothes.end()) body.push_back(it);
    return body.size() >= 2 && dress(p, body, fromClothes, int(fromClothes.size()), std::max(1, int(fromClothes.size()) * 6 / 10));
}

}  // namespace outfit

bool outfitReady() {
    static int known = -1;
    if (known < 0) {
        std::string why;
        known = vspawn::ready(&why);
        for (uint64_t f : {id::OUTFIT_NEW, id::OUTFIT_FREE, id::OUTFIT_FROM_PED, id::OUTFIT_LIST, id::OUTFIT_PUT, id::OUTFIT_LOAD, id::OUTFIT_DRESS})
            known = known && nativeExists(f);
    }
    return known == 1;
}
bool masksKnown() {
    static bool read = false;
    if (!read && outfitReady()) read = true, outfit::readMasks();
    return !outfit::g_masks.empty();
}
