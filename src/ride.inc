// Monter a cote d'un PNJ qui conduit pour toi. Sans ca, la touche "monter" lance le vol de la voiture : le jeu ne sait pas
// que ce conducteur t'attend. Pres d'une voiture dont le conducteur est avec toi, la touche est lue puis coupee pour le jeu,
// et le joueur monte lui-meme a une place passager. Methode de mod-crime-syndicate (viper-mods), que son auteur dit
// verifiee en jeu ; le code est le notre. Un simple passant au volant se vole toujours, et viser le conducteur avec une
// arme rend aussi la touche au jeu. Appele a chaque image par inputFiber.

constexpr int kFlagNoJack = 3;           // le conducteur ne peut pas etre ejecte
constexpr int kFlagNoAutoShuffle = 80;   // le passager ne glisse pas tout seul au volant
constexpr int kFlagNoShuffle = 757;

// Quand Jason ou Lucia accompagne le joueur, les scripts du jeu font tous la meme chose (script 9794376e, fonction 0x1b95) : le
// partenaire entre dans le groupe du joueur, trois etiquettes sur lui, une sur le joueur. Le PNJ recoit les memes des qu'il accepte
// d'emmener le joueur, avant de monter en voiture, et les garde jusqu'a la fin du trajet : pour le jeu c'est un partenaire, pas un conducteur a voler. Le reste vient de la liste des etiquettes de GTA VI (VISE).
constexpr int kMateFlags[] = {121, 98, 222,   // partenaire
                              215, 32, 140};  // reste dans la voiture si on le vole, ne reagit pas, ne se defend pas
constexpr int kMyFlags[] = {120, 51};         // joueur accompagne ; ne glisse pas tout seul au volant

struct Mate {
    Ped ped, player;
    bool was[6] = {}, mine[2] = {}, joined = false;  // l'etat d'avant, remis a la fin
    uint64_t heldAt = 0, walkAt = 0;
    int stage = -1;     // etape du trajet au dernier ordre d'attendre
    bool trip = false;  // il a accepte un trajet, qui n'est pas fini
} g_mate;

void mateEnd() {
    if (!g_mate.ped.valid()) return;
    if (exists(g_mate.ped)) {
        for (int i = 0; i < 6; ++i) vh::invoke<void>(id::SET_PED_CONFIG_FLAG, g_mate.ped, kMateFlags[i], BOOL(g_mate.was[i]));
        if (g_mate.joined) safe<void>(id::REMOVE_PED_FROM_GROUP, g_mate.ped);
    }
    if (exists(g_mate.player))
        for (int i = 0; i < 2; ++i) vh::invoke<void>(id::SET_PED_CONFIG_FLAG, g_mate.player, kMyFlags[i], BOOL(g_mate.mine[i]));
    g_mate = Mate{};
}

void mateBegin(const Ped& d, const Ped& p) {
    if (g_mate.ped == d && g_mate.player == p) return;
    mateEnd();
    if (!alive(d) || !alive(p)) return;
    g_mate.ped = d, g_mate.player = p;
    for (int i = 0; i < 6; ++i) g_mate.was[i] = safe<bool>(id::GET_PED_CONFIG_FLAG, d, kMateFlags[i]);
    for (int i = 0; i < 2; ++i) g_mate.mine[i] = safe<bool>(id::GET_PED_CONFIG_FLAG, p, kMyFlags[i]);
    const Entity group = safe<Entity>(id::GET_PED_GROUP_INDEX, p);
    if (group.valid() && !safe<bool>(id::IS_PED_GROUP_MEMBER, d, group, FALSE)) {
        safe<void>(id::SET_PED_AS_GROUP_MEMBER, d, group);
        g_mate.joined = true;
    }
    for (int f : kMateFlags) vh::invoke<void>(id::SET_PED_CONFIG_FLAG, d, f, TRUE);
    for (int f : kMyFlags) vh::invoke<void>(id::SET_PED_CONFIG_FLAG, p, f, TRUE);
    static Ped last;
    if (last != d) last = d, logf("passager : conducteur declare partenaire (groupe du joueur %s)", !group.valid() ? "introuvable" : safe<bool>(id::IS_PED_GROUP_MEMBER, d, group, FALSE) ? "oui" : "non");
}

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
    uint64_t aboardAt = 0;      // assis a cote du conducteur depuis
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
    if (!flying(v)) mateBegin(n.ped, p);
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
    if (!aboard) return setRideLock(me(), false);
    g_ride.aboardAt = now(), g_ride.jackAt = 0;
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

// Au volant, sans ordre, un membre du groupe sort pour rejoindre le joueur. L'ordre d'attendre part des la premiere image, puis est
// redonne avant sa fin.
void mateHold(const Ped& d, const Vehicle& v, bool waits, uint64_t t) {
    if (!waits) return void(g_mate.heldAt = 0);
    if (g_mate.heldAt && t - g_mate.heldAt < 4000) return;
    g_mate.heldAt = t;
    vh::invoke<void>(id::TASK_VEHICLE_TEMP_ACTION, d, v, 1, 10000);
}

