// Ecran de bienvenue : plein ecran, a la premiere ouverture du menu, avant le menu lui-meme. Il choisit la langue puis dit
// l'essentiel (mod gratuit, voix a precharger, ou suivre leur chargement). Beaucoup de joueurs parlaient aux PNJ avant que
// les voix soient chargees et jugeaient le mod sur les voix Windows. [general] welcome=1 dans l'ini : deja vu ; 0 : a revoir.
// Inclus dans voices.cpp, apres le dessin du menu. Il compte comme le menu ouvert (g_menuOpen) : le jeu est coupe pareil.
constexpr int kWelcomePages = 4;
int g_welcome = 0;             // page affichee (1 a kWelcomePages), 0 = le menu normal
bool g_welcomeDone = false;    // vu, mais l'ini n'a pas pu etre ecrit : au moins pas deux fois dans la meme partie
uint64_t g_welcomeAt = 0;      // arrivee sur la page (fondu)

void welcomePage(int page) { g_welcome = page, g_welcomeAt = now(); }

// A l'ouverture du menu : l'ecran de bienvenue la premiere fois, sinon rien.
void welcomeOpen() { welcomePage(g_welcomeDone || iniInt(L"general", L"welcome", 0) ? 0 : 1); }

void welcomeKey(DWORD k) {
    const Lang lang = C.lang;
    if (k == VK_ESCAPE || k == VK_BACK || (k == VK_LEFT && g_welcome > 1)) {
        if (g_welcome == 1) g_menuOpen = false;  // pas marque comme vu : il reviendra
        else welcomePage(g_welcome - 1);
    } else if (g_welcome == 1 && (k == VK_UP || k == VK_LEFT)) {
        C.lang = Lang((C.lang + kLangs - 1) % kLangs);
    } else if (g_welcome == 1 && (k == VK_DOWN || k == VK_RIGHT)) {
        C.lang = Lang((C.lang + 1) % kLangs);
    } else if (k == VK_RETURN || k == VK_RIGHT) {
        if (g_welcome == 1) langChanged();  // une seule fois, pas a chaque langue survolee (elle demande des voix a Gemini)
        if (g_welcome < kWelcomePages) return welcomePage(g_welcome + 1);
        iniSet(L"general", L"welcome", L"1");
        g_welcomeDone = !iniInt(L"general", L"welcome", 0);
        logf("bienvenue : vu%s", g_welcomeDone ? " (ini non ecrit)" : "");
        g_welcome = 0, g_menuAt = now(), g_selY = -1.f;
    }
    if (C.lang != lang) saveConfig();
}

struct WelcomeText {
    std::string title;
    std::vector<std::string> big;  // paragraphes ; sur la derniere page, la ligne du menu se place apres le premier
    std::string fine;
    std::string row;               // nom de la ligne du menu a montrer, avec sa valeur du moment
};

