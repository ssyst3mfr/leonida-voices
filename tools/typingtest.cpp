// Test hors du jeu de la saisie au clavier (issue #6) : pendant qu'on ecrit, les commandes du jeu sont coupees a
// chaque passage ; apres Entree ou Echap, elles restent coupees tant que la touche est enfoncee, puis sont rendues.
// Puis le portugais, le russe (issue #7) et l'arabe : reglage, menu, consigne, memoire des PNJ, mots reconnus.
// Et les raccourcis a la souris : appui, maintien, relachement, perte de la fenetre, reglage depuis le menu, noms.
#define VICEHOOK_BUILDING
#include "../src/voices.cpp"

static int g_failed = 0, g_blocks = 0, g_ticks = 0;
static uint64_t g_native = 0, g_ret[4] = {};
static std::vector<uint64_t> g_args;
static std::vector<uint32_t> g_off;
struct Stop {};

// ViceHook simule : on note seulement ce que le mod demande.
void scriptRegister(HMODULE, void (*)()) {}
void scriptUnregister(HMODULE) {}
void scriptWait(DWORD) { if (--g_ticks <= 0) throw Stop{}; }
void nativeInit(uint64_t n) { g_native = n, g_args.clear(); }
void nativePush64(uint64_t c) { g_args.push_back(c); }
uint64_t* nativeCall() {
    if (g_native == id::DISABLE_CONTROL_ACTION && g_args.size() == 3 && g_args[0] == 0) g_off.push_back(uint32_t(g_args[1]));
    return g_ret;
}
BOOL nativeExists(uint64_t) { return TRUE; }
void keyboardHandlerRegister(KeyboardHandler) {}
void keyboardHandlerUnregister(KeyboardHandler) {}
void blockGameInput(uint32_t what) { if (what & VH_BLOCK_KEYBOARD) ++g_blocks; }
BOOL getPadState(VhPad*) { return FALSE; }
void drawRect(float, float, float, float, uint32_t) {}
void drawText(const char*, float, float, float, uint32_t, int) {}
void drawTextFont(const char*, float, float, float, uint32_t, int, int) {}
void drawPoly(const float*, int, uint32_t) {}
void drawLine(float, float, float, float, float, uint32_t) {}
void beginMask(const uint8_t*, int, int) {}
void endMask() {}
int createTexture(const char*) { return 0; }
void drawImage(int, float, float, float, float, float) {}
void drawImageAdd(int, float, float, float, float, uint32_t) {}
void preloadTextures(const int*, int) {}
void releaseTexture(int) {}
void showNotification(const char*) {}
BOOL spawnObject(uint64_t, Vector3, Object*) { return FALSE; }
BOOL spawnVehicle(uint64_t, Vector3, float, Vehicle*) { return FALSE; }
BOOL spawnPed(uint64_t, Vector3, float, Ped*) { return FALSE; }
uint32_t getGameVersion() { return 0; }
uint32_t getHookVersion() { return 0; }
void logLine(const char*) {}
void* getGameBase() { return nullptr; }

#define CHECK(x) do { if (!(x)) ++g_failed, std::printf("ECHEC ligne %d : %s\n", __LINE__, #x); } while (0)

static void ticks(int n) {  // n passages de la fibre des touches
    g_blocks = 0, g_off.clear(), g_ticks = n;
    try { inputFiber(); } catch (const Stop&) {}
}
static void key(DWORD k, bool down) {
    onKey(k, 1, BYTE(MapVirtualKeyW(k, MAPVK_VK_TO_VSC)), FALSE, FALSE, !down, !down);
    handleKeys();
}
static bool off(const char* name) { return std::find(g_off.begin(), g_off.end(), joaat(name)) != g_off.end(); }

static bool cyrillic(const std::string& s) {
    for (size_t i = 0; i + 1 < s.size(); ++i)
        if (uint8_t(s[i]) == 0xD0 || uint8_t(s[i]) == 0xD1) return true;
    return false;
}
static bool validUtf8(const std::string& s) {
    return s.empty() || MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.data(), int(s.size()), nullptr, 0) > 0;
}
static std::string dance(const char* heard) {
    Reply r;
    r.heard = heard;
    r.acts.push_back({});
    r.acts.back().name = "dance";
    matchDance(r);
    return r.acts.back().name;
}

