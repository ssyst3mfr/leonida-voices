// Menaces et bagarres (actions liees a l'endroit, here_acts.h). Techniques vues dans les mods cites dans THIRD-PARTY.md, code
// ecrit pour celui-ci. Inclus apres possible.inc ; hereActs() est appelee a la fin de moreAct.

// Personne de la rue prise dans une scene : tenue pendant le travail, rendue au jeu a la fin.
struct Extra {
    Ped p;
    bool mine = false;
    explicit Extra(const Ped& o) : p(o) {
        if (!exists(p)) return;
        const Npc* m = findNpc(p);
        mine = !m || !m->mission;
        if (mine) vh::invoke<void>(id::SET_ENTITY_AS_MISSION_ENTITY, p, TRUE, TRUE);
        vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, p, TRUE);
    }
    Extra(const Extra&) = delete;
    Extra& operator=(const Extra&) = delete;
    ~Extra() {
        if (!exists(p)) return;
        const Npc* m = findNpc(p);
        if (m && m->mission) return;  // on lui parle : il reste a nous
        vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, p, FALSE);
        if (mine) releaseEntity(p);
    }
};

// La personne visee : celle que l'IA designe, sinon la derniere designee, sinon la plus proche (jamais tes compagnons).
Ped whom(Npc& n, const Act& r) {
    const Vector3 c = coords(n.ped);
    auto ok = [&](const Ped& o) { return o.valid() && o != n.ped && o != me() && exists(o) && !protectedPed(o) && dist(coords(o), c) < 60.f; };
    if (const Ped t = nearTarget(r.tgt); ok(t)) {
        n.lastTgt = t;
        return t;
    }
    if (ok(n.lastTgt) && !downed(n.lastTgt)) return n.lastTgt;
    for (const Ped& o : sceneOf(n).people)
        if (ok(o) && !companion(o)) return o;
    return Ped{};
}
bool nobody(Npc& n) { return refuse(n, T3("nobody around", "personne autour", "etrafta kimse yok")); }

// Une replique de l'IA plus tard, quand elle est libre : ce que la personne vient de vivre ou de decouvrir.
struct Later {
    Ped ped;
    std::string text;
    uint64_t until;
};
std::vector<Later> g_later;
void sayLater(const Ped& ped, const std::string& text, uint64_t ms = 25000) {
    if (g_later.size() < 6) g_later.push_back({ped, "[" + text + ". React in one short line, in character]", now() + ms});
}
void laterTick(uint64_t t) {
    if (g_later.empty() || !C.enabled || g_paused || g_recording || g_waiting || g_typing || speechPending()) return;
    const Later l = g_later.front();
    g_later.erase(g_later.begin());
    if (t > l.until || !alive(l.ped) || dist(coords(l.ped), coords(me())) > 30.f) return;
    Npc& n = meet(l.ped);
    sendTurn(n, nullptr, l.text, false);
}

// Assomme : le jeu laisse la personne a 10 PV, on lui rend sa vie. Elle se releve quand on efface sa tache.
void knockDown(const Ped& o) {
    const int h = std::max(hp(o), 130);
    safe<void>(id::TASK_KNOCKED_OUT, o, 0, FALSE);
    for (int i = 0; i < 4; ++i) {
        WAIT(0);
        if (alive(o)) vh::invoke<void>(id::SET_ENTITY_HEALTH, o, h, Entity{}, FALSE, FALSE);
    }
}

// Des gens en cercle qui regardent et crient (bagarre, spectacle).
void crowdJob(Vector3 at, std::vector<Ped> people, uint64_t ms) {
    if (people.size() > 9) people.resize(9);
    longJob([at, people, ms] {
        std::vector<std::unique_ptr<Extra>> held;
        std::vector<bool> there(people.size(), false);
        std::vector<Vector3> place;
        for (size_t i = 0; i < people.size(); ++i) {
            const float a = 6.28318f * float(i) / float(people.size());
            place.push_back(vec(at.x + 5.5f * std::cos(a), at.y + 5.5f * std::sin(a), at.z));
            held.push_back(std::make_unique<Extra>(people[i]));
            if (alive(people[i])) stopTask(people[i]), goTo(people[i], place[i], 2.0f);
        }
        const uint32_t cheer[] = {scenHash("stand_cheer"), 0xF7356024u /* filme au telephone */, scenHash("stand_cheer")};
        const uint64_t start = now();
        while (now() - start < ms) {
            for (size_t i = 0; i < people.size(); ++i) {
                if (there[i] || downed(people[i])) continue;
                if (flat(coords(people[i]), place[i]) > 1.6f && now() - start < 12000) continue;
                there[i] = true;
                face(people[i], at, 1200);
                WAIT(300);
                playHere(people[i], cheer[i % 3]);
            }
            WAIT(400);
        }
        for (const Ped& o : people)
            if (alive(o)) stopTask(o), vh::invoke<void>(id::TASK_WANDER_STANDARD, o, 10.f, 10);
    });
}
std::vector<Ped> bystanders(const Npc& n, const Ped& but = {}) {  // gens a pied, ni flics ni compagnons
    std::vector<Ped> out;
    for (const Ped& o : sceneOf(n).people)
        if (o != but && !companion(o) && !inVehicle(o) && !isCop(groupOf(o))) out.push_back(o);
    return out;
}

