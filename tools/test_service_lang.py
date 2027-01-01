"""Langues du service local (en, fr, tr, ru, pt, ar), sans modele, carte graphique ni reseau."""
import ast
import base64  # noqa: F401 (base64 a wave : utilises par le code extrait de server.py)
import io  # noqa: F401
import json
import logging
from pathlib import Path
import re  # noqa: F401
import sys
import tempfile
import threading
from types import SimpleNamespace
import urllib.error  # noqa: F401
import wave  # noqa: F401

service = Path(__file__).resolve().parents[1] / "service"
source = service / "server.py"
tree = ast.parse(source.read_text(encoding="utf-8"))
names = {"Stt", "Qwen", "Piper", "FAMILIES", "MOOD_TONE", "WATCHDOG_S", "SLOW", "LIMITED", "ready_voices", "pick_voice", "strip_tags",
         "speak", "SayExtractor", "first_pieces", "close_bio", "voice_missing", "validated_reply", "run_turn"}
tree.body = [n for n in tree.body if getattr(n, "name", "") in names
             or isinstance(n, ast.Assign) and getattr(n.targets[0], "id", "") in names]


class Clock:
    """Horloge truquee : avance de `step` secondes a chaque lecture."""
    now, step = 1000.0, 0.0

    def time(self):
        self.now += self.step
        return self.now

    monotonic = time


class Array(list):
    def reshape(self, *_):
        return self


class FakeVoice:
    """Voix Piper : retient le fichier charge."""
    @staticmethod
    def load(path):
        used.append(Path(path).name)
        return FakeVoice()

    def synthesize_wav(self, text, w):
        w.setnchannels(1), w.setsampwidth(2), w.setframerate(22050), w.writeframes(b"\0\0")


CPU = False  # version NVIDIA ; la version AMD : test_cpu.py
used, asked, warnings = [], [], []
time = Clock()
np = SimpleNamespace(float32="f4", zeros=lambda n, t=None: Array([0.0] * n), asarray=lambda a, dtype=None: Array(a))
sf = SimpleNamespace(read=lambda buf, dtype: (Array([0.5]), 22050))
on_card, wake_voice = (lambda model: None), (lambda: None)  # memoire de la carte graphique : pas ici
GPU, TURN, LAST_USE = threading.Lock(), {"id": 1}, [0]
LOG = logging.getLogger("test")
LOG.propagate = False
LOG.addHandler(type("Catch", (logging.Handler,), {"emit": lambda self, r: warnings.append(r.getMessage())})())
fastloop = SimpleNamespace(ABORT=threading.Event(), LIMIT=[0], STATS={"steps": 1, "ms_per_step": 1.0})
sys.modules["fastloop"], sys.modules["piper"] = fastloop, SimpleNamespace(PiperVoice=FakeVoice)
tmp = tempfile.TemporaryDirectory()
ROOT = Path(tmp.name)
VOICES = ROOT / "voices"
sys.path.insert(0, str(service))
sys.dont_write_bytecode = True
sys.modules.setdefault("numpy", SimpleNamespace(float32="f4"))
import supertonic  # noqa: E402
exec(compile(tree, str(source), "exec"))


def wav_bytes(*args):
    return b""


# Whisper : langue demandee
STT = Stt()
STT.pipe = lambda audio, return_timestamps, generate_kwargs: asked.append(generate_kwargs["language"]) or {"text": " Привет. "}
for lang in ("en", "fr", "tr", "ru", "pt", "ar"):
    assert STT.transcribe([], lang) == "Привет."
assert asked == ["english", "french", "turkish", "russian", "portuguese", "arabic"], asked

# Qwen : langue demandee, avec la voix de reference de cette langue
for lang in ("en", "fr", "ru", "pt"):
    for sex in "mf":
        d = VOICES / f"{lang}_italian_{sex}"
        d.mkdir(parents=True)
        (d / "ref.wav").touch()
        (d / "ref.txt").write_text("Привет", encoding="utf-8")
asked.clear()
said, slow_s = [], 0  # slow_s : duree (horloge truquee) d'une phrase de Qwen


def clone(text, language, ref_audio, **kw):
    end = time.now + slow_s
    while time.now < end and not fastloop.ABORT.wait(0.01):
        pass
    asked.append(language), said.append(text), used.append(Path(ref_audio).parent.name)
    return [[0.1]], 24000


QWEN, PIPER = Qwen(), Piper()
QWEN.model, QWEN.warm = SimpleNamespace(generate_voice_clone=clone), True
for lang in ("en", "fr", "ru", "pt"):
    used.clear()
    assert speak("Привет", f"{lang}_russian_f", lang, "f")[2] == "qwen"
    assert used == [f"{lang}_italian_f"], used  # voix demandee absente : meme langue, meme sexe
assert asked == ["English", "French", "Russian", "Portuguese"], asked


# Piper : service installe avant le russe (fr et en seulement), puis complet
def install(*models):
    (ROOT / "piper").mkdir(exist_ok=True)
    for m in models:
        (ROOT / "piper" / f"{m}.onnx").touch()
        (ROOT / "piper" / f"{m}.onnx.json").touch()


