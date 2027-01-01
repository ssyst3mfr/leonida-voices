// Essais hors du jeu de src/mind.h : fichier (lecture d'un ancien, ecriture, vitesse), souvenirs, relations.
//   cl /nologo /O2 /MT /DNOMINMAX /DWIN32_LEAN_AND_MEAN /utf-8 /std:c++17 /EHsc tools\mindtest.cpp /Fe:build\mindtest.exe user32.lib crypt32.lib
#include "../src/mind.h"
using namespace lv;
using namespace lv::mind;
int g_bad = 0;
#define CHECK(c) do { if (!(c)) ++g_bad, printf("RATE ligne %d : %s\n", __LINE__, #c); } while (0)
double ms() { LARGE_INTEGER a, f; QueryPerformanceCounter(&a), QueryPerformanceFrequency(&f); return double(a.QuadPart) * 1000. / double(f.QuadPart); }
int main() {
    SetConsoleOutputCP(CP_UTF8);
    wchar_t dir[MAX_PATH];
    GetTempPathW(MAX_PATH, dir);
    const std::wstring p = std::wstring(dir) + L"lv-mindtest.ini";
    DeleteFileW(p.c_str());
    // un fichier ecrit par l'ancienne version (Windows) est lu a l'identique, et l'ancienne version lit le nouveau
    WritePrivateProfileStringW(L"c1", L"name", L"Hélène", p.c_str());
    WritePrivateProfileStringW(L"c1", L"trust", L"-3", p.c_str());
    WritePrivateProfileStringW(L"c1", L"t0", L"YWJjZA==", p.c_str());
    Store s;
    s.load(p);
    CHECK(s.get("c1", "name") == "H\xC3\xA9l\xC3\xA8ne" && s.get("c1", "trust") == "-3" && s.get("c1", "t0") == "YWJjZA==" && s.get("c1", "rien").empty());
    s.set("c1", "bio", "Анна, врач"), s.set("c2", "name", "Marco"), s.set("c2", "x", " a \"b\" "), s.set("c1", "trust", "");
    CHECK(s.dirty() && s.flush() && !s.dirty());
    wchar_t b[256];
    GetPrivateProfileStringW(L"c2", L"name", L"", b, 256, p.c_str());
    CHECK(std::wstring(b) == L"Marco");
    GetPrivateProfileStringW(L"c1", L"bio", L"", b, 256, p.c_str());
    CHECK(std::wstring(b).rfind(L"b64:", 0) == 0);
    Store s2;
    s2.load(p);
    CHECK(s2.get("c1", "bio") == "Анна, врач" && s2.get("c2", "x") == " a \"b\" " && s2.get("c1", "trust").empty() && s2.get("c1", "name") == s.get("c1", "name"));
    s2.erase("c1");
    CHECK(s2.flush());
    s.load(p);
    CHECK(s.get("c1", "name").empty() && s.get("c2", "name") == "Marco");

    // souvenirs
    const int64_t t = 1800000000;
    std::vector<Memo> m;
    std::string n = "8 the player saved you from two robbers at the marina";
    float imp = takeImportance(n);
    CHECK(imp > 0.8f && n.rfind("the player saved", 0) == 0);
    addMemo(m, n, imp, "Marina", t - 86400 * 20);
    n = "2 dogs bark at night";
    std::string plain = "20 dollars were lost";
    CHECK(takeImportance(plain) >= 0.4f && plain.rfind("20 dollars", 0) == 0);
    addMemo(m, "the player likes strawberry ice cream", 0.35f, "", t - 86400 * 2);
    addMemo(m, "the player owes you $200 for the red car", 0.65f, "", t - 86400 * 3);
    addMemo(m, "the player's sister is called Lena", 0.6f, "", t - 86400 * 5);
    addMemo(m, "you talked about the weather", 0.15f, "", t - 3600);
    auto first = [&](const char* q) { auto r = recall(m, q, "", {}, 3, t); return r.empty() ? std::string() : r[0]->text; };
    printf("fr argent : %s\nfr soeur  : %s\nfr glace  : %s\ntr borc   : %s\npt divida : %s\nru долг   : %s\n", first("tu te souviens de l'argent que je te dois pour la voiture ?").c_str(),
           first("ma soeur Lena arrive demain").c_str(), first("strawberry ice cream?").c_str(), first("sana borcum var mı").c_str(), first("e a minha dívida?").c_str(), first("мой долг").c_str());
    CHECK(first("tu te souviens de l'argent que je te dois pour la voiture ?").find("$200") != std::string::npos);
    CHECK(first("ma soeur Lena arrive demain").find("Lena") != std::string::npos);
    CHECK(first("strawberry ice cream?").find("ice cream") != std::string::npos);
    CHECK(first("e a minha dívida?").find("$200") != std::string::npos && first("мой долг").find("$200") != std::string::npos);
    CHECK(first("هل تتذكر الفلوس التي عليّ بسبب السيّارة؟").find("$200") != std::string::npos && first("والشرطة؟ وأختي ستصل غدًا").find("Lena") != std::string::npos);
    const size_t before = m.size();
    addMemo(m, "the player owes you $200 for the red car", 0.65f, "", t);
    CHECK(m.size() == before);
    for (int i = 0; i < 300; ++i) addMemo(m, "small thing number " + std::to_string(i * 7919) + " happened near shop " + std::to_string(i * 31), 0.2f, "", t - 86400 * 30 + i);
    CHECK(m.size() == kKeep);
    CHECK(std::any_of(m.begin(), m.end(), [](const Memo& x) { return x.text.find("saved you") != std::string::npos; }));
    const std::vector<Memo> back = unpackMemos(packMemos(m));
    CHECK(back.size() == m.size() && back[0].text == m[0].text && back[0].at == m[0].at);
    double a = ms();
    for (int i = 0; i < 100; ++i) recall(m, "tu te souviens de l'argent que je te dois pour la voiture ?", "", {"Lena"}, 6, t);
    printf("recherche dans %zu souvenirs : %.3f ms\n", m.size(), (ms() - a) / 100);

    // relations
    Bond bd;
    CHECK(levelOf(bd) == Stranger && bondLine(bd, t).empty());
    for (int d = 0; d < 12; ++d)
        for (int i = 0; i < 4; ++i) feel(bd, "good_talk", t + d * 86400 + i);
    printf("12 jours de bonnes discussions : niveau %d, amitie %.0f, confiance %.0f, connu %.0f\n", levelOf(bd), bd.aff, bd.trust, bd.fam);
    CHECK(levelOf(bd) == Friend || levelOf(bd) == GoodFriend);
    feel(bd, "saved", t), feel(bd, "met", t), feel(bd, "gift", t);
    const Bond c = unpackBond(packBond(bd));
    CHECK(std::fabs(c.aff - bd.aff) < 0.1f && c.facts.size() == bd.facts.size());
    printf("%s\n", bondLine(bd, t).c_str());
    for (int i = 0; i < 6; ++i) feel(bd, "attacked", t);
    CHECK(levelOf(bd) <= Disliked);
    printf("%s\n", bondLine(bd, t).c_str());
    CHECK(levelOf(oldBond(5, "married", 8)) == Family && levelOf(oldBond(2, "contact", 1)) == Friend);

    // vitesse : une reponse = 24 valeurs, 40 contacts
    Store big;
    big.load(p);
    for (int k = 0; k < 40; ++k)
        for (int i = 0; i < 24; ++i) big.set("c" + std::to_string(k), "k" + std::to_string(i), std::string(300, char('a' + i)));
    big.flush();
    a = ms();
    for (int i = 0; i < 24; ++i) big.set("c39", "k" + std::to_string(i), std::string(300, 'z'));
    const double game = ms() - a;
    a = ms();
    big.flush();
    printf("sauvegarde : %.3f ms dans le jeu, %.1f ms en tache de fond\n", game, ms() - a);
    CHECK(game < 1.);
    DeleteFileW(p.c_str());
    printf(g_bad ? "%d ERREUR(S)\n" : "TOUT EST BON\n", g_bad);
    return g_bad;
}
