// Don d'armes et creation de personnages par les fonctions internes du jeu (build 1.0.2.1).
// Repris tel quel du mode zombie Leonida Undead (src/zombie.cpp, meme auteur ; methode Kerosene, MIT) :
// vspawn::giveItemRaw / vspawn::ped, puis giveWeapon. Les fonctions qui attendent (WAIT) tournent dans une fibre de script.
#pragma once
// Requiert avant l'inclusion : readable(), rd64(), rd32(), logf(), fmt(), joaat(), id::*.
namespace vspawn {
constexpr uint32_t kBuild = 1794606036u;
constexpr uint64_t kPinRva = 0x381A110, kUnpinRva = 0x205D410;
constexpr uint64_t kVehicleTask = 0xB160382E3F59FF92ull, kPedTask = 0x50C400F33D4A0D55ull;
constexpr int kMaxFrames = 300;
constexpr int kGiveFrames = 90;

uint64_t g_imgLo = 0, g_imgHi = 0;
int g_slot = -1;

bool imageRange() {
    if (g_imgHi) return true;
    const uint64_t base = reinterpret_cast<uint64_t>(getGameBase());
    if (!readable(base, 0x400)) return false;
    const uint32_t pe = rd32(base + 0x3C);
    const uint32_t size = rd32(base + pe + 0x18 + 0x38);
    if (!size) return false;
    g_imgLo = base;
    g_imgHi = base + size;
    return true;
}
bool inImage(uint64_t p) { return p >= g_imgLo && p < g_imgHi; }
uint64_t blockAt(int slot) { return rd64(__readgsqword(0x58) + uint64_t(slot) * 8); }

uint64_t programVia(int slot) {
    const uint64_t blk = blockAt(slot);
    const uint64_t ctx = blk ? rd64(blk + 0x1478) : 0;
    const uint64_t vt = ctx && readable(ctx, 8) ? rd64(ctx) : 0;
    const uint64_t f4 = vt && inImage(vt) ? rd64(vt + 0x20) : 0;
    if (!f4 || !inImage(f4)) return 0;
    const uint64_t prog = reinterpret_cast<uint64_t (*)(uint64_t)>(f4)(ctx);
    const uint32_t count = prog ? rd32(prog + 0x144) : 0;
    return (count > 0 && count <= 64 && readable(rd64(prog + 0x148), 24)) ? prog : 0;
}

uint64_t currentProgram() {
    if (!imageRange()) return 0;
    if (g_slot >= 0)
        if (uint64_t p = programVia(g_slot)) return p;
    for (int k = 0; k < 128; ++k)
        if (uint64_t p = programVia(k)) {
            if (k != g_slot) logf("spawn: emplacement TLS du jeu = %d", k);
            g_slot = k;
            return p;
        }
    return 0;
}

uint32_t tokenFor(uint64_t prog, uint64_t typeHash) {
    static uint64_t cProg = 0, cHash = 0;
    static uint32_t cTok = 0;
    if (prog == cProg && typeHash == cHash) return cTok;
    const uint64_t tab = rd64(prog + 0x148);
    const uint32_t count = rd32(prog + 0x144);
    for (uint32_t i = 0; i < count && i < 64; ++i) {
        const uint64_t e = tab + i * 24ull;
        if (!readable(e, 24)) break;
        const uint64_t recs = rd64(rd64(e) + 0x30);
        const uint32_t base = rd32(e + 0x10), end = rd32(e + 0x14);
        if (!recs || end <= base || end - base > 200000) continue;
        for (uint32_t first = base; first < end; first += 1024) {
            const uint32_t n = std::min<uint32_t>(1024, end - first);
            const uint64_t blk = recs + uint64_t(first - base) * 136;
            if (!readable(blk, size_t(n) * 136)) break;
            for (uint32_t t = 0; t < n; ++t)
                if (*reinterpret_cast<uint64_t*>(blk + uint64_t(t) * 136 + 0x10) == typeHash) {
                    cProg = prog, cHash = typeHash, cTok = first + t;
                    return cTok;
                }
        }
    }
    return 0;
}

uint64_t resolveStrong(uint32_t handle) {
    const uint64_t blk = blockAt(g_slot);
    const uint64_t heap = blk ? rd64(blk + 0x1470) : 0;
    if (!heap) return 0;
    const uint64_t slots = rd64(heap + 0x1610);
    const uint32_t stride = rd32(heap + 0x161C);
    if (!slots || !stride) return 0;
    return rd64(slots + uint64_t((handle >> 4) & 0xFFFFFF) * stride) & 0x00FFFFFFFFFFFFFFull;
}

using PinFn = void (*)(void*, void*);

bool ready(std::string* why) {
    if (getGameVersion() != kBuild) { *why = "build du jeu inconnue (seule la 1.0.2.1 est geree)"; return false; }
    if (!imageRange()) { *why = "image du jeu introuvable"; return false; }
    return true;
}

bool ped(uint64_t key, Vector3 pos, float heading, Ped* out, std::string* why) {
    *out = Entity{};
    if (!ready(why)) return false;
    const uint64_t prog = currentProgram();
    if (!prog) { *why = "aucun programme de script trouve"; return false; }
    const uint32_t token = tokenFor(prog, kPedTask);
    if (!token) { *why = "pas de type de tache ped"; return false; }
    uint64_t cells[14] = {key, 0, 0, 0, 1, 0, 1, 0, 0, static_cast<uint32_t>(-15793149), 1, 0, 0, token};
    memcpy(&cells[1], &pos, 16);
    memcpy(&cells[3], &heading, 4);
    nativeInit(id::VI_CREATE_PED_ASYNC);
    for (uint64_t c : cells) nativePush64(c);
    const uint64_t task = nativeCall()[0];
    if (!readable(task, 0x40)) { *why = "la native n'a rendu aucune tache"; return false; }
    uint64_t holder[4] = {};
    reinterpret_cast<PinFn>(g_imgLo + kPinRva)(holder, reinterpret_cast<void*>(task));
    const uint32_t handle = uint32_t(holder[0]);
    if (!handle) { *why = "tache non epinglee"; return false; }
    for (int frame = 0; frame < kMaxFrames; ++frame) {
        const uint64_t at = resolveStrong(handle);
        if (at && readable(at, 0x40)) {
            const uint64_t* q = reinterpret_cast<const uint64_t*>(at);
            if (((q[2] >> 16) & 0xFF) == 5) {
                const uint64_t err = q[4], a = q[5], b = q[6];
                reinterpret_cast<PinFn>(g_imgLo + kUnpinRva)(holder, nullptr);
                if (err) { *why = "le jeu a refuse"; return false; }
                out->a = a;
                out->b = b;
                if (!out->valid()) { *why = "tache finie sans entite"; return false; }
                vh::invoke<void>(id::SET_ENTITY_VISIBLE, *out, TRUE);  // la creation async le laisse invisible
                return true;
            }
        }
        WAIT(0);
    }
    *why = "pas fini a temps (laissee epinglee)";
    return false;
}

// VI_GIVE_ITEM_TO_PED_ASYNC (ped, bloc de 48 octets {guid 16, objet, nombre, raison, arrivee}, annulation, type).
bool giveItemRaw(const Ped& p, uint32_t item, uint64_t c3, uint64_t c4, uint64_t c5, std::string* why) {
    if (!ready(why)) return false;
    const uint64_t prog = currentProgram();
    if (!prog) { *why = "aucun programme de script trouve"; return false; }
    const uint32_t token = tokenFor(prog, kVehicleTask);
    if (!token) { *why = "pas de type de tache"; return false; }
    const uint64_t b[6] = {0, 0, item, c3, c4, c5};
    nativeInit(id::VI_GIVE_ITEM_TO_PED_ASYNC);
    nativePush64(p.a);
    nativePush64(p.b);
    for (uint64_t c : b) nativePush64(c);
    nativePush64(0);
    nativePush64(token);
    const uint64_t task = nativeCall()[0];
    if (!readable(task, 0x40)) { *why = "aucune tache rendue"; return false; }
    uint64_t holder[4] = {};
    reinterpret_cast<PinFn>(g_imgLo + kPinRva)(holder, reinterpret_cast<void*>(task));
    if (!uint32_t(holder[0])) return true;
    for (int frame = 0; frame < kGiveFrames; ++frame) {
        const uint64_t at = resolveStrong(uint32_t(holder[0]));
        const uint32_t st = at && readable(at, 0x40) ? uint32_t((reinterpret_cast<const uint64_t*>(at)[2] >> 16) & 0xFF) : 0;
        if (st >= 5) {
            reinterpret_cast<PinFn>(g_imgLo + kUnpinRva)(holder, nullptr);
            if (st != 5) *why = fmt("statut %u", st);
            return st == 5;
        }
        WAIT(0);
    }
    *why = "toujours en cours";
    return true;
}
}  // namespace vspawn

