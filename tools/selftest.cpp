// Test hors jeu : peripheriques, voix, synthese, micro (1 s, rien n'est garde), JSON.
#include "../src/tts.h"
#include <cstdio>
using namespace lv;
int main() {
    SetConsoleOutputCP(CP_UTF8);
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    for (bool cap : {true, false}) {
        auto d = listDevices(cap);
        printf("%s : %zu\n", cap ? "micros" : "sorties", d.size() - 1);
        for (size_t i = 1; i < d.size(); ++i) printf("  - %s\n", d[i].name.c_str());
    }
    auto voices = listVoices();
    printf("voix : %zu\n", voices.size());
    int k = 0;
    for (auto& v : voices) {
        printf("  - %s lang=%04X %s\n", v.name.c_str(), v.lang, v.male ? "homme" : "femme");
        auto pcm = synthesize(v, v.lang == 0x40C ? "Bonjour, je m'appelle comme \xC3\xA7" "a. Qu'est-ce que tu veux ?" : "Hello, what do you want?", 0, 0);
        printf("      synthese : %.2f s\n", pcm.size() / double(kTtsRate));
        auto w = wavBytes(pcm, kTtsRate);
        char fn[64]; snprintf(fn, 64, "tools\\voix-%d.wav", k++);
        if (FILE* f = fopen(fn, "wb")) fwrite(w.data(), 1, w.size(), f), fclose(f);
    }
    Capture c;
    if (c.start(L"")) {
        float pk = 0; for (int i = 0; i < 100; ++i) { Sleep(10); pk = std::max(pk, c.level()); }
        auto s = c.stop();
        printf("micro : %.2f s a 16 kHz, crete %.3f\n", s.size() / 16000.0, pk);
    } else printf("micro : %s\n", c.error().c_str());
    Json j; bool ok = parseJson("{\"a\":[1,2,{\"b\":\"\\u00e9t\\u00e9\"}],\"c\":true}", j);
    printf("json : %s %s\n", ok ? "ok" : "ECHEC", j["a"][2]["b"].str().c_str());
    std::string key = "AIza-test"; printf("dpapi : %s\n", unprotect(protect(key)) == key ? "ok" : "ECHEC");
    return 0;
}
