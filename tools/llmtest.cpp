// Test hors jeu du client IA : corps de requete valide, lecture d'une reponse, appel reel avec une fausse cle.
#include "../src/llm.h"
#include "../src/audio.h"
#include <cstdio>
using namespace lv;
int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::vector<std::string> acts = {"none", "follow", "dance"};
    std::vector<Turn> hist = {{"salut", "{\"heard\":\"salut\",\"say\":\"Yo.\",\"act\":\"none\",\"mood\":\"calm\",\"trust\":0,\"fear\":0}"}};
    std::vector<int16_t> pcm(16000, 0);
    auto wav = wavBytes(pcm, 16000);
    std::string body = geminiBody("SYSTEM", hist, "CTX time 21:00", &wav, "", kGeminiModels[0], acts);
    Json j;
    printf("corps JSON valide : %s (%zu octets)\n", parseJson(body, j) ? "oui" : "NON", body.size());
    printf("schema enum : %s\n", j["generationConfig"]["responseSchema"]["properties"]["act"]["enum"][size_t(2)].str().c_str());
    Reply r = parseReplyJson("```json\n{\"heard\":\"suis-moi\",\"say\":\"Ok, j'arrive.\",\"act\":\"follow\",\"mood\":\"happy\",\"trust\":1,\"fear\":0}\n```");
    printf("lecture reponse : ok=%d act=%s say=%s\n", r.ok, r.act.c_str(), r.say.c_str());
    Reply e = askGemini("FAUSSE-CLE-DE-TEST-0000000000000000", kGeminiModels[0], "SYSTEM", {}, "CTX", &wav, "", acts);
    printf("appel avec fausse cle : ok=%d erreur=%s\n", e.ok, e.error.c_str());
    return 0;
}
