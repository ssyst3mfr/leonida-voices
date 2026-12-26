// Actions liees a l'endroit : chacune a besoin de quelque chose de reel (objet, lieu, vehicule, personne, role). Elles ne sont
// envoyees a l'IA que quand elles sont possibles la ou se trouve le PNJ (ligne HERE du contexte), et le jeu les refuse sinon.
// need : conditions separees par des espaces, toutes obligatoires ; elles sont jugees par whyNot() (possible.inc).
#pragma once

namespace lv {

struct HereAct {
    const char* name;
    const char* param;  // comme kActs : tgt, car, place, n, text ou ""
    const char* hint;   // pour l'IA, seulement quand le nom ne suffit pas
    const char* need;
};

inline const HereAct kHereActs[] = {
    // --- menaces et bagarres
    {"knock_out", "tgt", "one punch, unconscious", "who foot"},
    {"ambush", "tgt", "wait hidden, then attack", "who foot"},
    {"start_riot", "", "everyone fights", "crowd4"},
    {"put_hit", "tgt", "send hitmen", "who out nocop"},
    {"truce", "", "your gang leaves the player alone", "gang"},
    {"step_between", "", "stop the one attacking the player", "threat foot"},
    {"street_fight", "n", "bare hands, n=bet", "foot pfoot"},
    {"take_hostage", "tgt", "", "who foot nocop"},
    {"kidnap", "tgt", "into the car", "who foot carseat nocop"},
    {"be_hostage", "n", "the player takes YOU hostage; n=ransom you phone your family for, 0=none asked", "foot nocop nothostage"},
    {"go_free", "", "the player releases you", "hostage"},
    {"ransom", "n", "phone the family of the captive (you, if you are the hostage)", "captive nocop"},
    {"interrogate", "tgt", "", "who foot"},
    {"set_fire", "car", "burn a car, no car=the ground", "foot out"},
    {"raid_hideout", "", "attack that gang's place", "hideout"},
    {"airstrike", "tgt", "or map marker", "strike"},
    {"mark_enemies", "", "on the player's map", "enemies"},
    // --- braquages et business louche
    {"collect_loot", "", "search the bodies", "bodies foot"},
    {"shoplift", "", "", "shop foot nocop"},
    {"wear_mask", "", "", "foot nocop mask"},
    {"sell_weapons", "text", "pistol $350|smg $900|shotgun $1200|rifle $2200", "dealer"},
    {"rob_store", "", "", "shop clerk foot nocop"},
    {"rob_truck", "", "armored truck", "truck nocop"},
    {"break_out", "tgt", "free the arrested person", "cuffed foot nocop"},
    {"distract_cops", "", "", "law nocop"},
    {"crack_safe", "", "", "safe foot nocop"},
    {"cut_alarm", "", "", "alarm foot nocop"},
    {"wipe_cameras", "", "", "cctv foot nocop"},
    {"blackout", "", "cut the area's power", "elec lights foot nocop"},
    {"hack_atm", "", "", "atm foot nocop"},
    {"jam_police_radio", "", "", "law nocop"},
    {"remove_tracker", "car", "car no longer wanted", "anycar foot nocop"},
    {"car_alarms", "", "", "parked2 foot"},
    {"launder_money", "n", "robbery cash, for a cut", "nocop dirty"},
    {"sell_goods", "", "sell the player's stock to people", "crowd1 foot nocop"},
    {"run_grow", "", "weed grow, money daily", "weed nocop"},
    {"protection_racket", "", "shop pays daily", "shop clerk nocop"},
    {"chop_car", "car", "for cash", "parked foot nocop"},
    {"tag_wall", "text", "word to paint", "wall foot nocop"},
    {"carry_bag", "", "loot bag into the trunk", "bag anycar foot"},
    {"clean_scene", "", "remove blood", "bodies foot"},
    {"infiltrate_gang", "", "warn the player of attacks", "othergang nocop"},
    {"pay_bail", "n", "", "bail"},
    // --- police
    {"pull_over", "car", "", "cop moving"},
    {"ticket", "n", "0=warning", "cop foot"},
    {"take_to_station", "tgt", "", "cop cuffed"},
    {"roadblock", "", "spike strips", "cop road out"},
    {"close_street", "", "", "cop road out"},
    {"police_heli", "tgt", "follows them", "cop out"},
    {"swat", "tgt", "", "cop out"},
    {"siren", "", "on/off", "service"},
    {"testify", "", "clear the player's name", "law nocop"},
    {"check_papers", "tgt", "no tgt=player", "cop foot"},
    {"breathalyzer", "tgt", "", "cop foot"},
    {"search_person", "tgt", "", "cop foot"},
    {"search_car", "car", "", "cop anycar foot"},
    {"uncuff", "tgt", "", "cop cuffed foot"},
    // --- secours
    {"call_ambulance", "", "", "hurt"},
    {"revive", "tgt", "", "down foot"},
    {"call_firefighters", "", "", "fire"},
    {"put_out_fire", "", "", "fire foot"},
    {"tow_truck", "car", "tow it away", "parked road"},
    // --- vehicules
    {"fly", "place", "helicopter, me=come to the player", "heli"},
    {"drive_boat", "place", "", "boat"},
    {"parachute", "", "", "high"},
    {"honk", "", "", "wheel"},
    {"flash_lights", "", "", "wheel"},
    {"window_down", "", "", "incar"},
    {"window_up", "", "", "incar"},
    {"blinkers", "text", "left|right|hazard|off", "wheel"},
    {"pull_aside", "", "let the player pass", "wheel"},
    {"ride_in_bed", "", "back of the pickup", "pickup foot"},
    {"bring_my_car", "", "the player's car", "mycar"},
    {"shoot_from_heli", "tgt", "", "inheli armed"},
    {"change_radio", "text", "next|off", "radio"},
    {"paint_car", "text", "color", "anycar foot"},
    {"tune_car", "text", "engine|brakes|tires", "anycar foot"},
    {"refuel", "", "", "pump anycar"},
    {"hitch_trailer", "", "", "trailer"},
    {"ride_horse", "", "", "horse foot"},
    {"sleep_over", "", "player sleeps till morning", "bed"},
    {"buy_car", "n", "the player's car", "mycar"},
    // --- travail
    {"hire", "text", "player gives you a job: guard|driver|dealer|clerk...; n=pay a day", "nojob"},
    {"fired", "", "player fires you", "job"},
    {"get_raise", "n", "", "job"},
    {"train", "", "level up, player pays", "job"},
    {"collect_earnings", "", "hand over the money made", "job"},
    {"serve_customer", "", "", "counter crowd1 foot"},
    {"refuse_customer", "", "", "counter crowd1 foot"},
    {"taxi_fare", "place", "player is your taxi driver, you pay", "pwheel"},
    {"delivery_job", "n", "deliver for the player, bring the cash back", "foot"},
    // --- vie sociale
    {"hold_hands", "", "", "foot pfoot"},
    {"meet_later", "place", "n=hour 0-23", "nostory"},
    {"send_location", "", "show you on the player's map", ""},
    {"set_gps", "place", "on the player's map", ""},
    {"bring_friend", "", "call a friend over", "out"},
    {"matchmake", "tgt", "set them up with someone", "crowd2 foot"},
    {"throw_party", "", "", "crowd3 foot"},
    {"copy_outfit", "tgt", "no tgt=the player's", "foot dress"},
    {"move_in", "", "live here", "house nostory"},
    {"gather_crowd", "", "", "crowd3"},
    {"post_photo", "text", "of the player, online: the caption", ""},
    {"tell_press", "text", "the headline", "news"},
    // --- loisirs et petits metiers
    {"cook", "", "", "grill foot man"},
    {"garden", "", "", "plants foot"},
    {"drill", "", "", "site foot man"},
    {"clean_weapon", "", "", "seat armed man foot"},
    {"makeup", "", "", "seat foot woman"},
    {"watch_tv", "", "", "tv foot"},
    {"inventory", "", "", "shelves foot man"},
    {"sunscreen", "", "", "sun foot"},
    {"swim_pool", "", "", "pool foot"},
    {"window_shop", "", "", "window foot"},
    {"gym", "", "work out on the machines here", "gym foot"},
    {"basketball", "", "", "hoop foot"},
    {"blackjack", "n", "card game with the player, n=bet", "cards foot pfoot"},
};

inline const HereAct* hereAct(const std::string& a) {
    for (const HereAct& h : kHereActs)
        if (a == h.name) return &h;
    return nullptr;
}

// Celles qui ne coupent pas ce qu'il fait (appel, message, reglage de la voiture, accord avec le joueur).
inline bool hereInstant(const std::string& a) {
    static const char* const k[] = {"put_hit", "truce", "mark_enemies", "airstrike", "ransom", "sell_weapons", "distract_cops", "jam_police_radio",
                                    "launder_money", "run_grow", "pay_bail", "police_heli", "swat", "siren", "pull_aside",
                                    "call_ambulance", "call_firefighters", "tow_truck", "honk", "flash_lights", "window_down", "window_up", "blinkers",
                                    "change_radio", "hire", "fired", "get_raise", "train", "collect_earnings", "send_location", "set_gps",
                                    "bring_friend", "move_in", "post_photo", "tell_press", "meet_later", "sleep_over"};
    for (const char* x : k)
        if (a == x) return true;
    return false;
}

// Noms que l'IA invente parfois pour ces actions.
inline const char* hereAlias(const std::string& a) {
    static const char* const al[][2] = {
        {"knockout", "knock_out"}, {"ko", "knock_out"}, {"riot", "start_riot"}, {"hire_hitman", "put_hit"}, {"hit_squad", "put_hit"},
        {"contract", "put_hit"}, {"make_peace", "truce"}, {"peace", "truce"}, {"fight_for_money", "street_fight"}, {"boxing", "street_fight"},
        {"hostage", "take_hostage"}, {"become_hostage", "be_hostage"}, {"call_family", "ransom"}, {"pay_ransom", "ransom"}, {"be_released", "go_free"}, {"abduct", "kidnap"}, {"question", "interrogate"}, {"burn", "set_fire"}, {"burn_car", "set_fire"},
        {"start_fire", "set_fire"}, {"light_fire", "set_fire"}, {"call_airstrike", "airstrike"}, {"loot", "collect_loot"},
        {"loot_bodies", "collect_loot"}, {"grab_loot", "collect_loot"}, {"steal_from_shop", "shoplift"}, {"mask_on", "wear_mask"},
        {"put_on_mask", "wear_mask"}, {"sell_weapon", "sell_weapons"}, {"sell_gun", "sell_weapons"}, {"buy_weapon", "sell_weapons"},
        {"rob_shop", "rob_store"}, {"hold_up", "rob_store"}, {"rob_armored_truck", "rob_truck"}, {"rescue", "break_out"},
        {"free", "break_out"}, {"diversion", "distract_cops"}, {"open_safe", "crack_safe"}, {"disable_alarm", "cut_alarm"},
        {"disable_cameras", "wipe_cameras"}, {"hack_cameras", "wipe_cameras"}, {"cut_power", "blackout"}, {"power_cut", "blackout"},
        {"jam_radio", "jam_police_radio"}, {"launder", "launder_money"}, {"sell_drugs", "sell_goods"}, {"deal", "sell_goods"},
        {"protection", "protection_racket"}, {"dismantle_car", "chop_car"}, {"graffiti", "tag_wall"}, {"tag", "tag_wall"},
        {"clean_blood", "clean_scene"}, {"infiltrate", "infiltrate_gang"}, {"bail", "pay_bail"}, {"traffic_stop", "pull_over"},
        {"write_ticket", "ticket"}, {"fine", "ticket"}, {"take_to_jail", "take_to_station"}, {"spike_strip", "roadblock"},
        {"call_swat", "swat"}, {"call_helicopter", "police_heli"}, {"breath_test", "breathalyzer"}, {"alcohol_test", "breathalyzer"},
        {"frisk", "search_person"}, {"search", "search_person"}, {"check_id", "check_papers"}, {"ask_papers", "check_papers"},
        {"remove_cuffs", "uncuff"}, {"ambulance", "call_ambulance"}, {"cpr", "revive"}, {"resuscitate", "revive"},
        {"firefighters", "call_firefighters"}, {"extinguish", "put_out_fire"}, {"tow", "tow_truck"}, {"call_tow_truck", "tow_truck"},
        {"tow_car", "tow_truck"}, {"fly_to", "fly"}, {"sail", "drive_boat"}, {"horn", "honk"}, {"headlights", "flash_lights"},
        {"turn_signal", "blinkers"}, {"let_me_pass", "pull_aside"}, {"get_in_bed", "ride_in_bed"}, {"valet", "bring_my_car"},
        {"fetch_my_car", "bring_my_car"}, {"radio", "change_radio"}, {"next_song", "change_radio"}, {"radio_off", "change_radio"},
        {"repaint_car", "paint_car"}, {"upgrade_car", "tune_car"}, {"fill_up", "refuel"}, {"attach_trailer", "hitch_trailer"},
        {"get_on_horse", "ride_horse"}, {"sleep_here", "sleep_over"}, {"purchase_car", "buy_car"}, {"work_for_player", "hire"},
        {"get_hired", "hire"}, {"accept_job", "hire"}, {"quit_job", "fired"}, {"raise", "get_raise"}, {"give_raise", "get_raise"},
        {"give_earnings", "collect_earnings"}, {"take_taxi", "taxi_fare"}, {"delivery", "delivery_job"}, {"take_hand", "hold_hands"},
        {"hold_hand", "hold_hands"}, {"plan_meeting", "meet_later"}, {"share_location", "send_location"}, {"party", "throw_party"},
        {"dress_like_me", "copy_outfit"}, {"live_here", "move_in"}, {"post_picture", "post_photo"}, {"call_press", "tell_press"},
        {"barbecue", "cook"}, {"bbq", "cook"}, {"gardening", "garden"}, {"put_on_makeup", "makeup"}, {"tv", "watch_tv"},
        {"swim", "swim_pool"}, {"play_basketball", "basketball"}, {"shoot_hoops", "basketball"}, {"play_blackjack", "blackjack"},
        {"play_cards", "blackjack"}, {"cards", "blackjack"},
    };
    for (const auto& x : al)
        if (a == x[0]) return x[1];
    return nullptr;
}

}  // namespace lv
