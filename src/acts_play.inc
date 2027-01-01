// Loisirs et petits metiers a un vrai endroit de la carte (here_acts.h) : barbecue, jardin, salle de sport, piscine, panier de
// basket, table de cartes. Inclus en dernier : hereTick() et hereActs() reunissent toutes les actions liees a l'endroit.

bool cantReach(const Ped& ped, const char* act) {  // faux : on l'a interrompu, rien a dire
    if (onJob(ped, act)) tell(T3("%s can't get there", "%s ne peut pas y aller", "%s oraya gidemiyor"), nameOf(ped));
    return false;
}
// Personne n'est deja assis la.
bool freeSeat(Vector3 at) {
    for (const Ped& o : nearbyPeds(me()))
        if (o != g_scene.ped && alive(o) && flat(coords(o), at) < 0.8f) return false;
    return flat(coords(me()), at) > 0.8f;
}
// Va pres d'un objet. Un gros (echafaudage, banc de musculation) l'arrete avant : bon aussi s'il ne peut plus avancer tout pres.
bool walkBy(const Ped& ped, const char* act, Vector3 at, float reach) {
    uint64_t next = 0, still = now() + 5000;
    at.z = coords(ped).z;
    return waitFor(ped, act, 35000, [&] {
               const float d = flat(coords(ped), at);
               if (speedOf(ped) > 0.3f) still = now() + 1800;
               if (d <= reach || (d <= reach + 1.8f && now() > still)) return true;
               if (now() >= next) next = now() + 7000, goTo(ped, at, 1.6f);
               return false;
           }) || cantReach(ped, act);
}
bool sitAt(const Ped& ped, const char* act, const SpotHit& seat, uint32_t scenario) {
    if (!walkBy(ped, act, seat.at, 1.1f)) return false;
    playAt(ped, scenario, seat.at, capDeg(seat.h));
    return true;
}
bool wallAround(const Ped& ped, float range, Vector3* at) {  // le mur le plus proche, dans 8 directions
    const Vector3 c = coords(ped);
    bool ok = false;
    for (int i = 0; i < 8; ++i) {
        const Vector3 d = dirOf(45.f * float(i));
        Vector3 w;
        if (!probeWall(vec(c.x, c.y, c.z + 0.4f), vec(c.x + d.x * range, c.y + d.y * range, c.z + 0.4f), ped, &w)) continue;
        ok = true, range = std::max(0.3f, flat(w, c)), *at = w;
    }
    return ok;
}

// ---------------------------------------------------------------------------------------------------------------
// Une animation du jeu a cote (ou assis sur) l'objet qui va avec. Certaines n'existent que pour un homme ou une femme.
// ---------------------------------------------------------------------------------------------------------------
struct Leisure {
    const char* act;
    Spot kind;
    float reach, stand;  // recherche ; distance de l'objet (0 : assis dessus)
    uint32_t man, woman;
};
const Leisure kLeisure[] = {
    {"cook", Spot::Grill, 25.f, 0.9f, 0x16A3A5B3, 0},              // coupe des legumes
    {"garden", Spot::Garden, 30.f, 1.1f, 0x802A21FA, 0xF585EC47},  // taille-haie, arrosoir
    {"drill", Spot::Site, 35.f, 1.2f, 0x4EDF0519, 0},
    {"clean_weapon", Spot::Chair, 25.f, 0.f, 0x34A2ABE4, 0},
    {"makeup", Spot::Chair, 25.f, 0.f, 0, 0x089A2D90},
    {"watch_tv", Spot::TvSeat, 15.f, 0.f, 0xA16BAC02, 0xA16BAC02},
    {"inventory", Spot::Shelf, 20.f, 0.9f, 0x06F53FB5, 0},
    {"window_shop", Spot::Mannequin, 25.f, 2.0f, 0x1B0344F7, 0x1B0344F7},
    {"gym", Spot::Gym, 25.f, 1.1f, 0xF468EA13, 0x30CF8238},        // halteres, abdominaux
    {"sunscreen", Spot::Lounger, 30.f, 1.1f, 0x663E823F, 0x663E823F},
};
void leisureJob(Ped ped, const Leisure& l, SpotHit at, uint64_t ms) {
    const uint32_t scenario = vh::invoke<bool>(id::IS_PED_MALE, ped) ? l.man : l.woman;
    if (!scenario) return;
    if (l.stand <= 0.f) {
        if (!sitAt(ped, l.act, at, scenario)) return;
    } else {
        if (!walkBy(ped, l.act, at.at, l.stand + 0.4f)) return;
        Vector3 to = at.at, wall;
        if (l.kind == Spot::Site && wallAround(ped, 7.f, &wall) && walkTo(ped, l.act, vec(wall.x, wall.y, coords(ped).z), 0.9f, 8000)) to = wall;
        face(ped, to, 1100);
        WAIT(1100);
        if (!onJob(ped, l.act)) return;
        playHere(ped, scenario);
    }
    waitFor(ped, l.act, ms, [] { return false; });
    if (onJob(ped, l.act)) stopTask(ped);
}

