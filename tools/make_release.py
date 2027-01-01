# Builds the two release zips, release\LeonidaVoices-v<version>-NVIDIA.zip and -other-cards-AMD.zip, from build\LeonidaVoices.asi, the repository's data and service files,
# and a ViceHook.dll. They only differ by service\edition.txt and README.txt: either one can be copied over the other. Never takes an .ini, a log or anything with keys.
# Usage: py tools\make_release.py <ViceHook.dll> <version>     e.g.  py tools\make_release.py C:\vodka\mods\ViceHook.dll 1.0.0
import hashlib, os, re, shutil, sys, zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
vicehook, ver = sys.argv[1], sys.argv[2]
out = os.path.join(ROOT, 'release')
TEXT = {
    'NVIDIA': {
        'en3': """3. Run mods\\LeonidaVoices\\service\\install.bat once (local voices on your NVIDIA card, ~10 GB).
   Other graphics card (AMD, Intel): download the AMD version instead.
""",
        'en6': """6. If upgrading a separate local service, stop it and copy server.py, fastloop.py, vram.py, supertonic.py, langs.py and lang-files.txt to its folder.
7. Arabic voices (~400 MB), only if you want them: F3 > Download this language, or install.bat -Lang ar
""",
        'fr3': """3. Lance une fois mods\\LeonidaVoices\\service\\install.bat (voix locales sur ta carte NVIDIA, ~10 Go).
   Autre carte graphique (AMD, Intel) : telecharge plutot la version AMD.
""",
        'fr6': """6. Service local separe : arrete-le puis copie server.py, fastloop.py, vram.py, supertonic.py, langs.py et lang-files.txt dans son dossier.
7. Voix arabes (~400 Mo), seulement si tu les veux : F3 > Telecharger cette langue, ou install.bat -Lang ar
"""},
    'AMD': {
        'en3': """3. Run mods\\LeonidaVoices\\service\\install.bat once (local voices on your processor, ~2 GB, any graphics card).
""",
        'en6': """6. Upgrading: run install.bat again, it only downloads what is missing.
7. Arabic, Russian or Portuguese voices, only if you want them: F3 > Download this language, or install.bat -Lang ar (ru, pt)
""",
        'fr3': """3. Lance une fois mods\\LeonidaVoices\\service\\install.bat (voix locales sur ton processeur, ~2 Go, toutes cartes graphiques).
""",
        'fr6': """6. Mise a jour : relance install.bat, il ne telecharge que ce qui manque.
7. Voix arabes, russes ou portugaises, seulement si tu les veux : F3 > Telecharger cette langue, ou install.bat -Lang ar (ru, pt)
"""}}
sums = []
for edition in ('NVIDIA', 'AMD'):
    t = TEXT[edition]
    name = f'LeonidaVoices-v{ver}-{edition}'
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
    for f in ('server.py', 'fastloop.py', 'vram.py', 'requirements.txt', 'install.ps1', 'install.bat', 'cpu.py', 'cpu-files.txt', 'requirements-cpu.txt',
              'pocket-french.yaml', 'pocket-english.yaml', 'pocket-portuguese.yaml', 'supertonic.py', 'langs.py', 'lang-files.txt'):
        cp('service/' + f, os.path.join(lv, 'service'))
    with open(os.path.join(lv, 'service', 'edition.txt'), 'w') as f:
        f.write('cpu\n' if edition == 'AMD' else 'nvidia\n')
    cp('LICENSE', os.path.join(stage, 'LICENSE.txt'))
    cp('THIRD-PARTY.md', stage)
    cp('third_party/vicehook/LICENSE', os.path.join(stage, 'licenses', 'ViceHook-LICENSE.txt'))
    cp('third_party/vicehook/NOTICE.md', os.path.join(stage, 'licenses', 'ViceHook-NOTICE.md'))
    cp('third_party/LICENSE-Kerosene', os.path.join(stage, 'licenses', 'Kerosene-LICENSE.txt'))
    cp('third_party/LICENSE-GPL-3.0.txt', os.path.join(stage, 'licenses', 'GPL-3.0.txt'))
    cp('third_party/LICENSE-LeonidaVoices-MIT', os.path.join(stage, 'licenses', 'LeonidaVoices-before-GPL-MIT.txt'))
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
        f.write(f'''Leonida Voices v{ver}, {edition} version - talk to any NPC in GTA VI with your voice. By syst3m.
Full guide / Guide complet: https://github.com/ssyst3mfr/leonida-voices

Play only with your own legal copy of GTA VI. / Joue uniquement avec ta propre copie legale de GTA VI.

EASIER: LeonidaVoices-Setup.exe, on the release page, does all of this. Leave it open while you play.

INSTALL
1. Close the game.
2. Copy the CONTENTS of the "mods" folder into the "mods" folder next to vodka.exe.
{t['en3']}4. In game: F3 -> paste your Gemini and/or Groq key (copy it, then Enter on the key line).
   Gemini: https://aistudio.google.com/apikey    Groq: https://console.groq.com/keys
5. Hold B or D-pad right to talk. T types. F3 or D-pad down opens the menu.
{t['en6']}
PLUS SIMPLE : LeonidaVoices-Setup.exe, sur la page de la release, fait tout ca. Laisse-le ouvert pendant que tu joues.

INSTALLATION
1. Ferme le jeu.
2. Copie le CONTENU du dossier "mods" dans le dossier "mods" a cote de vodka.exe.
{t['fr3']}4. En jeu : F3 -> colle ta cle Gemini et/ou Groq (copie-la, puis Entree sur la ligne de la cle).
5. Maintiens B ou la croix droite pour parler. T pour ecrire. F3 ou la croix bas pour le menu.
{t['fr6']}''')
    for dp, _, files in os.walk(stage):  # garde-fou : jamais de reglages, de journaux ni de cles
        for fn in files:
            low = fn.lower()
            if low.endswith(('.bin', '.rpf')):
                raise ValueError(f'Unexpected game data or cache: {fn}')
            assert not low.endswith(('.ini', '.log', '.pyc')), fn
            if low.endswith(('.py', '.txt', '.md', '.ps1', '.bat', '.tsv')):
                text = open(os.path.join(dp, fn), encoding='utf-8', errors='ignore').read()
                if re.search(r'AIza[\w-]{25,}|gsk_[\w-]{20,}', text):
                    raise ValueError(f'Possible API key in {fn}')
    # GitHub trie les fichiers par nom et l'ancienne commande du README (<= v1.5.1) prend le premier zip : NVIDIA doit passer devant
    zname = name.replace('-AMD', '-other-cards-AMD') + '.zip'
    zpath = os.path.join(out, zname)
    with zipfile.ZipFile(zpath, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for dp, _, files in os.walk(stage):
            for fn in sorted(files):
                p = os.path.join(dp, fn)
                z.write(p, os.path.relpath(p, out))
    h = hashlib.sha256(open(zpath, 'rb').read()).hexdigest()
    sums.append(f'{h}  {zname}\n')
    print(zpath, os.path.getsize(zpath) // 1024, 'KB', h)
open(os.path.join(out, 'SHA256SUMS.txt'), 'w', newline='\n').write(''.join(sums))
