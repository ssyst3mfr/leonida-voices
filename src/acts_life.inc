// Travail pour le joueur et vie sociale (actions liees a l'endroit, here_acts.h). Idees des mods cites dans THIRD-PARTY.md
// (ViceNET surtout) ; code ecrit pour celui-ci. Inclus apres les fonctions de dessin de voices.cpp.

int numberIn(const std::string& s) {  // le premier nombre d'un texte, -1 sinon
    for (size_t i = 0; i < s.size(); ++i)
        if (s[i] >= '0' && s[i] <= '9') return atoi(s.c_str() + i);
    return -1;
}
std::string placeName(Vector3 at) {  // jamais vide : hors de tout quartier connu, « Leonida »
    const std::string d = districtAt(at.x, at.y);
    return d.empty() ? std::string("Leonida") : d;
}
int gameHour() { return vh::invoke<int>(id::GET_CLOCK_HOURS); }

// Un endroit ou un pieton tient debout, pres de la : le trottoir d'abord.
Vector3 footSpot(Vector3 at) {
    for (BOOL pavement : {TRUE, FALSE}) {
        alignas(16) float o[4] = {};
        if (safe<bool>(id::GET_SAFE_COORD_FOR_PED, at, pavement, reinterpret_cast<uint64_t>(o), pavement ? 13 : 12) && std::isfinite(o[0]) &&
            flat(vec(o[0], o[1], o[2]), at) < 45.f)
            return vec(o[0], o[1], o[2]);
    }
    return at;
}
Npc* liveContact(int pid) {
    for (Npc& n : g_npcs)
        if (pid && n.pid == pid && alive(n.ped)) return &n;
    return nullptr;
}
// Fait revenir un contact a cet endroit (rendez-vous, chez lui), avec sa memoire.
std::unordered_map<int, uint64_t> g_coming;
void bringContact(int pid, Vector3 at, float deg, std::function<void(Npc&)> then) {
    const Contact* c = nullptr;
    for (const Contact& x : g_contacts)
        if (x.id == pid) c = &x;
    if (!c || now() < g_coming[pid]) return;
    g_coming[pid] = now() + 30000;
    const uint64_t model = c->model;
    gameJob([pid, at, deg, model, then] {
        if (liveContact(pid)) return;
        Ped np;
        std::string why;
        if (!vspawn::ped(model, at, 0.f, &np, &why)) return logf("contact %d : pas revenu (%s)", pid, why.c_str());
        vh::invoke<void>(id::SET_ENTITY_HEADING, np, capDeg(deg));
        Npc& n = meet(np);
        applyContact(n, pid);
        requestVoice(n.bucket, true);
        hold(n);
        n.lastTalk = now(), n.mode = Mode::Listening, n.posted = now() + 1800000;
        logf("contact %d : %s est la", pid, n.name.c_str());
        then(n);
    });
}