// Piscine : au bord, droit dans l'eau, puis il nage d'un cote a l'autre et ressort la ou il etait.
void swimJob(Ped ped, SpotHit pool, uint64_t ms) {
    const char* act = "swim_pool";
    const Vector3 start = coords(ped);
    auto wet = [&] { return safe<bool>(id::IS_ENTITY_IN_WATER, ped); };
    auto straight = [&](Vector3 at) {
        safe<void>(id::TASK_GO_STRAIGHT_TO_COORD, ped, at.x, at.y, at.z, 1.6f, uint64_t(15000), 0, uint64_t(0), 0.4f, 0.f, 0);
    };
    uint64_t next = 0;
    bool in = waitFor(ped, act, 22000, [&] {
        if (now() >= next) next = now() + 7000, goTo(ped, vec(pool.at.x, pool.at.y, start.z), 1.6f);
        return wet() || flat(coords(ped), pool.at) < 1.5f;
    });
    if (!onJob(ped, act)) return;
    if (!wet()) straight(pool.at), in = waitFor(ped, act, 14000, wet);
    if (!in && !wet()) return void(cantReach(ped, act));
    const uint64_t end = now() + ms;
    for (int i = 0; now() < end && onJob(ped, act); ++i) {
        const Vector3 d = dirOf(float(irand(0, 359)));
        const float m = i % 2 ? 1.8f : 0.4f;
        straight(vec(pool.at.x + d.x * m, pool.at.y + d.y * m, pool.at.z));
        waitFor(ped, act, uint64_t(irand(5000, 9000)), [] { return false; });
    }
    if (!onJob(ped, act)) return;
    goTo(ped, start, 1.6f);
    if (!waitFor(ped, act, 20000, [&] { return !wet() && flat(coords(ped), start) < 6.f; }) && onJob(ped, act) && wet())
        safe<void>(id::SET_ENTITY_COORDS, ped, start, FALSE, FALSE, FALSE, FALSE, 0.f);  // il ne trouve pas l'echelle
}

