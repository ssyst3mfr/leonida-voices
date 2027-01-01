// Ce qui est possible ICI. Une action de here_acts.h ne se fait que si ce qu'il lui faut est vraiment la : une table de cartes, un
// panier, un helico, quelqu'un a terre, un role de flic... whyNot() est le seul juge : il sert a la fois a dire a l'IA ce que le PNJ
// peut faire en plus maintenant (hereLine) et a refuser l'action si l'IA la demande quand meme (applyOne). Inclus apres more.inc.

#include "spots.inc"  // ou sont les objets fixes de la vraie carte (tools/gen_spots.py)

void shadowText(const std::string& s, float x, float y, float size, uint32_t c, int align, int font, float a);  // voices.cpp

// ---------------------------------------------------------------------------------------------------------------
// Modeles et vehicules
// ---------------------------------------------------------------------------------------------------------------
// Cle d'un modele du jeu : les 64 premiers bits de MurmurHash3_x64_128 (graine 0) de son nom en minuscules.
uint64_t modelKey(const char* name) {
    auto rot = [](uint64_t x, int r) { return (x << r) | (x >> (64 - r)); };
    auto mix = [](uint64_t k) {
        k ^= k >> 33, k *= 0xff51afd7ed558ccdull, k ^= k >> 33, k *= 0xc4ceb9fe1a85ec53ull;
        return k ^ (k >> 33);
    };
    const uint64_t c1 = 0x87c37b91114253d5ull, c2 = 0x4cf5ad432745937full;
    const size_t len = strlen(name);
    uint64_t h1 = 0, h2 = 0;
    size_t i = 0;
    for (; i + 16 <= len; i += 16) {
        uint64_t k1, k2;
        memcpy(&k1, name + i, 8), memcpy(&k2, name + i + 8, 8);
        k1 *= c1, k1 = rot(k1, 31), k1 *= c2, h1 ^= k1, h1 = rot(h1, 27) + h2, h1 = h1 * 5 + 0x52dce729;
        k2 *= c2, k2 = rot(k2, 33), k2 *= c1, h2 ^= k2, h2 = rot(h2, 31) + h1, h2 = h2 * 5 + 0x38495ab5;
    }
    uint8_t tail[16] = {};
    memcpy(tail, name + i, len - i);
    uint64_t k1, k2;
    memcpy(&k1, tail, 8), memcpy(&k2, tail + 8, 8);
    if (len - i > 8) k2 *= c2, k2 = rot(k2, 33), k2 *= c1, h2 ^= k2;
    if (len - i > 0) k1 *= c1, k1 = rot(k1, 31), k1 *= c2, h1 ^= k1;
    h1 ^= len, h2 ^= len, h1 += h2, h2 += h1;
    h1 = mix(h1), h2 = mix(h2);
    return h1 + h2;
}

std::vector<uint64_t> keysOf(std::initializer_list<const char*> names) {
    std::vector<uint64_t> k;
    for (const char* n : names) k.push_back(modelKey(n));
    return k;
}
uint64_t modelOf(const Entity& e) { return vh::invoke<uint64_t>(id::GET_ENTITY_MODEL, e); }
bool isOneOf(const Entity& e, const std::vector<uint64_t>& keys) { return exists(e) && std::find(keys.begin(), keys.end(), modelOf(e)) != keys.end(); }

enum class Vk { None, Car, Bike, Quad, Boat, Heli, Plane };
Vk vehKind(const Vehicle& v) {
    if (!exists(v)) return Vk::None;
    static std::unordered_map<uint64_t, Vk> seen;
    const uint64_t m = modelOf(v);  // la cle entiere (64 bits) : le jeu ne reconnait pas les 32 premiers
    if (auto it = seen.find(m); it != seen.end()) return it->second;
    const Vk k = safe<bool>(id::IS_THIS_MODEL_A_HELI, m)       ? Vk::Heli
                 : safe<bool>(id::IS_THIS_MODEL_A_PLANE, m)    ? Vk::Plane
                 : safe<bool>(id::IS_THIS_MODEL_A_BOAT, m)     ? Vk::Boat
                 : safe<bool>(id::IS_THIS_MODEL_A_BIKE, m)     ? Vk::Bike
                 : safe<bool>(id::IS_THIS_MODEL_A_QUADBIKE, m) ? Vk::Quad
                                                               : Vk::Car;
    return seen[m] = k;
}
bool isPickup(const Vehicle& v) {
    static const auto k = keysOf({"bison", "bison1800", "bison3800", "bison900", "bison4", "bobcatxl", "caracara4x4", "contender", "declasse500", "ganado",
                                  "guardiantx2", "kamacho", "marshall", "montagnepu", "picador", "rebel", "reclaimer", "riata", "sandking_4dr",
                                  "sandkingxt", "walton", "yosemite", "yosemite1500"});
    return isOneOf(v, k);
}
bool isTrailer(const Vehicle& v) {
    static const auto k = keysOf({"baletrailer", "graintrailer", "quadtrailer", "traileradvert", "trailerbaggage1", "trailerbaggage2", "trailerboats1",
                                  "trailerboats2", "trailerboats3", "trailerboats4", "trailerboats5", "trailerbox", "trailercar", "trailerfood",
                                  "trailerfuel", "trailergenerator", "trailergooseneck", "trailerjetfuel", "trailerlivestock", "trailermotorbike",
                                  "trailers", "trailersmall", "trailersmoker", "trailertip", "traileruld1", "traileruld2", "trailerwyman"});
    return isOneOf(v, k);
}
bool isRail(const Vehicle& v) {
    static const auto k = keysOf({"airmule", "freight", "freightcar", "freightgrain", "freighttrailer", "metromule", "metrotrain2", "tankercar", "train", "traincar2"});
    return isOneOf(v, k);
}
bool isArmored(const Vehicle& v) {
    static const auto k = keysOf({"stockade"});
    return isOneOf(v, k);
}
bool isHorse(const Ped& p) {
    static const auto k = keysOf({"crm_horse_generic_m_00", "crm_horse_m_00", "crm_horse_quarter_m_00"});
    return isOneOf(p, k);
}
// Voiture de service (gyrophare) : police d'apres le jeu, sinon ambulance ou pompiers.
bool isService(const Vehicle& v) {
    static const auto k = keysOf({"ambulance", "ambulance2", "firetruk2", "riot", "polmav"});
    return exists(v) && (safe<bool>(id::IS_LAW_ENFORCEMENT_VEHICLE, v) || isOneOf(v, k));
}
bool emptyCar(const Vehicle& v) {
    if (!exists(v) || isTrailer(v) || isRail(v)) return false;
    for (int s = -1; s < 3; ++s)
        if (const Ped d = seatPed(v, s); d.valid() && exists(d)) return false;
    return true;
}

// ---------------------------------------------------------------------------------------------------------------
// Objets fixes de la carte
// ---------------------------------------------------------------------------------------------------------------
struct SpotHit {
    Vector3 at{};
    float h = 0.f;        // degres
    bool inside = false;  // dans un interieur
    float d = 1e9f;
};

bool indoors(const Entity& e) { return vh::invoke<int>(id::GET_INTERIOR_FROM_ENTITY, e) != 0; }

