// Telephone : SMS avec les contacts, discussions de groupe, rendez-vous pris par message, fiche de chaque contact (relation,
// souvenirs, envoyer de l'argent). Principe repris du telephone de ViceNET 2.3.4 (trevaun23 et contributeurs, MIT,
// third_party/LICENSE-ViceNET) ; code, dessin et consigne ecrits pour ce mod. Un groupe ne coute qu'une question a l'IA,
// et personne ne vit sur la carte entre deux messages : ou est quelqu'un d'absent se deduit de l'heure et de son metier.
// Inclus dans voices.cpp, apres acts_play.inc.

struct Sms {
    int who = 0;       // 0 le joueur, > 0 la fiche du contact, -1 un evenement (rendez-vous, argent)
    std::string text;
    int clock = 0;     // jour de la semaine * 1440 + minutes, heure du jeu
    int64_t at = 0;    // heure reelle
};
struct Thread {
    std::string name;          // groupes seulement
    std::vector<int> who;      // groupes : les fiches des membres
    std::vector<Sms> sms;      // 40 au plus
    int unread = 0;
    int64_t last = 0;
};
constexpr int kGroupId = 100000;  // un fil de groupe porte le numero kGroupId + n
std::map<int, Thread> g_threads;
bool g_threadsRead = false;

enum class PhonePage { List, Chat, Sheet, NewGroup };
struct Phone {
    bool open = false;
    PhonePage page = PhonePage::List;
    int id = 0, sel = 0, scroll = 0, quick = -1, cash = 1;
    std::string text;
    std::vector<int> pick;     // nouveau groupe : les fiches cochees
    uint64_t at = 0, sure = 0; // ouverture ; "oublier" demande deux fois
    bool listening = false;    // manette : le message est dicte
} g_phone;

struct SmsDue {  // un message deja recu de l'IA, affiche quand la personne a fini de l'ecrire
    uint64_t at;
    int thread, who;
    std::string text;
    std::function<void()> then;
};
std::vector<SmsDue> g_smsDue;
std::map<int, uint64_t> g_smsWait;  // fil -> la question a l'IA est partie a

