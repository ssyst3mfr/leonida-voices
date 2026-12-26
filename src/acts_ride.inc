// Vehicules, helicoptere, bateau, parachute, cheval (actions liees a l'endroit, here_acts.h). Idees et techniques des mods
// cites dans THIRD-PARTY.md ; code ecrit pour celui-ci. Inclus apres acts_law.inc.

Vector3 forwardOf(const Entity& e) { return vh::invoke<Vector3>(id::GET_ENTITY_FORWARD_VECTOR, e); }
float speedOf(const Entity& e) { return vh::invoke<float>(id::GET_ENTITY_SPEED, e); }
float aboveGround(const Entity& e) { return safe<float>(id::GET_ENTITY_HEIGHT_ABOVE_GROUND, e, FALSE); }
bool playerAboard(const Vehicle& v) { return inVehicle(me()) && vehicleOf(me()) == v; }

// Il reste a bord et t'attend (10 min), au lieu de repartir a sa vie.
void keepSeat(const Ped& ped) {
    if (Npc* m = findNpc(ped)) m->stayInCar = true, m->posted = now() + 600000, m->lastTalk = now();
}
// A cote de la voiture, du cote passager ou conducteur (ahead : vers l'avant).
Vector3 besideCar(const Vehicle& v, float ahead = 0.f, bool left = true) {
    const Vector3 c = coords(v), f = forwardOf(v);
    const float out = (sizeOf(modelOf(v)).x * 0.5f + 0.55f) * (left ? -1.f : 1.f);
    return vec(c.x + f.x * ahead + f.y * out, c.y + f.y * ahead - f.x * out, c.z);
}

// Il prend les commandes ; si le joueur les tenait, il passe a cote. Faux : il n'y est pas arrive.
bool takeControls(const Ped& ped, const char* act, const Vehicle& v, uint64_t ms) {
    if (!exists(v)) return false;
    if (isDriverOf(ped, v)) return true;
    const Ped d = seatPed(v, -1);
    if (d.valid() && exists(d)) {
        const int seat = freePassengerSeat(v);
        if (d != me() || seat < 0 || speedOf(v) > 1.5f || (flying(v) && aboveGround(v) > 5.f)) return false;
        vh::invoke<void>(id::SET_PED_INTO_VEHICLE, me(), v, seat);
        WAIT(300);
    }
    if (inVehicle(ped)) {
        if (vehicleOf(ped) == v) {
            vh::invoke<void>(id::SET_PED_INTO_VEHICLE, ped, v, -1);
            WAIT(250);
            return isDriverOf(ped, v);
        }
        vh::invoke<void>(id::TASK_LEAVE_ANY_VEHICLE, ped, 0, 0);
        if (!waitFor(ped, act, 7000, [&] { return !inVehicle(ped); })) return false;
    }
    if (!walkToEnt(ped, act, v, 7.f, ms, 2.0f)) return false;
    enterVehicle(ped, v, -1, true);
    if (waitFor(ped, act, 9000, [&] { return isDriverOf(ped, v); })) return true;
    if (!onJob(ped, act) || !exists(v) || flat(coords(ped), coords(v)) > 13.f || seatPed(v, -1).valid()) return false;
    vh::invoke<void>(id::SET_PED_INTO_VEHICLE, ped, v, -1);
    WAIT(250);
    return isDriverOf(ped, v);
}
// Il attend que le joueur soit monte a cote de lui (ride.inc s'occupe de la touche).
bool awaitPlayer(const Ped& ped, const char* act, const Vehicle& v, uint64_t ms) {
    uint64_t said = 0;
    return waitFor(ped, act, ms, [&] {
        if (playerAboard(v)) return true;
        if (now() - said > 12000 && flat(coords(me()), coords(v)) > 11.f)
            said = now(), status(T3("Get in as a passenger", "Monte côté passager", "Yolcu koltuğuna bin"), 6000);
        return false;
    });
}
bool meansPlayer(const std::string& place) {  // « viens me chercher » : la destination, c'est le joueur
    const std::string q = " " + simplify(place) + " ";
    for (const char* w : {" me ", " here ", " player ", " you ", " moi ", " ici ", " my location ", " bana ", " buraya ", " aqui ", " mim ", " me buscar "})
        if (q.find(w) != std::string::npos) return true;
    return false;
}
void askWhere(const Ped& ped) {
    status(fmt(T3("Tell %s where to go (a district, or your map waypoint)", "Dis à %s où aller (un quartier, ou ton point GPS)",
                  "%s: nereye gideceğini söyle (bir semt ya da GPS noktan)"), nameOf(ped).c_str()), 7000);
}

// ---------------------------------------------------------------------------------------------------------------
// Vol en helicoptere : monter droit, croiser, trouver un vrai terrain, descendre dessus. Un avion a besoin d'une piste : pas pour
// lui. Methode de mod-crime-syndicate (viper-mods) : le pilote du jeu tourne en rond au-dessus du point si on ne freine pas sa derive.
// ---------------------------------------------------------------------------------------------------------------
constexpr int kSolid = 1 | 16 | 256;  // murs, objets, arbres

bool blockedBetween(Vector3 a, Vector3 b, const Entity& skip) {
    const int h = safe<int>(id::START_EXPENSIVE_SYNCHRONOUS_SHAPE_TEST_LOS_PROBE, a, b, kSolid, skip, 7);
    if (!h) return false;
    alignas(16) uint64_t hit[2] = {}, ent[2] = {};
    alignas(16) float end[4] = {}, nrm[4] = {};
    safe<int>(id::GET_SHAPE_TEST_RESULT, h, reinterpret_cast<uint64_t>(hit), reinterpret_cast<uint64_t>(end), reinterpret_cast<uint64_t>(nrm),
              reinterpret_cast<uint64_t>(ent), FALSE);
    return (uint32_t(hit[0]) & 0xFF) != 0;
}
// Sol charge et presque plat, a moins de 9 m du niveau de la rue.
bool flatGround(float x, float y, float level, float* z) {
    alignas(16) float g[4] = {}, nrm[4] = {};
    if (!safe<bool>(id::GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD, vec(x, y, level + 9.f), reinterpret_cast<uint64_t>(g), reinterpret_cast<uint64_t>(nrm))) return false;
    if (!std::isfinite(g[0]) || g[0] == 0.f || std::fabs(g[0] - level) > 9.f || (nrm[2] != 0.f && nrm[2] < 0.96f)) return false;
    *z = g[0];
    return true;
}
// Terrain le plus proche ou poser l'appareil : plat, sec, ciel degage, ni voiture ni personne dessous. Attend quelques images.
bool landingSpot(Vector3 want, const Ped& pilot, const Vehicle& own, Vector3* out) {
    std::vector<Vector3> busy;
    for (const Vehicle& v : nearbyVehicles(pilot))
        if (v != own && exists(v)) busy.push_back(coords(v));
    for (const Ped& o : nearbyPeds(pilot))
        if (exists(o) && !inVehicle(o)) busy.push_back(coords(o));
    if (!inVehicle(me())) busy.push_back(coords(me()));
    for (float r : {0.f, 14.f, 22.f, 32.f, 44.f, 58.f, 75.f, 95.f, 120.f}) {
        for (int k = 0; k < (r > 0.f ? 14 : 1); ++k) {
            const float a = 6.28318f * float(k) / 14.f, x = want.x + r * std::cos(a), y = want.y + r * std::sin(a);
            float z = 0.f;
            if (!flatGround(x, y, want.z, &z)) continue;
            bool ok = true;
            for (const Vector3& b : busy) ok = ok && (flat(b, vec(x, y, z)) > 9.f || std::fabs(b.z - z) > 8.f);
            alignas(16) float w[4] = {-9999.f};
            if (ok && safe<bool>(id::GET_WATER_HEIGHT, vec(x, y, z + 0.5f), reinterpret_cast<uint64_t>(w)) && w[0] > z - 0.3f) ok = false;
            if (ok) ok = !blockedBetween(vec(x, y, z + 1.3f), vec(x, y, z + 60.f), own);
            for (int i = 0; ok && i < 6; ++i) {  // la place du rotor
                const float b = 1.0472f * float(i), px = x + 6.5f * std::cos(b), py = y + 6.5f * std::sin(b);
                float e = 0.f;
                ok = flatGround(px, py, z, &e) && std::fabs(e - z) < 0.9f && !blockedBetween(vec(px, py, e + 1.3f), vec(px, py, e + 45.f), own);
            }
            if (!ok) continue;
            *out = vec(x, y, z);
            return true;
        }
        WAIT(0);
    }
    return false;
}