// L'objet de ce genre le plus proche. inside : 1 dans un interieur seulement, 0 dehors seulement, -1 les deux.
bool nearestSpot(Spot k, Vector3 from, float radius, SpotHit* out, int inside = -1, const std::function<bool(Vector3)>& fits = {}) {
    // du sol de l'objet au milieu du corps d'une personne (1 m) ; les cameras et le cercle des paniers sont en hauteur
    const float lo = k == Spot::Cctv ? -3.f : k == Spot::Hoop ? 0.8f : -2.4f, hi = k == Spot::Cctv ? 10.f : k == Spot::Hoop ? 3.6f : 1.7f;
    SpotHit best;
    best.d = radius;
    bool ok = false;
    for (int i = kSpotStart[int(k)], end = kSpotStart[int(k) + 1]; i < end; ++i) {
        const SpotPos& s = kSpots[i];
        const float dx = float(s.x) * 0.1f - from.x, dy = float(s.y) * 0.1f - from.y, dz = float(s.z) * 0.1f - from.z;
        if (std::fabs(dx) > radius || std::fabs(dy) > radius || dz < lo || dz > hi) continue;
        const bool in = s.h >= 1000;
        if (inside >= 0 && in != (inside == 1)) continue;
        const float d = std::sqrt(dx * dx + dy * dy);
        if (d >= best.d || (fits && !fits(vec(from.x + dx, from.y + dy, from.z + dz)))) continue;
        best.d = d, best.inside = in, best.h = float(s.h % 1000), best.at = vec(from.x + dx, from.y + dy, from.z + dz);
        ok = true;
    }
    if (ok && out) *out = best;
    return ok;
}

// ---------------------------------------------------------------------------------------------------------------
// Directions : les caps de GTA VI sont en radians (HelpMe) ; on le verifie sur le joueur plutot que de le supposer.
// ---------------------------------------------------------------------------------------------------------------
bool capsInRadians() {
    static int known = -1;
    if (known >= 0) return known == 1;
    const Ped p = me();
    const Vector3 f = vh::invoke<Vector3>(id::GET_ENTITY_FORWARD_VECTOR, p);
    const float h = vh::invoke<float>(id::GET_ENTITY_HEADING, p), rad = std::atan2(-f.x, f.y);
    const bool isRad = std::fabs(h) <= 6.3f && angleGap(h, rad) < 0.3f;
    if (std::fabs(rad) > 0.5f) known = isRad ? 1 : 0;  // plein nord : 0 dans les deux unites, on ne conclut pas
    return isRad;
}
float capDeg(float deg) {  // degres -> l'unite du jeu
    deg = std::fmod(deg + 720.f, 360.f);
    return capsInRadians() ? deg * 0.01745329f : deg;
}
float capTo(Vector3 a, Vector3 b) { return capDeg(std::atan2(-(b.x - a.x), b.y - a.y) * 57.29578f); }
Vector3 dirOf(float deg) { return vec(-std::sin(deg * 0.01745329f), std::cos(deg * 0.01745329f), 0.f); }
Vector3 frontOf(const Entity& e, float ahead, float up = 0.f) {
    const Vector3 c = coords(e), f = vh::invoke<Vector3>(id::GET_ENTITY_FORWARD_VECTOR, e);
    return vec(c.x + f.x * ahead, c.y + f.y * ahead, c.z + up);
}

// Premier mur entre deux points.
bool probeWall(Vector3 from, Vector3 to, const Entity& skip, Vector3* at, Vector3* normal = nullptr) {
    const int h = safe<int>(id::START_EXPENSIVE_SYNCHRONOUS_SHAPE_TEST_LOS_PROBE, from, to, 1, skip, 7);
    if (!h) return false;
    alignas(16) uint64_t hit[2] = {};
    alignas(16) float end[4] = {}, n[4] = {};
    alignas(16) uint64_t ent[2] = {};
    safe<int>(id::GET_SHAPE_TEST_RESULT, h, reinterpret_cast<uint64_t>(hit), reinterpret_cast<uint64_t>(end), reinterpret_cast<uint64_t>(n),
              reinterpret_cast<uint64_t>(ent), FALSE);
    if (!(uint32_t(hit[0]) & 0xFF) || !std::isfinite(end[0]) || std::fabs(n[2]) > 0.4f) return false;  // une pente n'est pas un mur
    if (at) *at = vec(end[0], end[1], end[2]);
    if (normal) *normal = vec(n[0], n[1], n[2]);
    return true;
}
bool wallAhead(const Ped& ped, float range, Vector3* at, Vector3* normal = nullptr) {  // devant lui
    const Vector3 c = coords(ped);
    return probeWall(vec(c.x, c.y, c.z + 0.4f), frontOf(ped, range, 0.4f), ped, at, normal);
}

// ---------------------------------------------------------------------------------------------------------------
// Ce qu'il y a autour du PNJ (garde 1,5 s : lu a chaque question et a chaque action)
// ---------------------------------------------------------------------------------------------------------------
struct Scene {
    uint64_t at = 0;
    Ped ped;
    Vector3 pos{}, ppos{};
    bool in = false;                     // dans un interieur
    Vehicle veh, pveh;                   // ou ils sont assis
    bool wheel = false, pwheel = false;  // au volant
    std::string group;
    uint32_t gid = 0;
    bool cop = false, gang = false, crook = false;
    int wanted = 0;
    std::vector<Ped> people;                                // debout, a 40 m, du plus proche au plus loin
    std::vector<Ped> cops, hurt, bodies, cuffed, gangs, foes, horses;
    std::vector<Vehicle> cars;                              // a 60 m, sans la sienne
};
Scene g_scene;

bool isGang(const std::string& g) { return g.find("GANG") != std::string::npos || g.find("MAFIA") != std::string::npos || g == "DEALER"; }
int maxHp(const Ped& p) { return std::max(1, vh::invoke<int>(id::GET_ENTITY_MAX_HEALTH, p, FALSE)); }

