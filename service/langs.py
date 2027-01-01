# Leonida Voices : langues en option (arabe, russe, portugais). Rien n'est telecharge sans demande du joueur :
#   install.bat -Lang ar, le Setup (meme commande), ou le menu du mod (server.py, POST /lang/install).
# lang-files.txt : une ligne par fichier = langue, taille, sha256, chemin, adresse.
#   py langs.py <langue>...
import hashlib
import os
import shutil
import subprocess
import sys
import threading
import time
from pathlib import Path

ROOT = Path(os.environ.get("LV_HOME") or Path(__file__).resolve().parent)
LIST = Path(__file__).resolve().parent / "lang-files.txt"
LANGS = ("ar", "ru", "pt")


def files(lang, is_cpu):
    """[(taille, sha256, fichier, adresse)]. Version NVIDIA : pas de Pocket TTS, Qwen parle deja portugais et russe."""
    rows = [line.split(" ") for line in LIST.read_text(encoding="utf-8").splitlines() if line]
    return [(int(n), sha, ROOT / path, url) for x, n, sha, path, url in rows if x == lang and (is_cpu or not path.startswith("pocket/"))]


def digest(f):
    h = hashlib.sha256()
    with open(f, "rb") as r:
        while b := r.read(1 << 20):
            h.update(b)
    return h.hexdigest()


def missing(lang, is_cpu):
    """Par la taille seulement (rapide) : un fichier n'a son nom qu'une fois complet et verifie."""
    return [f for f in files(lang, is_cpu) if not f[2].exists() or f[2].stat().st_size != f[0]]


def fetch(url, part, seen):
    """curl.exe, comme install.ps1. seen(octets) pendant le telechargement."""
    p = subprocess.Popen(["curl.exe", "--location", "--fail", "--silent", "--show-error", "--retry", "3", "--connect-timeout", "20",
                          "--speed-limit", "1000", "--speed-time", "60", "--output", str(part), url],
                         stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    try:
        while p.poll() is None:
            time.sleep(0.3)
            if part.exists():
                seen(part.stat().st_size)
    finally:
        if p.poll() is None:
            p.kill()
    if p.returncode:
        raise OSError("download failed: " + p.stderr.read().decode("utf-8", "replace").strip()[-200:])


class Download:
    """Un telechargement a la fois ; l'etat est lu par le mod a chaque verification."""

    def __init__(self):
        self.lang, self.done, self.total, self.error, self.running = "", 0, 0, "", False
        self.lock = threading.Lock()

    def state(self):
        return {"lang": self.lang, "done": self.done, "total": self.total, "error": self.error, "running": self.running}

    def run(self, lang, is_cpu, say=lambda text: None):
        """Vrai si la langue est complete."""
        try:
            todo = missing(lang, is_cpu)
            self.total, before = sum(f[0] for f in todo), 0
            if todo and shutil.disk_usage(ROOT).free < self.total + (200 << 20):
                raise OSError(f"not enough free space: {(self.total >> 20) + 200} MB needed")
            for i, (size, sha, f, url) in enumerate(todo):
                say(f"[{i + 1}/{len(todo)}] {f.name} ({size / 1048576:.0f} MB)")
                f.parent.mkdir(parents=True, exist_ok=True)
                part = f.with_name(f.name + ".part")
                fetch(url, part, lambda n: setattr(self, "done", before + min(n, size)))
                if digest(part) != sha:
                    part.unlink()
                    raise OSError(f"damaged download: {f.name}")
                part.replace(f)
                before += size
                self.done = before
            return True
        except Exception as e:
            self.error = str(e) or type(e).__name__
            say("ERROR: " + self.error)
            return False
        finally:
            self.running = False

    def start(self, lang, is_cpu, after=lambda: None):
        """En arriere-plan. Faux si un telechargement est deja en cours."""
        with self.lock:
            if self.running or lang not in LANGS:
                return False
            self.lang, self.done, self.total, self.error, self.running = lang, 0, 0, "", True
        threading.Thread(target=lambda: self.run(lang, is_cpu) and after(), daemon=True).start()
        return True


DOWNLOAD = Download()

if __name__ == "__main__":
    edition = ROOT / "edition.txt"
    is_cpu = edition.exists() and edition.read_text(encoding="ascii", errors="ignore").strip() == "cpu"
    sys.exit(0 if all(DOWNLOAD.run(x, is_cpu, lambda text: print(text, flush=True)) for x in sys.argv[1:] if x in LANGS) else 1)
