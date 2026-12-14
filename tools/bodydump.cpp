// Ecrit la requete du mod (consigne + contexte, phrase du joueur = %%HEARD%%) pour tester d'autres IA.
#include "../src/llm.h"
#include "../src/persona.h"
#include <cstdio>
using namespace lv;
int main(int argc, char** argv) {
    const std::string ctx = "CTX 01:36 Sun, clear. Place Vice Beach. YOU Jessica, woman, local, party girl, easygoing, $40, mood calm, trust 1, fear 0, "
                            "was standing around. PLAYER man 1m, unarmed, cash $1300. NEAR 1 woman 1m right (with you); 2 man 9m ahead. "
                            "CARS 1 6m left empty.";
    std::vector<Turn> hist;
    const std::string b = geminiBody(systemPrompt(true, 0), hist, ctx, nullptr, "%%HEARD%%", kGeminiModels[1], allActs());
    FILE* f = fopen(argv[1], "wb");
    fwrite(b.data(), 1, b.size(), f);
    fclose(f);
}
