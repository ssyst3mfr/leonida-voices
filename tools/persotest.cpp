// Vrai appel de conversation avec la consigne du mod (texte tape, pas de voix) : tokens, format, qualite.
#include "../src/llm.h"
#include "inipath.h"
#include "../src/persona.h"
#include <cstdio>
using namespace lv;
int main(int argc, char** argv) {
    SetConsoleOutputCP(CP_UTF8);
    wchar_t b[4096];
    GetPrivateProfileStringW(L"ai", L"gemini_key", L"", b, 4096, iniPath().c_str());
    const std::string key = unprotect(narrow(b));
    std::string ctx = "CTX 21:40 Sat, raining. Place Little Haiti. YOU Marco, man, young hip-hop kid, friendly, laid-back, $85, mood calm, trust 2, fear 0, "
                            "was stand_smoke. PLAYER man 2m, holding Pistol .50, cash $1200, has a map waypoint. NEAR 1 woman 6m left; 2 cop man 14m behind. "
                            "CARS 1 8m ahead empty; 2 15m left driver. NEW: fill bio. RECENT gunshots nearby 20s ago.";
    const std::string marco = "Marco, man, young hip-hop kid";
    if (const char* you = getenv("LV_YOU")) ctx.replace(ctx.find(marco), marco.size(), you);  // un autre personnage
    if (const char* here = getenv("LV_HERE")) ctx += std::string(" HERE:") + here;  // actions possibles sur place (possible.inc)
    std::vector<Turn> hist;
    std::vector<const char*> lines = {"Suis-moi et tire sur tous les autres que tu vois.",
                           "Vole la caisse vide la-bas et emmene-moi au point GPS.",
                           "Protege-moi et appelle tes potes.",
                           "Arrete de tirer, et donne-moi 50 dollars.",
                           "Va menacer la meuf a gauche puis reviens me suivre.",
                           "Soigne-moi et file-moi des balles.",
                           "Fais sauter la voiture 2 et cours.",
                           "Repare ma caisse, lave-la et attends-moi dedans.",
                           "Montre-moi le chemin jusqu'a Little Cuba.",
                           "Bute le flic et apres on se casse au point GPS.",
                           "Danse pour moi.",
                           "Stop, reste ici et surveille le coin."};
    if (argc > 1) lines.assign(argv + 1, argv + argc);
    for (const char* said : lines) {
        Reply r = askGemini(key, kGeminiModels[0], systemPrompt(true, 0), hist, ctx, nullptr, said, allActs());
        const bool alone = getenv("LV_ONE") != nullptr;  // le premier modele seulement : les autres n'ont que 20 questions gratuites par jour
        for (int k = 1; !alone && !r.ok && k < 3 && (r.error.find("503") != std::string::npos || r.error.find("12002") != std::string::npos || r.error.find("429") != std::string::npos); ++k)
            r = askGemini(key, kGeminiModels[k], systemPrompt(true, 0), hist, ctx, nullptr, said, allActs());
        printf("> %s\n  ok=%d err=%s tokens %d+%d\n  say=%s\n  act=%s tgt=%d car=%d place=%s n=%d mood=%s\n", said, r.ok, r.error.c_str(), r.inTokens, r.outTokens,
               r.say.c_str(), r.act.c_str(), r.tgt, r.car, r.place.c_str(), r.n, r.mood.c_str());
        if (!r.bio.empty() || !r.note.empty()) printf("  bio=%s\n  note=%s\n", r.bio.c_str(), r.note.c_str());
        for (const Act& a : r.acts) printf("    - %s%s tgt=%d car=%d place=%s n=%d\n", a.name.c_str(), actParam(a.name) ? "" : " (INCONNUE)", a.tgt, a.car, a.place.c_str(), a.n);
        if (r.ok) hist.push_back({r.heard.empty() ? said : r.heard, r.raw});
    }
    printf("consigne : %zu caracteres\n", systemPrompt(true).size());
    return 0;
}
