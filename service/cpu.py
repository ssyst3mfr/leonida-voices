# Leonida Voices, version AMD : la voix tourne sur le processeur, avec n'importe quelle carte graphique.
#
#   parler   Pocket TTS (Kyutai, 100 M de parametres) : pocket-tts.exe, lance et surveille ici, une langue a la fois.
#            Piper prend le relais s'il manque, plante ou traine (server.py, speak).
#   ecouter  Gemini ecoute lui-meme l'enregistrement (audio_body) ; pour Groq, son Whisper en ligne (100 phrases par jour
#            gratuites) ; en dernier, Parakeet sur le PC, charge seulement au premier besoin (~1 Go de memoire).
#
# server.py importe ce fichier quand edition.txt dit "cpu" (install.ps1).
import base64
import ctypes
import hashlib
import json
import logging
import os
import shutil
import socket
import subprocess
import threading
import time
import urllib.error
import urllib.parse
import urllib.request
import uuid
from ctypes import wintypes
from pathlib import Path

import numpy as np

from supertonic import level

ROOT = Path(os.environ.get("LV_HOME") or Path(__file__).resolve().parent)
LOG = logging.getLogger("lv")
LANGS = {"fr": "french", "en": "english", "pt": "portuguese"}  # le russe passe par Piper, l'arabe par Supertonic (supertonic.py)

# accent du PNJ -> voix (homme, femme) du catalogue de Kyutai. giovanni est italien, lola espagnole, juergen allemand, rafael
# portugais, daan neerlandais, estelle francaise ; les autres sont anglophones. Choisies apres mesure en francais et en anglais :
# "jean" rate un mot sur trois en francais.
VOICES = {
    "haitian": ("javert", "eponine"), "african": ("charles", "vera"), "antillais": ("george", "estelle"), "jamaican": ("charles", "caro_davy"),
    "cuban": ("rafael", "lola"), "latino": ("giovanni", "lola"), "brazilian": ("rafael", "azelma"), "southern": ("stuart_bell", "jane"),
    "american": ("michael", "mary"), "newyork": ("bill_boerst", "fantine"), "quebec": ("paul", "estelle"), "british": ("peter_yearsley", "anna"),
    "german": ("juergen", "eve"), "italian": ("giovanni", "azelma"), "russian": ("daan", "vera"),
}
VOICE_NAMES = sorted({v for pair in VOICES.values() for v in pair})


def voice_for(voice, sex):
    """"fr_haitian_m" -> jean"""
    parts = voice.split("_")
    return VOICES.get(parts[1] if len(parts) > 1 else "", VOICES["american"])[sex == "f"]


def kill_with_me(proc):
    """Le moteur s'arrete avec le service, meme si celui-ci est tue (objet Job de Windows)."""
    k32 = ctypes.WinDLL("kernel32", use_last_error=True)
    k32.CreateJobObjectW.restype = wintypes.HANDLE
    k32.CreateJobObjectW.argtypes = [ctypes.c_void_p, wintypes.LPCWSTR]
    k32.SetInformationJobObject.argtypes = [wintypes.HANDLE, ctypes.c_int, ctypes.c_void_p, wintypes.DWORD]
    k32.AssignProcessToJobObject.argtypes = [wintypes.HANDLE, wintypes.HANDLE]
    global _JOB
    if _JOB is None:
        _JOB = k32.CreateJobObjectW(None, None)
        info = (ctypes.c_byte * 144)()  # JOBOBJECT_EXTENDED_LIMIT_INFORMATION (64 bits)
        ctypes.c_uint32.from_buffer(info, 16).value = 0x2000  # LimitFlags = KILL_ON_JOB_CLOSE
        k32.SetInformationJobObject(_JOB, 9, info, len(info))
    if not k32.AssignProcessToJobObject(_JOB, int(proc._handle)):
        LOG.warning("moteur de voix hors du Job (%d)", ctypes.get_last_error())


_JOB = None


