// Banc d'essai en jeu, jamais dans une version publiee (compile seulement avec /DLV_BENCH, voir tools/build-bench.bat).
// Il lit mods\LeonidaVoices\bench.txt, place le decor, lance chaque action comme si l'IA l'avait demandee (applyAction) et
// note tout dans LeonidaVoices.log, lignes "BANC". Le fichier est relu des qu'il change : pas besoin de relancer le jeu.
//
//   essai <nom>                    remet tout a zero (gens et voitures du banc effaces, joueur soigne, recherche effacee)
//   lieu <genre> <n> [recul]       va au n-ieme objet de ce genre (spots.inc), a [recul] metres
//   va <x> <y> <z> [degres]
//   pnj <homme|femme|flic|gang|medic> [devant] [cote]     celui qui recoit les actions
//   gens <genre> <combien> [devant] [cote]                des passants
//   voiture <modele> [devant] [cote] [cap]                "voiture granger 6"
//   volant <joueur|pnj> / sort <joueur|pnj>               dans la derniere voiture creee
//   heure <h> / argent <n> / recherche <n> / arme <joueur|pnj> / degats <pnj|joueur> <pv>
//   attaque / travail <poste> / sale <n> / feu mortel      le dernier passant attaque ; poste du PNJ ; argent sale ; joueur mortel
//   dit <actions> [tgt=] [car=] [n=] [place=...]          la reponse de l'IA : "dit blackjack n=100"
//   parole <secondes>                                     il fait les gestes de quelqu'un qui parle
//   parle / phrase <texte>                               il a discute avec le joueur ; la phrase du joueur pour le prochain "dit"
//   touche <lettre> <ms>           une vraie touche du clavier
//   suit <secondes>                note ce que fait le PNJ ; finit plus tot quand son action est terminee
//   pause <secondes> / photo <nom> / camera <pnj|joueur|non> / marche <m>
#pragma once

