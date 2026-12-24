// Police, justice et secours (actions liees a l'endroit, here_acts.h). Techniques vues dans HelpMe, SorryOfficer, leonida-dispatch,
// viDuty et les autres mods cites dans THIRD-PARTY.md ; code ecrit pour celui-ci. Inclus apres acts_crime.inc.

// Gens et vehicules de service du jeu (cles releves par HelpMe). Le vehicule n'a sa peinture et son materiel qu'avec son habillage.
const uint64_t kOfficers[2] = {0x14D45C85EF35F23Eull, 0xCD6DE0990EEE91C2ull};
const uint64_t kMedics[2] = {0x7462BBDCEB2B8C3Bull, 0x8EB4DCF5D5E5A2D4ull};
const uint64_t kFiremen[2] = {0x49CBEA11ECC603FCull, 0x186203F95F2451F4ull};
const uint64_t kSwat[2] = {0xE30935864A8FDB5Aull, 0xF3DE794C9BFD8990ull};
const uint64_t kTowDriver = 0x4A2710A23AF0756Aull;
struct Rig {
    uint64_t model;
    uint32_t preset;
};
const Rig kPoliceCar = {0xBF0A70C52349C98Full, 0x2CA274DEu}, kAmbulance = {0x3B0670BEA7102573ull, 0x7F996E99u}, kFireTruck = {0x9F174535F0776A5Bull, 0xC924537Cu},
          kSwatVan = {0x0BB9FDEFC4BDE3DBull, 0x0948AC66u}, kTowTruck = {0x3F0D910B190DB6FCull, 0xFFBA5E01u};

// Une seule equipe de chaque sorte a la fois.
struct Busy {
    bool& b;
    explicit Busy(bool& x) : b(x) { b = true; }
    ~Busy() { b = false; }
};
bool g_ambulance = false, g_firemen = false, g_tow = false, g_swat = false, g_policeHeli = false;
bool alreadyComing() {
    status(T3("They're already on their way", "Ils sont déjà en route", "Zaten yoldalar"), 5000);
    return true;
}

// ---------------------------------------------------------------------------------------------------------------
// Ce qu'un controle trouve sur quelqu'un : la meme reponse chaque fois, et vraie quand le jeu le sait (arme, alcool, voiture volee).
// ---------------------------------------------------------------------------------------------------------------
uint32_t luckOf(const Ped& p, uint32_t salt) {  // toujours le meme nombre pour la meme personne
    uint32_t h = p == me() ? 0x5A17u : uint32_t(p.a ^ (p.a >> 32)) * 2654435761u;
    h ^= salt * 0x9E3779B9u, h ^= h >> 15, h *= 0x85EBCA6Bu, h ^= h >> 13;
    return h;
}
float alcoholOf(const Ped& p) {  // g/L
    const Npc* m = findNpc(p);
    float d = m ? m->drunk : 0.f;  // 0-100
    if (d < 1.f && safe<bool>(id::IS_PED_DRUNK, p)) d = 55.f;
    if (d < 1.f && luckOf(p, 3) % 100 < 12) d = 12.f + float(luckOf(p, 4) % 40);
    return d * 0.026f;
}
std::string carriedBy(const Ped& p) {  // ce qu'on trouve sur lui, pour l'IA et pour l'ecran
    std::vector<std::string> l;
    if (const uint32_t w = currentWeapon(p); w && vh::invoke<bool>(id::IS_PED_ARMED, p, 7)) l.push_back(weaponName(w).empty() ? T3("a weapon", "une arme", "bir silah") : weaponName(w));
    if (p == me()) {
        if (g_dirty > 0) l.push_back(fmt(T3("$%d of robbery cash", "%d $ d'argent de braquage", "%d $ soygun parası"), g_dirty));
    } else {
        const int cash = safe<int>(id::GET_PED_MONEY, p);
        if (cash > 0 && cash < 100000) l.push_back(fmt("$%d", cash));
        const Npc* m = findNpc(p);
        const bool shady = isGang(groupOf(p)) || (m && hasWord(m->role, {"dealer", "junkie", "gang", "tweaker"}));
        if (luckOf(p, 1) % 100 < (shady ? 60u : 8u)) l.push_back(T3("drugs", "de la drogue", "uyuşturucu"));
    }
    std::string s;
    for (const std::string& x : l) s += (s.empty() ? "" : ", ") + x;
    return s;
}

// L'agent rejoint la personne, qui ne bouge plus, et lui fait face.
bool stopPerson(const Ped& ped, const char* act, const Ped& t, bool hands) {
    if (inVehicle(t)) {  // au volant ou passager : la voiture ne bouge plus
        if (t != me() && isDriverOf(t, vehicleOf(t))) vh::invoke<void>(id::TASK_VEHICLE_TEMP_ACTION, t, vehicleOf(t), 27, 45000);
    } else if (t != me() && !companion(t)) {
        stopTask(t);
        if (hands) vh::invoke<void>(id::TASK_HANDS_UP, t, 25000, ped, -1, 0);
        else vh::invoke<void>(id::TASK_STAND_STILL, t, 25000);
    }
    if (!walkToEnt(ped, act, t, inVehicle(t) ? 2.1f : 1.7f, 20000)) return false;
    face(ped, coords(t), 1500);
    if (t != me() && !hands && !inVehicle(t)) face(t, coords(ped), 1500);
    WAIT(1200);
    return onJob(ped, act);
}
void letWalk(const Ped& t) {  // fini : il repart
    if (t == me() || !alive(t) || companion(t)) return;
    if (inVehicle(t)) {
        const Vehicle v = vehicleOf(t);
        if (!isDriverOf(t, v)) return;
        blinkers(v, false, false);
        return vh::invoke<void>(id::TASK_VEHICLE_DRIVE_WANDER, t, v, 14.f, uint32_t(kCalmStyle), FALSE);
    }
    stopTask(t);
    if (!findNpc(t)) vh::invoke<void>(id::TASK_WANDER_STANDARD, t, 10.f, 10);
}
// Resultat du controle : affiche au joueur, et dit a l'agent pour sa replique suivante.
void finding(const Ped& ped, const Ped& t, const std::string& shown, const std::string& ai) {
    status(shown, 8000);
    sayLater(ped, ai + (t == me() ? ", the player is standing in front of you: tell them what happens next" : ": tell the player"));
    note(ped, ai);
}

