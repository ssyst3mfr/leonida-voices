// Service de voix locales (service/server.py). Version NVIDIA : Whisper + Qwen3-TTS sur la carte graphique, Gemini en
// texte seul. Version AMD : Pocket TTS sur le processeur, Gemini ecoute lui-meme (service/cpu.py).
// Le mod le lance (pythonw, sans fenetre), verifie qu'il repond, lui fait preparer les voix de reference a partir des
// voix Gemini deja creees, et lui parle en HTTP sur 127.0.0.1. Le service s'arrete tout seul quand le jeu se ferme.
// Inclus dans voices.cpp (espace anonyme) apres spawnTask.

// dossier du service : mods\LeonidaVoices\service (install.ps1), ou [local] home dans l'ini s'il est installe ailleurs
std::wstring localHome() { return iniStr(L"local", L"home", (g_dir + L"\\LeonidaVoices\\service").c_str()); }
int localPort() { return iniInt(L"local", L"port", 8765); }

// Requete HTTP vers le service. onLine recoit chaque ligne de la reponse (NDJSON) des qu'elle arrive et peut
// arreter la lecture en renvoyant false ; sans onLine, la reponse entiere est dans body.
HttpResult localHttp(const wchar_t* method, const std::wstring& path, const std::string& body, int timeoutMs,
                     const std::function<bool(const std::string&)>& onLine = nullptr) {
    HttpResult r;
    HINTERNET s = WinHttpOpen(L"LeonidaVoices/1.0", WINHTTP_ACCESS_TYPE_NO_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    HINTERNET c = s ? WinHttpConnect(s, L"127.0.0.1", INTERNET_PORT(localPort()), 0) : nullptr;
    HINTERNET q = c ? WinHttpOpenRequest(c, method, path.c_str(), nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, 0) : nullptr;
    if (q) {
        WinHttpSetTimeouts(q, 2000, 2000, timeoutMs, timeoutMs);
        const wchar_t* hs = L"Content-Type: application/json\r\n";
        if (WinHttpSendRequest(q, body.empty() ? WINHTTP_NO_ADDITIONAL_HEADERS : hs, body.empty() ? 0 : DWORD(-1),
                               body.empty() ? WINHTTP_NO_REQUEST_DATA : (LPVOID)body.data(), DWORD(body.size()), DWORD(body.size()), 0) &&
            WinHttpReceiveResponse(q, nullptr)) {
            DWORD code = 0, sz = sizeof(code);
            WinHttpQueryHeaders(q, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &code, &sz, WINHTTP_NO_HEADER_INDEX);
            r.status = int(code);
            std::string pending;
            bool go = true;
            DWORD avail = 0;
            while (go && WinHttpQueryDataAvailable(q, &avail) && avail) {
                std::string chunk(avail, '\0');
                DWORD got = 0;
                if (!WinHttpReadData(q, chunk.data(), avail, &got) || !got) break;
                if (!onLine) {
                    r.body.append(chunk.data(), got);
                    continue;
                }
                pending.append(chunk.data(), got);
                for (size_t nl; go && (nl = pending.find('\n')) != std::string::npos;) {
                    const std::string line = pending.substr(0, nl);
                    pending.erase(0, nl + 1);
                    if (!line.empty()) go = onLine(line);
                }
            }
            if (go && onLine && !pending.empty()) onLine(pending);
        } else {
            r.error = "service local injoignable (" + std::to_string(GetLastError()) + ")";
        }
    } else {
        r.error = "WinHTTP indisponible (" + std::to_string(GetLastError()) + ")";
    }
    if (q) WinHttpCloseHandle(q);
    if (c) WinHttpCloseHandle(c);
    if (s) WinHttpCloseHandle(s);
    return r;
}

enum Svc { SvcOff, SvcStarting, SvcReady, SvcFailed };
std::atomic<int> g_svc{SvcOff};
std::atomic<bool> g_svcBusy{false};
std::atomic<uint64_t> g_svcCheckedAt{0};
std::atomic<int> g_svcVoices{0};
std::atomic<bool> g_svcWarm{false};
uint64_t g_svcLaunchedAt = 0;  // seulement dans la tache de verification
std::atomic<bool> g_svcPrepAgain{false};  // Entree dans le menu : redemander tout de suite les voix qui ont echoue
std::atomic<bool> g_svcPreparing{false};
std::mutex g_svcM;
std::string g_svcInfo;  // ce que le menu affiche

void svcInfo(const std::string& s) {
    std::lock_guard<std::mutex> l(g_svcM);
    if (s != g_svcInfo) logf("service local : %s", s.c_str());
    g_svcInfo = s;
}
std::string svcInfoText() {
    std::lock_guard<std::mutex> l(g_svcM);
    return g_svcInfo;
}

// Version AMD : service\edition.txt dit "cpu" (livre dans le zip, recopie par install.ps1). Lu une fois par chargement du mod.
bool cpuEdition() {
    static const bool cpu = [] {
        char b[8] = {};
        FILE* f = nullptr;
        if (_wfopen_s(&f, (localHome() + L"\\edition.txt").c_str(), L"rb") || !f) return false;
        fread(b, 1, sizeof(b) - 1, f);
        fclose(f);
        return strncmp(b, "cpu", 3) == 0;
    }();
    return cpu;
}

// Voix locales toutes faites (Pocket TTS, Supertonic pour l'arabe) : Qwen seul a besoin de voix de reference creees chez Gemini.
bool readyMadeVoices() { return voiceMode() == 2 && (cpuEdition() || C.lang == LANG_AR); }

// Version NVIDIA : les voix locales tournent sur CUDA, carte NVIDIA obligatoire. Son pilote installe nvcuda.dll dans System32.
bool hasNvidiaDriver() {
    wchar_t dir[MAX_PATH];
    const UINT n = GetSystemDirectoryW(dir, MAX_PATH);
    return !n || n >= MAX_PATH || GetFileAttributesW((std::wstring(dir) + L"\\nvcuda.dll").c_str()) != INVALID_FILE_ATTRIBUTES;
}

enum GpuIssue { GpuOk, GpuNone, GpuOldDriver };
std::atomic<int> g_svcGpu{GpuOk};

// L'erreur du service (texte de PyTorch) vient-elle de la carte ou de son pilote ?
GpuIssue gpuIssue(const std::string& err) {
    if (err.find("driver on your system is too old") != std::string::npos) return GpuOldDriver;
    for (const char* s : {"Found no NVIDIA driver", "No CUDA GPUs are available", "CUDA graphs require CUDA device"})
        if (err.find(s) != std::string::npos) return GpuNone;
    return GpuOk;
}

void svcGpuInfo(GpuIssue g) {
    g_svcGpu = g;
    if (g == GpuNone) svcInfo(T3("needs an NVIDIA card",
                                 "carte NVIDIA n\xC3\xA9" "cessaire",
                                 "NVIDIA ekran kart\xC4\xB1 gerekli"));
    if (g == GpuOldDriver) svcInfo(T3("NVIDIA driver too old",
                                      "pilote NVIDIA trop ancien",
                                      "NVIDIA s\xC3\xBCr\xC3\xBC" "c\xC3\xBCs\xC3\xBC \xC3\xA7ok eski"));
}

// Quoi faire, dans l'aide du menu.
const char* gpuNotice(int g) {
    return g == GpuOldDriver
               ? T3("Update your NVIDIA driver, then restart the game",
                    "Mets \xC3\xA0 jour ton pilote NVIDIA, puis relance le jeu",
                    "NVIDIA s\xC3\xBCr\xC3\xBC" "c\xC3\xBCn\xC3\xBC g\xC3\xBCncelle, sonra oyunu yeniden ba\xC5\x9Flat")
               : T3("This is the NVIDIA version of the mod: on this PC, install the AMD version (or set Voice engine to Gemini)",
                    "C'est la version NVIDIA du mod : sur ce PC, installe la version AMD (ou mets Moteur de voix sur Gemini)",
                    "Bu, modun NVIDIA s\xC3\xBCr\xC3\xBCm\xC3\xBC: bu bilgisayara AMD s\xC3\xBCr\xC3\xBCm\xC3\xBCn\xC3\xBC kur (ya da Ses motorunu Gemini yap)");
}

bool launchService() {
    if (!cpuEdition() && !hasNvidiaDriver()) {  // dit avant "pas installe" : inutile de telecharger 10 Go pour rien
        svcGpuInfo(GpuNone);
        return false;
    }
    g_svcGpu = GpuOk;
    const std::wstring home = localHome(), py = home + L"\\venv\\Scripts\\pythonw.exe", script = home + L"\\server.py";
    if (GetFileAttributesW(py.c_str()) == INVALID_FILE_ATTRIBUTES || GetFileAttributesW(script.c_str()) == INVALID_FILE_ATTRIBUTES) {
        svcInfo(T3("not installed (service\\install.ps1)", "pas install\xC3\xA9 (service\\install.ps1)", "kurulu de\xC4\x9Fil (service\\install.ps1)"));
        return false;
    }
    std::wstring cmd = L"\"" + py + L"\" \"" + script + L"\" --port " + std::to_wstring(localPort()) + L" --parent " +
                       std::to_wstring(GetCurrentProcessId()) + L" --lang " + widen(langCode());
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(py.c_str(), cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW | ABOVE_NORMAL_PRIORITY_CLASS, nullptr,
                        home.c_str(), &si, &pi)) {
        svcInfo("lancement impossible (" + std::to_string(GetLastError()) + ")");
        return false;
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    logf("service local lance (pid %lu) depuis %ls", pi.dwProcessId, home.c_str());
    return true;
}

// Fait preparer au service les voix Gemini qu'il n'a pas encore (il en tire ses voix de reference, une fois). Appelee a
// chaque verification : les voix creees pendant la partie s'ajoutent toutes seules. Une voix qui echoue est redemandee
// apres 2, 4 puis 8 minutes. Vrai si une demande est partie. Seulement dans la tache de verification.
bool prepareMissing(const std::vector<Json>& ready, const std::string& key) {
    struct Try { int n = 0; uint64_t at = 0; };
    static std::map<std::string, Try> tries;  // par identifiant de voix
    if (g_svcPrepAgain.exchange(false)) tries.clear();
    std::set<std::string> have;
    for (const Json& r : ready) have.insert(r.str());
    std::string v;
    std::vector<std::string> sent;
    {
        std::lock_guard<std::mutex> l(g_voiceM);
        for (const auto& [lk, id] : g_voiceIds) {
            const std::string lang = lk.substr(0, 2), name = lang + "_" + lk.substr(3);
            if (have.count(name)) continue;
            if (const auto t = tries.find(id); t != tries.end() && (t->second.n > 3 || now() - t->second.at < (60000ull << t->second.n))) continue;
            v += std::string(v.empty() ? "" : ",") + "{\"name\":" + jstr(name) + ",\"id\":" + jstr(id) + ",\"lang\":" + jstr(lang) + "}";
            sent.push_back(id);
        }
    }
    if (sent.empty()) return false;
    const HttpResult h = localHttp(L"POST", L"/voices/prepare", "{\"key\":" + jstr(key) + ",\"voices\":[" + v + "]}", 5000);
    if (!h.error.empty() || h.status != 200) return false;  // pas recue : redemandee a la prochaine verification
    for (const std::string& id : sent) ++tries[id].n, tries[id].at = now();
    logf("service local : %zu voix a preparer", sent.size());
    return true;
}

// Langue en option absente : le service la telecharge, seulement si le joueur le demande (menu).
std::atomic<int> g_langSize{0};  // Mo a telecharger, 0 : service installe avant les langues en option
std::atomic<int> g_langGet{0};   // 0 rien, 1 a 100 : en cours (%), -1 : rate
void langInstall() {
    if (g_langGet > 0) return;
    g_langGet = 1;
    spawnTask([lang = std::string(langCode())] {
        const HttpResult h = localHttp(L"POST", L"/lang/install", "{\"lang\":" + jstr(lang) + "}", 5000);
        if (!h.error.empty() || h.status != 200) g_langGet = -1;
        logf("langue %s : telechargement demande (%d %s)", lang.c_str(), h.status, h.error.c_str());
        g_svcCheckedAt = 0;
    });
}

// Tache de fond : le service repond-il ? sinon on le lance ; une fois pret, on lui fait preparer les voix.
void svcCheck() {
    const int asked = C.lang;
    const HttpResult h = localHttp(L"GET", L"/health?lang=" + widen(langCode()), "", 1500);
    const bool arabicNow = asked == LANG_AR;
    Json j;
    if (h.error.empty() && h.status == 200 && parseJson(h.body, j)) {
        const bool stt = j["stt"].b, qwen = j["qwen"].b;
        const int voices = int(j["voices"].a.size());
        g_svcVoices = voices;
        g_svcWarm = j["qwen_warm"].b;
        const GpuIssue gpu = gpuIssue(j["stt_error"].str() + " " + j["qwen_error"].str());
        g_svcGpu = gpu;
        // langues en option ; "lang" absent : service installe avant l'arabe
        const int missing = j["missing"].b || (asked == LANG_AR && j["lang"].str() != "ar") ? asked : -1;
        if (missing != g_langMissing.exchange(missing)) logf("voix locales (%s) : %s", langCode(), missing >= 0 ? "pas installees, voix Gemini a la place" : "trouvees");
        const Json& get = j["download"];
        g_langSize = int(j["size"].num() / 1e6 + 0.5);
        g_langGet = get["lang"].str() != langCode() ? 0 : get["running"].b ? 1 + int(99 * get["done"].num() / std::max(1.0, get["total"].num())) : get["error"].str().empty() ? 0 : -1;
        if (g_langGet < 0) logf("langue %s : %s", langCode(), get["error"].str().c_str());
        if (missing >= 0) {
            g_svc = SvcFailed;
            svcInfo(T3("language not installed", "langue pas install\xC3\xA9" "e", "dil kurulu de\xC4\x9Fil"));
            return;
        }
        if (!j["stt_error"].str().empty() || !j["qwen_error"].str().empty()) {
            g_svc = SvcFailed;
            if (gpu != GpuOk) svcGpuInfo(gpu);
            else svcInfo(T3("error (see service.log)", "erreur (voir service.log)", "hata (service.log dosyas\xC4\xB1na bak)"));
            logf("service local : %s / %s", j["stt_error"].str().c_str(), j["qwen_error"].str().c_str());
        } else if (stt && qwen) {
            g_svc = SvcReady;
            const std::string key = apiKey();
            bool preparing = j["preparing"].b;
            if (!preparing && !key.empty() && !cpuEdition() && !arabicNow) preparing = prepareMissing(j["voices"].a, key);
            g_svcPreparing = preparing;
            svcInfo(fmt(T3("ready, %d voices%s", "pr\xC3\xAAt, %d voix%s", "haz\xC4\xB1r, %d ses%s"), voices,
                        preparing ? (T3(" (+ preparing)", " (+ en pr\xC3\xA9paration)", " (+ haz\xC4\xB1rlan\xC4\xB1yor)")) : ""));
        } else {
            g_svc = SvcStarting;
            svcInfo(T3("loading models...", "chargement des mod\xC3\xA8les...", "modeller y\xC3\xBCkleniyor..."));
        }
        return;
    }
    // pas de reponse : lance (une fois toutes les 4 min au plus : le premier chargement peut etre long)
    if (g_svcLaunchedAt == 0 || now() - g_svcLaunchedAt > 240000) {
        if (g_svcLaunchedAt) logf("service local : toujours muet apres 4 min, nouvel essai");
        g_svcLaunchedAt = now();
        g_svc = launchService() ? SvcStarting : SvcFailed;
        if (g_svc == SvcStarting) svcInfo(T3("starting...", "d\xC3\xA9marrage...", "ba\xC5\x9Flat\xC4\xB1l\xC4\xB1yor..."));
    }
}

// Appelee par la fibre : verifie le service toutes les 3 s tant qu'il demarre, toutes les 20 s ensuite (5 s
// pendant qu'il prepare des voix : le nombre du menu suit).
void svcTick() {
    if (!C.enabled || C.voiceMode != 2 || C.lang == LANG_TR) return;  // en turc, pas de service local (voix Gemini)
    const uint64_t every = g_svc == SvcReady ? (g_svcPreparing ? 5000 : 20000) : g_langGet > 0 ? 1500 : g_svc == SvcFailed ? 30000 : 3000;
    if (now() - g_svcCheckedAt < every || g_svcBusy.exchange(true)) return;
    g_svcCheckedAt = now();
    spawnTask([] {
        svcCheck();
        g_svcBusy = false;
    });
}

bool svcReady() { return voiceMode() == 2 && g_svc == SvcReady; }

std::string localVoiceName(const std::string& bucket) { return std::string(langCode()) + "_" + bucket; }

// Une replique hors conversation (alerte, essai d'accent) avec la voix locale : true si elle a ete jouee.
bool speakLocal(const std::string& bucket, const std::string& text, uint64_t tag = 0, const std::string& mood = {}) {
    const std::string body = "{\"text\":" + jstr(text) + ",\"voice\":" + jstr(localVoiceName(bucket)) + ",\"lang\":\"" +
                             langCode() + "\",\"sex\":\"" + (bucket.size() && bucket.back() == 'f' ? "f" : "m") + "\",\"mood\":" + jstr(mood) + "}";
    const HttpResult h = localHttp(L"POST", L"/tts", body, 30000);
    std::vector<int16_t> pcm;
    int rate = 24000;
    if (!h.error.empty() || h.status != 200 || !wavToPcm(std::vector<uint8_t>(h.body.begin(), h.body.end()), pcm, rate)) {
        logf("voix locale : %s", h.error.empty() ? ("HTTP " + std::to_string(h.status)).c_str() : h.error.c_str());
        return false;
    }
    g_player.play(std::move(pcm), rate, float(C.volume) / 100.f, tag);
    return true;
}