// ---------------------------------------------------------------------------------------------------------------
// Basket sur un vrai panier : dribble, tir en suspension, le ballon passe dans le cercle ou rebondit dessus, il va le chercher.
// La position du cercle vient des modeles du jeu (gen_spots.py). Methode de That-RV-Life pour le ballon et les animations.
// ---------------------------------------------------------------------------------------------------------------
struct HeldBall {
    Object o;
    ~HeldBall() { letBounce(vec(0.f, 0.f, 0.f)), releaseEntity(o); }  // il reste sur le terrain, le jeu le range
    void put(Vector3 at) const { safe<void>(id::SET_ENTITY_COORDS, o, at, FALSE, FALSE, FALSE, FALSE, -1.f); }
    void guide() const {  // deplace par nous, image par image
        safe<void>(id::DETACH_ENTITY, o, TRUE, TRUE);
        safe<void>(id::SET_ENTITY_COLLISION, o, FALSE, FALSE, FALSE);
        vh::invoke<void>(id::FREEZE_ENTITY_POSITION, o, TRUE);
    }
    void letBounce(Vector3 speed) const {  // la physique du jeu reprend
        if (!exists(o)) return;
        safe<void>(id::DETACH_ENTITY, o, TRUE, TRUE);
        safe<void>(id::SET_ENTITY_COLLISION, o, TRUE, TRUE, TRUE);
        vh::invoke<void>(id::FREEZE_ENTITY_POSITION, o, FALSE);
        safe<void>(id::SET_ENTITY_DYNAMIC, o, TRUE);
        vh::invoke<void>(id::SET_ENTITY_VELOCITY, o, speed);
    }
};
Vector3 rightHand(const Ped& p) {
    return vh::invoke<Vector3>(id::GET_WORLD_POSITION_OF_ENTITY_BONE, p, vh::invoke<int>(id::GET_ENTITY_BONE_INDEX_BY_NAME, p, int(joaat("skel_r_hand"))));
}
void hoopsJob(Ped ped, SpotHit rim, uint64_t ms) {
    const char* act = "basketball";
    static const uint32_t dribble = joaat("gameplay@sports@basketball@proto@loco@idle_dribble"), dribbleClip = joaat("idle"),
                          shot = joaat("gameplay@sports@basketball@proto@loco@shots@from_idle@jump_shot@ball_up"), shotClip = joaat("shot_fwd_0");
    auto place = [&](float deg, float m) {  // devant le panier, deg de cote
        const Vector3 d = dirOf(rim.h + deg);
        return vec(rim.at.x + d.x * m, rim.at.y + d.y * m, coords(ped).z);
    };
    if (!walkTo(ped, act, place(0.f, 3.8f), 1.3f, 45000, 2.0f)) return void(cantReach(ped, act));
    if (!loadDict(dribble) || !loadDict(shot)) return logf("basket : animations introuvables dans ce jeu");
    HeldBall ball{makeObject(modelKey("prop_am_basketball_01a"), frontOf(ped, 0.5f, 0.3f))};
    if (!ball.o.valid()) return;
    const uint64_t end = now() + ms;
    int made = 0, shots = 0;
    while (now() < end && onJob(ped, act)) {
        face(ped, rim.at, 700);
        WAIT(700);
        // il dribble sur place : le ballon suit sa main, et touche le sol quand elle est en bas
        const float up = aboveGround(ped), floor = coords(ped).z - (up > 0.6f && up < 1.5f ? up : 1.f) + 0.12f;
        ball.guide();
        loopClip(ped, dribble, dribbleClip);
        float lo = 1e9f, hi = -1e9f;
        for (const uint64_t t0 = now(), until = t0 + uint64_t(irand(2600, 4600)); now() < until && onJob(ped, act); WAIT(0)) {
            const Vector3 h = rightHand(ped);
            lo = std::min(lo, h.z), hi = std::max(hi, h.z);
            const float low = hi - lo > 0.08f && now() - t0 > 700 ? (h.z - lo) / (hi - lo) : 1.f;
            ball.put(vec(h.x, h.y, low >= 1.f ? h.z : floor + low * (hi - floor)));
        }
        stopClip(ped, dribble, dribbleClip);
        if (!onJob(ped, act) || !exists(ball.o)) break;
        // tir : le ballon part au sommet du saut
        playClip(ped, shot, shotClip, 1400);
        for (const uint64_t t0 = now(); now() - t0 < 380; WAIT(0)) {
            const Vector3 h = rightHand(ped);
            ball.put(vec(h.x, h.y, h.z + 0.1f));
        }
        ++shots;
        const Vector3 c = coords(ped), h = rightHand(ped), f = forwardOf(ped);
        const Vector3 from = h.z > c.z + 0.5f ? vec(h.x, h.y, h.z + 0.1f) : vec(c.x + f.x * 0.35f, c.y + f.y * 0.35f, c.z + 0.9f);
        const float dx = rim.at.x - from.x, dy = rim.at.y - from.y, d = std::max(0.5f, std::sqrt(dx * dx + dy * dy));
        const bool in = irand(0, 99) < 74 - int(d * 4.f);
        const float side = float(irand(-10, 10)) * 0.02f, off = in ? 0.f : irand(0, 1) ? 0.27f : -0.27f;  // rate : devant ou au fond du cercle
        const Vector3 to = vec(rim.at.x + dx / d * off - dy / d * (in ? 0.f : side), rim.at.y + dy / d * off + dx / d * (in ? 0.f : side), rim.at.z + 0.12f);
        const float T = std::clamp(d / 6.5f, 0.75f, 1.6f);
        for (const uint64_t t0 = now(); exists(ball.o); WAIT(0)) {
            const float u = std::min(1.f, float(now() - t0) / (T * 1000.f));
            ball.put(vec(from.x + (to.x - from.x) * u, from.y + (to.y - from.y) * u, from.z + (to.z - from.z) * u + 4.905f * T * T * u * (1.f - u)));
            if (u >= 1.f) break;
        }
        if (in) {
            ++made;
            for (const uint64_t t0 = now(); now() - t0 < 260 && exists(ball.o); WAIT(0)) {  // a travers le filet
                const float s = float(now() - t0) * 0.001f;
                ball.put(vec(to.x, to.y, to.z - 1.4f * s - 4.905f * s * s));
            }
            ball.letBounce(vec(-dx / d * 0.7f, -dy / d * 0.7f, -3.f));
        } else {
            const float s = off > 0.f ? 1.6f : -2.4f;
            ball.letBounce(vec(dx / d * s - dy / d * side * 6.f, dy / d * s + dx / d * side * 6.f, 2.2f));
        }
        WAIT(1000);
        stopClip(ped, shot, shotClip);
        if (!onJob(ped, act) || !exists(ball.o)) break;
        if (in && made % 3 == 0)
            if (const Gesture* g = gestureOf("thumbs_up"); g && flat(coords(me()), coords(ped)) < 15.f) face(ped, coords(me()), 600), WAIT(600), runGesture(ped, *g);
        walkToEnt(ped, act, ball.o, 1.3f, 9000, 2.2f);  // il va le ramasser ; parti trop loin, il en reprend un
        if (!onJob(ped, act) || !exists(ball.o)) break;
        holdInHand(ball.o, ped, vec(0.f, 0.f, 0.f), vec(0.f, 0.f, 0.f));
        if (now() < end && !walkTo(ped, act, place(float(irand(-45, 45)), float(irand(32, 58)) * 0.1f), 0.8f, 12000, 1.8f) && !onJob(ped, act)) break;
    }
    logf("basket : %d panier(s) sur %d", made, shots);
    if (onJob(ped, act)) stopTask(ped);
}