void papersJob(Ped ped, Ped t) {
    std::unique_ptr<Extra> hold;
    if (t != me()) hold = std::make_unique<Extra>(t);
    if (!stopPerson(ped, "check_papers", t, false)) return;
    if (const PairAnim* pa = pairOf("handshake"); pa && !inVehicle(t)) runPair(ped, t, *pa);  // l'autre lui tend ses papiers
    if (!workFor(ped, "check_papers", 4500, "stand_write_notebook", "stand_write_notebook")) return;
    const Npc* m = findNpc(t);
    const int stars = t == me() ? vh::invoke<int>(id::GET_PLAYER_WANTED_LEVEL, t) : 0;
    const bool wanted = stars > 0 || (t != me() && luckOf(t, 2) % 100 < (isGang(groupOf(t)) ? 45u : 6u));
    const bool expired = !wanted && luckOf(t, 5) % 100 < 14;
    const std::string who = t == me() ? T3("You", "Toi", "Sen") : m ? m->name : std::string(T3("This person", "Cette personne", "Bu kişi"));
    finding(ped, t,
            who + ": " + (wanted ? T3("wanted by the police", "recherché par la police", "polis tarafından aranıyor") : expired ? T3("expired ID", "papiers périmés", "kimliğin süresi dolmuş")
                                                                                                                               : T3("papers in order", "papiers en règle", "belgeler tamam")),
            std::string("you checked the papers of ") + (t == me() ? "the player" : m ? m->name.c_str() : "that person") + ": " +
                (wanted ? "there is a warrant out for them" : expired ? "their ID has expired" : "everything is in order"));
    if (!wanted) letWalk(t);
}
void breathJob(Ped ped, Ped t) {
    std::unique_ptr<Extra> hold;
    if (t != me()) hold = std::make_unique<Extra>(t);
    if (!stopPerson(ped, "breathalyzer", t, false)) return;
    waitFor(ped, "breathalyzer", 3500, [] { return false; });
    if (!onJob(ped, "breathalyzer")) return;
    const float g = alcoholOf(t);  // 0,8 g/L : la limite en Floride
    const bool over = g >= 0.8f;
    finding(ped, t, fmt(T3("Breath test: %.2f g/L, %s", "Alcootest : %.2f g/L, %s", "Alkol testi: %.2f g/L, %s"), g, over ? T3("over the limit", "au-dessus de la limite", "sınırın üstünde") : T3("under the limit", "sous la limite", "sınırın altında")),
            fmt("you gave a breath test to %s: %.2f g/L of alcohol, %s", t == me() ? "the player" : "that person", g, over ? "well over the legal limit" : "under the legal limit"));
    if (!over) letWalk(t);
}
void friskJob(Ped ped, Ped t) {
    std::unique_ptr<Extra> hold;
    if (t != me()) hold = std::make_unique<Extra>(t);
    if (!stopPerson(ped, "search_person", t, true)) return;
    if (!walkToEnt(ped, "search_person", t, 1.1f, 6000, 1.0f) && !onJob(ped, "search_person")) return;
    if (!workFor(ped, "search_person", 3500)) return;
    const std::string found = carriedBy(t);
    const bool dirty = t == me() && g_dirty > 0;
    finding(ped, t, found.empty() ? std::string(T3("Search: nothing on them", "Fouille : rien sur lui", "Arama: üzerinde bir şey yok")) : fmt(T3("Search: %s", "Fouille : %s", "Arama: %s"), found.c_str()),
            fmt("you searched %s and found: %s", t == me() ? "the player" : "that person", found.empty() ? "nothing" : found.c_str()));
    if (dirty) {  // l'argent d'un braquage est saisi
        const int64_t cash = playerCash();
        const int take = int(std::min<int64_t>(g_dirty, std::max<int64_t>(0, cash - 1)));
        g_dirty = 0;
        if (Npc* m = findNpc(ped); m && take > 0) chargePlayer(*m, take);
    }
    if (found.empty()) letWalk(t);
}
void searchCarJob(Ped ped, Vehicle v) {
    if (!walkTo(ped, "search_car", frontOf(v, -3.0f), 1.5f, 25000) || !exists(v)) return;
    face(ped, coords(v), 700);
    safe<void>(id::SET_VEHICLE_DOOR_OPEN, v, 5, FALSE, FALSE);
    WAIT(700);
    const bool ok = workFor(ped, "search_car", 4500);
    if (exists(v)) safe<void>(id::SET_VEHICLE_DOOR_SHUT, v, 5, FALSE);
    if (!ok) return;
    const uint32_t luck = uint32_t(v.a ^ (v.a >> 32)) * 2654435761u >> 7;
    const bool stolen = safe<bool>(id::IS_VEHICLE_STOLEN, v);
    const char* what = luck % 100 < 12 ? T3("a hidden gun", "une arme cachée", "gizlenmiş bir silah")
                       : luck % 100 < 26 ? T3("drugs in the trunk", "de la drogue dans le coffre", "bagajda uyuşturucu") : nullptr;
    std::string s = stolen ? T3("reported stolen", "signalée volée", "çalıntı ihbarı var") : "";
    if (what) s += (s.empty() ? "" : ", ") + std::string(what);
    finding(ped, me(), fmt(T3("Vehicle search: %s", "Fouille du véhicule : %s", "Araç araması: %s"), s.empty() ? T3("nothing", "rien", "bir şey yok") : s.c_str()),
            "you searched the car and found: " + (s.empty() ? std::string("nothing illegal") : s));
}

// ---------------------------------------------------------------------------------------------------------------
// Controle routier : a pied il fait signe, en patrouille il suit avec le gyrophare ; la voiture se range, il va a la vitre.
// ---------------------------------------------------------------------------------------------------------------
Vehicle g_stopped;  // dernier vehicule controle (pour l'amende)
void pullOverJob(Ped ped, Vehicle v) {
    const Ped drv = seatPed(v, -1);
    if (!drv.valid() || !exists(drv)) return;
    Extra hold(drv);
    const Vehicle patrol = inVehicle(ped) ? vehicleOf(ped) : Vehicle{};
    if (patrol.valid() && isDriverOf(ped, patrol)) {  // il suit, gyrophare allume
        sirenOn(patrol, true, true);
        vh::invoke<void>(id::TASK_VEHICLE_FOLLOW, ped, patrol, v, 24.f, uint32_t(kFastStyle), 9, FALSE);
        waitFor(ped, "pull_over", 25000, [&] { return !exists(v) || flat(coords(patrol), coords(v)) < 22.f; });
        if (!exists(v) || flat(coords(patrol), coords(v)) > 45.f) {
            sirenOn(patrol, false, false);
            return status(T3("They got away", "Il a filé", "Kaçtı"), 5000);
        }
    } else {
        face(ped, coords(v), 1000);
        playHere(ped, scenHash("stand_construction_flagger"));  // il fait signe de s'arreter
    }
    // la voiture se range sur le bord de la route, a droite, puis coupe
    const Vector3 f = vh::invoke<Vector3>(id::GET_ENTITY_FORWARD_VECTOR, v), c = coords(v);
    const Vector3 side = vec(c.x + f.x * 14.f + f.y * 2.8f, c.y + f.y * 14.f - f.x * 2.8f, c.z);
    vh::invoke<void>(id::TASK_VEHICLE_DRIVE_TO_COORD, drv, v, side, 7.f, 1, 0u, kCalmStyle, 2.5f, -1.f);
    waitFor(ped, "pull_over", 6000, [&] { return !exists(v) || flat(coords(v), side) < 3.5f; });
    if (!exists(v)) return;
    vh::invoke<void>(id::TASK_VEHICLE_TEMP_ACTION, drv, v, 27, 120000);
    blinkers(v, true, true);
    g_stopped = v;
    if (patrol.valid()) {
        const Vector3 behind = frontOf(v, -9.f);
        vh::invoke<void>(id::TASK_VEHICLE_DRIVE_TO_COORD, ped, patrol, behind, 7.f, 1, 0u, kCalmStyle, 2.5f, -1.f);
        waitFor(ped, "pull_over", 8000, [&] { return flat(coords(patrol), behind) < 4.f; });
        vh::invoke<void>(id::TASK_VEHICLE_TEMP_ACTION, ped, patrol, 27, 1500);
        WAIT(1200);
        safe<void>(id::SET_VEHICLE_HAS_MUTED_SIRENS, patrol, TRUE);  // gyrophare sans le son
        vh::invoke<void>(id::TASK_LEAVE_ANY_VEHICLE, ped, 0, 0);
        WAIT(2500);
    }
    safe<void>(id::ROLL_DOWN_WINDOW, v, 0);
    if (!walkToEnt(ped, "pull_over", drv, 1.9f, 25000)) return;
    face(ped, coords(drv), 1500);
    sayLater(ped, "you pulled a driver over and stand at their window: say your line to the driver");
    // le conducteur attend qu'il ait fini : amende, papiers ou « circulez » changent la chaine et le liberent
    waitFor(ped, "pull_over", 60000, [&] { return downed(drv) || !exists(v) || !isDriverOf(drv, v); });
    for (int i = 0; i < 400 && exists(v) && !downed(ped); ++i) {  // le controle continue : il reste arrete jusqu'a la fin
        const Npc* m = findNpc(ped);
        if (!m || m->chain != Npc::Chain::Wait || !hasWord(m->chainAct, {"ticket", "check_papers", "breathalyzer", "search_"})) break;
        WAIT(100);
    }
    if (exists(v)) blinkers(v, false, false);
    if (exists(v) && alive(drv) && isDriverOf(drv, v)) vh::invoke<void>(id::TASK_VEHICLE_DRIVE_WANDER, drv, v, 14.f, uint32_t(kCalmStyle), FALSE);
    if (patrol.valid() && exists(patrol)) sirenOn(patrol, false, false);
}

