// The voice the game itself gave a ped, read only: its class tells which accents fit. Addresses, class table and what each class sounds
// like: heavy-chassis (issue #1), for 1.0.2.1. Checked against the game's code; on another build the model name alone decides, as before.
#include "voice_classes.inc"

namespace gamevoice {
struct VoiceClass {
    uint32_t hash;
    char sex, age;        // 'm' / 'f'; 'y' young, 'o' older, 0 = says nothing
    const char* label;    // for the log
    const char* accents;  // "accent=weight ...", empty = says nothing about the accent
};
// Same order as CLASSES in tools/gen_voice_classes.py.
const VoiceClass kVoiceClasses[] = {
    {0x900743E9u, 'm', 0, "general", ""},
    {0x7E280129u, 'm', 0, "latino, street", "latino=60 cuban=40"},
    {0xEB76DBBFu, 'm', 0, "black, Miami", "american=35 haitian=30 jamaican=15 african=10 antillais=10"},
    {0xC6DCE8B5u, 'f', 0, "latina", "latino=60 cuban=40"},
    {0xEF43EB37u, 'm', 0, "police, security", ""},
    {0xE3BE0CFCu, 'f', 'y', "young, Miami", ""},
    {0x88065327u, 'f', 'o', "older, shop", ""},
    {0x25DD20AAu, 'f', 'y', "beach, party", ""},
    {0x034288C4u, 'm', 'o', "deep, older", ""},
    {0xE434C81Au, 'm', 0, "upscale, shop", ""},
    {0x5476436Fu, 'm', 0, "rural", "southern=100"},
    {0x9181B918u, 'f', 0, "black, Miami", "american=35 haitian=30 jamaican=15 african=10 antillais=10"},
    {0x7D441B46u, 'f', 'y', "club", ""},
    {0xAE667644u, 'f', 0, "rural", "southern=100"},
    {0x8284273Au, 'm', 0, "special", ""},
    {0xA16C3E7Cu, 'f', 0, "misc", ""},
    {0x30271424u, 'f', 0, "misc", ""},
    {0xC03C19C1u, 0, 0, "misc", ""},
    {0x01D27A98u, 0, 0, "misc", ""},
    {0xB4E5FE07u, 0, 0, "misc", ""},
};

const VoiceClass* classOf(uint32_t voice) {
    const GameVoice* e = std::end(kGameVoices);
    const GameVoice* it = std::lower_bound(std::begin(kGameVoices), e, voice, [](const GameVoice& v, uint32_t h) { return v.hash < h; });
    return it != e && it->hash == voice && it->cls < std::size(kVoiceClasses) ? &kVoiceClasses[it->cls] : nullptr;
}

int weightOf(const char* accents, const char* id) {
    const std::string all = std::string(" ") + accents, key = std::string(" ") + id + "=";
    const size_t at = all.find(key);
    return at == std::string::npos ? 0 : atoi(all.c_str() + at + key.size());
}

// Accent weights of a ped: those of its model, kept to what its voice class allows. The class alone when the two have nothing in common.
void mixAccents(const VoiceClass* c, int (&w)[std::size(kAccentIds)]) {
    if (!c || !*c->accents) return;
    int both[std::size(kAccentIds)], sum = 0;
    for (size_t k = 0; k < std::size(kAccentIds); ++k) sum += both[k] = w[k] * weightOf(c->accents, kAccentIds[k]);
    for (size_t k = 0; k < std::size(kAccentIds); ++k) w[k] = sum ? both[k] : weightOf(c->accents, kAccentIds[k]);
}

constexpr uint64_t kPedEntityRva = 0x0526E340;     // entity* (const 16-byte ped reference*), same as wallet.h
constexpr uint64_t kSpeechEntityRva = 0x00A60AF0;  // void* (ped entity*, uint32 component)
constexpr uint64_t kMetaHashRva = 0x02A94B70;      // uint32 (voice meta*)
constexpr uint32_t kSpeechComponent = 8;
constexpr uint64_t kVoiceStateSlot = 0x48, kMetaOff = 0x20;  // speech entity vtable -> its voice state, whose +0x20 is the voice meta

struct Sig { uint64_t rva; uint8_t b[12]; };
const Sig kSigs[] = {
    {kPedEntityRva, {0x56, 0x48, 0x83, 0xEC, 0x20, 0xE8, 0x86, 0x8F, 0x1C, 0xFB, 0x48, 0x85}},
    {kSpeechEntityRva, {0x48, 0x83, 0xEC, 0x28, 0xE8, 0xE7, 0x00, 0x00, 0x00, 0x48, 0x8D, 0x48}},
    {kMetaHashRva, {0x48, 0x85, 0xC9, 0x74, 0x15, 0x8B, 0x41, 0x08, 0x8D, 0x04, 0xC0, 0x89}},
};
int g_state = 0;  // 0 not checked, 1 usable, -1 off
uint64_t g_base = 0;

bool ready() {
    if (g_state) return g_state > 0;
    g_state = -1;
    g_base = reinterpret_cast<uint64_t>(getGameBase());
    const uint32_t pe = g_base ? rd32(g_base + 0x3C) : 0;
    if (pe < 0x40 || pe > 0x1000 || rd32(g_base + pe + 8) != 1794606036u) {
        logf("voix du jeu : lecture coupee, pas la version 1.0.2.1");
        return false;
    }
    for (const Sig& s : kSigs)
        if (!readable(g_base + s.rva, 12) || memcmp(reinterpret_cast<const void*>(g_base + s.rva), s.b, 12) != 0) {
            logf("voix du jeu : lecture coupee, code different en %08X", unsigned(s.rva));
            return false;
        }
    g_state = 1;
    return true;
}

// No C++ objects in here (SEH). False = fault.
bool guardedHash(const Ped* ref, uint32_t* out) {
    *out = 0;
    __try {
        const uint64_t ped = reinterpret_cast<uint64_t(__fastcall*)(const Ped*)>(g_base + kPedEntityRva)(ref);
        if (!ped) return true;
        const uint64_t speech = reinterpret_cast<uint64_t(__fastcall*)(uint64_t, uint32_t)>(g_base + kSpeechEntityRva)(ped, kSpeechComponent);
        if (!speech) return true;
        const uint64_t getState = *reinterpret_cast<const uint64_t*>(*reinterpret_cast<const uint64_t*>(speech) + kVoiceStateSlot);
        const uint64_t state = reinterpret_cast<uint64_t(__fastcall*)(uint64_t)>(getState)(speech);
        if (!state) return true;
        const uint64_t meta = *reinterpret_cast<const uint64_t*>(state + kMetaOff);
        if (meta) *out = reinterpret_cast<uint32_t(__fastcall*)(uint64_t)>(g_base + kMetaHashRva)(meta);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

// The class of this ped's own voice, or null (other build, no voice yet, voice out of the table, class of the other sex).
// *none: it has no voice (yet).
const VoiceClass* read(const Ped& p, bool male, bool* none = nullptr) {
    if (none) *none = false;
    if (!ready()) return nullptr;
    alignas(16) const Ped ref = p;
    uint32_t hash = 0;
    if (!guardedHash(&ref, &hash)) {
        g_state = -1;
        logf("voix du jeu : lecture coupee apres une erreur");
        return nullptr;
    }
    if (none) *none = !hash;
    const VoiceClass* c = hash ? classOf(hash) : nullptr;
    const bool wrong = c && c->sex && (c->sex == 'm') != male;
    logf("voix du jeu : %08X, famille %s%s", hash, c ? c->label : !hash ? "aucune (pas encore de voix)" : "inconnue", wrong ? " (autre sexe, ignoree)" : "");
    return wrong ? nullptr : c;
}
}  // namespace gamevoice