// Celui qui a accepte d'emmener le joueur est son partenaire tout de suite, a pied comme au volant, jusqu'au bout du trajet.
void tripTick(const Ped& p, uint64_t t) {
    using C_ = Npc::Chain;
    Npc* g = nullptr;
    if (C.enabled && alive(p))
        for (Npc& n : g_npcs) {
            const bool trip = n.chain == C_::Chauffeur || n.chain == C_::PickUp || (n.chain == C_::StealCar && rideKind(n, p) == RideKind::Passenger) ||
                              (n.chain == C_::None && g_mate.trip && n.ped == g_mate.ped && n.mode != Mode::Gone &&
                               (!n.queue.empty() || (n.stayInCar && dist(coords(p), coords(n.ped)) < 40.f)));  // entre deux etapes, ou il attend au volant
            if (!trip || !alive(n.ped) || !exists(n.veh) || flying(n.veh) || (n.foe.valid() && n.foe == p)) continue;
            if (!g || n.ped == g_mate.ped) g = &n;
        }
    if (!g) return void(g_mate.trip = false);
    mateBegin(g->ped, p);
    g_mate.trip = true;
    if (isDriverOf(g->ped, g->veh)) {
        // une nouvelle etape a pu remplacer l'ordre d'attendre : il est redonne
        if (const int stage = int(g->chain) * 100 + g->step; stage != g_mate.stage) g_mate.stage = stage, g_mate.heldAt = 0;
        const bool rides = vh::invoke<bool>(id::IS_PED_IN_VEHICLE, p, g->veh, FALSE, FALSE, FALSE);
        // en route vers le joueur ou avec lui : son trajet lui donne deja un ordre
        return mateHold(g->ped, g->veh, !rides && (g->chain == C_::Chauffeur || g->chain == C_::None || g->step < (g->chain == C_::PickUp ? 2 : 1) ||
                                                    flat(coords(g->veh), coords(p)) < 14.f), t);  // arrive pres du joueur
    }
    g_mate.heldAt = 0;
    // a pied : s'il oublie sa voiture pour suivre le joueur, il y retourne
    if (t - g_mate.walkAt < 4000) return;
    if (!g_mate.walkAt) return void(g_mate.walkAt = t);
    g_mate.walkAt = t;
    if (inVehicle(g->ped) || safe<bool>(id::IS_PED_GETTING_INTO_A_VEHICLE, g->ped)) return;
    if (g->chain == C_::StealCar && g->step == 0) enterVehicle(g->ped, g->veh, -1, true, true);
    else if ((g->chain == C_::Chauffeur || g->chain == C_::PickUp) && g->step == 1 && vh::invoke<bool>(id::IS_VEHICLE_SEAT_FREE, g->veh, -1)) enterVehicle(g->ped, g->veh, -1, false);
}

// Un membre du groupe suit le joueur : sans ordre, il sortirait de sa voiture. Tant que le joueur est a cote, il attend au volant.
// Pas en vol, ni quand il conduit pour autre chose.
void mateTick(Npc& n, const Ped& p, const Vehicle& v, uint64_t t) {
    if (g_mate.trip) return;
    const bool waits = n.chain == Npc::Chain::None || n.chain == Npc::Chain::Chauffeur;
    if (!waits || flying(v) || dist(coords(p), coords(v)) > 6.f) return mateEnd();
    mateBegin(n.ped, p);
    if (g_mate.ped == n.ped) mateHold(n.ped, v, true, t);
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
    const bool wheel = isDriverOf(p, v);
    const bool his = into == v || wheel || (!into.valid() && dist(coords(p), coords(v)) < 5.f);
    const bool jacking = his && safe<bool>(id::IS_PED_JACKING, p), jacked_ = his && safe<bool>(id::IS_PED_BEING_JACKED, d);
    if (jacking || jacked_) g_ride.jackAt = t;
    if (!g_ride.jackAt || t - g_ride.jackAt > 6000) return false;
    // Le jeu dit encore "vol en cours" une fois le joueur assis a cote, ou quand il redescend. Tant que l'autre tient le volant,
    // il n'y a rien a annuler : reprendre la montee le ferait changer de place, donc sortir, et ainsi de suite.
    if (!wheel) {
        if (!jacking && !jacked_) return false;
        if (isDriverOf(d, v) && (vh::invoke<bool>(id::IS_PED_IN_VEHICLE, p, v, FALSE, FALSE, FALSE) || t - g_ride.outAt < 3000)) return false;
    }
    logf("passager : le jeu volait la voiture de %s, annule (vole %d, vire %d, au volant %d, siege vise %d)", n->name.c_str(), int(jacking), int(jacked_),
         int(wheel), safe<int>(id::GET_SEAT_PED_IS_TRYING_TO_ENTER, p));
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
    tripTick(p, t);
    if (g_ride.since) return boardingTick(p, t);
    if (C.enabled && !g_paused && undoJack(p, t)) return;
    const bool in = inVehicle(p);
    if (in) g_ride.outAt = t;
    else if (g_ride.aboardAt) {
        logf("passager : descendu apres %.1f s", double(t - g_ride.aboardAt) / 1000.);
        g_ride.aboardAt = 0;
    }
    else if (g_ride.locked && t - g_ride.outAt > 1500) setRideLock(p, false);
    // le conducteur est parti ou le joueur a pris le volant : plus rien a bloquer
    if (in && g_ride.locked && !seatPed(vehicleOf(p), -1).valid()) setRideLock(p, false);

    Vehicle car;
    RideKind kind = RideKind::None;
    Npc* n = nullptr;
    if (C.enabled && !in && !g_paused && !g_typing && !g_menuOpen && alive(p)) n = friendlyRide(p, coords(p), &car, &kind);
    if (n && vh::invoke<bool>(id::IS_PLAYER_FREE_AIMING_AT_ENTITY, vh::invoke<int>(id::GET_PLAYER_INDEX), n->ped)) n = nullptr;  // un braquage
    if (!n) {
        // assis a cote de lui : le volant lui reste reserve pendant tout le trajet
        if (in && C.enabled && g_ride.nearDriver.valid() && vehicleOf(p) == g_ride.nearCar && alive(g_ride.nearDriver) && isDriverOf(g_ride.nearDriver, g_ride.nearCar)) return;
        if (!g_mate.trip) mateEnd();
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
    if (kind == RideKind::Passenger) mateTick(*n, p, car, t);
    else if (!g_mate.trip) mateEnd();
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