// ---------------------------------------------------------------------------------------------------------------
// Barrage : herses en travers, barrieres et une patrouille. Une voiture qui roule dessus creve pour de bon.
// ---------------------------------------------------------------------------------------------------------------
struct Strip {
    Vector3 at, dir;  // dir : le sens de la route
    float half;       // demi-longueur de la herse
};
struct Roadblock {
    std::vector<Object> objects;
    std::vector<Strip> strips;
    Crew crew;
    Vector3 at{};
    uint64_t until = 0;
} g_block;
std::unordered_map<uint64_t, Vector3> g_blockSeen;  // ou etait chaque voiture a l'image d'avant

bool roadAhead(Vector3 at, Vector3* node, float* deg) {
    alignas(16) float pos[8] = {}, hdg[4] = {};
    if (!vh::invoke<bool>(id::GET_CLOSEST_VEHICLE_NODE_WITH_HEADING, at, reinterpret_cast<uint64_t>(pos), reinterpret_cast<uint64_t>(hdg), 1, 3.0f, FALSE)) return false;
    if (!std::isfinite(pos[0]) || !std::isfinite(hdg[0])) return false;
    *node = vec(pos[0], pos[1], pos[2]);
    *deg = capsInRadians() && std::fabs(hdg[0]) <= 6.3f ? hdg[0] * 57.29578f : hdg[0];
    return flat(*node, at) < 60.f;
}
struct Size {  // d'un modele : taille, et de combien le lever pour qu'il repose sur le sol
    float x = 1.f, y = 1.f, lift = 0.f;
};
Size sizeOf(uint64_t key) {
    alignas(16) float lo[8] = {}, hi[8] = {};
    safe<void>(id::GET_MODEL_DIMENSIONS, key, reinterpret_cast<uint64_t>(lo), reinterpret_cast<uint64_t>(hi));
    Size s;
    if (std::isfinite(lo[0]) && std::isfinite(hi[0]) && hi[0] > lo[0] && hi[1] > lo[1] && hi[0] - lo[0] < 60.f) s.x = hi[0] - lo[0], s.y = hi[1] - lo[1], s.lift = std::clamp(-lo[2], 0.f, 2.f);
    return s;
}
Object standObject(uint64_t key, Vector3 at, float deg, bool solid) {  // pose au sol, tourne, fixe
    at.z = groundZ(vec(at.x, at.y, at.z - 1.f), at.z);
    const Object o = makeObject(key, at);
    if (!o.valid()) return o;
    at.z += sizeOf(key).lift + 0.03f;
    safe<void>(id::SET_ENTITY_COORDS_NO_OFFSET, o, at, FALSE, FALSE, FALSE, 0.f);
    vh::invoke<void>(id::SET_ENTITY_HEADING, o, capDeg(deg));
    safe<void>(id::SET_ENTITY_COLLISION, o, BOOL(solid), BOOL(solid), FALSE);
    safe<void>(id::FREEZE_ENTITY_POSITION, o, TRUE);
    return o;
}
void endRoadblock() {
    for (Object& o : g_block.objects) dropObject(o);
    g_block.objects.clear(), g_block.strips.clear(), g_block.until = 0;
    g_blockSeen.clear();
    if (g_block.crew.men.empty()) return;
    const Crew c = g_block.crew;
    g_block.crew = Crew{};
    longJob([c] {
        Crew x = c;
        crewLeave(x);
    });
}
void roadblockJob(Ped ped) {
    endRoadblock();
    const Vector3 f = vh::invoke<Vector3>(id::GET_ENTITY_FORWARD_VECTOR, me()), c = coords(me());
    Vector3 node;
    float deg = 0.f;
    if (!roadAhead(vec(c.x + f.x * 32.f, c.y + f.y * 32.f, c.z), &node, &deg) && !roadAhead(c, &node, &deg))
        return status(T3("No road to block here", "Pas de route à bloquer ici", "Burada kapatılacak yol yok"), 5000);
    g_block.at = node, g_block.until = now() + 300000;
    const Vector3 dir = dirOf(deg), across = vec(dir.y, -dir.x, 0.f);
    const uint64_t strip = 0x4CBAC5C3F119EDA8ull, barrier = 0xF10876D7D991343Bull;
    WAIT(0);
    Object first = standObject(strip, node, deg, false);  // le jeu ne connait la taille qu'une fois le modele charge
    const Size sz = sizeOf(strip);
    dropObject(first);
    const bool turn = sz.y > sz.x;  // l'objet est long dans l'autre sens
    const float span = std::clamp(std::max(sz.x, sz.y), 2.f, 8.f);
    auto at = [&](float ahead, float side) { return vec(node.x + dir.x * ahead + across.x * side, node.y + dir.y * ahead + across.y * side, node.z); };
    for (float side : {0.f, -span, span}) {
        const Object o = standObject(strip, at(0.f, side), deg + (turn ? 90.f : 0.f), false);
        if (!o.valid()) continue;
        g_block.objects.push_back(o);
        g_block.strips.push_back({at(0.f, side), dir, span * 0.5f + 0.2f});
    }
    if (g_block.strips.empty()) {
        g_block.until = 0;
        return status(T3("The roadblock couldn't be set up", "Le barrage n'a pas pu être posé", "Barikat kurulamadı"), 6000);
    }
    for (float side : {-1.f, 1.f}) {
        const Object o = standObject(barrier, at(4.f, side * (span * 1.5f + 1.4f)), deg, true);
        if (o.valid()) g_block.objects.push_back(o);
    }
    status(T3("Roadblock in place: spike strips across the road", "Barrage en place : herses en travers de la route", "Barikat kuruldu: yola çivili şerit serildi"), 6000);
    addMark(Entity{}, node, T3("Roadblock", "Barrage", "Barikat"), false, 300000, "block");
    Crew crew;  // une patrouille se gare derriere les herses
    if (crewSpawn(crew, kPoliceCar.model, kPoliceCar.preset, {kOfficers[0], kOfficers[1]}, at(12.f, 0.f), 70.f)) {
        for (const Ped& m : crew.men) giveWeapon(m, kDefaultPistol, false);
        crewArrive(crew, at(12.f, 0.f), Entity{}, 45000, true, 14.f);
        for (const Ped& m : crew.men)
            if (!downed(m)) vh::invoke<void>(id::TASK_GUARD_CURRENT_POSITION, m, 6.f, 6.f, TRUE);
        if (crew.car.valid()) safe<void>(id::SET_VEHICLE_HAS_MUTED_SIRENS, crew.car, TRUE);
        g_block.crew = crew;
    }
    (void)ped;
}
void roadblockTick(uint64_t t) {  // a chaque image : qui passe sur une herse
    if (!g_block.until) return;
    if (t > g_block.until || flat(coords(me()), g_block.at) > 400.f) return removeMarks("block"), endRoadblock();
    for (const Vehicle& v : nearbyVehicles(me())) {
        if (!exists(v) || flat(coords(v), g_block.at) > 40.f || vehKind(v) == Vk::Heli || vehKind(v) == Vk::Plane || v == g_block.crew.car) continue;
        const Vector3 to = coords(v);
        const auto it = g_blockSeen.find(v.a);
        const Vector3 from = it == g_blockSeen.end() ? to : it->second;
        g_blockSeen[v.a] = to;
        if (dist(from, to) > 12.f || dist(from, to) < 0.02f) continue;
        for (const Strip& s : g_block.strips) {
            const float a = (from.x - s.at.x) * s.dir.x + (from.y - s.at.y) * s.dir.y, b = (to.x - s.at.x) * s.dir.x + (to.y - s.at.y) * s.dir.y;
            if (a * b > 0.f || std::fabs(b - a) < 0.001f) continue;  // il n'a pas franchi la ligne
            const float k = -a / (b - a), x = from.x + (to.x - from.x) * k, y = from.y + (to.y - from.y) * k;
            const float off = (x - s.at.x) * s.dir.y - (y - s.at.y) * s.dir.x;
            if (std::fabs(off) > s.half + 0.9f || std::fabs(to.z - s.at.z) > 2.2f) continue;
            for (int w : {0, 1, 4, 5}) vh::invoke<void>(id::SET_VEHICLE_TYRE_BURST, v, w, TRUE, 1000.f);
            logf("barrage : pneus creves");
            break;
        }
    }
}

