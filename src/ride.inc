// Monter a cote d'un PNJ qui conduit pour toi. Sans ca, la touche "monter" lance le vol de la voiture : le jeu ne sait pas
// que ce conducteur t'attend. Pres d'une voiture dont le conducteur est avec toi, la touche est lue puis coupee pour le jeu,
// et le joueur monte lui-meme a une place passager. Methode de mod-crime-syndicate (viper-mods), que son auteur dit
// verifiee en jeu ; le code est le notre. Un simple passant au volant se vole toujours, et viser le conducteur avec une
// arme rend aussi la touche au jeu. Appele a chaque image par inputFiber.

constexpr int kFlagNoJack = 3;           // le conducteur ne peut pas etre ejecte
constexpr int kFlagNoAutoShuffle = 80;   // le passager ne glisse pas tout seul au volant
constexpr int kFlagNoShuffle = 757;

enum class RideKind { None, Passenger, Yours };  // Yours : il t'amene la voiture, il te laisse le volant

struct Ride {
    Vehicle nearCar;            // voiture amie a cote : la touche y est coupee pour le jeu
    Ped nearDriver;
    Vehicle car;                // voiture ou le joueur est en train de monter (vide : aucune)
    Ped driver;
    int seat = 0;
    uint64_t since = 0, idleAt = 0, hintAt = 0, outAt = 0;
    int tries = 0;
    Vehicle lastCar;            // derniere voiture amie vue de pres, et son conducteur : s'il se fait ejecter, on le remet
    Ped lastDriver;
    uint64_t lastAt = 0, jackAt = 0;
    int fixes = 0;
    bool down = false, locked = false;
} g_ride;

// Le joueur lui a parle il y a moins d'une minute (une remarque lancee tout seul par un passant ne compte pas).
bool justTalked(const Npc& n) {
    if (!n.lastTalk || now() - n.lastTalk > 60000 || n.trust <= -3) return false;
    for (const Turn& h : n.hist)
        if (!h.heard.empty() && h.heard[0] != '[') return true;
    return false;
}

// Ce conducteur est-il avec le joueur ? (il l'emmene, vient le chercher, l'attend, le suit)
RideKind rideKind(const Npc& n, const Ped& p) {
    if (n.nemesis || n.mode == Mode::Gone || n.leaving || (n.foe.valid() && n.foe == p)) return RideKind::None;
    using C_ = Npc::Chain;
    switch (n.chain) {
    case C_::Carjack:
    case C_::RobPlayer:
    case C_::Hide: return RideKind::None;
    case C_::StealCar: return n.chainAct == "steal_car" && n.queue.empty() ? RideKind::Yours : RideKind::Passenger;
    case C_::Chauffeur:
    case C_::PickUp:
    case C_::Drive: return RideKind::Passenger;
    case C_::Wait:
        if (n.chainAct == "bring_my_car") return RideKind::Yours;
        if (n.chainAct == "fly" || n.chainAct == "drive_boat") return RideKind::Passenger;
        if (n.chainAct == "ride") return RideKind::None;  // il attend un autre passager
        break;
    default: break;
    }
    if (n.stayInCar || n.carFollow || n.mode == Mode::Following || n.mode == Mode::Bodyguard) return RideKind::Passenger;
    // il discute avec le joueur, assis au volant : la touche fait monter a cote de lui, jamais voler sa voiture
    return justTalked(n) ? RideKind::Passenger : RideKind::None;
}

