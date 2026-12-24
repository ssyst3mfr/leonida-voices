# Builds release\LeonidaVoices-<version>.zip from build\LeonidaVoices.asi, the repository's data and service files,
# and a ViceHook.dll. Never takes an .ini, a log or anything with keys.
# Usage: py tools\make_release.py <ViceHook.dll> <version>     e.g.  py tools\make_release.py C:\vodka\mods\ViceHook.dll 1.0.0
import hashlib, os, re, shutil, sys, zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
vicehook, ver = sys.argv[1], sys.argv[2]
name = 'LeonidaVoices-v' + ver
out = os.path.join(ROOT, 'release')
stage = os.path.join(out, name)
if os.path.exists(stage):
    shutil.rmtree(stage)
mods = os.path.join(stage, 'mods')
lv = os.path.join(mods, 'LeonidaVoices')
os.makedirs(os.path.join(lv, 'service'))
os.makedirs(os.path.join(stage, 'licenses'))


def cp(src, dst):
    shutil.copy2(os.path.join(ROOT, src) if not os.path.isabs(src) else src, dst)


cp('build/LeonidaVoices.asi', mods)
cp(vicehook, mods)
for f in ('anims.tsv', 'scenarios.tsv', 'districts.tsv', 'SOURCE.txt'):
    cp('data/' + f, lv)
for f in ('server.py', 'fastloop.py', 'requirements.txt', 'install.ps1', 'install.bat'):
    cp('service/' + f, os.path.join(lv, 'service'))
cp('LICENSE', os.path.join(stage, 'LICENSE.txt'))
cp('THIRD-PARTY.md', stage)
cp('third_party/vicehook/LICENSE', os.path.join(stage, 'licenses', 'ViceHook-LICENSE.txt'))
cp('third_party/vicehook/NOTICE.md', os.path.join(stage, 'licenses', 'ViceHook-NOTICE.md'))
cp('third_party/LICENSE-Kerosene', os.path.join(stage, 'licenses', 'Kerosene-LICENSE.txt'))
cp('third_party/LICENSE-GPL-3.0.txt', os.path.join(stage, 'licenses', 'GPL-3.0.txt'))
cp('third_party/LICENSE-ViceNET', os.path.join(stage, 'licenses', 'ViceNET-LICENSE.txt'))
cp('CHANGELOG.md', stage)
# Include the exact sources needed to rebuild the combined module.
source = os.path.join(stage, 'source')
for sub in ('src', 'third_party/vicehook/sdk/inc'):
    os.makedirs(os.path.join(source, sub), exist_ok=True)
    for filename in sorted(os.listdir(os.path.join(ROOT, sub))):
        if filename.endswith(('.h', '.cpp', '.inc')):
            cp(os.path.join(sub, filename), os.path.join(source, sub))
cp('build.bat', source)
cp('third_party/vicehook/ViceHook.def', os.path.join(source, 'third_party/vicehook'))
cp('third_party/LICENSE-GPL-3.0.txt', os.path.join(source, 'third_party'))
with open(os.path.join(stage, 'README.txt'), 'w', encoding='utf-8', newline='\r\n') as f:
    f.write(f'''Leonida Voices v{ver} - talk to any NPC in GTA VI with your voice. By syst3m.
Full guide / Guide complet: https://github.com/ssyst3mfr/leonida-voices

Play only with your own legal copy of GTA VI. / Joue uniquement avec ta propre copie legale de GTA VI.

INSTALL
1. Close the game.
2. Copy the CONTENTS of the "mods" folder into the "mods" folder next to vodka.exe.
3. With an NVIDIA card (recommended): run mods\\LeonidaVoices\\service\\install.bat once (local voices, ~10 GB).
   No NVIDIA card: skip this, and in F3 set Voice engine to Gemini or Windows (Gemini key needed).
4. In game: F3 -> paste your Gemini and/or Groq key (copy it, then Enter on the key line).
   Gemini: https://aistudio.google.com/apikey    Groq: https://console.groq.com/keys
5. Hold B or D-pad right to talk. T types. F3 or D-pad down opens the menu.
6. If upgrading a separate local service, stop it and copy server.py and fastloop.py to its folder.
7. Russian with local voices, service already installed: run install.bat again (two backup voices, ~120 MB).

INSTALLATION
1. Ferme le jeu.
2. Copie le CONTENU du dossier "mods" dans le dossier "mods" a cote de vodka.exe.
3. Avec une carte NVIDIA (conseille) : lance une fois mods\\LeonidaVoices\\service\\install.bat (voix locales, ~10 Go).
   Sans carte NVIDIA : saute cette etape, et dans F3 mets Moteur de voix sur Gemini ou Windows (cle Gemini obligatoire).
4. En jeu : F3 -> colle ta cle Gemini et/ou Groq (copie-la, puis Entree sur la ligne de la cle).
5. Maintiens B ou la croix droite pour parler. T pour ecrire. F3 ou la croix bas pour le menu.
6. Service local separe : arrete-le puis copie server.py et fastloop.py dans son dossier.
7. Russe avec les voix locales, service deja installe : relance install.bat (deux voix de secours, ~120 Mo).
''')
for dp, _, files in os.walk(stage):  # garde-fou : jamais de reglages, de journaux ni de cles
    for fn in files:
        low = fn.lower()
        if low.endswith(('.bin', '.rpf')):
            raise ValueError(f'Unexpected game data or cache: {fn}')
        assert not low.endswith(('.ini', '.log', '.pyc')), fn
        if low.endswith(('.py', '.txt', '.md', '.ps1', '.bat', '.tsv')):
            t = open(os.path.join(dp, fn), encoding='utf-8', errors='ignore').read()
            if re.search(r'AIza[\w-]{25,}|gsk_[\w-]{20,}', t):
                raise ValueError(f'Possible API key in {fn}')
zpath = os.path.join(out, name + '.zip')
with zipfile.ZipFile(zpath, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
    for dp, _, files in os.walk(stage):
        for fn in sorted(files):
            p = os.path.join(dp, fn)
            z.write(p, os.path.relpath(p, out))
h = hashlib.sha256(open(zpath, 'rb').read()).hexdigest()
open(os.path.join(out, 'SHA256SUMS.txt'), 'w').write(f'{h}  {name}.zip\n')
print(zpath, os.path.getsize(zpath) // 1024, 'KB', h)
