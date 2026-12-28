// Vraies reponses de Gemini aux questions du telephone, ecrites par le simulateur (question0.txt...). smstest.exe question0.txt ...
#include "../src/llm.h"
#include "inipath.h"
#include <cstdio>
#include <fstream>
#include <sstream>
using namespace lv;
int main(int argc, char** argv) {
    SetConsoleOutputCP(CP_UTF8);
    wchar_t b[4096];
    GetPrivateProfileStringW(L"ai", L"gemini_key", L"", b, 4096, iniPath().c_str());
    const std::string key = unprotect(narrow(b));
    for (int i = 1; i < argc; ++i) {
        std::ifstream f(argv[i], std::ios::binary);
        std::stringstream s;
        s << f.rdbuf();
        std::string part[3];
        int k = 0;
        for (char c : s.str()) c == '\x1e' ? void(++k) : void(part[k] += c);
        const Model& m = kGeminiModels[0];
        const std::string body = "{\"systemInstruction\":{\"parts\":[{\"text\":" + jstr(part[0]) + "}]},\"contents\":[{\"role\":\"user\",\"parts\":[{\"text\":" + jstr(part[1]) +
                                 "}]}],\"generationConfig\":{\"responseMimeType\":\"application/json\",\"responseSchema\":" + part[2] +
                                 ",\"maxOutputTokens\":400,\"thinkingConfig\":{\"thinkingLevel\":\"" + m.thinking + "\"}}}";
        const HttpResult h = httpsPost(L"generativelanguage.googleapis.com", L"/v1beta/models/" + widen(m.id) + L":generateContent",
                                       {L"Content-Type: application/json", L"x-goog-api-key: " + widen(key)}, body, 12000);
        Json j;
        parseJson(h.body, j);
        std::string t = j["candidates"][size_t(0)]["content"]["parts"][size_t(0)]["text"].str();
        printf("== %s HTTP %d %s, %d+%d tokens\n%s\n%s\n", argv[i], h.status, h.error.c_str(), int(j["usageMetadata"]["promptTokenCount"].num()),
               int(j["usageMetadata"]["candidatesTokenCount"].num()), t.c_str(), h.status == 200 ? "" : j["error"]["message"].str().substr(0, 200).c_str());
    }
}