// ---------------------------------------------------------------------------------------------------------------
// Otage et enlevement
// ---------------------------------------------------------------------------------------------------------------
void freeCaptive(const char* why, bool flees = true) {
    const Captive c = g_captive;
    g_captive = Captive{};
    removeMarks("ransom");
    if (!c.ped.valid()) return;
    logf("otage libere : %s", why);
    if (!alive(c.ped)) return;
    if (Npc* m = findNpc(c.ped); m && c.by == me()) m->posted = 0, m->mode = Mode::Gone, m->lastTalk = now();
    if (safe<bool>(id::IS_ENTITY_ATTACHED, c.ped) && !inVehicle(c.ped)) safe<void>(id::DETACH_ENTITY, c.ped, TRUE, TRUE);
    vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, c.ped, FALSE);
    if (inVehicle(c.ped)) vh::invoke<void>(id::TASK_LEAVE_ANY_VEHICLE, c.ped, 0, 0);
    else stopTask(c.ped);
    if (flees) {
        const Ped o = c.ped;
        longJob([o] {
            WAIT(1800);
            if (alive(o)) vh::invoke<void>(id::TASK_FLEE_PED, o, me(), 0, 0);
            if (!findNpc(o)) releaseEntity(o);
        });
    }
}
void capture(const Ped& t, const Ped& by, bool held) {
    if (captiveThere() && g_captive.ped != t) freeCaptive("remplace");
    g_captive.ped = t, g_captive.by = by, g_captive.held = held, g_captive.since = now();
    const Npc* m = findNpc(t);
    g_captive.name = m ? m->name : std::string();
    vh::invoke<void>(id::SET_ENTITY_AS_MISSION_ENTITY, t, TRUE, TRUE);
    vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, t, TRUE);
}
void hostageJob(Ped ped, Ped t) {
    if (!walkToEnt(ped, "take_hostage", t, 1.1f, 20000, 2.0f) || downed(t) || inVehicle(t)) return;
    stopTask(ped), stopTask(t);
    armIfNeeded(ped);
    // colle devant lui, dos a lui (mesures de mod-hostage-shield ; les angles sont en radians)
    safe<void>(id::ATTACH_ENTITY_TO_ENTITY, t, ped, 0, vec(-0.16f, 0.34f, 0.f), vec(0, 0, 0), FALSE, FALSE, TRUE, TRUE, 2);
    capture(t, ped, true);
    vh::invoke<void>(id::TASK_HANDS_UP, t, 200000, Entity{}, -1, 0);
    vh::invoke<void>(id::TASK_STAND_STILL, ped, 190000);
    note(t, nameOf(ped) + " took you hostage");
    sayLater(t, "someone just grabbed you and holds you as a human shield: you're terrified");
    waitFor(ped, "take_hostage", 180000, [&] { return downed(t) || !safe<bool>(id::IS_ENTITY_ATTACHED, t); });
    if (g_captive.ped == t && g_captive.held) {
        const Npc* m = findNpc(ped);
        if (m && m->chainAct == "kidnap") g_captive.held = false, safe<void>(id::DETACH_ENTITY, t, TRUE, TRUE);  // il l'emmene a la voiture
        else freeCaptive("lache");
    }
    stopTask(ped);
}
void kidnapJob(Ped ped, Ped t, Vehicle car) {
    const bool had = g_captive.ped == t;
    if (!had && (!walkToEnt(ped, "kidnap", t, 1.4f, 20000, 2.0f) || downed(t))) return;
    if (!exists(car)) return;
    stopTask(t);
    capture(t, ped, false);
    vh::invoke<void>(id::TASK_HANDS_UP, t, 2500, ped, -1, 0);
    WAIT(1200);
    // a l'arriere d'abord ; il monte devant celui qui l'enleve, sinon il est mis dedans
    const int maxP = vh::invoke<int>(id::GET_VEHICLE_MAX_NUMBER_OF_PASSENGERS, car);
    int seat = -2;
    for (int s : {1, 2, 0})
        if (s < maxP && vh::invoke<bool>(id::IS_VEHICLE_SEAT_FREE, car, s)) {
            seat = s;
            break;
        }
    if (seat == -2) return freeCaptive("plus de place");
    enterVehicle(t, car, seat, false);
    uint64_t next = 0;
    waitFor(ped, "kidnap", 22000, [&] {
        if (now() >= next && !inVehicle(t)) next = now() + 3000, vh::invoke<void>(id::TASK_GO_TO_ENTITY, ped, t, 6000, 1.2f, 1.6f);
        return inVehicle(t) || downed(t);
    });
    if (downed(t)) return freeCaptive("a terre", false);
    if (!inVehicle(t) && exists(car)) vh::invoke<void>(id::SET_PED_INTO_VEHICLE, t, car, seat);
    WAIT(500);
    if (!inVehicle(t)) return freeCaptive("pas monte");
    vh::invoke<void>(id::SET_PED_KEEP_TASK, t, TRUE);
    note(t, "you've been kidnapped and put in a car");
    status(fmt(T3("%s put them in the car: you can ask for a ransom", "%s l'a mis dans la voiture : tu peux demander une rançon", "%s onu arabaya koydu: fidye isteyebilirsin"),
               nameOf(ped).c_str()), 7000);
    // il s'assoit a cote de lui si la voiture n'est pas a quelqu'un d'autre
    if (const int s = freePassengerSeat(car); s >= 0 && !inVehicle(ped)) enterVehicle(ped, car, s, true), WAIT(6000);
}
// L'otage du joueur appelle sa famille, puis reprend sa place (mains en l'air, ou derriere le joueur s'il l'emmene).
void familyCallJob(Ped o) {
    WAIT(1500);
    if (downed(o) || g_captive.ped != o || inVehicle(o)) return;
    stopTask(o);
    vh::invoke<void>(id::TASK_START_SCENARIO_IN_PLACE_HASH, o, joaat("stand_cellphone"), -1, TRUE, 0u, -1.0f, FALSE);
    WAIT(7000);
    if (downed(o) || g_captive.ped != o) return;
    stopTask(o);
    Npc* n = findNpc(o);
    if (n && n->mode == Mode::Following) startFollow(*n);
    else vh::invoke<void>(id::TASK_HANDS_UP, o, 600000, me(), -1, 0);
}
// La famille depose l'argent : un point sur la carte, dix minutes, parfois un piege.
void ransomJob(int amount) {
    const Vector3 pc = coords(me());
    WAIT(6000);
    Vector3 at = pc;
    for (int i = 0; i < 12; ++i) {
        const float a = float(irand(0, 628)) * 0.01f, d = float(irand(170, 380));
        at = roadNear(vec(pc.x + d * std::cos(a), pc.y + d * std::sin(a), pc.z), pc.z);
        if (flat(at, pc) > 130.f) break;
    }
    if (!captiveThere()) return;
    g_captive.ransom = amount, g_captive.drop = at, g_captive.dropUntil = now() + 600000;
    addMark(Entity{}, at, T3("Ransom", "Rançon", "Fidye"), false, 600000, "ransom");
    safe<void>(id::SET_NEW_WAYPOINT_AT_COORD, at.x, at.y, at.z, 0);
    status(fmt(T3("The family drops $%d at the marker: you have 10 minutes", "La famille dépose %d $ au repère : tu as 10 minutes", "Aile işarete %d $ bırakıyor: 10 dakikan var"), amount), 9000);
    const Ped held = g_captive.ped;
    Object bag;
    Crew trap;
    const bool ambush = irand(0, 99) < 30;
    while (g_captive.ped == held && now() < g_captive.dropUntil) {
        const float d = flat(coords(me()), at);
        if (d < 80.f && !bag.valid()) bag = makeObject(modelKey("mint_empty_bag_duffle_01a"), vec(at.x, at.y, at.z + 0.2f));
        if (d < 3.f && std::fabs(coords(me()).z - at.z) < 4.f) {
            dropObject(bag);
            removeMarks("ransom");
            payPlayer(T3("The family", "La famille", "Aile"), amount);
            WAIT(1500);
            if (ambush) {
                status(T3("It's a trap!", "C'est un piège !", "Bu bir tuzak!"), 5000);
                if (crewSpawn(trap, 0, 0, {0x206af37d527cb3e0ull, 0x344fa2b9a6aea164ull}, coords(me()), 35.f))
                    for (const Ped& m : trap.men) {
                        giveWeapon(m, kDefaultPistol, true), fighterStyle(m);
                        vh::invoke<void>(id::TASK_COMBAT_PED, m, me(), 0u, 0, 0, 0);
                    }
                for (int i = 0; i < 600 && crewLead(trap).valid(); ++i) WAIT(100);
                crewRelease(trap);
            }
            return freeCaptive("rancon payee");
        }
        WAIT(250);
    }
    dropObject(bag);
    removeMarks("ransom");
    if (g_captive.ped == held && held.valid()) {
        g_captive.ransom = 0;
        status(T3("Too late: the family called the police", "Trop tard : la famille a appelé la police", "Çok geç: aile polisi aradı"), 7000);
        vh::invoke<void>(id::VI_RAISE_PLAYER_WANTED_LEVEL, me(), 1);
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Tueurs, emeute, frappe aerienne
// ---------------------------------------------------------------------------------------------------------------
void hitJob(Ped t) {
    WAIT(4000);
    if (downed(t)) return;
    Extra hold(t);
    vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, t, FALSE);  // il doit pouvoir fuir
    Crew c;
    if (!crewSpawn(c, modelKey("granger"), 0, {0x206af37d527cb3e0ull, 0x344fa2b9a6aea164ull, 0xdb2b16ea614df668ull}, coords(t), 110.f))
        return status(T3("The hitmen didn't come", "Les tueurs ne sont pas venus", "Tetikçiler gelmedi"), 5000);
    for (const Ped& m : c.men) giveWeapon(m, kDefaultPistol, true);
    status(T3("The hitmen are on their way", "Les tueurs arrivent", "Tetikçiler yolda"), 6000);
    if (crewArrive(c, coords(t), t, 70000, false, 22.f)) {
        for (const Ped& m : c.men)
            if (!downed(m)) fighterStyle(m), vh::invoke<void>(id::TASK_COMBAT_PED, m, t, 0u, 0, 0, 0);
        const uint64_t end = now() + 70000;
        uint64_t next = now() + 5000;
        while (now() < end && !downed(t) && crewLead(c).valid()) {
            if (now() >= next) {
                next = now() + 5000;
                for (const Ped& m : c.men)
                    if (!downed(m) && !vh::invoke<bool>(id::IS_PED_IN_COMBAT, m, t)) vh::invoke<void>(id::TASK_COMBAT_PED, m, t, 0u, 0, 0, 0);
            }
            WAIT(200);
        }
        status(downed(t) ? T3("The contract is done", "Le contrat est rempli", "İş tamam") : T3("The target got away", "La cible s'en est sortie", "Hedef kurtuldu"), 6000);
        for (const Ped& m : c.men)
            if (!downed(m)) stopTask(m);
    }
    crewLeave(c);
}

void riotJob(Vector3 at) {
    std::vector<Ped> in;
    const uint64_t end = now() + 90000;
    while (now() < end) {
        std::vector<Ped> crowd;
        for (const Ped& o : nearbyPeds(me())) {
            if (crowd.size() >= 20) break;
            if (!exists(o) || dist(coords(o), at) > 60.f || downed(o) || inVehicle(o) || !vh::invoke<bool>(id::IS_PED_HUMAN, o)) continue;
            if (protectedPed(o) || companion(o)) continue;
            crowd.push_back(o);
        }
        for (size_t i = 0; i < crowd.size(); ++i) {
            const Ped& o = crowd[i];
            if (std::find(in.begin(), in.end(), o) == in.end()) {
                in.push_back(o);
                vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, o, TRUE);
                fighterStyle(o);
                if (in.size() % 5 == 0) giveWeapon(o, kDefaultPistol, true);  // surtout aux poings, une arme sur cinq
            }
            if (crowd.size() < 2) continue;
            const Ped foe = crowd[(i + 1 + size_t(irand(0, int(crowd.size()) - 2))) % crowd.size()];
            if (foe != o && !vh::invoke<bool>(id::IS_PED_IN_COMBAT, o, foe)) vh::invoke<void>(id::TASK_COMBAT_PED, o, foe, 0u, 0, 0, 0);
        }
        WAIT(2500);
    }
    for (const Ped& o : in)
        if (alive(o)) {
            vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, o, FALSE);
            stopTask(o);
            vh::invoke<void>(id::TASK_WANDER_STANDARD, o, 10.f, 10);
        }
}