// Route fermee : il se met en travers et arrete les conducteurs qui arrivent, sauf le joueur.
void closeStreetJob(Ped ped) {
    Vector3 node;
    float deg = 0.f;
    if (!roadAhead(coords(ped), &node, &deg)) return;
    if (!walkTo(ped, "close_street", node, 1.6f, 25000)) return;
    stopTask(ped);
    WAIT(100);
    playHere(ped, scenHash(vh::invoke<bool>(id::IS_PED_MALE, ped) ? "stand_construction_flagger" : "stand_police_guard"));
    status(T3("The street is closed", "La rue est fermée", "Sokak kapatıldı"), 5000);
    std::vector<std::pair<Ped, Vehicle>> held;
    waitFor(ped, "close_street", 300000, [&] {
        for (const Vehicle& v : nearbyVehicles(ped)) {
            if (!exists(v) || held.size() >= 12 || flat(coords(v), node) > 26.f || isRail(v) || flying(v)) continue;
            const Ped d = seatPed(v, -1);
            if (!d.valid() || !exists(d) || d == me() || companion(d) || isCop(groupOf(d)) || protectedPed(d)) continue;
            const Vector3 f = vh::invoke<Vector3>(id::GET_ENTITY_FORWARD_VECTOR, v), c = coords(v);
            if ((node.x - c.x) * f.x + (node.y - c.y) * f.y < 0.f) continue;  // il s'eloigne
            if (std::any_of(held.begin(), held.end(), [&](const auto& h) { return h.second == v; })) continue;
            vh::invoke<void>(id::TASK_VEHICLE_TEMP_ACTION, d, v, 27, 300000);
            held.push_back({d, v});
        }
        WAIT(400);
        return false;
    });
    for (const auto& h : held)  // la rue rouvre
        if (exists(h.second) && alive(h.first) && isDriverOf(h.first, h.second)) vh::invoke<void>(id::TASK_VEHICLE_DRIVE_WANDER, h.first, h.second, 14.f, uint32_t(kCalmStyle), FALSE);
}

