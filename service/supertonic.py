# Leonida Voices : les voix arabes. Ni Qwen3-TTS ni Pocket TTS ne parlent arabe ; Supertonic 3 (Supertone, 99 M de parametres,
# 31 langues) le parle sur le processeur, donc dans les deux versions du mod. Fichiers : supertonic-files.txt (install.ps1).
# Suite de calculs d'apres l'exemple Python de Supertone (github.com/supertone-inc/supertonic, MIT) ; modele sous licence
# OpenRAIL-M (voir supertonic/LICENSE et THIRD-PARTY.md).
import json
import logging
import os
import re
import threading
import time
from pathlib import Path
from unicodedata import normalize

import numpy as np

ROOT = Path(os.environ.get("LV_HOME") or Path(__file__).resolve().parent)
LOG = logging.getLogger("lv")
LANGS = ("ar",)
STEPS, STEPS_BUSY = 8, 5  # etapes de calcul ; 5 quand le jeu prend le processeur (reecoute par Whisper : aussi juste, 35 % plus vite)
THREADS = 4   # au-dela, le jeu perd des images

# accent du PNJ -> voix (homme, femme) et vitesse : cinq voix de chaque sexe pour quinze accents, la vitesse les separe un peu
VOICES = {
    "haitian": ("M5", "F5", 1.00), "african": ("M2", "F4", 0.96), "antillais": ("M4", "F3", 1.04), "jamaican": ("M2", "F5", 1.05),
    "cuban": ("M1", "F2", 1.10), "latino": ("M3", "F1", 1.06), "brazilian": ("M4", "F2", 1.03), "southern": ("M5", "F4", 0.94),
    "american": ("M1", "F1", 1.02), "newyork": ("M3", "F3", 1.12), "quebec": ("M4", "F4", 1.02), "british": ("M5", "F3", 0.98),
    "german": ("M2", "F2", 0.98), "italian": ("M1", "F5", 1.08), "russian": ("M3", "F4", 0.95),
}
# ton selon l'humeur du PNJ : le modele n'a pas de consigne de ton, seule la vitesse change
MOOD_SPEED = {"angry": 1.10, "scared": 1.14, "sad": 0.90, "happy": 1.04, "flirty": 0.95, "suspicious": 0.96, "drunk": 0.86}


def voice_for(voice, sex):
    """"ar_haitian_m" -> ("M5", 1.0)"""
    parts = voice.split("_")
    m, f, speed = VOICES.get(parts[1] if len(parts) > 1 else "", VOICES["american"])
    return (f if sex == "f" else m), speed


ONES = ["صفر", "واحد", "اثنين", "ثلاثة", "أربعة", "خمسة", "ستة", "سبعة", "ثمانية", "تسعة", "عشرة", "أحد عشر", "اثنا عشر", "ثلاثة عشر",
        "أربعة عشر", "خمسة عشر", "ستة عشر", "سبعة عشر", "ثمانية عشر", "تسعة عشر"]
TENS = ["", "", "عشرين", "ثلاثين", "أربعين", "خمسين", "ستين", "سبعين", "ثمانين", "تسعين"]
HUNDREDS = ["", "مئة", "مئتين", "ثلاثمئة", "أربعمئة", "خمسمئة", "ستمئة", "سبعمئة", "ثمانمئة", "تسعمئة"]