static void russianTests() {
    wchar_t tmp[MAX_PATH];
    GetTempPathW(MAX_PATH, tmp);
    g_dir = std::wstring(tmp) + L"lv-test-ru";  // jamais l'ini du joueur
    CreateDirectoryW(g_dir.c_str(), nullptr);
    for (int l = 0; l < kLangs; ++l) {  // le reglage survit a un redemarrage
        C.lang = Lang(l);
        saveConfig();
        C.lang = LANG_EN;
        loadConfig();
        CHECK(C.lang == l);
        CHECK(langOf(kLang[l].code) == l);
        CHECK(isToggle(yesNo(true)) && isOn(yesNo(true)) && isToggle(yesNo(false)) && !isOn(yesNo(false)));  // interrupteurs du menu
    }
    CHECK(langOf("xx") == LANG_EN);

    std::vector<Row> en, ru;
    C.voiceMode = 2;
    C.lang = LANG_EN, en = rows();
    C.lang = LANG_RU, ru = rows();
    CHECK(en.size() == ru.size() && ru.size() > 30);
    for (size_t i = 0; i < ru.size() && i < en.size(); ++i) {
        if (en[i].label.rfind("Diagnostic", 0) == 0) continue;  // outil de mise au point, dans aucune langue
        if (textW(ru[i].label, 0.0178f) + textW(ru[i].value, 0.0162f) > 0.245f - 2 * 0.0105f - 0.010f)  // panneau du menu
            ++g_failed, std::printf("ECHEC ligne trop longue : %s | %s\n", ru[i].label.c_str(), ru[i].value.c_str());
        for (const auto& p : {std::make_pair(en[i].label, ru[i].label), std::make_pair(en[i].hint, ru[i].hint)}) {
            CHECK(validUtf8(p.second));
            if (p.first.empty() || cyrillic(p.second)) continue;
            ++g_failed;
            std::printf("ECHEC pas de russe : %s\n", p.first.c_str());
        }
    }
    CHECK(voiceMode() == 2 && !trLocalFallback());  // les voix locales parlent russe, pas turc
    CHECK(localVoiceName("cuban_f") == "ru_cuban_f" && langKey("cuban_f") == "ru:cuban_f");
    CHECK(systemPrompt(LANG_RU).find("Reply in Russian") != std::string::npos);
    CHECK(systemPrompt(LANG_FR).find("Reply in French") != std::string::npos && systemPrompt(LANG_EN).find("Reply in English") != std::string::npos);
    CHECK(voiceDescription("russian_m", LANG_RU).find("speaking Russian with") != std::string::npos);
    CHECK(std::string(T3("absent", "a", "b")) == "absent");  // texte oublie : anglais, jamais vide
    std::vector<Row> pt;
    C.lang = LANG_PT, pt = rows();
    CHECK(pt.size() == en.size());
    for (size_t i = 0; i < pt.size() && i < en.size(); ++i) {
        CHECK(validUtf8(pt[i].label) && validUtf8(pt[i].value) && validUtf8(pt[i].hint));
        if (textW(pt[i].label, 0.0178f) + textW(pt[i].value, 0.0162f) > 0.245f - 2 * 0.0105f - 0.010f)
            ++g_failed, std::printf("ECHEC ligne trop longue : %s | %s\n", pt[i].label.c_str(), pt[i].value.c_str());
        if (!en[i].hint.empty() && en[i].hint == pt[i].hint) ++g_failed, std::printf("ECHEC pas de portugais : %s\n", en[i].hint.c_str());
    }
    CHECK(voiceMode() == 2 && !trLocalFallback() && localVoiceName("cuban_f") == "pt_cuban_f" && langKey("cuban_f") == "pt:cuban_f");
    CHECK(systemPrompt(LANG_PT).find("Reply in Brazilian Portuguese") != std::string::npos);
    CHECK(voiceDescription("russian_m", LANG_PT).find("speaking Brazilian Portuguese with") != std::string::npos);
    CHECK(std::string(T3("absent", "a", "b")) == "absent" && std::string(T3("Yes", "Oui", "Evet")) == "Sim");
    CHECK(dance("Rebola aí") == "twerk" && dance("Dança um forró") == "dance_latin" && dance("Dança aí, rapaz") == "dance" && dance("Dança bem rapidinho") == "dance");
    CHECK(dance("Dança rap, rapaz") == "dance_hiphop" && dance("Dança livre") == "dance" && dance("Dança feito bêbado") == "dance_drunk");
    std::vector<Row> ar;
    C.lang = LANG_AR, ar = rows();
    CHECK(ar.size() + 1 == en.size());  // pas de « Voix d'accent pretes » : les voix arabes du PC sont toutes faites
    for (const Row& r : ar) {
        CHECK(validUtf8(r.label) && validUtf8(r.value) && validUtf8(r.hint));
        if (textW(r.label, 0.0178f) + textW(r.value, 0.0162f) > 0.245f - 2 * 0.0105f - 0.010f)
            ++g_failed, std::printf("ECHEC ligne trop longue : %s | %s\n", r.label.c_str(), r.value.c_str());
        if (r.label.rfind("Diagnostic", 0) != 0 && !hasArabic(r.label)) ++g_failed, std::printf("ECHEC pas d'arabe : %s\n", r.label.c_str());
        if (!r.hint.empty() && !hasArabic(r.hint)) ++g_failed, std::printf("ECHEC pas d'arabe : %s\n", r.hint.c_str());
    }
    CHECK(voiceMode() == 2 && readyMadeVoices() && localVoiceName("cuban_f") == "ar_cuban_f" && langKey("cuban_f") == "ar:cuban_f");
    g_langMissing = LANG_AR;  // voix arabes du PC pas installees : Gemini, et la ligne du service reste dans le menu
    CHECK(voiceMode() == 1 && !readyMadeVoices() && rows().size() == en.size());
    C.lang = LANG_EN;
    CHECK(voiceMode() == 2 && !readyMadeVoices());
    C.lang = LANG_RU, g_langMissing = LANG_RU;
    CHECK(voiceMode() == 1);
    for (const Lang l : {LANG_RU, LANG_PT, LANG_AR})
        for (const int get : {0, 42, -1}) {  // langue a telecharger depuis le menu
            C.lang = l, g_langMissing = l, g_langSize = 423, g_langGet = get;
            const std::vector<Row> with = rows();
            g_langSize = 0;
            CHECK(with.size() == rows().size() + 1);
            for (const Row& r : with)
                if (textW(r.label, 0.0178f) + textW(r.value, 0.0162f) > 0.245f - 2 * 0.0105f - 0.010f) ++g_failed, std::printf("ECHEC ligne trop longue : %s | %s\n", r.label.c_str(), r.value.c_str());
        }
    g_langGet = 0;
    C.lang = LANG_AR, g_langMissing = -1;
    CHECK(systemPrompt(LANG_AR).find("Reply in Arabic") != std::string::npos);
    CHECK(voiceDescription("russian_m", LANG_AR).find("speaking Arabic with") != std::string::npos);
    CHECK(std::string(T3("absent", "a", "b")) == "absent" && std::string(T3("Yes", "Oui", "Evet")) == "نعم");
    CHECK(lowerStr("السيّارةُ الأولى، إلى ٣٠ مــتر؟") == "السياره الاولي  الي 30 متر " && letters("مرحبا") == 5);
    CHECK(dance("ارقص سالسا") == "dance_latin" && dance("ارقص وكأنك سكران!") == "dance_drunk" && dance("ارقص يا صديقي") == "dance" && dance("اشرب الشراب وارقص") == "dance");
    CHECK(hasWord("أعطيك 200 دولار", {"دولار"}) && hasWord("خُذ السيّارة", {"سيار"}));
    CHECK(textW("مُحَمَّد", 1.f) == textW("محمد", 1.f) && spaced("حسن") == "حسن" && spaced("Vince") == "V I N C E");
    {
        const Mirror m(0.1f, 0.2f);  // panneau de 0,1 a 0,3
        CHECK(std::fabs(mirrored(0.11f) - 0.29f) < 1e-5f && std::fabs(mirrored(0.11f, 0.02f) - 0.27f) < 1e-5f);
    }
    CHECK(mirrored(0.11f) == 0.11f);
    C.lang = LANG_EN;
    {
        const Mirror m(0.1f, 0.2f);
        CHECK(mirrored(0.11f) == 0.11f);
    }
    C.lang = LANG_TR;
    CHECK(voiceMode() == 1 && trLocalFallback());

    CHECK(lowerStr("ТАНЦУЙ Ёлка, Привет ABC") == "танцуй ёлка, привет abc");
    CHECK(letters("Привет") == 6 && firstLetters("Привет", 3) == "При" && firstLetters("abc", 9) == "abc" && firstLetters("abc", 0).empty());
    CHECK(dance("Станцуй Тверк") == "twerk" && dance("ДАВАЙ САЛЬСУ") == "dance_latin" && dance("В четверг потанцуем") == "dance");
    CHECK(dance("Danse la salsa") == "dance_latin");

    for (const char* v : {"Старый рыбак из порта", "صياد عجوز من الميناء", "José, pêcheur", "Işçi", "plain", ""}) {
        memSet(L"test", L"bio", v);
        CHECK(memGet(L"test", L"bio") == v);
    }
    DeleteFileW(memoryPath().c_str()), DeleteFileW(iniPath().c_str());
    RemoveDirectoryW(g_dir.c_str());
    C = {};
}

