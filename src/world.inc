// Le monde autour du PNJ (idees reprises de ViceNET, MIT, github.com/trevaun23/ViceNET) : natives protegees, pause,
// personnages du scenario jamais touches, meteo, ce que font les gens, evenements vus (tirs, morts, explosions,
// accidents, police). Inclus dans voices.cpp avant context().

// ---- natives a risque : appel protege ; une native qui plante est coupee jusqu'au prochain lancement du jeu ----
std::vector<uint64_t> g_deadNatives;
bool nativeOk(uint64_t h) { return std::find(g_deadNatives.begin(), g_deadNatives.end(), h) == g_deadNatives.end(); }
void nativeFault(uint64_t h) {
    if (nativeOk(h)) g_deadNatives.push_back(h);
    logf("native %016llX : a plante, coupee jusqu'au prochain lancement du jeu", (unsigned long long)h);
}
template <class R, class... A>
R sehCall(uint64_t h, int* fault, A... a) {
    if constexpr (std::is_void_v<R>) {
        __try {
            vh::invoke<void>(h, a...);
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            *fault = 1;
        }
    } else {
        R r{};
        __try {
            r = vh::invoke<R>(h, a...);
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            *fault = 1;
        }
        return r;
    }
}
template <class R = void, class... A>
R safe(uint64_t h, A... a) {
    int fault = 0;
    if constexpr (std::is_void_v<R>) {
        if (!nativeOk(h)) return;
        sehCall<void>(h, &fault, a...);
        if (fault) nativeFault(h);
    } else {
        if (!nativeOk(h)) return R{};
        R r = sehCall<R>(h, &fault, a...);
        if (fault) nativeFault(h);
        return r;
    }
}

// ---- pause : le chrono du jeu ne bouge plus (menu pause, carte) ou ecran de chargement ----
bool g_paused = false;
void pauseTick() {
    static int last = -1, still = 0;
    const int t = safe<int>(id::GET_GAME_TIMER);
    still = t == last ? still + 1 : 0;
    last = t;
    g_paused = still >= 3 || safe<bool>(id::GET_IS_LOADING_SCREEN_ACTIVE);
}

// ---- personnages du scenario : jamais coupes, animes ni deplaces par le mod ----
bool storyHero(const Ped& o) {
    const uint64_t m = vh::invoke<uint64_t>(id::GET_ENTITY_MODEL, o);
    return m == 0x6B13B6B43F959856ull || m == 0xFBF1DAE41545B75Dull;  // player_story000_00 / _01 (liste de Menyoo)
}
bool storyCharacter(const Ped& o) { return safe<Entity>(id::GET_PERSCHAR_INDEX_FROM_PED_INDEX, o).valid(); }
Npc* findNpc(const Ped& p);
bool protectedPed(const Ped& o) {
    if (storyHero(o) || storyCharacter(o)) return true;
    if (safe<bool>(id::IS_ENTITY_A_MISSION_ENTITY, o)) {  // peds d'une mission (sauf les notres)
        const Npc* n = findNpc(o);
        return !(n && n->mission);
    }
    return false;
}

// ---- meteo : le type le plus proche du ciel actuel, corrige par la pluie qui tombe vraiment ----
#include "weather_table.inc"
std::string weatherNow() {
    static std::unordered_map<uint32_t, const char*> names;
    if (names.empty())
        for (const auto& w : kWeatherTypes) names[joaat(w[0])] = w[1];
    alignas(16) uint64_t wp[2] = {0, 0}, wn[2] = {0, 0};
    alignas(16) float wm[4] = {0, 0, 0, 0};
    safe<void>(id::GET_CURR_WEATHER_STATE, reinterpret_cast<uint64_t>(wp), reinterpret_cast<uint64_t>(wn), reinterpret_cast<uint64_t>(wm));
    const bool mixOk = wm[0] == wm[0] && wm[0] >= 0.f && wm[0] <= 1.f;
    const uint32_t h = uint32_t(mixOk && wm[0] >= 0.5f && wn[0] ? wn[0] : wp[0]);
    auto it = names.find(h);
    std::string w = it != names.end() ? it->second : "";
    for (char& c : w) c = char(std::tolower(uint8_t(c)));
    const float rain = safe<float>(id::GET_RAIN_LEVEL);
    const bool wetName = w.find("rain") != std::string::npos || w.find("shower") != std::string::npos ||
                         w.find("drizzle") != std::string::npos || w.find("storm") != std::string::npos || w.find("thunder") != std::string::npos;
    if (rain < 0.05f && wetName) w = "cloudy, dry right now";
    if (rain >= 0.05f && !wetName) w += std::string(w.empty() ? "" : ", ") + (rain > 0.5f ? "pouring rain" : "raining");
    return w;
}