def say(lang, sex="m", slow_until=0.0, slow=0):
    """(moteur, voix utilisee, Piper force ensuite ?, avertissements)"""
    global slow_s
    used.clear(), warnings.clear(), fastloop.ABORT.clear()
    slow_s, time.step, SLOW["until"] = slow, 5.0 if slow else 0.0, slow_until
    audio, sr, engine, ms = speak("Привет, как дела?", f"{lang}_italian_{sex}", lang, sex)
    time.step = 0.0
    if engine == "none":
        assert (list(audio), sr, ms) == ([0.0], 24000, 0)
    return engine, used[-1] if used else "", SLOW["until"] > time.now, " ".join(warnings)


western = {("fr", "m"): "fr_FR-tom-medium", ("fr", "f"): "fr_FR-siwis-medium",
           ("en", "m"): "en_US-ryan-medium", ("en", "f"): "en_US-amy-medium"}
russian = {("ru", "m"): "ru_RU-dmitri-medium", ("ru", "f"): "ru_RU-irina-medium"}
portuguese = {("pt", "m"): "pt_BR-faber-medium"}  # pas de voix de femme chez Piper
FOREVER = 10 ** 6
install(*western.values())
for sex in "mf":
    assert say("ru", sex, slow=15)[:3] == ("qwen", f"ru_italian_{sex}", False)  # 15 s : attendu jusqu'au bout
    assert say("ru", sex, slow_until=FOREVER)[0] == "qwen"  # "Piper pendant 20 s" ne concerne pas le russe
    t0 = time.now
    engine, _, slowed, warned = say("ru", sex, slow=FOREVER)
    assert engine == "none" and not slowed and "install.bat" in warned and 25 <= time.now - t0 < 45, (engine, warned, time.now - t0)
(ROOT / "piper" / "ru_RU-dmitri-medium.onnx").touch()  # sans son .json : pas installe
assert PIPER.model("ru", "m") is None

# fr et en : comme avant (chronometre court, puis Piper pendant 20 s) ; ru pareil une fois ses voix installees
install(*russian.values(), *portuguese.values())
for (lang, sex), model in {**western, **russian, **portuguese}.items():
    PIPER = Piper()
    assert say(lang, sex)[:3] == ("qwen", f"{lang}_italian_{sex}", False)
    t0 = time.now
    engine, _, slowed, warned = say(lang, sex, slow=FOREVER)
    assert engine == "piper" and slowed and "Piper pendant 20 s" in warned and time.now - t0 < 45, (engine, warned, time.now - t0)
    PIPER = Piper()
    assert say(lang, sex, slow_until=FOREVER)[:2] == ("piper", model + ".onnx")
assert PIPER.model("pt", "f") is None  # femme : jamais la voix d'homme, Qwen a tout son temps
assert say("pt", "f", slow=15)[:3] == ("qwen", "pt_italian_f", False) and say("pt", "f", slow_until=FOREVER)[0] == "qwen"
assert PIPER.model("fr", "?").name == "fr_FR-tom-medium.onnx"

# Qwen absent, voix russe pas installee : silence, jamais une autre langue
for m in russian.values():
    (ROOT / "piper" / f"{m}.onnx").unlink()
model, QWEN.model = QWEN.model, None
engine, voice, _, warned = say("ru")
assert (engine, voice) == ("none", "") and warned.count("install.bat") == 1, (engine, voice, warned)
QWEN.model = model

# install.ps1 telecharge chaque voix de Piper.MODELS
script = (service / "install.ps1").read_text(encoding="utf-8")
assert Piper.MODELS == {**western, **russian, **portuguese}
for m in Piper.MODELS.values():
    loc, who, quality = m.split("-")
    assert f'"{loc[:2]}/{loc}/{who}/{quality}/{m}"' in script or f" piper/{m}.onnx " in (service / "lang-files.txt").read_text(), m

# Arabe : Supertonic seulement ; absent, en panne ou muet, jamais la voix d'une autre langue
ST = supertonic.SUPERTONIC
assert say("ar")[:2] == ("none", "") and "install.bat" in warnings[0], warnings
ST.say = lambda text, voice, lang, sex, mood, stop: said.append(text) or ([0.1], 44100)
said.clear()
assert say("ar")[:2] == ("supertonic", "") and len(said) == 1
ST.say = lambda *a: 1 / 0
assert say("ar")[:2] == ("none", "") and any("supertonic" in w for w in warnings), warnings
ids = {re.search(r'^    \{"(\w+)",', line)[1] for line in re.search(r"const Accent kAccents\[\] = \{(.*?)\n\};", (service.parent / "src" / "voices.cpp").read_text(encoding="utf-8"), re.S)[1].splitlines()
       if re.search(r'^    \{"(\w+)",', line)}