// Une image de souris (boutons tenus, 0 = autre fenetre devant) ; rend ce qui part vers handleKeys : "+5 -5".
static std::string mouse(std::initializer_list<int> held) {
    int bits = 0;
    for (int vk : held) bits |= 1 << vk;
    mouseTick(bits);
    std::string s;
    for (const KeyEv& e : g_keys) s += fmt("%s%c%lu", s.empty() ? "" : " ", e.down ? '+' : '-', e.key);
    g_keys.clear();
    return s;
}

static void mouseTests() {
    wchar_t tmp[MAX_PATH];
    GetTempPathW(MAX_PATH, tmp);
    g_dir = std::wstring(tmp) + L"lv-test-mouse";  // jamais l'ini du joueur
    CreateDirectoryW(g_dir.c_str(), nullptr);
    C = {};
    CHECK(mouse({VK_XBUTTON1, VK_MBUTTON, VK_RBUTTON}).empty() && mouse({}).empty());  // rien de regle : rien
    C.talkKey = VK_XBUTTON1;
    CHECK(mouse({VK_XBUTTON1}) == "+5");
    CHECK(mouse({VK_XBUTTON1}).empty() && mouse({VK_XBUTTON1, VK_RBUTTON}).empty());  // tenu, viser ne coupe pas
    CHECK(mouse({VK_RBUTTON}) == "-5" && mouse({}).empty());
    CHECK(mouse({VK_XBUTTON1}) == "+5" && mouse({}) == "-5");  // fenetre perdue pendant l'appui
    CHECK(mouse({VK_XBUTTON1}) == "+5");
    C.talkKey = 'B';
    CHECK(mouse({}) == "-5" && mouse({VK_XBUTTON1}).empty() && mouse({}).empty());  // regle ailleurs pendant l'appui
    C.typeKey = VK_RBUTTON;
    CHECK(mouse({VK_RBUTTON}) == "+2" && mouse({}) == "-2");  // clic droit : seulement s'il est dans l'ini
    for (DWORD k : {VK_LBUTTON, VK_RBUTTON, VK_MBUTTON, VK_XBUTTON1, VK_XBUTTON2})
        onKey(k, 1, 0, FALSE, FALSE, FALSE, FALSE), onKey(k, 1, 0, FALSE, FALSE, TRUE, TRUE);
    CHECK(g_keys.empty());  // ViceHook les envoie aussi : pas de double appui, jamais le clic gauche

    // reglage depuis le menu
    auto press = [](int vk) { mouseTick(1 << vk), handleKeys(), mouseTick(0), handleKeys(); };
    C = {};
    g_menuOpen = g_waitKey = true, g_waitWhich = 0;
    press(VK_RBUTTON);
    CHECK(g_waitKey && C.talkKey == 'B');
    press(VK_XBUTTON2);
    CHECK(!g_waitKey && C.talkKey == VK_XBUTTON2 && g_menuOpen);
    g_waitKey = true, g_waitWhich = 1;
    press(VK_XBUTTON2);
    CHECK(!g_waitKey && C.typeKey == 'T');  // deja pris
    g_waitKey = true, g_waitWhich = 2;
    press(VK_MBUTTON);
    CHECK(C.menuKey == VK_MBUTTON && g_menuOpen);
    C = {};
    loadConfig();
    CHECK(C.menuKey == VK_MBUTTON && C.talkKey == VK_XBUTTON2 && C.typeKey == 'T');  // garde dans l'ini
    press(VK_MBUTTON);
    CHECK(!g_menuOpen);
    press(VK_MBUTTON);
    CHECK(g_menuOpen);
    g_menuOpen = false;

    // parler : tenu = enregistre, relache = fini
    g_recording = true;  // comme apres startTalk (sans PNJ ni micro ici)
    mouseTick(1 << VK_XBUTTON2), g_keys.clear();
    mouseTick(1 << VK_XBUTTON2), handleKeys();
    CHECK(g_recording);
    mouseTick(0), handleKeys();
    CHECK(!g_recording);

    for (int l = 0; l < kLangs; ++l) {  // noms : lisibles et assez courts pour chaque ligne du menu
        C.lang = Lang(l);
        for (int vk : kMouseKeys) {
            CHECK(validUtf8(keyName(vk)) && keyName(vk).rfind("0x", 0) != 0 && ((l != LANG_RU || cyrillic(keyName(vk))) && (l != LANG_AR || hasArabic(keyName(vk)))));
            C.menuKey = C.talkKey = C.typeKey = vk;
            for (const Row& r : rows())
                if (r.value == keyName(vk) && textW(r.label, 0.0178f) + textW(r.value, 0.0162f) > 0.245f - 2 * 0.0105f - 0.010f)
                    ++g_failed, std::printf("ECHEC ligne trop longue : %s | %s\n", r.label.c_str(), r.value.c_str());
        }
    }
    C.lang = LANG_FR;
    CHECK(keyName(VK_MBUTTON) == "Souris 3 (molette)" && keyName(VK_XBUTTON1) == "Souris 4" && keyName(VK_XBUTTON2) == "Souris 5");
    DeleteFileW(iniPath().c_str()), RemoveDirectoryW(g_dir.c_str());
    C = {};
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    russianTests();
    mouseTests();
    const size_t all = std::size(kTypingControls);
    CHECK(!g_menuOpen);
    ::Sleep(1600);  // mouseTests vient de fermer le menu
    ticks(5);
    CHECK(g_blocks == 0 && g_off.empty());  // sans saisie, le jeu garde ses touches

    for (DWORD closing : {DWORD(VK_ESCAPE), DWORD(VK_RETURN)}) {
        setTyping(true);
        g_typed.clear();
        ticks(5);
        CHECK(g_blocks == 5 && g_off.size() == 5 * all);
        CHECK(off("INPUT_MOVE_LR") && off("INPUT_MELEE_ATTACK_LIGHT") && off("INPUT_ATTACK") && off("INPUT_FRONTEND_PAUSE"));
        CHECK(!off("INPUT_LOOK_LR"));  // la camera reste libre
        for (DWORD k : {DWORD('R'), DWORD('D'), DWORD('F')}) key(k, true), key(k, false);
        CHECK(g_typed.size() == 3);    // les lettres arrivent toujours dans la zone de texte
        ticks(3);
        CHECK(g_blocks == 3);
        if (closing == VK_RETURN) g_typed.clear();  // texte vide : Entree ferme sans rien envoyer
        key(closing, true);
        CHECK(!g_typing);
        ticks(3);
        CHECK(g_blocks == 3);          // la touche est encore enfoncee : ni saut ni menu pause
        key(closing, false);
        ::Sleep(150);
        ticks(3);
        CHECK(g_blocks == 0 && g_off.empty());
    }
    for (DWORD closing : {DWORD(VK_BACK), DWORD(VK_ESCAPE), DWORD(C.menuKey)}) {  // le menu : tout est coupe, meme la souris
        key(C.menuKey, true), key(C.menuKey, false);
        CHECK(g_menuOpen);
        ::Sleep(150);
        ticks(5);
        CHECK(g_blocks == 5 && g_off.size() == 5 * all && off("INPUT_ATTACK") && off("INPUT_MELEE_ATTACK_LIGHT"));
        key(closing, true);
        CHECK(!g_menuOpen);
        g_closeKey = 0;                // (la vraie touche n'est pas enfoncee pendant l'essai)
        ticks(3);
        CHECK(g_blocks == 3 && off("INPUT_MELEE_ATTACK_LIGHT"));  // encore enfoncee : le personnage ne frappe pas
        key(closing, false);
        ::Sleep(150);
        ticks(3);
        CHECK(g_blocks == 0 && g_off.empty());
    }
    key(C.menuKey, true), key(C.menuKey, false);  // ferme a la manette : coupe jusqu'au relachement
    ::Sleep(150);
    g_keys.push_back({VK_ESCAPE, true, 0, true});
    handleKeys();
    CHECK(!g_menuOpen);
    ticks(3);
    CHECK(g_blocks == 3);
    g_padHold = false;                 // ce que fait padTick quand tout est relache
    ticks(3);
    CHECK(g_blocks == 0);
    setTyping(true), setTyping(false);  // fermee sans touche (personne partie) : rendu au plus tard apres 1,5 s
    ::Sleep(1600);
    ticks(3);
    CHECK(g_blocks == 0);
    std::puts(g_failed ? "DES TESTS ONT ECHOUE" : "TOUT EST BON");
    std::fflush(stdout);
    ExitProcess(g_failed ? 1 : 0);
}