const Scene& sceneOf(const Npc& n, bool fresh = false) {
    Scene& s = g_scene;
    if (!fresh && s.ped == n.ped && now() - s.at < 1500) return s;
    s = Scene{};
    s.at = now(), s.ped = n.ped;
    const Ped p = me();
    s.pos = coords(n.ped), s.ppos = coords(p);
    s.in = indoors(n.ped);
    if (inVehicle(n.ped)) s.veh = vehicleOf(n.ped), s.wheel = isDriverOf(n.ped, s.veh);
    if (inVehicle(p)) s.pveh = vehicleOf(p), s.pwheel = isDriverOf(p, s.pveh);
    s.group = groupOf(n.ped);
    s.gid = vh::invoke<uint32_t>(id::GET_PED_RELATIONSHIP_GROUP_HASH, n.ped);
    s.cop = isCop(s.group) || n.role.find("cop") != std::string::npos || n.role.find("police") != std::string::npos;
    s.gang = !s.cop && isGang(s.group);
    s.crook = !s.cop && (s.gang || hasWord(n.role, {"gang", "dealer", "thug", "criminal", "junkie", "biker", "hustler", "tweaker"}) ||
                         hasWord(n.bio, {"dealer", "gang", "smuggl", "arms", "hustl", "crim", "fence"}));
    s.wanted = vh::invoke<int>(id::GET_PLAYER_WANTED_LEVEL, p);
    struct Near {
        float d;
        Ped p;
    };
    std::vector<Near> all;
    for (const Ped& o : nearbyPeds(n.ped))
        if (o != p && exists(o)) {
            const float d = dist(s.pos, coords(o));
            if (d < 100.f) all.push_back({d, o});
        }
    std::sort(all.begin(), all.end(), [](const Near& a, const Near& b) { return a.d < b.d; });
    if (all.size() > 80) all.resize(80);
    for (const Near& o : all) {
        if (!vh::invoke<bool>(id::IS_PED_HUMAN, o.p)) {
            if (o.d < 40.f && alive(o.p) && isHorse(o.p)) s.horses.push_back(o.p);
            continue;
        }
        if (protectedPed(o.p)) continue;
        if (downed(o.p)) {
            if (o.d < 40.f) s.hurt.push_back(o.p);
            if (o.d < 30.f && !alive(o.p)) s.bodies.push_back(o.p);
            continue;
        }
        if (o.d < 40.f) s.people.push_back(o.p);
        const std::string g = groupOf(o.p);
        if (o.d < 60.f && isCop(g)) s.cops.push_back(o.p);
        if (o.d < 60.f && safe<bool>(id::IS_PED_CUFFED, o.p)) s.cuffed.push_back(o.p);
        if (o.d < 80.f && isGang(g) && vh::invoke<uint32_t>(id::GET_PED_RELATIONSHIP_GROUP_HASH, o.p) != s.gid) s.gangs.push_back(o.p);
        if (vh::invoke<bool>(id::IS_PED_IN_COMBAT, o.p, p)) s.foes.push_back(o.p);
    }
    std::vector<std::pair<float, Vehicle>> cars;
    for (const Vehicle& v : nearbyVehicles(n.ped))
        if (exists(v) && v != s.veh) {
            const float d = dist(s.pos, coords(v));
            if (d < 60.f) cars.push_back({d, v});
        }
    std::sort(cars.begin(), cars.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    for (const auto& c : cars) s.cars.push_back(c.second);
    return s;
}

// Vehicule de ce genre a portee (le sien, celui du joueur, puis les plus proches).
Vehicle findVeh(const Scene& s, float range, const std::function<bool(const Vehicle&)>& ok) {
    if (s.veh.valid() && ok(s.veh)) return s.veh;
    if (s.pveh.valid() && dist(s.pos, coords(s.pveh)) < range && ok(s.pveh)) return s.pveh;
    for (const Vehicle& v : s.cars)
        if (dist(s.pos, coords(v)) < range && ok(v)) return v;
    return Vehicle{};
}
// Personne d'autre que lui ou le joueur aux commandes.
bool freeToPilot(const Scene& s, const Vehicle& v) {
    const Ped d = seatPed(v, -1);
    return !d.valid() || !exists(d) || d == s.ped || d == me();
}
Vehicle heliNear(const Scene& s) {  // le sien, celui du joueur, ou un vide pose a cote
    return findVeh(s, 60.f, [&](const Vehicle& v) {
        return vehKind(v) == Vk::Heli && freeToPilot(s, v) && safe<bool>(id::IS_VEHICLE_DRIVEABLE, v, FALSE, FALSE) &&
               (v == s.veh || safe<float>(id::GET_ENTITY_HEIGHT_ABOVE_GROUND, v, FALSE) < 5.f);
    });
}
Vehicle boatNear(const Scene& s) {  // sur l'eau : pas ceux qui sont sur une remorque
    return findVeh(s, 60.f, [&](const Vehicle& v) { return vehKind(v) == Vk::Boat && freeToPilot(s, v) && safe<bool>(id::IS_ENTITY_IN_WATER, v); });
}
bool flying(const Vehicle& v) { const Vk k = vehKind(v); return k == Vk::Heli || k == Vk::Plane; }

Vehicle playersCar() {  // la derniere voiture du joueur
    const Ped p = me();
    if (inVehicle(p)) return vehicleOf(p);
    const Vehicle v = vh::invoke<Entity>(id::GET_PLAYERS_LAST_VEHICLE);
    return v.valid() && exists(v) && !isRail(v) ? v : Vehicle{};
}

// Le commercant : la personne la plus proche de cette caisse.
Ped clerkAt(const Scene& s, Vector3 till) {
    Ped best;
    float bd = 5.f;
    for (const Ped& o : s.people)
        if (const float d = dist(coords(o), till); d < bd && !inVehicle(o)) bd = d, best = o;
    return best;
}

// Otage ou personne enlevee : une seule a la fois (acts_fight.inc).
struct Captive {
    Ped ped, by;            // by : le PNJ qui l'a prise
    std::string name;
    uint64_t since = 0;
    bool held = false;      // tenue devant lui (take_hostage) ; sinon dans la voiture (kidnap)
    int ransom = 0;         // rancon demandee
    Vector3 drop{};
    uint64_t dropUntil = 0;
} g_captive;
bool captiveThere() { return g_captive.ped.valid() && alive(g_captive.ped); }

bool outfitReady();  // outfit.inc : les vetements du jeu sont accessibles
bool masksKnown();
bool lightsReady();  // acts_crime.inc : ViceHook sait eteindre les lumieres
bool chuteReady();   // acts_ride.inc : le jeu sait donner un parachute
bool hasBag(const Ped& p);  // acts_crime.inc : il porte le sac d'un braquage
int g_dirty = 0;            // argent de braquage pas encore blanchi : un flic qui te fouille le saisit

// ---------------------------------------------------------------------------------------------------------------
// Le juge : nullptr si la condition est remplie, sinon ce qui manque (affiche au joueur)
// ---------------------------------------------------------------------------------------------------------------
const char* missing(const Scene& s, const Npc& n, const std::string& need) {
    auto spot = [&](Spot k, float r, bool sameSide) { return nearestSpot(k, s.pos, r, nullptr, sameSide ? int(s.in) : -1); };
    const auto is = [&](const char* w) { return need == w; };
    // --- lui et le joueur
    if (is("foot")) return !s.veh.valid() ? nullptr : T3("not from inside a vehicle", "pas depuis un véhicule", "araç içinden olmaz");
    if (is("pfoot")) return !s.pveh.valid() ? nullptr : T3("you have to be on foot", "tu dois être à pied", "yaya olmalısın");
    if (is("out")) return !s.in ? nullptr : T3("only outdoors", "seulement dehors", "sadece dışarıda");
    if (is("cop")) return s.cop ? nullptr : T3("only a police officer can", "il faut être policier", "bunu sadece polis yapabilir");
    if (is("nocop")) return !s.cop ? nullptr : T3("a police officer won't do that", "un policier ne fait pas ça", "polis bunu yapmaz");
    if (is("gang")) return s.gang || n.nemesis || !s.foes.empty() ? nullptr : T3("not in a gang", "pas dans un gang", "bir çetede değil");
    if (is("dealer")) return s.crook ? nullptr : T3("not an arms dealer", "pas un vendeur d'armes", "silah satıcısı değil");
    if (is("man") || is("woman")) return n.male == is("man") ? nullptr : T3("not their thing", "ce n'est pas son truc", "ona göre değil");
    if (is("armed")) return vh::invoke<bool>(id::IS_PED_ARMED, n.ped, 7) ? nullptr : T3("no weapon", "pas d'arme", "silahı yok");
    if (is("job")) return !n.job.empty() ? nullptr : T3("doesn't work for you", "ne travaille pas pour toi", "senin için çalışmıyor");
    if (is("nojob") || is("nostory")) {  // un personnage du scenario garde sa vie
        if (n.named) return T3("they have their own story", "ce personnage a sa propre histoire", "bu karakterin kendi hikayesi var");
        return is("nostory") || (n.job.empty() && !s.cop) ? nullptr : T3("already has a job", "a déjà un travail", "zaten bir işi var");
    }
    if (is("mask")) return outfitReady() && masksKnown() ? nullptr : T3("no mask to put on", "pas de masque à mettre", "takacak maske yok");
    if (is("dress")) return outfitReady() ? nullptr : T3("clothes can't be changed right now", "impossible de changer de tenue maintenant", "şu an kıyafet değiştirilemiyor");
    if (is("lights")) return lightsReady() ? nullptr : T3("this ViceHook version can't switch the lights off", "cette version de ViceHook ne sait pas éteindre les lumières", "bu ViceHook sürümü ışıkları kapatamıyor");
    if (is("dirty")) return g_dirty > 0 ? nullptr : T3("you have no dirty money", "tu n'as pas d'argent sale", "kara paran yok");
    if (is("bag")) return hasBag(n.ped) ? nullptr : T3("no bag to carry", "pas de sac à porter", "taşıyacak çanta yok");
    // --- les gens
    const char* few = T3("not enough people around", "pas assez de monde autour", "etrafta yeterince insan yok");
    if (is("who")) return !s.people.empty() ? nullptr : T3("nobody around", "personne autour", "etrafta kimse yok");
    if (need.rfind("crowd", 0) == 0) return int(s.people.size()) >= need[5] - '0' ? nullptr : few;
    if (is("law")) return s.wanted > 0 || !s.cops.empty() ? nullptr : T3("no police around", "pas de police dans le coin", "etrafta polis yok");
    if (is("threat") || is("enemies")) return !s.foes.empty() ? nullptr : T3("no enemy around", "pas d'ennemi autour", "etrafta düşman yok");
    if (is("hideout") || is("othergang")) return s.gangs.size() >= (is("hideout") ? 2u : 1u) ? nullptr : T3("no gang here", "pas de gang ici", "burada çete yok");
    if (is("cuffed")) return !s.cuffed.empty() ? nullptr : T3("nobody under arrest here", "personne n'est arrêté ici", "burada tutuklu kimse yok");
    if (is("bail")) return !s.cuffed.empty() || (s.wanted >= 1 && s.wanted <= 2) ? nullptr : T3("nobody under arrest here", "personne n'est arrêté ici", "burada tutuklu kimse yok");
    const bool self = captiveThere() && g_captive.ped == n.ped && g_captive.by == me();  // il est l'otage du joueur
    if (is("hostage")) return self ? nullptr : T3("not your hostage", "pas ton otage", "rehinen değil");
    if (is("nothostage")) return !self ? nullptr : T3("already your hostage", "déjà ton otage", "zaten rehinen");
    if (is("captive")) return captiveThere() ? nullptr : T3("nobody is held captive", "personne n'est retenu", "tutulan kimse yok");
    if (is("hurt")) return !s.hurt.empty() || hp(me()) * 10 < maxHp(me()) * 7 ? nullptr : T3("nobody is hurt", "personne n'est blessé", "yaralı kimse yok");
    if (is("down")) return !s.hurt.empty() ? nullptr : T3("nobody is down", "personne n'est à terre", "yerde kimse yok");
    if (is("bodies")) return !s.bodies.empty() ? nullptr : T3("no body around", "pas de corps ici", "burada ceset yok");
    if (is("clerk")) {
        SpotHit t;
        return nearestSpot(Spot::Till, s.pos, 40.f, &t) && clerkAt(s, t.at).valid() ? nullptr : T3("no shopkeeper here", "pas de vendeur ici", "burada satıcı yok");
    }
    // --- les vehicules
    const char* noCar = T3("no vehicle nearby", "aucun véhicule à côté", "yakında araç yok");
    if (is("anycar")) return findVeh(s, 40.f, [](const Vehicle& v) { return !isTrailer(v) && !isRail(v); }).valid() ? nullptr : noCar;
    if (is("parked") || is("parked2")) {
        int c = 0;
        for (const Vehicle& v : s.cars) c += dist(s.pos, coords(v)) < 40.f && emptyCar(v);
        return c >= (is("parked") ? 1 : 2) ? nullptr : T3("no parked car nearby", "pas de voiture garée à côté", "yakında park etmiş araba yok");
    }
    if (is("carseat"))
        return findVeh(s, 40.f, [](const Vehicle& v) { return vehKind(v) == Vk::Car && !isTrailer(v) && !isRail(v) && freePassengerSeat(v) >= 0; }).valid() ? nullptr : noCar;
    if (is("moving")) {
        for (const Vehicle& v : s.cars)
            if (const Ped d = seatPed(v, -1); d.valid() && exists(d) && d != me() && !protectedPed(d) && !isRail(v) && !isCop(groupOf(d))) return nullptr;
        return T3("no driver to stop here", "pas de conducteur à arrêter ici", "burada durdurulacak sürücü yok");
    }
    if (is("truck")) return findVeh(s, 80.f, isArmored).valid() ? nullptr : T3("no armored truck here", "pas de fourgon blindé ici", "burada zırhlı araç yok");
    if (is("heli")) return heliNear(s).valid() ? nullptr : T3("no helicopter here", "pas d'hélico ici", "burada helikopter yok");
    if (is("boat")) return boatNear(s).valid() ? nullptr : T3("no boat here", "pas de bateau ici", "burada tekne yok");
    if (is("pickup")) return findVeh(s, 40.f, isPickup).valid() ? nullptr : T3("no pickup here", "pas de pick-up ici", "burada pikap yok");
    if (is("trailer")) return findVeh(s, 40.f, isTrailer).valid() ? nullptr : T3("no trailer here", "pas de remorque ici", "burada römork yok");
    if (is("horse")) return !s.horses.empty() ? nullptr : T3("no horse here", "pas de cheval ici", "burada at yok");
    if (is("mycar")) {
        const Vehicle v = playersCar();
        const Vk k = vehKind(v);
        return (k == Vk::Car || k == Vk::Bike || k == Vk::Quad) && !isTrailer(v) && safe<bool>(id::IS_VEHICLE_DRIVEABLE, v, FALSE, FALSE) ? nullptr
                                                                                                                      : T3("you have no car", "tu n'as pas de voiture", "araban yok");
    }
    if (is("wheel")) return s.wheel && !flying(s.veh) ? nullptr : T3("not at the wheel", "pas au volant", "direksiyonda değil");
    if (is("incar")) return s.veh.valid() && !flying(s.veh) && vehKind(s.veh) == Vk::Car ? nullptr : T3("not in a car", "pas en voiture", "arabada değil");
    if (is("service")) return s.wheel && isService(s.veh) ? nullptr : T3("not at the wheel of a service vehicle", "pas au volant d'un véhicule de service", "görev aracının direksiyonunda değil");
    if (is("pwheel")) return s.pwheel && !s.veh.valid() && freePassengerSeat(s.pveh) >= 0 && dist(s.pos, s.ppos) < 40.f ? nullptr
                                 : T3("you're not driving a car with a free seat", "tu n'es pas au volant avec une place libre", "boş yeri olan bir araç kullanmıyorsun");
    if (is("inheli")) {
        if (!s.veh.valid() || vehKind(s.veh) != Vk::Heli) return T3("not in a helicopter", "pas dans un hélico", "helikopterde değil");
        for (const Npc& m : g_npcs)  // celui qui pilote ne tire pas : lui, ou un autre des tiens a bord
            if (alive(m.ped) && inVehicle(m.ped) && vehicleOf(m.ped) == s.veh && !isDriverOf(m.ped, s.veh)) return nullptr;
        return T3("the pilot can't shoot while flying", "le pilote ne peut pas tirer en volant", "pilot uçarken ateş edemez");
    }
    if (is("high")) return s.veh.valid() && flying(s.veh) && chuteReady() && safe<float>(id::GET_ENTITY_HEIGHT_ABOVE_GROUND, s.veh, FALSE) > 45.f ? nullptr
                               : T3("not high enough in the air", "pas assez haut dans les airs", "yeterince yüksekte değil");
    if (is("radio")) return s.veh.valid() && s.veh == s.pveh && safe<bool>(id::DOES_PLAYER_VEH_HAVE_RADIO) ? nullptr : T3("no radio here", "pas de radio ici", "burada radyo yok");
    // --- l'endroit
    if (is("road")) return flat(roadNear(s.pos, s.pos.z), s.pos) < 25.f && !s.in ? nullptr : T3("no road here", "pas de route ici", "burada yol yok");
    if (is("wall")) return wallAhead(n.ped, 6.f, nullptr) ? nullptr : T3("no wall in front", "pas de mur devant", "önünde duvar yok");
    if (is("strike")) {
        if (s.in) return T3("only outdoors", "seulement dehors", "sadece dışarıda");
        Vector3 w;
        if (waypoint(&w) && flat(w, s.ppos) < 300.f && flat(w, s.ppos) > 25.f) return nullptr;
        for (const Ped& o : s.people)
            if (dist(coords(o), s.ppos) > 25.f) return nullptr;
        return T3("put a marker on the map, 25 to 300 m away", "mets un repère sur la carte, entre 25 et 300 m", "haritaya 25 ile 300 m arasında bir işaret koy");
    }
    if (is("fire")) return safe<int>(id::GET_NUMBER_OF_FIRES_IN_RANGE, s.pos, 40.f) > 0 ? nullptr : T3("no fire here", "pas de feu ici", "burada yangın yok");
    if (is("house")) return s.in && !spot(Spot::Till, 25.f, true) && (spot(Spot::Bed, 25.f, true) || spot(Spot::TvSeat, 25.f, true) || spot(Spot::Grill, 20.f, true)) ? nullptr : T3("not inside a home", "pas dans un logement", "bir evin içinde değil");
    if (is("news")) return !recentEvents(s.pos).empty() || s.wanted > 0 ? nullptr : T3("nothing has happened here", "il ne s'est rien passé ici", "burada bir şey olmadı");
    if (is("bed")) {
        const bool parkedCar = s.pveh.valid() && vh::invoke<float>(id::GET_ENTITY_SPEED, s.pveh) < 0.5f && vehKind(s.pveh) == Vk::Car;
        return parkedCar || spot(Spot::Bed, 25.f, true) ? nullptr : T3("no bed and no parked car to sleep in", "pas de lit ni de voiture garée pour dormir", "uyuyacak yatak ya da park etmiş araba yok");
    }
    if (is("sun")) {
        const int h = vh::invoke<int>(id::GET_CLOCK_HOURS);
        if (h < 8 || h > 18 || vh::invoke<float>(id::GET_RAIN_LEVEL) > 0.05f) return T3("no sun right now", "pas de soleil maintenant", "şu an güneş yok");
        return !s.in && (spot(Spot::Lounger, 30.f, true) || spot(Spot::Pool, 40.f, true)) ? nullptr : T3("no pool or sunbeds here", "ni piscine ni transats ici", "burada havuz ya da şezlong yok");
    }
    struct Place {
        const char* need;
        Spot kind;
        float reach;
        bool sameSide;  // il doit etre du meme cote des murs que l'objet
        const char *en, *fr, *tr;
    };
    static const Place kPlaces[] = {
        {"shop", Spot::Till, 40.f, false, "no shop here", "pas de magasin ici", "burada dükkan yok"},
        {"counter", Spot::Till, 10.f, true, "not at a shop counter", "pas à un comptoir de magasin", "bir dükkan tezgahında değil"},
        {"safe", Spot::Safe, 20.f, false, "no safe here", "pas de coffre-fort ici", "burada kasa yok"},
        {"cctv", Spot::Cctv, 45.f, false, "no security camera here", "pas de caméra de surveillance ici", "burada güvenlik kamerası yok"},
        {"elec", Spot::Elec, 45.f, true, "no electrical box here", "pas de boîtier électrique ici", "burada elektrik kutusu yok"},
        {"atm", Spot::Atm, 25.f, false, "no ATM here", "pas de distributeur ici", "burada ATM yok"},
        {"pump", Spot::Pump, 25.f, true, "no gas pump here", "pas de pompe à essence ici", "burada benzin pompası yok"},
        {"weed", Spot::Weed, 30.f, false, "no plantation here", "pas de plantation ici", "burada ekim alanı yok"},
        {"grill", Spot::Grill, 25.f, true, "no kitchen or grill here", "pas de cuisine ni de barbecue ici", "burada mutfak ya da ızgara yok"},
        {"plants", Spot::Garden, 30.f, true, "no garden here", "pas de jardin ici", "burada bahçe yok"},
        {"site", Spot::Site, 35.f, true, "no building site here", "pas de chantier ici", "burada şantiye yok"},
        {"seat", Spot::Chair, 25.f, true, "no chair here", "pas de chaise ici", "burada sandalye yok"},
        {"tv", Spot::TvSeat, 15.f, true, "no TV here", "pas de télé ici", "burada televizyon yok"},
        {"shelves", Spot::Shelf, 20.f, true, "no shelves here", "pas d'étagères ici", "burada raf yok"},
        {"pool", Spot::Pool, 40.f, true, "no swimming pool here", "pas de piscine ici", "burada havuz yok"},
        {"window", Spot::Mannequin, 25.f, false, "no shop window here", "pas de vitrine ici", "burada vitrin yok"},
        {"gym", Spot::Gym, 25.f, true, "no gym equipment here", "pas d'appareils de sport ici", "burada spor aleti yok"},
        {"hoop", Spot::Hoop, 35.f, true, "no basketball hoop here", "pas de panier de basket ici", "burada basket potası yok"},
        {"cards", Spot::Cards, 20.f, true, "no card table here", "pas de table de cartes ici", "burada kart masası yok"},
    };
    for (const Place& p : kPlaces)
        if (is(p.need)) return spot(p.kind, p.reach, p.sameSide) ? nullptr : T3(p.en, p.fr, p.tr);
    if (is("alarm")) return spot(Spot::Elec, 45.f, true) || spot(Spot::Till, 40.f, false) || spot(Spot::Safe, 25.f, false) ? nullptr
                                : T3("no alarm here", "pas d'alarme ici", "burada alarm yok");
    logf("condition inconnue : %s", need.c_str());
    return few;
}

bool refuse(const Npc& n, const char* why) {
    g_actFailed = true;
    logf("refus : %s, %s", n.name.c_str(), why);
    status(fmt(T3("%s can't do that here: %s", "%s ne peut pas faire ça ici : %s", "%s bunu burada yapamaz: %s"), n.name.c_str(), why), 6000);
    return true;
}

const char* whyNot(const Npc& n, const std::string& act) {  // nullptr : possible (ou action qui ne depend pas de l'endroit)
    const HereAct* h = hereAct(act);
    if (!h) return nullptr;
    const Scene& s = sceneOf(n);
    std::string word;
    for (const char* c = h->need;; ++c) {
        if (*c && *c != ' ') {
            word += *c;
            continue;
        }
        if (!word.empty())
            if (const char* m = missing(s, n, word)) return m;
        word.clear();
        if (!*c) return nullptr;
    }
}

// Ajoute au contexte : ce qu'il peut faire en plus, ici et maintenant, puis ce qu'on demande souvent et qui n'est pas la. Sans
// ce deuxieme morceau, l'IA accepte une partie de cartes ou de billard en pleine rue et prend meme la mise.
std::string hereLine(const Npc& n) {
    std::map<std::string, const char*> judged;  // chaque condition n'est jugee qu'une fois
    const Scene& s = sceneOf(n, true);
    std::string out;
    int count = 0;
    for (const HereAct& h : kHereActs) {
        bool ok = true;
        std::string word;
        for (const char* c = h.need; ok; ++c) {
            if (*c && *c != ' ') {
                word += *c;
                continue;
            }
            if (!word.empty()) {
                auto it = judged.find(word);
                if (it == judged.end()) it = judged.emplace(word, missing(s, n, word)).first;
                ok = !it->second;
            }
            word.clear();
            if (!*c) break;
        }
        if (!ok) continue;
        const bool par = *h.param, hint = *h.hint;
        out += std::string(" ") + h.name + (par || hint ? "(" : "") + h.param + (par && hint ? ": " : "") + h.hint + (par || hint ? ")" : "");
        ++count;
    }
    static const char* const kAsked[][2] = {{"cards", "cards"}, {"hoop", "basketball"}, {"pool", "swimming pool"}, {"gym", "gym"}, {"heli", "helicopter"}, {"boat", "boat"},
                                            {"horse", "horse"}, {"safe", "safe"}, {"weed", "plantation"}, {"grill", "kitchen or grill"}, {"tv", "TV"}};
    std::string none = "billiards";  // aucune animation de billard dans le jeu : jamais possible
    for (const auto& k : kAsked) {
        auto it = judged.find(k[0]);
        if (it == judged.end()) it = judged.emplace(k[0], missing(s, n, k[0])).first;
        if (it->second) none += std::string(", ") + k[1];
    }
    logf("possible ici pour %s : %d action(s)%s ; absent : %s", n.name.c_str(), count, out.c_str(), none.c_str());
    return " HERE:" + (out.empty() ? std::string(" nothing special") : out) + ". NOT HERE (refuse, take no money for it): " + none + ".";
}

// L'argent d'une reponse, avant de la jouer. Ces actions prennent ou versent l'argent elles-memes : le take_money ou le
// give_money que l'IA ajoute a cote ferait payer deux fois. Et pas de mise pour un jeu qui n'est pas la.
void fixMoney(const Npc& n, const std::string& heard, std::vector<Act>& acts) {
    const auto among = [](const std::string& a, std::initializer_list<const char*> names) { return std::any_of(names.begin(), names.end(), [&](const char* x) { return a == x; }); };
    bool takes = false, gives = false, asked = false;
    int wage = 0;
    for (const Act& a : acts) {
        takes = takes || among(a.name, {"blackjack", "street_fight", "sell_weapons", "pay_bail", "train", "launder_money", "ticket"});
        gives = gives || among(a.name, {"buy_car", "collect_earnings", "taxi_fare", "delivery_job", "ransom", "launder_money", "collect_loot", "rob_store", "rob_truck",
                                        "crack_safe", "hack_atm", "chop_car", "sell_goods", "run_grow", "protection_racket"});
        asked = asked || a.name == "take_money";
        if (a.name == "hire" || a.name == "get_raise") wage = a.n;  // paye chaque jour, pas d'avance
    }
    bool absent = false;
    if (asked && !takes) {
        const Scene& s = sceneOf(n);
        absent = hasWord(heard, {"billard", "billiard", "snooker", "pool table", "bilardo", "bilhar", "sinuca", "ильярд", "بلياردو"}) ||
                 (hasWord(heard, {"blackjack", "black jack", "poker", "cartes", "cards", "iskambil", "cartas", "baralho", "лэкджек", "окер", "в карты", "بلاك جاك", "بوكر", "ورق", "كوتشين"}) && missing(s, n, "cards")) ||
                 (hasWord(heard, {"basket", "panier", "hoop", "basquet", "баскет", "Баскет", "potas", "كره السله"}) && missing(s, n, "hoop"));
    }
    for (size_t i = acts.size(); i-- > 0;) {
        const Act& a = acts[i];
        const bool drop = (a.name == "take_money" && (takes || absent || (wage > 0 && a.n == wage))) || (a.name == "give_money" && gives);
        if (!drop) continue;
        logf("%s : %s(%d) ignore (%s)", n.name.c_str(), a.name.c_str(), a.n, absent ? "ce jeu n'est pas la" : "l'autre action s'en charge");
        acts.erase(acts.begin() + i);
    }
}

// ---------------------------------------------------------------------------------------------------------------
// Travaux : le PNJ fait quelque chose pendant un moment, dans une fibre longue. Un nouvel ordre remplace la chaine : le
// travail s'en rend compte (onJob) et s'arrete.
// ---------------------------------------------------------------------------------------------------------------
// Le meme ordre redonne demarre un nouveau travail : chaque fibre sait lequel elle fait (l'heure ou il a commence).
std::unordered_map<void*, uint64_t> g_jobBorn;
bool onJob(const Ped& ped, const char* act) {
    const Npc* m = findNpc(ped);
    if (!m || downed(ped) || m->chain != Npc::Chain::Wait || m->chainAct != act) return false;
    const auto it = g_jobBorn.find(GetCurrentFiber());
    return it == g_jobBorn.end() || it->second == m->chainAt;
}
void runJob(Npc& n, const char* act, uint64_t ms, std::function<void(Ped)> f) {
    waitChain(n, act, ms);
    vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, n.ped, TRUE);
    const Ped ped = n.ped;
    const uint64_t born = n.chainAt;
    longJob([ped, act, f, born] {
        g_jobBorn[GetCurrentFiber()] = born;
        if (onJob(ped, act)) f(ped);
        if (onJob(ped, act) || downed(ped)) endWait(ped, act, "fini");
        g_jobBorn.erase(GetCurrentFiber());
    });
}
// Attend que ok() soit vrai ; faux si le temps passe ou si le travail est interrompu.
bool waitFor(const Ped& ped, const char* act, uint64_t ms, const std::function<bool()>& ok) {
    const uint64_t end = now() + ms;
    while (now() < end) {
        if (!onJob(ped, act)) return false;
        if (ok()) return true;
        WAIT(100);
    }
    return false;
}
void goTo(const Ped& ped, Vector3 at, float speed) {
    vh::invoke<void>(id::TASK_GO_TO_COORD_ANY_MEANS, ped, at, speed, Entity{}, FALSE, uint32_t(kCalmStyle), -1.f);
    vh::invoke<void>(id::SET_PED_KEEP_TASK, ped, TRUE);
}
bool walkTo(const Ped& ped, const char* act, Vector3 at, float reach, uint64_t ms, float speed = 1.6f) {
    uint64_t next = 0;
    return waitFor(ped, act, ms, [&] {
        const Vector3 c = coords(ped);
        if (flat(c, at) <= reach && std::fabs(c.z - at.z) < 3.f) return true;
        if (now() >= next) next = now() + 7000, goTo(ped, at, speed);
        return false;
    });
}
bool walkToEnt(const Ped& ped, const char* act, const Entity& to, float reach, uint64_t ms, float speed = 1.6f) {
    uint64_t next = 0;
    return waitFor(ped, act, ms, [&] {
        if (!exists(to)) return false;
        if (flat(coords(ped), coords(to)) <= reach) return true;
        if (now() >= next) next = now() + 5000, vh::invoke<void>(id::TASK_GO_TO_ENTITY, ped, to, 20000, std::max(0.8f, reach - 0.4f), speed);
        return false;
    });
}
void face(const Ped& ped, Vector3 at, int ms = 1500) { vh::invoke<void>(id::TASK_TURN_PED_TO_FACE_COORD, ped, at, ms); }
void playHere(const Ped& ped, uint32_t scenario) {
    vh::invoke<void>(id::TASK_START_SCENARIO_IN_PLACE_HASH, ped, scenario, -1, TRUE, 0u, -1.0f, FALSE);
}
void playAt(const Ped& ped, uint32_t scenario, Vector3 at, float cap) {
    vh::invoke<void>(id::TASK_START_SCENARIO_AT_POSITION, ped, scenario, at, cap, -1, FALSE, TRUE, 0, -1.0f, FALSE);
}
void stopTask(const Ped& ped) {
    if (exists(ped)) vh::invoke<void>(id::CLEAR_PED_TASKS, ped, FALSE, FALSE);
}
void tell(const char* text, const std::string& who, uint64_t ms = 6000) { status(fmt(text, who.c_str()), ms); }
std::string nameOf(const Ped& p) {
    const Npc* m = findNpc(p);
    return m ? m->name : std::string();
}
void note(const Ped& p, const std::string& s) {
    if (Npc* m = findNpc(p)) remember(*m, s), saveMemory(*m);
}
// Pas deux fois au meme endroit tout de suite (un distributeur, un coffre).
struct Used {
    Vector3 at;
    std::string what;
    uint64_t until;
};
std::vector<Used> g_used;
bool usedUp(const std::string& what, Vector3 at) {
    g_used.erase(std::remove_if(g_used.begin(), g_used.end(), [](const Used& u) { return now() > u.until; }), g_used.end());
    for (const Used& u : g_used)
        if (u.what == what && flat(u.at, at) < 3.f) return true;
    return false;
}
void useUp(const std::string& what, Vector3 at, uint64_t ms) { g_used.push_back({at, what, now() + ms}); }