// Place libre dans l'habitacle, la plus proche du conducteur d'abord. Le jeu compte aussi comme places les marchepieds, la
// benne et le toit : une voiture a 4 portes (6 avec le capot et le coffre) a 3 vraies places passager, les autres une.
int cabinSeat(const Vehicle& v) {
    const int maxP = vh::invoke<int>(id::GET_VEHICLE_MAX_NUMBER_OF_PASSENGERS, v);
    if (maxP < 1 || maxP > 32) return -2;
    const uint64_t model = vh::invoke<uint64_t>(id::GET_ENTITY_MODEL, v);
    const int doors = safe<int>(id::GET_NUMBER_OF_VEHICLE_DOORS, v);
    const bool all = safe<bool>(id::IS_THIS_MODEL_A_BOAT, model) || flying(v);
    const int cabin = all ? maxP : doors >= 6 ? 3 : 1;
    for (int s = 0; s < std::min(maxP, cabin); ++s)
        if (vh::invoke<bool>(id::IS_VEHICLE_SEAT_FREE, v, s)) return s;
    // helico, avion, moto... : toute place que le jeu dit libre, si aucune portiere ne permet d'en juger
    if (doors <= 2)
        for (int s = 0; s < maxP; ++s)
            if (vh::invoke<bool>(id::IS_VEHICLE_SEAT_FREE, v, s)) return s;
    return -2;
}

void setRideLock(const Ped& p, bool on) {
    if (g_ride.locked == on) return;
    g_ride.locked = on;
    vh::invoke<void>(id::SET_PED_CONFIG_FLAG, p, kFlagNoAutoShuffle, BOOL(on));
    vh::invoke<void>(id::SET_PED_CONFIG_FLAG, p, kFlagNoShuffle, BOOL(on));
}

void protectDriver(const Ped& d, const Vehicle& v, bool on) {
    if (exists(d)) vh::invoke<void>(id::SET_PED_CONFIG_FLAG, d, kFlagNoJack, BOOL(on));
    // le volant lui est reserve : le jeu ne doit proposer au joueur que les autres places
    if (exists(v)) safe<void>(id::SET_VEHICLE_EXCLUSIVE_DRIVER, v, on ? Entity(d) : Entity{}, 0);
}

std::string rideKeyName() { return g_lastPad ? padName(0x8000) : std::string("F"); }

// La touche "monter" : la commande du jeu (elle suit les reglages du joueur), ou F et Y / Triangle lus directement : une fois
// coupee pour le jeu, la commande peut ne plus se lire. Vrai seulement a l'appui.
bool rideKeyPressed() {
    static const uint32_t enter = joaat("INPUT_ENTER");
    const bool ctl = safe<bool>(id::IS_CONTROL_PRESSED, 0, enter) || safe<bool>(id::IS_CONTROL_JUST_PRESSED, 0, enter);
    bool held = ctl;
    if (!held) {
        DWORD pid = 0;
        GetWindowThreadProcessId(GetForegroundWindow(), &pid);
        held = (readPad() & 0x8000) != 0 || (pid == GetCurrentProcessId() && (GetAsyncKeyState('F') & 0x8000) != 0);
    }
    const bool edge = held && !g_ride.down;
    g_ride.down = held;
    return edge;
}

void blockEnter() {
    static const uint32_t enter = joaat("INPUT_ENTER"), leave = joaat("INPUT_VEH_EXIT");
    vh::invoke<void>(id::DISABLE_CONTROL_ACTION, 0, enter, TRUE);
    vh::invoke<void>(id::DISABLE_CONTROL_ACTION, 0, leave, FALSE);
}

// Le conducteur s'arrete et attend que tu sois assis ; sa route repart ensuite (l'etape de son trajet est remise au depart).
void holdForBoarding(Npc& n, const Vehicle& v) {
    if (!flying(v)) vh::invoke<void>(id::TASK_VEHICLE_TEMP_ACTION, n.ped, v, 1, 12000);
    if (n.chain == Npc::Chain::Chauffeur) n.step = std::min(n.step, 1);
    else if (n.chain == Npc::Chain::Drive) n.step = 0;
    n.posted = std::max(n.posted, now() + 600000), n.lastTalk = now();  // il ne s'en va pas pendant ce temps
    n.stayInCar = true;
}