WelcomeText welcomeText(int page) {
    WelcomeText t;
    const bool local = voiceMode() == 2, tr = C.lang == LANG_TR;  // en turc, les voix viennent de Gemini, pas du PC
    const char* const engine = T3("Voice engine", "Moteur de voix", "Ses motoru");
    const char* const pc = T3("Local (PC)", "Local (PC)", "Yerel (PC)");
    if (page == 1) {
        t.title = T3("Welcome to Leonida Voices", "Bienvenue dans Leonida Voices", "Leonida Voices'a hoş geldin");
        t.fine = T3("For the menu and for the NPCs. You can change it later in the menu.",
                     "Pour le menu et pour les PNJ. Tu peux la changer plus tard dans le menu.",
                     "Menü ve NPC'ler için. Daha sonra menüden değiştirebilirsin.");
        t.big = {T3("Choose your language", "Choisis ta langue", "Dilini seç")};
    } else if (page == 2) {
        t.title = T3("This mod is free", "Ce mod est gratuit", "Bu mod ücretsiz");
        // espaces insecables apres %, sinon tools\test_texts.py y voit un format
        t.big = {T3("Leonida Voices is 100% free. If you paid for it, that is not normal.",
                    "Leonida Voices est 100 % gratuit. Si tu l'as payé, ce n'est pas normal.",
                    "Leonida Voices %100 ücretsiz. Para ödediysen bu normal değil."),
                 T3("Using it is free too, even with the API keys: the free Gemini and Groq keys are enough.",
                    "L'utiliser est gratuit aussi, même avec les clés API : les clés gratuites de Gemini et de Groq suffisent.",
                    "Kullanmak da ücretsiz, API anahtarlarıyla bile: ücretsiz Gemini ve Groq anahtarları yeterli.")};
        t.fine = T3("Free keys have a limit per minute and per day. You pay nothing, unless you turn on billing yourself at Google or Groq.",
                     "Les clés gratuites ont une limite par minute et par jour. Tu ne paies rien, sauf si tu actives toi-même la facturation chez Google ou Groq.",
                     "Ücretsiz anahtarların dakikalık ve günlük sınırı var. Google veya Groq'ta faturalandırmayı kendin açmadıkça hiçbir şey ödemezsin.");
    } else if (page == 3) {
        t.title = T3("Let the voices load first", "Laisse d'abord les voix se charger", "Önce seslerin hazır olmasını bekle");
        const char* const poor = T3("Until they are, you hear very low quality voices. They do not show how good the mod really is.",
                                    "Tant qu'elles ne le sont pas, tu entends des voix de très mauvaise qualité, qui ne reflètent pas la qualité du mod.",
                                    "Hazır olana kadar çok düşük kaliteli sesler duyarsın. Bunlar modun gerçek kalitesini göstermez.");
        if (tr) {
            t.big = {"En iyi sonuç ve gerçekçi sesler için seslerin önceden hazırlanması gerekir. Türkçede bu sesleri Gemini yapar.", poor};
            t.fine = "Mod onları Gemini anahtarınla bir kez, kendiliğinden hazırlar. Gemini'nin günlük ücretsiz ses sınırı dolunca düşük kaliteli sesler geri gelir.";
        } else if (local) {
            t.big = {T3("For the best result and realistic voices, the voices must be preloaded on your computer.",
                        "Pour un meilleur résultat et des voix réalistes, il faut que les voix soient préchargées sur ton ordinateur.", ""),
                     poor};
            t.fine = cpuEdition() ? T3("The mod loads them by itself each time the game starts. It takes a few seconds.",
                                        "Le mod les charge tout seul à chaque lancement du jeu. Ça prend quelques secondes.", "")
                                   : T3("The mod loads them by itself each time the game starts: 1 to 2 minutes, longer the first time (about 4 GB to download). It needs a Gemini key to create them, once.",
                                        "Le mod les charge tout seul à chaque lancement du jeu : 1 à 2 minutes, plus longtemps la première fois (environ 4 Go à télécharger). Il lui faut une clé Gemini pour les créer, une seule fois.", "");
            if (cpuEdition() && C.lang == LANG_RU) t.fine += " На русском в этой версии голоса проще.";  // Piper : Pocket TTS ne parle pas russe
        } else {
            t.big = {fmt(T3("For the best result and realistic voices, the voices must be preloaded on your computer: install them with Leonida Voices Setup, then set “%s” to “%s” in the menu.",
                            "Pour un meilleur résultat et des voix réalistes, il faut que les voix soient préchargées sur ton ordinateur : installe-les avec Leonida Voices Setup, puis mets « %s » sur « %s » dans le menu.", ""),
                         engine, pc),
                     T3("Without them, you will often hear very low quality voices. They do not show how good the mod really is.",
                        "Sans elles, tu entendras souvent des voix de très mauvaise qualité, qui ne reflètent pas la qualité du mod.", "")};
        }
    } else {
        const std::string service = T3("   Local service", "   Service local", "   Yerel servis");
        t.title = T3("Where to follow the loading", "Où suivre le chargement des voix", "Hazırlık nereden takip edilir");
        t.big = {fmt(T3("In the menu of the mod, under “%s”, look at this line:", "Dans le menu du mod, sous « %s », regarde cette ligne :",
                        "Modun menüsünde, “%s” başlığının altında bu satıra bak:"),
                     T3("NPC VOICES", "VOIX DES PNJ", "NPC SESLERİ"))};
        if (tr) {
            t.row = T3("Accent voices ready", "Voix d'accent prêtes", "Hazır aksan sesleri");
            t.big.push_back("Sesler hazırlandıkça sayı artar. “hazırlanıyor” yazısı kaybolunca NPC'lerle konuş.");
        } else if (local) {
            t.row = service;
            t.big.push_back(cpuEdition() ? T3("Talk to the NPCs once it says “ready”.", "Parle aux PNJ quand elle affiche « prêt ».", "")
                                         : T3("Talk to the NPCs once it says “ready” with a number of voices.",
                                              "Parle aux PNJ quand elle affiche « prêt » avec un nombre de voix.", ""));
            if (!cpuEdition())
                t.fine = T3("If the number stays low, choose this line and press Enter: the missing voices are added.",
                             "Si le nombre reste bas, choisis cette ligne et appuie sur Entrée : les voix manquantes s'ajoutent.", "");
        } else {
            t.row = engine;
            t.big.push_back(fmt(T3("Set it to “%s”: the line “%s” then appears just below. Talk to the NPCs once it says “ready”.",
                                   "Mets-la sur « %s » : la ligne « %s » apparaît alors juste en dessous. Parle aux PNJ quand elle affiche « prêt ».", ""),
                                pc, service.c_str() + 3));
        }
    }
    return t;
}