// ---------------------------------------------------------------------------------------------------------------
// Reperes sur la carte et noms a l'ecran. Un repere accroche a une personne ne s'affiche pas dans cette version du jeu : il est
// pose a ses coordonnees et deplace.
// ---------------------------------------------------------------------------------------------------------------
struct Mark {
    int blip = 0;
    Entity on;            // suit cette personne ou ce vehicule (vide : point fixe)
    Vector3 at{};
    std::string label;    // nom affiche au-dessus (vide : aucun)
    bool enemy = false;
    uint64_t until = 0;
    std::string tag;      // pour l'enlever
};
std::vector<Mark> g_marks;

void addMark(const Entity& on, Vector3 at, const std::string& label, bool enemy, uint64_t ms, const std::string& tag) {
    for (Mark& m : g_marks)
        if (on.valid() ? m.on == on && m.tag == tag : m.tag == tag && flat(m.at, at) < 2.f) return void(m.until = now() + ms);
    if (g_marks.size() >= 24) return;
    Mark m;
    m.on = on, m.at = on.valid() ? coords(on) : at, m.label = label, m.enemy = enemy, m.until = now() + ms, m.tag = tag;
    m.blip = safe<int>(id::BLIP_ADD_FOR_COORDS, 0xE4229E31u, m.at);
    if (!m.blip) m.blip = safe<int>(id::BLIP_ADD_FOR_COORDS, 0x9A7FB0BFu, m.at);
    if (m.blip && on.valid()) safe<void>(id::SET_BLIP_SPRITE, m.blip, joaat("blip_npc"), FALSE);
    if (m.blip && !enemy) safe<void>(id::BLIP_STYLE, m.blip, TRUE, int(0xFAAB68A9));
    logf("repere %s : %d (%s)", tag.c_str(), m.blip, label.c_str());
    g_marks.push_back(m);
}
void dropMark(Mark& m) {
    if (!m.blip) return;
    alignas(16) int ref[4] = {m.blip};
    safe<void>(id::REMOVE_BLIP, reinterpret_cast<uint64_t>(ref));
    m.blip = 0;
}
void removeMarks(const std::string& tag) {
    for (Mark& m : g_marks)
        if (m.tag == tag) dropMark(m), m.until = 0;
}
bool screenOf(Vector3 at, float* x, float* y) {
    alignas(16) float bx[4] = {}, by[4] = {};
    if (!safe<bool>(id::GET_SCREEN_COORD_FROM_WORLD_COORD, at, reinterpret_cast<uint64_t>(bx), reinterpret_cast<uint64_t>(by))) return false;
    if (!(bx[0] > 0.f && bx[0] < 1.f && by[0] > 0.f && by[0] < 1.f)) return false;
    *x = bx[0], *y = by[0];
    return true;
}
void marksTick(uint64_t t) {
    static uint64_t next = 0;
    const bool move = t >= next;
    if (move) next = t + 250;
    const Vector3 pc = coords(me());
    for (Mark& m : g_marks) {
        if (!m.until) continue;
        if (t > m.until || (m.on.valid() && (!exists(m.on) || (m.enemy && downed(m.on))))) {
            dropMark(m), m.until = 0;
            continue;
        }
        if (m.on.valid() && move) {
            m.at = coords(m.on);
            if (m.blip) safe<void>(id::SET_BLIP_COORDS, m.blip, m.at);
        }
        float x, y;
        const float d = dist(pc, m.at);
        if (!m.label.empty() && d < 120.f && screenOf(vec(m.at.x, m.at.y, m.at.z + 1.1f), &x, &y)) {
            const float size = std::clamp(0.34f / std::max(d, 4.f), 0.011f, 0.018f);
            shadowText(m.label, x, y - 0.02f, size, m.enemy ? 0xFFFFFFFFu : 0xD8D8D8FFu, 1, 0, 1.f);
        }
    }
    g_marks.erase(std::remove_if(g_marks.begin(), g_marks.end(), [](const Mark& m) { return !m.until; }), g_marks.end());
}

