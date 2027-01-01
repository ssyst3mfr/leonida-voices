"""Version AMD (service/cpu.py) : voix sur le processeur, ecoute par Gemini, relais quand quelque chose manque.

    py tools/test_cpu.py      (numpy ; sans modele ni reseau)
"""
import ast
import base64
import http.server
import json
import logging
import os
import re
import sys
import tempfile
import threading
import time
import urllib.error
import urllib.parse
from pathlib import Path
from types import SimpleNamespace

import numpy as np

REPO = Path(__file__).resolve().parents[1]
tmp = tempfile.TemporaryDirectory()
ROOT = Path(tmp.name)
os.environ["LV_HOME"] = tmp.name
sys.path.insert(0, str(REPO / "service"))
sys.dont_write_bytecode = True
import cpu  # noqa: E402

logging.getLogger("lv").propagate = False
logging.getLogger("lv").addHandler(logging.NullHandler())

# ---- voix : tous les accents du mod, dans chaque langue, sans voix a licence non commerciale (jean, cosette)
mod = (REPO / "src" / "voices.cpp").read_text(encoding="utf-8")
table = mod[mod.index("const Accent kAccents[]"):]
accents = set(re.findall(r'^    \{"(\w+)",', table[:table.index("\n};")], re.M))
assert len(accents) == 15 and accents == set(cpu.VOICES), accents ^ set(cpu.VOICES)
files = [line.split(" ") for line in (REPO / "service" / "cpu-files.txt").read_text().splitlines()]
assert not any("portuguese" in f[2] for f in files)  # langue en option
files += [line.split(" ")[1:] for line in (REPO / "service" / "lang-files.txt").read_text().splitlines()]
for size, sha, path, url in files:
    assert int(size) > 0 and re.fullmatch("[0-9a-f]{64}", sha) and url.startswith("https://"), path
    assert "huggingface.co" not in url or re.search("/resolve/[0-9a-f]{40}/", url), url  # version figee
paths = {f[2] for f in files}
for lang in cpu.LANGS.values():
    assert {p for p in paths if p.startswith(f"pocket/{lang}/voices/")} == {f"pocket/{lang}/voices/{v}.safetensors" for v in cpu.VOICE_NAMES}
    for p in re.findall(r"pocket/\S+", (REPO / "service" / f"pocket-{lang}.yaml").read_text(encoding="utf-8")):
        assert p in paths, p
assert not {"jean", "cosette"} & set(cpu.VOICE_NAMES)
assert cpu.voice_for("fr_german_m", "m") == "juergen" and cpu.voice_for("", "f") == cpu.VOICES["american"][1]

# ---- pocket-tts : faux moteur
mode, forms = ["ok"], []


class Engine(http.server.BaseHTTPRequestHandler):
    def do_POST(self):
        forms.append(urllib.parse.parse_qs(self.rfile.read(int(self.headers["Content-Length"])).decode()))
        self.send_response(500 if mode[0] == "bad" else 200)
        self.end_headers()
        if mode[0] == "slow":
            time.sleep(1.5)
        pcm = (np.sin(np.arange(24000) / 20) * 600).astype(np.int16).tobytes()
        try:
            self.wfile.write(b"RIFF\xff\xff\xff\xffWAVEfmt " + b"\0" * 20 + b"data\xff\xff\xff\xff" + pcm)
        except OSError:
            pass

    def log_message(self, *_):
        pass


engine = http.server.ThreadingHTTPServer(("127.0.0.1", 0), Engine)
threading.Thread(target=engine.serve_forever, daemon=True).start()
for v in cpu.VOICE_NAMES:
    f = ROOT / "pocket" / "french" / "voices" / f"{v}.safetensors"
    f.parent.mkdir(parents=True, exist_ok=True)
    f.write_bytes(v.encode())