// ---------------------------------------------------------------------------------------------------------------
// Renforts : helico, SWAT, transport au poste
// ---------------------------------------------------------------------------------------------------------------
void heliJob(Entity target) {
    Busy busy(g_policeHeli);
    const Vector3 c = coords(target);
    const float a = float(irand(0, 628)) * 0.01f;
    const Vector3 at = vec(c.x + 130.f * std::cos(a), c.y + 130.f * std::sin(a), c.z + 55.f);
    Vehicle heli;
    Ped pilot;
    std::string why;
    const uint64_t model = 0x58FC7079F9A30ABAull;
    if (!spawnVehicle(model, at, capTo(at, c), &heli) || !heli.valid()) return status(T3("No helicopter available", "Pas d'hélico disponible", "Helikopter yok"), 5000);
    safe<void>(id::FREEZE_ENTITY_POSITION, heli, TRUE);  // en l'air sans pilote, il tomberait
    vh::invoke<void>(id::SET_ENTITY_AS_MISSION_ENTITY, heli, TRUE, TRUE);
    safe<void>(id::SET_ENTITY_COORDS_NO_OFFSET, heli, at, FALSE, FALSE, FALSE, 0.f);
    if (!vspawn::ped(0x7D2042290C6283EFull, vec(at.x, at.y, at.z - 2.f), 0.f, &pilot, &why)) {
        alignas(16) Entity ref = heli;
        safe<void>(id::DELETE_VEHICLE, reinterpret_cast<uint64_t>(&ref));
        logf("helico : pas de pilote (%s)", why.c_str());
        return status(T3("No helicopter available", "Pas d'hélico disponible", "Helikopter yok"), 5000);
    }
    ownPed(pilot);
    vh::invoke<void>(id::SET_PED_INTO_VEHICLE, pilot, heli, -1);
    vh::invoke<void>(id::SET_VEHICLE_ENGINE_ON, heli, TRUE, TRUE, FALSE);
    safe<void>(id::SET_HELI_BLADES_FULL_SPEED, heli);
    WAIT(600);
    vh::invoke<void>(id::TASK_HELI_CHASE, pilot, target, vec(0, 0, 35.f));
    safe<void>(id::FREEZE_ENTITY_POSITION, heli, FALSE);
    addMark(heli, at, "", false, 180000, "heli");
    status(T3("Police helicopter overhead", "Hélico de la police au-dessus", "Polis helikopteri tepede"), 6000);
    const uint64_t end = now() + 180000;
    uint64_t next = now() + 4000;
    while (now() < end && exists(heli) && !downed(pilot) && exists(target) && dist(coords(heli), coords(target)) < 400.f) {
        if (now() >= next) next = now() + 4000, vh::invoke<void>(id::TASK_HELI_CHASE, pilot, target, vec(0, 0, 35.f));
        WAIT(250);
    }
    removeMarks("heli");
    if (exists(heli) && !downed(pilot)) {  // il s'en va
        const Vector3 h = coords(heli);
        vh::invoke<void>(id::TASK_HELI_MISSION, pilot, heli, Entity{}, Entity{}, vec(h.x + 900.f, h.y + 900.f, h.z + 80.f), 4, 35.f, 20.f, -1.f, -1, -1.f, 0, vec(0, 0, 0), vec(0, 0, 0));
        WAIT(15000);
    }
    releaseEntity(pilot), releaseEntity(heli);
}
void swatJob(Ped t) {
    Busy busy(g_swat);
    Extra hold(t);
    vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, t, FALSE);
    WAIT(4000);
    Crew c;
    if (!crewSpawn(c, kSwatVan.model, kSwatVan.preset, {kSwat[0], kSwat[1], kSwat[0], kSwat[1]}, coords(t), 95.f)) return status(T3("SWAT isn't coming", "Le SWAT ne vient pas", "SWAT gelmiyor"), 5000);
    for (const Ped& m : c.men) giveWeapon(m, 0x298D4E30u, true), fighterStyle(m), vh::invoke<void>(id::SET_PED_ACCURACY, m, 55);
    status(T3("SWAT is on its way", "Le SWAT arrive", "SWAT yolda"), 6000);
    if (crewArrive(c, coords(t), t, 75000, true, 22.f)) {
        const bool armed = !downed(t) && (vh::invoke<bool>(id::IS_PED_ARMED, t, 6) || vh::invoke<bool>(id::IS_PED_IN_COMBAT, t, me()));
        for (size_t i = 0; i < c.men.size(); ++i) {
            const Ped m = c.men[i];
            if (downed(m) || downed(t)) continue;
            if (armed) vh::invoke<void>(id::TASK_COMBAT_PED, m, t, 0u, 0, 0, 0);
            else if (i == 0) arrestJob(m, t, "SWAT");
            else vh::invoke<void>(id::TASK_GO_TO_ENTITY, m, t, 20000, 2.5f + 0.8f * float(i), 2.0f);
        }
        const uint64_t end = now() + 60000;
        while (now() < end && exists(t) && !downed(t) && !safe<bool>(id::IS_PED_CUFFED, t) && crewLead(c).valid()) WAIT(250);
        WAIT(4000);
    }
    crewLeave(c);
}
// commissariats : Vice City, Vice Beach, Vice-Dale, Hamlet, Kelly, Leonard, Lummox, Mariana
const Vector3 kStations[] = {{-672.f, -386.f}, {1314.f, 1184.f}, {-2661.f, -1763.f}, {-2761.f, -3272.f}, {-5306.f, -3856.f}, {-5999.f, 3079.f}, {-1348.f, 4285.f}, {-4335.f, 6947.f}};
void stationJob(Ped t) {
    Busy busy(g_copsBusy);
    Extra hold(t);
    Crew c;
    if (!crewSpawn(c, kPoliceCar.model, kPoliceCar.preset, {kOfficers[0], kOfficers[1]}, coords(t), 85.f)) return status(T3("The police aren't coming", "La police ne vient pas", "Polis gelmiyor"), 5000);
    status(T3("A patrol car is coming to pick them up", "Une patrouille vient le chercher", "Bir devriye onu almaya geliyor"), 6000);
    if (!c.car.valid() || !crewArrive(c, coords(t), t, 75000, false, 16.f) || !alive(t)) return crewLeave(c);
    const Ped cop = c.men.size() > 1 ? c.men[1] : c.men[0];
    crewWalk(cop, coords(t), 1.8f, 25000);
    vh::invoke<void>(id::TASK_TURN_PED_TO_FACE_ENTITY, cop, t, 1500, 0.f, 0.f, 0.f);
    WAIT(1200);
    int seat = 1;  // a l'arriere
    if (!vh::invoke<bool>(id::IS_VEHICLE_SEAT_FREE, c.car, seat)) seat = 2;
    stopTask(t);
    enterVehicle(t, c.car, seat, false);
    for (int i = 0; i < 150 && alive(t) && !inVehicle(t); ++i) WAIT(100);
    if (alive(t) && !inVehicle(t) && exists(c.car)) vh::invoke<void>(id::SET_PED_INTO_VEHICLE, t, c.car, seat);
    // les agents remontent, puis direction le poste le plus proche
    int s = -1;
    for (const Ped& m : c.men)
        if (!downed(m)) enterVehicle(m, c.car, s++, false);
    for (int i = 0; i < 150; ++i) {
        bool in = true;
        for (const Ped& m : c.men) in = in && (downed(m) || inVehicle(m));
        if (in) break;
        WAIT(100);
    }
    Vector3 to = kStations[0];
    float best = 1e12f;
    const Vector3 here = coords(c.car);
    for (const Vector3& p : kStations)
        if (const float d = flat(p, here); d < best) best = d, to = vec(p.x, p.y, here.z);
    const Ped lead = crewLead(c);
    if (lead.valid() && isDriverOf(lead, c.car)) driveTo(lead, c.car, to, false);
    status(T3("They're off to the station", "Il part au poste", "Karakola götürülüyor"), 5000);
    note(t, "you were arrested and taken to the police station");
    for (int i = 0; i < 1200 && exists(c.car) && flat(coords(c.car), coords(me())) < 180.f; ++i) WAIT(100);
    const Ped gone = t;
    hold.mine = false;
    if (exists(gone) && gone != me() && inVehicle(gone)) deletePed(gone);  // il est en cellule
    crewRelease(c);
}