namespace bench {

namespace nid {
constexpr uint64_t NEW_LOAD_SCENE_START_SPHERE = 0x40D0E830AEC0755Aull, NEW_LOAD_SCENE_STOP = 0x63C1863CA574FEE6ull, REQUEST_COLLISION_AT_COORD = 0x9D5FCC36F5C8DF0Eull,
                   HAS_COLLISION_LOADED_AROUND_ENTITY = 0xAD4630A3414E9FF6ull, CREATE_CAMERA = 0x15B993B9A8320786ull, DESTROY_CAM = 0x2802AEBAB1981F49ull,
                   SET_CAM_ACTIVE = 0x9EC7FF3778D6A435ull, SET_CAM_COORD = 0x611B6219061182BEull, SET_CAM_ROT = 0xF52878E69C20597Eull, SET_CAM_FOV = 0x77262BD6D89991A6ull,
                   RENDER_SCRIPT_CAMS = 0x1B6BD1B0CCD7EE98ull;
}

Ped g_who;                    // le PNJ des actions
std::vector<Ped> g_made;      // gens crees par le banc
std::vector<Vehicle> g_cars;  // voitures creees par le banc
std::string g_label, g_heard;
int g_cam = 0;
Entity g_camOn;

void say_(const std::string& s) { logf("BANC %s", s.c_str()); }

void teleport(Vector3 v, float deg) {
    const Ped p = me();
    const Entity e = inVehicle(p) ? Entity(vehicleOf(p)) : Entity(p);
    vh::invoke<void>(id::FREEZE_ENTITY_POSITION, e, TRUE);
    vh::invoke<void>(id::SET_ENTITY_COORDS, e, v, FALSE, FALSE, FALSE, FALSE, -1.0f);
    vh::invoke<void>(id::SET_ENTITY_HEADING, e, capDeg(deg));
    vh::invoke<bool>(nid::NEW_LOAD_SCENE_START_SPHERE, v, 120.f, 0);
    const uint64_t until = now() + 12000;
    int steady = 0;
    while (now() < until && steady < 8) {
        vh::invoke<void>(nid::REQUEST_COLLISION_AT_COORD, v);
        WAIT(100);
        steady = vh::invoke<bool>(nid::HAS_COLLISION_LOADED_AROUND_ENTITY, e) ? steady + 1 : 0;
    }
    vh::invoke<void>(nid::NEW_LOAD_SCENE_STOP);
    vh::invoke<void>(id::SET_ENTITY_COORDS, e, v, FALSE, FALSE, FALSE, FALSE, -1.0f);
    vh::invoke<void>(id::SET_ENTITY_HEADING, e, capDeg(deg));
    vh::invoke<void>(id::FREEZE_ENTITY_POSITION, e, FALSE);
    WAIT(1500);
    const Vector3 c = coords(p);
    say_(fmt("va a %.1f %.1f %.1f, arrive a %.1f %.1f %.1f, decor %s, %s", v.x, v.y, v.z, c.x, c.y, c.z, steady >= 8 ? "charge" : "PAS CONFIRME", indoors(p) ? "interieur" : "dehors"));
}

Vector3 around(float ahead, float side) {
    const Vector3 c = coords(me()), f = vh::invoke<Vector3>(id::GET_ENTITY_FORWARD_VECTOR, me());
    return vec(c.x + f.x * ahead + f.y * side, c.y + f.y * ahead - f.x * side, c.z);
}

Ped make(const std::string& kind, Vector3 at, float deg) {
    static const uint64_t men[] = {0x206af37d527cb3e0ull, 0x344fa2b9a6aea164ull, 0xdb2b16ea614df668ull};
    uint64_t key = 0;
    bool known = false;
    if (kind == "flic") key = kOfficers[0], known = true;
    else if (kind == "medic") key = kMedics[0], known = true;
    else if (kind == "gang") key = men[irand(0, 2)], known = true;
    else if (kind == "cheval") key = modelKey("crm_horse_generic_m_00"), known = true;
    if (!known) {  // un passant du jeu : le modele de quelqu'un deja la, sinon un profil connu du bon sexe
        const bool male = kind != "femme";
        std::vector<uint64_t> pool;
        for (const PedProfile& pp : kPedProfiles)
            if (!pp.named && (pp.age == 'y' || pp.age == 'm') && std::string(pp.role).find("cop") == std::string::npos) pool.push_back(pp.model);
        for (int k = 0; k < 40 && !pool.empty(); ++k) {
            Ped p;
            std::string why;
            if (!vspawn::ped(pool[irand(0, int(pool.size()) - 1)], at, capDeg(deg), &p, &why)) {
                say_("personne refusee : " + why);
                continue;
            }
            if (vh::invoke<bool>(id::IS_PED_HUMAN, p) && vh::invoke<bool>(id::IS_PED_MALE, p) == male) return p;
            alignas(16) Entity ref = p;
            vh::invoke<void>(id::DELETE_PED, reinterpret_cast<uint64_t>(&ref));
        }
        return Ped{};
    }
    Ped p;
    std::string why;
    if (!vspawn::ped(key, at, capDeg(deg), &p, &why)) say_("personne refusee : " + why);
    return p;
}

void wipe() {
    for (const Ped& p : g_made)
        if (exists(p)) {
            if (Npc* n = findNpc(p)) letGo(*n, false);
            g_npcs.erase(std::remove_if(g_npcs.begin(), g_npcs.end(), [&](const Npc& n) { return n.ped == p; }), g_npcs.end());
            alignas(16) Entity ref = p;
            vh::invoke<void>(id::SET_ENTITY_AS_MISSION_ENTITY, p, TRUE, TRUE);
            vh::invoke<void>(id::DELETE_PED, reinterpret_cast<uint64_t>(&ref));
        }
    for (const Vehicle& v : g_cars)
        if (exists(v) && !(inVehicle(me()) && vehicleOf(me()) == v)) {
            alignas(16) Entity ref = v;
            vh::invoke<void>(id::SET_ENTITY_AS_MISSION_ENTITY, v, TRUE, TRUE);
            vh::invoke<void>(id::DELETE_VEHICLE, reinterpret_cast<uint64_t>(&ref));
        }
    g_made.clear(), g_cars.clear();
    g_who = Entity{};
}

void camera(const Entity& on) {
    g_camOn = on;
    if (on.valid() && !g_cam) {
        g_cam = vh::invoke<int>(nid::CREATE_CAMERA, 0x19286A9u, FALSE);
        vh::invoke<void>(nid::SET_CAM_FOV, g_cam, 55.f);
        vh::invoke<void>(nid::SET_CAM_ACTIVE, g_cam, TRUE);
        vh::invoke<void>(nid::RENDER_SCRIPT_CAMS, TRUE, FALSE, 0, TRUE, FALSE, 0);
    } else if (!on.valid() && g_cam) {
        vh::invoke<void>(nid::RENDER_SCRIPT_CAMS, FALSE, FALSE, 0, TRUE, FALSE, 0);
        vh::invoke<void>(nid::DESTROY_CAM, g_cam, FALSE);
        g_cam = 0;
    }
}
// La camera reste a 4 m devant lui, un peu de cote, et avance si un mur la bouche.
void cameraTick() {
    if (!g_cam || !exists(g_camOn)) return;
    const Vector3 c = coords(g_camOn), f = vh::invoke<Vector3>(id::GET_ENTITY_FORWARD_VECTOR, g_camOn);
    const float back = inVehicle(Ped(g_camOn)) ? 8.f : 3.8f;
    Vector3 at = vec(c.x + (f.x * 0.8f + f.y * 0.6f) * back, c.y + (f.y * 0.8f - f.x * 0.6f) * back, c.z + 0.9f), hit;
    if (probeWall(vec(c.x, c.y, c.z + 0.6f), at, g_camOn, &hit)) at = vec(c.x + (hit.x - c.x) * 0.85f, c.y + (hit.y - c.y) * 0.85f, c.z + 0.9f);
    const float dx = c.x - at.x, dy = c.y - at.y, dz = c.z + 0.25f - at.z;
    const Vector3 rot = vec(std::atan2(dz, std::sqrt(dx * dx + dy * dy)), 0.f, std::atan2(-dx, dy));
    vh::invoke<void>(nid::SET_CAM_COORD, g_cam, at, FALSE);
    vh::invoke<void>(nid::SET_CAM_ROT, g_cam, rot, 2, FALSE);
}

void answer(const std::string& line) {  // comme une reponse de l'IA
    Reply r;
    r.ok = true, r.say = "...", r.heard = g_heard.empty() ? "banc" : g_heard, g_heard.clear();
    std::string acts = line;
    for (const char* key : {" tgt=", " car=", " n=", " place="}) {
        const size_t at = acts.find(key);
        if (at == std::string::npos) continue;
        const size_t from = at + strlen(key);
        size_t to = acts.find('=', from);  // le prochain parametre
        to = to == std::string::npos ? acts.size() : acts.rfind(' ', to);
        const std::string v = acts.substr(from, to - from);
        if (key[1] == 't') r.tgt = atoi(v.c_str());
        else if (key[1] == 'c') r.car = atoi(v.c_str());
        else if (key[1] == 'n') r.n = atoi(v.c_str());
        else r.place = v;
        acts.erase(at, to - at);
    }
    r.act = acts;
    splitActs(r);
    const Ped who = g_who;
    std::lock_guard<std::mutex> l(g_backM);
    g_back.push_back([who, r] {
        Npc* n = findNpc(who);
        if (!n) return say_("le PNJ a disparu avant l'action");
        for (const Act& a : r.acts)
            if (const char* m = whyNot(*n, a.name)) say_("impossible : " + a.name + " (" + m + ")");
        n->lastTalk = now();
        applyAction(*n, r);
    });
}

std::string state() {
    const Npc* n = findNpc(g_who);
    if (!exists(g_who)) return "PNJ disparu";
    const Ped p = me();
    const Vector3 c = coords(g_who);
    std::string s = n ? fmt("chaine %d/%s mode %d file %zu", int(n->chain), n->chainAct.empty() ? "-" : n->chainAct.c_str(), int(n->mode), n->queue.size()) : std::string("plus dans la liste");
    s += fmt(" | %s%s%s", inVehicle(g_who) ? (isDriverOf(g_who, vehicleOf(g_who)) ? "au volant " : "passager ") : "", downed(g_who) ? "A TERRE " : "",
             vh::invoke<bool>(id::IS_PED_USING_ANY_SCENARIO, g_who, FALSE) ? "scenario " : "");
    const Entity mount = inVehicle(g_who) ? Entity(vehicleOf(g_who)) : Entity(g_who);
    s += fmt("vit %.0f hp %d", vh::invoke<float>(id::GET_ENTITY_SPEED, mount), hp(g_who));
    s += fmt(" | joueur a %.0f m hp %d%s cash %lld recherche %d", dist(c, coords(p)), hp(p), inVehicle(p) ? (isDriverOf(p, vehicleOf(p)) ? " au volant" : " passager") : "",
             (long long)playerCash(), vh::invoke<int>(id::GET_PLAYER_WANTED_LEVEL, vh::invoke<int>(id::GET_PLAYER_INDEX)));
    return s;
}

void follow(int seconds) {
    const uint64_t t0 = now();
    std::string last;
    uint64_t idle = 0, wrote = 0;
    bool began = false;
    while (now() - t0 < uint64_t(seconds) * 1000) {
        WAIT(250);
        const std::string s = state();
        if (s.substr(0, s.find("vit ")) != last || now() - wrote > 6000) say_(fmt("  %4.1f s  ", double(now() - t0) / 1000.) + s), last = s.substr(0, s.find("vit ")), wrote = now();
        const Npc* n = findNpc(g_who);
        const bool busy = n && (n->chain != Npc::Chain::None || n->foe.valid() || !n->queue.empty());
        began = began || busy;
        if (busy || (!began && now() - t0 < 6000)) idle = 0;
        else if (!idle) idle = now();
        else if (now() - idle > 3500) break;
    }
    say_(fmt("  fin %.1f s  %s", double(now() - t0) / 1000., state().c_str()));
}

void press(char key, int ms) {
    INPUT in{};
    in.type = INPUT_KEYBOARD;
    in.ki.wVk = WORD(toupper(key));
    in.ki.wScan = WORD(MapVirtualKeyW(in.ki.wVk, MAPVK_VK_TO_VSC));
    SendInput(1, &in, sizeof in);
    WAIT(ms);
    in.ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(1, &in, sizeof in);
}

void run(const std::string& line) {
    std::vector<std::string> w;
    for (size_t i = 0; i < line.size();) {
        const size_t j = line.find(' ', i);
        if (j != i) w.push_back(line.substr(i, j == std::string::npos ? j : j - i));
        if (j == std::string::npos) break;
        i = j + 1;
    }
    if (w.empty()) return;
    const auto num = [&](size_t i, float d) { return i < w.size() ? float(atof(w[i].c_str())) : d; };
    const auto word = [&](size_t i) { return i < w.size() ? w[i] : std::string(); };
    const std::string& c = w[0];
    const Ped p = me();
    const int pl = vh::invoke<int>(id::GET_PLAYER_INDEX);
    if (c == "essai") {
        camera(Entity{});
        if (inVehicle(p)) vh::invoke<void>(id::CLEAR_PED_TASKS_IMMEDIATELY, p, FALSE, FALSE), WAIT(300);
        wipe();
        g_label = line.substr(6);
        vh::invoke<void>(id::CLEAR_PLAYER_WANTED_LEVEL, p);
        vh::invoke<void>(id::SET_ENTITY_HEALTH, p, maxHp(p), Entity{}, FALSE, FALSE);
        vh::invoke<void>(id::SET_ENTITY_INVINCIBLE, p, TRUE);
        g_dirty = 0;
        say_("=== " + g_label);
    } else if (c == "lieu") {
        static const char* const names[] = {"Hoop", "Cards", "CardSeat", "Atm", "Grill", "Gym", "Pump", "Safe", "Till", "Jewel", "Cctv", "Elec", "TvSeat", "Chair", "Bed", "Weed",
                                            "Garden", "Site", "Lounger", "Mannequin", "Shelf", "Pool"};
        static_assert(std::size(names) == size_t(Spot::Count));
        for (size_t k = 0; k < std::size(names); ++k) {
            if (word(1) != names[k]) continue;
            const int from = kSpotStart[k], count = kSpotStart[k + 1] - from;
            const SpotPos& s = kSpots[from + int(num(2, 0)) % count];
            const float h = float(s.h % 1000), back = num(3, 2.f);
            const Vector3 f = dirOf(h);
            const float drop = Spot(k) == Spot::Hoop ? -2.f : 0.6f;
            teleport(vec(float(s.x) * 0.1f + f.x * back, float(s.y) * 0.1f + f.y * back, float(s.z) * 0.1f + drop), h + 180.f);
            SpotHit hit;
            say_(fmt("%s numero %d : %s", names[k], int(num(2, 0)), nearestSpot(Spot(k), coords(me()), 30.f, &hit) ? fmt("trouve a %.1f m", hit.d).c_str() : "INTROUVABLE d'ici"));
            return;
        }
        say_("genre inconnu : " + word(1));
    } else if (c == "va") {
        teleport(vec(num(1, 0), num(2, 0), num(3, 0)), num(4, 0));
    } else if (c == "pnj" || c == "gens") {
        const bool one = c == "pnj";
        const int count = one ? 1 : int(num(2, 1));
        const float ahead = num(one ? 2 : 3, 2.5f), side = num(one ? 3 : 4, 0.f);
        for (int i = 0; i < count; ++i) {
            const Vector3 at = around(ahead + float(i / 3) * 1.6f, side + float(i % 3) * 1.5f);
            const Ped made = make(word(1), at, 0.f);
            if (!exists(made)) {
                say_("PERSONNE PAS CREEE");
                continue;
            }
            vh::invoke<void>(id::SET_ENTITY_HEADING, made, capTo(at, coords(p)));
            vh::invoke<void>(id::SET_ENTITY_AS_MISSION_ENTITY, made, TRUE, TRUE);
            g_made.push_back(made);
            if (one) {
                g_who = made;
                Npc& n = meet(made);
                hold(n);
                n.mode = Mode::Listening, n.lastTalk = now(), n.trust = 4;
            } else {
                vh::invoke<void>(id::TASK_START_SCENARIO_IN_PLACE_HASH, made, joaat("stand_generic"), -1, TRUE, 0u, -1.0f, FALSE);
            }
        }
        WAIT(600);
    } else if (c == "voiture") {
        const Vector3 at = around(num(2, 5.f), num(3, 0.f));
        const uint64_t key = word(1).rfind("0x", 0) == 0 ? std::strtoull(word(1).c_str(), nullptr, 16) : modelKey(word(1).c_str());
        Vehicle v;
        if (spawnVehicle(key, at, capDeg(num(4, 0.f)), &v) && v.valid()) {
            vh::invoke<void>(id::SET_ENTITY_AS_MISSION_ENTITY, v, TRUE, TRUE);
            g_cars.push_back(v);
        } else say_("VOITURE PAS CREEE : " + word(1));
        WAIT(800);
    } else if (c == "volant" && !g_cars.empty()) {
        vh::invoke<void>(id::SET_PED_INTO_VEHICLE, word(1) == "joueur" ? p : g_who, g_cars.back(), int(num(2, -1.f)));
        WAIT(700);
    } else if (c == "parle") {  // il vient de discuter avec le joueur, sans rien promettre
        Npc& n = meet(g_who);
        n.hist.push_back({"salut", "{}"}), n.lastTalk = now(), n.mode = Mode::Listening;
    } else if (c == "parole") {  // comme s'il parlait pendant <secondes>
        g_benchTalk = now() + uint64_t(num(1, 5) * 1000.f);
        Npc& n = meet(g_who);
        n.lastTalk = now(), n.mode = Mode::Listening, n.poseOk = true, n.poseAt = 0;
    } else if (c == "phrase") {  // ce que le joueur a dit, pour la prochaine ligne "dit"
        g_heard = line.substr(7);
    } else if (c == "sort") {
        vh::invoke<void>(id::TASK_LEAVE_ANY_VEHICLE, word(1) == "joueur" ? p : g_who, 0, 0);
        WAIT(2500);
    } else if (c == "heure") {
        vh::invoke<void>(id::SET_CLOCK_TIME, int(num(1, 12)), int(num(2, 0)), 0, FALSE);
    } else if (c == "argent") {
        gameJob([n = int(num(1, 1000))] { say_(fmt("argent mis a %d : %s", n, wallet::text(wallet::set(n)))); });
        WAIT(500);
    } else if (c == "sale") {
        g_dirty = int(num(1, 1000));
    } else if (c == "recherche") {
        for (int i = 0; i < int(num(1, 1)); ++i) vh::invoke<void>(id::VI_RAISE_PLAYER_WANTED_LEVEL, p, 1);
        WAIT(500);
    } else if (c == "arme") {
        const Ped to = word(1) == "joueur" ? p : g_who;
        gameJob([to] { armIfNeeded(to); });
        WAIT(1200);
    } else if (c == "degats") {
        const Ped to = word(1) == "joueur" ? p : word(1) == "gens" && !g_made.empty() ? g_made.back() : g_who;
        vh::invoke<void>(id::SET_ENTITY_HEALTH, to, int(num(2, 0)), Entity{}, FALSE, FALSE);
        WAIT(600);
    } else if (c == "feu") {
        vh::invoke<void>(id::SET_ENTITY_INVINCIBLE, p, BOOL(word(1) != "mortel"));
    } else if (c == "attaque" && !g_made.empty()) {  // le dernier cree s'en prend au joueur
        vh::invoke<void>(id::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS, g_made.back(), FALSE);
        vh::invoke<void>(id::TASK_COMBAT_PED, g_made.back(), p, 0, 16);
        WAIT(1500);
    } else if (c == "travail") {
        if (Npc* n = findNpc(g_who)) n->job = word(1), n->wage = 200, n->earned = 300;
    } else if (c == "dit") {
        say_("dit " + line.substr(4));
        answer(line.substr(4));
        WAIT(400);
    } else if (c == "ici") {
        if (const Npc* n = findNpc(g_who)) say_(hereLine(*n));
    } else if (c == "touche") {
        press(word(1)[0], int(num(2, 120)));
    } else if (c == "suit") {
        follow(int(num(1, 20)));
    } else if (c == "pause") {
        WAIT(DWORD(num(1, 1.f) * 1000.f));
    } else if (c == "photo") {
        say_("PHOTO " + g_label + " " + word(1));
        WAIT(1500);
    } else if (c == "camera") {
        camera(word(1) == "pnj" ? Entity(g_who) : word(1) == "joueur" ? Entity(p) : Entity{});
    } else if (c == "marche") {
        const Vector3 to = around(num(1, 6.f), 0.f);
        vh::invoke<void>(id::TASK_GO_STRAIGHT_TO_COORD, p, to, 1.0f, 12000, 0.f, 0.5f);
        WAIT(DWORD(num(1, 6.f) * 700.f));
    } else if (c[0] != '#') {
        say_("commande inconnue : " + line);
    }
}

std::vector<std::string> readScript(uint64_t* stamp) {
    const std::wstring path = g_dir + L"\\LeonidaVoices\\bench.txt";
    WIN32_FILE_ATTRIBUTE_DATA a{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &a)) return {};
    *stamp = uint64_t(a.ftLastWriteTime.dwHighDateTime) << 32 | a.ftLastWriteTime.dwLowDateTime;
    std::vector<std::string> out;
    std::string all;
    if (FILE* f = _wfsopen(path.c_str(), L"rb", _SH_DENYNO)) {
        char b[4096];
        for (size_t n; (n = fread(b, 1, sizeof b, f)) > 0;) all.append(b, n);
        fclose(f);
    }
    for (size_t i = 0; i < all.size();) {
        const size_t j = std::min(all.find('\n', i), all.size());
        std::string l = all.substr(i, j - i);
        i = j + 1;
        while (!l.empty() && (l.back() == '\r' || l.back() == ' ')) l.pop_back();
        out.push_back(l);
    }
    return out;
}

void camFiber() {
    while (true) cameraTick(), scriptWait(0);
}

void fiber() {
    uint64_t done = 0, ready = 0;
    while (true) {
        WAIT(500);
        const Ped p = me();
        if (!exists(p) || !alive(p) || g_paused) {
            ready = 0;
            continue;
        }
        if (!ready) ready = now();
        if (now() - ready < 6000) continue;
        uint64_t stamp = 0;
        const std::vector<std::string> lines = readScript(&stamp);
        if (lines.empty() || stamp == done) continue;
        done = stamp;
        say_(fmt("debut, %zu lignes", lines.size()));
        for (const std::string& l : lines) {
            if (l == "stop") break;
            run(l);
            uint64_t again = 0;
            readScript(&again);
            if (again != stamp) {  // nouveau fichier : on abandonne celui-ci
                say_("nouveau fichier");
                break;
            }
        }
        camera(Entity{});
        wipe();
        vh::invoke<void>(id::SET_ENTITY_INVINCIBLE, me(), FALSE);
        say_("fin");
    }
}

}  // namespace bench