(ROOT / "pocket" / "pocket-tts.exe").write_bytes(b"")
(ROOT / "pocket" / "french" / "model.safetensors").write_bytes(b"")
P, go = cpu.POCKET, threading.Event()
P.restart = lambda lang: restarted.append(lang)
restarted, alive = [], [None]


def up():
    P.up, P.starting, P.lang, P.port, P.slow_until = True, False, "fr", engine.server_address[1], 0
    P.proc = SimpleNamespace(poll=lambda: alive[0], returncode=1)


up()
a = P.say("Salut, ça va ?", "fr_italian_m", "fr", "m", go)
assert len(a) == 24000 and 0.08 < float(np.sqrt((a ** 2).mean())) < 0.1  # voix faible remontee au niveau des autres
assert forms[-1]["text"] == ["Salut, ça va ?"] and "/giovanni." in forms[-1]["voice_url"][0]
assert [f.read_bytes() for f in (ROOT / "pocket/home/.cache/pocket_tts").iterdir()] == [b"giovanni"]  # rien a telecharger
assert P.say("Привет", "ru_italian_m", "ru", "m", go) is None and not restarted  # russe : Piper
mode[0] = "bad"
try:
    P.say("Salut", "fr_italian_m", "fr", "m", go)
    raise SystemExit("erreur du moteur ignoree")
except RuntimeError:
    pass
mode[0], stop = "slow", threading.Event()
threading.Timer(0.3, stop.set).start()
t = time.time()
assert P.say("Salut", "fr_italian_m", "fr", "m", stop) is None and time.time() - t < 1 and not P.slow_until  # le joueur reparle
real, cpu.time = time, SimpleNamespace(time=lambda: real.time() * 20)  # delai depasse : Piper pendant 20 s
assert P.say("Salut", "fr_italian_m", "fr", "m", go) is None and P.slow_until
cpu.time = real
mode[0], n = "ok", len(forms)
P.slow_until = time.time() + 20
assert P.say("Salut", "fr_italian_m", "fr", "m", go) is None and len(forms) == n
up()
alive[0] = 1  # plantage : relance, et Piper en attendant
assert P.say("Salut", "fr_italian_m", "fr", "m", go) is None and restarted == ["fr"] and len(P.crashes) == 1 and P.ready()
P.crashes = [time.time()] * 3
assert P.broken()
engine.shutdown()

# ---- ecoute : Groq, puis Parakeet
WAV = base64.b64encode(b"RIFFvoix").decode()
calls = []
cpu.parakeet = lambda audio: calls.append("parakeet") or "salut"


def whisper(result):
    def f(wav, lang, hint, key):
        calls.append("groq")
        if isinstance(result, Exception):
            raise result
        return result
    return f


cpu.groq_whisper = whisper("Marie, Paul. Salut Marie")
assert cpu.transcribe(WAV, bytes, "fr", "Marie, Paul.", "cle") == "Salut Marie" and calls == ["groq"]
cpu.groq_whisper = whisper(urllib.error.HTTPError("", 429, "limite", {"retry-after": "120"}, None))
calls.clear()
assert cpu.transcribe(WAV, lambda w: w, "fr", "", "cle") == cpu.transcribe(WAV, lambda w: w, "fr", "", "cle") == "salut"
assert calls == ["groq", "parakeet", "parakeet"] and 100 < cpu._groq_off[0] - time.time() <= 120  # limite : on n'insiste pas
calls.clear()
assert cpu.transcribe(WAV, lambda w: w, "fr") == "salut" and calls == ["parakeet"]  # pas de cle Groq
try:  # Parakeet ne comprend pas l'arabe : erreur, et le tour passe a Gemini
    cpu.transcribe(WAV, lambda w: w, "ar")
    raise SystemExit("Parakeet ne doit pas ecouter l'arabe")
except RuntimeError:
    assert calls == ["parakeet"]

