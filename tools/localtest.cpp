// Essai hors jeu du client du service local : le vrai local_service.inc (lancement par pythonw, /health, preparation
// des voix) puis un tour /turn avec la vraie consigne du mod, lu en flux comme dans local.inc.
// Usage : localtest.exe voix.wav [dossier de sortie] [groq]
// LV_INI = l'ini du mod (cles) ; LV_HOME et LV_PORT : un autre service que celui de l'ini.
#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <functional>
#include <map>
#include <mutex>

#include "../src/audio.h"
#include "../src/llm.h"
#include "../src/persona.h"

using namespace lv;

struct Config {
    bool enabled = true, french = true;
    int voiceMode = 2, volume = 90;
} C;
#include "inipath.h"
const std::wstring kIni = iniPath();
std::wstring g_dir = L".";
const char* T3(const char*, const char* fr, const char*) { return fr; }
const char* langCode() { return "fr"; }
int voiceMode() { return C.voiceMode; }
std::wstring iniStr(const wchar_t* sec, const wchar_t* key, const wchar_t* def = L"") {
    wchar_t b[4096];
    if (!wcscmp(key, L"home") && GetEnvironmentVariableW(L"LV_HOME", b, 4096)) return b;
    GetPrivateProfileStringW(sec, key, def, b, 4096, kIni.c_str());
    return b;
}
int iniInt(const wchar_t* sec, const wchar_t* key, int def) {
    wchar_t b[16];
    if (!wcscmp(key, L"port") && GetEnvironmentVariableW(L"LV_PORT", b, 16)) return _wtoi(b);
    return int(GetPrivateProfileIntW(sec, key, def, kIni.c_str()));
}
void logf(const char* f, ...) {
    va_list ap;
    va_start(ap, f);
    printf("  [log] ");
    vprintf(f, ap);
    printf("\n");
    va_end(ap);
}
std::string fmt(const char* f, ...) {
    char b[1024];
    va_list ap;
    va_start(ap, f);
    vsnprintf(b, sizeof(b), f, ap);
    va_end(ap);
    return b;
}
uint64_t now() { return GetTickCount64(); }
void spawnTask(std::function<void()> f) { f(); }
std::string g_key;
std::string apiKey() { return g_key; }
std::map<std::string, std::string> g_voiceIds;
std::mutex g_voiceM;
Player g_player;

#include "../src/local_service.inc"