// ---------------------------------------------------------------------------------------------------------------
// Equipes qui viennent en voiture (hommes de main, SWAT, ambulance, pompiers, depanneuse...)
// ---------------------------------------------------------------------------------------------------------------
struct Crew {
    Vehicle car;
    std::vector<Ped> men;
};

void ownPed(const Ped& p) {  // il ne reagit qu'a nos ordres
    vh::invoke<void>(id::SET_ENTITY_AS_MISSION_ENTITY, p, TRUE, TRUE);
    vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, p, TRUE);
    vh::invoke<void>(id::SET_PED_KEEP_TASK, p, TRUE);
}
// Sur la route, derriere le joueur, hors de vue. preset : l'habillage du vehicule (0 : aucun).
bool crewSpawn(Crew& c, uint64_t car, uint32_t preset, const std::vector<uint64_t>& men, Vector3 scene, float away) {
    const Vector3 f = vh::invoke<Vector3>(id::GET_ENTITY_FORWARD_VECTOR, me());
    Vector3 at = roadNear(vec(scene.x - f.x * away, scene.y - f.y * away, scene.z), scene.z);
    if (flat(at, scene) < away * 0.4f) at = roadNear(vec(scene.x + f.x * away, scene.y + f.y * away, scene.z), scene.z);
    if (car) {
        if (spawnVehicle(car, at, capTo(at, scene), &c.car) && c.car.valid()) {
            vh::invoke<void>(id::SET_ENTITY_AS_MISSION_ENTITY, c.car, TRUE, TRUE);
            if (preset) safe<void>(id::APPLY_VEHICLE_PRESET, c.car, uint64_t(preset));
        } else logf("equipe : le vehicule %016llX n'est pas apparu, ils viennent a pied", (unsigned long long)car), c.car = Vehicle{};
    }
    for (size_t i = 0; i < men.size(); ++i) {
        Ped m;
        std::string why;
        const Vector3 b = c.car.valid() ? coords(c.car) : at;
        if (!vspawn::ped(men[i], vec(b.x + 2.f + 1.2f * float(i), b.y + 1.5f, b.z + 0.3f), 0.f, &m, &why)) {
            logf("equipe : personne %zu pas creee (%s)", i + 1, why.c_str());
            continue;
        }
        ownPed(m);
        if (c.car.valid()) vh::invoke<void>(id::SET_PED_INTO_VEHICLE, m, c.car, int(c.men.size()) - 1);
        c.men.push_back(m);
    }
    logf("equipe : %zu personne(s) %s, a %.0f m", c.men.size(), c.car.valid() ? "en voiture" : "a pied", flat(at, scene));
    if (c.men.empty() && c.car.valid()) releaseEntity(c.car), c.car = Vehicle{};
    return !c.men.empty();
}
void sirenOn(const Vehicle& v, bool on, bool sound) {
    safe<void>(id::SET_VEHICLE_AI_CAN_USE_SIREN, v, BOOL(on));
    safe<void>(id::SET_VEHICLE_SIREN, v, BOOL(on));
    safe<void>(id::SET_VEHICLE_SPECIAL_LIGHTS, v, BOOL(on));
    safe<void>(id::SET_VEHICLE_HAS_MUTED_SIRENS, v, BOOL(!sound));
    safe<void>(id::SET_SIREN_WITH_NO_DRIVER, v, BOOL(on));
    safe<void>(id::SET_SIREN_BYPASS_MP_DRIVER_CHECK, v, TRUE);
}
// Clignotants : le jeu en regle un a la fois (gauche ou droite, allume ou non).
void blinkers(const Vehicle& v, bool left, bool right) {
    safe<void>(id::SET_VEHICLE_INDICATOR_LIGHTS, v, TRUE, BOOL(left));
    safe<void>(id::SET_VEHICLE_INDICATOR_LIGHTS, v, FALSE, BOOL(right));
}
Ped crewLead(const Crew& c) {
    for (const Ped& m : c.men)
        if (!downed(m)) return m;
    return Ped{};
}
// Ils roulent jusqu'a la scene (follow : quelqu'un qui bouge), puis descendent. Faux : ils n'ont pas pu venir.
bool crewArrive(Crew& c, Vector3 scene, const Entity& follow, uint64_t ms, bool siren, float stopAt = 18.f) {
    if (c.car.valid()) {
        vh::invoke<void>(id::SET_VEHICLE_ENGINE_ON, c.car, TRUE, TRUE, FALSE);
        if (siren) sirenOn(c.car, true, true);
    }
    const uint64_t end = now() + ms;
    uint64_t next = 0;
    bool there = false;
    while (now() < end && !there) {
        const Ped lead = crewLead(c);
        if (!lead.valid()) return false;
        if (follow.valid() && exists(follow)) scene = coords(follow);
        there = flat(coords(lead), scene) < (c.car.valid() ? stopAt : 6.f);
        if (!there && now() >= next) {
            next = now() + 8000;
            if (c.car.valid() && inVehicle(c.men[0])) driveTo(c.men[0], c.car, scene, true);
            else
                for (const Ped& m : c.men) goTo(m, scene, 2.0f);
        }
        WAIT(100);
    }
    if (c.car.valid() && !c.men.empty() && inVehicle(c.men[0])) vh::invoke<void>(id::TASK_VEHICLE_TEMP_ACTION, c.men[0], c.car, 1, 2500);
    WAIT(900);
    // trop loin apres tout ce temps (route coupee) : ils finissent a pied s'ils sont a portee
    const Ped lead = crewLead(c);
    if (!lead.valid() || (!there && flat(coords(lead), scene) > 70.f)) return false;
    for (const Ped& m : c.men)
        if (!downed(m) && inVehicle(m)) vh::invoke<void>(id::TASK_LEAVE_ANY_VEHICLE, m, 0, 0);
    WAIT(c.car.valid() ? 2200 : 0);
    return true;
}
bool crewWalk(const Ped& m, Vector3 at, float reach, uint64_t ms, float speed = 2.0f) {
    const uint64_t end = now() + ms;
    uint64_t next = 0;
    while (now() < end && !downed(m)) {
        if (flat(coords(m), at) <= reach) return true;
        if (now() >= next) next = now() + 6000, goTo(m, at, speed);
        WAIT(100);
    }
    return false;
}
void crewRelease(Crew& c) {
    for (const Ped& m : c.men)
        if (exists(m)) vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, m, FALSE), releaseEntity(m);
    if (c.car.valid()) releaseEntity(c.car);
    c.men.clear(), c.car = Vehicle{};
}
// Ils remontent et s'en vont ; le jeu les reprend.
void crewLeave(Crew& c) {
    if (c.car.valid() && exists(c.car)) {
        int seat = -1;
        for (const Ped& m : c.men)
            if (!downed(m)) enterVehicle(m, c.car, seat++, true);
        for (int i = 0; i < 120; ++i) {
            bool in = true;
            for (const Ped& m : c.men) in = in && (downed(m) || inVehicle(m));
            if (in) break;
            WAIT(100);
        }
        sirenOn(c.car, false, false);
        const Ped lead = crewLead(c);
        if (lead.valid() && isDriverOf(lead, c.car)) vh::invoke<void>(id::TASK_VEHICLE_DRIVE_WANDER, lead, c.car, 14.f, uint32_t(kCalmStyle), FALSE);
        WAIT(12000);
    } else {
        for (const Ped& m : c.men)
            if (!downed(m)) vh::invoke<void>(id::TASK_WANDER_STANDARD, m, 10.f, 10);
        WAIT(6000);
    }
    crewRelease(c);
}

