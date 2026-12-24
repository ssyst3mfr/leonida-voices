# Ecrit src/spots.inc : ou sont, dans la vraie carte du jeu, les objets dont certaines actions ont besoin (panier de basket,
# distributeur, barbecue, coffre...). Un PNJ ne propose l'action que si l'objet est vraiment la.
#
#   py tools/gen_spots.py <dossier placements\levels> [cache.pkl]
#
# Le dossier vient d'un export de la carte (un .json par fichier de carte + interiors.jsonl). Aucune donnee du jeu n'est
# copiee dans le depot : seulement un type d'objet et des coordonnees. Le cache evite de relire les 2,5 Go a chaque essai.
import collections
import glob
import json
import math
import os
import pickle
import re
import sys
from multiprocessing import Pool

OUT = os.path.join(os.path.dirname(__file__), "..", "src", "spots.inc")
KEEP = re.compile(r"^(prop|prefab|mint|gmt)_|pool_water|pool_table|atm_sleeve|_atm$", re.I)


def conj(q):  # la rotation est rangee inversee dans les fichiers de carte
    return (-q[0], -q[1], -q[2], q[3])


def mul(a, b):
    ax, ay, az, aw = a
    bx, by, bz, bw = b
    return (aw * bx + ax * bw + ay * bz - az * by, aw * by - ax * bz + ay * bw + az * bx,
            aw * bz + ax * by - ay * bx + az * bw, aw * bw - ax * bx - ay * by - az * bz)


def turn(q, v):
    x, y, z, w = q
    vx, vy, vz = v
    tx, ty, tz = 2 * (y * vz - z * vy), 2 * (z * vx - x * vz), 2 * (x * vy - y * vx)
    return (vx + w * tx + y * tz - z * ty, vy + w * ty + z * tx - x * tz, vz + w * tz + x * ty - y * tx)


def yaw(q):
    x, y, z, w = q
    return math.degrees(math.atan2(2 * (w * z + x * y), 1 - 2 * (y * y + z * z))) % 360


def one(path):
    j = json.load(open(path, encoding="utf-8"))
    inside = "INTERIOR-LOCAL" in j.get("coordinate_system", "")
    out = []
    for i, e in enumerate(j.get("entities", ())):
        name = e.get("name") or ""
        if not KEEP.search(name) or (not inside and (e.get("lod") or {}).get("level") not in ("HD", "ORPHAN_HD")):
            continue
        p = e.get("position")
        if p is None:
            t = e["gltf"]["translation"]
            p = [t[0], -t[2], t[1]]
        out.append((i, name, p, e.get("rotation")))
    return os.path.basename(path), inside, out


def load(folder):
    spots, rooms = [], {}  # (nom, x, y, z, cap, dedans, facultatif)
    with Pool(8) as pool:
        for fn, inside, out in pool.imap_unordered(one, glob.glob(os.path.join(folder, "*.json")), chunksize=32):
            if inside:
                rooms[fn] = {o[0]: o for o in out}
            else:
                spots += [(n, *p, yaw(conj(r)) if r else 0, 0, 0) for _, n, p, r in out]
    for line in open(os.path.join(folder, "interiors.jsonl"), encoding="utf-8"):
        j = json.loads(line)
        room = rooms.get(j["interior_file"].split("@")[1] + ".json", {})
        at, q = j["position"], j["rotation_world"]
        for optional, ids in ((0, j["entities"]), (1, j["entity_set_entities"])):
            for i in ids:
                o = room.get(i.get("index", -1) if isinstance(i, dict) else i)
                if o:
                    v = turn(q, o[2])
                    spots.append((o[1], at[0] + v[0], at[1] + v[1], at[2] + v[2], yaw(mul(q, conj(o[3]))) if o[3] else 0, 1, optional))
    return spots


