// Braquages et business louche (actions liees a l'endroit, here_acts.h). Idees et techniques des mods cites dans
// THIRD-PARTY.md ; code ecrit pour celui-ci. Inclus apres acts_fight.inc.

// Geste de travail sur place : le jeu n'a pas toutes les animations pour les deux sexes.
void work(const Ped& ped, const char* man, const char* woman) {
    playHere(ped, scenHash(vh::invoke<bool>(id::IS_PED_MALE, ped) ? man : woman));
}
const char* const kKneel = "kneel_inspect_ground";
const char* const kPhone = "stand_cellphone";

// Accroupi ou sur son telephone un moment ; faux si on l'a interrompu.
bool workFor(const Ped& ped, const char* act, uint64_t ms, const char* man = kKneel, const char* woman = kKneel) {
    stopTask(ped);
    WAIT(100);
    work(ped, man, woman);
    waitFor(ped, act, ms, [] { return false; });
    const bool ok = onJob(ped, act);
    if (ok) stopTask(ped);
    return ok;
}

// ---------------------------------------------------------------------------------------------------------------
// Alarmes : une alarme coupee (ou le quartier sans courant) ne sonne plus pendant quelques minutes.
// ---------------------------------------------------------------------------------------------------------------
struct Zone {
    Vector3 at;
    uint64_t until;
};
std::vector<Zone> g_noAlarm;
bool alarmCut(Vector3 at) {
    for (const Zone& z : g_noAlarm)
        if (now() < z.until && flat(z.at, at) < 60.f) return true;
    return false;
}
// chance (0-100) que l'alarme sonne : la police cherche le joueur s'il est la, sinon elle vient pour le voleur.
bool raiseAlarm(const Ped& thief, Vector3 at, int chance) {
    if (alarmCut(at)) return logf("alarme coupee : rien ne sonne"), false;
    if (irand(0, 99) >= chance) return false;
    status(T3("The alarm went off!", "L'alarme a sonné !", "Alarm çaldı!"), 5000);
    if (dist(coords(me()), at) < 45.f) vh::invoke<void>(id::VI_RAISE_PLAYER_WANTED_LEVEL, me(), 1);
    else callCops(thief, thief);
    return true;
}

// ---------------------------------------------------------------------------------------------------------------
// Butin : il le rapporte dans un sac qu'il tient a la main ; tu as ta part quand il arrive, le sac peut finir dans un coffre.
// ---------------------------------------------------------------------------------------------------------------
struct Bag {
    Ped by;
    Object o;
    uint64_t until;
};
std::vector<Bag> g_bags;
bool hasBag(const Ped& p) {
    for (const Bag& b : g_bags)
        if (b.by == p && exists(b.o)) return true;
    return false;
}
void takeBag(const Ped& ped) {  // le sac apparait dans sa main (le butin vient d'etre ramasse)
    if (hasBag(ped)) return;
    const Vector3 c = coords(ped);
    const Object o = makeObject(modelKey("mint_empty_bag_duffle_01a"), vec(c.x, c.y, c.z - 0.6f));
    if (!o.valid()) return;
    holdInHand(o, ped, vec(0.36f, 0.f, 0.f), vec(0.f, 4.64f, 1.05f));
    g_bags.push_back({ped, o, now() + 240000});
}
void leaveBag(const Ped& ped) {
    for (Bag& b : g_bags)
        if (b.by == ped) dropObject(b.o), b.until = 0;
}
// share : part du joueur, en %. dirty : argent de braquage, a blanchir.
void bringLoot(const Ped& ped, const char* act, int amount, int share, bool dirty, bool bag) {
    if (amount <= 0 || downed(ped)) return;
    if (bag) takeBag(ped);
    walkToEnt(ped, act, me(), 2.6f, 90000, 2.2f);
    if (downed(ped)) return;
    const Npc* m = findNpc(ped);
    const int mine = companion(ped) ? std::max(share, 80) : share, cash = amount * mine / 100;
    if (Npc* w = findNpc(ped)) w->wallet += amount - cash;
    if (dirty) g_dirty += cash;
    if (dist(coords(ped), coords(me())) < 60.f || (m && companion(ped))) pay(ped, cash, act);
    note(ped, fmt("you did a job for the player (%s) and shared $%d", act, amount));
}

// ---------------------------------------------------------------------------------------------------------------
// Coupure de courant : toutes les lumieres du quartier eteintes (methode du mode Blackout d'Undead, meme auteur).
// ---------------------------------------------------------------------------------------------------------------
namespace dark {
using SetFn = BOOL (*)(uint32_t, float);
using ClearFn = void (*)(uint32_t);
constexpr const char* kVars[] = {"light_override_mapdata_intensity", "light_override_interior_intensity", "light_override_tc_synced_intensity",
                                 "global_emissive_scale", "window_emissive_intensity_multiplier", "indirect_light_emissive_multiplier",
                                 "indirect_light_local_lights_multiplier", "light_distance_intensity"};
constexpr const wchar_t* kFlag = L"LEONIDA_BLACKOUT";  // le mod recharge (Inser) pendant la coupure
SetFn setVar = nullptr;
ClearFn clearVar = nullptr;
uint64_t until = 0;
bool bind() {
    static bool done = false;
    if (!done) {
        done = true;
        if (HMODULE h = GetModuleHandleW(L"ViceHook.dll")) {
            setVar = reinterpret_cast<SetFn>(GetProcAddress(h, "timecycleVarSet"));
            clearVar = reinterpret_cast<ClearFn>(GetProcAddress(h, "timecycleVarClear"));
        }
    }
    return setVar && clearVar;
}
void set(bool on) {
    if (!bind()) return;
    SetEnvironmentVariableW(kFlag, on ? L"1" : nullptr);
    safe<void>(id::DISABLE_LODLIGHTS, BOOL(on));
    for (const char* v : kVars) on ? void(setVar(joaat(v), 0.f)) : clearVar(joaat(v));
    logf("courant : %s", on ? "coupe" : "revenu");
}
void tick(uint64_t t) {
    static bool first = true;
    if (first) {  // coupure en cours quand le mod a ete recharge : on rend les lumieres
        first = false;
        wchar_t v[4] = {};
        if (GetEnvironmentVariableW(kFlag, v, 4)) set(false);
    }
    if (!until) return;
    if (t < until) return safe<void>(id::DISABLE_LODLIGHTS, TRUE);
    until = 0;
    set(false);
    status(T3("The power is back", "Le courant est revenu", "Elektrik geri geldi"), 4000);
}
}  // namespace dark
bool lightsReady() { return dark::bind(); }

