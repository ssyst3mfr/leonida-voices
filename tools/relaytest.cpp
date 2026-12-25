// Essai hors jeu du passage par Leonida Voices Setup : le vrai client Gemini du mod, en direct puis par le setup.
// LV_INI = l'ini du mod (cle, jamais affichee).
#include "../src/llm.h"
#include "../src/audio.h"
#include "inipath.h"
#include <cstdio>
using namespace lv;
int main() {
    SetConsoleOutputCP(CP_UTF8);
    wchar_t b[4096];
    GetPrivateProfileStringW(L"ai", L"gemini_key", L"", b, 4096, iniPath().c_str());
    const std::string key = unprotect(narrow(b));
    printf("cle : %s\n", key.empty() ? "ABSENTE" : "presente");
    const bool up = relayHello();
    printf("setup ouvert : %s\n", up ? "oui" : "NON");
    for (int k = 0; k < 8; ++k) {  // en direct, par le setup, en direct...
        g_relayUp = up && k % 2;
        const ULONGLONG t = GetTickCount64();
        const Reply r = askGemini(key, kGeminiModels[0], systemPrompt(true, 0), {}, "CTX 21:40 Sat. Place Little Haiti. YOU Marco, man, friendly, mood calm.", nullptr, "salut, tu vas bien ?", allActs());
        printf("%s : %s en %llu ms\n", g_relayUp ? "par le setup" : "en direct   ", r.ok ? ("OK \"" + r.say + "\"").c_str() : ("ECHEC " + r.error).c_str(), GetTickCount64() - t);
    }
    g_relayUp = up;
    if (g_relayUp) {
        const TtsResult t = geminiSpeak(key, "Kore", "Salut, ça va ?", "");
        printf("voix Gemini par le setup : %s\n", t.ok ? "OK" : t.error.c_str());
    }
    return 0;
}