void heliOrder(const Ped& pilot, const Vehicle& v, Vector3 to, float speed, int minHeight, bool land) {
    const Vector3 none = vec(0.f, 0.f, 0.f);
    vh::invoke<void>(id::TASK_HELI_MISSION, pilot, v, Entity{}, Entity{}, to, 4, speed, 4.0f, -1.0f, minHeight, -1.0f, land ? 32 : 0, none, none);
}
// Vitesse voulue au-dessus du terrain : droit vers le point, puis a la verticale, de plus en plus doucement.
void settleOver(const Vehicle& v, Vector3 c, Vector3 spot) {
    const Vector3 cur = vh::invoke<Vector3>(id::GET_ENTITY_VELOCITY, v, 0);
    const float dx = spot.x - c.x, dy = spot.y - c.y, d = std::sqrt(dx * dx + dy * dy), up = c.z - spot.z;
    if (d <= 8.f && up <= 1.6f) return vh::invoke<void>(id::SET_ENTITY_VELOCITY, v, vec(cur.x * 0.3f, cur.y * 0.3f, std::min(0.f, cur.z * 0.3f)));
    const float want = d > 14.f ? std::clamp(d * 0.4f, 2.5f, 13.f) : d * 0.5f, k = d > 0.05f ? want / d : 0.f;
    const float vz = d > 14.f ? (up > 20.f ? -3.4f : up > 10.f ? -2.f : 0.f) : up > 12.f ? -4.8f : up > 5.f ? -3.2f : up > 2.2f ? -1.9f : -1.1f;
    vh::invoke<void>(id::SET_ENTITY_VELOCITY, v, vec(cur.x + (dx * k - cur.x) * 0.45f, cur.y + (dy * k - cur.y) * 0.45f, cur.z + (vz - cur.z) * 0.38f));
}

enum class Flight { Landed, Stopped, NoRoom, Lost };
Flight flyTo(const Ped& pilot, const Vehicle& v, Vector3 to, const std::function<bool()>& go) {
    vh::invoke<void>(id::SET_VEHICLE_ENGINE_ON, v, TRUE, TRUE, FALSE);
    safe<void>(id::SET_HELI_BLADES_FULL_SPEED, v);
    const Vector3 from = coords(v);
    Vector3 spot = vec(to.x, to.y, roadNear(to, from.z).z);  // la rue la plus proche donne le niveau du sol
    bool sure = false, open = true;
    int phase = aboveGround(v) < 15.f && flat(from, to) > 25.f ? 0 : 1, was = -1;
    uint64_t next = 0, look = 0, still = 0, blocked = 0, over = 0;
    const uint64_t start = now();
    for (;; WAIT(100)) {
        if (!exists(v) || downed(pilot) || !isDriverOf(pilot, v)) return Flight::Lost;
        if (!go()) return Flight::Stopped;
        const uint64_t t = now();
        const Vector3 c = coords(v);
        const float up = c.z - spot.z, h = aboveGround(v), d = flat(c, spot);
        if (phase == 0) {  // decollage : droit vers le haut
            if (t >= next) next = t + 3000, heliOrder(pilot, v, vec(from.x, from.y, from.z + 45.f), 12.f, -1, false);
            if (h > 26.f || t - start > 14000) phase = 1, next = 0;
            continue;
        }
        if (!sure && flat(c, to) < 140.f && t >= look) {
            look = t + 2500;
            if (landingSpot(vec(to.x, to.y, roadNear(to, c.z).z), pilot, v, &spot)) {
                sure = true, next = 0;
                logf("vol : terrain trouve a %.0f m du point (%.0f, %.0f, %.1f)", flat(spot, to), spot.x, spot.y, spot.z);
            } else if (!over) over = t;
            else if (t - over > 16000) return Flight::NoRoom;
            continue;
        }
        if (sure && d < 12.f && h < 3.4f && speedOf(v) < 0.7f) {
            if (!still) still = t;
            if (t - still > 1300) return Flight::Landed;
        } else still = 0;
        if (sure && d < 62.f && d > 14.f && t >= blocked) blocked = t + 600, open = !blockedBetween(c, vec(spot.x, spot.y, spot.z + 9.f), v);
        if (d <= 14.f) open = true;
        phase = !sure || d > 58.f || !open ? 1 : d <= 22.f && up <= 28.f ? 3 : 2;
        if (sure && phase >= 2 && up > 0.6f && up < 90.f) settleOver(v, c, spot);
        if (phase == was && t < next) continue;
        was = phase, next = t + (phase == 3 ? 8000 : 2500);
        if (phase == 3) heliOrder(pilot, v, spot, 5.f, 0, true);
        else if (phase == 2) heliOrder(pilot, v, vec(spot.x, spot.y, spot.z + 6.f), 14.f, 0, false);
        else {  // en route au-dessus des toits ; pres du but, plus bas, sauf si un mur barre le passage
            const float high = d > 170.f ? 80.f : open && sure ? 26.f : 48.f, ground = c.z - std::clamp(h, 0.f, 400.f);
            heliOrder(pilot, v, vec(spot.x, spot.y, std::max(spot.z + high, ground + (d > 170.f ? 60.f : 22.f))), d > 400.f ? 45.f : d > 140.f ? 30.f : 18.f, -1, false);
        }
    }
}
bool flightJob(const Ped& ped) {  // un vol est en cours pour lui
    const Npc* m = findNpc(ped);
    return m && m->chain == Npc::Chain::Wait && m->chainAct == "fly";
}
// Autre ordre en plein vol : il se pose d'abord la ou il est, sauf s'il doit deja repartir.
void landHere(const Ped& pilot, const Vehicle& v) {
    if (!exists(v) || !isDriverOf(pilot, v) || aboveGround(v) < 4.f) return;
    const uint64_t end = now() + 90000;
    flyTo(pilot, v, coords(v), [&] { return now() < end && !flightJob(pilot); });
}
void flyJob(Ped ped, Vehicle v, std::string place) {
    const char* act = "fly";
    const bool away = !playerAboard(v) && flat(coords(me()), coords(v)) > 70.f;
    if (!takeControls(ped, act, v, 45000)) {
        if (onJob(ped, act)) tell(T3("%s couldn't get to the controls", "%s n'a pas pu prendre les commandes", "%s kumandaya geçemedi"), nameOf(ped));
        return;
    }
    keepSeat(ped);
    auto hop = [&](Vector3 to) {
        const Flight f = flyTo(ped, v, to, [&] { return onJob(ped, act); });
        if (f == Flight::NoRoom) tell(T3("%s finds no room to land there", "%s ne trouve pas de place pour se poser là-bas", "%s orada inecek yer bulamıyor"), nameOf(ped), 7000);
        if (f == Flight::Stopped && !flightJob(ped)) landHere(ped, v);
        if (f == Flight::NoRoom) {  // il revient se poser pres du joueur, ou la ou il est
            const Flight back = flyTo(ped, v, playerAboard(v) ? coords(v) : coords(me()), [&] { return onJob(ped, act); });
            if (back == Flight::Stopped && !flightJob(ped)) landHere(ped, v);
        }
        return f == Flight::Landed;
    };
    if (away && (meansPlayer(place) || place.empty()) && !hop(coords(me()))) return;
    if (!playerAboard(v) && flat(coords(me()), coords(v)) < 130.f) awaitPlayer(ped, act, v, 90000);
    if (!onJob(ped, act)) return;
    keepSeat(ped);
    Vector3 to;
    bool wp = false;
    if (meansPlayer(place) ? !waypoint(&to) : !placeCoords(place, &to, &wp)) {
        if (playerAboard(v)) askWhere(ped);
        return;  // il attend aux commandes
    }
    WAIT(1000);
    if (!hop(to)) return;
    status(T3("We're here", "Arrivés", "Geldik"), 4000);
    keepSeat(ped);
}