class Pocket:
    """pocket-tts.exe serve : une langue chargee (~350 Mo), relance s'il plante."""

    def __init__(self):
        self.lang, self.proc, self.port, self.up = "", None, 0, False
        self.lock = threading.Lock()  # un seul demarrage a la fois
        self.starting, self.crashes, self.slow_until = True, [], 0.0  # start() est appele au lancement du service

    def installed(self, lang):
        d = ROOT / "pocket" / LANGS.get(lang, "?")
        return (ROOT / "pocket" / "pocket-tts.exe").exists() and (d / "model.safetensors").exists()

    def broken(self):
        """Trois plantages en dix minutes : on n'insiste pas."""
        self.crashes = [t for t in self.crashes if time.time() - t < 600]
        return len(self.crashes) >= 3

    def ready(self):
        return self.up or not self.starting

    def fatal(self, piper):
        """Erreur pour le menu : aucune voix ne peut marcher."""
        if self.starting or self.up or any(self.installed(x) for x in LANGS) or any(piper.model(x, "m") for x in ("fr", "en", "ru", "pt")):
            return ""
        return "voice files missing: run install.bat"

    def start(self, lang):
        if lang not in LANGS or not self.installed(lang):
            LOG.info("Pocket TTS : pas de voix \"%s\", c'est Piper qui parle", lang)
            self.starting = False
            return
        with self.lock:
            if self.up and self.lang == lang and self.proc.poll() is None:
                return
            self.starting, self.up = True, False
            try:
                if self.proc and self.proc.poll() is None:
                    self.proc.kill()
                with socket.socket() as s:
                    s.bind(("127.0.0.1", 0))
                    self.port = s.getsockname()[1]
                name, t = LANGS[lang], time.time()
                first = next((ROOT / "pocket" / name / "voices").glob("*.safetensors"))
                with open(ROOT / "pocket-tts.log", "w") as log:
                    # Priorite au-dessus de la normale : le jeu occupe deja tout le processeur (en normal, 4 fois plus lent).
                    # USERPROFILE : pocket-tts range ses voix dans <profil>/.cache/pocket_tts, on le garde dans ce dossier.
                    self.proc = subprocess.Popen(
                        [str(ROOT / "pocket" / "pocket-tts.exe"), "serve", "--host", "127.0.0.1", "--port", str(self.port), "--quantize",
                         "--config", f"pocket-{name}.yaml", "--default-voice", str(first.relative_to(ROOT))],
                        cwd=ROOT, stdin=subprocess.DEVNULL, stdout=log, stderr=log, env={**os.environ, "USERPROFILE": str(ROOT / "pocket" / "home")},
                        creationflags=subprocess.CREATE_NO_WINDOW | subprocess.ABOVE_NORMAL_PRIORITY_CLASS)
                kill_with_me(self.proc)
                while time.time() - t < 90:
                    if self.proc.poll() is not None:
                        raise RuntimeError(f"pocket-tts s'est arrete (code {self.proc.returncode}), voir pocket-tts.log")
                    try:
                        urllib.request.urlopen(f"http://127.0.0.1:{self.port}/health", timeout=2).read()
                        break
                    except OSError:
                        time.sleep(0.2)
                else:
                    self.proc.kill()
                    raise RuntimeError("pocket-tts ne repond pas")
                self.lang, self.up = lang, True
                LOG.info("pocket-tts pret (%s, %.1f s)", name, time.time() - t)
            except Exception as e:
                self.crashes.append(time.time())
                LOG.warning("Pocket TTS : %s", e)
            finally:
                self.starting = False

    def restart(self, lang):
        if not self.starting and not self.broken():
            self.starting = True
            threading.Thread(target=self.start, args=(lang,), daemon=True).start()

    def voice_url(self, name, lang):
        """pocket-tts prend une voix par adresse et garde le fichier sous le sha256 de l'adresse : on l'y range d'avance,
        rien n'est jamais telecharge."""
        url = f"http://127.0.0.1/{LANGS[lang]}/{name}.safetensors"
        cache = ROOT / "pocket" / "home" / ".cache" / "pocket_tts"
        f = cache / (hashlib.sha256(url.encode()).hexdigest() + ".safetensors")
        if not f.exists():
            src = ROOT / "pocket" / LANGS[lang] / "voices" / f"{name}.safetensors"
            cache.mkdir(parents=True, exist_ok=True)
            try:
                os.link(src, f)
            except OSError:  # disque sans liens (exFAT)
                shutil.copyfile(src, f)
        return url

    def say(self, text, voice, lang, sex, stop):
        """Audio float32 a 24 kHz, ou None : c'est a Piper."""
        if lang not in LANGS or not self.installed(lang) or time.time() < self.slow_until:
            return None
        if not self.up or self.lang != lang or self.proc.poll() is not None:
            if self.up and self.proc.poll() is not None:
                self.crashes.append(time.time())
                LOG.warning("pocket-tts a plante (code %s), relance", self.proc.returncode)
            self.up = False
            self.restart(lang)
            return None
        budget = 5.0 + 2.0 * len(text) / 14.0
        end, got = time.time() + budget, bytearray()
        form = urllib.parse.urlencode({"text": text, "voice_url": self.voice_url(voice_for(voice, sex), lang)}).encode()
        # 0,5 s par lecture : on voit vite que le joueur reparle ou que la phrase traine ; fermer la connexion arrete la synthese
        with socket.create_connection(("127.0.0.1", self.port), timeout=2) as s:
            s.sendall(b"POST /tts HTTP/1.0\r\nHost: 127.0.0.1\r\nContent-Type: application/x-www-form-urlencoded\r\nContent-Length: "
                      + str(len(form)).encode() + b"\r\n\r\n" + form)
            s.settimeout(0.1)
            while True:
                if stop.is_set():
                    return None
                if time.time() > end:
                    self.slow_until = time.time() + 20
                    LOG.warning("pocket-tts : plus de %.1f s pour \"%s\", Piper pendant 20 s", budget, text)
                    return None
                try:
                    b = s.recv(65536)
                except socket.timeout:
                    continue
                if not b:
                    break
                got += b
        head, _, body = bytes(got).partition(b"\r\n\r\n")
        if b" 200 " not in head.split(b"\r\n", 1)[0] or not body.startswith(b"RIFF"):
            raise RuntimeError(f"reponse inattendue : {head[:60]!r} {body[:100]!r}")
        pcm = body[body.index(b"data") + 8:]
        a = np.frombuffer(pcm[:len(pcm) // 2 * 2], dtype=np.int16).astype(np.float32) / 32768
        if len(a) < 2400:
            raise RuntimeError("phrase vide")
        return level(a)


POCKET = Pocket()

# ---------------------------------------------------------------------------------------------------------------
# Ecouter
# ---------------------------------------------------------------------------------------------------------------
GROQ_STT = os.environ.get("LV_GROQ_STT_URL", "https://api.groq.com/openai/v1/audio/transcriptions")
SPOKEN = {"pt": "The player speaks Portuguese (pt-BR): understand and transcribe the audio as Portuguese.",
          "ru": "The player speaks Russian (ru-RU): understand and transcribe the audio as Russian.",
          "ar": "The player speaks Arabic (any dialect): understand and transcribe the audio as Arabic, in Arabic script.",
          "tr": "The player speaks Turkish (tr-TR): understand and transcribe the audio as Turkish."}
_groq_off = [0.0]
_parakeet, _parakeet_lock = [None], threading.Lock()


def audio_body(body, wav, lang):
    """La requete du mod, avec l'enregistrement a la place du texte (comme geminiBody quand le mod parle seul a Gemini)."""
    g = json.loads(body)
    parts = g["contents"][-1]["parts"]
    i = next(i for i, p in enumerate(parts) if "%%HEARD%%" in p.get("text", ""))
    parts[i:i + 1] = ([{"text": SPOKEN[lang]}] if lang in SPOKEN else []) + [{"inlineData": {"mimeType": "audio/wav", "data": wav}}]
    return json.dumps(g, separators=(",", ":"))


def groq_whisper(wav, lang, hint, key):
    b = uuid.uuid4().hex
    fields = {"model": "whisper-large-v3-turbo", "language": lang, "response_format": "json", "temperature": "0"}
    if hint:
        fields["prompt"] = hint
    data = b"".join(f'--{b}\r\nContent-Disposition: form-data; name="{k}"\r\n\r\n{v}\r\n'.encode() for k, v in fields.items())
    data += (f'--{b}\r\nContent-Disposition: form-data; name="file"; filename="voice.wav"\r\nContent-Type: audio/wav\r\n\r\n'.encode()
             + base64.b64decode(wav) + f"\r\n--{b}--\r\n".encode())
    req = urllib.request.Request(GROQ_STT, data, {"Content-Type": f"multipart/form-data; boundary={b}", "Authorization": "Bearer " + key,
                                                  "User-Agent": "LeonidaVoices"})
    with urllib.request.urlopen(req, timeout=6) as r:
        return json.loads(r.read())["text"].strip()


def parakeet(audio):
    with _parakeet_lock:
        if _parakeet[0] is None:
            import sherpa_onnx
            t, d = time.time(), ROOT / "parakeet"
            _parakeet[0] = sherpa_onnx.OfflineRecognizer.from_transducer(
                encoder=str(d / "encoder.int8.onnx"), decoder=str(d / "decoder.int8.onnx"), joiner=str(d / "joiner.int8.onnx"),
                tokens=str(d / "tokens.txt"), num_threads=2, model_type="nemo_transducer")  # 4 fils : le jeu perd 10 images par seconde
            LOG.info("parakeet charge en %.1f s", time.time() - t)
        s = _parakeet[0].create_stream()
        s.accept_waveform(16000, audio)
        _parakeet[0].decode_stream(s)
        return s.result.text.strip()


def transcribe(wav, decode_wav, lang, hint="", groq_key=""):
    if groq_key and time.time() >= _groq_off[0]:
        try:
            t = time.time()
            text = groq_whisper(wav, lang, hint, groq_key)
            LOG.info("whisper (groq) : %d ms", (time.time() - t) * 1000)
            return text[len(hint):].strip() if hint and text.startswith(hint) else text
        except Exception as e:
            wait = 60.0
            if isinstance(e, urllib.error.HTTPError) and e.code == 429:
                try:  # limite du jour : Groq dit quand revenir
                    wait = min(3600.0, float(e.headers.get("retry-after") or 60))
                except ValueError:
                    pass
            _groq_off[0] = time.time() + wait
            LOG.warning("whisper (groq) : %s, Parakeet pendant %d s", e, wait)
    if lang == "ar":
        raise RuntimeError("Parakeet ne comprend pas l'arabe")  # le tour passe au modele suivant : Gemini, qui ecoute lui-meme
    return parakeet(decode_wav(wav))