void startBoarding(Npc& n, const Vehicle& v) {
    const Ped p = me();
    const int seat = cabinSeat(v);
    if (seat < 0) return status(T3("No free seat in that car", "Plus de place dans cette voiture", "Bu arabada bo\xC5\x9F yer yok"), 4000);
    g_ride.car = v, g_ride.driver = n.ped, g_ride.seat = seat, g_ride.since = now(), g_ride.idleAt = 0, g_ride.tries = 1, g_ride.fixes = 0;
    protectDriver(n.ped, v, true);
    g_ride.nearDriver = n.ped, g_ride.nearCar = v;  // la protection est levee une fois le joueur a bord
    vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, n.ped, TRUE);  // il ne prend pas peur en te voyant monter
    holdForBoarding(n, v);
    vh::invoke<void>(id::SET_VEHICLE_DOORS_LOCKED, v, 1);
    safe<void>(id::BRING_VEHICLE_TO_HALT, v, 1.5f, 1, FALSE, FALSE);
    setRideLock(p, true);
    vh::invoke<void>(id::CLEAR_PED_TASKS, p, FALSE, FALSE);
    vh::invoke<void>(id::TASK_ENTER_VEHICLE, p, v, 12000, seat, 2.0f, 1);
    logf("passager : le joueur monte avec %s, place %d (%.1f m)", n.name.c_str(), seat, dist(coords(p), coords(v)));
}

void endBoarding(const char* why, bool aboard) {
    logf("passager : %s", why);
    g_ride.since = 0;
    if (!aboard) setRideLock(me(), false);
}

// La montee en cours : le jeu joue l'animation. S'il part du mauvais cote, on corrige ; s'il n'y arrive pas, on l'assoit.
void boardingTick(const Ped& p, uint64_t t) {
    const Vehicle v = g_ride.car;
    if (!exists(v) || !alive(p)) return endBoarding("annule (voiture disparue)", false);
    const bool drives = isDriverOf(p, v);
    if (drives) {  // le jeu l'a mis au volant malgre tout : chacun reprend sa place
        const Ped d = g_ride.driver;
        vh::invoke<void>(id::CLEAR_PED_TASKS, p, FALSE, FALSE);
        vh::invoke<void>(id::SET_PED_INTO_VEHICLE, p, v, g_ride.seat);
        if (alive(d)) vh::invoke<void>(id::SET_PED_INTO_VEHICLE, d, v, -1);
        return endBoarding("le jeu l'avait mis au volant, places remises", true);
    }
    if (vh::invoke<bool>(id::IS_PED_IN_VEHICLE, p, v, FALSE, FALSE, FALSE)) {
        endBoarding("a bord", true);
        if (Npc* n = findNpc(g_ride.driver)) {
            n->lastTalk = t;
            if (n->chain == Npc::Chain::None)  // il t'attendait sans savoir ou aller
                status(fmt(T3("Tell %s where to go (a district, or your map waypoint)", "Dis \xC3\xA0 %s o\xC3\xB9 aller (un quartier, ou ton point GPS)",
                              "%s: nereye gidece\xC4\x9Fini s\xC3\xB6yle (bir semt ya da GPS noktan)"), n->name.c_str()), 7000);
        }
        return;
    }
    // le jeu l'a sorti de sa voiture (vol deja lance) : il reprend le volant, le joueur s'assoit a cote
    if (alive(g_ride.driver) && !isDriverOf(g_ride.driver, v) && g_ride.jackAt && t - g_ride.jackAt < 9000 && g_ride.fixes < 3) {
        ++g_ride.fixes;
        vh::invoke<void>(id::CLEAR_PED_TASKS, p, FALSE, FALSE);
        vh::invoke<void>(id::CLEAR_PED_TASKS, g_ride.driver, FALSE, FALSE);
        vh::invoke<void>(id::SET_PED_INTO_VEHICLE, g_ride.driver, v, -1);
        vh::invoke<void>(id::SET_PED_INTO_VEHICLE, p, v, g_ride.seat);
        return logf("passager : conducteur ejecte par le jeu, places remises");
    }
    if (!alive(g_ride.driver) || !isDriverOf(g_ride.driver, v)) return endBoarding("annule (plus de conducteur)", false);
    const float d = dist(coords(p), coords(v));
    if (d > 16.f) return endBoarding("annule (trop loin)", false);
    const bool entering = safe<bool>(id::IS_PED_GETTING_INTO_A_VEHICLE, p);
    if (entering && safe<int>(id::GET_SEAT_PED_IS_TRYING_TO_ENTER, p) == -1 && g_ride.tries < 4) {
        ++g_ride.tries, g_ride.idleAt = 0;
        vh::invoke<void>(id::CLEAR_PED_TASKS, p, FALSE, FALSE);
        vh::invoke<void>(id::TASK_ENTER_VEHICLE, p, v, 12000, g_ride.seat, 2.0f, 1);
        return logf("passager : le jeu visait le volant, corrige");
    }
    const bool still = !entering && vh::invoke<bool>(id::IS_PED_STILL, p);
    if (!still) g_ride.idleAt = 0;
    else if (!g_ride.idleAt) g_ride.idleAt = t;
    const uint64_t age = t - g_ride.since;
    // immobile sans monter depuis 1,2 s, ou 9 s en tout : la portiere est bloquee, on l'assoit
    if ((age > 2500 && g_ride.idleAt && t - g_ride.idleAt > 1200) || age > 9000) {
        if (d > 7.f) return endBoarding("annule (n'a pas rejoint la voiture)", false);
        vh::invoke<void>(id::SET_PED_INTO_VEHICLE, p, v, g_ride.seat);
        logf("passager : assis d'office");
        if (age > 11000) return endBoarding("abandon", false);
    }
}