# ---- un tour complet : Gemini ecoute l'enregistrement, Groq recoit du texte
source = REPO / "service" / "server.py"
tree = ast.parse(source.read_text(encoding="utf-8"))
names = {"MOOD_TONE", "LIMITED", "strip_tags", "SayExtractor", "first_pieces", "close_bio", "validated_reply", "run_turn"}
tree.body = [n for n in tree.body if getattr(n, "name", "") in names
             or isinstance(n, ast.Assign) and getattr(n.targets[0], "id", "") in names]
CPU, LOG, TURN, LAST_USE, LIMITED = True, logging.getLogger("lv"), {"id": 1}, [0], {}
wake_voice = lambda: None  # memoire de la carte graphique : pas ici
exec(compile(tree, str(source), "exec"))
decode_wav, wav_bytes = (lambda w: w), (lambda a, sr: b"wav")
speak = lambda text, voice, lang, sex, stop, mood="": (np.zeros(1), 24000, "pocket", 1)  # noqa: E731
REPLY = json.dumps({"heard": "Salut \"toi\"", "mood": "happy", "say": "Bonjour, ça va ?", "act": "none", "trust": 0, "fear": 0}, ensure_ascii=False)
BODY = json.dumps({"systemInstruction": {}, "contents": [{"role": "user", "parts": [{"text": "PLAYER: avant"}]},
                   {"role": "user", "parts": [{"text": "PLAYER: %%HEARD%%"}, {"text": "contexte"}]}],
                   "generationConfig": {"thinkingConfig": {"thinkingLevel": "low"}}})
sent, down = [], set()


def provider(name):
    def f(key, model, body, stop):
        sent.append((name, json.loads(body)["contents"]))
        if name in down:
            raise urllib.error.URLError("panne")
        yield "text", REPLY
    return f


gemini_stream, groq_call = provider("gemini"), provider("groq")


def turn(models, **k):
    sent.clear(), calls.clear(), LIMITED.clear()
    req = dict(key="k", groq_key="", body=BODY, wav=WAV, lang="fr", voice="fr_cuban_m", sex="m",
               models=[{"id": "x", "provider": m} for m in models], **k)
    return {e["t"]: e for e in map(json.loads, run_turn({**req, "groq_key": "g"}, 1, threading.Event()))}


cpu.transcribe = lambda *a: calls.append("ecoute") or 'Salut "vous"'
e = turn(["gemini"])
assert not calls and e["heard"]["text"] == e["final"]["heard"] == 'Salut "toi"' and e["sentence"]["engine"] == "pocket", e
last = sent[0][1][-1]["parts"]
assert last == [{"inlineData": {"mimeType": "audio/wav", "data": WAV}}, {"text": "contexte"}] and len(sent[0][1]) == 2, last
e = turn(["groq"])
assert calls == ["ecoute"] and e["heard"]["text"] == 'Salut "vous"' and sent[0][1][-1]["parts"][0]["text"] == 'PLAYER: Salut "vous"', sent
down.add("gemini")
e = turn(["gemini", "groq"])
assert [s[0] for s in sent] == ["gemini", "groq"] and calls == ["ecoute"] and e["final"]["provider"] == "groq"
down.clear(), down.add("groq")
e = turn(["groq", "gemini"])  # deja transcrit pour Groq : Gemini recoit ce texte
assert [s[0] for s in sent] == ["groq", "gemini"] and calls == ["ecoute"] and e["final"]["heard"] == 'Salut "vous"'
cpu.transcribe = lambda *a: 1 / 0  # rien ne peut transcrire : Gemini ecoute quand meme
down.clear()
e = turn(["groq", "gemini"])
assert e["final"]["provider"] == "gemini" and e["final"]["heard"] == 'Salut "toi"'
assert "error" in turn(["groq"])
assert "russe" not in str(json.loads(cpu.audio_body(BODY, WAV, "fr"))) and "Russian" in cpu.audio_body(BODY, WAV, "ru") and "Portuguese" in cpu.audio_body(BODY, WAV, "pt")
assert "Arabic" in cpu.audio_body(BODY, WAV, "ar")
tmp.cleanup()
print("version AMD OK")
