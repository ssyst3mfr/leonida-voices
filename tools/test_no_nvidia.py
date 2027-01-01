"""PC sans carte NVIDIA : l'installeur et le service s'arretent avant tout telechargement.

    py tools/test_no_nvidia.py      (Windows, sans modele ni reseau)
"""
import ast
import logging
import os
import subprocess
import sys
import tempfile
from pathlib import Path
from types import SimpleNamespace

ROOT = Path(__file__).resolve().parents[1]

# ---- service : gpu_error et load_models de server.py, avec un faux PyTorch
source = ROOT / "service" / "server.py"
tree = ast.parse(source.read_text(encoding="utf-8"))
tree.body = [n for n in tree.body if getattr(n, "name", "") in {"gpu_error", "load_models"}]
CPU, LOG, logged, loaded = False, logging.getLogger("test"), [], []
LOG.propagate = False
LOG.addHandler(type("Catch", (logging.Handler,), {"emit": lambda self, r: logged.append(r.getMessage())})())
GPU, QUIET_S = None, 10
STARTED, START_LANG = set(), ["en"]
supertonic = SimpleNamespace(LANGS=("ar",), SUPERTONIC=SimpleNamespace(warm=lambda: loaded.append("supertonic")))
need = lambda name, load: STARTED.add(name) or load()  # noqa: E731
sys.modules["vram"] = SimpleNamespace(rest_when_quiet=lambda *a: None)  # memoire de la carte : pas ici
exec(compile(tree, str(source), "exec"))


def service(error):
    """(modeles charges, erreur donnee au mod) quand la carte repond `error` ("" : elle marche)"""
    global STT, QWEN
    loaded.clear(), logged.clear()
    STT, QWEN = (SimpleNamespace(error="", load=lambda n=n: loaded.append(n)) for n in ("whisper", "qwen"))

    def init():
        if error:
            raise RuntimeError(error)
    sys.modules["torch"] = SimpleNamespace(cuda=SimpleNamespace(init=init))
    load_models()
    assert STT.error == QWEN.error
    return list(loaded), STT.error


assert service("") == (["whisper", "qwen"], "") and not logged
START_LANG[0] = "ar"  # Qwen ne parle pas arabe : il reste hors de la carte
assert service("") == (["supertonic", "whisper"], "")
START_LANG[0] = "en"
mod = (ROOT / "src" / "local_service.inc").read_text(encoding="utf-8")
for text, known in (("Found no NVIDIA driver on your system.", "Found no NVIDIA driver"),
                    ("No CUDA GPUs are available", "No CUDA GPUs are available"),
                    ("The NVIDIA driver on your system is too old (found version 11000).", "driver on your system is too old")):
    models, error = service(text)
    assert not models and text in error and "NVIDIA" in logged[0], (models, error, logged)
    assert known in text and f'"{known}"' in mod, known  # le mod reconnait ce texte (gpuIssue)
sys.modules["torch"] = None  # PyTorch abime : STT.load donne la vraie erreur
load_models()
assert loaded == ["whisper", "qwen"], loaded

# ---- installeur : faux materiel, faux uv qui s'arrete tout de suite (rien n'est telecharge)
AMD = "[pscustomobject]@{Name='AMD Radeon RX 6600'; PNPDeviceID='PCI\\VEN_1002&DEV_73FF'}"
RTX = "[pscustomobject]@{Name='NVIDIA GeForce RTX 3060'; PNPDeviceID='PCI\\VEN_10DE&DEV_2503'}"
BARE = "[pscustomobject]@{Name='Microsoft Basic Display Adapter'; PNPDeviceID='PCI\\VEN_10DE&DEV_2503'}"


def install(cards, driver, args=""):
    """(l'installation a commence ?, texte affiche, code de sortie)"""
    with tempfile.TemporaryDirectory() as t:
        t = Path(t)
        (t / "uv.cmd").write_text(f'@echo started>"{t}\\started"\n@exit /b 1\n')
        ps = (f"function Get-CimInstance {{ {cards} }}\n"
              "function Test-Path { param($Path) if ($Path -like '*nvcuda.dll') { $%s } else { Microsoft.PowerShell.Management\\Test-Path $Path } }\n"
              "& '%s' -Dest '%s' %s\nexit $LASTEXITCODE\n") % (driver, ROOT / "service" / "install.ps1", t / "dest", args)
        (t / "run.ps1").write_text(ps, encoding="utf-8-sig")
        p = subprocess.run(["powershell", "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", str(t / "run.ps1")],
                           capture_output=True, text=True, errors="replace", env={**os.environ, "PATH": f"{t};{os.environ['PATH']}"})
        started = (t / "started").exists()
        assert started == (t / "dest").exists(), "dossier cree avant la verification"
        return started, " ".join((p.stdout + p.stderr).split()), p.returncode


for cards, driver, args, go, says in (
        (AMD, False, "", False, "AMD Radeon RX 6600"),
        (AMD, True, "", False, "need an NVIDIA graphics card"),       # ancien pilote NVIDIA reste apres un changement de carte
        (f"{AMD}; {RTX}", True, "", True, ""),                        # deux cartes (portable)
        (RTX, True, "", True, ""),
        (BARE, False, "", False, "driver was not found"),             # carte NVIDIA sans pilote
        ("throw 'WMI'", True, "", True, ""),                          # Windows ne repond pas : le pilote decide
        ("throw 'WMI'", False, "", False, "driver was not found"),
        (AMD, False, "-Force", True, "")):
    started, text, code = install(cards, driver, args)
    assert started == go and says in text and code == 1, (cards, driver, args, started, code, text)
    assert go or "Nothing was downloaded" in text, text
print("OK : sans carte NVIDIA, ni l'installeur ni le service ne telechargent quoi que ce soit")
