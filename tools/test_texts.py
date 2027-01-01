"""Verifie src/ru.inc, src/pt.inc et src/ar.inc : chaque texte anglais affiche a sa traduction, avec les memes %s, %d... dans le meme ordre.

    py tools/test_texts.py
"""
import re
import sys
import time
from pathlib import Path

SRC = Path(__file__).resolve().parents[1] / "src"

# Fonctions qui affichent un texte -> place du texte anglais dans leurs arguments.
FUNCS = {"T3": 0, "section": 1, "say": 1, "relation": 2, "setRel": 2, "keyRow": 1, "padRow": 1}
# Parametres de ces fonctions, repasses tels quels a T3 : leurs textes sont lus la ou elles sont appelees.
PASSED = {"en", "e", "enT", "len"}
# Textes ranges dans une structure : expression passee a T3 -> fonction qui les lit (plus bas).
STRUCTS = {"it->second.en": "relation_names", "k.en": "key_names", "p.en": "place_texts"}
CYRILLIC = re.compile("[А-Яа-яЁё]")
# Fichier -> tableau, oui et non, textes qui peuvent rester identiques a l'anglais, lettres obligatoires.
TABLES = {"ru.inc": ("kRu", ("Да", "Нет"), {"Windows"}, CYRILLIC),
          "pt.inc": ("kPt", ("Sim", "Não"), {"%d MB", "Windows", "Local (PC)", "NPCS", "Normal", "Mouse %d", " (ex)"}, re.compile("")),
          "ar.inc": ("kAr", ("نعم", "لا"), {"Windows"}, re.compile("[\u0621-\u064a]"))}