// ---------------------------------------------------------------------------------------------------------------
// Blackjack contre le PNJ, qui tient la banque, a une table ou il y a un jeu de cartes. Banque : tire jusqu'a 17, blackjack paye
// 3 pour 2, egalite rendue. Clavier E / R / retour arriere, manette A / X / B.
// ---------------------------------------------------------------------------------------------------------------
struct CardGame {
    enum class St { Off, Paying, Play, Bank, End } st = St::Off;
    Ped bank;
    std::string name;
    Vector3 at{};
    int bet = 0, sum = 0, won = 0;  // sum : gagne (ou perdu) par le joueur depuis le debut ; won : cette partie
    std::vector<int> mine, his;     // 0 a 51 : valeur = carte % 13 (0 : as), couleur = carte / 13
    bool shown = false;             // la carte cachee de la banque est retournee
    uint64_t next = 0, at0 = 0;
} g_cards;

bool cardsOpen() { return g_cards.st != CardGame::St::Off; }
int cardsTotal(const std::vector<int>& hand) {
    int sum = 0, aces = 0;
    for (int c : hand) sum += c % 13 == 0 ? (++aces, 11) : std::min(10, c % 13 + 1);
    for (; sum > 21 && aces; --aces) sum -= 10;
    return sum;
}
void drawCard(std::vector<int>& hand) {
    CardGame& c = g_cards;
    int k;
    do k = irand(0, 51);
    while (std::find(c.mine.begin(), c.mine.end(), k) != c.mine.end() || std::find(c.his.begin(), c.his.end(), k) != c.his.end());
    hand.push_back(k);
}
void dealCards() {  // la mise est prise d'abord
    g_cards.st = CardGame::St::Paying;
    gameJob([] {
        CardGame& c = g_cards;
        if (c.st != CardGame::St::Paying) return;
        int64_t cash = 0;
        if (wallet::read(&cash) != wallet::Result::Ok || cash <= c.bet || wallet::set(cash - c.bet) != wallet::Result::Ok) {
            c.st = CardGame::St::Off;
            return status(fmt(T3("You can't cover the $%d bet", "Tu n'as pas les %d $ de la mise", "%d $ bahse paran yetmiyor"), c.bet), 5000);
        }
        c.mine.clear(), c.his.clear(), c.shown = false, c.won = 0;
        for (int i = 0; i < 2; ++i) drawCard(c.mine), drawCard(c.his);
        c.st = cardsTotal(c.mine) == 21 ? CardGame::St::Bank : CardGame::St::Play;
        c.next = now() + 900;
    });
}
void cardsPay(int amount) {
    if (amount <= 0) return;
    const std::string name = g_cards.name;
    gameJob([amount, name] {
        int64_t a = 0, b = 0;
        const wallet::Result r = wallet::credit(me(), amount, &a, &b);
        logf("blackjack : %d $ rendus : %s", amount, wallet::text(r));
        if (r != wallet::Result::Ok) status(fmt(T3("%s wants to give you $%d: %s", "%s veut te donner %d $ : %s", "%s sana %d $ vermek istiyor: %s"), name.c_str(), amount, wallet::text(r)), 7000);
    });
}
void cardsOver(int back) {  // back : ce que le joueur recupere
    CardGame& c = g_cards;
    c.st = CardGame::St::End, c.shown = true, c.next = now() + 40000;
    c.won = back - c.bet, c.sum += c.won;
    cardsPay(back);
}
void cardsClose(bool back) {  // au milieu d'une partie : la mise est perdue s'il se leve, rendue si on l'interrompt
    CardGame& c = g_cards;
    if (c.st == CardGame::St::Play || c.st == CardGame::St::Bank) back ? cardsPay(c.bet) : void(c.sum -= c.bet);
    c.st = CardGame::St::Off;
}
bool cardKey(DWORD k) {
    CardGame& c = g_cards;
    if (now() - c.at0 < 400) return true;
    const bool one = k == 'E' || k == VK_RETURN || k == VK_SPACE, two = k == 'R' || k == VK_DELETE;
    if (k == VK_BACK || k == VK_ESCAPE) cardsClose(false);
    else if (c.st == CardGame::St::Play && one) {
        drawCard(c.mine);
        if (cardsTotal(c.mine) > 21) cardsOver(0);
        else if (cardsTotal(c.mine) == 21) c.st = CardGame::St::Bank, c.next = now() + 700;
    } else if (c.st == CardGame::St::Play && two) c.st = CardGame::St::Bank, c.next = now() + 500;
    else if (c.st == CardGame::St::End && one) dealCards();
    return true;
}
void oneCard(int card, float x, float y, float w, float h, bool hidden) {
    static const char* const ranks[] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    static const char* const suits[] = {"\xE2\x99\xA0", "\xE2\x99\xA5", "\xE2\x99\xA6", "\xE2\x99\xA3"};
    roundRect(x - 0.0008f, y - 0.0012f, w + 0.0016f, h + 0.0032f, 0.007f, 0x00000060);
    roundRect(x, y, w, h, 0.0065f, hidden ? 0x2A2A2AFF : 0xF4F4F4FF);
    if (hidden) return roundRect(x + 0.003f, y + 0.0055f, w - 0.006f, h - 0.011f, 0.004f, 0x3C3C3CFF);
    const uint32_t ink = card / 13 == 1 || card / 13 == 2 ? 0x8C8C8CFF : 0x0A0A0AFF;  // rouges en gris
    menuText(ranks[card % 13], x + 0.0034f, y + 0.004f, 0.022f, ink, 0, 2);
    menuText(suits[card / 13], x + w / 2.f, y + h * 0.42f, 0.034f, ink, 1, 0);
}
void cardsDraw() {
    const CardGame& c = g_cards;
    if (c.mine.empty() || g_menuOpen) return;
    updateAspect();
    const float W = 0.215f, H = 0.352f, x = 0.982f - W, y = 0.33f, pad = 0.012f, cw = 0.0315f, ch = 0.078f;
    const Mirror mirror(x, W);
    roundRect(x - 0.002f, y - 0.001f, W + 0.004f, H + 0.007f, 0.012f, 0x00000038);
    roundRect(x, y, W, H, 0.010f, 0x0A0A0AEE);
    menuText("BLACKJACK", x + pad, y + 0.0105f, 0.0190f, 0xFFFFFFFF, 0, 2);
    menuText(fmt("$%d", c.bet), x + W - pad, y + 0.0105f, 0.0190f, 0x9A9A9AFF, 2, 2);
    auto hand = [&](const std::string& who, const std::vector<int>& cards, float top, bool hide) {
        menuText(who, x + pad, top, 0.0125f, 0x8E8E8EFF, 0, 3);
        menuText(hide ? std::string("?") : std::to_string(cardsTotal(cards)), x + W - pad, top - 0.0015f, 0.0165f, 0xF4F4F4FF, 2, 2);
        const float step = std::min(cw + 0.004f, (W - 2.f * pad - cw) / float(std::max<size_t>(1, cards.size() - 1)));
        for (size_t i = 0; i < cards.size(); ++i) oneCard(cards[i], x + pad + step * float(i), top + 0.0195f, cw, ch, hide && i == 1);
    };
    hand(c.name, c.his, y + 0.043f, !c.shown);
    hand(T3("You", "Toi", "Sen"), c.mine, y + 0.156f, false);
    if (c.st == CardGame::St::End) {
        const std::string t = c.won > 0   ? fmt(T3("You win $%d", "Tu gagnes %d $", "%d $ kazandın"), c.won)
                              : c.won < 0 ? fmt(T3("You lose $%d", "Tu perds %d $", "%d $ kaybettin"), -c.won)
                                          : std::string(T3("Tie: you get your bet back", "Égalité : ta mise est rendue", "Berabere: bahsin iade"));
        menuText(t, x + W / 2.f, y + 0.271f, 0.0200f, 0xFFFFFFFF, 1, 2);
    }
    flatRect(x + pad, y + H - 0.044f, W - 2.f * pad, 0.0011f, 0xFFFFFF16);
    const bool end = c.st == CardGame::St::End, play = c.st == CardGame::St::Play;
    float kx = x + pad;
    auto cap = [&](const char* key, const char* what) {
        const float w = textW(key, 0.0125f, 0.55f) + 0.0065f;
        roundRect(kx, y + H - 0.0325f, w, 0.0175f, 0.004f, 0x262626FF);
        menuText(key, kx + w / 2.f, y + H - 0.0302f, 0.0125f, 0xEDEDEDFF, 1, 3);
        menuText(what, kx + w + 0.004f, y + H - 0.0302f, 0.0130f, 0x9A9A9AFF, 0, 3);
        kx += w + 0.004f + textW(what, 0.0130f, 0.46f) + 0.010f;
    };
    if (play || end) cap(g_lastPad ? "A" : "E", end ? T3("Deal again", "Rejouer", "Yeniden") : T3("Card", "Carte", "Kart"));
    if (play) cap(g_lastPad ? "X" : "R", T3("Stay", "Je reste", "Dur"));
    cap(g_lastPad ? "B" : "\xE2\x86\x90", T3("Leave", "Partir", "Kalk"));
}
void cardsTick(uint64_t t) {
    CardGame& c = g_cards;
    if (!cardsOpen()) return;
    const Ped p = me();
    if (!alive(p) || inVehicle(p) || downed(c.bank) || flat(coords(p), c.at) > 5.5f || (c.st == CardGame::St::End && t > c.next) ||
        vh::invoke<int>(id::GET_PLAYER_WANTED_LEVEL, p) > 0 || vh::invoke<bool>(id::IS_PED_IN_COMBAT, c.bank, Entity{}))
        return cardsClose(true);
    if (c.st == CardGame::St::Bank && t >= c.next) {
        c.next = t + 800;
        const int me21 = cardsTotal(c.mine), him = cardsTotal(c.his);
        const bool natural = me21 == 21 && c.mine.size() == 2, his21 = him == 21 && c.his.size() == 2;
        if (!c.shown) c.shown = true;
        else if (!natural && him < 17) drawCard(c.his);
        else if (natural) cardsOver(his21 ? c.bet : c.bet * 5 / 2);
        else cardsOver(him > 21 || me21 > him ? c.bet * 2 : me21 == him && !his21 ? c.bet : 0);
    }
    cardsDraw();
}
void cardsJob(Ped ped, SpotHit table, int bet) {
    const char* act = "blackjack";
    SpotHit seat;
    const bool sits = nearestSpot(Spot::CardSeat, vec(table.at.x, table.at.y, coords(ped).z), 2.4f, &seat, int(table.inside), freeSeat);
    if (sits) {
        if (!sitAt(ped, act, seat, 0x3E5C6B0D)) return;
    } else {
        if (!walkBy(ped, act, table.at, 1.3f)) return;
        face(ped, table.at);
    }
    const auto near4 = [&] { return !inVehicle(me()) && flat(coords(me()), table.at) < 3.5f; };
    if (!near4()) tell(T3("%s waits for you at the card table", "%s t'attend à la table de cartes", "%s seni kart masasında bekliyor"), nameOf(ped));
    if (waitFor(ped, act, 90000, near4) && !cardsOpen()) {
        g_cards = CardGame{};
        g_cards.bank = ped, g_cards.name = nameOf(ped), g_cards.at = table.at, g_cards.bet = bet, g_cards.at0 = now();
        dealCards();
        waitFor(ped, act, 1500000, [] { return !cardsOpen(); });
        if (cardsOpen() && g_cards.bank == ped) cardsClose(true);
        const int sum = g_cards.sum;
        if (Npc* m = findNpc(ped)) m->wallet = std::max(0, m->wallet - sum);
        if (sum) sayLater(ped, fmt(sum > 0 ? "the player just won $%d from you at blackjack" : "you just won $%d from the player at blackjack", std::abs(sum)));
        note(ped, fmt("you played blackjack: the player %s $%d", sum >= 0 ? "won" : "lost", std::abs(sum)));
    }
    if (onJob(ped, act)) stopTask(ped);
}