# type -> (noms de modeles, un seul gardé tous les N metres)
KINDS = [
    ("Hoop", r"^prop_am_basketball_(hoop|stand)_\d", 3),
    ("Cards", r"^prop_am_playing_cards", 3),
    ("CardSeat", None, 1),
    ("Atm", r"^prop_am_atm_(?!receipt)|^ma_ssf_05_atm$", 1.5),
    ("Grill", r"^prop_am_(bbq_0|beach_bbq|charcoal_bbq|cooker_0|stove_|flattop)|^mint_(grill_commercial|kitchengrill|cooker_hob)", 4),
    ("Gym", r"^prop_am_(gym_(cable|fly|rack_power|treadmill)|weight_bench|upright_bench|incline_weight|leg_press|punching_bag_\d|exercise_bike)", 6),
    ("Pump", r"^prop_am_gaspump_", 5),
    ("Safe", r"^prop_am_rob_safe_", 1.5),
    ("Till", r"^prop_am_till_0", 5),
    ("Jewel", r"^prop_am_(jewel_counter|jewel_display|display_jeweller)", 12),
    ("Cctv", r"^prop_am_cctv_(camera|camprison)_\d", 40),
    ("Elec", r"^(prop|prefab)_am_electricbox_", 45),
    ("TvSeat", None, 1.5),
    ("Chair", r"^prop_am_chair_(?!stool)", 30),
    ("Bed", r"^prop_am_bed_(double|king|queen|twin|fold)|^mint_bed_love", 4),
    ("Weed", r"^prop_am_(weed_(branch|box)|pill_press|mixer_drugs|coke_mold|coke_blender)|^mint_(weed_grow_box|cannabis_silo)|^prefab_am_hydroponic", 12),
    ("Garden", r"^prop_am_(rake_shrub|garden_shelves|wheelbarrow|wateringcan|lawnmower|tool_rake|hedge_trimmer)", 20),
    ("Site", r"^prop_am_(cement_mixer|scaffold_|tool_sawhorse|construction_lift_0|tool_jackhammer|cement_bags)", 20),
    ("Lounger", r"^prop_am_lounger_", 25),
    ("Mannequin", r"^prop_am_mannequin_\d|^gmt_mannequin_proxy|^prop_am_jewel_bust|^prefab_am_fakeint_(mannequin|jewel)", 15),
    ("Shelf", r"^prop_am_shelf_(metal|com|warehouse|storage|boxes|grocery|1m_grocery|2m_grocery)", 15),
    ("Pool", r"_pool_water", 3),
]
SEAT = re.compile(r"^prop_am_(sofa|couch|chair)_(?!stool)", re.I)
TV = re.compile(r"^prop_am_tv_\d", re.I)


# Centre du cercle de chaque panier dans le repere de son modele : distance devant (vers -Y) et hauteur, mesurees sur les 9 modeles.
RIM = {"hoop_01a": (2.22, 3.21), "hoop_01b": (2.22, 3.21), "hoop_01c": (0.39, 0.0), "hoop_01d": (0.36, 0.39), "hoop_01e": (0.36, 0.39),
       "hoop_01f": (0.37, 0.0), "hoop_02a": (2.39, 3.03), "hoop_03a": (1.12, -1.26), "stand_01a": (1.39, 2.64)}


def rims(spots):  # la position devient celle du cercle, le cap montre le terrain
    for s in spots:
        r = RIM.get(s[0].lower()[len("prop_am_basketball_"):])
        if r:
            a = math.radians(s[4] + 180)
            yield (s[0], s[1] - math.sin(a) * r[0], s[2] + math.cos(a) * r[0], s[3] + r[1], (s[4] + 180) % 360, s[5], s[6])


