// Test hors du jeu de la saisie au clavier (issue #6) : pendant qu'on ecrit, les commandes du jeu sont coupees a
// chaque passage ; apres Entree ou Echap, elles restent coupees tant que la touche est enfoncee, puis sont rendues.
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

int main() {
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