// ---------------------------------------------------------------------------------------------------------------
// Bateau
// ---------------------------------------------------------------------------------------------------------------
void sailJob(Ped ped, Vehicle v, std::string place) {
    const char* act = "drive_boat";
    if (!takeControls(ped, act, v, 45000)) {
        if (onJob(ped, act)) tell(T3("%s couldn't get to the controls", "%s n'a pas pu prendre les commandes", "%s kumandaya geçemedi"), nameOf(ped));
        return;
    }
    keepSeat(ped);
    if (!playerAboard(v) && flat(coords(me()), coords(v)) < 90.f) awaitPlayer(ped, act, v, 60000);
    if (!onJob(ped, act)) return;
    Vector3 to;
    bool wp = false;
    if (meansPlayer(place) ? !waypoint(&to) : !placeCoords(place, &to, &wp)) return askWhere(ped);
    vh::invoke<void>(id::SET_VEHICLE_ENGINE_ON, v, TRUE, TRUE, FALSE);
    WAIT(600);
    const uint64_t end = now() + 900000;
    uint64_t next = 0, moved = now();
    Vector3 was = coords(v);
    int stuck = 0;
    bool there = false;
    while (onJob(ped, act) && now() < end) {
        if (!exists(v) || !isDriverOf(ped, v)) return;
        const Vector3 c = coords(v);
        const float d = flat(c, to);
        if (d < 30.f) {
            there = true;
            break;
        }
        if (now() >= next) {
            next = now() + 20000;
            const Npc* m = findNpc(ped);
            vh::invoke<void>(id::TASK_BOAT_MISSION, ped, v, Entity{}, Entity{}, to, 4, m && m->hurry ? 28.f : m && m->slow ? 9.f : 18.f, 0x000C0025u, 12.f, 7);
        }
        if (flat(c, was) > 5.f) was = c, moved = now();
        else if (now() - moved > 14000) {  // la cote : on insiste deux fois, puis on s'arrete la
            if (++stuck > 2 || d < 260.f) break;
            moved = now(), next = 0;
        }
        WAIT(200);
    }
    if (!onJob(ped, act)) return;
    vh::invoke<void>(id::TASK_VEHICLE_TEMP_ACTION, ped, v, 1, 5000);
    status(there ? T3("We're here", "Arrivés", "Geldik") : T3("This is as close as the boat gets", "Le bateau ne peut pas aller plus loin", "Tekne daha fazla yaklaşamıyor"), 5000);
    keepSeat(ped);
}