def card_seats(spots):  # la chaise tournee vers un jeu de cartes, a portee de main
    cells = collections.defaultdict(list)
    for s in spots:
        if re.match(r"^prop_am_chair_", s[0], re.I):
            cells[int(s[1] // 3), int(s[2] // 3), s[5]].append(s)
    for c in spots:
        if not c[0].lower().startswith("prop_am_playing_cards"):
            continue
        best = None
        for i in (-1, 0, 1):
            for k in (-1, 0, 1):
                for s in cells.get((int(c[1] // 3) + i, int(c[2] // 3) + k, c[5]), ()):
                    dx, dy, face = c[1] - s[1], c[2] - s[2], math.radians(s[4] + 180)
                    d = math.hypot(dx, dy)
                    if 0.3 < d < 2.2 and 0.3 < c[3] - s[3] < 1.2 and (-math.sin(face) * dx + math.cos(face) * dy) / d > 0.5 and (not best or d < best[0]):
                        best = (d, s)
        if best:
            yield best[1]


def tv_seats(spots):  # canape ou chaise tourne vers une tele, a 1,5-6 m, dans la meme piece
    cells = collections.defaultdict(list)
    for s in spots:
        if TV.match(s[0]):
            cells[int(s[1] // 6), int(s[2] // 6), s[5]].append(s)
    for s in spots:
        if not SEAT.match(s[0]):
            continue
        face = math.radians(s[4] + 180)  # le dossier est a l'avant du modele : on s'assoit dos a lui
        cx, cy = int(s[1] // 6), int(s[2] // 6)
        for i in (-1, 0, 1):
            for k in (-1, 0, 1):
                for t in cells.get((cx + i, cy + k, s[5]), ()):
                    dx, dy = t[1] - s[1], t[2] - s[2]
                    d = math.hypot(dx, dy)
                    if 1.5 < d < 6 and -0.5 < t[3] - s[3] < 2.5 and (-math.sin(face) * dx + math.cos(face) * dy) / d > 0.8:
                        yield s
                        break


def main():
    cache = sys.argv[2] if len(sys.argv) > 2 else None
    if cache and os.path.exists(cache):
        spots = pickle.load(open(cache, "rb"))
    else:
        spots = load(sys.argv[1])
        if cache:
            pickle.dump(spots, open(cache, "wb"), protocol=4)
    spots = [s for s in spots if not s[6]]  # ce qui depend de l'etat de la partie n'est pas sur : ecarte
    by_name = collections.defaultdict(list)
    for s in spots:
        by_name[s[0]].append(s)
    starts, rows = [], []
    for kind, pattern, space in KINDS:
        starts.append(len(rows))
        if pattern:
            r = re.compile(pattern, re.I)
            found = [s for n, l in by_name.items() if r.search(n) for s in l]
            if kind == "Hoop":
                found = list(rims(found))
        else:
            found = list(tv_seats(spots) if kind == "TvSeat" else card_seats(spots))
        seat = kind in ("Chair", "TvSeat", "CardSeat")
        kept = {}
        for s in sorted(found, key=lambda s: s[1:4]):
            kept.setdefault((round(s[1] / space), round(s[2] / space), round(s[3] / 4), s[5]), s)
        for s in sorted(kept.values(), key=lambda s: s[1]):
            h = (round(s[4] + (180 if seat else 0)) % 360) + (1000 if s[5] else 0)
            rows.append((round(s[1] * 10), round(s[2] * 10), max(-32000, min(32000, round(s[3] * 10))), h))
        print(f"{kind:10} {len(found):6} trouves, {len(kept):5} gardes ({sum(1 for s in kept.values() if s[5])} dedans)")
    starts.append(len(rows))
    with open(OUT, "w", encoding="utf-8", newline="\n") as w:
        w.write("// Genere par tools/gen_spots.py : ne pas modifier a la main.\n"
                "// Ou sont, dans la vraie carte, les objets dont certaines actions ont besoin.\n")
        w.write("enum class Spot : int { " + ", ".join(k for k, _, _ in KINDS) + ", Count };\n")
        w.write("struct SpotPos { int32_t x, y; int16_t z, h; };  // decimetres ; h : cap en degres, + 1000 dans un interieur\n")
        w.write("const int kSpotStart[] = {" + ", ".join(map(str, starts)) + "};\n")
        w.write("const SpotPos kSpots[] = {\n")
        line = ""
        for r in rows:
            c = "{%d,%d,%d,%d}," % r
            if len(line) + len(c) > 150:
                w.write(line + "\n")
                line = ""
            line += c
        w.write(line + "\n};\n")
    print(len(rows), "positions,", os.path.getsize(OUT) // 1024, "Ko")


if __name__ == "__main__":
    main()
