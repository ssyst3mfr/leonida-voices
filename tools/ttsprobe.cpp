// Sonde de la synthese vocale Gemini avec la cle du mod (jamais affichee). Ecrit les WAV recus dans le dossier donne.
// ttsprobe <dossier sortie> <etape : tts | design | list>
#include "../src/llm.h"
#include "inipath.h"
#include <cstdio>
using namespace lv;
static std::string key() {
    wchar_t b[4096];
    GetPrivateProfileStringW(L"ai", L"gemini_key", L"", b, 4096, iniPath().c_str());
    return unprotect(narrow(b));
}
static const std::wstring H = L"generativelanguage.googleapis.com";
static void save(const std::string& dir, const char* name, const std::vector<uint8_t>& d) {
    std::string p = dir + "\\" + name;
    if (FILE* f = fopen(p.c_str(), "wb")) fwrite(d.data(), 1, d.size(), f), fclose(f);
}
static void showAudio(const HttpResult& h, const std::string& dir, const char* name) {
    Json j; parseJson(h.body, j);
    printf("HTTP %d\n", h.status);
    if (h.status != 200) { printf("%.600s\n", h.body.c_str()); return; }
    const Json& part = j["candidates"][size_t(0)]["content"]["parts"][size_t(0)];
    std::string mt = part["inlineData"]["mimeType"].str(), data = part["inlineData"]["data"].str();
    auto bytes = unbase64(data);
    printf("mimeType=%s octets=%zu debut=%.4s usage=%s\n", mt.c_str(), bytes.size(), bytes.size() >= 4 ? (const char*)bytes.data() : "",
           h.body.substr(h.body.find("usageMetadata") == std::string::npos ? 0 : h.body.find("usageMetadata"), 220).c_str());
    if (bytes.size() > 44) { uint32_t rate; uint16_t ch, bits; memcpy(&ch, &bytes[22], 2); memcpy(&rate, &bytes[24], 4); memcpy(&bits, &bytes[34], 2);
        printf("WAV : %u Hz, %u canal, %u bits, %.2f s\n", rate, ch, bits, (bytes.size() - 44) / double(rate * ch * bits / 8)); }
    save(dir, name, bytes);
}
int main(int argc, char** argv) {
    SetConsoleOutputCP(CP_UTF8);
    const std::string k = key(), dir = argc > 1 ? argv[1] : ".", step = argc > 2 ? argv[2] : "tts";
    if (k.empty()) { printf("pas de cle\n"); return 1; }
    const std::vector<std::wstring> hd = {L"Content-Type: application/json", L"x-goog-api-key: " + widen(k)};
    if (step == "tts") {
        std::string body = "{\"contents\":[{\"role\":\"user\",\"parts\":[{\"text\":" + jstr("Ouais, tranquille, je profite du soleil. Tu veux quoi, toi ?") +
            ",\"speech_metadata\":{\"style\":\"bored, a bit annoyed\"}}]}],\"generationConfig\":{\"responseModalities\":[\"AUDIO\"],\"speechConfig\":{\"voiceConfig\":{\"voice\":\"Algenib\"}}}}";
        showAudio(httpsPost(H, L"/v1beta/models/gemini-3.8-flash-lite-tts:generateContent", hd, body, 30000), dir, "tts-prebuilt.wav");
    } else if (step == "design") {
        const std::string prompt = argc > 3 ? argv[3] : "";
        std::string body = "{\"store\":true,\"voice\":{\"type\":\"prompted\",\"display_name\":\"lv-test\",\"language_code\":\"fr-FR\",\"gender\":\"male\",\"prompted\":{\"input\":" + jstr(prompt) + "}}}";
        HttpResult h = httpsPost(H, L"/v1beta/voices", hd, body, 60000);
        Json j; parseJson(h.body, j);
        printf("HTTP %d id=%s type=%s model=%s accent=%s expire=%s\n", h.status, j["id"].str().c_str(), j["type"].str().c_str(), j["model"].str().c_str(), j["accent"].str().c_str(), j["expire_time"].str().c_str());
        if (h.status != 200) printf("%.800s\n", h.body.c_str());
        else { auto s = unbase64(j["sample_audio"]["data"].str()); printf("echantillon : %zu octets (%s)\n", s.size(), j["sample_audio"]["mime_type"].str().c_str()); save(dir, "design-sample.wav", s);
               printf("usage : %.300s\n", h.body.substr(h.body.find("\"usage\"") == std::string::npos ? 0 : h.body.find("\"usage\""), 300).c_str()); }
    } else if (step == "say") {
        std::string voice = argv[3], text = argv[4];
        std::string body = "{\"contents\":[{\"role\":\"user\",\"parts\":[{\"text\":" + jstr(text) + "}]}],\"generationConfig\":{\"responseModalities\":[\"AUDIO\"],\"speechConfig\":{\"voiceConfig\":{\"voice\":" + jstr(voice) + "}}}}";
        showAudio(httpsPost(H, L"/v1beta/models/gemini-3.8-flash-lite-tts:generateContent", hd, body, 30000), dir, "tts-designed.wav");
    } else if (step == "list") {
        std::wstring q = L"/v1beta/voices?page_size=1000" + (argc > 3 ? widen(argv[3]) : std::wstring());
        HttpResult h = httpsRequest(L"GET", H, q, {L"x-goog-api-key: " + widen(k)}, "", 30000);
        Json j; parseJson(h.body, j);
        printf("HTTP %d, %zu voix, suite=%s\n", h.status, j["voices"].a.size(), j["next_page_token"].str().c_str());
        if (h.status != 200) printf("%.600s\n", h.body.c_str());
        for (const Json& v : j["voices"].a)
            printf("%s|%s|%s|%s|%s|%s|%s|%s\n", v["id"].str().c_str(), v["type"].str().c_str(), v["language_code"].str().c_str(), v["region_code"].str().c_str(),
                   v["accent"].str().c_str(), v["gender"].str().c_str(), v["pitch"].str().c_str(), v["display_name"].str().c_str());
    }
    return 0;
}