int main(int argc, char** argv) {
    SetConsoleOutputCP(CP_UTF8);
    if (argc < 2) return printf("usage : localtest voix.wav [sortie]\n"), 1;
    const std::string out = argc > 2 ? argv[2] : ".";
    g_key = unprotect(narrow(iniStr(L"ai", L"gemini_key")));
    {  // voix Gemini deja creees (meme normalisation que le mod)
        wchar_t buf[16384];
        const DWORD n = GetPrivateProfileSectionW(L"voices_fr", buf, 16384, kIni.c_str());
        for (const wchar_t* q = buf; q < buf + n && *q; q += wcslen(q) + 1) {
            const std::wstring line = q;
            const size_t eq = line.find(L'=');
            std::string k = narrow(line.substr(0, eq));
            bool oldMid = false;
            if (std::count(k.begin(), k.end(), '_') == 2) oldMid = k.back() == 'm', k.erase(k.rfind('_'));
            if (!g_voiceIds.count("fr:" + k) || oldMid) g_voiceIds["fr:" + k] = narrow(line.substr(eq + 1));
        }
    }
    printf("%zu voix Gemini connues\n", g_voiceIds.size());
    const uint64_t t0 = now();
    for (int i = 0; i < 200 && g_svc != SvcReady; ++i) {
        svcCheck();
        if (g_svc == SvcFailed) return printf("ECHEC : %s\n", svcInfoText().c_str()), 1;
        Sleep(3000);
    }
    printf("service pret en %llu s : %s\n", (unsigned long long)((now() - t0) / 1000), svcInfoText().c_str());
    for (int i = 0; i < 90 && !cpuEdition() && (!g_svcWarm || svcInfoText().find("(+") != std::string::npos || g_svcVoices < 28); ++i) Sleep(2000), svcCheck();
    printf("voix pretes en %llu s : %s\n", (unsigned long long)((now() - t0) / 1000), svcInfoText().c_str());

    FILE* f = fopen(argv[1], "rb");
    if (!f) return printf("wav introuvable\n"), 1;
    std::vector<uint8_t> wav;
    for (int c; (c = fgetc(f)) != EOF;) wav.push_back(uint8_t(c));
    fclose(f);
    const std::string ctx = "CTX 21:40 Sat, raining. Place Little Haiti. YOU Marco, man, young hip-hop kid, friendly, laid-back, $85, mood calm, trust 2, "
                            "fear 0, was stand_smoke. PLAYER man 2m, unarmed, cash $1200, has a map waypoint. CARS 1 8m ahead empty.";
    const std::string body = geminiBody(systemPrompt(true, 0), {}, ctx, nullptr, "%%HEARD%%", kGeminiModels[0], allActs());
    std::string models;
    for (int k = 0; k < 3; ++k) models += std::string(k ? "," : "") + "{\"id\":" + jstr(kGeminiModels[k].id) + ",\"thinking\":" + jstr(kGeminiModels[k].thinking) + "}";
    const bool groq = argc > 3 && !strcmp(argv[3], "groq");
    if (groq) models = "{\"provider\":\"groq\",\"id\":\"qwen/qwen3.8-27b\"}";
    const std::string req = "{\"key\":" + jstr(g_key) + ",\"groq_key\":" + jstr(groq ? unprotect(narrow(iniStr(L"ai", L"groq_key"))) : "") + ",\"lang\":\"fr\",\"voice\":\"fr_haitian_m\",\"sex\":\"m\",\"body\":" + jstr(body) +
                            ",\"models\":[" + models + "],\"wav\":\"" + base64(wav.data(), wav.size()) + "\"}";
    for (int round = 0; round < 2; ++round) {
        const uint64_t t = now();
        int k = 0;
        const HttpResult h = localHttp(L"POST", L"/turn", req, 45000, [&](const std::string& line) {
            Json e;
            if (!parseJson(line, e)) return printf("  ligne illisible (%zu car.)\n", line.size()), true;
            const std::string ty = e["t"].str();
            const double s = double(now() - t) / 1000.0;
            if (ty == "sentence") {
                std::vector<int16_t> pcm;
                int rate = 0;
                const std::vector<uint8_t> w = unbase64(e["wav"].str());
                const bool ok = wavToPcm(w, pcm, rate);
                printf("%6.2fs phrase %d [%s %d ms, %.1f s a %d Hz, wav %s] %s\n", s, ++k, e["engine"].str().c_str(), int(e["ms"].num()),
                       rate ? double(pcm.size()) / rate : 0.0, rate, ok ? "ok" : "ILLISIBLE", e["text"].str().c_str());
                if (FILE* o = fopen((out + "\\cpp-tour" + std::to_string(round) + "-" + std::to_string(k) + ".wav").c_str(), "wb")) fwrite(w.data(), 1, w.size(), o), fclose(o);
            } else if (ty == "final") {
                Reply r = parseReplyJson(e["text"].str());
                printf("%6.2fs fin : ok=%d modele %d, %d+%d tokens, act=%s mood=%s say=%s\n", s, r.ok, int(e["model"].num()), int(e["inTokens"].num()),
                       int(e["outTokens"].num()), r.act.c_str(), r.mood.c_str(), r.say.c_str());
            } else {
                printf("%6.2fs %s : %s\n", s, ty.c_str(), (e["text"].str() + e["msg"].str()).c_str());
            }
            return true;
        });
        if (!h.error.empty()) printf("erreur HTTP : %s\n", h.error.c_str());
    }
    // interruption : un tour qu'on coupe a la premiere phrase, puis /cancel
    {
        const uint64_t t = now();
        localHttp(L"POST", L"/turn", req, 45000, [&](const std::string& line) {
            Json e;
            parseJson(line, e);
            printf("%6.2fs coupe apres : %s\n", double(now() - t) / 1000.0, e["t"].str().c_str());
            return e["t"].str() != "sentence";
        });
        const HttpResult c = localHttp(L"POST", L"/cancel", "{}", 2000);
        printf("cancel : HTTP %d %s\n", c.status, c.body.c_str());
    }
    return 0;
}