// ---------------------------------------------------------------------------------------------------------------
// Parachute : donne par la fonction du jeu (chute.rs de mod-crime-syndicate : adresses et premiers octets verifies avant
// l'appel). Sans elle, personne ne saute.
// ---------------------------------------------------------------------------------------------------------------
namespace chute {
constexpr uint64_t kGiveRva = 0x00D30540, kPedRva = 0x0526E340;  // don du parachute (CPed*, sac, couleur, source) ; reference -> CPed*
const uint8_t kGiveSig[] = {0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x55, 0x53, 0x48, 0x81, 0xEC, 0x58, 0x02, 0x00, 0x00, 0x48, 0x89, 0xCF};
const uint8_t kPedSig[] = {0x56, 0x48, 0x83, 0xEC, 0x20, 0xE8, 0x86, 0x8F, 0x1C, 0xFB, 0x48, 0x85};
uint64_t g_at = 0;

bool ready() {
    static const bool ok = [] {
        g_at = reinterpret_cast<uint64_t>(getGameBase());
        const bool same = getGameVersion() == vspawn::kBuild && readable(g_at + kGiveRva, sizeof kGiveSig) && readable(g_at + kPedRva, sizeof kPedSig) &&
                          !memcmp(reinterpret_cast<const void*>(g_at + kGiveRva), kGiveSig, sizeof kGiveSig) &&
                          !memcmp(reinterpret_cast<const void*>(g_at + kPedRva), kPedSig, sizeof kPedSig);
        logf("parachute : fonction du jeu %s", same ? "trouvee" : "absente");
        return same;
    }();
    return ok;
}
bool guardedGive(const Ped* ref) {
    __try {
        const uint64_t ped = reinterpret_cast<uint64_t(__fastcall*)(const Ped*)>(g_at + kPedRva)(ref);
        if (!ped) return false;
        reinterpret_cast<uint8_t(__fastcall*)(uint64_t, uint8_t, uint32_t, uint32_t)>(g_at + kGiveRva)(ped, 1, 0, 8);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
bool give(const Ped& p) {
    alignas(16) const Ped ref = p;
    return ready() && alive(p) && guardedGive(&ref);
}
}  // namespace chute
bool chuteReady() { return chute::ready(); }

void jumpJob(Ped ped) {
    const char* act = "parachute";
    const Vehicle v = vehicleOf(ped);
    const bool together = playerAboard(v);
    bool ok = chute::give(ped);
    if (together) ok = chute::give(me()) && ok;
    if (!ok) return status(T3("No parachute here", "Pas de parachute ici", "Burada paraşüt yok"), 5000);
    if (together) {
        tell(T3("Parachute on: jump when you want, %s follows you", "Parachute sur le dos : saute quand tu veux, %s te suit", "Paraşüt sırtında: istediğinde atla, %s peşinden gelir"), nameOf(ped), 8000);
        if (!waitFor(ped, act, 90000, [&] { return !playerAboard(v); })) return;
        WAIT(700);
    } else WAIT(900);
    if (!exists(v) || !inVehicle(ped) || aboveGround(v) < 35.f) return;
    vh::invoke<void>(id::TASK_LEAVE_VEHICLE, ped, v, 0x10, Entity{}, 0ull, 0);
    if (!waitFor(ped, act, 5000, [&] { return !inVehicle(ped); })) return;
    const uint64_t out = now(), end = out + 150000;
    uint64_t last = 0;
    while (now() < end && alive(ped)) {  // meme si un autre ordre arrive : il doit ouvrir son parachute
        const float h = aboveGround(ped);
        const int st = safe<int>(id::GET_PED_PARACHUTE_STATE, ped);  // -1 rien, 0 chute libre, 1 et plus : voile
        if (h < 2.2f) break;
        if (st < 1 && h > 12.f && now() - last > 2500) {
            if (st < 0) {
                if (now() - out > 600) last = now(), safe<void>(id::TASK_PARACHUTE, ped, FALSE, FALSE);
            } else if (h < 130.f || now() - out > 9000 || safe<int>(id::GET_PED_PARACHUTE_STATE, me()) >= 1)
                last = now(), safe<void>(id::FORCE_PED_TO_OPEN_PARACHUTE, ped);
        }
        WAIT(100);
    }
    WAIT(1500);
    if (onJob(ped, act) && together) walkToEnt(ped, act, me(), 4.f, 60000, 2.0f);  // il te rejoint au sol
}

// ---------------------------------------------------------------------------------------------------------------
// Au volant : phares, bas-cote, benne, ta voiture
// ---------------------------------------------------------------------------------------------------------------
void flashJob(Vehicle v) {
    constexpr int kFull = int(0xE3A0BAC9u), kLow = int(0xC6A2C4F2u);
    auto beam = [&](bool on) {  // de jour les feux sont eteints : les pleins phares seuls ne se verraient pas
        safe<void>(id::SET_LIGHTS_STATE, v, kLow, BOOL(on), 0, 0);
        safe<void>(id::SET_LIGHTS_STATE, v, kFull, BOOL(on), 0, 0);
    };
    for (int i = 0; i < 3 && exists(v); ++i) beam(true), WAIT(150), beam(false), WAIT(110);
    if (!exists(v)) return;
    safe<void>(id::SET_LIGHTS_TO_CONTROL_INPUT_STATE, v, kFull, FALSE, 0, 0);
    safe<void>(id::SET_LIGHTS_TO_CONTROL_INPUT_STATE, v, kLow, FALSE, 0, 0);
}
void asideJob(Ped ped, Vehicle v) {
    const Vector3 f = forwardOf(v), c = coords(v), side = vec(c.x + f.x * 17.f + f.y * 3.2f, c.y + f.y * 17.f - f.x * 3.2f, c.z);
    const bool aboard = playerAboard(v);
    blinkers(v, false, true);
    vh::invoke<void>(id::TASK_VEHICLE_DRIVE_TO_COORD, ped, v, side, 8.f, 1, 0u, kCalmStyle, 2.5f, -1.f);
    uint64_t end = now() + 5000;
    while (now() < end && exists(v) && flat(coords(v), side) > 3.5f) WAIT(100);
    if (!exists(v) || !alive(ped)) return;
    vh::invoke<void>(id::TASK_VEHICLE_TEMP_ACTION, ped, v, 27, 14000);
    end = now() + (aboard ? 5000 : 12000);
    while (now() < end && exists(v) && alive(ped)) {
        const Vector3 p = coords(me()), n = coords(v);
        if (!aboard && (p.x - n.x) * f.x + (p.y - n.y) * f.y > 9.f) break;  // le joueur est passe devant
        WAIT(200);
    }
    if (!exists(v) || !alive(ped) || !isDriverOf(ped, v)) return;
    blinkers(v, false, false);
    Npc* m = findNpc(ped);
    if (m && m->chain != Npc::Chain::None) return refreshDrive(*m);
    vh::invoke<void>(id::TASK_VEHICLE_DRIVE_WANDER, ped, v, 16.f, uint32_t(kCalmStyle), FALSE);
    if (m && !aboard && m->mode != Mode::Following && m->mode != Mode::Bodyguard) m->mode = Mode::Gone;
}

// La benne : le jeu ne dit pas quelles places y sont. On assoit, on regarde ou est la tete, on garde la reponse par modele
// (idee de vice-wars).
std::unordered_map<uint64_t, std::vector<int>> g_bedSeats;
struct BedRider {
    Ped ped;
    Vehicle v;
    uint64_t until;
};
std::vector<BedRider> g_bed;
bool inBed(const Ped& o, const Vehicle& v) {
    const int b = vh::invoke<int>(id::GET_PED_BONE_INDEX, o, int(joaat("skel_head")));
    if (b < 0) return false;
    const Vector3 h = vh::invoke<Vector3>(id::GET_WORLD_POSITION_OF_ENTITY_BONE, o, b), c = coords(v), f = forwardOf(v);
    const float ahead = (h.x - c.x) * f.x + (h.y - c.y) * f.y, side = (h.x - c.x) * f.y - (h.y - c.y) * f.x;
    return ahead < -0.9f && ahead > -4.5f && std::fabs(side) < 1.1f && h.z - c.z > -0.5f;
}
bool sitInBed(const Ped& o, const Vehicle& v) {
    const uint64_t model = modelOf(v);
    const int maxP = vh::invoke<int>(id::GET_VEHICLE_MAX_NUMBER_OF_PASSENGERS, v), cabin = safe<int>(id::GET_NUMBER_OF_VEHICLE_DOORS, v) >= 6 ? 3 : 1;
    std::vector<int> seats = g_bedSeats[model];
    for (int s = cabin; s < std::min(maxP, 12); ++s)
        if (std::find(seats.begin(), seats.end(), s) == seats.end()) seats.push_back(s);  // les places connues d'abord
    for (int s : seats) {
        if (!vh::invoke<bool>(id::IS_VEHICLE_SEAT_FREE, v, s)) continue;
        vh::invoke<void>(id::SET_PED_INTO_VEHICLE, o, v, s);
        WAIT(250);
        if (!exists(o) || !exists(v)) return false;
        if (inVehicle(o) && inBed(o, v)) {
            auto& known = g_bedSeats[model];
            if (std::find(known.begin(), known.end(), s) == known.end()) known.push_back(s);
            return true;
        }
    }
    return false;
}
void bedJob(Ped ped, Vehicle v, std::vector<Ped> crew) {
    const char* act = "ride_in_bed";
    for (const Ped& o : crew) {
        if (Npc* m = findNpc(o)) m->nextFollow = now() + 30000;
        goTo(o, frontOf(v, -3.6f), 2.0f);
    }
    if (!walkTo(ped, act, frontOf(v, -3.6f), 2.6f, 25000, 2.0f)) return;
    int in = 0;
    for (const Ped& o : crew) {
        if (!alive(o) || !exists(v) || flat(coords(o), coords(v)) > 14.f) continue;
        if (!sitInBed(o, v)) {
            if (inVehicle(o)) vh::invoke<void>(id::TASK_LEAVE_ANY_VEHICLE, o, 0, 0);
            break;
        }
        ++in;
        if (Npc* m = findNpc(o)) m->stayInCar = true;
        g_bed.push_back({o, v, now() + 300000});
    }
    logf("benne : %d sur %zu assis", in, crew.size());
    if (!in) status(T3("Nobody can sit in the back of this pickup", "Personne ne peut s'asseoir dans la benne de ce pick-up", "Bu pikabın kasasına kimse oturamıyor"), 6000);
}

void bringCarJob(Ped ped, Vehicle v) {
    const char* act = "bring_my_car";
    const Ped p = me();
    auto failed = [&] {
        if (onJob(ped, act)) tell(T3("%s couldn't bring your car", "%s n'a pas pu ramener ta voiture", "%s arabanı getiremedi"), nameOf(ped));
    };
    vh::invoke<void>(id::SET_ENTITY_AS_MISSION_ENTITY, v, TRUE, TRUE);
    if (flat(coords(ped), coords(v)) < 90.f) {
        if (!takeControls(ped, act, v, 70000)) return failed();
    } else {  // loin : il part la chercher ; des qu'on ne le voit plus, il est au volant
        goTo(ped, coords(v), 2.0f);
        waitFor(ped, act, 15000, [&] { return flat(coords(ped), coords(p)) > 45.f || !vh::invoke<bool>(id::IS_ENTITY_ON_SCREEN, ped); });
        if (!onJob(ped, act) || !exists(v)) return;
        if (flat(coords(v), coords(p)) > 260.f) {  // hors de la zone chargee : elle arrive par une route du coin
            const Vector3 f = forwardOf(p), c = coords(p);
            const Vector3 at = roadNear(vec(c.x - f.x * 130.f, c.y - f.y * 130.f, c.z), c.z);
            if (flat(at, c) < 45.f) return failed();
            vh::invoke<void>(id::SET_ENTITY_COORDS, v, at, FALSE, FALSE, FALSE, FALSE, 0.f);
            safe<void>(id::SET_VEHICLE_ON_GROUND_PROPERLY, v, FALSE, 0, FALSE);
        }
        vh::invoke<void>(id::SET_PED_INTO_VEHICLE, ped, v, -1);
        WAIT(500);
        if (!isDriverOf(ped, v)) return failed();
    }
    vh::invoke<void>(id::SET_VEHICLE_ENGINE_ON, v, TRUE, TRUE, FALSE);
    uint64_t next = 0;
    const bool here = waitFor(ped, act, 170000, [&] {
        const float d = flat(coords(v), coords(p));
        if (d < 14.f) return true;
        if (now() >= next) next = now() + 9000, driveTo(ped, v, coords(p), d > 120.f);
        return false;
    });
    if (!onJob(ped, act)) return;
    vh::invoke<void>(id::TASK_VEHICLE_TEMP_ACTION, ped, v, 27, 4000);
    if (!here) return failed();
    safe<void>(id::PLAY_VEHICLE_HORN_FOR_DURATION, v, 500);
    tell(T3("%s brought your car", "%s a ramené ta voiture", "%s arabanı getirdi"), nameOf(ped), 5000);
    waitFor(ped, act, 180000, [&] { return !exists(v) || !inVehicle(ped) || vehicleOf(ped) != v; });  // ride.inc : il te laisse le volant
    if (onJob(ped, act) && inVehicle(ped)) vh::invoke<void>(id::TASK_LEAVE_ANY_VEHICLE, ped, 0, 0);
}

// ---------------------------------------------------------------------------------------------------------------
// Peinture et reglages
// ---------------------------------------------------------------------------------------------------------------
struct Paint {
    std::initializer_list<const char*> words;  // debuts de mots, sans accent
    int r, g, b;
};
const Paint* paintNamed(const std::string& text) {
    static const Paint k[] = {
        {{"turquoise", "turkuaz", "cyan", "teal", "aqua"}, 15, 165, 170}, {{"burgundy", "bordeaux", "maroon", "bordo"}, 90, 8, 24},
        {{"red", "rouge", "kirmizi"}, 185, 8, 12}, {{"blue", "bleu", "mavi", "navy"}, 10, 45, 165}, {{"lime"}, 130, 220, 20},
        {{"green", "vert", "yesil"}, 12, 115, 38}, {{"yellow", "jaune", "sari"}, 240, 200, 15}, {{"black", "noir", "siyah"}, 7, 7, 8},
        {{"white", "blanc", "beyaz"}, 238, 238, 238}, {{"pink", "rose", "pembe"}, 240, 90, 160}, {{"purple", "violet", "mauve", "mor"}, 95, 28, 150},
        {{"orange", "turuncu"}, 235, 95, 8}, {{"silver", "argent", "gumus"}, 178, 182, 188}, {{"gray", "grey", "gris", "gri"}, 95, 96, 100},
        {{"gold", "altin"}, 190, 148, 48}, {{"brown", "marron", "kahve"}, 82, 46, 26}, {{"beige", "bej", "cream"}, 205, 190, 150}, {{"dore"}, 190, 148, 48},
    };
    const std::string q = " " + simplify(text);
    for (const Paint& p : k)
        for (const char* w : p.words)
            if (q.find(std::string(" ") + w) != std::string::npos) return &p;
    return nullptr;
}

// Moteur et freins : a chaque image, tant que tu conduis cette voiture.
struct Tuned {
    Vehicle v;
    bool power = false, brakes = false;
};
std::vector<Tuned> g_tuned;
Tuned& tunedCar(const Vehicle& v) {
    for (Tuned& c : g_tuned)
        if (c.v == v) return c;
    if (g_tuned.size() >= 12) g_tuned.erase(g_tuned.begin());
    g_tuned.push_back({v});
    return g_tuned.back();
}
void tunedTick(uint64_t t) {
    static uint64_t last = 0;
    const float dt = std::clamp(float(t - last) * 0.001f, 0.f, 0.05f);
    last = t;
    const Ped p = me();
    if (g_tuned.empty() || !inVehicle(p)) return;
    const Vehicle v = vehicleOf(p);
    static const uint32_t brake = joaat("INPUT_VEH_BRAKE");
    for (const Tuned& c : g_tuned) {
        if (c.v != v) continue;
        if (c.power) safe<void>(id::SET_VEHICLE_CHEAT_POWER_INCREASE, v, 0.45f);  // le jeu l'oublie d'une image a l'autre (Kerosene)
        if (!c.brakes || !isDriverOf(p, v) || !safe<bool>(id::IS_CONTROL_PRESSED, 0, brake)) continue;
        const Vector3 cur = vh::invoke<Vector3>(id::GET_ENTITY_VELOCITY, v, 0), f = forwardOf(v);
        const float ahead = cur.x * f.x + cur.y * f.y;
        if (ahead < 4.f || aboveGround(v) > 2.5f) continue;
        const float k = std::max(0.f, 1.f - 5.f * dt / ahead);  // freine 5 m/s2 plus fort
        vh::invoke<void>(id::SET_ENTITY_VELOCITY, v, vec(cur.x * k, cur.y * k, cur.z));
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Cheval (experimental) : le jeu n'a pas de cavaliers. Il est accroche a l'os du dos, dans la pose d'un pilote de moto ; le
// cheval, lui, marche et galope vraiment. Reglages mesures par Ofhorse (keiranross).
// ---------------------------------------------------------------------------------------------------------------
void loopClip(const Ped& p, uint32_t dict, uint32_t clip) {  // en boucle jusqu'a stopClip
    AnimBlock a;
    memset(a.b, 0, sizeof a.b);
    auto u32 = [&](int off, uint32_t v) { memcpy(a.b + off, &v, 4); };
    auto f32 = [&](int off, float v) { memcpy(a.b + off, &v, 4); };
    u32(0x08, dict), u32(0x0C, clip), f32(0x14, 1.f), f32(0x18, 1.f), f32(0x20, 0.25f), f32(0x24, 0.25f);
    u32(0x28, 0xFFFFFFFFu), u32(0x38, 1), u32(0x40, 0x30), u32(0x48, 1), f32(0x50, -1.f);
    safe<void>(id::PLAY_ENTITY_SCRIPTED_ANIM, p, reinterpret_cast<uint64_t>(&a));
}
void horseJob(Ped ped, Ped horse) {
    const char* act = "ride_horse";
    static const uint32_t dict = joaat("gameplay@vehicles@motorbike@in_seat@dirt_bike@default@front@normal@moving@base"), clip = joaat("sit_slow");
    const Extra hold(horse);
    vh::invoke<void>(id::TASK_STAND_STILL, horse, 30000);
    if (!walkToEnt(ped, act, horse, 2.0f, 30000) || !exists(horse)) return;
    if (!loadDict(dict)) return status(T3("The riding pose couldn't be loaded", "La pose du cavalier n'a pas pu être chargée", "Binici pozu yüklenemedi"), 5000);
    safe<void>(id::BLOCK_PED_CLEANUP_FOR_TIME, horse, 600.f);
    auto mount = [&] {
        safe<void>(id::ATTACH_ENTITY_TO_ENTITY, ped, horse, 42, vec(0.05f, -0.28f, 0.f), vec(0.f, 1.570796f, -1.570796f), FALSE, FALSE, FALSE, TRUE, 2);
        safe<void>(id::SET_ENTITY_NO_COLLISION_ENTITY, ped, horse, FALSE);
        loopClip(ped, dict, clip);
    };
    stopTask(ped);
    WAIT(100);
    mount();
    const Npc* m = findNpc(ped);
    const bool with = m && (m->resumeMode == Mode::Following || m->resumeMode == Mode::Bodyguard);  // il te suivait : le cheval aussi
    const uint64_t end = now() + (with ? 240000 : 90000);
    uint64_t next = 0, check = now() + 2000;
    int lost = 0;
    while (now() < end && onJob(ped, act) && alive(horse)) {
        if (now() >= next) {
            next = now() + 5000;
            const float d = flat(coords(horse), coords(me()));
            if (with && d > 6.f) vh::invoke<void>(id::TASK_GO_TO_ENTITY, horse, me(), -1, 4.f, d > 30.f ? 3.0f : d > 12.f ? 2.0f : 1.0f);
            else if (!with) next = end, vh::invoke<void>(id::TASK_WANDER_STANDARD, horse, 10.f, 10);
            vh::invoke<void>(id::SET_PED_KEEP_TASK, horse, TRUE);
        }
        if (now() >= check) {
            check = now() + 2000;
            if (!safe<bool>(id::IS_ENTITY_ATTACHED_TO_ENTITY, ped, horse)) {
                if (++lost > 3) break;
                mount();
            }
        }
        WAIT(100);
    }
    if (!exists(ped)) return;
    stopClip(ped, dict, clip);
    safe<void>(id::DETACH_ENTITY, ped, TRUE, TRUE);
    if (exists(horse)) {  // debout a gauche du cheval
        const Vector3 c = coords(horse), f = forwardOf(horse);
        Vector3 at = vec(c.x - f.y * 1.2f, c.y + f.x * 1.2f, c.z);
        at.z = groundZ(at, c.z - 1.f) + 1.0f;
        vh::invoke<void>(id::SET_ENTITY_COORDS_NO_OFFSET, ped, at, FALSE, FALSE, FALSE, 0.f);
    }
    if (!downed(ped)) stopTask(ped);
}

// ---------------------------------------------------------------------------------------------------------------
// Dormir : ecran noir, il est 8 h, vous etes en forme.
// ---------------------------------------------------------------------------------------------------------------
struct Sleep {
    uint64_t at = 0;
    Ped with;
    bool done = false;
} g_sleep;
void sleepTick(uint64_t t) {
    if (!g_sleep.at) return;
    const uint64_t age = t - g_sleep.at;
    if (age >= 1700 && !g_sleep.done) {
        g_sleep.done = true;
        safe<void>(id::ADVANCE_CLOCK_TIME_TO, 8, 0, 0);
        if (vh::invoke<int>(id::GET_CLOCK_HOURS) != 8) safe<void>(id::SET_CLOCK_TIME, 8, 0, 0, FALSE);
        healPed(me());
        if (alive(g_sleep.with)) healPed(g_sleep.with);
    }
    if (age >= 6000) {
        sayLater(g_sleep.with, "you and the player slept until 8 in the morning and just woke up");
        note(g_sleep.with, "you spent the night with the player and slept till morning");
        g_sleep = Sleep{};
        return;
    }
    const float a = age < 1500 ? float(age) / 1500.f : age < 4200 ? 1.f : 1.f - float(age - 4200) / 1800.f;
    drawRect(0.f, 0.f, 1.f, 1.f, uint32_t(std::clamp(a, 0.f, 1.f) * 255.f));
    if (a > 0.98f) drawTextFont("08:00", 0.5f, 0.46f, 0.06f, 0xFFFFFFFFu, 1, 4);
}

void buyCarJob(Ped ped, Vehicle v, int price) {
    const char* act = "buy_car";
    if (playerAboard(v)) {
        status(fmt(T3("%s buys your car for $%d: get out and it's a deal", "%s t'achète ta voiture %d $ : descends et c'est vendu", "%s arabanı %d $'a alıyor: in, anlaşma tamam"), nameOf(ped).c_str(), price), 8000);
        if (!waitFor(ped, act, 40000, [&] { return !playerAboard(v); })) return;
    }
    if (!exists(v)) return;
    payPlayer(nameOf(ped), price);
    vh::invoke<void>(id::SET_ENTITY_AS_MISSION_ENTITY, v, TRUE, TRUE);
    if (Npc* m = findNpc(ped)) m->ownCar = v, m->carModel = modelOf(v);
    note(ped, fmt("you bought the player's car for $%d", price));
    const Npc* m = findNpc(ped);
    if (m && (m->resumeMode == Mode::Following || m->resumeMode == Mode::Bodyguard)) return;  // il te suit : elle reste garee la
    if (!takeControls(ped, act, v, 45000)) return;
    WAIT(500);
    vh::invoke<void>(id::TASK_VEHICLE_DRIVE_WANDER, ped, v, 16.f, uint32_t(kCalmStyle), FALSE);
    if (Npc* k = findNpc(ped); k && onJob(ped, act)) endChain(*k, "parti avec la voiture", Mode::Gone);
}

// Celui de la remorque : le vehicule du PNJ, du joueur ou un vide, le plus pres d'elle.
Vehicle towerFor(const Scene& s, const Vehicle& trailer) {
    Vehicle best;
    float bd = 16.f;
    auto look = [&](const Vehicle& v) {
        if (!v.valid() || !exists(v) || v == trailer || isTrailer(v) || isRail(v) || vehKind(v) != Vk::Car) return;
        if (const float d = flat(coords(v), coords(trailer)); d < bd) bd = d, best = v;
    };
    if (s.wheel) look(s.veh);
    look(playersCar());
    for (const Vehicle& v : s.cars)
        if (emptyCar(v)) look(v);
    return best;
}

bool rideAct(Npc& n, const Act& r) {
    const std::string& a = r.name;
    const Ped ped = n.ped, p = me();
    const Scene& s = sceneOf(n);
    const char* noCar = T3("no vehicle nearby", "aucun véhicule à côté", "yakında araç yok");
    if (a == "fly") {
        const Vehicle v = heliNear(s);
        if (!v.valid()) return refuse(n, T3("no helicopter here", "pas d'hélico ici", "burada helikopter yok"));
        const std::string place = r.place;
        runJob(n, "fly", 1200000, [v, place](Ped ped) { flyJob(ped, v, place); });
        return true;
    }
    if (a == "drive_boat") {
        const Vehicle v = boatNear(s);
        if (!v.valid()) return refuse(n, T3("no boat here", "pas de bateau ici", "burada tekne yok"));
        const std::string place = r.place;
        runJob(n, "drive_boat", 1200000, [v, place](Ped ped) { sailJob(ped, v, place); });
        return true;
    }
    if (a == "parachute") {
        runJob(n, "parachute", 300000, [](Ped ped) { jumpJob(ped); });
        return true;
    }
    if (a == "honk") {
        safe<void>(id::PLAY_VEHICLE_HORN_FOR_DURATION, s.veh, 1200);
        return true;
    }
    if (a == "flash_lights") {
        const Vehicle v = s.veh;
        longJob([v] { flashJob(v); });
        return true;
    }
    if (a == "window_down" || a == "window_up") {
        for (int seat = -1; seat < 3; ++seat)
            if (seatPed(s.veh, seat) == ped) safe<void>(a == "window_down" ? id::ROLL_DOWN_WINDOW : id::ROLL_UP_WINDOW, s.veh, seat + 1);
        return true;
    }
    if (a == "blinkers") {
        const bool off = hasWord(r.place, {"off", "none", "stop"}), both = hasWord(r.place, {"hazard", "both", "warning"}) || r.place.empty();
        blinkers(s.veh, !off && (both || hasWord(r.place, {"left"})), !off && (both || hasWord(r.place, {"right"})));
        return true;
    }
    if (a == "pull_aside") {
        const Vehicle v = s.veh;
        longJob([ped, v] { asideJob(ped, v); });
        return true;
    }
    if (a == "ride_in_bed") {
        const Vehicle v = findVeh(s, 40.f, isPickup);
        std::vector<Ped> crew = {ped};
        for (const Npc& m : g_npcs)
            if (m.ped != ped && (m.mode == Mode::Following || m.mode == Mode::Bodyguard) && alive(m.ped) && !inVehicle(m.ped) && dist(coords(m.ped), s.pos) < 30.f) crew.push_back(m.ped);
        runJob(n, "ride_in_bed", 60000, [v, crew](Ped ped) { bedJob(ped, v, crew); });
        return true;
    }
    if (a == "bring_my_car") {
        const Vehicle v = playersCar();
        if (playerAboard(v)) return refuse(n, T3("you're already in it", "tu es déjà dedans", "zaten içindesin"));
        if (const Ped d = seatPed(v, -1); d.valid() && exists(d) && d != ped) return refuse(n, T3("someone else is driving it", "quelqu'un d'autre la conduit", "onu başkası kullanıyor"));
        runJob(n, "bring_my_car", 480000, [v](Ped ped) { bringCarJob(ped, v); });
        return true;
    }
    if (a == "shoot_from_heli") {
        std::vector<Ped> gunners;
        for (const Npc& m : g_npcs)
            if (alive(m.ped) && inVehicle(m.ped) && vehicleOf(m.ped) == s.veh && !isDriverOf(m.ped, s.veh)) gunners.push_back(m.ped);
        if (gunners.empty()) return refuse(n, T3("the pilot can't shoot while flying", "le pilote ne peut pas tirer en volant", "pilot uçarken ateş edemez"));
        Ped t = r.tgt >= 1 ? nearTarget(r.tgt) : Ped{};
        if (!t.valid() || !exists(t) || t == p) t = !s.foes.empty() ? s.foes.front() : s.wanted > 0 && !s.cops.empty() ? s.cops.front() : Ped{};
        if (!t.valid()) return refuse(n, T3("no enemy around", "pas d'ennemi autour", "etrafta düşman yok"));
        for (const Ped& g : gunners)
            if (Npc* m = findNpc(g)) m->fists = false, m->defend = true, armIfNeeded(g), engage(*m, t);
        return true;
    }
    if (a == "change_radio") {
        if (hasWord(r.place, {"off", "mute", "stop"})) safe<void>(id::TURN_PLAYER_RADIO_OFF, TRUE);
        else if (hasWord(r.place, {"on"})) safe<void>(id::TURN_PLAYER_RADIO_ON, TRUE);
        else safe<void>(id::SKIP_RADIO_FORWARD);
        return true;
    }
    if (a == "paint_car" || a == "tune_car" || a == "refuel") {
        const Vehicle v = pickCar(n, r, true);
        if (!v.valid() || !exists(v) || isTrailer(v) || dist(coords(v), s.pos) > 60.f) return refuse(n, noCar);
        if (a == "paint_car") {
            const Paint* c = paintNamed(r.place);
            if (!c) return refuse(n, T3("unknown color", "couleur inconnue", "bilinmeyen renk"));
            const int red = c->r, green = c->g, blue = c->b;
            runJob(n, "paint_car", 60000, [v, red, green, blue](Ped ped) {
                if (!walkTo(ped, "paint_car", besideCar(v), 1.6f, 30000) || !exists(v)) return;
                face(ped, coords(v), 800);
                WAIT(700);
                if (workFor(ped, "paint_car", 7000, "stand_clean_window", kKneel) && exists(v)) safe<void>(id::SET_VEHICLE_TINT_RGB, v, red, green, blue);
            });
            return true;
        }
        if (a == "tune_car") {
            const int part = hasWord(r.place, {"brake", "frein", "fren"}) ? 1 : hasWord(r.place, {"tire", "tyre", "pneu", "wheel", "lastik"}) ? 2 : 0;
            runJob(n, "tune_car", 75000, [v, part](Ped ped) {
                if (!walkTo(ped, "tune_car", part == 0 ? frontOf(v, sizeOf(modelOf(v)).y * 0.5f + 0.7f) : besideCar(v, 1.3f), 1.6f, 30000) || !exists(v)) return;
                face(ped, coords(v), 800);
                if (part == 0) safe<void>(id::SET_VEHICLE_DOOR_OPEN, v, 4, FALSE, FALSE);
                WAIT(900);
                const bool ok = workFor(ped, "tune_car", 9000, part == 0 ? "stand_wait" : kKneel, part == 0 ? "stand_wait" : kKneel);
                if (exists(v) && part == 0) safe<void>(id::SET_VEHICLE_DOOR_SHUT, v, 4, FALSE);
                if (!ok || !exists(v)) return;
                vh::invoke<void>(id::SET_ENTITY_AS_MISSION_ENTITY, v, TRUE, TRUE);
                if (part == 0) tunedCar(v).power = true, safe<void>(id::MODIFY_VEHICLE_TOP_SPEED, v, 18.f);
                else if (part == 1) tunedCar(v).brakes = true;
                else vh::invoke<void>(id::SET_VEHICLE_TYRES_CAN_BURST, v, FALSE);
                status(part == 0 ? T3("Engine tuned: more power and top speed", "Moteur préparé : plus de puissance et de vitesse", "Motor güçlendirildi: daha fazla güç ve hız")
                       : part == 1 ? T3("Brakes tuned: it stops shorter", "Freins renforcés : elle s'arrête plus court", "Frenler güçlendirildi: daha kısa mesafede durur")
                                   : T3("Bulletproof tires fitted", "Pneus increvables montés", "Kurşun geçirmez lastik takıldı"), 6000);
            });
            return true;
        }
        SpotHit pump;
        if (!nearestSpot(Spot::Pump, coords(v), 9.f, &pump)) return refuse(n, T3("the car isn't next to a pump", "la voiture n'est pas à côté d'une pompe", "araba pompanın yanında değil"));
        runJob(n, "refuel", 60000, [v](Ped ped) {
            if (!walkTo(ped, "refuel", besideCar(v, -1.2f), 1.7f, 30000) || !exists(v)) return;
            face(ped, coords(v), 700);
            WAIT(700);
            if (!workFor(ped, "refuel", 7000, "stand_wait", "stand_wait") || !exists(v)) return;
            safe<void>(id::SET_PETROL_LEVEL_FRACTION, v, 1.0f);
            status(T3("Full tank", "Plein fait", "Depo dolu"), 4000);
        });
        return true;
    }
    if (a == "hitch_trailer") {
        const Vehicle t = findVeh(s, 40.f, isTrailer), v = towerFor(s, t);
        if (!v.valid()) return refuse(n, T3("no vehicle next to the trailer to tow it", "aucun véhicule à côté de la remorque pour la tirer", "römorkun yanında onu çekecek araç yok"));
        runJob(n, "hitch_trailer", 50000, [v, t](Ped ped) {
            if (!inVehicle(ped)) {
                if (!walkToEnt(ped, "hitch_trailer", t, 4.5f, 25000)) return;
                face(ped, coords(t), 700);
                if (!workFor(ped, "hitch_trailer", 3500)) return;
            }
            if (!exists(v) || !exists(t)) return;
            safe<void>(id::ATTACH_VEHICLE_TO_TRAILER, v, t, 15.f);
            waitFor(ped, "hitch_trailer", 2500, [&] { return safe<bool>(id::IS_VEHICLE_ATTACHED_TO_TRAILER, v); });
            const bool ok = safe<bool>(id::IS_VEHICLE_ATTACHED_TO_TRAILER, v);
            status(ok ? T3("Trailer hitched", "Remorque attelée", "Römork bağlandı") : T3("This vehicle can't tow that trailer", "Ce véhicule ne peut pas tirer cette remorque", "Bu araç o römorku çekemez"), 5000);
        });
        return true;
    }
    if (a == "ride_horse") {
        const Ped horse = s.horses.front();
        runJob(n, "ride_horse", 300000, [horse](Ped ped) { horseJob(ped, horse); });
        return true;
    }
    if (a == "sleep_over") {
        if (s.wanted > 0 || !s.foes.empty()) return refuse(n, T3("not with people after you", "pas avec des gens à tes trousses", "peşinde birileri varken olmaz"));
        if (dist(s.pos, s.ppos) > 30.f) return refuse(n, T3("you're too far apart", "vous êtes trop loin l'un de l'autre", "birbirinizden çok uzaksınız"));
        if (s.in && n.home.empty()) tell(T3("%s pays for the room", "%s paie la chambre", "%s odayı ödüyor"), n.name, 5000);
        g_sleep = Sleep{now(), ped, false};
        return true;
    }
    if (a == "buy_car") {
        const Vehicle v = playersCar();
        if (dist(coords(v), s.pos) > 60.f) return refuse(n, T3("your car isn't here", "ta voiture n'est pas ici", "araban burada değil"));
        const int price = std::clamp(r.n > 0 ? r.n : 800, 50, 8000);
        runJob(n, "buy_car", 150000, [v, price](Ped ped) { buyCarJob(ped, v, price); });
        return true;
    }
    return false;
}

void rideActsTick(uint64_t t, bool slow) {
    tunedTick(t);
    sleepTick(t);
    if (!slow) return;
    g_tuned.erase(std::remove_if(g_tuned.begin(), g_tuned.end(), [](const Tuned& c) { return !exists(c.v); }), g_tuned.end());
    // dans la benne : une fois le joueur au volant, il descendra avec lui comme les autres
    g_bed.erase(std::remove_if(g_bed.begin(), g_bed.end(), [&](const BedRider& b) {
        Npc* m = findNpc(b.ped);
        if (!m || !exists(b.v) || !inVehicle(b.ped) || t > b.until) return true;
        if (!playerAboard(b.v)) return false;
        m->stayInCar = false;
        return true;
    }), g_bed.end());
}