// ---------------------------------------------------------------------------------------------------------------
// Armes (methode Kerosene weapons.cpp : don par l'inventaire, retrait par classe de port)
// ---------------------------------------------------------------------------------------------------------------
constexpr uint64_t kGiveCount1 = 1ull | (0xFFFFFFFFull << 32);
constexpr uint64_t kGiveReason = 0xE4DF46D5ull << 32;    // joaat("default")
constexpr uint64_t kFitKeep = 0;                          // equipe s'il y a la place
constexpr uint64_t kFitSwapRemove = 1ull | (2ull << 32);  // sinon remplace une arme du meme type (retiree, pas jetee)

bool carried(const Ped& p, uint32_t w) { return vh::invoke<bool>(id::IS_PED_CARRYING_WEAPON, p, w); }
bool weaponValid(uint32_t w) { return vh::invoke<bool>(id::IS_WEAPON_VALID, w); }
bool isThrown(uint32_t w) { return vh::invoke<uint32_t>(id::GET_WEAPONTYPE_GROUP, w) == joaat("GROUP_THROWN"); }
uint32_t ammoType(const Ped& p, uint32_t w) { return vh::invoke<uint32_t>(id::GET_PED_AMMO_TYPE_FROM_WEAPON, p, w); }

void fillAmmo(const Ped& p, uint32_t w) {
    const uint32_t a = ammoType(p, w);
    if (!a) return;
    alignas(16) int mx[4] = {};
    vh::invoke<uint64_t>(id::GET_MAX_AMMO, p, reinterpret_cast<uint64_t>(mx), w);
    vh::invoke<void>(id::SET_PED_AMMO_BY_TYPE, p, a, mx[0] > 0 ? mx[0] : 9999, 0u);
}

void equip(const Ped& p, uint32_t w) { vh::invoke<void>(id::SET_CURRENT_PED_WEAPON, p, w, TRUE, 0, FALSE, FALSE, 0); }

bool giveOne(const Ped& p, uint32_t w, uint64_t fit) {
    std::string why;
    if (!vspawn::giveItemRaw(p, w, kGiveCount1, kGiveReason, fit, &why)) {
        logf("don %08X refuse: %s", w, why.c_str());
        return false;
    }
    for (int i = 0; i < 30 && !carried(p, w); ++i) WAIT(0);
    return carried(p, w);
}

// Donne une arme et la met en main. Faux si elle n'a pas pu etre portee.
bool giveWeapon(const Ped& p, uint32_t w, bool inHand) {
    if (!carried(p, w)) {
        if (!giveOne(p, w, kFitKeep)) {
            logf("don %08X : pas de place, remplacement d'une arme du meme type", w);
            giveOne(p, w, kFitSwapRemove);
        }
        if (!carried(p, w)) {
            logf("don %08X : echec", w);
            return false;
        }
    }
    fillAmmo(p, w);
    if (inHand) equip(p, w);
    return true;
}