// Objet pose ou tenu dans la main (sac, herse, barriere...).
Object makeObject(uint64_t key, Vector3 at) {
    Object o;
    if (!spawnObject(key, at, &o) || !o.valid()) return logf("objet %016llX pas apparu", (unsigned long long)key), Object{};
    vh::invoke<void>(id::SET_ENTITY_AS_MISSION_ENTITY, o, TRUE, TRUE);
    return o;
}
void dropObject(Object& o) {
    if (!o.valid()) return;
    if (exists(o)) {
        alignas(16) Entity ref = o;
        safe<void>(id::DELETE_ENTITY, reinterpret_cast<uint64_t>(&ref));
    }
    o = Object{};
}
void holdInHand(const Object& o, const Ped& ped, Vector3 off, Vector3 rot) {
    const int bone = safe<int>(id::GET_ENTITY_BONE_INDEX_BY_NAME, ped, int(joaat("skel_r_hand")));
    safe<void>(id::SET_ENTITY_COLLISION, o, FALSE, FALSE, FALSE);
    safe<void>(id::ATTACH_ENTITY_TO_ENTITY, o, ped, std::max(bone, 0), off, rot, FALSE, FALSE, FALSE, FALSE, 2);
}

// ---------------------------------------------------------------------------------------------------------------
// L'argent du joueur, pour les travaux : verse ou prend, puis fait la suite.
// ---------------------------------------------------------------------------------------------------------------
void pay(const Ped& from, int amount, const std::string& why) {
    if (amount <= 0) return;
    const std::string who = nameOf(from);
    logf("gain : %d $ (%s)", amount, why.c_str());
    payPlayer(who.empty() ? why : who, amount);
}
int64_t playerCash() {
    int64_t cash = 0;
    return wallet::read(&cash) == wallet::Result::Ok ? cash : 0;
}