// ---------------------------------------------------------------------------------------------------------------
// Tags : une peinture n'est pas possible dans le jeu, le mot est dessine a l'ecran a l'endroit du mur.
// ---------------------------------------------------------------------------------------------------------------
struct WallTag {
    Vector3 at, normal;
    std::string text;
};
std::vector<WallTag> g_tags;
void tagsTick() {
    if (g_tags.empty()) return;
    const Vector3 cam = vh::invoke<Vector3>(id::GET_FINAL_RENDERED_CAM_COORD);
    for (const WallTag& w : g_tags) {
        const float d = dist(cam, w.at);
        if (d > 32.f) continue;
        // vu de derriere le mur : rien
        if ((cam.x - w.at.x) * w.normal.x + (cam.y - w.at.y) * w.normal.y + (cam.z - w.at.z) * w.normal.z < 0.2f) continue;
        float x, y;
        if (screenOf(w.at, &x, &y)) shadowText(w.text, x, y, std::clamp(0.36f / std::max(d, 3.f), 0.012f, 0.09f), 0xFFFFFFF0u, 1, 1, 1.f);
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Affaires qui rapportent chaque jour du jeu (plantation, protection) : gardees dans la memoire du mod.
// ---------------------------------------------------------------------------------------------------------------
struct Business {
    std::string kind, owner;  // kind : "grow" ou "racket"
    Vector3 at;
    int daily = 0;
};
std::vector<Business> g_biz;
int gameDay() { return vh::invoke<int>(id::GET_CLOCK_DAY_OF_WEEK); }
void saveBusinesses() {
    std::vector<std::string> l;
    for (const Business& b : g_biz) l.push_back(fmt("%s\x1f%s\x1f%.1f\x1f%.1f\x1f%.1f\x1f%d", b.kind.c_str(), b.owner.c_str(), b.at.x, b.at.y, b.at.z, b.daily));
    memSet(L"business", L"list", packList(l));
}
void loadBusinesses() {
    for (const std::string& s : unpackList(memGet(L"business", L"list"))) {
        std::vector<std::string> f(1);
        for (char c : s)
            if (c == '\x1f') f.emplace_back();
            else f.back() += c;
        if (f.size() == 6) g_biz.push_back({f[0], f[1], vec(float(atof(f[2].c_str())), float(atof(f[3].c_str())), float(atof(f[4].c_str()))), atoi(f[5].c_str())});
    }
    if (!g_biz.empty()) logf("affaires : %zu", g_biz.size());
}
Business* bizAt(const char* kind, Vector3 at) {
    for (Business& b : g_biz)
        if (b.kind == kind && flat(b.at, at) < 25.f) return &b;
    return nullptr;
}
bool openBusiness(const Npc& n, const char* kind, Vector3 at, int daily) {
    if (bizAt(kind, at)) return false;
    if (g_biz.size() >= 8) g_biz.erase(g_biz.begin());
    g_biz.push_back({kind, n.name, at, daily});
    saveBusinesses();
    return true;
}
void businessTick() {  // toutes les 2 s : a chaque nouveau jour du jeu, la recette
    static int day = -1;
    static bool loaded = false;
    if (!loaded) loaded = true, loadBusinesses();
    const int d = gameDay();
    if (day < 0) day = d;
    if (d == day || d < 0) return;
    day = d;
    int sum = 0;
    for (const Business& b : g_biz) sum += b.daily * irand(75, 125) / 100;
    if (sum > 0) payPlayer(T3("Your businesses", "Tes affaires", "İşlerin"), sum);
}

// ---------------------------------------------------------------------------------------------------------------
// Les travaux
// ---------------------------------------------------------------------------------------------------------------
void lootBodiesJob(Ped ped, std::vector<Ped> bodies) {
    int sum = 0;
    for (const Ped& b : bodies) {
        if (!onJob(ped, "collect_loot") || sum > 3000) break;
        const Vector3 at = coords(b);
        if (!exists(b) || usedUp("body", at) || !walkTo(ped, "collect_loot", at, 1.6f, 15000, 2.2f)) continue;
        face(ped, at, 600);
        WAIT(500);
        if (!workFor(ped, "collect_loot", 2400)) return;
        const int has = safe<int>(id::GET_PED_MONEY, b);
        sum += has > 0 && has < 5000 ? has : irand(10, 120);
        safe<void>(id::SET_PED_MONEY, b, 0);
        useUp("body", at, 900000);
    }
    if (!sum) return status(T3("Nothing left on them", "Il ne reste rien sur eux", "Üzerlerinde bir şey kalmamış"), 5000);
    bringLoot(ped, "collect_loot", sum, 70, false, false);
}

void robStoreJob(Ped ped, Vector3 till, Ped clerk) {
    armIfNeeded(ped);
    Extra hold(clerk);
    if (!walkToEnt(ped, "rob_store", clerk, 2.6f, 25000, 2.2f)) return;
    stopTask(ped), stopTask(clerk);
    face(ped, coords(clerk), 1200);
    vh::invoke<void>(id::TASK_HANDS_UP, clerk, 26000, ped, -1, 0);
    note(clerk, nameOf(ped) + " robbed your store");
    sayLater(clerk, "your store is being robbed at gunpoint right now, you're terrified");
    if (!waitFor(ped, "rob_store", 3500, [] { return false; }) && !onJob(ped, "rob_store")) return;
    walkTo(ped, "rob_store", till, 1.7f, 9000);
    face(ped, till, 700);
    if (!workFor(ped, "rob_store", 4500)) return;
    useUp("till", till, 1800000);
    const bool rang = raiseAlarm(ped, till, 65);
    if (alive(clerk)) vh::invoke<void>(id::TASK_COWER, clerk, 15000, ped, 0);
    logf("magasin braque%s", rang ? ", alarme" : "");
    bringLoot(ped, "rob_store", irand(180, 750), 65, true, true);
}

void robTruckJob(Ped ped, Vehicle truck) {
    armIfNeeded(ped);
    const Ped drv = seatPed(truck, -1);
    if (drv.valid() && exists(drv) && drv != me()) vh::invoke<void>(id::TASK_VEHICLE_TEMP_ACTION, drv, truck, 27, 90000);  // il bloque la route
    auto back = [&] { return frontOf(truck, -4.6f); };
    if (!walkTo(ped, "rob_truck", back(), 1.6f, 35000, 2.4f) || !exists(truck)) return;
    face(ped, coords(truck), 700);
    WAIT(500);
    if (!workFor(ped, "rob_truck", 5000, kKneel, kKneel)) return;
    status(T3("Charge set: stay back!", "Charge posée : recule !", "Patlayıcı yerleşti: geri çekil!"), 4000);
    goTo(ped, frontOf(truck, -17.f), 3.0f);
    WAIT(5000);
    if (!exists(truck)) return;
    const Vector3 at = back();
    if (dist(coords(me()), at) > 6.f) safe<void>(id::ADD_EXPLOSION, at, 0, 0.25f, TRUE, FALSE, 0.5f);
    for (int d : {2, 3}) safe<void>(id::SET_VEHICLE_DOOR_OPEN, truck, d, FALSE, FALSE);
    vh::invoke<void>(id::VI_RAISE_PLAYER_WANTED_LEVEL, me(), 2);
    for (int s = -1; s < 3; ++s) {  // les convoyeurs descendent se battre
        const Ped g = seatPed(truck, s);
        if (!g.valid() || !exists(g) || g == me() || protectedPed(g)) continue;
        giveWeapon(g, kDefaultPistol, true);
        fighterStyle(g);
        vh::invoke<void>(id::TASK_COMBAT_PED, g, ped, 0u, 0, 0, 0);
    }
    if (!walkTo(ped, "rob_truck", at, 2.0f, 20000, 2.6f) || !workFor(ped, "rob_truck", 4000)) return;
    useUp("truck", coords(truck), 3600000);
    bringLoot(ped, "rob_truck", irand(2200, 6500), 60, true, true);
}

void breakOutJob(Ped ped, Ped t) {
    if (!walkToEnt(ped, "break_out", t, 1.4f, 25000, 2.4f)) return;
    face(ped, coords(t), 700);
    if (!workFor(ped, "break_out", 2800)) return;
    safe<void>(id::UNCUFF_PED, t);
    vh::invoke<void>(id::SET_PED_CONFIG_FLAG, t, 237, FALSE);
    stopTask(t);
    vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, t, FALSE);
    note(t, nameOf(ped) + " broke you out of police custody");
    if (Npc* m = findNpc(t); m && m->trust >= 2) startFollow(*m), m->mode = Mode::Following;  // un ami du joueur : il vient avec vous
    else vh::invoke<void>(id::TASK_FLEE_PED, t, ped, 0, 0);
    status(T3("The prisoner is free", "Le prisonnier est libre", "Tutuklu serbest"), 5000);
    Ped cop;
    for (const Ped& o : nearbyPeds(ped))  // un agent l'a vu
        if (exists(o) && !downed(o) && isCop(groupOf(o)) && dist(coords(o), coords(ped)) < 30.f) {
            vh::invoke<void>(id::TASK_COMBAT_PED, o, ped, 0u, 0, 0, 0);
            if (!cop.valid()) cop = o;
        }
    if (!cop.valid()) return;
    if (dist(coords(me()), coords(t)) < 40.f) vh::invoke<void>(id::VI_RAISE_PLAYER_WANTED_LEVEL, me(), 1);
    endWait(ped, "break_out", "les flics l'ont vu");
    if (Npc* m = findNpc(ped)) engage(*m, cop);
}

// Fausse alerte : les patrouilles du coin partent a l'oppose, et ne s'occupent plus de toi pendant ce temps.
void distractJob() {
    WAIT(5000);
    const Ped p = me();
    const Vector3 pc = coords(p);
    const float a = float(irand(0, 628)) * 0.01f;
    const Vector3 far_ = roadNear(vec(pc.x + 230.f * std::cos(a), pc.y + 230.f * std::sin(a), pc.z), pc.z);
    vh::invoke<void>(id::SET_POLICE_IGNORE_PLAYER, p, TRUE);
    safe<void>(id::CANCEL_ALL_POLICE_REPORTS);
    int sent = 0;
    for (const Ped& o : nearbyPeds(p)) {
        if (sent >= 8 || !exists(o) || downed(o) || !isCop(groupOf(o)) || protectedPed(o) || companion(o) || findNpc(o)) continue;
        ++sent;
        if (inVehicle(o)) {
            const Vehicle v = vehicleOf(o);
            if (isDriverOf(o, v)) sirenOn(v, true, true), driveTo(o, v, far_, true);
        } else goTo(o, far_, 2.4f);
    }
    status(sent ? fmt(T3("%d officers leave for the false alarm", "%d agents partent sur la fausse alerte", "%d polis sahte ihbara gidiyor"), sent)
                : std::string(T3("Dispatch is looking elsewhere", "Le central cherche ailleurs", "Merkez başka yere bakıyor")), 6000);
    for (int i = 0; i < 30; ++i) WAIT(1000);
    vh::invoke<void>(id::SET_POLICE_IGNORE_PLAYER, p, FALSE);
}

void safeJob(Ped ped, Vector3 at) {
    if (!walkTo(ped, "crack_safe", at, 1.9f, 40000)) {
        if (onJob(ped, "crack_safe")) status(T3("They can't reach the safe", "Impossible d'atteindre le coffre", "Kasaya ulaşamıyor"), 5000);
        return;
    }
    face(ped, at, 900);
    WAIT(800);
    status(T3("Cracking the safe...", "Ouverture du coffre...", "Kasa açılıyor..."), 6000);
    if (!workFor(ped, "crack_safe", 14000, "0xA3A131C9", "0xA3A131C9")) return;
    useUp("safe", at, 1800000);
    raiseAlarm(ped, at, 55);
    bringLoot(ped, "crack_safe", irand(600, 3200), 65, true, true);
}

void atmJob(Ped ped, Vector3 at, float deg) {
    const Vector3 f = dirOf(deg);
    const Vector3 stand = vec(at.x + f.x * 0.8f, at.y + f.y * 0.8f, at.z);  // devant l'ecran
    if (!walkTo(ped, "hack_atm", stand, 1.3f, 25000) && !walkTo(ped, "hack_atm", at, 1.8f, 8000)) return;
    face(ped, at, 900);
    WAIT(800);
    if (!workFor(ped, "hack_atm", 9000, kPhone, kPhone)) return;
    useUp("atm", at, 600000);
    raiseAlarm(ped, at, 30);
    bringLoot(ped, "hack_atm", irand(350, 1400), 65, true, false);
}

void sellGoodsJob(Ped ped, std::vector<Ped> buyers) {
    int sum = 0, sold = 0;
    for (const Ped& b : buyers) {
        if (sold >= 3 || !onJob(ped, "sell_goods")) break;
        if (!exists(b) || downed(b) || inVehicle(b)) continue;
        Extra hold(b);
        if (!walkToEnt(ped, "sell_goods", b, 1.5f, 14000)) continue;
        if (irand(0, 99) < 22) {  // celui-la n'en veut pas
            vh::invoke<void>(id::TASK_WALK_AWAY, b, ped);
            continue;
        }
        if (const PairAnim* pa = pairOf("handshake")) runPair(ped, b, *pa);
        ++sold, sum += irand(35, 160);
    }
    if (Npc* m = findNpc(ped)) m->dueSell = now() + 420000;
    if (!sum) return status(T3("Nobody wanted to buy", "Personne n'a voulu acheter", "Kimse almak istemedi"), 5000);
    if (irand(0, 99) < 12) raiseAlarm(ped, coords(ped), 100);  // quelqu'un a appele la police
    bringLoot(ped, "sell_goods", sum, 60, false, false);
}

void racketJob(Ped ped, Vector3 till, Ped clerk) {
    Extra hold(clerk);
    if (!walkToEnt(ped, "protection_racket", clerk, 1.7f, 25000)) return;
    stopTask(ped), stopTask(clerk);
    face(ped, coords(clerk), 1500), face(clerk, coords(ped), 1500);
    WAIT(1500);
    armIfNeeded(ped);
    WAIT(1200);
    vh::invoke<void>(id::TASK_COWER, clerk, 5000, ped, 0);
    waitFor(ped, "protection_racket", 4500, [] { return false; });
    const Npc* m = findNpc(ped);
    if (!m || !onJob(ped, "protection_racket")) return;
    equipFists(ped);
    const int daily = irand(120, 320);
    if (!openBusiness(*m, "racket", till, daily)) return;
    note(clerk, "you pay protection money to the player every day");
    sayLater(clerk, "you were just forced to pay protection money to the player every day: you give in, scared or bitter");
    status(fmt(T3("This shop now pays you about $%d a day", "Ce magasin te verse environ %d $ par jour", "Bu dükkan sana günde yaklaşık %d $ ödeyecek"), daily), 7000);
}

void chopJob(Ped ped, Vehicle v) {
    if (!walkToEnt(ped, "chop_car", v, 2.8f, 25000)) return;
    face(ped, coords(v), 800);
    WAIT(700);
    if (!workFor(ped, "chop_car", 6000, "kneel_weld_ground", kKneel) || !exists(v)) return;
    for (int d = 0; d < 6; ++d) {
        safe<void>(id::SET_VEHICLE_DOOR_BROKEN, v, d, FALSE);
        WAIT(350);
    }
    if (!workFor(ped, "chop_car", 5000, "kneel_weld_ground", kKneel) || !exists(v)) return;
    for (int w : {0, 1, 4, 5}) vh::invoke<void>(id::SET_VEHICLE_TYRE_BURST, v, w, TRUE, 1000.f);
    vh::invoke<void>(id::SET_VEHICLE_UNDRIVEABLE, v, TRUE);
    useUp("chop", coords(v), 3600000);
    bringLoot(ped, "chop_car", irand(250, 1200), 65, false, false);
}

void tagJob(Ped ped, Vector3 at, Vector3 normal, std::string text) {
    const Vector3 stand = vec(at.x + normal.x * 0.75f, at.y + normal.y * 0.75f, coords(ped).z);
    walkTo(ped, "tag_wall", stand, 0.6f, 9000);
    face(ped, at, 900);
    WAIT(900);
    if (!workFor(ped, "tag_wall", 6500, "stand_clean_window", kPhone)) return;
    if (g_tags.size() >= 20) g_tags.erase(g_tags.begin());
    g_tags.push_back({vec(at.x + normal.x * 0.04f, at.y + normal.y * 0.04f, at.z + 0.25f), normal, text});
    logf("tag : \"%s\"", text.c_str());
}

void trunkJob(Ped ped, Vehicle v) {
    const Vector3 back = frontOf(v, -3.1f);
    if (!walkTo(ped, "carry_bag", back, 1.4f, 30000) || !exists(v)) return;
    face(ped, coords(v), 800);
    safe<void>(id::SET_VEHICLE_DOOR_OPEN, v, 5, FALSE, FALSE);
    WAIT(1300);
    if (!onJob(ped, "carry_bag")) return;
    leaveBag(ped);
    WAIT(700);
    safe<void>(id::SET_VEHICLE_DOOR_SHUT, v, 5, FALSE);
    status(T3("The bag is in the trunk", "Le sac est dans le coffre", "Çanta bagajda"), 4000);
}

void cleanJob(Ped ped, std::vector<Ped> bodies) {
    int done = 0;
    for (const Ped& b : bodies) {
        if (done >= 4 || !onJob(ped, "clean_scene")) break;
        const Vector3 at = coords(b);
        if (!walkTo(ped, "clean_scene", at, 2.0f, 15000)) continue;
        face(ped, at, 600);
        WAIT(500);
        if (!workFor(ped, "clean_scene", 5000, "stand_mop_floor", kKneel)) return;
        safe<void>(id::WASH_DECALS_IN_RANGE, at, 7.f, 1.0f);
        safe<void>(id::REMOVE_DECALS_IN_RANGE, at, 7.f);
        if (exists(b)) safe<void>(id::CLEAR_PED_BLOOD_DAMAGE, b);
        ++done;
    }
    if (!done) return;
    safe<void>(id::CANCEL_ALL_POLICE_REPORTS);
    status(T3("The scene is clean", "La scène est nettoyée", "Olay yeri temizlendi"), 5000);
}

// ---------------------------------------------------------------------------------------------------------------
bool crimeAct(Npc& n, const Act& r) {
    const std::string& a = r.name;
    const Ped ped = n.ped, p = me();
    const Scene& s = sceneOf(n);
    const char* empty = T3("already emptied", "déjà vidé", "zaten boşaltılmış");
    if (a == "collect_loot") {
        const std::vector<Ped> bodies = s.bodies;
        runJob(n, "collect_loot", 180000, [bodies](Ped ped) { lootBodiesJob(ped, bodies); });
        return true;
    }
    if (a == "shoplift") {
        SpotHit till, shelf;
        nearestSpot(Spot::Till, s.pos, 40.f, &till);
        const Ped clerk = clerkAt(s, till.at);
        const bool has = nearestSpot(Spot::Shelf, till.at, 14.f, &shelf) || nearestSpot(Spot::Mannequin, till.at, 18.f, &shelf);
        const Vector3 at = has ? shelf.at : vec(till.at.x + 2.5f, till.at.y, till.at.z);
        if (usedUp("shelf", till.at)) return refuse(n, empty);
        runJob(n, "shoplift", 90000, [at, till, clerk](Ped ped) {
            if (!walkTo(ped, "shoplift", at, 1.8f, 30000)) return;
            face(ped, at, 700);
            WAIT(600);
            if (!workFor(ped, "shoplift", 4500, kKneel, kKneel)) return;
            useUp("shelf", till.at, 600000);
            const bool seen = alive(clerk) && irand(0, 99) < 25;
            if (seen) {
                status(T3("The shopkeeper saw the theft!", "Le vendeur a vu le vol !", "Satıcı hırsızlığı gördü!"), 5000);
                sayLater(clerk, "you just caught someone shoplifting in your store: you shout at them");
                callCops(clerk, ped);
            }
            bringLoot(ped, "shoplift", irand(25, 140), 70, false, false);
        });
        return true;
    }
    if (a == "wear_mask") {
        std::vector<Ped> team{ped};
        for (const Npc& m : g_npcs)
            if (m.ped != ped && companion(m.ped) && alive(m.ped) && !inVehicle(m.ped) && dist(coords(m.ped), s.pos) < 40.f) team.push_back(m.ped);
        const bool off = outfit::masked(ped);
        const int pick = irand(0, 200);
        longJob([team, off, pick] {
            int ok = 0;
            for (size_t i = 0; i < team.size(); ++i)
                if (alive(team[i])) ok += off ? outfit::maskOff(team[i]) : outfit::maskOn(team[i], pick + int(i));
            if (!ok) status(T3("No mask fits them", "Aucun masque ne leur va", "Hiçbir maske uymuyor"), 5000);
        });
        return true;
    }
    if (a == "sell_weapons") {
        struct Offer {
            std::initializer_list<const char*> words;
            uint32_t weapon;
            int price;
        };
        static const Offer offers[] = {{{"smg", "submachine", "uzi", "mitraillette", "hafif", "metralh", "пистолет-пулем", "رشاش", "عوزي"}, 0x9B877501u, 900},
                                       {{"shotgun", "pompe", "pump", "pompalı", "escopeta", "espingarda", "дробовик", "شوزن", "شوتغن", "شوت غن", "خرطوش", "بندقيه صيد"}, 0x2E40179Cu, 1200},
                                       {{"rifle", "assault", "assaut", "ak", "tüfek", "fuzil", "винтовк", "автомат", "بندقي", "كلاشن"}, 0x5DD5E66Du, 2200},
                                       {{"pistol", "gun", "flingue", "pistolet", "tabanca", "handgun", "пистолет", "ствол", "مسدس", "طبنجه"}, 0x362C337Eu, 350}};
        const Offer* o = nullptr;
        for (const Offer& x : offers)
            if (!o && hasWord(r.place, x.words)) o = &x;
        if (!o) {
            status(T3("Pistol $350, SMG $900, shotgun $1,200, rifle $2,200: say which one", "Pistolet 350 $, mitraillette 900 $, pompe 1 200 $, fusil 2 200 $ : dis lequel",
                      "Tabanca 350 $, hafif makineli 900 $, pompalı 1.200 $, tüfek 2.200 $: hangisi?"), 8000);
            return true;
        }
        const uint32_t w = o->weapon;
        const bool ammo = carried(p, w);  // il l'a deja : des munitions
        const std::string name = n.name;
        chargePlayer(n, ammo ? o->price / 6 : o->price, [w, name] {
            const bool ok = giveWeapon(me(), w, true);
            const std::string wn = weaponName(w).empty() ? T3("the weapon", "l'arme", "silah") : weaponName(w);
            status(ok ? fmt(T3("%s hands you: %s", "%s te remet : %s", "%s sana uzatıyor: %s"), name.c_str(), wn.c_str())
                      : std::string(T3("You can't carry that weapon", "Tu ne peux pas porter cette arme", "Bu silahı taşıyamazsın")), 6000);
        });
        return true;
    }
    if (a == "rob_store") {
        SpotHit till;
        nearestSpot(Spot::Till, s.pos, 40.f, &till);
        const Ped clerk = clerkAt(s, till.at);
        if (!clerk.valid()) return refuse(n, T3("no shopkeeper here", "pas de vendeur ici", "burada satıcı yok"));
        if (usedUp("till", till.at)) return refuse(n, empty);
        runJob(n, "rob_store", 170000, [till, clerk](Ped ped) { robStoreJob(ped, till.at, clerk); });
        return true;
    }
    if (a == "rob_truck") {
        const Vehicle truck = findVeh(s, 80.f, isArmored);
        if (!truck.valid()) return refuse(n, T3("no armored truck here", "pas de fourgon blindé ici", "burada zırhlı araç yok"));
        if (usedUp("truck", coords(truck))) return refuse(n, empty);
        runJob(n, "rob_truck", 200000, [truck](Ped ped) { robTruckJob(ped, truck); });
        return true;
    }
    if (a == "break_out") {
        const Ped t0 = nearTarget(r.tgt);
        const Ped t = t0.valid() && safe<bool>(id::IS_PED_CUFFED, t0) ? t0 : s.cuffed.empty() ? Ped{} : s.cuffed.front();
        if (!t.valid()) return nobody(n);
        runJob(n, "break_out", 50000, [t](Ped ped) { breakOutJob(ped, t); });
        return true;
    }
    if (a == "distract_cops") {
        tell(T3("%s calls in a false alarm...", "%s lance une fausse alerte...", "%s sahte ihbar veriyor..."), n.name);
        longJob([] { distractJob(); });
        return true;
    }
    if (a == "jam_police_radio") {
        tell(T3("%s jams the police radio for 30 seconds", "%s brouille la radio de la police 30 secondes", "%s polis telsizini 30 saniye karıştırıyor"), n.name);
        longJob([] {
            const Ped p = me();
            vh::invoke<void>(id::SET_POLICE_IGNORE_PLAYER, p, TRUE);
            for (int i = 0; i < 15; ++i) safe<void>(id::CANCEL_ALL_POLICE_REPORTS), WAIT(2000);
            vh::invoke<void>(id::SET_POLICE_IGNORE_PLAYER, p, FALSE);
        });
        return true;
    }
    if (a == "crack_safe") {
        SpotHit h;
        nearestSpot(Spot::Safe, s.pos, 20.f, &h);
        if (usedUp("safe", h.at)) return refuse(n, empty);
        runJob(n, "crack_safe", 180000, [h](Ped ped) { safeJob(ped, h.at); });
        return true;
    }
    if (a == "cut_alarm" || a == "blackout") {
        SpotHit h;
        const bool cut = a == "cut_alarm";
        if (!nearestSpot(Spot::Elec, s.pos, 45.f, &h, int(s.in)) && !(cut && nearestSpot(Spot::Till, s.pos, 40.f, &h)) && !(cut && nearestSpot(Spot::Safe, s.pos, 25.f, &h)))
            return refuse(n, T3("no electrical box here", "pas de boîtier électrique ici", "burada elektrik kutusu yok"));
        const char* act = cut ? "cut_alarm" : "blackout";
        runJob(n, act, 75000, [h, act, cut](Ped ped) {
            if (!walkTo(ped, act, h.at, 2.0f, 40000)) return;
            face(ped, h.at, 900);
            WAIT(800);
            if (!workFor(ped, act, 6500, "0x4EDF0519", kKneel)) return;
            g_noAlarm.push_back({h.at, now() + (cut ? 300000ull : 90000ull)});
            if (g_noAlarm.size() > 12) g_noAlarm.erase(g_noAlarm.begin());
            if (cut) return status(T3("Alarms are off here for 5 minutes", "Les alarmes sont coupées ici pour 5 minutes", "Buradaki alarmlar 5 dakika kapalı"), 6000);
            dark::until = now() + 90000;
            dark::set(true);
            status(T3("Power cut for 90 seconds", "Courant coupé pour 90 secondes", "Elektrik 90 saniye kesik"), 5000);
        });
        return true;
    }
    if (a == "wipe_cameras") {
        runJob(n, "wipe_cameras", 20000, [](Ped ped) {
            if (!workFor(ped, "wipe_cameras", 8000, kPhone, kPhone)) return;
            safe<void>(id::CANCEL_ALL_POLICE_REPORTS);
            const Ped p = me();
            bool seen = false;
            for (const Ped& o : nearbyPeds(p))
                seen = seen || (exists(o) && !downed(o) && isCop(groupOf(o)) && dist(coords(o), coords(p)) < 70.f && vh::invoke<bool>(id::HAS_ENTITY_CLEAR_LOS_TO_ENTITY, o, p, FALSE, FALSE));
            const int stars = vh::invoke<int>(id::GET_PLAYER_WANTED_LEVEL, p);
            if (stars > 0 && !seen) vh::invoke<void>(id::CLEAR_PLAYER_WANTED_LEVEL, p);
            status(stars > 0 && seen ? T3("Footage erased, but a cop can still see you", "Images effacées, mais un flic te voit encore", "Görüntüler silindi ama bir polis seni hâlâ görüyor")
                                     : T3("The footage is gone", "Les images sont effacées", "Görüntüler silindi"), 6000);
        });
        return true;
    }
    if (a == "hack_atm") {
        SpotHit h;
        nearestSpot(Spot::Atm, s.pos, 25.f, &h);
        if (usedUp("atm", h.at)) return refuse(n, empty);
        runJob(n, "hack_atm", 130000, [h](Ped ped) { atmJob(ped, h.at, h.h); });
        return true;
    }
    if (a == "remove_tracker") {
        const Vehicle v = pickCar(n, r, true);
        if (!v.valid()) return refuse(n, T3("no vehicle nearby", "aucun véhicule à côté", "yakında araç yok"));
        runJob(n, "remove_tracker", 45000, [v](Ped ped) {
            if (!walkToEnt(ped, "remove_tracker", v, 2.8f, 25000)) return;
            face(ped, coords(v), 700);
            WAIT(600);
            if (!workFor(ped, "remove_tracker", 6500) || !exists(v)) return;
            safe<void>(id::SET_VEHICLE_IS_STOLEN, v, FALSE);
            safe<void>(id::SET_VEHICLE_INFLUENCES_WANTED_LEVEL, v, FALSE);
            status(T3("Tracker removed: this car isn't reported anymore", "Traceur retiré : cette voiture n'est plus signalée", "Takip cihazı söküldü: bu araba artık aranmıyor"), 6000);
        });
        return true;
    }
    if (a == "car_alarms") {
        std::vector<Vehicle> cars;
        for (const Vehicle& v : s.cars)
            if (cars.size() < 7 && dist(coords(v), s.pos) < 45.f && emptyCar(v) && vehKind(v) == Vk::Car) cars.push_back(v);
        if (cars.empty()) return refuse(n, T3("no parked car nearby", "pas de voiture garée à côté", "yakında park etmiş araba yok"));
        runJob(n, "car_alarms", 40000, [cars](Ped ped) {
            walkToEnt(ped, "car_alarms", cars.front(), 2.6f, 12000, 2.0f);
            for (const Vehicle& v : cars) {
                if (!exists(v)) continue;
                safe<void>(id::SET_VEHICLE_ALARM, v, TRUE);
                safe<void>(id::START_VEHICLE_ALARM, v);
                safe<void>(id::PLAY_VEHICLE_HORN_FOR_DURATION, v, 2500);
                safe<void>(id::SET_VEHICLE_INDICATOR_LIGHTS, v, TRUE, TRUE);
                WAIT(DWORD(irand(250, 700)));
            }
            const Ped back = ped;
            longJob([cars] {
                WAIT(20000);
                for (const Vehicle& v : cars)
                    if (exists(v)) safe<void>(id::SET_VEHICLE_ALARM, v, FALSE), safe<void>(id::SET_VEHICLE_INDICATOR_LIGHTS, v, FALSE, FALSE);
            });
            (void)back;
        });
        return true;
    }
    if (a == "launder_money") {
        const int amount = std::clamp(r.n > 0 ? r.n : g_dirty, 1, g_dirty);
        const Ped who = ped;
        chargePlayer(n, amount, [amount, who] {
            g_dirty = std::max(0, g_dirty - amount);
            const std::string name = nameOf(who);
            longJob([amount, name] {
                for (int i = 0; i < 60; ++i) WAIT(1000);
                payPlayer(name.empty() ? T3("The launderer", "Le blanchisseur", "Aklayıcı") : name, amount * 85 / 100);
            });
        });
        tell(T3("%s launders it: clean money in a minute, minus 15%%", "%s s'en occupe : argent propre dans une minute, moins 15 %%", "%s aklıyor: bir dakikaya temiz para, %%15 komisyon"), n.name, 7000);
        return true;
    }
    if (a == "sell_goods") {
        if (now() < n.dueSell) return refuse(n, T3("nothing left to sell for now", "plus rien à vendre pour l'instant", "şimdilik satacak bir şey kalmadı"));
        const std::vector<Ped> buyers = bystanders(n);
        if (buyers.empty()) return nobody(n);
        runJob(n, "sell_goods", 130000, [buyers](Ped ped) { sellGoodsJob(ped, buyers); });
        return true;
    }
    if (a == "run_grow") {
        SpotHit h;
        nearestSpot(Spot::Weed, s.pos, 30.f, &h);
        const int daily = irand(350, 750);
        if (!openBusiness(n, "grow", h.at, daily)) return refuse(n, T3("someone already runs it for you", "quelqu'un s'en occupe déjà pour toi", "zaten biri senin için ilgileniyor"));
        remember(n, "you run the weed grow for the player");
        saveMemory(n);
        status(fmt(T3("%s runs the grow for you: about $%d a day", "%s s'occupe de la plantation : environ %d $ par jour", "%s ekim alanını yönetiyor: günde yaklaşık %d $"), n.name.c_str(), daily), 7000);
        return true;
    }
    if (a == "protection_racket") {
        SpotHit till;
        nearestSpot(Spot::Till, s.pos, 40.f, &till);
        const Ped clerk = clerkAt(s, till.at);
        if (!clerk.valid()) return refuse(n, T3("no shopkeeper here", "pas de vendeur ici", "burada satıcı yok"));
        if (bizAt("racket", till.at)) return refuse(n, T3("this shop already pays you", "ce magasin te paie déjà", "bu dükkan sana zaten ödüyor"));
        runJob(n, "protection_racket", 60000, [till, clerk](Ped ped) { racketJob(ped, till.at, clerk); });
        return true;
    }
    if (a == "chop_car") {
        for (const Ped& c : s.cops)
            if (dist(coords(c), s.pos) < 45.f) return refuse(n, T3("cops too close", "des flics trop près", "polisler çok yakın"));
        Vehicle v = r.car >= 1 ? pickCar(n, r, false) : Vehicle{};
        const Vehicle mine = playersCar();
        for (const Vehicle& x : s.cars)  // jamais la voiture du joueur sans qu'il la montre
            if (!v.valid() && x != mine && emptyCar(x) && vehKind(x) == Vk::Car && !usedUp("chop", coords(x)) && dist(coords(x), s.pos) < 40.f) v = x;
        if (!v.valid() || !emptyCar(v)) return refuse(n, T3("no parked car nearby", "pas de voiture garée à côté", "yakında park etmiş araba yok"));
        if (usedUp("chop", coords(v))) return refuse(n, T3("already stripped", "déjà désossée", "zaten parçalanmış"));
        runJob(n, "chop_car", 130000, [v](Ped ped) { chopJob(ped, v); });
        return true;
    }
    if (a == "tag_wall") {
        Vector3 at, normal;
        if (!wallAhead(ped, 6.f, &at, &normal)) return refuse(n, T3("no wall in front", "pas de mur devant", "önünde duvar yok"));
        std::string text = r.place.empty() ? std::string("LEONIDA") : firstLetters(r.place, 18);
        runJob(n, "tag_wall", 30000, [at, normal, text](Ped ped) { tagJob(ped, at, normal, text); });
        return true;
    }
    if (a == "carry_bag") {
        const Vehicle v = findVeh(s, 40.f, [](const Vehicle& v) { return vehKind(v) == Vk::Car && !isTrailer(v) && !isRail(v); });
        if (!v.valid()) return refuse(n, T3("no vehicle nearby", "aucun véhicule à côté", "yakında araç yok"));
        const Vehicle mine = playersCar();
        const Vehicle use = mine.valid() && dist(coords(mine), s.pos) < 40.f && vehKind(mine) == Vk::Car ? mine : v;
        runJob(n, "carry_bag", 45000, [use](Ped ped) { trunkJob(ped, use); });
        return true;
    }
    if (a == "clean_scene") {
        const std::vector<Ped> bodies = s.bodies;
        runJob(n, "clean_scene", 110000, [bodies](Ped ped) { cleanJob(ped, bodies); });
        return true;
    }
    if (a == "pay_bail") {
        const Ped t = s.cuffed.empty() ? Ped{} : s.cuffed.front();
        const int amount = std::clamp(r.n > 0 ? r.n : t.valid() ? 500 : 400 * std::max(1, s.wanted), 50, 5000);
        chargePlayer(n, amount, [t] {
            const Ped p = me();
            if (!t.valid() || !exists(t)) {
                vh::invoke<void>(id::CLEAR_PLAYER_WANTED_LEVEL, p);
                return status(T3("Your record is clear", "Ton casier est effacé", "Sicilin temiz"), 5000);
            }
            safe<void>(id::UNCUFF_PED, t);
            vh::invoke<void>(id::SET_PED_CONFIG_FLAG, t, 237, FALSE);
            stopTask(t);
            vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, t, FALSE);
            if (Npc* m = findNpc(t)) feel(*m, "saved");
            note(t, "the player paid your bail");
            vh::invoke<void>(id::TASK_WANDER_STANDARD, t, 10.f, 10);
            status(T3("Bail paid: they're free to go", "Caution payée : la personne est libre", "Kefalet ödendi: serbest"), 5000);
        });
        return true;
    }
    return false;
}

void crimeTick(uint64_t t, bool slow) {
    dark::tick(t);
    tagsTick();
    if (!slow) return;
    businessTick();
    for (Bag& b : g_bags)
        if (b.until && (t > b.until || !alive(b.by) || inVehicle(b.by))) dropObject(b.o), b.until = 0;
    g_bags.erase(std::remove_if(g_bags.begin(), g_bags.end(), [](const Bag& b) { return !b.until; }), g_bags.end());
}