// Voiture amie la plus proche du joueur, s'il est a pied a cote. `kind` : passager, ou il te laisse le volant.
Npc* friendlyRide(const Ped& p, Vector3 pc, Vehicle* car, RideKind* kind) {
    Npc* best = nullptr;
    float bd = 1e9f;
    for (Npc& n : g_npcs) {
        const RideKind k = rideKind(n, p);
        if (k == RideKind::None || !alive(n.ped) || !inVehicle(n.ped)) continue;
        const Vehicle v = vehicleOf(n.ped);
        if (!isDriverOf(n.ped, v)) continue;
        const float d = dist(pc, coords(v));
        if (d > 11.f || d >= bd || vh::invoke<float>(id::GET_ENTITY_SPEED, v) > 7.f) continue;
        bd = d, best = &n, *car = v, *kind = k;
    }
    if (!best) return nullptr;
    // une autre voiture nettement plus pres : c'est elle que le joueur veut (la sienne, garee a cote)
    for (const Vehicle& o : nearbyVehicles(p))
        if (o != *car && exists(o) && dist(pc, coords(o)) + 2.5f < bd) return nullptr;
    return best;
}

// Dernier filet : le jeu est en train de voler la voiture d'un conducteur ami, ou vient de le faire (touche passee entre deux
// images, voiture visee d'un peu loin). Vrai si la montee a ete reprise en main.
bool undoJack(const Ped& p, uint64_t t) {
    if (!g_ride.lastAt || t - g_ride.lastAt > 8000 || !exists(g_ride.lastCar) || !alive(g_ride.lastDriver) || !alive(p)) return false;
    const Vehicle v = g_ride.lastCar;
    const Ped d = g_ride.lastDriver;
    Npc* n = findNpc(d);
    if (!n || (n->foe.valid() && n->foe == p)) return false;
    if (vh::invoke<bool>(id::IS_PLAYER_FREE_AIMING_AT_ENTITY, vh::invoke<int>(id::GET_PLAYER_INDEX), d)) return g_ride.lastAt = 0, false;  // un braquage
    const Vehicle into = vh::invoke<Entity>(id::GET_VEHICLE_PED_IS_ENTERING, p, FALSE);
    const bool his = into == v || isDriverOf(p, v) || (!into.valid() && dist(coords(p), coords(v)) < 5.f);
    if (his && (safe<bool>(id::IS_PED_JACKING, p) || safe<bool>(id::IS_PED_BEING_JACKED, d))) g_ride.jackAt = t;
    if (!g_ride.jackAt || t - g_ride.jackAt > 6000) return false;
    logf("passager : le jeu volait la voiture de %s, annule", n->name.c_str());
    const uint64_t jacked = g_ride.jackAt;
    g_ride.lastAt = 0;
    startBoarding(*n, v);
    g_ride.jackAt = g_ride.since ? jacked : 0;
    return g_ride.since != 0;
}