assert ids == set(supertonic.VOICES), ids ^ set(supertonic.VOICES)
assert supertonic.voice_for("ar_cuban_f", "f")[0] == supertonic.VOICES["cuban"][1] and supertonic.voice_for("", "m")[0] == supertonic.VOICES["american"][0]
for n, text in ((0, "صفر"), (15, "خمسة عشر"), (21, "واحد وعشرين"), (250, "مئتين وخمسين"), (1200, "ألف ومئتين"), (3000, "ثلاثة آلاف"), (2000000, "مليونين")):
    assert supertonic.words(n) == text, (n, supertonic.words(n))
assert supertonic.clean("أعطني $1,500 «الآن»! 😀") == "أعطني ألف وخمسمئة دولار الآن!", supertonic.clean("أعطني $1,500 «الآن»! 😀")
assert supertonic.clean("الساعة ٩:30") == "الساعة تسعة و ثلاثين."
import hashlib  # noqa: E402

import langs  # noqa: E402
lines = [line.split(" ") for line in langs.LIST.read_text().splitlines()]
assert all(int(n) > 0 and re.fullmatch("[0-9a-f]{64}", sha) and re.search("/resolve/[0-9a-f]{40}/", url) for x, n, sha, path, url in lines)
assert {f[0] for f in lines} == set(langs.LANGS)
files = {f[3] for f in lines if f[0] == "ar"}
assert {f"supertonic/voice_styles/{s}{i}.json" for s in "MF" for i in range(1, 6)} <= files and len(files) == 17
assert len(langs.files("pt", True)) == 27 and [f[2].name for f in langs.files("pt", False)] == ["pt_BR-faber-medium.onnx", "pt_BR-faber-medium.onnx.json"]
# telechargement : seulement ce qui manque, rien de garde s'il est abime
langs.ROOT, got = Path(tempfile.mkdtemp()), []
langs.files = lambda lang, is_cpu: [(3, hashlib.sha256(t).hexdigest(), langs.ROOT / "x" / n, n) for n, t in (("a", b"aaa"), ("b", b"bbb"))]
langs.fetch = lambda url, part, seen: (got.append(url), part.write_bytes(b"aaa" if url == "a" else b"bxb"), seen(3))
D = langs.Download()
assert not D.run("ar", True) and "damaged" in D.error and got == ["a", "b"] and [f.name for f in (langs.ROOT / "x").iterdir()] == ["a"]
langs.fetch = lambda url, part, seen: (got.append(url), part.write_bytes(b"bbb"))
D = langs.Download()
assert D.run("ar", True) and got == ["a", "b", "b"] and (D.done, D.total, D.error) == (3, 3, "") and not langs.missing("ar", True)
assert not D.start("fr", True) and not D.start("../x", True)
e = SayExtractor()
assert e.feed('{"say":"شو بدك؟ اتركني، أنا مشغول! يلا."}') == ["شو بدك؟", "اتركني، أنا مشغول!", "يلا."]
assert first_pieces("والله يا صديقي العزيز، ما عندي أي فكرة عن هذا الموضوع") == ["والله يا صديقي العزيز،", "ما عندي أي فكرة عن هذا الموضوع"]

# Langues en option : seul ce qui n'a vraiment aucune voix est dit absent
assert voice_missing("ar") and not voice_missing("fr") and not voice_missing("ru") and not voice_missing("pt")
here, CPU = PIPER.model, True
PIPER.model, cpu = (lambda lang, sex: None), SimpleNamespace(POCKET=SimpleNamespace(installed=lambda lang: lang in ("fr", "en")))
assert voice_missing("ru") and voice_missing("pt") and not voice_missing("fr")
PIPER.model = lambda lang, sex: "x" if lang == "ru" else None
assert not voice_missing("ru") and voice_missing("pt")
PIPER.model, CPU = here, False

# Reponse russe en petits morceaux (cyrillique direct ou \uXXXX coupe n'importe ou) : tout est dit, phrase par phrase
want = ["Слушай, братан,", "я тут ни при чём, понял?", "Это «Майами»!", "Ёлки-палки…", "ну ладно.", "Вали отсюда 😀"]
reply = {"mood": "angry", "say": "Слушай, братан, я тут ни при чём, понял? Это «Майами»! Ёлки-палки… ну ладно. Вали отсюда 😀", "act": "follow"}


def stream(key, name, body, stop):
    for i in range(0, len(text), size):
        yield "text", text[i:i + size]


groq_call = gemini_stream = stream
slow_s = 0
for provider in ("gemini", "groq"):
    for ascii_only in (False, True):
        text = json.dumps(reply, ensure_ascii=ascii_only)
        for size in (1, 2, 3, 5, 7, 11, 1000):
            said.clear(), asked.clear()
            req = dict(key="k", groq_key="k", body="{}", text="Привет", lang="ru", voice="ru_italian_m", sex="m",
                       models=[{"id": "a", "provider": provider}])
            events = [json.loads(e) for e in run_turn(req, 1, threading.Event())]
            assert [e["text"] for e in events if e["t"] == "sentence"] == said == want, (provider, ascii_only, size, said)
            assert set(asked) == {"Russian"} and not any(e["t"] == "error" for e in events), events
            assert json.loads([e for e in events if e["t"] == "final"][0]["text"]) == reply
tmp.cleanup()
print("service language tests OK")
