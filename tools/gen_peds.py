# Genere src/peds.inc : identifiant 64 bits du modele de PNJ -> profil (sexe, age, role, accents possibles).
# Source : les noms de modeles du jeu (champ "model") du catalogue names.json de Menyoo DX12, lu a la compilation
# seulement. Seuls les noms de modeles du jeu sont repris, pas les libelles de Menyoo.
import json, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = sys.argv[1] if len(sys.argv) > 1 else 'names.json'  # Menyoo DX12 : menyooStuff\names.json

# Accents (identifiants courts, decrits dans voices.cpp). Groupes ponderes par profil.
FLORIDA = {'latino': 22, 'cuban': 14, 'haitian': 10, 'african': 6, 'antillais': 5, 'jamaican': 5, 'american': 18, 'southern': 10, 'newyork': 6, 'quebec': 4}
AFRO = {'haitian': 32, 'african': 26, 'antillais': 18, 'jamaican': 18, 'american': 6}
HIPHOP = {'haitian': 22, 'african': 16, 'antillais': 12, 'jamaican': 12, 'latino': 22, 'cuban': 8, 'american': 8}
LATIN = {'latino': 55, 'cuban': 35, 'brazilian': 10}
SOUTH = {'southern': 85, 'american': 15}
TOURIST = {'british': 16, 'german': 14, 'quebec': 14, 'brazilian': 12, 'italian': 12, 'russian': 10, 'newyork': 10, 'american': 12}
RICH = {'newyork': 35, 'american': 35, 'italian': 10, 'quebec': 10, 'russian': 10}
STREET = {'southern': 25, 'american': 25, 'haitian': 15, 'african': 5, 'latino': 20, 'cuban': 10}
COPS = {'american': 45, 'southern': 30, 'latino': 15, 'haitian': 5, 'newyork': 5}

# Profils des passants (a_*) : mot du modele -> (role, accents)
AMBIENT = [
    ('genpopcuban', 'Cuban local', {'cuban': 100}),
    ('hiphop', 'hip-hop kid', HIPHOP), ('basketball', 'basketball player', HIPHOP),
    ('localnightlife', 'local out partying', {'latino': 30, 'cuban': 15, 'haitian': 15, 'african': 8, 'jamaican': 8, 'american': 24}),
    ('nightlife', 'clubber', {'latino': 30, 'cuban': 15, 'haitian': 12, 'jamaican': 8, 'american': 20, 'brazilian': 15}),
    ('partyredneck', 'redneck partier', SOUTH), ('urbanredneck', 'city redneck', SOUTH), ('trailerpark', 'trailer park local', SOUTH),
    ('swampfolk', 'swamp folk', SOUTH), ('genpoppoorrural', 'poor rural local', SOUTH), ('genpoprural', 'rural local', SOUTH),
    ('mudpark', 'mud park fan', SOUTH), ('ruralhippie', 'rural hippie', SOUTH), ('hiker', 'hiker', {'american': 60, 'southern': 20, 'german': 20}),
    ('touristbeachpop', 'beach tourist', TOURIST), ('touristglam', 'glamorous tourist', TOURIST), ('touristhigh', 'rich tourist', TOURIST),
    ('scubaboat', 'scuba diver tourist', TOURIST), ('tourist', 'tourist', TOURIST),
    ('retireeparty', 'party retiree', RICH), ('retiree', 'retiree', RICH), ('golfer', 'golfer', RICH), ('sugardaddy', 'sugar daddy', RICH),
    ('corporate', 'office worker', RICH), ('vicecityphony', 'Vice City poser', {'american': 50, 'newyork': 50}),
    ('sugarbaby', 'sugar baby', {'latino': 30, 'american': 25, 'haitian': 10, 'jamaican': 5, 'russian': 15, 'brazilian': 15}),
    ('vagrant', 'homeless person', STREET), ('junkie', 'junkie', STREET), ('tweaker', 'tweaker', STREET),
    ('localbeachpop', 'local at the beach', FLORIDA), ('beachpop', 'beachgoer', FLORIDA), ('activewear', 'local in sportswear', FLORIDA),
    ('cyclist', 'cyclist', FLORIDA), ('fitness', 'gym regular', FLORIDA), ('shopping', 'shopper', FLORIDA), ('genpop', 'local', FLORIDA),
    ('local', 'local', FLORIDA),
]