// ---- ce que fait quelqu'un (pour la liste NEAR) ----
std::string pedDoing(const Ped& o) {
    if (safe<bool>(id::IS_PED_SHOOTING, o)) return "shooting";
    if (safe<bool>(id::IS_PED_IN_MELEE_COMBAT, o)) return "fighting";
    if (vh::invoke<bool>(id::IS_PED_FLEEING, o)) return "fleeing";
    if (vh::invoke<bool>(id::IS_PED_USING_ANY_SCENARIO, o, FALSE)) {
        const uint32_t sc = uint32_t(vh::invoke<int>(id::GET_SCENARIO_POINT_TYPE_PED_IS_USING, o));
        auto it = g_scenarioNames.find(sc);
        if (it != g_scenarioNames.end()) return it->second;
    }
    if (vh::invoke<bool>(id::IS_PED_RUNNING_MOBILE_PHONE_TASK, o, FALSE)) return "on the phone";
    if (vh::invoke<bool>(id::IS_PED_RUNNING, o)) return "running";
    return "";
}

// ---- evenements vus : tirs, morts, explosions, accidents, police ----
struct WorldEvent {
    std::string kind, what;
    Vector3 at;
    uint64_t t;
};
std::deque<WorldEvent> g_events;  // les 150 dernieres secondes
std::deque<WorldEvent> g_fresh;   // pas encore commentes (reactions spontanees)

void addEvent(const char* kind, const std::string& what, Vector3 at, uint64_t cooldown) {
    const uint64_t t = now();
    for (const WorldEvent& e : g_events)
        if (e.kind == kind && t - e.t < cooldown) return;
    g_events.push_back({kind, what, at, t});
    if (g_fresh.size() < 4) g_fresh.push_back(g_events.back());
    logf("evenement : %s", what.c_str());
}

void eventsTick() {
    static uint64_t next = 0;
    static int lastWanted = 0;
    static float lastSpeed = 0.f;
    static std::vector<std::pair<Entity, bool>> seen;  // gens autour et s'ils etaient en vie
    const uint64_t t = now();
    if (t < next || g_paused) return;
    next = t + 300;
    while (!g_events.empty() && t - g_events.front().t > 150000) g_events.pop_front();
    const Ped p = me();
    if (!exists(p)) return;
    const Vector3 pc = coords(p);
    if (safe<bool>(id::IS_PED_SHOOTING, p)) addEvent("shoot_p", "the player fired a gun", pc, 15000);
    if (safe<bool>(id::IS_PED_IN_MELEE_COMBAT, p)) addEvent("melee_p", "the player got into a fistfight", pc, 20000);
    if (safe<bool>(id::IS_EXPLOSION_IN_SPHERE, -1, pc, 80.f)) addEvent("boom", "an explosion close by", pc, 20000);
    const int wanted = vh::invoke<int>(id::GET_PLAYER_WANTED_LEVEL, p);
    if (wanted > lastWanted) addEvent("cops", fmt("the cops are after the player (wanted level %d)", wanted), pc, 10000);
    else if (wanted == 0 && lastWanted > 0) addEvent("cops_lost", "the player lost the cops", pc, 10000);
    lastWanted = wanted;
    if (inVehicle(p)) {
        const Vehicle v = vehicleOf(p);
        const float sp = vh::invoke<float>(id::GET_ENTITY_SPEED, v);
        if (lastSpeed - sp > 7.f && safe<bool>(id::HAS_ENTITY_COLLIDED_WITH_ANYTHING, v)) addEvent("crash", "the player crashed their car", pc, 15000);
        lastSpeed = sp;
    } else {
        lastSpeed = 0.f;
    }
    std::vector<std::pair<Entity, bool>> cur;
    for (const Ped& o : nearbyPeds(p)) {
        if (!exists(o) || !vh::invoke<bool>(id::IS_PED_HUMAN, o)) continue;
        const Vector3 oc = coords(o);
        const float d = dist(pc, oc);
        if (d > 60.f) continue;
        const bool al = alive(o);
        if (al && safe<bool>(id::IS_PED_SHOOTING, o)) addEvent("shoot_o", d < 25.f ? "gunshots right here" : "gunshots nearby", oc, 15000);
        for (const auto& [e, wasAlive] : seen)
            if (e == o && wasAlive && !al) {
                const bool byPlayer = safe<bool>(id::HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY, o, p, TRUE, FALSE);
                addEvent("death", byPlayer ? "the player just killed someone" : "someone just got killed", oc, 6000);
            }
        cur.push_back({o, al});
    }
    seen.swap(cur);
}

// Ce qui s'est passe pres de lui ces 2 dernieres minutes (4 au plus, le plus recent d'abord).
std::string recentEvents(Vector3 at) {
    const uint64_t t = now();
    std::string s;
    int k = 0;
    for (auto it = g_events.rbegin(); it != g_events.rend() && k < 4; ++it) {
        if (t - it->t > 120000 || dist(at, it->at) > 100.f) continue;
        s += fmt("%s%s %llus ago", s.empty() ? "" : "; ", it->what.c_str(), (unsigned long long)((t - it->t) / 1000));
        ++k;
    }
    return s;
}