// Le sol a cet endroit (la carte ne donne pas de hauteur).
float groundZ(Vector3 at, float fallback) {
    alignas(16) float z[4] = {}, nrm[4] = {};
    for (float up : {60.f, 250.f, 5.f})
        if (safe<bool>(id::GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD, vec(at.x, at.y, fallback + up), reinterpret_cast<uint64_t>(z), reinterpret_cast<uint64_t>(nrm)) &&
            std::isfinite(z[0]) && std::fabs(z[0] - fallback) < 200.f)
            return z[0];
    return fallback;
}
void airstrikeJob(Vector3 at) {
    status(T3("Air strike on its way: stay away", "Frappe aérienne en route : reste loin", "Hava saldırısı yolda: uzak dur"), 6000);
    WAIT(5000);
    const float a = float(irand(0, 314)) * 0.01f;
    for (int i = -3; i <= 3; ++i) {
        Vector3 b = vec(at.x + 5.f * float(i) * std::cos(a) + float(irand(-2, 2)), at.y + 5.f * float(i) * std::sin(a) + float(irand(-2, 2)), at.z);
        b.z = groundZ(b, at.z);
        if (dist(b, coords(me())) > 20.f) safe<void>(id::ADD_EXPLOSION, b, 0, 2.0f, TRUE, FALSE, 1.0f);  // jamais sur le joueur
        WAIT(DWORD(irand(220, 480)));
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Bandes : treve, infiltration ; repaire attaque ; ennemis marques
// ---------------------------------------------------------------------------------------------------------------
struct Truce {
    uint32_t g, pg;
    int before;  // relation d'avant, rendue a la fin
    uint64_t until;
};
std::vector<Truce> g_truces;
struct Spy {
    uint32_t g = 0;
    Ped ped;
    std::string name;
    uint64_t until = 0, warned = 0;
} g_spy;
uint64_t g_markFoes = 0;  // les ennemis sont marques jusqu'a cette heure
struct Raid {
    Vector3 at{};
    uint32_t g = 0;
    uint64_t until = 0;
    int killed = 0;
    std::vector<Ped> gang;
} g_raid;

void setGroups(int rel, uint32_t g, uint32_t pg) {
    vh::invoke<void>(id::SET_RELATIONSHIP_BETWEEN_GROUPS, rel, g, pg);
    vh::invoke<void>(id::SET_RELATIONSHIP_BETWEEN_GROUPS, rel, pg, g);
}
void truce(Npc& n) {
    const Ped p = me();
    const uint32_t pg = vh::invoke<uint32_t>(id::GET_PED_RELATIONSHIP_GROUP_HASH, p);
    std::vector<Ped> calmed = sceneOf(n, true).foes;
    calmed.push_back(n.ped);
    for (const Ped& o : calmed) {
        const uint32_t g = vh::invoke<uint32_t>(id::GET_PED_RELATIONSHIP_GROUP_HASH, o);
        if (g == pg || isCop(groupOf(o))) continue;
        bool known = false;
        for (Truce& x : g_truces)
            if (x.g == g) x.until = now() + 8640000, known = true;
        if (!known) g_truces.push_back({g, pg, safe<int>(id::GET_RELATIONSHIP_BETWEEN_PEDS, o, p), now() + 8640000});  // 3 jours du jeu
        setGroups(3, g, pg);
        if (Npc* m = findNpc(o)) calm(*m), m->mode = Mode::Listening;
        stopTask(o);
    }
    remember(n, "you agreed to a truce with the player");
    tell(T3("Truce with %s's people: they leave you alone for 3 days", "Trêve avec la bande de %s : elle te laisse tranquille 3 jours", "%s ve adamlarıyla ateşkes: 3 gün seni rahat bırakacaklar"), n.name, 7000);
}

void fightSlow(uint64_t t) {  // toutes les 2 s
    const Ped p = me();
    const Vector3 pc = coords(p);
    // le jeu peut remettre les relations d'origine : la treve est redite
    for (Truce& x : g_truces) setGroups(t < x.until ? 3 : std::clamp(x.before, 0, 5), x.g, x.pg);
    g_truces.erase(std::remove_if(g_truces.begin(), g_truces.end(), [&](const Truce& x) { return t >= x.until; }), g_truces.end());
    const bool watch = t < g_markFoes || t < g_spy.until;
    if (watch) {
        int close = 0;
        Ped first;
        for (const Ped& o : nearbyPeds(p)) {
            if (!exists(o) || downed(o) || !vh::invoke<bool>(id::IS_PED_HUMAN, o) || dist(coords(o), pc) > 100.f) continue;
            const bool foe = vh::invoke<bool>(id::IS_PED_IN_COMBAT, o, p);
            if (foe && t < g_markFoes) {
                const Npc* m = findNpc(o);
                addMark(o, coords(o), m ? m->name : std::string(T3("Enemy", "Ennemi", "Düşman")), true, 9000, "foe");
            }
            if (t < g_spy.until && dist(coords(o), pc) < 85.f && vh::invoke<uint32_t>(id::GET_PED_RELATIONSHIP_GROUP_HASH, o) == g_spy.g) {
                ++close;
                if (!first.valid()) first = o;
            }
        }
        if (close >= 1 && t > g_spy.warned) {
            g_spy.warned = t + 180000;
            status(fmt(T3("%s warns you: %d of them near you, %s", "%s te prévient : %d d'entre eux près de toi, %s", "%s uyarıyor: yakınında %d kişi var, %s"),
                       g_spy.name.c_str(), close, wayText(direction(p, coords(first)))), 8000);
            for (const Ped& o : nearbyPeds(p))
                if (exists(o) && !downed(o) && dist(coords(o), pc) < 85.f && vh::invoke<uint32_t>(id::GET_PED_RELATIONSHIP_GROUP_HASH, o) == g_spy.g)
                    addMark(o, coords(o), "", true, 40000, "foe");
        }
    }
    if (g_raid.until) {  // tes compagnons prennent les membres de la bande un par un
        std::vector<Ped> left;
        for (const Ped& o : g_raid.gang)
            if (exists(o) && !downed(o)) left.push_back(o);
        if (left.empty() || t > g_raid.until) {
            if (left.empty()) {
                const int won = 250 * int(g_raid.gang.size()) + irand(0, 400);
                status(T3("The hideout is yours", "Le repaire est à toi", "Mekan artık senin"), 6000);
                payPlayer(T3("The hideout", "Le repaire", "Mekan"), won);
            }
            g_raid = Raid{};
        } else {
            size_t i = 0;
            for (Npc& m : g_npcs)
                if (companion(m.ped) && !m.foe.valid() && alive(m.ped) && !inVehicle(m.ped)) m.fists = false, engage(m, left[i++ % left.size()]);
        }
    }
    // le captif : assis dans la voiture ou tenu ; perdu de vue, il est libre
    if (g_captive.ped.valid()) {
        if (!alive(g_captive.ped)) g_captive = Captive{}, removeMarks("ransom");
        else if (dist(coords(g_captive.ped), pc) > 350.f && !g_captive.ransom) freeCaptive("trop loin");
        else if (const Npc* m = findNpc(g_captive.ped); m && (m->mode == Mode::Gone || (m->mode == Mode::Following && g_captive.by != p))) freeCaptive("relache par le joueur", m->mode == Mode::Gone);
    }
}

// ---------------------------------------------------------------------------------------------------------------
bool fightAct(Npc& n, const Act& r) {
    const std::string& a = r.name;
    const Ped ped = n.ped, p = me();
    if (a == "knock_out") {
        const Ped t = whom(n, r);
        if (!t.valid()) return nobody(n);
        runJob(n, "knock_out", 40000, [t](Ped ped) {
            Extra hold(t);
            if (!walkToEnt(ped, "knock_out", t, 1.2f, 18000, 2.0f) || downed(t) || inVehicle(t)) return;
            stopTask(t), stopTask(ped);
            face(ped, coords(t), 700), face(t, coords(ped), 700);
            WAIT(600);
            const PairAnim* hit = pairOf("headbutt");
            if (hit && loadDict(hit->dict)) playClip(ped, hit->dict, hit->clipA, hit->ms), WAIT(DWORD(hit->ms * 45 / 100));
            if (!exists(t)) return;
            knockDown(t);
            note(t, nameOf(ped) + " knocked you out cold");
            WAIT(1200);
            if (hit) stopClip(ped, hit->dict, hit->clipA);
            WAIT(8000);
            if (alive(t)) {  // il se releve et s'en va
                stopTask(t);
                WAIT(2500);
                if (alive(t)) vh::invoke<void>(id::TASK_FLEE_PED, t, ped, 0, 0);
            }
        });
        return true;
    }
    if (a == "ambush") {
        const Ped t = whom(n, r);
        if (!t.valid()) return nobody(n);
        n.fists = false;
        runJob(n, "ambush", 60000, [t](Ped ped) {
            armIfNeeded(ped);
            stopTask(ped);
            face(ped, coords(t), 800);
            WAIT(800);
            safe<void>(id::TASK_CROUCH, ped, 45000);
            const uint64_t start = now();
            // il laisse la cible approcher, ou attend 40 s, ou le moment ou elle va lui echapper
            const bool go = waitFor(ped, "ambush", 42000, [&] {
                if (downed(t)) return true;
                const float d = dist(coords(ped), coords(t));
                return now() - start > 2500 && (d < 8.f || d > 40.f || now() - start > 40000);
            });
            endWait(ped, "ambush", "il attaque");
            Npc* m = findNpc(ped);
            if (go && m && !downed(t)) engage(*m, t);
        });
        return true;
    }
    if (a == "start_riot") {
        const Vector3 at = coords(ped);
        longJob([at] { riotJob(at); });
        tell(T3("%s starts a riot", "%s déclenche une émeute", "%s isyan başlatıyor"), n.name);
        return true;
    }
    if (a == "put_hit") {
        const Ped t = whom(n, r);
        if (!t.valid()) return nobody(n);
        longJob([t] { hitJob(t); });
        return true;
    }
    if (a == "truce") {
        truce(n);
        return true;
    }
    if (a == "step_between") {
        const Scene& s = sceneOf(n, true);
        if (s.foes.empty()) return refuse(n, T3("no enemy around", "pas d'ennemi autour", "etrafta düşman yok"));
        const Ped foe = s.foes.front();
        runJob(n, "step_between", 45000, [foe](Ped ped) {
            const uint64_t start = now();
            uint64_t next = 0;
            waitFor(ped, "step_between", 14000, [&] {
                if (downed(foe)) return true;
                if (now() >= next) {
                    next = now() + 1200;
                    const Vector3 f = coords(foe), q = coords(me());
                    const Vector3 mid = vec((f.x + q.x) * 0.5f, (f.y + q.y) * 0.5f, q.z);
                    if (flat(coords(ped), mid) > 1.2f) goTo(ped, mid, 2.0f);
                    else face(ped, f, 1200);
                }
                return now() - start > 9000;
            });
            Npc* m = findNpc(ped);
            if (!m || downed(foe)) return;
            if (Npc* o = findNpc(foe); irand(0, 99) < 60) {  // l'autre laisse tomber
                if (o) calm(*o);
                stopTask(foe);
                vh::invoke<void>(id::TASK_WALK_AWAY, foe, me());
                status(T3("They back off", "Il laisse tomber", "Vazgeçiyor"), 5000);
            } else {  // sinon il te defend
                endWait(ped, "step_between", "il te defend");
                m = findNpc(ped);
                if (m) m->defend = true, engage(*m, foe);
            }
        });
        return true;
    }
    if (a == "street_fight") {
        if (r.n > 0 && playerCash() <= r.n) return refuse(n, T3("you don't have that much money", "tu n'as pas cette somme", "o kadar paran yok"));
        const std::vector<Ped> fans = bystanders(n);
        if (fans.size() >= 2) crowdJob(coords(p), fans, 50000);
        n.bet = std::max(0, r.n);
        n.fists = true, n.nemesis = false;
        if (n.bet) status(fmt(T3("Bare-knuckle fight with %s for $%d", "Bagarre à mains nues contre %s pour %d $", "%s ile %d $ için yumruk yumruğa"), n.name.c_str(), n.bet), 6000);
        engage(n, p);
        return true;
    }
    if (a == "take_hostage") {
        const Ped t = whom(n, r);
        if (!t.valid()) return nobody(n);
        runJob(n, "take_hostage", 215000, [t](Ped ped) { hostageJob(ped, t); });
        return true;
    }
    if (a == "kidnap") {
        const Ped t = captiveThere() ? g_captive.ped : whom(n, r);
        if (!t.valid()) return nobody(n);
        const Vehicle car = findVeh(sceneOf(n, true), 40.f, [](const Vehicle& v) { return vehKind(v) == Vk::Car && !isTrailer(v) && !isRail(v) && freePassengerSeat(v) >= 0 && (emptyCar(v) || vehicleOf(me()) == v); });
        const Vehicle mine = playersCar();
        const Vehicle use = mine.valid() && vehKind(mine) == Vk::Car && dist(coords(mine), coords(ped)) < 40.f && freePassengerSeat(mine) >= 0 ? mine : car;
        if (!use.valid()) return refuse(n, T3("no vehicle nearby", "aucun véhicule à côté", "yakında araç yok"));
        runJob(n, "kidnap", 75000, [t, use](Ped ped) { kidnapJob(ped, t, use); });
        return true;
    }
    if (a == "be_hostage") {  // le joueur prend en otage celui a qui il parle
        calm(n);
        stopTask(ped);
        capture(ped, p, false);
        n.mode = Mode::Listening, n.postAct.clear(), n.posted = now() + 900000;  // il ne repart pas tout seul
        vh::invoke<void>(id::TASK_HANDS_UP, ped, 600000, p, -1, 0);
        if (Npc* m = findNpc(ped)) feel(*m, "hostage");
        note(ped, "the player is holding you hostage");
        if (r.n <= 0) return true;
    }
    if (a == "go_free") return freeCaptive("relache par le joueur"), true;
    if (a == "ransom" || a == "be_hostage") {
        if (g_captive.ransom) return true;
        if (g_captive.ped == ped) longJob([ped] { familyCallJob(ped); });
        const int amount = std::clamp(r.n > 0 ? r.n : irand(8, 25) * 100, 100, 5000);  // au-dela, la famille ne peut pas
        g_captive.ransom = amount;
        tell(T3("%s calls the family...", "%s appelle la famille...", "%s aileyi arıyor..."), n.name);
        longJob([amount] { ransomJob(amount); });
        return true;
    }
    if (a == "interrogate") {
        const Ped t = whom(n, r);
        if (!t.valid()) return nobody(n);
        runJob(n, "interrogate", 45000, [t](Ped ped) {
            auto hold = std::make_unique<Extra>(t);
            if (!walkToEnt(ped, "interrogate", t, 1.4f, 18000, 1.8f) || downed(t)) return;
            stopTask(t);
            face(ped, coords(t), 1500);
            vh::invoke<void>(id::TASK_HANDS_UP, t, 9000, ped, -1, 0);
            WAIT(2500);
            // une vraie information : le butin fixe le plus proche, marque sur ta carte
            struct Tip {
                Spot k;
                const char* ai;
            };
            static const Tip tips[] = {{Spot::Safe, "a safe full of cash"}, {Spot::Jewel, "a jewelry counter"}, {Spot::Weed, "a drug stash"}, {Spot::Till, "a shop with a full cash register"}};
            const int first = irand(0, 1);
            for (int i = 0; i < 4; ++i) {
                const Tip& k = tips[(i + first) % 4];
                SpotHit h;
                Vector3 c = coords(t);
                bool ok = false;
                for (float dz : {0.f, 4.f, -4.f, 9.f, -9.f})  // a l'etage ou en contrebas
                    if (!ok) ok = nearestSpot(k.k, vec(c.x, c.y, c.z + dz), 700.f, &h);
                if (!ok) continue;
                const char* const label = k.k == Spot::Safe    ? T3("Safe", "Coffre", "Kasa")
                                          : k.k == Spot::Jewel ? T3("Jewels", "Bijoux", "Mücevher")
                                          : k.k == Spot::Weed  ? T3("Stash", "Planque", "Zula")
                                                               : T3("Cash register", "Caisse", "Yazar kasa");
                addMark(Entity{}, h.at, label, false, 900000, "tip");
                sayLater(t, fmt("%s interrogates you for the player and you're scared: you give up what you know, there is %s about %d meters %s. Say it",
                                nameOf(ped).c_str(), k.ai, int(h.d), wayForAi(direction(t, h.at))));
                hold.reset();
                WAIT(6000);
                return;
            }
            sayLater(t, "someone interrogates you, you're scared but you really know nothing");
        });
        return true;
    }
    if (a == "set_fire") {
        const std::string said = n.hist.empty() ? std::string() : n.hist.back().heard;
        const bool onCar = r.car >= 1 || (r.tgt < 1 && (C.lang == LANG_PT ? hasWord(said, {"carro", "caminh", "picape", "veículo"})  // « car » est dans « colocar », « ficar »
                                                                          : hasWord(said, {"car", "voiture", "caisse", "araba", "машин", "سيار", "عربيه"})));
        const Vehicle v = onCar ? pickCar(n, r, false) : Vehicle{};
        if (onCar && (!v.valid() || !emptyCar(v))) return refuse(n, T3("no parked car nearby", "pas de voiture garée à côté", "yakında park etmiş araba yok"));
        const Vector3 at = v.valid() ? coords(v) : frontOf(ped, 3.f, -0.9f);
        runJob(n, "set_fire", 45000, [v, at](Ped ped) {
            if (!walkTo(ped, "set_fire", at, v.valid() ? 3.0f : 3.4f, 20000)) return;
            face(ped, at, 1000);
            WAIT(900);
            playHere(ped, scenHash("kneel_inspect_ground"));
            WAIT(3500);
            stopTask(ped);
            const Vector3 me3 = coords(ped), away = vec(me3.x * 2 - at.x, me3.y * 2 - at.y, me3.z);
            if (v.valid() && exists(v)) safe<void>(id::START_ENTITY_FIRE, v, 0.f, 0, 0);
            else safe<void>(id::START_SCRIPT_FIRE, at, 25.f, 0, 1.0f, 0);
            goTo(ped, vec(me3.x + (away.x - me3.x) * 3.f, me3.y + (away.y - me3.y) * 3.f, me3.z), 3.0f);  // il s'ecarte en courant
            WAIT(4000);
        });
        return true;
    }
    if (a == "raid_hideout") {
        const Scene& s = sceneOf(n, true);
        if (s.gangs.empty()) return refuse(n, T3("no gang here", "pas de gang ici", "burada çete yok"));
        g_raid = Raid{};
        g_raid.at = coords(s.gangs.front()), g_raid.until = now() + 240000, g_raid.gang = s.gangs;
        for (const Ped& o : s.gangs) addMark(o, coords(o), "", true, 240000, "foe");
        n.defend = true, n.fists = false;
        if (n.mode != Mode::Following && n.mode != Mode::Bodyguard) n.mode = Mode::Bodyguard;
        const Ped first = g_raid.gang.front();
        gameJob([ped] { armIfNeeded(ped); });
        engage(n, first);
        status(fmt(T3("Your crew attacks the hideout: %d of them", "Ton équipe attaque le repaire : ils sont %d", "Ekibin mekana saldırıyor: %d kişiler"), int(g_raid.gang.size())), 6000);
        return true;
    }
    if (a == "airstrike") {
        Vector3 at{}, w;
        const Vector3 pc = coords(p);
        const Ped t = nearTarget(r.tgt);
        bool ok = false;
        if (t.valid() && exists(t) && dist(coords(t), pc) > 25.f) at = coords(t), ok = true;
        else if (waypoint(&w) && flat(w, pc) > 25.f && flat(w, pc) < 300.f) at = vec(w.x, w.y, groundZ(w, pc.z)), ok = true;
        for (const Ped& o : sceneOf(n).foes)
            if (!ok && dist(coords(o), pc) > 25.f) at = coords(o), ok = true;
        if (!ok) return refuse(n, T3("put a marker on the map, 25 to 300 m away", "mets un repère sur la carte, entre 25 et 300 m", "haritaya 25 ile 300 m arasında bir işaret koy"));
        longJob([at] { airstrikeJob(at); });
        return true;
    }
    if (a == "mark_enemies") {
        g_markFoes = now() + 300000;
        tell(T3("%s marks your enemies on the map", "%s marque tes ennemis sur la carte", "%s düşmanlarını haritada işaretliyor"), n.name);
        return true;
    }
    if (a == "infiltrate_gang") {
        const Scene& s = sceneOf(n, true);
        if (s.gangs.empty()) return refuse(n, T3("no gang here", "pas de gang ici", "burada çete yok"));
        const Ped o = s.gangs.front();
        g_spy = Spy{};
        g_spy.g = vh::invoke<uint32_t>(id::GET_PED_RELATIONSHIP_GROUP_HASH, o);
        g_spy.ped = ped, g_spy.name = n.name, g_spy.until = now() + 5400000, g_spy.warned = now() + 60000;
        remember(n, "you infiltrated a gang for the player and warn them when that gang is coming");
        saveMemory(n);
        tell(T3("%s joins them and will warn you before they come", "%s s'infiltre chez eux et te préviendra avant qu'ils arrivent", "%s aralarına sızıyor ve gelmeden önce seni uyaracak"), n.name, 7000);
        runJob(n, "infiltrate_gang", 40000, [o](Ped ped) {
            walkToEnt(ped, "infiltrate_gang", o, 2.0f, 30000, 1.2f);
            stopTask(ped);
            WAIT(4000);
        });
        return true;
    }
    return false;
}