// ---------------------------------------------------------------------------------------------------------------
// Employes : un metier, une paie chaque jour du jeu, une recette pour ceux qui vendent, cinq niveaux.
// ---------------------------------------------------------------------------------------------------------------
struct JobKind {
    std::initializer_list<const char*> words;  // debuts de mots, sans accent
    int wage, makes;                           // $ par jour du jeu : ce qu'il demande, ce qu'il rapporte (0 : il ne vend rien)
    bool guards = false;                       // il te protege des l'embauche
};
const JobKind& jobKind(const std::string& title) {
    static const JobKind k[] = {
        {{"guard", "bodyguard", "secur", "garde", "protect", "koruma", "hitman", "muscle", "bouncer", "videur"}, 250, 0, true},
        {{"driver", "chauffeur", "conduct", "sofor", "pilot"}, 180, 0},
        {{"deal", "hustl", "satici", "torbaci"}, 140, 620},
        {{"clerk", "shop", "store", "cash", "manag", "gerant", "caiss", "vend", "seller", "kasiyer", "bar", "serv", "waiter"}, 150, 430},
        {{"mecan", "mechan", "garag", "tamir"}, 200, 480},
        {{}, 130, 320},
    };
    const std::string q = " " + simplify(title);
    for (const JobKind& j : k)
        for (const char* w : j.words)
            if (q.find(std::string(" ") + w) != std::string::npos) return j;
    return k[std::size(k) - 1];
}
std::unordered_map<int, uint64_t> g_workFrom;  // employe -> sa recette est comptee jusque-la
int madeSince(int pid, const std::string& job, int level) {
    auto it = g_workFrom.find(pid);
    if (it == g_workFrom.end()) return g_workFrom[pid] = now(), 0;
    const float days = float(now() - it->second) / 2880000.f;  // un jour du jeu : 48 minutes
    it->second = now();
    return int(float(jobKind(job).makes) * days * (1.f + 0.35f * float(level - 1)) * float(irand(80, 120)) / 100.f);
}
void payday() {
    struct Due {
        int pid, wage;
    };
    std::vector<Due> due;
    int total = 0;
    for (const Contact& c : g_contacts) {
        Npc* live = liveContact(c.id);
        const std::wstring sec = contactSec(c.id);
        const std::string job = live ? live->job : memGet(sec, L"job");
        if (job.empty()) continue;
        const int wage = live ? live->wage : atoi(memGet(sec, L"wage").c_str());
        const int made = madeSince(c.id, job, live ? live->level : std::max(1, atoi(memGet(sec, L"level").c_str())));
        if (live) live->earned += made;
        else if (made > 0) memSet(sec, L"earned", std::to_string(atoi(memGet(sec, L"earned").c_str()) + made));
        due.push_back({c.id, wage}), total += wage;
    }
    if (total <= 0) return;
    gameJob([due, total] {
        int64_t cash = 0;
        if (wallet::read(&cash) == wallet::Result::Ok && cash > total && wallet::set(cash - total) == wallet::Result::Ok)
            return status(fmt(T3("Payday: $%d for your staff", "Jour de paie : %d $ pour tes employés", "Maaş günü: çalışanların için %d $"), total), 6000);
        for (const Due& d : due)  // pas assez : tu leur dois leur journee
            if (Npc* n = liveContact(d.pid)) n->owed += d.wage, feel(*n, "unpaid"), note(n->ped, "the player didn't pay your day's work");
            else memSet(contactSec(d.pid), L"owed", std::to_string(atoi(memGet(contactSec(d.pid), L"owed").c_str()) + d.wage));
        status(fmt(T3("You can't pay your staff: you owe them $%d", "Tu ne peux pas payer tes employés : tu leur dois %d $", "Çalışanlarına ödeyemiyorsun: onlara %d $ borçlusun"), total), 7000);
    });
}
void staffTick() {  // toutes les 2 s
    static int day = -1;
    static bool counted = false;
    static std::vector<std::pair<Ped, int>> trained;
    if (!counted) {
        counted = true;
        for (const Contact& c : g_contacts)
            if (!memGet(contactSec(c.id), L"job").empty()) g_workFrom[c.id] = now();
    }
    const int d = gameDay();
    if (day < 0) day = d;
    if (d >= 0 && d != day) day = d, payday();
    for (const Npc& n : g_npcs) {  // entraine : il vise mieux et encaisse plus
        if (n.job.empty() || n.level < 2 || !alive(n.ped)) continue;
        const std::pair<Ped, int> key{n.ped, n.level};
        if (std::find(trained.begin(), trained.end(), key) != trained.end()) continue;
        if (trained.size() > 30) trained.clear();
        trained.push_back(key);
        const int most = maxHp(n.ped) + 60 * (n.level - 1);
        safe<void>(id::SET_PED_ACCURACY, n.ped, std::min(95, 30 + 14 * n.level));
        safe<void>(id::SET_ENTITY_MAX_HEALTH, n.ped, most);
        vh::invoke<void>(id::SET_ENTITY_HEALTH, n.ped, most, Entity{}, FALSE, FALSE);
    }
}
bool staffAct(Npc& n, const Act& r) {
    const std::string& a = r.name;
    if (a == "hire") {
        std::string title;  // « guard, $200 a day » : le nombre est la paie
        for (char c : r.place.substr(0, std::min(r.place.find_first_of("0123456789$,;("), r.place.size())))
            if (title.size() < 24) title += c;
        while (!title.empty() && title.back() == ' ') title.pop_back();
        const int said = r.n > 0 ? r.n : numberIn(r.place);
        n.job = title.empty() ? "worker" : title;
        n.wage = std::clamp(said > 0 ? said : jobKind(n.job).wage, 10, 5000);
        n.earned = 0;
        addContact(n);
        g_workFrom[n.pid] = now();
        remember(n, fmt("the player hired you as %s for $%d a day", n.job.c_str(), n.wage));
        saveMemory(n);
        if (jobKind(n.job).guards && n.mode != Mode::Bodyguard) {
            n.mode = Mode::Bodyguard, n.defend = true, n.stayInCar = false, n.posted = 0;
            armIfNeeded(n.ped);
            startFollow(n);
        }
        status(fmt(T3("%s now works for you: $%d a day (in your contacts)", "%s travaille pour toi : %d $ par jour (dans tes contacts)", "%s artık senin için çalışıyor: günde %d $ (rehberinde)"), n.name.c_str(), n.wage), 7000);
        return true;
    }
    if (a == "fired") {
        n.earned += madeSince(n.pid, n.job, n.level);
        if (n.earned > 0) payPlayer(n.name, n.earned);  // il rend la caisse en partant
        remember(n, "the player fired you from your job as " + n.job);
        n.job.clear(), n.wage = n.earned = 0, n.level = 1, n.trust = std::max(-5, n.trust - 2);
        saveMemory(n);
        if (n.mode == Mode::Following || n.mode == Mode::Bodyguard) n.mode = Mode::Listening, n.defend = false, stopTask(n.ped);
        return true;
    }
    if (a == "get_raise") {
        n.wage = std::clamp(r.n > 0 ? r.n : n.wage * 5 / 4, 10, 5000);
        n.trust = std::min(5, n.trust + 1);
        remember(n, fmt("your pay is now $%d a day", n.wage));
        saveMemory(n);
        status(fmt(T3("%s now gets $%d a day", "%s gagne maintenant %d $ par jour", "%s artık günde %d $ alıyor"), n.name.c_str(), n.wage), 5000);
        return true;
    }
    if (a == "train") {
        if (n.level >= 5) return refuse(n, T3("already at the top level", "déjà au niveau maximum", "zaten en üst seviyede"));
        const int cost = 500 * n.level;
        const Ped ped = n.ped;
        chargePlayer(n, cost, [ped, cost] {
            Npc* m = findNpc(ped);
            if (!m) return;
            m->wallet -= cost, ++m->level;  // l'argent va au formateur
            feel(*m, "trained");
            remember(*m, fmt("the player paid for your training: you're level %d now", m->level));
            saveMemory(*m);
            status(fmt(T3("%s is now level %d", "%s passe au niveau %d", "%s artık %d. seviye"), m->name.c_str(), m->level), 6000);
        });
        return true;
    }
    if (a == "collect_earnings") {
        n.earned += madeSince(n.pid, n.job, n.level);
        if (n.earned <= 0) return refuse(n, T3("nothing earned yet", "rien gagné pour l'instant", "henüz kazanç yok"));
        payPlayer(n.name, n.earned);
        n.earned = 0;
        saveMemory(n);
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------------------------------------------------
// Au comptoir : un vrai client du coin s'approche, repart servi ou sans rien.
// ---------------------------------------------------------------------------------------------------------------
void counterJob(Ped ped, Ped customer, Vector3 till, bool serve) {
    const char* act = serve ? "serve_customer" : "refuse_customer";
    const Extra held(customer);
    if (flat(coords(ped), till) > 2.4f) walkTo(ped, act, till, 2.0f, 15000);
    vh::invoke<void>(id::TASK_GO_TO_ENTITY, customer, ped, 20000, 1.8f, 1.2f);
    waitFor(ped, act, 18000, [&] { return downed(customer) || flat(coords(customer), coords(ped)) < 2.8f; });
    if (!onJob(ped, act) || downed(customer) || flat(coords(customer), coords(ped)) > 5.f) return;
    face(ped, coords(customer)), face(customer, coords(ped));
    WAIT(1300);
    if (serve) {
        if (!workFor(ped, act, 4000, "0x2380A8BF", "0x2380A8BF") || downed(customer)) return;
        if (const Gesture* g = gestureOf("thumbs_up")) runGesture(customer, *g);
        if (Npc* m = findNpc(ped)) (m->job.empty() ? m->wallet : m->earned) += irand(12, 90);
    } else {
        if (const Gesture* g = gestureOf("dismiss")) runGesture(ped, *g);
        if (const Gesture* g = gestureOf("shrug"); g && alive(customer)) runGesture(customer, *g);
    }
    if (alive(customer)) vh::invoke<void>(id::TASK_WANDER_STANDARD, customer, 10.f, 10);
}

// ---------------------------------------------------------------------------------------------------------------
// Course de taxi : le joueur conduit, le PNJ paie et note.
// ---------------------------------------------------------------------------------------------------------------
// Point GPS du joueur, par la fonction du jeu (elle trace aussi l'itineraire) si ses octets sont ceux attendus ; sinon la native.
bool guardedWaypoint(uint64_t base, const float* xy, float z) {
    __try {
        const uint64_t rd = base + 0x00D8A760;  // mov rax, [rip + X]
        void* mgr = *reinterpret_cast<void**>(rd + 7 + *reinterpret_cast<const int32_t*>(rd + 3));
        if (!mgr) return false;
        reinterpret_cast<void(__fastcall*)(void*, const float*, float, uint64_t)>(base + 0x022E06E0)(mgr, xy, z, 0);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
void setWaypoint(Vector3 at) {
    static const uint64_t base = [] {
        const uint8_t set[] = {0x48, 0x83, 0xec, 0x38, 0xc5, 0xfb, 0x10, 0x02, 0x48, 0x8d, 0x54, 0x24}, mgr[] = {0x48, 0x8b, 0x05, 0x01, 0x1b, 0x77, 0x06, 0xc3};
        const uint64_t b = reinterpret_cast<uint64_t>(getGameBase());
        const bool ok = getGameVersion() == vspawn::kBuild && readable(b + 0x022E06E0, sizeof set) && readable(b + 0x00D8A760, sizeof mgr) &&
                        !memcmp(reinterpret_cast<const void*>(b + 0x022E06E0), set, sizeof set) && !memcmp(reinterpret_cast<const void*>(b + 0x00D8A760), mgr, sizeof mgr);
        logf("point GPS : %s", ok ? "fonction du jeu" : "native");
        return ok ? b : 0;
    }();
    alignas(16) const float xy[4] = {at.x, at.y, at.z, 0.f};
    if (base && guardedWaypoint(base, xy, at.z)) return;
    safe<void>(id::SET_WAYPOINT_OFF);
    safe<void>(id::SET_NEW_WAYPOINT_AT_COORD, at.x, at.y, at.z, 0);
}

void fareJob(Ped ped, std::string place) {
    const char* act = "taxi_fare";
    const Ped p = me();
    const Vehicle v = vehicleOf(p);
    if (!walkToEnt(ped, act, v, 7.f, 40000, 1.8f) || !exists(v)) return;
    const int seat = vh::invoke<int>(id::GET_VEHICLE_MAX_NUMBER_OF_PASSENGERS, v) > 2 && vh::invoke<bool>(id::IS_VEHICLE_SEAT_FREE, v, 2) ? 2 : freePassengerSeat(v);
    enterVehicle(ped, v, seat, true);
    if (!waitFor(ped, act, 16000, [&] { return inVehicle(ped); })) {
        if (!onJob(ped, act) || !exists(v) || flat(coords(ped), coords(v)) > 6.f) return;
        vh::invoke<void>(id::SET_PED_INTO_VEHICLE, ped, v, seat);
    }
    Vector3 to;
    if (place.empty() || !districtCoords(place, &to)) {  // il choisit un quartier a une bonne distance
        std::vector<Vector3> l;
        for (const District& d : g_districts)
            if (const float m = flat(vec(d.x, d.y, 0.f), coords(v)); m > 600.f && m < 2400.f) l.push_back(vec(d.x, d.y, coords(v).z));
        if (l.empty()) return;
        to = l[size_t(irand(0, int(l.size()) - 1))];
    }
    to = roadNear(to, coords(v).z);
    const float way = flat(coords(v), to);
    const int fare = std::clamp(int(14.f + way * 0.04f), 15, 500);
    setWaypoint(to);
    const std::string where = districtAt(to.x, to.y);
    status(fmt(T3("Drive %s to %s: $%d", "Emmène %s à %s : %d $", "%s yolcusunu götür (%s): %d $"), nameOf(ped).c_str(), where.c_str(), fare), 8000);
    sayLater(ped, "you just got into the player's car as a taxi passenger going to " + where);
    const float body = safe<float>(id::GET_VEHICLE_BODY_HEALTH, v);
    const uint64_t start = now();
    uint64_t alone = 0;
    const bool there = waitFor(ped, act, 1200000, [&] {
        if (!exists(v) || !inVehicle(ped)) return true;
        if (playerAboard(v)) alone = 0;
        else if (!alone) alone = now();
        if (alone && now() - alone > 45000) return true;
        return flat(coords(v), to) < 40.f && speedOf(v) < 1.5f;
    });
    if (!onJob(ped, act)) return;
    const bool arrived = there && exists(v) && inVehicle(ped) && flat(coords(v), to) < 60.f;
    if (inVehicle(ped)) vh::invoke<void>(id::TASK_LEAVE_ANY_VEHICLE, ped, 0, 0);
    if (arrived) {
        const float broken = std::max(0.f, body - safe<float>(id::GET_VEHICLE_BODY_HEALTH, v));
        int stars = 5 - (broken > 250.f ? 2 : broken > 60.f ? 1 : 0) - (now() - start > uint64_t(way / 9.f + 60.f) * 1000 ? 1 : 0);
        if (vh::invoke<int>(id::GET_PLAYER_WANTED_LEVEL, p) > 0) --stars;
        const std::string name = nameOf(ped);
        payPlayer(name, fare + (stars == 5 ? fare / 5 : 0));
        status(fmt(T3("%s rates your driving %d/5", "%s note ta conduite %d/5", "%s sürüşüne %d/5 verdi"), name.c_str(), stars), 7000);
        if (Npc* n = findNpc(ped)) feel(*n, "ride");
        note(ped, fmt("the player drove you to %s as a taxi: you gave %d stars out of 5", where.c_str(), stars));
    }
    WAIT(2500);
    if (Npc* m = findNpc(ped); m && onJob(ped, act)) m->resumeMode = Mode::Idle, endChain(*m, "course finie", Mode::Gone), vh::invoke<void>(id::TASK_WANDER_STANDARD, ped, 10.f, 10);
}

// Livraison : il porte le sac a une vraie personne du coin et te ramene l'argent.
void deliveryJob(Ped ped, int price) {
    const char* act = "delivery_job";
    if (!walkToEnt(ped, act, me(), 2.0f, 20000)) return;
    takeBag(ped);
    Ped to;
    float best = 1e9f;
    const Vector3 c = coords(ped);
    for (const Ped& o : nearbyPeds(ped)) {
        if (o == ped || o == me() || !alive(o) || !vh::invoke<bool>(id::IS_PED_HUMAN, o) || inVehicle(o) || companion(o) || protectedPed(o) || isCop(groupOf(o))) continue;
        float d = dist(coords(o), c);
        if (d > 160.f) continue;
        if (d < 25.f) d += 200.f;  // plutot quelqu'un un peu plus loin
        if (d < best) best = d, to = o;
    }
    if (!to.valid()) return leaveBag(ped), tell(T3("%s found no customer", "%s n'a trouvé aucun client", "%s müşteri bulamadı"), nameOf(ped));
    {
        const Extra held(to);
        vh::invoke<void>(id::TASK_STAND_STILL, to, 120000);
        const bool met = walkToEnt(ped, act, to, 1.6f, 120000, 2.0f) && !downed(to);
        leaveBag(ped);
        if (!met) return;
        if (const PairAnim* pa = pairOf("handshake")) runPair(ped, to, *pa);
        if (alive(to)) vh::invoke<void>(id::TASK_WANDER_STANDARD, to, 10.f, 10);
    }
    const int sum = std::clamp(price > 0 ? price : irand(60, 240), 10, 3000);
    if (walkToEnt(ped, act, me(), 2.4f, 150000, 2.0f)) return pay(ped, sum, "livraison");
    if (Npc* m = findNpc(ped); m && !downed(ped)) m->owed -= sum, note(ped, fmt("you still have the $%d of the delivery for the player", sum));
}

// ---------------------------------------------------------------------------------------------------------------
// Main dans la main (methode de ViceNET : le mode du jeu, il marche et parle avec toi). A l'arret surtout : en marchant la main
// se lache et revient.
// ---------------------------------------------------------------------------------------------------------------
void handsJob(Ped ped) {
    const char* act = "hold_hands";
    constexpr uint32_t kMood = 0x81038CCAu;
    const Ped p = me();
    if (!walkToEnt(ped, act, p, 1.6f, 20000)) return;
    auto flag = [](const Ped& x, int f, bool on) { vh::invoke<void>(id::SET_PED_CONFIG_FLAG, x, f, BOOL(on)); };
    auto wrist = [](const Ped& x, const char* bone) {
        return vh::invoke<Vector3>(id::GET_WORLD_POSITION_OF_ENTITY_BONE, x, vh::invoke<int>(id::GET_ENTITY_BONE_INDEX_BY_NAME, x, int(joaat(bone))));
    };
    safe<void>(id::PUSH_TEMPORARY_MOOD_ON_PED, ped, kMood);
    flag(ped, 745, true), flag(p, 836, false), flag(p, 927, true);
    safe<void>(id::SET_PED_KEEP_PARTNER_MOTION, ped, TRUE);
    const Entity group = vh::invoke<Entity>(id::GET_PED_GROUP_INDEX, p);
    if (group.valid()) vh::invoke<void>(id::SET_PED_AS_GROUP_MEMBER, ped, group);
    safe<void>(id::SET_PED_CAN_PLAY_AMBIENT_ANIMS, ped, FALSE);
    uint64_t asked = 0, apart = 0;
    const uint64_t end = now() + 600000;
    while (now() < end && onJob(ped, act) && alive(p) && !inVehicle(p) && !inVehicle(ped)) {
        const float d = dist(coords(p), coords(ped));
        if (d > 12.f) break;
        const bool joined = d < 4.f && (dist(wrist(p, "skel_r_hand"), wrist(ped, "skel_l_hand")) < 0.25f || dist(wrist(p, "skel_l_hand"), wrist(ped, "skel_r_hand")) < 0.25f);
        if (joined) apart = 0;
        else if (!apart) apart = now();
        if (!asked || (apart && now() - apart > 2000 && now() - asked > 4000)) {
            safe<void>(id::TASK_FOLLOW_AND_CONVERSE_WITH_PED, ped, p, 0, 0, -1.f, 0.25f, uint64_t(0x680), 0.f, 0.f, 1.5f, 2.f, 4, Entity{});
            vh::invoke<void>(id::SET_PED_KEEP_TASK, ped, TRUE);
            asked = now(), apart = 0;
        }
        WAIT(250);
    }
    flag(p, 927, false);
    if (!exists(ped)) return;
    flag(ped, 745, false);
    safe<void>(id::SET_PED_CAN_PLAY_AMBIENT_ANIMS, ped, TRUE);
    safe<void>(id::SET_PED_KEEP_PARTNER_MOTION, ped, FALSE);
    safe<void>(id::REMOVE_TEMPORARY_MOOD_FROM_PED, ped, kMood);
    safe<void>(id::REMOVE_PED_FROM_GROUP, ped);
    if (onJob(ped, act)) stopTask(ped);
}

// ---------------------------------------------------------------------------------------------------------------
// Rendez-vous : a l'heure dite (celle du jeu) il est la-bas, meme s'il t'a quitte entre-temps.
// ---------------------------------------------------------------------------------------------------------------
struct Meeting {
    int pid = 0, day = 0, hour = 0;  // jour de la semaine et heure du jeu
    Vector3 at{};
    bool walking = false, told = false;  // told : rappel deja affiche
};
std::vector<Meeting> g_meet;
bool g_meetRead = false;
void saveMeetings() {
    std::vector<std::string> l;
    for (const Meeting& m : g_meet) l.push_back(fmt("%d %d %d %.1f %.1f %.1f", m.pid, m.day, m.hour, m.at.x, m.at.y, m.at.z));
    memSet(L"meetings", L"list", packList(l));
}
void readMeetings() {
    if (g_meetRead) return;
    g_meetRead = true;
    for (const std::string& s : unpackList(memGet(L"meetings", L"list"))) {
        Meeting m;
        float x, y, z;
        if (sscanf_s(s.c_str(), "%d %d %d %f %f %f", &m.pid, &m.day, &m.hour, &x, &y, &z) == 6) m.at = vec(x, y, z), g_meet.push_back(m);
    }
}
bool dropMeeting(int pid) {
    readMeetings();
    const size_t had = g_meet.size();
    g_meet.erase(std::remove_if(g_meet.begin(), g_meet.end(), [pid](const Meeting& o) { return o.pid == pid; }), g_meet.end());
    if (g_meet.size() == had) return false;
    removeMarks(fmt("meet%d", pid));
    saveMeetings();
    return true;
}
int minutesTo(const Meeting& m) {  // minutes du jeu avant l'heure ; negatif : en cours ou passe
    const int left = (m.day * 1440 + m.hour * 60 - (gameDay() * 1440 + gameHour() * 60 + vh::invoke<int>(id::GET_CLOCK_MINUTES)) + 20160) % 10080;
    return left > 2880 ? left - 10080 : left;
}
void withContact(int pid, const std::function<void(Npc&)>& f);  // phone.inc
void meetingsTick() {  // toutes les 2 s
    readMeetings();
    const Vector3 pc = coords(me());
    for (size_t i = 0; i < g_meet.size(); ++i) {
        Meeting& m = g_meet[i];
        const std::string tag = fmt("meet%d", m.pid);
        const Contact* c = nullptr;
        for (const Contact& x : g_contacts)
            if (x.id == m.pid) c = &x;
        const int left = minutesTo(m);
        Npc* n = liveContact(m.pid);
        const float away = flat(pc, m.at);
        const bool met = n && left <= 10 && away < 9.f && flat(coords(n->ped), m.at) < 12.f;
        if (!c || left < -180 || met) {
            const std::string where = placeName(m.at);
            if (c && met) {
                n->posted = now() + 300000, n->lastTalk = now();
                n->greetOnArrive = true;
                feel(*n, "met");
                remember(*n, fmt(T3("the player came to your meeting: %s", "le joueur est venu à votre rendez-vous : %s", "oyuncu buluşmanıza geldi: %s"), where.c_str()), 0.55f);
                saveMemory(*n);
                smsEvent(m.pid, fmt(T3("You met up: %s", "Vous vous êtes retrouvés : %s", "Buluştunuz: %s"), where.c_str()));
            } else if (c) {  // pose un lapin
                const int pid = m.pid;
                const std::string name = c->name;
                withContact(pid, [&](Npc& w) {
                    w.trust = std::max(-5, w.trust - 1);
                    remember(w, fmt(T3("the player stood you up: %s", "le joueur t'a posé un lapin : %s", "oyuncu seni ekti: %s"), where.c_str()), 0.7f);
                    feel(w, "stood_up");
                });
                smsEvent(pid, fmt(T3("You missed the meeting: %s", "Tu as raté le rendez-vous : %s", "Buluşmayı kaçırdın: %s"), where.c_str()));
                status(fmt(T3("You missed your meeting with %s", "Tu as raté ton rendez-vous avec %s", "%s ile buluşmayı kaçırdın"), name.c_str()), 6000);
                removeMarks(tag);
                g_meet.erase(g_meet.begin() + long(i));
                saveMeetings();
                return smsMissed(pid, where);
            }
            removeMarks(tag);
            g_meet.erase(g_meet.begin() + long(i));
            saveMeetings();
            return;
        }
        addMark(Entity{}, m.at, fmt("%s %02d:00", c->name.c_str(), m.hour), false, 8000, tag);
        if (left <= 30 && left > 0 && !m.told) {
            m.told = true;
            status(fmt(T3("Meeting with %s in %d min (on your map)", "Rendez-vous avec %s dans %d min (sur ta carte)", "%s ile buluşma: %d dakika sonra (haritanda)"), c->name.c_str(), left), 7000);
        }
        if (left > 10 || away > 170.f || m.walking) continue;
        m.walking = true;  // le joueur approche et c'est l'heure
        const Vector3 at = footSpot(vec(m.at.x, m.at.y, std::fabs(m.at.z - pc.z) > 40.f ? roadNear(m.at, pc.z).z : m.at.z));
        m.at = at;
        auto wait = [at](Npc& w) {
            w.posted = now() + 1800000, w.lastTalk = now(), w.mode = Mode::Listening;
            goTo(w.ped, at, 1.3f);
        };
        if (n) {
            if (n->mode != Mode::Following && n->mode != Mode::Bodyguard) hold(*n), wait(*n);
        } else if (away > 25.f) bringContact(m.pid, at, 0.f, wait);
        else m.walking = false;  // pas sous les yeux du joueur
    }
}
int meetingHour(const Act& r) {
    const std::string q = " " + simplify(r.place) + " ";
    if (q.find("midnight") != std::string::npos || q.find("minuit") != std::string::npos || q.find("gece yarisi") != std::string::npos) return 0;
    if (q.find(" noon") != std::string::npos || q.find(" midi ") != std::string::npos) return 12;
    int h = numberIn(r.place);
    if (h >= 0 && h < 12 && q.find("pm") != std::string::npos) h += 12;
    if (h < 0 || h > 24) h = r.n > 0 && r.n <= 24 ? r.n : gameHour() + 2;
    return h % 24;
}

// ---------------------------------------------------------------------------------------------------------------
// Chez lui : « tu habites ici ». Quand tu reviens dans ce logement, il y est.
// ---------------------------------------------------------------------------------------------------------------
struct Home {
    int pid = 0;
    Vector3 at{};
    float deg = 0.f;
    uint64_t next = 0;
};
std::vector<Home> g_homes;
std::string homeName(const std::string& home) { return home.substr(0, home.find('|')); }
bool parseHome(int pid, const std::string& s, Home* h) {
    const size_t b = s.find('|');
    float x, y, z, deg;
    if (b == std::string::npos || sscanf_s(s.c_str() + b, "|%f|%f|%f|%f", &x, &y, &z, &deg) != 4) return false;
    h->pid = pid, h->at = vec(x, y, z), h->deg = deg;
    return true;
}
void homesTick() {  // toutes les 2 s
    static bool read = false;
    if (!read) {
        read = true;
        Home h;
        for (const Contact& c : g_contacts)
            if (parseHome(c.id, memGet(contactSec(c.id), L"home"), &h)) g_homes.push_back(h);
    }
    if (g_homes.empty()) return;
    const Ped p = me();
    const Vector3 pc = coords(p);
    for (Home& h : g_homes) {
        if (flat(pc, h.at) > 45.f || std::fabs(pc.z - h.at.z) > 9.f || now() < h.next) continue;
        if (liveContact(h.pid)) {
            h.next = now() + 60000;
            continue;
        }
        if (!indoors(p) || flat(pc, h.at) < 2.5f) continue;  // la piece est chargee quand le joueur est entre
        h.next = now() + 120000;
        const Vector3 at = h.at;
        bringContact(h.pid, at, h.deg, [](Npc& n) {
            const int room = vh::invoke<int>(id::GET_INTERIOR_FROM_ENTITY, me());  // sinon le jeu ne le dessine pas dans la piece
            if (room) safe<void>(id::FORCE_ROOM_FOR_ENTITY, n.ped, room, safe<uint32_t>(id::GET_ROOM_KEY_FROM_ENTITY, me()));
            n.greetOnArrive = true;
            playHere(n.ped, scenHash("stand_cellphone"));
        });
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Les autres : un ami qui arrive, deux personnes qui se rencontrent, une fete.
// ---------------------------------------------------------------------------------------------------------------
void friendJob(Ped ped) {
    const Vector3 c = coords(me());
    std::vector<uint64_t> looks;  // quelqu'un comme les gens du coin : ces modeles sont deja charges
    for (const Ped& o : nearbyPeds(me())) {
        const std::string g = groupOf(o);
        if (o != ped && o != me() && alive(o) && vh::invoke<bool>(id::IS_PED_HUMAN, o) && !companion(o) && !protectedPed(o) && !isCop(g) && !isGang(g)) looks.push_back(modelOf(o));
    }
    if (looks.empty()) looks = keysOf({"a_f_y_aa_genpop_casual_mixed_mid_00", "a_m_y_aa_genpop_casual_mixed_mid_00", "a_f_y_kl_genpop_casual_mixed_mid_00"});
    const Vector3 f = forwardOf(me());
    const Vector3 at = footSpot(roadNear(vec(c.x - f.x * 38.f, c.y - f.y * 38.f, c.z), c.z));
    Ped np;
    std::string why;
    if (!vspawn::ped(looks[size_t(irand(0, int(looks.size()) - 1))], at, 0.f, &np, &why)) {
        logf("ami : pas venu (%s)", why.c_str());
        return tell(T3("%s's friend can't come", "L'ami de %s ne peut pas venir", "%s: arkadaşı gelemiyor"), nameOf(ped));
    }
    const std::string host = nameOf(ped);
    Npc& n = meet(np);  // peut deplacer g_npcs
    requestVoice(n.bucket, true);
    hold(n);
    n.trust = std::max(n.trust, 1);
    remember(n, host + " is your friend and just called you over to meet the player");
    n.target = me(), n.fast = false, n.greetOnArrive = true, n.lastTalk = now();
    const std::string name = n.name;
    startChain(n, Npc::Chain::Goto, "come");
    note(ped, name + " is your friend: you called them over to meet the player");
    status(fmt(T3("%s, a friend of %s, is on the way", "%s arrive, c'est quelqu'un que connaît %s", "%s geliyor (arkadaşı: %s)"), name.c_str(), host.c_str()), 6000);
}

void matchJob(Ped ped, Ped other) {
    const char* act = "matchmake";
    const Extra held(other);
    vh::invoke<void>(id::TASK_STAND_STILL, other, 25000);
    if (!walkToEnt(ped, act, other, 1.6f, 25000) || downed(other)) return;
    face(ped, coords(other)), face(other, coords(ped));
    WAIT(1300);
    if (const PairAnim* pa = pairOf("handshake")) runPair(ped, other, *pa);
    if (!onJob(ped, act) || downed(other)) return;
    face(ped, coords(other), 9000), face(other, coords(ped), 9000);
    if (const Gesture* g = gestureOf("laugh")) runGesture(other, *g);
    if (const Gesture* g = gestureOf("nod")) runGesture(ped, *g);
    if (!waitFor(ped, act, 3000, [] { return false; }) && !onJob(ped, act)) return;
    const std::string mine = nameOf(ped), theirs = meet(other).name;
    note(other, "the player introduced you to " + mine + " and you two hit it off");
    note(ped, "the player introduced you to " + theirs + " and you two hit it off");
    vh::invoke<void>(id::TASK_WANDER_STANDARD, other, 10.f, 10);
    vh::invoke<void>(id::TASK_FOLLOW_TO_OFFSET_OF_ENTITY, ped, other, vec(0.9f, 0.f, 0.f), 1.2f, -1, 1.5f, TRUE, FALSE, FALSE, FALSE, FALSE);
    vh::invoke<void>(id::SET_PED_KEEP_TASK, ped, TRUE);
    status(fmt(T3("%s and %s leave together", "%s et %s partent ensemble", "%s ve %s birlikte gidiyor"), mine.c_str(), theirs.c_str()), 6000);
    waitFor(ped, act, 90000, [&] { return !exists(other) || flat(coords(ped), coords(me())) > 70.f; });
    if (Npc* m = findNpc(ped); m && onJob(ped, act)) m->resumeMode = Mode::Idle, endChain(*m, "partis ensemble", Mode::Gone);
}

void partyJob(Ped ped, std::vector<Ped> guests) {
    const char* act = "throw_party";
    // danses, boissons et cris qui existent pour les hommes et les femmes
    static const uint32_t moves[] = {0xA9227024, 0xDDE17995, 0x2D4B22B4, 0x739EC644, 0x6BDDE801, 0x4C3FB54F, 0x562CB17D, 0xFC243571, 0xF07EF94F, 0xAF92DD46};
    const Vector3 c = coords(ped);
    guests.push_back(ped);
    std::vector<std::unique_ptr<Extra>> held;
    std::vector<Vector3> place;
    std::vector<uint64_t> look(guests.size(), 0);  // 0 : en chemin ; sinon l'heure du prochain controle
    for (size_t i = 0; i < guests.size(); ++i) {
        const float a = 6.28318f * float(i) / float(guests.size()), r = i % 2 ? 3.6f : 2.2f;
        place.push_back(vec(c.x + r * std::cos(a), c.y + r * std::sin(a), c.z));
        if (guests[i] == ped) continue;
        held.push_back(std::make_unique<Extra>(guests[i]));
        stopTask(guests[i]), goTo(guests[i], place[i], 1.8f);
    }
    const uint64_t start = now();
    waitFor(ped, act, 180000, [&] {
        const uint64_t t = now();
        for (size_t i = 0; i < guests.size(); ++i) {
            const Ped& g = guests[i];
            if (downed(g) || (look[i] ? t < look[i] : flat(coords(g), place[i]) > 1.8f && t - start < 14000 && g != ped)) continue;
            const bool first = !look[i];
            look[i] = t + 15000 + uint64_t(irand(0, 8000));
            if (!first && vh::invoke<bool>(id::IS_PED_USING_ANY_SCENARIO, g, FALSE) && irand(0, 2)) continue;  // il continue sa danse
            if (first) face(g, c, 600);
            playHere(g, moves[size_t(irand(0, int(std::size(moves)) - 1))]);
        }
        return false;
    });
    for (const Ped& g : guests)
        if (alive(g) && g != ped) stopTask(g), vh::invoke<void>(id::TASK_WANDER_STANDARD, g, 10.f, 10);
    if (onJob(ped, act)) stopTask(ped);
}

// ---------------------------------------------------------------------------------------------------------------
// Photo publiee et article de presse, en noir et blanc a gauche de l'ecran. Le texte vient de l'IA (legende, titre).
// ---------------------------------------------------------------------------------------------------------------
struct Card {
    uint64_t at = 0, until = 0;
    std::string head, text;
    int likes = 0;  // 0 : un article
} g_card;
void showCard(const std::string& head, const std::string& text, int likes, uint64_t delay) {
    g_card = Card{now() + delay, now() + delay + 13000, head, firstLetters(text, 160), likes};
}
void cardTick(uint64_t t) {
    if (!g_card.at || t < g_card.at) return;
    if (t >= g_card.until) return void(g_card = Card{});
    updateAspect();
    const float a = std::min({1.f, float(t - g_card.at) / 260.f, float(g_card.until - t) / 400.f}), slide = (1.f - a) * (1.f - a) * 0.03f;
    const bool press = !g_card.likes;
    const float size = press ? 0.0230f : 0.0175f, lh = size * 1.28f, maxW = press ? 0.30f : 0.20f, pad = 0.012f, headH = 0.030f;
    const std::vector<std::string> lines = wrapW(g_card.text, size, maxW);
    float w = textW(g_card.head, 0.0135f, 0.6f);
    for (const std::string& l : lines) w = std::max(w, textW(l, size));
    const float W = w + 2.f * pad, H = headH + 0.012f + lh * float(lines.size()) + (press ? 0.008f : 0.030f), x = 0.018f - slide, y = 0.12f;
    const Mirror mirror(x, W);
    roundRect(x - 0.002f, y - 0.001f, W + 0.004f, H + 0.006f, 0.010f, fade(0x00000030, a));
    roundRect(x, y, W, H, 0.008f, fade(0x0A0A0AEE, a));
    roundRect(x, y, W, headH, 0.008f, fade(press ? 0xFFFFFFFF : 0x1C1C1CFF, a));
    menuText(g_card.head, x + pad, y + 0.0078f, 0.0135f, fade(press ? 0x0A0A0AFF : 0xFFFFFFFF, a), 0, 2);
    for (size_t i = 0; i < lines.size(); ++i) menuText(lines[i], x + pad, y + headH + 0.008f + lh * float(i), size, fade(0xF4F4F4FF, a), 0, press ? 2 : 3);
    if (press) return;
    const float k = std::min(1.f, float(t - g_card.at) / 9000.f), seen = 1.f - (1.f - k) * (1.f - k);
    menuText(fmt(T3("%d likes, %d comments", "%d j'aime, %d commentaires", "%d beğeni, %d yorum"), int(float(g_card.likes) * seen), int(float(g_card.likes) * seen * 0.07f)), x + pad,
             y + H - 0.0205f, 0.0128f, fade(0x9A9A9AFF, a), 0, 3);
}

// Ce que l'IA sait de sa vie avec le joueur.
std::string lifeFacts(const Npc& n) {
    std::string s;
    if (!n.job.empty()) s += fmt(". JOB you work for the player: %s, $%d a day, level %d", n.job.c_str(), n.wage, n.level) + (n.earned > 0 ? fmt(", you hold $%d you made", n.earned) : "");
    if (!n.home.empty()) s += ". HOME " + homeName(n.home);
    for (const Meeting& m : g_meet)
        if (n.pid && m.pid == n.pid) s += fmt(". MEETING with the player at %02d:00, %s", m.hour, districtAt(m.at.x, m.at.y).c_str());
    if (captiveThere() && g_captive.ped == n.ped) s += ". You are HELD CAPTIVE";
    return s;
}

// Le plus proche de ce genre sur toute la carte (« ou est le distributeur ? »).
bool nearestAnywhere(Spot k, Vector3 from, Vector3* out) {
    float best = 6000.f * 6000.f;
    bool ok = false;
    for (int i = kSpotStart[int(k)], end = kSpotStart[int(k) + 1]; i < end; ++i) {
        const float x = float(kSpots[i].x) * 0.1f, y = float(kSpots[i].y) * 0.1f, d = (x - from.x) * (x - from.x) + (y - from.y) * (y - from.y);
        if (d < best) best = d, *out = vec(x, y, float(kSpots[i].z) * 0.1f), ok = true;
    }
    return ok;
}
bool placeSaid(const std::string& said, Vector3 from, Vector3* out) {
    struct Poi {
        std::initializer_list<const char*> words;
        Spot kind;
    };
    static const Poi pois[] = {
        {{"atm", "cash machine", "distributeur", "bankamatik"}, Spot::Atm}, {{"gas", "fuel", "petrol", "essence", "station service", "benzin"}, Spot::Pump},
        {{"gym", "muscu", "fitness", "spor salonu"}, Spot::Gym}, {{"basket", "hoop"}, Spot::Hoop}, {{"pool", "piscine", "havuz"}, Spot::Pool},
        {{"jewel", "bijou", "kuyumcu"}, Spot::Jewel}, {{"shop", "store", "magasin", "superette", "epicerie", "market", "dukkan"}, Spot::Till},
    };
    const std::string q = " " + simplify(said) + " ";
    if (districtCoords(said, out)) return true;
    for (const Poi& p : pois)
        for (const char* w : p.words)
            if (q.find(std::string(" ") + w) != std::string::npos) return nearestAnywhere(p.kind, from, out);
    return false;
}

bool sharing(const Ped& p) {  // il a envoye sa position : on le garde meme loin du joueur
    for (const Mark& m : g_marks)
        if (m.until && m.tag == "location" && m.on == p) return true;
    return false;
}

// Prend rendez-vous avec un contact, de vive voix ou par message. Rend la phrase a montrer dans la discussion.
std::string planMeeting(int pid, const std::string& place, int hour) {
    const Vector3 pc = coords(me());
    Meeting m;
    m.pid = pid, m.at = pc;
    bool wp = false;
    if (!place.empty() && !meansPlayer(place) && !placeSaid(place, pc, &m.at)) placeCoords(place, &m.at, &wp);
    m.hour = hour < 0 || hour > 24 ? (gameHour() + 2) % 24 : hour % 24;
    m.day = gameHour() < m.hour ? gameDay() : (gameDay() + 1) % 7;
    readMeetings();
    dropMeeting(pid);
    g_meet.push_back(m);
    saveMeetings();
    const std::string where = placeName(m.at);
    g_meet.back().at.x += 1.3f * std::cos(float(pid)), g_meet.back().at.y += 1.3f * std::sin(float(pid));  // un groupe : pas tous au meme point
    withContact(pid, [&](Npc& n) { remember(n, fmt(T3("you agreed to meet the player at %02d:00: %s", "tu as rendez-vous avec le joueur à %02d h : %s", "oyuncuyla saat %02d:00'da buluşacaksın: %s"), m.hour, where.c_str()), 0.5f); });
    return fmt(T3("Meeting at %02d:00: %s", "Rendez-vous à %02d h : %s", "Buluşma %02d:00: %s"), m.hour, where.c_str());
}
bool lifeAct(Npc& n, const Act& r) {
    if (staffAct(n, r)) return true;
    const std::string& a = r.name;
    const Ped ped = n.ped, p = me();
    const Scene& s = sceneOf(n);
    if (a == "serve_customer" || a == "refuse_customer") {
        SpotHit till;
        nearestSpot(Spot::Till, s.pos, 10.f, &till);
        Ped customer;
        for (const Ped& o : bystanders(n))
            if (!customer.valid() && dist(coords(o), s.pos) < 30.f && indoors(o) == s.in) customer = o;
        if (!customer.valid()) return refuse(n, T3("no customer here", "pas de client ici", "burada müşteri yok"));
        const bool serve = a == "serve_customer";
        runJob(n, serve ? "serve_customer" : "refuse_customer", 60000, [customer, till, serve](Ped ped) { counterJob(ped, customer, till.at, serve); });
        return true;
    }
    if (a == "taxi_fare") {
        const std::string place = r.place;
        runJob(n, "taxi_fare", 1300000, [place](Ped ped) { fareJob(ped, place); });
        return true;
    }
    if (a == "delivery_job") {
        const int price = r.n;
        runJob(n, "delivery_job", 420000, [price](Ped ped) { deliveryJob(ped, price); });
        return true;
    }
    if (a == "hold_hands") {
        runJob(n, "hold_hands", 640000, [](Ped ped) { handsJob(ped); });
        return true;
    }
    if (a == "meet_later") {
        addContact(n);
        planMeeting(n.pid, meansPlayer(r.place) ? std::string() : r.place, meetingHour(r));
        const Meeting& m = g_meet.back();
        const std::string where = placeName(m.at);
        saveMemory(n);
        status(fmt(T3("%s will wait for you at %02d:00: %s (on your map)", "%s t'attendra à %02d h : %s (sur ta carte)", "%s seni saat %02d:00'da bekleyecek: %s (haritanda)"), n.name.c_str(), m.hour, where.c_str()), 8000);
        return true;
    }
    if (a == "send_location") {
        removeMarks("location");
        addMark(ped, s.pos, n.name, false, 1200000, "location");
        status(fmt(T3("%s is on your map for 20 minutes", "%s est sur ta carte pendant 20 minutes", "%s 20 dakika boyunca haritanda"), n.name.c_str()), 6000);
        return true;
    }
    if (a == "set_gps") {
        Vector3 to = s.pos;
        if (!meansPlayer(r.place) && !placeSaid(r.place, s.pos, &to)) return refuse(n, T3("unknown place", "endroit inconnu", "bilinmeyen yer"));
        setWaypoint(roadNear(to, s.pos.z));
        return true;
    }
    if (a == "bring_friend") {
        longJob([ped] { friendJob(ped); });
        return true;
    }
    if (a == "matchmake") {
        const Ped t = whom(n, r);
        if (!t.valid() || downed(t) || inVehicle(t)) return nobody(n);
        runJob(n, "matchmake", 200000, [t](Ped ped) { matchJob(ped, t); });
        return true;
    }
    if (a == "throw_party") {
        std::vector<Ped> guests = bystanders(n);
        if (guests.size() < 2) return refuse(n, T3("not enough people around", "pas assez de monde autour", "etrafta yeterince insan yok"));
        if (guests.size() > 8) guests.resize(8);
        runJob(n, "throw_party", 200000, [guests](Ped ped) { partyJob(ped, guests); });
        return true;
    }
    if (a == "gather_crowd") {
        const std::vector<Ped> people = bystanders(n);
        if (people.size() < 2) return refuse(n, T3("not enough people around", "pas assez de monde autour", "etrafta yeterince insan yok"));
        crowdJob(dist(s.pos, s.ppos) < 15.f && !s.pveh.valid() ? s.ppos : s.pos, people, 70000);
        return true;
    }
    if (a == "copy_outfit") {
        const Ped t = r.tgt >= 1 ? nearTarget(r.tgt) : p;
        const Ped from = t.valid() && exists(t) && t != ped ? t : p;
        runJob(n, "copy_outfit", 30000, [from](Ped ped) {
            if (!exists(from) || !outfit::sameAs(ped, from)) tell(T3("%s couldn't get the same outfit", "%s n'a pas pu mettre la même tenue", "%s aynı kıyafeti giyemedi"), nameOf(ped));
        });
        return true;
    }
    if (a == "move_in") {
        const Vector3 f = forwardOf(ped);
        const float deg = std::atan2(-f.x, f.y) * 57.29578f;
        n.home = fmt("%s|%.1f|%.1f|%.1f|%.0f", districtAt(s.pos.x, s.pos.y).c_str(), s.pos.x, s.pos.y, s.pos.z, deg);
        addContact(n);
        remember(n, "this place is your home now: the player let you live here");
        saveMemory(n);
        g_homes.erase(std::remove_if(g_homes.begin(), g_homes.end(), [&](const Home& h) { return h.pid == n.pid; }), g_homes.end());
        if (Home h; parseHome(n.pid, n.home, &h)) h.next = now() + 60000, g_homes.push_back(h);
        status(fmt(T3("%s lives here now", "%s habite ici maintenant", "%s artık burada yaşıyor"), n.name.c_str()), 6000);
        return true;
    }
    if (a == "post_photo") {
        if (n.chain == Npc::Chain::None && !s.veh.valid() && dist(s.pos, s.ppos) < 25.f) {
            const bool follows = n.mode == Mode::Following || n.mode == Mode::Bodyguard;
            if (follows) n.emoteUntil = now() + 6000;
            longJob([ped, p] {
                face(ped, coords(p), 900);
                WAIT(900);
                if (alive(ped)) playHere(ped, 0xF7356024);  // il filme au telephone
                WAIT(4500);
                if (const Npc* m = findNpc(ped); m && m->chain == Npc::Chain::None && alive(ped)) stopTask(ped);
            });
        }
        std::string handle = "@";
        for (char c : simplify(n.name))
            if (c != ' ') handle += c;
        showCard(handle + "_305", r.place.empty() ? T3("Look who I ran into", "Regardez sur qui je suis tombé", "Bakın kime rastladım") : r.place, irand(180, 9800), 5000);
        remember(n, "you posted a photo of the player online");
        return true;
    }
    if (a == "tell_press") {
        const std::string where = districtAt(s.pos.x, s.pos.y);
        const std::string title = !r.place.empty() ? r.place : fmt(T3("Trouble in %s: a witness speaks", "Du grabuge à %s : un témoin parle", "%s karıştı: bir tanık konuştu"), where.c_str());
        showCard("LEONIDA NEWS", title, 0, uint64_t(irand(12, 25)) * 1000);
        addEvent("press", "the news just reported: " + title, s.pos, 1000);
        remember(n, "you told the press: " + title);
        return true;
    }
    return false;
}

void lifeTick(uint64_t t, bool slow) {
    cardTick(t);
    if (!slow) return;
    staffTick(), meetingsTick(), homesTick();
}