int gameClock() { return std::max(0, gameDay()) * 1440 + gameHour() * 60 + vh::invoke<int>(id::GET_CLOCK_MINUTES); }
std::string clockText(int c) {
    static const char* const en[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    static const char* const fr[] = {"dim.", "lun.", "mar.", "mer.", "jeu.", "ven.", "sam."};
    static const char* const tr[] = {"Paz", "Pzt", "Sal", "Çar", "Per", "Cum", "Cmt"};
    static const char* const ru[] = {"вс", "пн", "вт", "ср", "чт", "пт", "сб"};
    static const char* const pt[] = {"dom.", "seg.", "ter.", "qua.", "qui.", "sex.", "sáb."};
    static const char* const ar[] = {"الأحد", "الاثنين", "الثلاثاء", "الأربعاء", "الخميس", "الجمعة", "السبت"};
    const char* const* const names = C.lang == LANG_AR ? ar : C.lang == LANG_FR ? fr : C.lang == LANG_TR ? tr : C.lang == LANG_RU ? ru : C.lang == LANG_PT ? pt : en;
    return fmt("%s %02d:%02d", names[c / 1440 % 7], c / 60 % 24, c % 60);
}
const Contact* contactOf(int pid) {
    for (const Contact& c : g_contacts)
        if (c.id == pid) return &c;
    return nullptr;
}
bool isGroup(int id) { return id >= kGroupId; }
std::wstring threadSec(int id) { return isGroup(id) ? widen(fmt("g%d", id - kGroupId)) : contactSec(id); }

// Sa fiche, qu'il soit la (vrai PNJ) ou non (lue puis reecrite).
void withContact(int pid, const std::function<void(Npc&)>& f) {
    if (Npc* n = liveContact(pid)) return f(*n), saveMemory(*n);
    const Contact* c = contactOf(pid);
    if (!c) return;
    Npc n;
    n.male = c->male, n.age = c->age, n.model = c->model;
    applyContact(n, pid);
    f(n);
    saveContact(n);
}

mind::Bond bondOf(int pid) {
    if (const Npc* n = liveContact(pid)) return n->bond;
    const std::wstring sec = contactSec(pid);
    const std::string b = memGet(sec, L"bond");
    return b.empty() ? mind::oldBond(atoi(memGet(sec, L"trust").c_str()), memGet(sec, L"rel"), unpackList(memGet(sec, L"notes")).size()) : mind::unpackBond(b);
}

void readThreads() {
    if (g_threadsRead) return;
    g_threadsRead = true;
    auto load = [](int id) {
        Thread t;
        const std::wstring sec = threadSec(id);
        for (const std::string& r : mind::cut(memGet(sec, L"sms"), '\x1e')) {
            const std::vector<std::string> p = mind::cut(r, '\x1f');
            if (p.size() == 4) t.sms.push_back({atoi(p[0].c_str()), p[3], atoi(p[1].c_str()), _strtoi64(p[2].c_str(), nullptr, 10)});
        }
        t.unread = atoi(memGet(sec, L"unread").c_str());
        if (!t.sms.empty()) t.last = t.sms.back().at;
        if (isGroup(id)) {
            t.name = memGet(sec, L"name");
            for (const std::string& p : mind::cut(memGet(sec, L"who"), ',')) t.who.push_back(atoi(p.c_str()));
        }
        g_threads[id] = t;
    };
    for (const Contact& c : g_contacts) load(c.id);
    for (const std::string& g : mind::cut(memGet(L"groups", L"list"), ',')) load(kGroupId + atoi(g.c_str()));
}
Thread& threadOf(int id) {
    readThreads();
    return g_threads[id];
}
void saveThread(int id) {
    const Thread& t = threadOf(id);
    const std::wstring sec = threadSec(id);
    std::string j;
    for (const Sms& s : t.sms) j += (j.empty() ? "" : "\x1e") + fmt("%d\x1f%d\x1f%lld\x1f", s.who, s.clock, (long long)s.at) + s.text;
    memSet(sec, L"sms", j);
    memSet(sec, L"unread", t.unread ? std::to_string(t.unread) : std::string());
    if (!isGroup(id)) return;
    std::string who;
    for (int p : t.who) who += (who.empty() ? "" : ",") + std::to_string(p);
    memSet(sec, L"name", t.name), memSet(sec, L"who", who);
}
void saveGroupList() {
    std::string l;
    for (const auto& t : g_threads)
        if (isGroup(t.first)) l += (l.empty() ? "" : ",") + std::to_string(t.first - kGroupId);
    memSet(L"groups", L"list", l);
}
std::vector<int> membersOf(int id) {
    std::vector<int> l;
    for (int p : threadOf(id).who)
        if (contactOf(p)) l.push_back(p);
    return l;
}
std::string threadName(int id) {
    if (!isGroup(id)) {
        const Contact* c = contactOf(id);
        return c ? c->name : std::string("?");
    }
    std::string s;
    for (int p : membersOf(id)) s += (s.empty() ? "" : ", ") + contactOf(p)->name;
    return s.empty() ? std::string("?") : s;
}
int unreadSms() {
    readThreads();
    int n = 0;
    for (const auto& t : g_threads)
        if (isGroup(t.first) || contactOf(t.first)) n += t.second.unread;
    return n;
}
void addSms(int id, int who, const std::string& text) {
    Thread& t = threadOf(id);
    t.sms.push_back({who, firstLetters(text, 300), gameClock(), realTime()});
    if (t.sms.size() > 40) t.sms.erase(t.sms.begin());
    t.last = realTime();
    const bool seen = g_phone.open && g_phone.page == PhonePage::Chat && g_phone.id == id;
    if (who != 0 && !seen) ++t.unread;
    if (seen) g_phone.scroll = 0;
    saveThread(id);
}
void smsEvent(int pid, const std::string& text) {
    if (contactOf(pid)) addSms(pid, -1, text);
}

void ping() {  // deux notes courtes
    std::vector<int16_t> pcm(24000 * 22 / 100);
    for (size_t i = 0; i < pcm.size(); ++i) {
        const float s = float(i) / 24000.f, k = s < 0.09f ? s : s - 0.09f, f = s < 0.09f ? 1175.f : 1568.f;
        pcm[i] = int16_t(5200.f * std::exp(-k * 22.f) * std::min(1.f, k * 400.f) * std::sin(6.2831853f * f * s));
    }
    g_player.play(std::move(pcm), 24000, float(C.volume) / 100.f);
}
void receiveSms(int id, int who, const std::string& text) {
    addSms(id, who, text);
    ping();
    if (g_phone.open && g_phone.page == PhonePage::Chat && g_phone.id == id) return;
    const Contact* c = contactOf(who);
    status((c ? c->name : std::string("?")) + ": " + (letters(text) > 110 ? firstLetters(text, 108) + "..." : text), 7000);
}

// Leurs derniers messages, quand ils se parlent en vrai : la discussion continue.
std::string phoneFacts(const Npc& n) {
    if (!n.pid) return {};
    readThreads();
    const auto it = g_threads.find(n.pid);
    if (it == g_threads.end() || it->second.sms.empty() || realTime() - it->second.last > 7200) return {};
    std::string s;
    const std::vector<Sms>& v = it->second.sms;
    for (size_t i = v.size() > 4 ? v.size() - 4 : 0; i < v.size(); ++i)
        s += (s.empty() ? "" : " | ") + std::string(v[i].who == 0 ? "player: " : v[i].who < 0 ? "(event) " : "you: ") + firstLetters(v[i].text, 90);
    return ". TEXTS between you two " + s;
}

// ---------------------------------------------------------------------------------------------------------------
// Question a l'IA
// ---------------------------------------------------------------------------------------------------------------
struct PhoneAsk {
    std::string sys, user, schema, key, groqKey;
    std::vector<uint8_t> wav;
    int first = 0;
    bool groq = false, groqFirst = false;  // le service local est la : Groq passe par lui
};
struct PhoneReply {
    Json j;
    std::string error, model;
    int in = 0, out = 0;
    bool ok = false, free = false;
};
PhoneReply askPhone(const PhoneAsk& q) {  // tache de fond
    PhoneReply r;
#ifdef LV_BENCH  // essais : les reponses sont dans sms.txt, une par ligne ; la question part dans le journal
    static int line = 0;
    if (FILE* f = _wfsopen((L"question" + std::to_wstring(line) + L".txt").c_str(), L"wb", _SH_DENYNO)) {  // pour tools/smstest.cpp
        fprintf(f, "%s\x1e%s\x1e%s", q.sys.c_str(), q.user.c_str(), q.schema.c_str());
        fclose(f);
    }
    logf("BANC sms, consigne %zu car., question %zu car. : %s", q.sys.size(), q.user.size(), q.user.c_str());
    if (FILE* f = _wfsopen(L"sms.txt", L"rb", _SH_DENYNO)) {
        char b[2048];
        for (int i = 0; fgets(b, sizeof b, f); ++i)
            if (i == line) r.ok = parseJson(b, r.j);
        fclose(f);
    }
    ++line, r.model = "banc";
    if (!r.ok) r.error = "plus de reponse dans sms.txt";
    return r;
#endif
    auto body = [&](const char* thinking) {
        std::string b = "{\"systemInstruction\":{\"parts\":[{\"text\":" + jstr(q.sys) + "}]},\"contents\":[{\"role\":\"user\",\"parts\":[";
        if (!q.wav.empty()) b += "{\"inlineData\":{\"mimeType\":\"audio/wav\",\"data\":\"" + base64(q.wav.data(), q.wav.size()) + "\"}},";
        return b + "{\"text\":" + jstr(q.user) + "}]}],\"generationConfig\":{\"responseMimeType\":\"application/json\",\"responseSchema\":" + q.schema +
               ",\"maxOutputTokens\":400,\"thinkingConfig\":{\"thinkingLevel\":\"" + thinking + "\"}}}";
    };
    auto take = [&](const std::string& text) {
        const size_t a = text.find('{');
        r.ok = a != std::string::npos && parseJson(text.substr(a), r.j) && r.j.kind == Json::Obj;
        if (!r.ok) r.error = "reponse illisible";
        return r.ok;
    };
    auto groq = [&] {
        if (!q.groq || !q.wav.empty()) return false;
        std::string models, one;
        for (char c : C.groqModels + ",") {
            if (c == ',') models += one.empty() ? "" : (models.empty() ? "" : ",") + jstr(one), one.clear();
            else if (c != ' ') one += c;
        }
        const HttpResult h = localHttp(L"POST", L"/text", "{\"groq_key\":" + jstr(q.groqKey) + ",\"body\":" + jstr(body("minimal")) + ",\"models\":[" + models + "]}", 15000);
        Json j;
        if (h.status != 200 || !parseJson(h.body, j) || j["text"].str().empty()) return r.error = "Groq : " + (h.error.empty() ? j["error"].str("HTTP " + std::to_string(h.status)) : h.error), false;
        r.in = int(j["inTokens"].num()), r.out = int(j["outTokens"].num()), r.free = true, r.model = j["model"].str();
        return take(j["text"].str());
    };
    auto gemini = [&] {
        for (int k = 0; k < int(std::size(kGeminiModels)) && !q.key.empty(); ++k) {
            const Model& m = kGeminiModels[(size_t(q.first) + size_t(k)) % std::size(kGeminiModels)];
            const HttpResult h = httpsPost(L"generativelanguage.googleapis.com", L"/v1beta/models/" + widen(m.id) + L":generateContent",
                                           {L"Content-Type: application/json", L"x-goog-api-key: " + widen(q.key)}, body(m.thinking), 9000);
            Json j;
            if (!h.error.empty()) { r.error = h.error; continue; }
            if (!parseJson(h.body, j) || h.status != 200) { r.error = "HTTP " + std::to_string(h.status) + " " + j["error"]["message"].str(); continue; }
            std::string text;
            for (const Json& p : j["candidates"][size_t(0)]["content"]["parts"].a)
                if (!p["thought"].b) text += p["text"].str();
            r.in = int(j["usageMetadata"]["promptTokenCount"].num());
            r.out = int(j["usageMetadata"]["candidatesTokenCount"].num() + j["usageMetadata"]["thoughtsTokenCount"].num());
            r.model = m.id;
            if (take(text)) return true;
        }
        return false;
    };
    if (q.groqFirst) groq() || gemini();
    else gemini() || groq();
    return r;
}
PhoneAsk newAsk() {
    PhoneAsk q;
    q.key = apiKey(), q.groqKey = groqKey();
    q.first = g_model >= 0 ? g_model : C.model;
    q.groq = !q.groqKey.empty() && svcReady();
    q.groqFirst = q.groq && C.aiOrder;
    return q;
}
void countTokens(const PhoneReply& r) {
    g_tokIn += uint64_t(r.in), g_tokOut += uint64_t(r.out);
    const bool lite = r.model.find("lite") != std::string::npos;
    if (!r.free) g_cost += (double(r.in) * (lite ? 0.30 : 0.75) + double(r.out) * (lite ? 2.50 : 3.75)) / 1e6;
}

const char* const kSmsSchema =
    "{\"type\":\"OBJECT\",\"properties\":{\"say\":{\"type\":\"STRING\"},\"act\":{\"type\":\"STRING\"},\"place\":{\"type\":\"STRING\"},\"n\":{\"type\":\"INTEGER\"},"
    "\"trust\":{\"type\":\"INTEGER\"},\"note\":{\"type\":\"STRING\"}},\"required\":[\"say\",\"act\"],\"propertyOrdering\":[\"say\",\"act\",\"place\",\"n\",\"trust\",\"note\"]}";
const char* const kGroupSchema =
    "{\"type\":\"OBJECT\",\"properties\":{\"msgs\":{\"type\":\"ARRAY\",\"items\":{\"type\":\"OBJECT\",\"properties\":{\"from\":{\"type\":\"INTEGER\"},\"say\":{\"type\":\"STRING\"}},"
    "\"required\":[\"from\",\"say\"]}},\"act\":{\"type\":\"STRING\"},\"place\":{\"type\":\"STRING\"},\"n\":{\"type\":\"INTEGER\"},\"in\":{\"type\":\"ARRAY\",\"items\":{\"type\":\"INTEGER\"}}},"
    "\"required\":[\"msgs\",\"act\"],\"propertyOrdering\":[\"msgs\",\"act\",\"place\",\"n\",\"in\"]}";

std::string smsRules() {
    return std::string("Open-world crime game set in Leonida. Write in ") + kLang[C.lang].name +
           " the way people really text: 1 short sentence, 2 at most, their own slang, proper accents and apostrophes, no emoji, no quotes, no narration. Never mention AI or games. Use only the facts given: "
           "WHERE says where they are, never claim to be next to the player otherwise. Lines marked (event) really happened. Say something new, never repeat an earlier text. "
           "The player often answers late: never complain about it. " +
           (C.docility == 0 ? "They gladly say yes to the player. " : C.docility == 1 ? "They say yes only when it suits who they are. " : "They are hard to convince. ");
}
// Ou il est quand il n'est pas dans le monde : d'apres l'heure, son metier et son logement. Rien ne tourne dans le jeu.
std::string whereabouts(const Npc& n) {
    if (exists(n.ped)) {
        const Vector3 c = coords(n.ped);
        const float d = dist(c, coords(me()));
        return d < 25.f ? "right next to the player" : fmt("%s, %.0f m from the player", districtAt(c.x, c.y).c_str(), double(std::round(d / 10.f) * 10.f));
    }
    const int h = gameHour();
    const std::string home = n.home.empty() ? std::string("at home") : "at the player's place in " + homeName(n.home);
    if (h < 7) return home + ", it's the middle of the night";
    if (!n.job.empty() && h >= 9 && h < 19) return "working for the player as " + n.job;
    if (h >= 9 && h < 18 && (n.pid * 7 + h) % 3) return "at work or out running errands";
    if (h >= 20 && (n.pid + gameDay()) % 3 == 0) return "out for the evening";
    return home;
}
std::string aboutPerson(Npc& n, const std::string& about, size_t memories) {
    std::string s = fmt("%s, %s, %s", n.name.c_str(), n.male ? "man" : "woman", n.traits.c_str());
    if (!n.bio.empty()) s += ". BIO " + n.bio;
    if (!n.rel.empty() && n.rel != "contact") s += ". REL " + n.rel;
    if (const std::string b = mind::bondLine(n.bond, realTime()); !b.empty()) s += ". BOND " + b;
    if (!n.nick.empty()) s += ". Calls the player \"" + n.nick + "\"";
    if (n.owed) s += fmt(n.owed > 0 ? ". The player owes them $%d" : ". They owe the player $%d", std::abs(n.owed));
    std::string mem;
    for (const mind::Memo* m : mind::recall(n.mem, about, "", {}, memories, realTime())) mem += (mem.empty() ? "" : " | ") + m->text;
    if (!mem.empty()) s += ". MEMORY " + mem;
    s += lifeFacts(n);
    return s + ". WHERE " + whereabouts(n);
}
std::string threadText(int id, size_t last) {
    const std::vector<Sms>& v = threadOf(id).sms;
    std::string s;
    for (size_t i = v.size() > last ? v.size() - last : 0; i < v.size(); ++i) {
        const Contact* c = v[i].who > 0 ? contactOf(v[i].who) : nullptr;
        s += clockText(v[i].clock) + " " + (v[i].who == 0 ? std::string("PLAYER") : c ? c->name : std::string("(event)")) + ": " + v[i].text + "\n";
    }
    return s;
}
// Ce que le joueur a dit ou la derniere chose ecrite : sert a retrouver les souvenirs utiles.
std::string lastWords(int id) {
    const std::vector<Sms>& v = threadOf(id).sms;
    std::string s;
    for (size_t i = v.size() > 2 ? v.size() - 2 : 0; i < v.size(); ++i) s += v[i].text + " ";
    return s;
}
int mostCash(const Npc& n) {  // ce qu'il accepte d'envoyer
    const mind::Level l = mind::levelOf(n.bond);
    return l >= mind::CloseFriend ? 1000 : l == mind::GoodFriend ? 300 : l == mind::Friend ? 80 : 0;
}
bool saidBefore(int id, const std::string& say) {
    for (const Sms& s : threadOf(id).sms)
        if (s.who > 0 && lowerStr(s.text) == lowerStr(say)) return true;
    return false;
}
std::string cleanSms(std::string s) {
    s = stripTags(s);
    while (!s.empty() && (s.front() == '"' || s.front() == ' ')) s.erase(0, 1);
    while (!s.empty() && (s.back() == '"' || s.back() == ' ' || s.back() == '\n')) s.pop_back();
    std::replace(s.begin(), s.end(), '\n', ' ');
    for (const char* w : {" !", " ?", " :", " ;"})  // jamais un signe seul au debut d'une ligne
        for (size_t i; (i = s.find(w)) != std::string::npos;) s.replace(i, 1, "\xC2\xA0");
    return firstLetters(s, 280);
}
void deliver(int thread, int who, const std::string& say, uint64_t extra, std::function<void()> then) {
    const uint64_t sent = g_smsWait.count(thread) ? g_smsWait[thread] : now();
    const uint64_t typed = std::min<uint64_t>(5500, 1300 + 38 * letters(say));  // le temps de l'ecrire, reponse de l'IA comprise
    g_smsDue.push_back({std::max(now() + 250, sent + typed) + extra, thread, who, say, std::move(then)});
}

// ---- Ce qu'un message peut declencher ----
void smsAct(int pid, const std::string& act, const std::string& place, int hour) {
    const Contact* c = contactOf(pid);
    if (!c) return;
    if (act == "meet") {
        if (const std::string w = planMeeting(pid, place, hour); !w.empty()) smsEvent(pid, w);
    } else if (act == "come") {
        callContact(pid);
    } else if (act == "cancel") {
        if (dropMeeting(pid)) smsEvent(pid, T3("Meeting cancelled", "Rendez-vous annulé", "Buluşma iptal"));
    } else if (act == "send_money") {
        static std::map<int, uint64_t> next;
        int most = 0;
        withContact(pid, [&](Npc& n) { most = mostCash(n); });
        const int sum = std::min(hour, most);
        if (sum < 1 || now() < next[pid]) return;
        next[pid] = now() + 1200000;
        payPlayer(c->name, sum);
        withContact(pid, [&](Npc& n) { remember(n, fmt(T3("you sent the player $%d by phone", "tu as envoyé %d $ au joueur par téléphone", "oyuncuya telefonla %d $ gönderdin"), sum)), feel(n, "favour"); });
        smsEvent(pid, fmt(T3("%s sent you $%d", "%s t'a envoyé %d $", "%s sana %d $ gönderdi"), c->name.c_str(), sum));
    } else if (act == "gps") {
        const Vector3 pc = coords(me());
        Vector3 to = pc;
        bool wp = false;
        if ((placeSaid(place, pc, &to) || placeCoords(place, &to, &wp)) && !wp) {
            setWaypoint(roadNear(to, pc.z));
            smsEvent(pid, T3("The place is on your GPS", "L'endroit est sur ton GPS", "Yer GPS'inde"));
        }
    } else if (act == "send_location") {
        if (Npc* n = liveContact(pid)) {
            removeMarks("location");
            addMark(n->ped, coords(n->ped), n->name, false, 1200000, "location");
            smsEvent(pid, T3("Location shared: on your map for 20 min", "Position partagée : sur ta carte pendant 20 min", "Konum paylaşıldı: 20 dakika haritanda"));
        }
    }
}
const char* const kLiveOrders[] = {"follow", "stay", "stop", "leave", "wait_in_car", "defend_me", "attack_cops", "guard_area", "pick_me_up"};

// Une question a l'IA pour ce fil. why : vide, il repond au joueur ; sinon il ecrit de lui-meme, pour cette raison.
void askSms(int id, const std::string& why) {
    if (g_smsWait.count(id)) return;
    PhoneAsk q = newAsk();
    if (q.key.empty() && !q.groq)
        return status(q.groqKey.empty() ? fmt(T3("Add your API key in the menu (%s)", "Ajoute ta clé API dans le menu (%s)", "Menüden API anahtarını ekle (%s)"), menuKeys().c_str())
                                        : std::string(T3("Texts need the local service (Groq) or a Gemini key", "Les SMS ont besoin du service local (Groq) ou d'une clé Gemini", "SMS için yerel servis (Groq) ya da Gemini anahtarı gerekli")), 6000);
    const std::string talk = threadText(id, 10), about = lastWords(id);
    std::string ctx = "NOW " + clockText(gameClock());
    if (const std::string w = weatherNow(); !w.empty()) ctx += ", " + w;
    const Vector3 pc = coords(me());
    ctx += ". The player is in " + districtAt(pc.x, pc.y);
    if (vh::invoke<int>(id::GET_PLAYER_WANTED_LEVEL, me()) > 0) ctx += ", chased by the cops";
    const std::string text = talk.empty() ? std::string("(no text yet)\n") : talk;
    if (isGroup(id)) {
        const std::vector<int> who = membersOf(id);
        if (who.empty()) return;
        std::string people;
        for (size_t i = 0; i < who.size(); ++i) withContact(who[i], [&](Npc& n) { people += fmt("%zu ", i + 1) + aboutPerson(n, about, 2) + "\n"; });
        q.sys = smsRules() +
                "You write a group chat between the player and the numbered PEOPLE. JSON: msgs = the next 1 to 3 texts, from = the number of the person writing, each in their own voice; "
                "people may answer each other, tease, disagree; whoever is named with @ answers; not everybody has to. msgs empty if nothing needs an answer. "
                "act = meet only once a place and an hour are settled and the people say yes (place = district or \"player\", n = hour 0-23, in = numbers of those coming), else none.";
        q.user = ctx + ".\nPEOPLE\n" + people + "CHAT\n" + text + (why.empty() ? std::string("Write what comes next.") : why);
        q.schema = kGroupSchema;
        g_smsWait[id] = now();
        spawnTask([q, id, who] {
            const PhoneReply r = askPhone(q);
            toGame([r, id, who] {
                countTokens(r);
                logf("groupe %d (%s, %d+%d tokens) : %zu message(s)%s", id - kGroupId, r.model.c_str(), r.in, r.out, r.j["msgs"].a.size(), r.ok ? "" : (", " + r.error).c_str());
                if (!r.ok) return void(g_smsWait.erase(id)), status(T3("The message didn't get through: try again", "Le message n'est pas passé : réessaie", "Mesaj gitmedi: tekrar dene"), 5000);
                uint64_t late = 0;
                int sent = 0;
                for (const Json& m : r.j["msgs"].a) {
                    const int from = int(m["from"].num()) - 1;
                    const std::string say = cleanSms(m["say"].str());
                    if (from < 0 || from >= int(who.size()) || say.empty() || saidBefore(id, say) || ++sent > 3) continue;
                    const int pid = who[size_t(from)];
                    deliver(id, pid, say, late, [pid] { withContact(pid, [](Npc& n) { feel(n, "text"); }); });
                    late += 1600 + 38 * letters(say);
                }
                if (r.j["act"].str() == "meet") {
                    std::vector<int> in;
                    for (const Json& k : r.j["in"].a)
                        if (const int i = int(k.num()) - 1; i >= 0 && i < int(who.size())) in.push_back(who[size_t(i)]);
                    const std::string place = r.j["place"].str();
                    const int hour = int(r.j["n"].num(-1));
                    g_smsDue.push_back({now() + late + 1500, id, 0, {}, [id, in, place, hour] {
                                            std::string w;
                                            for (int pid : in) w = planMeeting(pid, place, hour);
                                            if (!w.empty()) addSms(id, -1, w);
                                        }});
                }
                if (g_smsDue.empty()) g_smsWait.erase(id);
            });
        });
        return;
    }
    Npc* live = liveContact(id);
    std::string acts = "none, meet (they agree to meet: place = district the player named or \"player\", n = hour 0-23), come (they come to the player right now), cancel (call the meeting off), "
                       "gps (place = put on the player's map)";
    std::string person;
    withContact(id, [&](Npc& n) {
        person = aboutPerson(n, about, 6);
        if (!n.hist.empty() && now() - n.lastTalk < 900000 && n.lastTalk) person += ". Last words face to face: player \"" + n.hist.back().heard + "\", them " + n.hist.back().reply;
        if (const int most = mostCash(n); most > 0) acts += fmt(", send_money (n = dollars, %d at most, only if they really want to help)", most);
    });
    if (live) {
        acts += ", send_location";
        if (dist(coords(live->ped), pc) < 250.f)
            for (const char* o : kLiveOrders) acts += std::string(", ") + o;
    }
    q.sys = smsRules() + "You write the next text of ONE person, below, to the player. JSON: say = the text, empty if nothing needs an answer; act = one of: " + acts +
            ". An act only when the text agrees to it; for a meeting the text says the place and the hour. trust = change -2..2. note = one thing worth remembering, in " + kLang[C.lang].name + ", max 14 words, starting with how much it matters from 1 to 9 (3 small talk, 5 a plan or a favour, 9 changes their life), else empty.";
    q.user = ctx + ".\nPERSON " + person + "\nTEXTS\n" + text + (why.empty() ? std::string("Write their answer.") : why);
    q.schema = kSmsSchema;
    g_smsWait[id] = now();
    const bool own = !why.empty();
    spawnTask([q, id, own] {
        const PhoneReply r = askPhone(q);
        toGame([r, id, own] {
            countTokens(r);
            const std::string say = cleanSms(r.j["say"].str());
            std::string act = r.j["act"].str("none");
            act.resize(std::min(act.size(), act.find_first_of("( +,")));
            logf("sms de %s (%s, %d+%d tokens) : \"%s\" [%s %s %d]%s", threadName(id).c_str(), r.model.c_str(), r.in, r.out, say.c_str(), act.c_str(), r.j["place"].str().c_str(),
                 int(r.j["n"].num()), r.ok ? "" : (" " + r.error).c_str());
            if (!r.ok) {
                g_smsWait.erase(id);
                if (!own) status(T3("The message didn't get through: try again", "Le message n'est pas passé : réessaie", "Mesaj gitmedi: tekrar dene"), 5000);
                return;
            }
            if (!contactOf(id) || say.empty() || (own && saidBefore(id, say))) return void(g_smsWait.erase(id));
            const std::string place = r.j["place"].str();
            std::string note = r.j["note"].str();
            const int n = int(r.j["n"].num(-1)), trust = int(r.j["trust"].num());
            deliver(id, id, say, 0, [id, act, place, n, trust, note, own]() mutable {
                withContact(id, [&](Npc& p) {
                    feel(p, trust > 0 ? "good_talk" : trust < 0 ? "bad_talk" : "text");
                    if (note.empty() || note == "none" || note == "-") return;
                    const float imp = mind::takeImportance(note);
                    remember(p, note, imp);
                });
                for (const char* o : kLiveOrders)
                    if (act == o) {
                        Npc* p = liveContact(id);
                        if (!p) return;
                        Reply r;
                        r.ok = true, r.act = act, r.mood = p->mood, r.place = place;
                        Act a;
                        a.name = act, a.place = place;
                        r.acts.push_back(a);
                        return applyAction(*p, r);
                    }
                smsAct(id, act, place, n);
            });
        });
    });
}

void sendSms(int id, std::string text) {
    while (!text.empty() && text.back() == ' ') text.pop_back();
    while (!text.empty() && text.front() == ' ') text.erase(0, 1);
    if (text.empty()) return;
    addSms(id, 0, text);
    Npc* n = isGroup(id) ? nullptr : liveContact(id);
    if (n && !g_waiting && dist(coords(n->ped), coords(me())) < 9.f && !n->foe.valid() && (!C.keyGemini.empty() || svcReady())) {  // a cote de toi : il repond de vive voix
        smsEvent(id, fmt(T3("%s is right next to you: answers out loud", "%s est à côté de toi : te répond de vive voix", "%s yanında: sesli cevap veriyor"), n->name.c_str()));
        faceAndListen(*n);
        g_talkTo = n->ped, g_talkSince = now();
        return sendTurn(*n, nullptr, "(sent you a text while standing next to you) " + text, false);
    }
    askSms(id, "");
}
void smsMissed(int pid, const std::string& where) {  // il a attendu pour rien
    if (C.texts) askSms(pid, "The player never came to the meeting in " + where + ": write the text they send about it.");
}
void sendCash(int pid, int amount) {
    const Contact* c = contactOf(pid);
    if (!c) return;
    const std::string name = c->name;
    gameJob([pid, amount, name] {
        int64_t cash = 0;
        wallet::Result r = wallet::read(&cash);
        if (r == wallet::Result::Ok && cash - amount < 1) r = wallet::Result::Invalid;
        if (r == wallet::Result::Ok) r = wallet::set(cash - amount);
        logf("telephone : joueur -> %s %d $ : %s", name.c_str(), amount, wallet::text(r));
        if (r != wallet::Result::Ok)
            return status(fmt(T3("Couldn't pay $%d: %s", "Pas pu payer %d $ : %s", "%d $ ödeyemedin: %s"), amount, r == wallet::Result::Invalid ? T3("not enough cash", "pas assez d'argent", "yeterli paran yok") : wallet::text(r)), 6000);
        withContact(pid, [amount](Npc& n) {
            const bool debt = n.owed > 0;
            if (debt) n.owed = std::max(0, n.owed - amount), n.dueAt = n.owed ? n.dueAt : 0;
            remember(n, fmt(T3("the player sent you $%d by phone", "le joueur t'a envoyé %d $ par téléphone", "oyuncu sana telefonla %d $ gönderdi"), amount), amount >= 500 ? 0.75f : 0.55f);
            feel(n, debt ? "repaid" : amount >= 100 ? "gift" : "paid");
        });
        smsEvent(pid, fmt(T3("You sent $%d to %s", "Tu as envoyé %d $ à %s", "%d $ gönderdin: %s"), amount, name.c_str()));
        askSms(pid, "The player just sent them this money: write their reaction.");
    });
}

// De temps en temps, un ami ecrit de lui-meme : un par quart d'heure au plus, jamais en plein combat ni par-dessus un message
// reste sans reponse.
void ownTexts() {
    static uint64_t next = 0, last = 0;
    if (now() < next) return;
    next = now() + 60000;
    if (!last) last = now();
    if (!C.texts || g_phone.open || g_menuOpen || g_typing || g_waiting || !g_smsWait.empty() || now() - last < 900000 || irand(0, 2)) return;
    const Ped p = me();
    if (vh::invoke<int>(id::GET_PLAYER_WANTED_LEVEL, p) > 0 || safe<bool>(id::IS_PED_SHOOTING, p) || gameHour() < 8) return;
    std::vector<int> can;
    for (const Contact& c : g_contacts) {
        const Thread& t = threadOf(c.id);
        if (liveContact(c.id) || (!t.sms.empty() && (t.sms.back().who > 0 || realTime() - t.last < 1200))) continue;
        if (mind::levelOf(bondOf(c.id)) >= mind::Friend) can.push_back(c.id);
    }
    if (can.empty()) return;
    last = now();
    static const char* const about[] = {"something they remember about the player", "what they are doing right now", "a plan to see the player", "how the player is doing",
                                        "a funny or annoying thing that just happened to them"};
    askSms(can[size_t(irand(0, int(can.size()) - 1))], std::string("They text the player first, out of the blue, about ") + about[irand(0, 4)] + ". act = none.");
}

// ---------------------------------------------------------------------------------------------------------------
// Ecran et touches
// ---------------------------------------------------------------------------------------------------------------
bool phoneOpen() { return g_phone.open; }
void phonePage(PhonePage p, int id = 0) {
    g_phone.page = p, g_phone.id = id, g_phone.sel = 0, g_phone.scroll = 0, g_phone.text.clear(), g_phone.quick = -1, g_phone.sure = 0;
    if (p == PhonePage::Chat && threadOf(id).unread) threadOf(id).unread = 0, saveThread(id);
}
void openPhone(int id) {
    if (!C.enabled) return;
    readThreads();
    g_menuOpen = false;
    g_phone.open = true, g_phone.at = now();
    g_typingNow = true;  // les caracteres du clavier et la croix de la manette arrivent ici
    phonePage(id ? PhonePage::Chat : PhonePage::List, id);
}
void closePhone() {
    if (g_phone.listening) g_cap.stop(), g_phone.listening = false;
    g_phone.open = false;
    g_typingNow = false;
    g_typeHoldUntil = now() + 400;
}

std::vector<int> phoneList() {  // le dernier message d'abord
    readThreads();
    std::vector<int> l;
    for (const Contact& c : g_contacts) l.push_back(c.id);
    for (const auto& t : g_threads)
        if (isGroup(t.first) && !membersOf(t.first).empty()) l.push_back(t.first);
    std::stable_sort(l.begin(), l.end(), [](int a, int b) { return g_threads[a].last > g_threads[b].last; });
    return l;
}
const char* quickText(int i, bool group) {
    if (group) switch (i % 4) {
        case 0: return T3("Who's free tonight?", "Qui est libre ce soir ?", "Bu akşam kim boş?");
        case 1: return T3("Let's all meet at 9 pm", "On se retrouve tous à 21 h", "Saat 21'de hep birlikte buluşalım");
        case 2: return T3("What are you all up to?", "Vous faites quoi ?", "Ne yapıyorsunuz?");
        default: return T3("I'm in", "Je suis partant", "Ben varım");
        }
    switch (i % 6) {
    case 0: return T3("What are you up to?", "Tu fais quoi ?", "Ne yapıyorsun?");
    case 1: return T3("Come see me", "Viens me voir", "Yanıma gel");
    case 2: return T3("Shall we meet tonight?", "On se voit ce soir ?", "Bu akşam buluşalım mı?");
    case 3: return T3("Where are you?", "T'es où ?", "Neredesin?");
    case 4: return T3("Can you lend me some money?", "Tu peux me prêter de l'argent ?", "Bana borç verir misin?");
    default: return T3("Thanks, that's kind", "Merci, c'est gentil", "Teşekkürler, çok naziksin");
    }
}
constexpr int kCash[] = {20, 50, 100, 500, 1000};
constexpr int kSheetRows = 4;  // appeler, envoyer de l'argent, annuler le rendez-vous, oublier ; puis ses souvenirs

const std::vector<mind::Memo>& memosOf(int pid, bool fresh = false) {  // le plus important d'abord ; relu 2 fois par seconde, pas a chaque image
    static std::vector<mind::Memo> m;
    static int was = 0;
    static uint64_t next = 0;
    if (!fresh && was == pid && now() < next) return m;
    was = pid, next = now() + 500;
    m.clear();
    if (const Npc* n = liveContact(pid)) m = n->mem;
    else {
        const std::wstring sec = contactSec(pid);
        const std::string kept = memGet(sec, L"memos");
        if (!kept.empty()) m = mind::unpackMemos(kept);
        else if (!memGet(sec, L"notes").empty()) withContact(pid, [&](Npc& c) { m = c.mem; });  // fiche d'avant la 1.12 : convertie une fois
    }
    const int64_t t = realTime();
    std::sort(m.begin(), m.end(), [t](const mind::Memo& a, const mind::Memo& b) { return mind::strength(a, t) > mind::strength(b, t); });
    return m;
}
void eraseChar(std::string& s) {
    while (!s.empty() && (uint8_t(s.back()) & 0xC0) == 0x80) s.pop_back();
    if (!s.empty()) s.pop_back();
}
void typeChar(std::string& s, wchar_t ch, size_t most) {
    if (!ch || letters(s) >= most) return;
    s += narrow(std::wstring(1, ch));
}
void phoneKey(DWORD k, wchar_t ch) {
    Phone& p = g_phone;
    const bool ok = k == VK_RETURN, back = k == VK_ESCAPE;
    if (int(k) == C.phoneKey && (p.page != PhonePage::Chat || !ch)) return closePhone();
    if (p.page == PhonePage::List) {
        const std::vector<int> l = phoneList();
        const int n = int(l.size()) + (g_contacts.size() >= 2 ? 1 : 0);
        if (back || k == VK_BACK) return closePhone();
        if (!n) return;
        p.sel = std::clamp(p.sel, 0, n - 1);
        if (k == VK_UP || k == VK_DOWN) p.sel = (p.sel + (k == VK_UP ? n - 1 : 1)) % n;
        else if (ok && p.sel < int(l.size())) phonePage(PhonePage::Chat, l[size_t(p.sel)]);
        else if (ok) phonePage(PhonePage::NewGroup), p.pick.clear();
        else if (k == VK_DELETE && p.sel < int(l.size()) && isGroup(l[size_t(p.sel)])) {
            const int id = l[size_t(p.sel)];
            g_store.erase(narrow(threadSec(id))), g_threads.erase(id), saveGroupList();
        }
    } else if (p.page == PhonePage::Chat) {
        const bool group = isGroup(p.id);
        const int quicks = group ? 4 : 6;
        if (back) return phonePage(PhonePage::List);
        if (ok) {
            const std::string t = p.text.empty() && p.quick >= 0 ? std::string(quickText(p.quick, group)) : p.text;
            if (g_smsWait.count(p.id) && !t.empty()) return;  // il est en train d'ecrire
            p.text.clear(), p.quick = -1;
            return sendSms(p.id, t);
        }
        if (k == VK_BACK) return p.text.empty() ? void(p.quick = -1) : eraseChar(p.text);
        if ((k == VK_LEFT || k == VK_RIGHT) && p.text.empty()) p.quick = p.quick < 0 ? (k == VK_LEFT ? quicks - 1 : 0) : (p.quick + (k == VK_LEFT ? quicks - 1 : 1)) % quicks;
        else if (k == VK_UP) ++p.scroll;
        else if (k == VK_DOWN) p.scroll = std::max(0, p.scroll - 1);
        else if ((k == VK_TAB || k == VK_DELETE) && !group) phonePage(PhonePage::Sheet, p.id);
        else if (k != VK_TAB) typeChar(p.text, ch, 200);
    } else if (p.page == PhonePage::Sheet) {
        const std::vector<mind::Memo> m = memosOf(p.id, true);
        const int n = kSheetRows + int(m.size());
        if (back || k == VK_BACK || k == VK_TAB) return phonePage(PhonePage::Chat, p.id);
        if (!ok && k != VK_DELETE) p.sure = 0;
        if (k == VK_UP || k == VK_DOWN) p.sel = (p.sel + (k == VK_UP ? n - 1 : 1)) % n;
        else if ((k == VK_LEFT || k == VK_RIGHT) && p.sel == 1) p.cash = (p.cash + (k == VK_LEFT ? 4 : 1)) % 5;
        else if (ok && p.sel == 0) closePhone(), callContact(p.id);
        else if (ok && p.sel == 1) sendCash(p.id, kCash[p.cash]), phonePage(PhonePage::Chat, p.id);
        else if (ok && p.sel == 2) smsAct(p.id, "cancel", "", 0);
        else if (ok && p.sel == 3) {
            if (!p.sure || now() - p.sure > 5000) return void(p.sure = now());
            const int id = p.id;
            forgetContact(id), dropMeeting(id), g_threads.erase(id);
            phonePage(PhonePage::List);
        } else if (k == VK_DELETE && p.sel >= kSheetRows) {
            const std::string gone = m[size_t(p.sel - kSheetRows)].text;
            withContact(p.id, [&](Npc& c) {
                c.mem.erase(std::remove_if(c.mem.begin(), c.mem.end(), [&](const mind::Memo& x) { return x.text == gone; }), c.mem.end());
                c.notes.erase(std::remove(c.notes.begin(), c.notes.end(), gone), c.notes.end());
            });
            memosOf(p.id, true);
            p.sel = std::min(p.sel, n - 2);
        }
    } else {
        const int n = int(g_contacts.size()) + 1;
        if (back || k == VK_BACK) return phonePage(PhonePage::List);
        if (k == VK_UP || k == VK_DOWN) p.sel = (p.sel + (k == VK_UP ? n - 1 : 1)) % n;
        else if (ok && p.sel < n - 1) {
            const int id = g_contacts[size_t(p.sel)].id;
            const auto it = std::find(p.pick.begin(), p.pick.end(), id);
            if (it != p.pick.end()) p.pick.erase(it);
            else if (p.pick.size() < 5) p.pick.push_back(id);  // cinq : au-dela la question a l'IA devient trop longue
        } else if (ok && p.pick.size() >= 2) {
            int g = kGroupId + 1;
            while (g_threads.count(g)) ++g;
            g_threads[g].who = p.pick, g_threads[g].last = realTime();
            saveThread(g), saveGroupList();
            phonePage(PhonePage::Chat, g);
        }
    }
}

// Manette : Y / Triangle tenu, le message est dicte. Il arrive dans la case, a envoyer avec A.
void dictate() {
    const bool want = g_phone.open && g_phone.page == PhonePage::Chat && (g_padPrev & 0x8000);
    if (want && !g_phone.listening && !g_recording) {
        g_cap.start(C.input);
        g_phone.listening = true;
    } else if (!want && g_phone.listening) {
        g_phone.listening = false;
        const std::vector<int16_t> pcm = g_cap.stop();
        if (pcm.size() < 6000) return;
        const std::vector<uint8_t> wav = wavBytes(pcm, 16000);
        const int id = g_phone.id;
        PhoneAsk q = newAsk();
        q.wav = wav;
        q.sys = std::string("Write down exactly what is said, in ") + kLang[C.lang].name + ". JSON: say = the words.";
        q.user = "Transcribe.";
        q.schema = "{\"type\":\"OBJECT\",\"properties\":{\"say\":{\"type\":\"STRING\"}},\"required\":[\"say\"]}";
        const bool local = svcReady();
        const std::string lang = langCode();
        spawnTask([q, id, local, lang] {
            std::string heard;
            Json j;
            if (local) {
                const HttpResult h = localHttp(L"POST", L"/transcribe", "{\"lang\":\"" + lang + "\",\"wav\":\"" + base64(q.wav.data(), q.wav.size()) + "\"}", 15000);
                if (h.status == 200 && parseJson(h.body, j)) heard = j["text"].str();
            }
            if (heard.empty()) heard = askPhone(q).j["say"].str();
            toGame([heard, id] {
                if (g_phone.open && g_phone.id == id && g_phone.page == PhonePage::Chat) g_phone.text = firstLetters(heard, 200);
            });
        });
    }
}

void phoneTick() {
    memoryTick();
    dictate();
    for (size_t i = 0; i < g_smsDue.size(); ++i) {
        if (now() < g_smsDue[i].at) continue;
        const SmsDue d = std::move(g_smsDue[i]);
        g_smsDue.erase(g_smsDue.begin() + long(i));
        const bool more = std::any_of(g_smsDue.begin(), g_smsDue.end(), [&](const SmsDue& o) { return o.thread == d.thread; });
        if (!more) g_smsWait.erase(d.thread);
        if (d.who && !contactOf(d.who)) break;  // oublie pendant qu'il ecrivait
        if (!d.text.empty()) receiveSms(d.thread, d.who, d.text);
        if (d.then) d.then();
        break;
    }
    for (auto it = g_smsWait.begin(); it != g_smsWait.end();) it = now() - it->second > 60000 ? g_smsWait.erase(it) : std::next(it);
    ownTexts();
}

const char* levelName(mind::Level l) {
    switch (l) {
    case mind::Hostile: return T3("Hostile", "Hostile", "Düşman");
    case mind::Disliked: return T3("Doesn't like you", "Ne t'aime pas", "Seni sevmiyor");
    case mind::Stranger: return T3("Stranger", "Inconnu", "Yabancı");
    case mind::Acquaintance: return T3("Acquaintance", "Connaissance", "Tanıdık");
    case mind::Friend: return T3("Friend", "Ami", "Arkadaş");
    case mind::GoodFriend: return T3("Good friend", "Bon ami", "İyi arkadaş");
    case mind::CloseFriend: return T3("Close friend", "Ami proche", "Yakın arkadaş");
    default: return T3("Like family", "Comme la famille", "Aile gibi");
    }
}
std::string cutTo(const std::string& s, float size, float w) {
    if (textW(s, size) <= w) return s;
    std::string t = s;
    while (!t.empty() && textW(t + "...", size) > w) eraseChar(t);
    return t + "...";
}

void drawPhone() {
    Phone& p = g_phone;
    if (!p.open) return;
    updateAspect();
    const float in = std::min(1.f, float(now() - p.at) / 180.f), a = in, slide = (1.f - in) * (1.f - in) * 0.05f;
    const float H = 0.66f, W = 0.345f / g_aspect, x = 0.982f - W, y = 0.30f + slide, pad = 0.017f / g_aspect;
    const uint32_t kDim = 0x8E8E8EFF, kInk = 0xF2F2F2FF;
    const Mirror mirror(x, W);
    for (int i = 3; i >= 1; --i) roundRect(x - 0.003f * i / g_aspect, y - 0.003f * i + 0.004f, W + 0.006f * i / g_aspect, H + 0.006f * i, 0.036f, fade(0x00000026, a));
    roundRect(x, y, W, H, 0.032f, fade(0x2B2B2BFF, a));                                                        // le bord
    roundRect(x + 0.0035f / g_aspect, y + 0.0035f, W - 0.007f / g_aspect, H - 0.007f, 0.029f, fade(0x080808FF, a));  // l'ecran
    roundRect(x + W / 2.f - 0.036f / g_aspect, y + 0.011f, 0.072f / g_aspect, 0.0125f, 0.0062f, fade(0x1E1E1EFF, a));
    const int clock = gameClock();
    menuText(fmt("%02d:%02d", clock / 60 % 24, clock % 60), x + pad, y + 0.0095f, 0.0142f, fade(kInk, a), 0, 2);
    menuText("LEONIDA", x + W - pad, y + 0.0105f, 0.0118f, fade(kDim, a), 2, 3);
    const float top = y + 0.082f, bottom = y + H - 0.042f, L = x + pad, R = x + W - pad, iw = R - L;
    auto title = [&](const std::string& t, const std::string& sub) {
        menuText(cutTo(t, 0.0235f, iw), L, y + 0.032f, 0.0235f, fade(0xFFFFFFFF, a), 0, 2);
        menuText(cutTo(sub, 0.0125f, iw), L, y + 0.058f, 0.0125f, fade(kDim, a), 0, 3);
        flatRect(L, top - 0.003f, iw, 0.0011f, fade(0xFFFFFF1E, a));
    };
    auto keys = [&](const std::string& t) { menuText(cutTo(t, 0.0118f, iw), x + W / 2.f, y + H - 0.031f, 0.0118f, fade(kDim, a), 1, 3); };
    auto avatar = [&](const std::string& name, float ax, float ay, float s, bool on) {
        roundRect(ax, ay, s / g_aspect, s, s / 2.f, fade(on ? 0xFFFFFFFF : 0x2A2A2AFF, a));
        size_t e = 1;
        while (e < name.size() && (uint8_t(name[e]) & 0xC0) == 0x80) ++e;
        menuText(name.substr(0, e), ax + s / g_aspect / 2.f, ay + s * 0.2f, s * 0.56f, fade(on ? 0x0A0A0AFF : kInk, a), 1, 2);
    };
    const bool pad_ = g_lastPad;
    if (p.page == PhonePage::List) {
        const std::vector<int> l = phoneList();
        const int un = unreadSms(), n = int(l.size()) + (g_contacts.size() >= 2 ? 1 : 0);
        title(C.lang == LANG_AR ? "الرسائل" : "Messages", un ? fmt(T3("%d unread", "%d non lu(s)", "%d okunmamış"), un) : std::string(T3("All read", "Tout est lu", "Hepsi okundu")));
        if (!n) {
            float yy = top + 0.02f;
            for (const std::string& s : wrapW(T3("No contacts yet. Talk to people and ask for their number: they will show up here.",
                                                 "Aucun contact pour l'instant. Parle aux gens et demande leur numéro : ils apparaîtront ici.",
                                                 "Henüz kimse yok. İnsanlarla konuş ve numaralarını iste: burada görünecekler."), 0.0155f, iw))
                menuText(s, L, yy, 0.0155f, fade(kDim, a), 0, 3), yy += 0.021f;
        }
        const float rh = 0.058f;
        const int vis = int((bottom - top) / rh);
        p.sel = std::clamp(p.sel, 0, std::max(0, n - 1));
        p.scroll = std::clamp(p.scroll, std::max(0, p.sel - vis + 1), p.sel);
        for (int i = p.scroll; i < std::min(n, p.scroll + vis); ++i) {
            const float ry = top + rh * float(i - p.scroll) + 0.003f;
            if (i == p.sel) roundRect(L - 0.006f / g_aspect, ry, iw + 0.012f / g_aspect, rh - 0.004f, 0.011f, fade(0xFFFFFF22, a));
            if (i == int(l.size())) {
                avatar("+", L, ry + 0.009f, 0.036f, false);
                menuText(T3("New group", "Nouveau groupe", "Yeni grup"), L + 0.046f / g_aspect, ry + 0.018f, 0.0165f, fade(kInk, a), 0, 3);
                continue;
            }
            const int id = l[size_t(i)];
            const Thread& t = g_threads[id];
            const bool typing = g_smsWait.count(id) != 0;
            const std::string name = threadName(id);
            avatar(isGroup(id) ? std::to_string(membersOf(id).size()) : name, L, ry + 0.009f, 0.036f, t.unread > 0);
            const float tx = L + 0.046f / g_aspect;
            menuText(cutTo(name, 0.0165f, R - tx - 0.052f / g_aspect), tx, ry + 0.009f, 0.0165f, fade(0xFFFFFFFF, a), 0, t.unread ? 2 : 3);
            if (!t.sms.empty()) menuText(clockText(t.sms.back().clock), R, ry + 0.011f, 0.0112f, fade(kDim, a), 2, 3);
            const std::string under = typing ? std::string(T3("typing...", "écrit...", "yazıyor...")) : !t.sms.empty() ? (t.sms.back().who == 0 ? std::string(T3("You: ", "Toi : ", "Sen: ")) : std::string()) + t.sms.back().text
                                              : std::string(T3("Say hello", "Dis bonjour", "Selam ver"));
            menuText(cutTo(under, 0.0132f, R - tx - (t.unread ? 0.03f / g_aspect : 0.f)), tx, ry + 0.030f, 0.0132f, fade(t.unread ? kInk : kDim, a), 0, 3);
            if (t.unread) {
                roundRect(R - 0.018f / g_aspect, ry + 0.028f, 0.018f / g_aspect, 0.018f, 0.009f, fade(0xFFFFFFFF, a));
                menuText(std::to_string(std::min(9, t.unread)), R - 0.009f / g_aspect, ry + 0.0305f, 0.0125f, fade(0x0A0A0AFF, a), 1, 2);
            }
        }
        keys(pad_ ? T3("A open  \xC2\xB7  B close", "A ouvrir  \xC2\xB7  B fermer", "A aç  \xC2\xB7  B kapat") : T3("Enter open  \xC2\xB7  Esc close", "Entrée ouvrir  \xC2\xB7  Échap fermer", "Enter aç  \xC2\xB7  Esc kapat"));
    } else if (p.page == PhonePage::Chat) {
        const bool group = isGroup(p.id), typing = g_smsWait.count(p.id) != 0;
        const Thread& t = threadOf(p.id);
        std::string sub = group ? fmt(T3("Group of %d", "Groupe de %d", "%d kişilik grup"), int(membersOf(p.id).size())) : std::string();
        if (!group) {
            sub = levelName(mind::levelOf(bondOf(p.id)));
            for (const Meeting& m : g_meet)
                if (m.pid == p.id) sub += "  \xC2\xB7  " + fmt(T3("meeting at %02d:00", "rendez-vous à %02d h", "buluşma %02d:00"), m.hour);
        }
        title(threadName(p.id), typing ? std::string(T3("typing...", "écrit...", "yazıyor...")) : sub);
        const std::string ghost = p.quick >= 0 ? quickText(p.quick, group) : T3("Message", "Message", "Mesaj");
        std::vector<std::string> box = p.listening ? std::vector<std::string>{T3("Listening...", "Je t'écoute...", "Dinliyorum...")} : p.text.empty() ? std::vector<std::string>{ghost} : wrapW(p.text, 0.0152f, iw - 0.030f / g_aspect);
        while (box.size() > 3) box.erase(box.begin());  // la fin du message
        const float bh = 0.014f + 0.0195f * float(box.size()), by = bottom - bh;
        roundRect(L, by, iw, bh, 0.016f, fade(0x1C1C1CFF, a));
        const bool live = !p.text.empty() || p.quick >= 0;
        for (size_t i = 0; i < box.size(); ++i) {
            const bool end = i + 1 == box.size() && !p.text.empty() && now() / 500 % 2 == 0;
            menuText(box[i] + (end ? "|" : ""), L + 0.013f / g_aspect, by + 0.0076f + 0.0195f * float(i), 0.0152f, fade(live || p.listening ? kInk : 0x6C6C6CFF, a), 0, 3);
        }
        // bulles, de la plus recente (en bas) a la plus ancienne
        float yy = by - 0.010f;
        if (typing) {
            const float w = 0.044f / g_aspect;
            yy -= 0.024f;
            roundRect(L, yy, w, 0.024f, 0.012f, fade(0x242424FF, a));
            for (int i = 0; i < 3; ++i) roundRect(L + (0.010f + 0.0095f * float(i)) / g_aspect, yy + 0.0095f, 0.005f / g_aspect, 0.005f, 0.0025f, fade(int(now() / 300 % 3) == i ? 0xFFFFFFFF : 0x6C6C6CFF, a));
            yy -= 0.008f;
        }
        p.scroll = std::clamp(p.scroll, 0, std::max(0, int(t.sms.size()) - 1));
        for (int i = int(t.sms.size()) - 1 - p.scroll; i >= 0; --i) {
            const Sms& s = t.sms[size_t(i)];
            const float size = s.who < 0 ? 0.0122f : 0.0152f, lh = s.who < 0 ? 0.0165f : 0.0195f;
            const std::vector<std::string> lines = wrapW(s.text, size, iw * (s.who < 0 ? 0.92f : 0.74f) - 0.022f / g_aspect);
            const bool named = group && s.who > 0 && (i == 0 || t.sms[size_t(i - 1)].who != s.who);
            const float h = lh * float(lines.size()) + (s.who < 0 ? 0.002f : 0.0115f);
            if (yy - h - (named ? 0.016f : 0.f) < top) break;
            yy -= h;
            if (s.who < 0) {
                for (size_t k = 0; k < lines.size(); ++k) menuText(lines[k], x + W / 2.f, yy + lh * float(k), size, fade(kDim, a), 1, 3);
            } else {
                float w = 0.f;
                for (const std::string& q : lines) w = std::max(w, textW(q, size));
                w += 0.024f / g_aspect;
                const bool mine = s.who == 0;
                roundRect(mine ? R - w : L, yy, w, h, 0.0125f, fade(mine ? 0xF4F4F4FF : 0x242424FF, a));
                for (size_t k = 0; k < lines.size(); ++k) menuText(lines[k], (mine ? R - w : L) + 0.011f / g_aspect, yy + 0.0061f + lh * float(k), size, fade(mine ? 0x0A0A0AFF : kInk, a), 0, 3);
            }
            if (named) yy -= 0.016f, menuText(contactOf(s.who) ? contactOf(s.who)->name : std::string("?"), L + 0.004f / g_aspect, yy + 0.001f, 0.0118f, fade(kDim, a), 0, 3);
            const bool gap = i == 0 || std::abs(t.sms[size_t(i - 1)].clock - s.clock) > 60;
            if (gap && yy - 0.018f > top) yy -= 0.018f, menuText(clockText(s.clock), x + W / 2.f, yy + 0.002f, 0.0112f, fade(0x6C6C6CFF, a), 1, 3);
            yy -= 0.006f;
        }
        keys(pad_ ? (group ? T3("\xE2\x80\xB9 \xE2\x80\xBA replies  \xC2\xB7  Y dictate  \xC2\xB7  A send", "\xE2\x80\xB9 \xE2\x80\xBA réponses  \xC2\xB7  Y dicter  \xC2\xB7  A envoyer", "\xE2\x80\xB9 \xE2\x80\xBA cevaplar  \xC2\xB7  Y dikte  \xC2\xB7  A gönder")
                           : T3("\xE2\x80\xB9 \xE2\x80\xBA replies  \xC2\xB7  Y dictate  \xC2\xB7  X profile", "\xE2\x80\xB9 \xE2\x80\xBA réponses  \xC2\xB7  Y dicter  \xC2\xB7  X fiche", "\xE2\x80\xB9 \xE2\x80\xBA cevaplar  \xC2\xB7  Y dikte  \xC2\xB7  X profil"))
                  : (group ? T3("Enter send  \xC2\xB7  \xE2\x80\xB9 \xE2\x80\xBA replies  \xC2\xB7  Esc", "Entrée envoyer  \xC2\xB7  \xE2\x80\xB9 \xE2\x80\xBA réponses  \xC2\xB7  Échap", "Enter gönder  \xC2\xB7  \xE2\x80\xB9 \xE2\x80\xBA cevaplar  \xC2\xB7  Esc")
                           : T3("Enter send  \xC2\xB7  \xE2\x80\xB9 \xE2\x80\xBA replies  \xC2\xB7  Tab profile", "Entrée envoyer  \xC2\xB7  \xE2\x80\xB9 \xE2\x80\xBA réponses  \xC2\xB7  Tab fiche", "Enter gönder  \xC2\xB7  \xE2\x80\xB9 \xE2\x80\xBA cevaplar  \xC2\xB7  Tab profil")));
    } else if (p.page == PhonePage::Sheet) {
        const mind::Bond b = bondOf(p.id);
        title(threadName(p.id), levelName(mind::levelOf(b)));
        float yy = top + 0.008f;
        const struct { const char* name; float v, lo; } bars[] = {{T3("Friendship", "Amitié", "Dostluk"), b.aff, -100}, {T3("Trust", "Confiance", "Güven"), b.trust, -100},
                                                                  {T3("Respect", "Respect", "Saygı"), b.resp, 0}, {T3("Loyalty", "Loyauté", "Sadakat"), b.loyal, 0}, {T3("Romance", "Amour", "Aşk"), b.rom, 0}};
        for (const auto& r : bars) {
            const float bx = L + 0.105f / g_aspect, bw = R - bx - 0.034f / g_aspect;
            menuText(r.name, L, yy, 0.0138f, fade(kInk, a), 0, 3);
            roundRect(bx, yy + 0.0065f, bw, 0.005f, 0.0025f, fade(0x2C2C2CFF, a));
            const float zero = r.lo < 0 ? bw / 2.f : 0.f, len = std::fabs(r.v) / 100.f * (bw - zero);
            if (len > 0.001f) roundRect(r.v < 0 ? bx + zero - len : bx + zero, yy + 0.0065f, len, 0.005f, 0.0025f, fade(r.v < 0 ? 0x8E8E8EFF : 0xFFFFFFFF, a));
            menuText(fmt("%.0f", double(r.v)), R, yy, 0.0132f, fade(kDim, a), 2, 3);
            yy += 0.0205f;
        }
        yy += 0.006f;
        const bool meeting = std::any_of(g_meet.begin(), g_meet.end(), [&](const Meeting& m) { return m.pid == p.id; });
        const bool sure = p.sure && now() - p.sure < 5000;
        const struct { std::string name, value; } rows_[kSheetRows] = {{T3("Ask them to come now", "Lui demander de venir", "Hemen gelmesini iste"), ""},
                                                                    {T3("Send money", "Envoyer de l'argent", "Para gönder"), fmt("\xE2\x80\xB9 $%d \xE2\x80\xBA", kCash[p.cash])},
                                                                    {T3("Cancel the meeting", "Annuler le rendez-vous", "Buluşmayı iptal et"), meeting ? "" : "-"},
                                                                    {sure ? T3("Press again to forget them", "Appuie encore pour l'oublier", "Unutmak için tekrar bas") : T3("Forget this contact", "Oublier ce contact", "Bu kişiyi unut"), ""}};
        const float rh = 0.0265f;
        for (int i = 0; i < kSheetRows; ++i, yy += rh) {
            if (i == p.sel) roundRect(L - 0.006f / g_aspect, yy, iw + 0.012f / g_aspect, rh - 0.002f, 0.008f, fade(0xFFFFFF22, a));
            menuText(rows_[i].name, L, yy + 0.0045f, 0.0152f, fade(i == 2 && !meeting ? 0x5A5A5AFF : i == p.sel ? 0xFFFFFFFF : 0xD6D6D6FF, a), 0, 3);
            menuText(rows_[i].value, R, yy + 0.0055f, 0.0142f, fade(kDim, a), 2, 3);
        }
        yy += 0.008f;
        const std::vector<mind::Memo>& m = memosOf(p.id);
        menuText(T3("WHAT THEY REMEMBER", "CE QU'IL OU ELLE RETIENT", "HATIRLADIKLARI"), L, yy, 0.0118f, fade(0x6C6C6CFF, a), 0, 3);
        menuText(std::to_string(m.size()), R, yy, 0.0118f, fade(0x6C6C6CFF, a), 2, 3);
        yy += 0.018f;
        if (m.empty()) menuText(T3("Nothing yet", "Rien pour l'instant", "Henüz bir şey yok"), L, yy, 0.0135f, fade(kDim, a), 0, 3);
        for (int i = std::max(0, p.sel - kSheetRows - 1); i < int(m.size()); ++i) {
            const std::vector<std::string> lines = wrapW(m[size_t(i)].text, 0.0135f, iw - 0.020f / g_aspect);
            const float h = 0.0172f * float(lines.size()) + 0.005f;
            if (yy + h > bottom + 0.004f) break;
            if (i == p.sel - kSheetRows) roundRect(L - 0.006f / g_aspect, yy - 0.001f, iw + 0.012f / g_aspect, h, 0.007f, fade(0xFFFFFF22, a));
            const float d = 0.004f + 0.005f * m[size_t(i)].imp;  // plus le point est gros, plus le souvenir compte
            roundRect(L + (0.0045f - d / 2.f) / g_aspect, yy + 0.0095f - d / 2.f, d / g_aspect, d, d / 2.f, fade(0xFFFFFFFF, a * (0.35f + 0.65f * m[size_t(i)].imp)));
            for (size_t k = 0; k < lines.size(); ++k) menuText(lines[k], L + 0.016f / g_aspect, yy + 0.001f + 0.0172f * float(k), 0.0135f, fade(0xD6D6D6FF, a), 0, 3);
            yy += h;
        }
        keys(p.sel >= kSheetRows ? (pad_ ? T3("X erase this memory  \xC2\xB7  B back", "X effacer ce souvenir  \xC2\xB7  B retour", "X bu anıyı sil  \xC2\xB7  B geri")
                                         : T3("Del erase this memory  \xC2\xB7  Esc back", "Suppr effacer ce souvenir  \xC2\xB7  Échap retour", "Del bu anıyı sil  \xC2\xB7  Esc geri"))
                                 : (pad_ ? T3("A select  \xC2\xB7  B back", "A valider  \xC2\xB7  B retour", "A seç  \xC2\xB7  B geri") : T3("Enter select  \xC2\xB7  Esc back", "Entrée valider  \xC2\xB7  Échap retour", "Enter seç  \xC2\xB7  Esc geri")));
    } else {
        const int n = int(g_contacts.size()) + 1, vis = int((bottom - top) / 0.036f);
        title(T3("New group", "Nouveau groupe", "Yeni grup"), fmt(T3("%d of 5 people", "%d personne(s) sur 5", "%d / 5 kişi"), int(p.pick.size())));
        p.scroll = std::clamp(p.scroll, std::max(0, p.sel - vis + 1), p.sel);
        for (int i = p.scroll; i < std::min(n, p.scroll + vis); ++i) {
            const float ry = top + 0.036f * float(i - p.scroll) + 0.003f;
            if (i == p.sel) roundRect(L - 0.006f / g_aspect, ry, iw + 0.012f / g_aspect, 0.033f, 0.010f, fade(0xFFFFFF22, a));
            if (i == n - 1) {
                menuText(T3("Create the group", "Créer le groupe", "Grubu oluştur"), x + W / 2.f, ry + 0.0075f, 0.0162f, fade(p.pick.size() >= 2 ? 0xFFFFFFFF : 0x5A5A5AFF, a), 1, 2);
                continue;
            }
            const Contact& c = g_contacts[size_t(i)];
            const bool on = std::find(p.pick.begin(), p.pick.end(), c.id) != p.pick.end();
            roundRect(L, ry + 0.0085f, 0.016f / g_aspect, 0.016f, 0.004f, fade(on ? 0xFFFFFFFF : 0x383838FF, a));
            menuText(c.name, L + 0.027f / g_aspect, ry + 0.0075f, 0.0162f, fade(kInk, a), 0, 3);
        }
        keys(pad_ ? T3("A pick  \xC2\xB7  B back", "A choisir  \xC2\xB7  B retour", "A seç  \xC2\xB7  B geri") : T3("Enter pick  \xC2\xB7  Esc back", "Entrée choisir  \xC2\xB7  Échap retour", "Enter seç  \xC2\xB7  Esc geri"));
    }
}