// ---------------------------------------------------------------------------------------------------------------
// Secours
// ---------------------------------------------------------------------------------------------------------------
void healFull(const Ped& p) {
    if (!exists(p)) return;
    if (p != me()) {
        if (!alive(p)) safe<void>(id::RESURRECT_PED, p);
        else safe<void>(id::REVIVE_INJURED_PED, p);
        WAIT(0);
        stopTask(p);
    }
    vh::invoke<void>(id::SET_ENTITY_HEALTH, p, maxHp(p), Entity{}, FALSE, FALSE);
    safe<void>(id::CLEAR_PED_BLOOD_DAMAGE, p);
}
void reviveJob(Ped ped, Ped t) {
    if (!walkToEnt(ped, "revive", t, 1.5f, 20000, 2.2f)) return;
    face(ped, coords(t), 700);
    WAIT(600);
    if (!workFor(ped, "revive", 7500) || !exists(t)) return;
    healFull(t);
    WAIT(300);
    if (!alive(t)) return status(T3("It's too late for them", "C'est trop tard pour lui", "Onun için artık çok geç"), 5000);
    if (Npc* m = findNpc(t)) m->mode = Mode::Listening, remember(*m, nameOf(ped) + " saved your life"), saveMemory(*m);
    status(T3("They're back on their feet", "La personne est relevée", "Yeniden ayağa kalktı"), 5000);
}
void ambulanceJob() {
    Busy busy(g_ambulance);
    WAIT(4000);
    Crew c;
    Vector3 scene = coords(me());
    if (!crewSpawn(c, kAmbulance.model, kAmbulance.preset, {kMedics[0], kMedics[1]}, scene, 90.f)) return status(T3("No ambulance available", "Pas d'ambulance disponible", "Ambulans yok"), 5000);
    status(T3("An ambulance is on its way", "Une ambulance arrive", "Ambulans yolda"), 6000);
    std::vector<Ped> patients;
    auto look = [&] {
        for (const Ped& o : nearbyPeds(me()))
            if (patients.size() < 4 && exists(o) && downed(o) && vh::invoke<bool>(id::IS_PED_HUMAN, o) && dist(coords(o), coords(me())) < 45.f &&
                std::find(patients.begin(), patients.end(), o) == patients.end())
                patients.push_back(o);
    };
    look();
    if (!patients.empty()) scene = coords(patients.front());
    if (crewArrive(c, scene, Entity{}, 75000, true)) {
        look();
        int treated = 0;
        if (hp(me()) * 10 < maxHp(me()) * 7) patients.insert(patients.begin(), me());
        for (const Ped& t : patients) {
            const Ped medic = crewLead(c);
            if (!medic.valid() || !exists(t) || !crewWalk(medic, coords(t), 1.7f, 25000, 2.4f)) continue;
            for (const Ped& m : c.men)
                if (m != medic && !downed(m)) goTo(m, coords(t), 2.0f);
            face(medic, coords(t), 700);
            WAIT(600);
            playHere(medic, scenHash(kKneel));
            WAIT(6500);
            stopTask(medic);
            if (!exists(t)) continue;
            healFull(t);
            WAIT(300);
            treated += alive(t);
        }
        status(treated ? T3("The medics treated the injured", "Les secours ont soigné les blessés", "Sağlık ekibi yaralıları tedavi etti") : T3("Nobody left to treat", "Plus personne à soigner", "Tedavi edilecek kimse kalmadı"), 6000);
    }
    crewLeave(c);
}

bool burningAt(Vector3 at, float r) { return safe<int>(id::GET_NUMBER_OF_FIRES_IN_RANGE, at, r) > 0; }
// Le foyer le plus proche : le jeu ne dit que combien il y en a, on resserre le cercle autour.
bool nearestFire(Vector3 from, float r, Vector3* out) {
    if (!burningAt(from, r)) return false;
    Vector3 c = from;
    while (r > 4.f) {
        const float h = r * 0.5f;
        Vector3 best = c;
        float bd = 1e9f;
        for (int k = 0; k < 7; ++k) {  // sept cercles moitie moins grands couvrent le grand
            const float a = 1.0472f * float(k);
            const Vector3 t = k == 6 ? c : vec(c.x + r * 0.75f * std::cos(a), c.y + r * 0.75f * std::sin(a), c.z);
            if (const float d = flat(t, from); d < bd && burningAt(t, h)) bd = d, best = t;
        }
        if (bd > 1e8f) break;
        c = best, r = h;
    }
    *out = c;
    return true;
}
void wetFire(Vector3 at, float r) {
    safe<void>(id::STOP_FIRE_IN_RANGE, at, r);
    for (const Vehicle& v : nearbyVehicles(me()))
        if (exists(v) && flat(coords(v), at) < r + 3.f && safe<bool>(id::IS_ENTITY_ON_FIRE, v)) safe<void>(id::STOP_ENTITY_FIRE, v, FALSE, FALSE);
    for (const Ped& p : nearbyPeds(me()))
        if (exists(p) && flat(coords(p), at) < r + 2.f && safe<bool>(id::IS_ENTITY_ON_FIRE, p)) safe<void>(id::STOP_ENTITY_FIRE, p, FALSE, FALSE);
}
// Un porteur de lance (ped) eteint un foyer : vrai quand c'est fait.
bool douse(const Ped& ped, Vector3 at, const std::function<bool()>& go) {
    const Vector3 c = coords(ped);
    if (flat(c, at) > 6.5f) return false;
    stopTask(ped);
    face(ped, at, 900);
    WAIT(800);
    if (vh::invoke<bool>(id::IS_PED_MALE, ped)) playHere(ped, 0x15354050u);  // tuyau d'arrosage (hommes seulement)
    for (float r : {2.f, 4.f, 6.f}) {
        for (int i = 0; i < 30 && go(); ++i) WAIT(100);
        if (!go()) return false;
        wetFire(at, r);
    }
    stopTask(ped);
    return true;
}
void putOutJob(Ped ped) {
    const uint64_t end = now() + 100000;
    Vector3 at;
    int done = 0;
    while (now() < end && onJob(ped, "put_out_fire") && nearestFire(coords(ped), 40.f, &at)) {
        if (!walkTo(ped, "put_out_fire", at, 5.5f, 14000, 2.0f) && flat(coords(ped), at) > 9.f) break;
        if (douse(ped, at, [&] { return onJob(ped, "put_out_fire"); })) ++done;
        else break;
    }
    if (done) status(T3("The fire is out", "Le feu est éteint", "Yangın söndü"), 5000);
}
void firemenJob() {
    Busy busy(g_firemen);
    WAIT(4000);
    Vector3 at;
    if (!nearestFire(coords(me()), 40.f, &at)) return status(T3("The fire is already out", "Le feu est déjà éteint", "Yangın zaten sönmüş"), 5000);
    Crew c;
    if (!crewSpawn(c, kFireTruck.model, kFireTruck.preset, {kFiremen[0], kFiremen[1]}, at, 95.f)) return status(T3("No fire truck available", "Pas de pompiers disponibles", "İtfaiye yok"), 5000);
    status(T3("The firefighters are on their way", "Les pompiers arrivent", "İtfaiye yolda"), 6000);
    if (crewArrive(c, at, Entity{}, 80000, true, 20.f)) {
        const uint64_t end = now() + 100000;
        Vector3 f;
        const Ped lead = crewLead(c);
        while (now() < end && lead.valid() && !downed(lead) && nearestFire(coords(lead), 45.f, &f)) {
            crewWalk(lead, f, 5.5f, 15000, 2.4f);
            if (!douse(lead, f, [&] { return !downed(lead); })) wetFire(f, 6.f);  // trop loin a pied : la lance porte jusque-la
        }
        wetFire(at, 30.f);
        status(T3("The fire is out", "Le feu est éteint", "Yangın söndü"), 5000);
    }
    crewLeave(c);
}