def words(n):
    """250 -> "مئتين وخمسين" : le modele lit mal les chiffres (reecoute par Whisper). Au-dela du milliard : chiffre par chiffre."""
    if n >= 10 ** 9:
        return " ".join(ONES[int(c)] for c in str(n))
    out = []
    for size, one, two, few in ((10 ** 6, "مليون", "مليونين", "ملايين"), (1000, "ألف", "ألفين", "آلاف")):
        q, n = divmod(n, size)
        if q:
            out.append(one if q == 1 else two if q == 2 else words(q) + " " + (few if q <= 10 else one))
    h, n = divmod(n, 100)
    if h:
        out.append(HUNDREDS[h])
    if n or not out:
        out.append(ONES[n] if n < 20 else (ONES[n % 10] + " و" if n % 10 else "") + TENS[n // 10])
    return " و".join(out)


def level(a):
    """Meme volume pour toutes les voix."""
    rms = float(np.sqrt((a ** 2).mean()))
    return a * min(8.0, max(0.25, 0.095 / max(rms, 1e-4)), 0.97 / max(float(np.abs(a).max()), 1e-4))


def clean(text):
    """Ce que le modele sait lire : pas d'emoji ni de symbole, nombres en lettres, ponctuation a la fin."""
    text = re.sub(r"(?<=\d)[,٬](?=\d{3})", "", text)
    text = re.sub(r"\$\s*(\d+)", r"\1 دولار", text)
    text = re.sub(r"(\d+):00\b", r"\1", text)
    text = re.sub(r"(\d+):(\d\d)", r"\1 و \2", text)
    text = re.sub(r"\d+", lambda m: f" {words(int(m[0]))} ", text)
    text = re.sub("[\U0001F000-\U0001FAFF\u2600-\u27BF\u200b-\u200f\u202a-\u202e\u2066-\u2069\u0640]", "", text)
    text = text.replace("$", " دولار ").replace("%", " بالمئة ")
    text = re.sub(r"[–—‑]", "-", text)
    text = re.sub(r"[_\[\]|/#\\*~^{}<>«»“”\"→←]", " ", text)
    text = re.sub(r"\s+([,.!?;:،؛؟])", r"\1", text)
    text = re.sub(r"\s+", " ", text).strip()
    return text if re.search(r"[.!?;:,،؛؟…]$", text) else text + "."


class Supertonic:
    def __init__(self):
        self.parts, self.styles, self.index, self.cfg, self.error = None, {}, None, None, ""
        self.load_factor = 0.0  # secondes de calcul par seconde de voix, derniere phrase
        self.lock = threading.Lock()  # un seul chargement, une phrase a la fois

    def installed(self):
        d = ROOT / "supertonic"
        return (all((d / "onnx" / f"{n}.onnx").exists() for n in ("duration_predictor", "text_encoder", "vector_estimator", "vocoder"))
                and all((d / "voice_styles" / f"{s}{i}.json").exists() for s in "MF" for i in range(1, 6)))

    def ready(self):
        return self.parts is not None

    def fatal(self):
        """Erreur pour le menu : aucune voix arabe ne peut marcher."""
        return self.error or ("" if self.installed() else "arabic voices missing: run install.bat")

    def load(self):
        """~1 s. Sans danger si c'est deja fait."""
        with self.lock:
            if self.parts is not None or not self.installed():
                return
            try:
                import onnxruntime as ort
                t, d = time.time(), ROOT / "supertonic" / "onnx"
                o = ort.SessionOptions()
                o.intra_op_num_threads = THREADS
                o.add_session_config_entry("session.intra_op.allow_spinning", "0")  # rend le processeur au jeu entre deux calculs
                o.log_severity_level = 3
                parts = [ort.InferenceSession(str(d / f"{n}.onnx"), o, providers=["CPUExecutionProvider"])
                         for n in ("duration_predictor", "text_encoder", "vector_estimator", "vocoder")]
                self.index = json.loads((d / "unicode_indexer.json").read_text(encoding="utf-8"))
                self.cfg = json.loads((d / "tts.json").read_text(encoding="utf-8"))
                self.parts = parts
                LOG.info("supertonic charge en %.1f s", time.time() - t)
            except Exception as e:
                self.error = f"{type(e).__name__}: {e}"
                LOG.exception("supertonic indisponible")

    def style(self, name):
        if name not in self.styles:
            j = json.loads((ROOT / "supertonic" / "voice_styles" / f"{name}.json").read_text(encoding="utf-8"))
            self.styles[name] = [np.array(j[k]["data"], np.float32).reshape(1, *j[k]["dims"][1:]) for k in ("style_ttl", "style_dp")]
        return self.styles[name]

    def say(self, text, voice, lang, sex, mood="", stop=None):
        """(audio float32, frequence), ou None : pas installe, ou le joueur a repris la parole."""
        self.load()
        if self.parts is None:
            return None
        name, speed = voice_for(voice, sex)
        speed *= MOOD_SPEED.get(mood, 1.0)
        with self.lock:
            return self.run(text, lang, name, speed, stop)

    def warm(self):
        """La premiere phrase prepare les calculs : on la fait d'avance."""
        try:
            self.say("مرحبا", "", "ar", "m")
        except Exception as e:
            self.parts, self.error = None, f"{type(e).__name__}: {e}"
            LOG.exception("supertonic : preparation")

    def run(self, text, lang, name, speed, stop=None):
        t, steps = time.time(), STEPS if self.load_factor < 0.5 else STEPS_BUSY
        duration, encoder, estimator, vocoder = self.parts
        ttl, dp = self.style(name)
        ids = [self.index[ord(c)] if ord(c) < len(self.index) else -1 for c in normalize("NFKD", clean(text))]
        tag = lambda s: [self.index[ord(c)] for c in s]
        ids = np.array([tag(f"<{lang}>") + [i for i in ids if i >= 0] + tag(f"</{lang}>")], np.int64)
        mask = np.ones((1, 1, ids.shape[1]), np.float32)
        secs = duration.run(None, {"text_ids": ids, "style_dp": dp, "text_mask": mask})[0] / speed
        emb = encoder.run(None, {"text_ids": ids, "style_ttl": ttl, "text_mask": mask})[0]
        sr, k = self.cfg["ae"]["sample_rate"], self.cfg["ttl"]["chunk_compress_factor"]
        n = int(float(secs[0]) * sr)
        frames = -(-n // (self.cfg["ae"]["base_chunk_size"] * k))
        x = np.random.randn(1, self.cfg["ttl"]["latent_dim"] * k, frames).astype(np.float32)
        lat = np.ones((1, 1, frames), np.float32)
        for i in range(steps):
            if stop is not None and stop.is_set():
                return None
            x = estimator.run(None, {"noisy_latent": x, "text_emb": emb, "style_ttl": ttl, "text_mask": mask, "latent_mask": lat,
                                     "current_step": np.array([i], np.float32), "total_step": np.array([steps], np.float32)})[0]
        audio = vocoder.run(None, {"latent": x})[0].reshape(-1)[:n]
        self.load_factor = (time.time() - t) / max(0.5, n / sr)
        return level(audio), sr


SUPERTONIC = Supertonic()