bool playAct(Npc& n, const Act& r) {
    const std::string& a = r.name;
    const Scene& s = sceneOf(n);
    const uint64_t ms = n.mode == Mode::Following || n.mode == Mode::Bodyguard ? 45000 : 100000;  // il te suit : moins longtemps
    SpotHit at;
    for (const Leisure& l : kLeisure) {
        if (a != l.act) continue;
        const int side = l.kind == Spot::Mannequin ? -1 : int(s.in);
        const std::function<bool(Vector3)> ok = l.stand > 0.f ? std::function<bool(Vector3)>() : freeSeat;
        if (!nearestSpot(l.kind, s.pos, l.reach, &at, side, ok) && !(a == "sunscreen" && nearestSpot(Spot::Pool, s.pos, 40.f, &at, side)))
            return refuse(n, T3("no free seat", "pas de place libre pour s'asseoir", "boş yer yok"));
        const Leisure* pick = &l;
        if (a == "sunscreen") at.at = s.pos;  // deja a la piscine ou sur la plage : la ou il est
        runJob(n, l.act, ms + 60000, [pick, at, ms](Ped ped) { leisureJob(ped, *pick, at, ms); });
        return true;
    }
    if (a == "swim_pool") {
        if (!nearestSpot(Spot::Pool, s.pos, 40.f, &at, int(s.in))) return refuse(n, T3("no swimming pool here", "pas de piscine ici", "burada havuz yok"));
        runJob(n, "swim_pool", ms + 90000, [at, ms](Ped ped) { swimJob(ped, at, ms); });
        return true;
    }
    if (a == "basketball") {
        if (!nearestSpot(Spot::Hoop, s.pos, 35.f, &at, int(s.in))) return refuse(n, T3("no basketball hoop here", "pas de panier de basket ici", "burada basket potası yok"));
        runJob(n, "basketball", ms + 80000, [at, ms](Ped ped) { hoopsJob(ped, at, ms); });
        return true;
    }
    if (a == "blackjack") {
        if (cardsOpen()) return refuse(n, T3("you're already playing", "tu joues déjà", "zaten oynuyorsun"));
        if (!nearestSpot(Spot::Cards, s.pos, 20.f, &at, int(s.in))) return refuse(n, T3("no card table here", "pas de table de cartes ici", "burada kart masası yok"));
        const int bet = std::clamp(r.n > 0 ? r.n : 50, 5, 5000);
        runJob(n, "blackjack", 1700000, [at, bet](Ped ped) { cardsJob(ped, at, bet); });
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------------------------------------------------
void hereTick() {
    if (g_paused || !exists(me())) return;
    const uint64_t t = now();
    static uint64_t next = 0;
    const bool slow = t >= next;
    if (slow) next = t + 2000;
    marksTick(t), laterTick(t), crimeTick(t, slow), roadblockTick(t), rideActsTick(t, slow), lifeTick(t, slow), cardsTick(t);
    if (slow) fightSlow(t);
}
bool hereActs(Npc& n, const Act& r) {
    return fightAct(n, r) || crimeAct(n, r) || lawAct(n, r) || rideAct(n, r) || lifeAct(n, r) || playAct(n, r);
}