// Depanneuse : le camion se met devant la voiture, l'accroche et l'emmene.
void towJob(Vehicle v) {
    Busy busy(g_tow);
    WAIT(3000);
    if (!exists(v)) return;
    vh::invoke<void>(id::SET_ENTITY_AS_MISSION_ENTITY, v, TRUE, TRUE);
    Crew c;
    const Vector3 scene = coords(v);
    if (!crewSpawn(c, kTowTruck.model, kTowTruck.preset, {kTowDriver}, scene, 90.f) || !c.car.valid()) {
        crewRelease(c), releaseEntity(v);
        return status(T3("No tow truck available", "Pas de dépanneuse disponible", "Çekici yok"), 5000);
    }
    status(T3("A tow truck is on its way", "Une dépanneuse arrive", "Çekici yolda"), 6000);
    const Vehicle truck = c.car;
    if (!crewArrive(c, scene, Entity{}, 80000, false, 16.f) || !exists(v) || !exists(truck)) return crewLeave(c), releaseEntity(v);
    // a sa place : devant la voiture, dans le meme sens (sur la meme route, a sa hauteur)
    const Vector3 place = frontOf(v, 8.5f);
    safe<void>(id::SET_ENTITY_COORDS_NO_OFFSET, truck, vec(place.x, place.y, std::max(coords(truck).z, place.z) + 0.3f), FALSE, FALSE, FALSE, 0.f);
    vh::invoke<void>(id::SET_ENTITY_HEADING, truck, vh::invoke<float>(id::GET_ENTITY_HEADING, v));
    safe<bool>(id::SET_VEHICLE_ON_GROUND_PROPERLY, truck, FALSE, 0, FALSE);
    const Ped drv = crewLead(c);
    if (drv.valid()) {
        crewWalk(drv, frontOf(v, 2.6f), 1.8f, 15000, 1.4f);
        face(drv, coords(v), 700);
        WAIT(600);
        playHere(drv, scenHash(kKneel));
        WAIT(4500);
        stopTask(drv);
    }
    for (int i = 0; i < 100 && exists(v) && seatPed(v, -1).valid(); ++i) WAIT(200);  // il attend que tu descendes
    if (!exists(v) || !exists(truck) || seatPed(v, -1).valid()) return crewLeave(c), releaseEntity(v);
    safe<void>(id::SET_VEHICLE_DISABLE_TOWING, v, FALSE);
    safe<void>(id::SET_VEHICLE_TOW_TRUCK_ARM_POSITION, truck, 0.f);
    const float dz = std::clamp(coords(v).z - coords(truck).z, -1.f, 1.f);
    // le crochet du jeu n'est appele que sur un camion que le jeu reconnait comme depanneuse (l'autre appel ne verifie rien)
    if (safe<bool>(id::VEHICLE_IS_TOW_TRUCK, truck)) safe<void>(id::ATTACH_VEHICLE_TO_CARGOBOB, truck, v, 0, vec(0, 0, 0));
    else safe<void>(id::ATTACH_ENTITY_TO_TOW_TRUCK, truck, v, TRUE, 0, 0);
    WAIT(1000);
    bool fixed = false;
    if (!(safe<Entity>(id::GET_ENTITY_ATTACHED_TO_TOW_TRUCK, truck) == v)) {  // pas accroche : fixe derriere le camion
        safe<void>(id::ATTACH_ENTITY_TO_ENTITY, v, truck, 0, vec(0.f, -8.6f, dz + 0.15f), vec(0.06f, 0.f, 0.f), FALSE, FALSE, FALSE, FALSE, 2);
        fixed = true;
    }
    logf("depanneuse : voiture %s", fixed ? "fixee derriere" : "au crochet");
    status(T3("The car is being towed away", "La voiture part à la fourrière", "Araba çekiliyor"), 6000);
    if (drv.valid() && !downed(drv)) {
        enterVehicle(drv, truck, -1, false);
        for (int i = 0; i < 200 && !isDriverOf(drv, truck) && !downed(drv); ++i) WAIT(100);
        if (isDriverOf(drv, truck)) vh::invoke<void>(id::TASK_VEHICLE_DRIVE_WANDER, drv, truck, 11.f, uint32_t(kCalmStyle), FALSE);
    }
    for (int i = 0; i < 1500 && exists(truck) && exists(v) && flat(coords(truck), coords(me())) < 170.f; ++i) WAIT(100);
    // loin des yeux : la voiture est retiree avant le camion (un camion efface avec une voiture au crochet plante le jeu)
    if (exists(v)) {
        safe<void>(id::DETACH_ENTITY, v, FALSE, FALSE);
        WAIT(300);
        if (flat(coords(v), coords(me())) > 120.f) {
            alignas(16) Entity ref = v;
            safe<void>(id::DELETE_VEHICLE, reinterpret_cast<uint64_t>(&ref));
        } else releaseEntity(v);
    }
    WAIT(500);
    crewRelease(c);
}