TOKEN = re.compile(r'"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'|//[^\n]*|/\*.*?\*/', re.S)
LITERAL = re.compile(r'"((?:[^"\\\n]|\\.)*)"')
ARRAY = re.compile(r"(\w+)\[[^\[\]]*\]")
SPEC = re.compile(r"%[-+ #0]*\d*(?:\.\d+)?(?:hh|h|ll|l|z|j|t)?[A-Za-z%]")
ESCAPES = {"n": b"\n", "t": b"\t", '"': b'"', "'": b"'", "\\": b"\\"}


class ParseError(Exception):
    pass


def strip_comments(s):
    """Enleve les commentaires (leurs apostrophes genent la lecture) sans changer les numeros de ligne."""
    return TOKEN.sub(lambda m: re.sub(r"[^\n]", " ", m[0]) if m[0][0] == "/" else m[0], s)


def split_args(s, i):
    """Decoupe aux virgules a partir de s[i], juste apres une ( ou une {. Rend les morceaux et la place de la fermeture."""
    out, start, depth = [], i, 0
    while i < len(s):
        c = s[i]
        if c in "\"'":
            m = TOKEN.match(s, i)
            if not m:
                raise ParseError("guillemet non ferme")
            i = m.end()
            continue
        if c in "([{":
            depth += 1
        elif c in ")]}":
            if not depth:
                last = s[start:i].strip()
                return out + ([last] if last or out else []), i
            depth -= 1
        elif c == "," and not depth:
            out.append(s[start:i].strip())
            start = i + 1
        i += 1
    raise ParseError("parenthese non fermee")


def braces(expr):
    """'{a, b}' -> ['a', 'b'] ; None si ce n'est pas une liste."""
    if not expr.startswith("{"):
        return None
    parts, end = split_args(expr, 1)
    if expr[end + 1:].strip():
        return None
    return parts[:-1] if parts and not parts[-1] else parts  # virgule finale


def literal(expr):
    """Le texte d'une chaine C++ (morceaux colles compris) ; None si l'expression n'est pas une chaine."""
    parts = LITERAL.findall(expr)
    if not parts or LITERAL.sub("", expr).strip():
        return None
    out = b""
    for p in parts:
        i = 0
        while i < len(p):
            if p[i] != "\\":
                out += p[i].encode("utf-8")
                i += 1
            elif p[i + 1] == "x":
                m = re.compile("[0-9A-Fa-f]+").match(p, i + 2)
                if not m or int(m[0], 16) > 255:
                    raise ParseError("echappement \\x illisible : " + p)
                out += bytes([int(m[0], 16)])
                i = m.end()
            elif p[i + 1] in ESCAPES:
                out += ESCAPES[p[i + 1]]
                i += 2
            else:
                raise ParseError("echappement inconnu : " + p)
    return out.decode("utf-8")  # UnicodeDecodeError (une ValueError) : texte coupe au milieu d'un caractere


def ternary(expr):
    """'c ? a : b' -> [a, b] (b decoupe a son tour) ; sinon [expr]."""
    question, depth, nested, i = -1, 0, 0, 0
    while i < len(expr):
        c = expr[i]
        if c in "\"'":
            i = TOKEN.match(expr, i).end()
            continue
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif not depth and expr.startswith("::", i):
            i += 1
        elif not depth and c == "?":
            if question < 0:
                question = i
            else:
                nested += 1
        elif not depth and c == ":" and question >= 0:
            if not nested:
                return ternary(expr[question + 1:i].strip()) + ternary(expr[i + 1:].strip())
            nested -= 1
        i += 1
    return [expr]


def array(s, name):
    """Les textes de 'const char* name[] = {...}'."""
    m = re.search(r"\b" + re.escape(name) + r"\[\d*\]\s*=\s*\{", s)
    items = [literal(x) for x in split_args(s, m.end())[0] if x] if m else []
    return items if items and None not in items else None


def relation_names(s):
    """La table relName : {"dating", {fr, en, tr}}."""
    m = re.search(r"\brelName\s*=\s*\{", s)
    rows = [braces(x) for x in split_args(s, m.end())[0]] if m else []
    names = [braces(r[1]) for r in rows if r and len(r) == 2]
    return [literal(n[1]) for n in names] if names and len(names) == len(rows) and all(n and len(n) == 3 for n in names) else None


def key_names(s):
    """Les touches en bas du menu : {touche, fr, en, tr}, dans la liste de depart puis par push_back."""
    m = re.search(r"std::vector<Key> keys\s*=\s*\{", s)
    if not m:
        return None
    rows = split_args(s, m.end())[0] + [split_args(s, x.end())[0][0] for x in re.finditer(r"\bkeys\.push_back\(", s)]
    rows = [braces(x) for x in rows]
    return [literal(r[2]) for r in rows] if all(r and len(r) == 4 for r in rows) else None


def place_texts(s):
    """La table kPlaces de possible.inc : {condition, objet, portee, meme cote, en, fr, tr}."""
    m = re.search(r"\bkPlaces\[\]\s*=\s*\{", s)
    rows = [braces(x) for x in split_args(s, m.end())[0] if x] if m else []
    return [literal(r[4]) for r in rows] if rows and all(r and len(r) == 7 for r in rows) else None


def used_texts(problems):
    """Texte anglais -> premier endroit ou il est affiche."""
    used = {}
    for path in sorted(SRC.iterdir()):
        if path.suffix not in (".cpp", ".h", ".inc") or path.name in TABLES:
            continue
        s = strip_comments(path.read_text(encoding="utf-8"))
        for m in re.finditer(r"\b(" + "|".join(FUNCS) + r")\(", s):
            place = f"{path.name}:{s.count(chr(10), 0, m.start()) + 1}"
            args = split_args(s, m.end())[0]
            if args and args[0].startswith("const char*"):
                continue  # la definition de la fonction
            if len(args) <= FUNCS[m[1]]:
                problems.append(f"{place} : appel de {m[1]} incomplet")
                continue
            for expr in ternary(args[FUNCS[m[1]]]):
                if expr in PASSED:
                    continue
                text, a = literal(expr), ARRAY.fullmatch(expr)
                texts = [text] if text is not None else array(s, a[1]) if a else globals()[STRUCTS[expr]](s) if expr in STRUCTS else None
                if not texts or None in texts:
                    problems.append(f"{place} : je ne sais pas lire le texte anglais de {m[1]}({expr[:60]})")
                    continue
                for t in texts:
                    if t:
                        used.setdefault(t, place)
    return used


def table(file, name):
    """Les paires (anglais, traduction) de ce fichier."""
    s = strip_comments((SRC / file).read_bytes().decode("utf-8"))
    m = re.search(r"\b" + name + r"\[\]\s*=\s*\{", s)
    if s.startswith("\ufeff") or not m:
        raise ParseError(f"{file} : BOM en trop, ou tableau {name} introuvable")
    pairs = []
    for row in split_args(s, m.end())[0]:
        if not row:
            continue  # virgule finale
        pair = [literal(x) for x in braces(row) or []]
        if len(pair) != 2 or None in pair:
            raise ParseError(f"{file} : ligne illisible : " + row[:80])
        pairs.append(pair)
    return pairs


def check(file):
    problems = []
    name, yes_no, same, letters = TABLES[file]
    used, pairs = used_texts(problems), table(file, name)
    ru = {}
    for en, text in pairs:
        if en in ru:
            problems.append(f"en double : {en!r}")
        ru[en] = text
    for en, place in used.items():
        if en not in ru:
            problems.append(f"{place} : pas de traduction pour {en!r}")
    for en, text in ru.items():
        if en not in used:
            problems.append(f"n'existe plus dans les sources : {en!r}")
        if SPEC.findall(en) != SPEC.findall(text):
            problems.append(f"%... differents : {en!r} -> {text!r}")
        if en not in same and (text == en or not letters.search(text)):
            problems.append(f"pas traduit : {en!r} -> {text!r}")
        # les espaces du bord comptent : "   " = sous-ligne du menu, " (ex)" se colle au nom
        if [len(x) - len(x.lstrip()) for x in (en, en[::-1])] != [len(x) - len(x.lstrip()) for x in (text, text[::-1])]:
            problems.append(f"espaces du bord differents : {en!r} -> {text!r}")
    # le menu reconnait ses interrupteurs a ces deux mots (isToggle dans voices.cpp)
    if [en for en, text in ru.items() if text in yes_no] != ["Yes", "No"]:
        problems.append(f"{yes_no} : pour Yes et No, et pour eux seuls")
    return problems, len(ru)


def run(file):
    for attempt in range(3):
        try:
            problems, count = check(file)
            break
        except (ParseError, ValueError, OSError) as e:  # un fichier est peut-etre en train d'etre enregistre
            problems, count = [f"lecture impossible : {e}"], 0
            if attempt < 2:
                time.sleep(3)
    print("\n".join(problems) if problems else f"OK, {file}: {count} texts")
    return bool(problems)


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    return any([run(file) for file in TABLES])


if __name__ == "__main__":
    sys.exit(main())