# Metiers (s_*), gangs (g_*), autres : mots-cles -> (role, accents)
KEYWORDS = [
    (r'swat|tactical', 'SWAT officer', COPS), (r'police|cop|sheriff|trooper|deputy', 'police officer', COPS),
    (r'security|guard|bouncer', 'security guard', STREET), (r'medic|medical|doctor|nurse|paramedic', 'medic', FLORIDA),
    (r'firefight|fireman', 'firefighter', COPS), (r'army|military|soldier|marine', 'soldier', COPS),
    (r'bar|bartend|waiter|waitress|hospitality|valet|hotel|chef|cook|food|vendor|clerk|store|shop|cashier|staff|rental|ammunation',
     'service worker', FLORIDA),
    (r'dancer|strip|stripper', 'dancer', {'latino': 35, 'cuban': 15, 'american': 25, 'haitian': 10, 'brazilian': 15}),
    (r'dj', 'DJ', HIPHOP), (r'construct|worker|mechanic|farmer|fisher|dock|port|truck|driver|taxi|pilot', 'worker', STREET),
    (r'mara|polilla|negra|cartel|latin', 'gang member', LATIN), (r'fap|san4san|kalaga|gang', 'gang member', HIPHOP),
    (r'biker|bikbr|clubh', 'biker', SOUTH), (r'racer|streetrac', 'street racer', FLORIDA), (r'cigar', 'cigar lounge regular', {'cuban': 70, 'latino': 30}),
]

HUMAN_PREFIXES = ('a', 's', 'g', 'cs', 'csc', 'ie', 'm', 'cmp', 'ex', 'com', 'css', 'fro', 'act', 'sfh', 'ho', 'cti')


def profile(model):
    p = model.split('_')
    gender = 'f' if '_f_' in model or model.startswith(('a_f', 's_f', 'g_f')) or re.search(r'_f_\d\d$', model) else 'm'
    age = 'x'
    if p[0] in ('a', 's', 'g') and len(p) > 2 and p[2] in ('y', 'm', 'o', 'x'):
        age = p[2]
    role, accents = None, None
    if p[0] == 'a':
        word = p[4] if len(p) > 4 else ''
        for key, r, acc in AMBIENT:
            if word == key or (key in word and word.startswith(key)):
                role, accents = r, acc
                break
    if role is None:
        for rx, r, acc in KEYWORDS:
            if re.search(rx, model):
                role, accents = r, acc
                break
    if role is None:
        role, accents = 'local', FLORIDA
    if 'senior' in model or age == 'o':
        role = 'older ' + role if not role.startswith(('older', 'retiree')) else role
    elif age == 'y':
        role = 'young ' + role if not role.startswith('young') else role
    return gender, age, role, accents


def main():
    peds = json.load(open(SRC, encoding='utf-8'))['peds']
    accents = sorted({a for _, _, acc in AMBIENT for a in acc} | {a for _, _, acc in KEYWORDS for a in acc} | set(FLORIDA))
    out = ['// Genere par tools/gen_peds.py (noms de modeles du jeu). Ne pas modifier a la main.',
           '// accents : ' + ' '.join(accents),
           'static const char* const kAccentIds[] = {' + ', '.join(f'"{a}"' for a in accents) + '};',
           'struct PedProfile { uint64_t model; char gender, age; const char* role; uint8_t w[%d]; bool named; };' % len(accents),
           'static const PedProfile kPedProfiles[] = {']
    n = 0
    for key, v in sorted(peds.items()):
        m = v.get('model', '')
        if not m or m.split('_')[0] not in HUMAN_PREFIXES or m.startswith('ag_') or m.startswith('player_'):
            continue
        g, a, r, acc = profile(m)
        w = ', '.join(str(acc.get(x, 0)) for x in accents)
        named = 'true' if m.split('_')[0] in ('cs', 'csc', 'com') else 'false'  # personnages du scenario, toujours les memes
        out.append(f'    {{{key}ull, \'{g}\', \'{a}\', "{r}", {{{w}}}, {named}}},  // {m}')
        n += 1
    out.append('};')
    open(os.path.join(ROOT, 'src', 'peds.inc'), 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
    print(n, 'modeles,', len(accents), 'accents :', ' '.join(accents))


main()