void rideTick() {
    const Ped p = me();
    if (!exists(p)) return;
    const uint64_t t = now();
    if (g_ride.since) return boardingTick(p, t);
    if (C.enabled && !g_paused && undoJack(p, t)) return;
    const bool in = inVehicle(p);
    if (in) g_ride.outAt = t;
    else if (g_ride.locked && t - g_ride.outAt > 1500) setRideLock(p, false);
    // le conducteur est parti ou le joueur a pris le volant : plus rien a bloquer
    if (in && g_ride.locked && !seatPed(vehicleOf(p), -1).valid()) setRideLock(p, false);

    Vehicle car;
    RideKind kind = RideKind::None;
    Npc* n = nullptr;
    if (C.enabled && !in && !g_paused && !g_typing && !g_menuOpen && alive(p)) n = friendlyRide(p, coords(p), &car, &kind);
    if (n && vh::invoke<bool>(id::IS_PLAYER_FREE_AIMING_AT_ENTITY, vh::invoke<int>(id::GET_PLAYER_INDEX), n->ped)) n = nullptr;  // un braquage
    if (!n) {
        if (g_ride.nearDriver.valid()) {
            protectDriver(g_ride.nearDriver, g_ride.nearCar, false);
            g_ride.nearDriver = Entity{}, g_ride.nearCar = Entity{};
            g_ride.down = true;  // la touche encore tenue ne compte pas comme un nouvel appui
        }
        return;
    }
    if (g_ride.nearDriver != n->ped || g_ride.nearCar != car) {
        if (g_ride.nearDriver.valid()) protectDriver(g_ride.nearDriver, g_ride.nearCar, false);
        g_ride.nearDriver = n->ped, g_ride.nearCar = car, g_ride.hintAt = 0;
        protectDriver(n->ped, car, true);
    }
    if (kind == RideKind::Passenger) g_ride.lastCar = car, g_ride.lastDriver = n->ped, g_ride.lastAt = t;
    if (t - g_ride.outAt <= 1200) {  // il vient de descendre : ce meme appui ne le fait pas remonter, ni voler la voiture
        g_ride.down = true;
        return blockEnter();
    }
    const bool pressed = rideKeyPressed();
    blockEnter();
    if (!g_ride.hintAt || t - g_ride.hintAt > 12000) {
        g_ride.hintAt = t;
        if (kind == RideKind::Passenger)
            status(fmt(T3("%s: get in next to %s", "%s : monte \xC3\xA0 c\xC3\xB4t\xC3\xA9 de %s", "%s: %s yan\xC4\xB1na bin"), rideKeyName().c_str(), n->name.c_str()), 4500);
    }
    // filet : le jeu a quand meme lance un vol de cette voiture
    const bool jacking = vh::invoke<Entity>(id::GET_VEHICLE_PED_IS_ENTERING, p, FALSE) == car && safe<int>(id::GET_SEAT_PED_IS_TRYING_TO_ENTER, p) == -1;
    if (!pressed && !jacking) return;
    if (jacking) logf("passager : vol de voiture intercepte");
    if (kind == RideKind::Passenger) return startBoarding(*n, car);
    // il t'amenait la voiture : il descend tout de suite, tu montes au volant ensuite
    if (jacking) vh::invoke<void>(id::CLEAR_PED_TASKS, p, FALSE, FALSE);
    vh::invoke<void>(id::TASK_LEAVE_ANY_VEHICLE, n->ped, 0, 0);
    if (n->chain == Npc::Chain::StealCar) n->step = 3, n->chainNext = t + 2500;
    status(fmt(T3("%s hands you the wheel", "%s te laisse le volant", "%s direksiyonu sana b\xC4\xB1rak\xC4\xB1yor"), n->name.c_str()), 4000);
}
