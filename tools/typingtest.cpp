// Test hors du jeu de la saisie au clavier (issue #6) : pendant qu'on ecrit, les commandes du jeu sont coupees a
// chaque passage ; apres Entree ou Echap, elles restent coupees tant que la touche est enfoncee, puis sont rendues.
// Puis la langue russe (issue #7) : reglage, menu, consigne, memoire des PNJ, mots reconnus.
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
    C.lang = LANG_TR;
    CHECK(voiceMode() == 1 && trLocalFallback());

    CHECK(lowerStr("ТАНЦУЙ Ёлка, Привет ABC") == "танцуй ёлка, привет abc");
    CHECK(letters("Привет") == 6 && firstLetters("Привет", 3) == "При" && firstLetters("abc", 9) == "abc" && firstLetters("abc", 0).empty());
    CHECK(dance("Станцуй Тверк") == "twerk" && dance("ДАВАЙ САЛЬСУ") == "dance_latin" && dance("В четверг потанцуем") == "dance");
    CHECK(dance("Danse la salsa") == "dance_latin");

    for (const char* v : {"Старый рыбак из порта", "José, pêcheur", "Işçi", "plain", ""}) {
        memSet(L"test", L"bio", v);
        CHECK(memGet(L"test", L"bio") == v);
    }
    DeleteFileW(memoryPath().c_str()), DeleteFileW(iniPath().c_str());
    RemoveDirectoryW(g_dir.c_str());
    C = {};
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    russianTests();
    const size_t all = std::size(kTypingControls);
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
        Sleep(150);
        ticks(3);
        CHECK(g_blocks == 0 && g_off.empty());
    }
    setTyping(true), setTyping(false);  // fermee sans touche (personne partie) : rendu au plus tard apres 1,5 s
    Sleep(1600);
    ticks(3);
    CHECK(g_blocks == 0);
    std::puts(g_failed ? "DES TESTS ONT ECHOUE" : "TOUT EST BON");
    std::fflush(stdout);
    ExitProcess(g_failed ? 1 : 0);
}