// Lignes de longueurs proches : le texte est centre, un mot seul sur la derniere ligne se voit trop.
std::vector<std::string> wrapEven(const std::string& t, float size, float maxW) {
    std::vector<std::string> best = wrapW(t, size, maxW);
    for (float w = maxW * 0.97f; w > maxW * 0.5f; w -= maxW * 0.03f) {
        std::vector<std::string> l = wrapW(t, size, w);
        if (l.size() > best.size()) break;
        best = std::move(l);
    }
    return best;
}

void drawWelcome() {
    updateAspect();
    const float a = std::min(1.f, float(now() - g_welcomeAt) / 220.f);
    const float maxW = std::min(0.86f, 1.02f / g_aspect);  // la meme largeur de texte en 16:9 et en ultra-large
    const float bigS = 0.0265f, bigH = 0.037f, smallS = 0.0185f, smallH = 0.027f, gap = 0.028f, titleS = 0.056f, rowH = 0.047f, langH = 0.049f;
    const WelcomeText t = welcomeText(g_welcome);
    drawRect(0.f, 0.f, 1.f, 1.f, 0x161616FF);
    menuText("L E O N I D A   V O I C E S", 0.5f, 0.085f, 0.0155f, 0x8A8A8AFF, 1, 3);

    std::vector<std::vector<std::string>> big;
    for (const std::string& s : t.big) big.push_back(wrapEven(s, bigS, maxW));
    const std::vector<std::string> fine = wrapEven(t.fine, smallS, maxW);
    float H = titleS + 0.042f;
    for (const auto& p : big) H += bigH * float(p.size()) + gap;
    if (!t.row.empty()) H += rowH + gap;
    if (g_welcome == 1) H += langH * kLangs + gap;
    H += smallH * float(fine.size());
    float y = std::max(0.13f, 0.445f - H / 2.f);

    menuText(t.title, 0.5f, y, titleS, fade(0xFFFFFFFF, a), 1, 2);
    y += titleS + 0.042f;
    for (size_t i = 0; i < big.size(); ++i) {
        for (const std::string& l : big[i]) menuText(l, 0.5f, y, bigS, fade(0xF4F4F4FF, a), 1, 3), y += bigH;
        y += gap;
        if (i) continue;
        if (g_welcome == 1) {
            const float w = 0.36f / g_aspect;
            for (int k = 0; k < kLangs; ++k, y += langH) {
                const bool on = k == C.lang;
                if (on) roundRect(0.5f - w / 2.f, y - 0.0065f, w, langH - 0.005f, 0.010f, fade(0xFFFFFFFF, a));
                menuText(kLang[k].menu, 0.5f, y, 0.027f, fade(on ? 0x101010FF : 0xBDBDBDFF, a), 1, 3);
            }
            y += gap;
        }
        if (!t.row.empty()) {  // la ligne, telle qu'elle est dans le menu en ce moment
            std::string label = t.row, value;
            for (const Row& r : rows())
                if (r.label == t.row) value = r.value;
            if (label.rfind("   ", 0) == 0) label = "\xE2\x80\xBA  " + label.substr(3);
            const float w = std::max(0.80f / g_aspect, textW(label + value, 0.0225f, 0.52f) + 0.09f / g_aspect), x = 0.5f - w / 2.f, pad = 0.022f / g_aspect;
            roundRect(x, y - 0.004f, w, rowH, 0.010f, fade(0x2A2A2AFF, a));
            roundRect(x, y + 0.004f, 0.005f / g_aspect, rowH - 0.016f, 0.0025f, fade(kAccent, a));
            menuText(label, x + pad, y + 0.0075f, 0.0225f, fade(0xFFFFFFFF, a), 0, 3);
            menuText(value, x + w - pad, y + 0.0075f, 0.0225f, fade(0xD0D0D0FF, a), 2, 3);
            y += rowH + gap;
        }
    }
    for (const std::string& l : fine) menuText(l, 0.5f, y, smallS, fade(0xA8A8A8FF, a), 1, 3), y += smallH;

    // bouton, points des pages, retour
    const std::string next = std::string(g_welcome == kWelcomePages ? T3("Open the menu", "Ouvrir le menu", "Menüyü aç") : T3("Next", "Suivant", "İleri"));
    const float bh = 0.054f, by = 0.815f, cap = 0.030f, tw = textW(next, 0.026f, 0.5f), bw = std::max(0.30f / g_aspect, tw + (cap + 0.075f) / g_aspect);
    roundRect(0.5f - bw / 2.f, by, bw, bh, bh / 2.f, 0xFFFFFFFF);
    menuText(next, 0.5f - (cap / 2.f + 0.005f) / g_aspect, by + 0.0105f, 0.026f, 0x101010FF, 1, 3);
    const float cx = 0.5f + bw / 2.f - (cap + 0.013f) / g_aspect;
    roundRect(cx, by + (bh - cap) / 2.f, cap / g_aspect, cap, g_lastPad ? cap / 2.f : 0.006f, 0x262626FF);
    menuText(g_lastPad ? "A" : "\xE2\x86\xB5", cx + cap / g_aspect / 2.f, by + (bh - cap) / 2.f + 0.0055f, 0.0175f, 0xFFFFFFFF, 1, g_lastPad ? 3 : 0);
    for (int i = 0; i < kWelcomePages; ++i) {
        const float d = 0.009f, x = 0.5f + (float(i) - float(kWelcomePages - 1) / 2.f) * 0.022f / g_aspect - d / 2.f / g_aspect;
        roundRect(x, 0.900f, d / g_aspect, d, d / 2.f, i + 1 == g_welcome ? 0xFFFFFFFF : 0x4A4A4AFF);
    }
    const std::string back = std::string(g_lastPad ? "B" : C.lang == LANG_FR ? "Échap" : "Esc") + "   " + (g_welcome == 1 ? T3("close", "fermer", "kapat") : T3("back", "retour", "geri"));
    menuText(back, 0.5f, 0.928f, 0.0165f, 0x8A8A8AFF, 1, 3);
}