// ---------------------------------------------------------------------------------------------------------------
bool lawAct(Npc& n, const Act& r) {
    const std::string& a = r.name;
    const Ped ped = n.ped, p = me();
    const Scene& s = sceneOf(n);
    auto cuffedOne = [&] {
        const Ped t = nearTarget(r.tgt);
        return t.valid() && safe<bool>(id::IS_PED_CUFFED, t) ? t : s.cuffed.empty() ? Ped{} : s.cuffed.front();
    };
    auto suspect = [&]() -> Ped {  // sans cible designee : le conducteur qu'il vient d'arreter, sinon le joueur
        const Ped t = nearTarget(r.tgt);
        if (t.valid() && exists(t) && t != ped) return t;
        if (g_stopped.valid() && exists(g_stopped) && !(s.pveh == g_stopped) && dist(coords(g_stopped), s.pos) < 12.f)
            if (const Ped d = seatPed(g_stopped, -1); d.valid() && alive(d)) return d;
        return p;
    };
    const char* nobodyHeld = T3("nobody under arrest here", "personne n'est arrêté ici", "burada tutuklu kimse yok");
    if (a == "pull_over") {
        Vehicle v = r.car >= 1 ? pickCar(n, r, false) : Vehicle{};
        auto driven = [&](const Vehicle& x) {
            const Ped d = seatPed(x, -1);
            return exists(x) && d.valid() && exists(d) && d != p && !protectedPed(d) && !companion(d) && !isRail(x) && !isCop(groupOf(d));
        };
        if (v.valid() && !driven(v)) v = Vehicle{};
        for (const Vehicle& x : s.cars)
            if (!v.valid() && driven(x)) v = x;
        if (!v.valid()) return refuse(n, T3("no driver to stop here", "pas de conducteur à arrêter ici", "burada durdurulacak sürücü yok"));
        runJob(n, "pull_over", 160000, [v](Ped ped) { pullOverJob(ped, v); });
        return true;
    }
    if (a == "ticket") {
        const int fine = std::clamp(r.n, 0, 5000);
        const bool driver = g_stopped.valid() && exists(g_stopped) && dist(coords(g_stopped), s.pos) < 12.f && r.tgt < 1 && !(s.pveh == g_stopped);
        const Ped t = r.tgt >= 1 ? nearTarget(r.tgt) : Ped{};
        const bool other = t.valid() && t != p;  // l'amende est pour quelqu'un d'autre que le joueur
        runJob(n, "ticket", 20000, [fine, driver, other](Ped ped) {
            if (!workFor(ped, "ticket", 4500, "stand_write_notebook", "stand_write_notebook")) return;
            if (!fine) return status(T3("Just a warning this time", "Juste un avertissement cette fois", "Bu seferlik sadece uyarı"), 5000);
            if (driver) return status(fmt(T3("$%d ticket for the driver", "Amende de %d $ pour le conducteur", "Sürücüye %d $ ceza"), fine), 5000);
            if (other) return status(fmt(T3("$%d ticket for them", "Amende de %d $ pour cette personne", "Bu kişiye %d $ ceza"), fine), 5000);
            if (Npc* m = findNpc(ped)) chargePlayer(*m, fine);
        });
        return true;
    }
    if (a == "take_to_station") {
        const Ped t = cuffedOne();
        if (!t.valid()) return refuse(n, nobodyHeld);
        if (g_copsBusy) return alreadyComing();
        longJob([t] { stationJob(t); });
        return true;
    }
    if (a == "roadblock") {
        longJob([ped] { roadblockJob(ped); });
        return true;
    }
    if (a == "close_street") {
        runJob(n, "close_street", 330000, [](Ped ped) { closeStreetJob(ped); });
        return true;
    }
    if (a == "police_heli") {
        if (g_policeHeli) return alreadyComing();
        Ped t = nearTarget(r.tgt);
        if (!t.valid() || !exists(t)) t = p;
        const Entity on = inVehicle(t) ? Entity(vehicleOf(t)) : Entity(t);
        longJob([on] { heliJob(on); });
        return true;
    }
    if (a == "swat") {
        if (g_swat) return alreadyComing();
        const Ped t = r.tgt >= 1 ? nearTarget(r.tgt) : p;
        if (!t.valid() || !exists(t)) return nobody(n);
        if (t == p) {  // contre le joueur : les vrais avis de recherche du jeu
            vh::invoke<void>(id::VI_RAISE_PLAYER_WANTED_LEVEL, p, 3);
            return true;
        }
        longJob([t] { swatJob(t); });
        return true;
    }
    if (a == "siren") {
        const bool on = !safe<bool>(id::IS_VEHICLE_SIREN_ON, s.veh);
        sirenOn(s.veh, on, true);
        return true;
    }
    if (a == "testify") {
        Ped cop;
        for (const Ped& c : s.cops)
            if (!cop.valid() && !inVehicle(c) && dist(coords(c), s.pos) < 60.f) cop = c;
        runJob(n, "testify", 45000, [cop](Ped ped) {
            if (cop.valid() && exists(cop)) {
                walkToEnt(ped, "testify", cop, 2.0f, 25000, 2.0f);
                face(ped, coords(cop), 1200);
                WAIT(3000);
            } else if (!workFor(ped, "testify", 6000, kPhone, kPhone)) return;
            if (!onJob(ped, "testify")) return;
            safe<void>(id::CANCEL_ALL_POLICE_REPORTS);
            const int stars = vh::invoke<int>(id::GET_PLAYER_WANTED_LEVEL, me());
            const bool ok = stars <= 2 || irand(0, 99) < 45;  // apres un massacre, on ne le croit pas toujours
            if (stars > 0 && ok) vh::invoke<void>(id::CLEAR_PLAYER_WANTED_LEVEL, me());
            status(ok ? T3("The testimony cleared you", "Le témoignage t'a innocenté", "Tanıklık seni akladı") : T3("The police don't believe the testimony", "La police ne croit pas le témoignage", "Polis tanıklığa inanmıyor"), 6000);
        });
        return true;
    }
    if (a == "check_papers" || a == "breathalyzer" || a == "search_person") {
        const Ped t = suspect();
        if (dist(coords(t), s.pos) > 40.f) return nobody(n);
        const char* act = a == "check_papers" ? "check_papers" : a == "breathalyzer" ? "breathalyzer" : "search_person";
        const auto job = a == "check_papers" ? papersJob : a == "breathalyzer" ? breathJob : friskJob;
        runJob(n, act, 45000, [t, job](Ped ped) { job(ped, t); });
        return true;
    }
    if (a == "search_car") {
        const Vehicle v = pickCar(n, r, true);
        if (!v.valid()) return refuse(n, T3("no vehicle nearby", "aucun véhicule à côté", "yakında araç yok"));
        runJob(n, "search_car", 45000, [v](Ped ped) { searchCarJob(ped, v); });
        return true;
    }
    if (a == "uncuff") {
        const Ped t = cuffedOne();
        if (!t.valid()) return refuse(n, nobodyHeld);
        runJob(n, "uncuff", 35000, [t](Ped ped) {
            if (!walkToEnt(ped, "uncuff", t, 1.4f, 20000)) return;
            face(ped, coords(t), 800);
            WAIT(1200);
            if (!exists(t)) return;
            safe<void>(id::UNCUFF_PED, t);
            vh::invoke<void>(id::SET_PED_CONFIG_FLAG, t, 237, FALSE);
            vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, t, FALSE);
            letWalk(t);
            note(t, "the police let you go");
        });
        return true;
    }
    // --- secours
    if (a == "call_ambulance") {
        if (g_ambulance) return alreadyComing();
        longJob([] { ambulanceJob(); });
        return true;
    }
    if (a == "revive") {
        Ped t = nearTarget(r.tgt);
        if (!t.valid() || !downed(t)) t = s.hurt.empty() ? Ped{} : s.hurt.front();
        if (!t.valid()) return refuse(n, T3("nobody is down", "personne n'est à terre", "yerde kimse yok"));
        runJob(n, "revive", 45000, [t](Ped ped) { reviveJob(ped, t); });
        return true;
    }
    if (a == "call_firefighters") {
        if (g_firemen) return alreadyComing();
        longJob([] { firemenJob(); });
        return true;
    }
    if (a == "put_out_fire") {
        runJob(n, "put_out_fire", 110000, [](Ped ped) { putOutJob(ped); });
        return true;
    }
    if (a == "tow_truck") {
        if (g_tow) return alreadyComing();
        Vehicle v = r.car >= 1 ? pickCar(n, r, false) : Vehicle{};
        const Vehicle mine = playersCar();
        for (const Vehicle& x : s.cars)
            if (!v.valid() && x != mine && emptyCar(x) && vehKind(x) == Vk::Car && dist(coords(x), s.pos) < 40.f) v = x;
        if (!v.valid() || !emptyCar(v)) return refuse(n, T3("no parked car nearby", "pas de voiture garée à côté", "yakında park etmiş araba yok"));
        longJob([v] { towJob(v); });
        return true;
    }
    return false;
}
