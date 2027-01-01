<sub>⚠️ Leonida Voices n'encourage pas le piratage. Ne télécharge et ne partage pas de copie piratée de GTA VI : achète ta propre copie du jeu, légalement, et joue au mod avec elle.</sub>


https://github.com/user-attachments/assets/87e1c26b-50c1-4754-b8c3-aface722cfee


<p align="center">
  <img src="docs/images/banner.png" alt="Leonida Voices — parle à n'importe quel PNJ de GTA VI avec ta voix" width="100%">
</p>

<p align="center">
  <a href="https://github.com/ssyst3mfr/leonida-voices/releases/latest"><img src="https://img.shields.io/github/v/release/ssyst3mfr/leonida-voices?label=release&color=f4f4f4&style=flat-square&labelColor=0a0a0a" alt="Release"></a>
  <img src="https://img.shields.io/badge/actions-291-f4f4f4?style=flat-square&labelColor=0a0a0a" alt="291 actions">
  <img src="https://img.shields.io/badge/GTA%20VI-mode%20histoire%20%C2%B7%20hors%20ligne-2b2b2b?style=flat-square&labelColor=0a0a0a" alt="GTA VI mode histoire, hors ligne">
  <img src="https://img.shields.io/badge/runtime-VODKA%20%2B%20ViceHook-2b2b2b?style=flat-square&labelColor=0a0a0a" alt="VODKA + ViceHook">
  <img src="https://img.shields.io/badge/IA-Gemini%20%C2%B7%20Groq-2b2b2b?style=flat-square&labelColor=0a0a0a" alt="Gemini, Groq">
  <a href="THIRD-PARTY.md"><img src="https://img.shields.io/badge/licence-GPL--3.0-2b2b2b?style=flat-square&labelColor=0a0a0a" alt="GPL-3.0"></a>
</p>

<p align="center">
  <a href="https://github.com/ssyst3mfr/leonida-voices/releases/latest" title="Télécharger la dernière version"><img src="docs/images/button-download-fr.png" alt="Télécharger la dernière version" width="49%"></a> <a href="https://github.com/ssyst3mfr/leonida-voices" title="Clique sur Star en haut à droite de la page"><img src="docs/images/button-star-fr.png" alt="Mets une étoile sur GitHub" width="49%"></a>
</p>

<p align="center">
  <a href="https://ko-fi.com/ssyst3m" title="Tu veux me soutenir ? Paie-moi un café"><img src="docs/images/button-support-fr.png" alt="Tu veux me soutenir ? Paie-moi un café" width="49%"></a>
</p>

<p align="center">
  <a href="README.md">English</a> &nbsp;·&nbsp; <b>Français</b>
</p>

**Leonida Voices** est un mod GTA VI qui te permet de **parler à n'importe quel PNJ avec ton propre micro**. Tu
maintiens une touche, tu dis ce que tu veux, et la personne en face de toi **te répond à voix haute, avec sa propre
voix et son accent** — puis **fait vraiment ce qu'elle a accepté** : te suivre, voler une voiture, te conduire à ton
point GPS, danser, te payer, se battre, s'enfuir…

Chaque PNJ a une personnalité, une humeur, la mémoire de ce que tu lui as dit, et plus ou moins confiance en toi ou
peur de toi. Demande gentiment, paie-le, menace-le ou mens-lui : ça dépend de qui il est.

> **Depuis la 1.8.0 : [Leonida Voices Setup](#leonida-voices-setup).** Il installe et met à jour le mod, et reste ouvert
> pendant que tu joues : le mod passe par lui pour aller sur internet. Tu peux donc bloquer le jeu dans ton pare-feu et
> continuer à parler aux PNJ. [Pourquoi ce changement](#pourquoi-le-setup) · [Changements](CHANGELOG.md)

<p align="center"><img src="docs/images/conversations.png" alt="Exemples de conversations et les actions des PNJ" width="100%"></p>

## Sommaire

- [Ce qu'il sait faire](#ce-quil-sait-faire)
- [Ce qu'il faut](#ce-quil-faut)
- [Installation](#installation)
- [Leonida Voices Setup](#leonida-voices-setup)
- [Bloquer le jeu dans le pare-feu](#bloquer-le-jeu-dans-le-pare-feu)
- [Obtenir tes clés API gratuites](#obtenir-tes-clés-api-gratuites)
- [Voix locales (conseillé)](#voix-locales-conseillé)
- [Première conversation](#première-conversation)
- [Le menu F3](#le-menu-f3)
- [Conseils et limites](#conseils-et-limites)
- [Problèmes courants](#problèmes-courants)
- [Vie privée](#vie-privée)
- [Compiler le code source](#compiler-le-code-source)
- [Journal des changements](CHANGELOG.md)
- [Crédits](#crédits)

## Ce qu'il sait faire

**Parler naturellement.** Appuyer pour parler (**B** au clavier, **croix droite** à la manette par défaut), en **français, anglais, turc, russe, portugais ou arabe**. Le PNJ devant toi
(jusqu'à 9 m environ) t'écoute, se tourne vers toi et répond. Les sous-titres affichent ce que tu as dit et sa
réponse.

**Clavier ou manette.** Les manettes Xbox et PlayStation marchent partout : la **croix bas** ouvre le menu, la croix ou le stick gauche s'y déplace, **A / Croix** valide, **B / Rond** revient, **X / Carré** efface.
Maintiens la **croix droite** pour parler. Chaque touche et bouton se change en bas du menu. Sous VODKA toutes les
manettes marchent ; avec un autre chargeur, une manette PlayStation a besoin de Steam ou DS4Windows (elle apparaît
alors comme une manette Xbox).

**De vraies voix, avec des accents.** Chaque PNJ a une voix qui lui va — haïtien, cubain, latino, jamaïcain, du Sud,
new-yorkais, britannique, brésilien, russe, italien, ouest-africain, antillais, québécois… — choisie d'après qui il
est (son modèle dans le jeu). Sa voix suit son humeur : en colère, effrayé, dragueur, ivre, chuchoté. Les voix sont
placées **en 3D** : plus loin c'est moins fort, à gauche c'est à gauche.

**Ils agissent, pas seulement ils parlent.** **291 actions** et **60 animations** que l'IA peut déclencher,
jusqu'à **3 à la fois** (« suis-moi et tire sur tout le monde » = suivre + tout attaquer) :

<p align="center"><img src="docs/images/features.png" alt="291 actions en 12 familles" width="100%"></p>

| | Exemples |
|---|---|
| **Déplacements** | suivre, rester, venir, aller à un endroit ou à ton point GPS, te guider, se cacher, fuir, patrouiller, faire le guet |
| **Voitures** | monter, voler une voiture, braquer un conducteur, venir te chercher, te conduire n'importe où (GPS ou quartier), faire la course, poursuivre, percuter, tirer depuis la voiture, burnout, réparer, laver, saboter, faire exploser |
| **Combat** | attaquer quelqu'un, se battre à mains nues, tirer sur tout le monde autour, te défendre, garde du corps, attaquer les flics, intimider, arrêter |
| **Argent et objets** | te donner de l'argent, prendre ton argent (vrai argent de ton portefeuille), voler, faire les poches, donner / prendre une arme, donner des munitions, te soigner |
| **Police** | appeler la police sur quelqu'un (une patrouille vient vraiment s'en occuper, sans avis de recherche pour toi), augmenter ou effacer ton niveau de recherche, arrêter |
| **Face à face** | câlin, accolade, bisou, poignée de main, gifle, coup de boule, torse contre torse, se toiser, doigt d'honneur — avec toi ou quelqu'un d'autre |
| **Gestes** | saluer, rire, hausser les épaules, oui / non de la tête, pouce levé, signe de paix, cœur avec les mains, « appelle-moi », calmer, s'asseoir sur un banc, montrer son flingue, tirs de sommation |
| **Relation** | te donner son numéro (ou celui de quelqu'un d'autre), aventure, couple, fiançailles, mariage, couple libre, rupture, divorce, avouer ou pardonner une tromperie |
| **Dettes** | te prêter de l'argent, t'en emprunter, te rembourser, te faire une ardoise, réclamer avant une échéance (sinon il vient te chercher), effacer la dette, te racketter |
| **Sa voiture** | aller chercher sa voiture (celle avec laquelle tu l'as vu rouler, amenée sur la route), te suivre avec, emmener quelqu'un, partir avec, changer de place, sortir quelques minutes, changer de destination en route |
| **Commissions et groupe** | transmettre un message, aller chercher quelqu'un, donner un objet ou de l'argent à quelqu'un, utiliser ce qu'il y a autour (distributeur, banc…), te donner un surnom, changer de tenue, formation du groupe (ligne, file, V, cercle) et allure, style de combat, appeler des renforts et les renvoyer, te faire entrer dans sa bande |
| **Braquages et business** | braquer un magasin, voler à l'étalage, ouvrir un coffre, pirater un distributeur, braquer un fourgon blindé, couper l'alarme, les caméras ou le courant, brouiller la radio des flics, mettre une cagoule, démonter une voiture, blanchir l'argent, vendre ta marchandise ou des armes, plantation, racket, tag |
| **Menaces et gangs** | assommer, tendre une embuscade, tueurs à gages, émeute, bagarre avec une mise, otage, enlèvement et rançon, interrogatoire, mettre le feu, frappe aérienne, trêve avec un gang, attaque de sa planque, infiltration |
| **Travail de police et secours** | contrôle routier, amende, papiers, alcootest, fouilles, barrage, SWAT, hélico de police, sirène, caution, témoignage, ambulance, pompiers, dépanneuse, réanimer quelqu'un |
| **Air, mer et route** | tours en hélico et en bateau, parachute, tir depuis l'hélico, cheval, benne d'un pick-up, klaxon, phares, vitres, clignotants, radio, peinture, moteur, plein d'essence, remorque |
| **Travail et vie sociale** | travailler pour toi contre une paie par jour, formation, livraisons, courses de taxi, rendez-vous à une heure précise, partager sa position, te tenir la main, amener un ami, fête, même tenue que toi, emménager, poster une photo, parler à la presse |
| **Loisirs** | basket, blackjack avec une vraie mise, muscu, piscine, crème solaire, cuisine, jardin, télé, lèche-vitrine |
| **Alcool** | il devient pompette, saoul ou ivre mort en buvant (ça s'entend dans sa façon de parler et dans sa voix), puis dessoûle avec le temps |
| **Animations** | danser (plusieurs styles), twerker, applaudir, fumer, prendre une photo, pompes, étirements, s'asseoir, s'adosser, dormir, pleurer… |

**Seulement là où c'est possible.** Les actions ajoutées dans la 1.7.0 ont besoin de quelque chose de réel autour du PNJ :
un panier pour le basket, un jeu de cartes sur une table pour le blackjack, un vendeur pour un braquage, un hélico pour
voler. S'il n'y a rien, il refuse et il ne se passe rien.

**Monter avec eux.** Quand un PNJ t'attend au volant, va à la voiture et appuie sur la touche pour monter (**F** au clavier,
**Y / Triangle** à la manette) : tu t'assois à côté de lui et il conduit. Pour lui voler sa voiture quand même, vise-le
avec une arme.

**Personnalités et mémoire.** Chaque PNJ a un métier, des traits de caractère, un portefeuille, une confiance et une
peur qui changent selon la discussion. Dès tes premiers mots, il s'invente qui il est (âge, métier, une ligne
d'histoire) et s'y tient. Il garde des **souvenirs** de ce qui compte (ton prénom, une promesse, un deal, une insulte)
et les dernières répliques. Les personnages de l'histoire que tu rencontres sont retenus d'une session à l'autre.

**Contacts.** Quelqu'un qui t'aime bien peut te donner son numéro. Il va dans **F3 → Contacts** avec son prénom, sa
voix, ses souvenirs et votre relation (contact, couple, marié, ex) : choisis-le et il vient te voir, même après avoir
relancé le jeu. Les bagarres à mains nues s'arrêtent quand l'un des deux est à mi-vie, et les deux retiennent qui a gagné.

**Téléphone.** Appuie sur **F2** pour écrire à tes contacts, un par un ou en groupe de 5 au plus. Ils répondent à leur
façon, prennent rendez-vous, viennent te voir, te prêtent de l'argent ou envoient leur position, et s'en souviennent
quand tu les revois. **Tab** montre ce que quelqu'un ressent pour toi (amitié, confiance, respect, loyauté, amour) et ce
qu'il retient. Tes amis t'écrivent parfois d'eux-mêmes. Un SMS coûte environ 6 fois moins de jetons qu'une phrase parlée.

**Conscients du monde.** Les PNJ savent le temps qu'il fait (et s'il pleut vraiment), s'ils sont à l'intérieur, si tu
es blessé, qui est armé autour et ce que font les gens, et ce qui vient de se passer près d'eux : coups de feu, morts,
explosions, accidents, la police. Quelqu'un à qui tu as parlé réagit tout seul quand il se passe quelque chose, et tes
compagnons lancent des sujets d'eux-mêmes.

**Choisis leur docilité.** *Facile* : ils acceptent (presque) tout. *Normal* : il faut les convaincre — l'argent, les
menaces, le charme et les mensonges marchent sur la bonne personne. *Difficile* : ils refusent presque tout.

**Vivants pendant qu'ils parlent.** Les PNJ te font face et changent de posture selon leur humeur pendant qu'ils
écoutent et réfléchissent. **Leurs lèvres bougent** au rythme de la voix générée, sans lancer une deuxième
réplique du jeu. Les passants se taisent pendant la conversation, sauf les personnages de l’histoire.

**Écrire au lieu de parler.** Appuie sur **T** : une case de texte s'ouvre, **← →** choisit à qui tu écris, **Entrée**
envoie.

<p align="center"><img src="docs/images/how-it-works.png" alt="Comment marche une réplique : toi, Whisper, Gemini ou Groq, Qwen3-TTS, le jeu" width="100%"></p>

## Ce qu'il faut

| | Nécessaire |
|---|---|
| **Jeu** | Ta propre copie légale de **GTA VI** (PC), mode histoire, hors ligne |
| **Runtime** | VODKA (ou un autre runtime qui charge [ViceHook](https://github.com/ACDevkit/vicehook)) |
| **Système** | Windows 10 ou 11, 64 bits, un **micro** |
| **IA** | Une clé **Gemini** et/ou une clé **Groq**, gratuites ([comment les avoir](#obtenir-tes-clés-api-gratuites)) |
| **Voix locales, version NVIDIA** | Une carte graphique **NVIDIA** (RTX série 20 ou plus récente, ~5 Go de mémoire vidéo libre en jeu, pilote récent), **~10 Go** d'espace disque |
| **Voix locales, version AMD** | N'importe quelle carte graphique (AMD, Intel, ancienne NVIDIA) : les voix tournent sur le processeur. ~1 Go de mémoire libre, **~2 Go** d'espace disque |

Les voix locales sont conseillées, pas obligatoires : le mod marche aussi avec les voix **Gemini** ou **Windows** et une
clé **Gemini**. Groq a besoin des voix locales.

## Installation

**Le plus simple :** télécharge **[LeonidaVoices-Setup.exe](https://github.com/ssyst3mfr/leonida-voices/releases/latest)**, ouvre-le,
choisis le dossier de ton jeu, clique sur **Installer**, mets ta clé, et laisse-le ouvert pendant que tu joues. Voir
[Leonida Voices Setup](#leonida-voices-setup).

Tu peux aussi installer à la main ou en une commande, plus bas. Dans tous les cas, **garde le Setup ouvert pendant que tu joues**.

**Mise à jour.** Ferme le jeu et le service vocal avant de remplacer les fichiers. Garde ton INI et tes souvenirs.
Si ton service vocal est sur un autre disque, copie aussi les nouveaux `server.py`, `fastloop.py` et `vram.py` dans le dossier
`[local] home` indiqué par ton INI. Conserve les modèles et les voix existants. Version AMD : relance plutôt
`install.bat`, il ne télécharge que ce qui manque.

1. Dans la [dernière release](https://github.com/ssyst3mfr/leonida-voices/releases/latest), télécharge le zip de ta carte graphique :
   - **NVIDIA** (RTX série 20 ou plus récente) : **`LeonidaVoices-v1.9.1-NVIDIA.zip`**
   - **AMD, Intel ou ancienne NVIDIA** : **`LeonidaVoices-v1.9.1-other-cards-AMD.zip`**
2. Ferme le jeu.
3. Ouvre le zip et copie **le contenu de son dossier `mods`** dans le dossier `mods` à côté de `vodka.exe` (crée-le
   s'il n'existe pas). Si tu as déjà un `ViceHook.dll` venant d'un autre mod, tu peux garder le tien.
4. *(Conseillé)* Installe les voix locales : voir [Voix locales](#voix-locales-conseillé).
5. Ouvre **LeonidaVoices-Setup.exe** (même page de téléchargement) et laisse-le ouvert.
6. Lance le jeu, charge ta partie, appuie sur **F3** et ajoute ta ou tes clés.

> **Langue du menu.** Le menu F3 et les PNJ sont en **anglais** par défaut. Pour jouer en **français**, en **turc**, en **russe**, en **portugais** ou en **arabe** : **F3** →
> **NPC language** → **← →** (anglais → français → turc → russe → português → العربية). Ce seul réglage change le menu et la langue des PNJ.
> Tu peux aussi mettre `language=en`, `fr`, `tr`, `ru`, `pt` ou `ar` sous `[general]` dans `LeonidaVoices.ini`. Le turc utilise les
> voix Gemini : le moteur local (Qwen3-TTS) ne parle pas turc, donc avec **Local (PC)** le mod passe aux voix Gemini.
> Le russe, le portugais et l'arabe marchent avec les trois moteurs de voix ; **Windows** a besoin d'une voix de cette langue installée dans Windows.
>
> L'arabe est nouveau dans la version 1.14.0. Le menu, le téléphone et les sous-titres sont en arabe standard, de droite à gauche. Tu peux parler
> n'importe quel dialecte : le PNJ répond dans le même. Le portugais est celui du Brésil. Le russe, le portugais et l'arabe n'ont pas encore été testés
> en jeu, et aucun natif n'a relu les textes. Les corrections sont bienvenues : ils sont dans [`src/ru.inc`](src/ru.inc), [`src/pt.inc`](src/pt.inc) et [`src/ar.inc`](src/ar.inc).

```
vodka\
└─ mods\
   ├─ ViceHook.dll
   ├─ LeonidaVoices.asi
   └─ LeonidaVoices\
      ├─ anims.tsv, scenarios.tsv, districts.tsv
      └─ service\          (voix locales : install.bat, server.py…)
```

Au premier lancement, le mod crée `mods\LeonidaVoices.ini` (tes réglages) et `mods\LeonidaVoices.log` (ce qu'il fait).

#### Installation complète en une commande (mod + voix locales)

Ferme le jeu, ouvre **PowerShell**, remplace la première ligne par le dossier qui contient `vodka.exe`, puis colle
tout le bloc et appuie sur Entrée. Il choisit la version NVIDIA ou AMD selon ta carte graphique, la copie dans `mods`
(tes réglages sont gardés), installe les voix locales (NVIDIA : 10 à 30 minutes, ~10 Go ; AMD : environ 5 minutes,
~2 Go) et règle le **Moteur de voix** sur **Local (PC)**. Pas assez de place sur `C:` ? Mets un autre dossier dans
`$voicesDir`.

```powershell
& {
    $vodka  = "C:\vodka"   # dossier qui contient vodka.exe
    $voices = $true        # $false = sans les voix locales
    $voicesDir = ""        # vide = dans mods ; ou un autre disque, ex. "E:\LeonidaVoices"

    $ErrorActionPreference = "Stop"
    $ProgressPreference = "SilentlyContinue"
    if (-not (Test-Path "$vodka\vodka.exe")) { Write-Warning "vodka.exe not found in $vodka : fix the first line."; return }
    if (Get-Process vodka -ErrorAction SilentlyContinue) { Write-Warning "Close the game first."; return }
    [Net.ServicePointManager]::SecurityProtocol = "Tls12"

    # 1. le mod
    $rel = Invoke-RestMethod "https://api.github.com/repos/ssyst3mfr/leonida-voices/releases/latest"
    $card = if ((Get-CimInstance Win32_VideoController).PNPDeviceID -match "VEN_10DE") { "NVIDIA" } else { "AMD" }
    $zip = $rel.assets | Where-Object { $_.name -like "*-$card.zip" } | Select-Object -First 1
    $tmp = Join-Path $env:TEMP "LeonidaVoices-setup"
    if (Test-Path $tmp) { Remove-Item $tmp -Recurse -Force }
    New-Item -ItemType Directory $tmp | Out-Null
    Write-Host "Downloading Leonida Voices $($rel.tag_name), $card version..." -ForegroundColor Cyan
    Invoke-WebRequest $zip.browser_download_url -OutFile "$tmp\mod.zip" -UseBasicParsing
    Expand-Archive "$tmp\mod.zip" "$tmp\x"
    $src = (Get-ChildItem "$tmp\x" -Recurse -Directory -Filter mods | Select-Object -First 1).FullName
    $dst = Join-Path $vodka "mods"
    New-Item -ItemType Directory $dst -Force | Out-Null
    if (Test-Path "$dst\ViceHook.dll") { Remove-Item "$src\ViceHook.dll" }   # garde le ViceHook que tu as déjà
    Copy-Item "$src\*" $dst -Recurse -Force
    Remove-Item $tmp -Recurse -Force
    Write-Host "Mod installed in $dst" -ForegroundColor Green

    # 2. les voix locales (sur ta carte NVIDIA, ou sur le processeur)
    if ($voices) {
        $svc = "$dst\LeonidaVoices\service"
        $args2 = @("-ExecutionPolicy", "Bypass", "-NoProfile", "-File", "$svc\install.ps1")
        if ($voicesDir) { $args2 += @("-Dest", $voicesDir) }
        Write-Host "Installing the local voices (NVIDIA: 10 to 30 min, ~10 GB; AMD: about 5 min, ~2 GB)..." -ForegroundColor Cyan
        & powershell @args2
        if ($LASTEXITCODE) { Write-Warning "Local voices: install failed (see above). The mod works without them."; return }
        # le mod utilise les voix locales, et les trouve si elles sont sur un autre disque
        Add-Type -Namespace LV -Name Ini -MemberDefinition '[DllImport("kernel32.dll", CharSet = CharSet.Unicode)] public static extern bool WritePrivateProfileString(string s, string k, string v, string f);'
        [LV.Ini]::WritePrivateProfileString("voice", "engine", "local", "$dst\LeonidaVoices.ini") | Out-Null
        if ($voicesDir) { [LV.Ini]::WritePrivateProfileString("local", "home", $voicesDir, "$dst\LeonidaVoices.ini") | Out-Null }
    }
    Write-Host "Done. Start the game, press F3, paste your Gemini and/or Groq key, then hold B near someone." -ForegroundColor Green
}
```

Ensuite, lance le jeu, appuie sur **F3** et colle ta ou tes clés : voir la section suivante. Relance la même commande
pour mettre à jour.

## Leonida Voices Setup

Un petit programme pour tout ce qui entoure le mod. Il ne lance **pas** le jeu : utilise VODKA ou ton launcher comme d'habitude.

1. Télécharge **LeonidaVoices-Setup.exe** dans la [dernière release](https://github.com/ssyst3mfr/leonida-voices/releases/latest) et ouvre-le.
2. Choisis le **dossier du jeu** (celui de `vodka.exe`, ou du programme du jeu de ton launcher) et clique sur **Installer**. La version NVIDIA
   ou AMD est choisie selon ta carte graphique.
3. Mets ta clé gratuite **Gemini** et/ou **Groq**.
4. **Laisse la fenêtre ouverte** (tu peux la réduire) et lance le jeu. *Internet pour le mod* passe à **connecté**.

Il peut aussi charger les voix locales **avant** le jeu, changer toutes les touches (clavier, souris, manette), mettre à jour ou réparer le
mod, et il explique les erreurs avec quoi faire.

### Pourquoi le Setup

Le 22 décembre 2026, GitHub a [bloqué le dépôt de VODKA](https://github.com/github/dmca/blob/master/2026/12/2026-12-22-take-two.md)
après une demande DMCA. Beaucoup de joueurs ont encore VODKA sur leur PC, et son launcher connaît toujours les adresses internet qui
servaient aux mises à jour. Si quelqu'un d'autre récupérait un jour une de ces adresses, il pourrait proposer une fausse mise à jour. **On ne
connaît aucun cas de ce genre**, mais bloquer le jeu et son launcher dans le pare-feu de Windows est une précaution raisonnable.

Le problème : le mod tourne *dans* le jeu. Avec le jeu bloqué, il ne pouvait plus joindre l'IA non plus, sauf chez ceux qui utilisent les voix
locales. Le mod passe donc maintenant par le Setup, un programme à part :

```
Mod (dans le jeu, bloqué)  →  Leonida Voices Setup (sur le même PC)  →  Gemini
```

- Le Setup ne transmet que les demandes du mod à **Gemini**. Rien d'autre ne peut sortir du jeu par là.
- Il n'écoute que sur ton PC (`127.0.0.1`) et ne garde ni tes clés, ni ce que tu dis.
- Avec les **voix locales**, le service vocal parle déjà lui-même à Gemini et Groq, en dehors du jeu.
- **Setup fermé ?** Le mod essaie en direct, comme avant. Ça marche si le jeu n'est pas bloqué. S'il l'est, un message en jeu te demande d'ouvrir le Setup.

**Bon à savoir.** Le Setup est dans les six langues du mod (boutons en haut à droite). Il n'est pas signé, donc Windows peut afficher *éditeur inconnu*. Son code source n'est
pas dans ce dépôt ; celui du mod y est. Vérifie ton téléchargement avec `SHA256SUMS.txt`. Si ton antivirus le signale, ne désactive pas ton
antivirus : installe [à la main](#installation) et dis-le-nous dans une [issue](https://github.com/ssyst3mfr/leonida-voices/issues).

## Bloquer le jeu dans le pare-feu

Facultatif. Ferme le jeu, ouvre **PowerShell en administrateur**, mets le dossier de ton jeu dans la première ligne et colle :

```powershell
$game = "C:\vodka"   # dossier qui contient vodka.exe
Get-ChildItem $game -Filter *.exe | Where-Object Name -notlike "*Setup*" | ForEach-Object {
    foreach ($way in "Inbound", "Outbound") {
        New-NetFirewallRule -DisplayName "Block $($_.Name) $way" -Group "Game blocked" -Direction $way -Action Block -Program $_.FullName | Out-Null
    }
}
```

Pour annuler :

```powershell
Remove-NetFirewallRule -Group "Game blocked"
```

Les règles suivent l'emplacement exact : recommence si tu déplaces le jeu. Un pare-feu ne te protège pas d'une « nouvelle version » que tu
télécharges toi-même sur un site inconnu.

## Obtenir tes clés API gratuites

L'IA qui fait réfléchir les PNJ tourne en ligne. Les deux services ont une **offre gratuite**, sans carte bancaire.
Il te faut au moins une clé ; avec les deux, le mod passe à l'autre quand l'une atteint sa limite.

### Gemini (Google)

1. Va sur **[aistudio.google.com/apikey](https://aistudio.google.com/apikey)** et connecte-toi avec un compte Google.
2. Clique sur **Create API key** (créer une clé), puis **copie**-la.
3. En jeu : **F3** → **Clé Gemini** → **Entrée**. Le mod colle la clé depuis ton presse-papiers.

Gemini peut aussi **t'entendre** et **parler** pour les PNJ tout seul (sans voix locales), et c'est lui qui crée les
voix d'accent que les voix locales imitent (une fois, voir plus bas).

### Groq

1. Va sur **[console.groq.com/keys](https://console.groq.com/keys)** et connecte-toi.
2. Clique sur **Create API Key**, donne-lui un nom, puis **copie**-la (elle commence par `gsk_`).
3. En jeu : **F3** → **Clé Groq** → **Entrée**.

Groq répond très vite (environ une demi-seconde) et refuse moins. Il ne lit que du texte : il lui faut donc les
[voix locales](#voix-locales-conseillé) (elles transforment ta voix en texte).

### Lequel répond en premier ?

**F3** → **Priorité IA** : *Gemini → Groq* ou *Groq → Gemini*. Quand le premier atteint sa limite gratuite ou échoue,
le suivant répond, et le premier est réessayé une minute plus tard.

Tes clés sont **chiffrées avec ton compte Windows** (DPAPI de Windows) dans `LeonidaVoices.ini` : copier ce fichier
sur un autre PC ne les révèle pas. Pour retirer une clé, choisis-la dans **F3** et appuie sur **Suppr**.

## Voix locales (conseillé)

Avec les voix locales, c'est ton PC qui dit les répliques des PNJ. C'est plus rapide, sans limite de voix par jour, et
c'est obligatoire pour Groq. Le mod existe en deux versions, un zip chacune :

| | Version NVIDIA | Version AMD (toutes cartes) |
|---|---|---|
| **Tourne sur** | La carte graphique | Le processeur : rien n'est demandé à la carte graphique |
| **Voix des PNJ** | Qwen3-TTS, une voix par accent, âge et sexe, avec les humeurs | Pocket TTS, 23 voix toutes faites partagées entre les 15 accents. Les accents sont plus légers |
| **Écoute** | Whisper, sur ton PC | Gemini écoute lui-même ton enregistrement. Avec Groq : son Whisper en ligne (gratuit, limité par jour), puis Parakeet sur ton PC |
| **Ta voix enregistrée** | Ne quitte jamais ton PC | Est envoyée à Gemini ou à Groq |
| **Téléchargement** | ~10 Go | ~2 Go |
| **Langues** | Anglais, français, portugais, russe ; arabe avec 10 voix toutes faites sur le processeur (Supertonic) | Anglais, français, portugais ; arabe avec les mêmes 10 voix ; russe avec les voix Piper, plus simples |

Pour changer de version, copie l'autre zip par-dessus le mod et relance `install.bat`.

### Version AMD

1. Ouvre `vodka\mods\LeonidaVoices\service` et double-clique sur **`install.bat`** (une fois, ~2 Go, environ 5 minutes).
2. Lance le jeu. **F3** → **Moteur de voix** → **Local (PC)**. La ligne **Service local** affiche *prêt* après quelques secondes.

### Version NVIDIA

**Installation (une fois, ~10 Go, 10 à 30 minutes) :**

1. Ouvre `vodka\mods\LeonidaVoices\service` et double-clique sur **`install.bat`**.
   Il installe [uv](https://docs.astral.sh/uv/), Python 3.12, PyTorch pour cartes NVIDIA et les paquets de voix dans
   ce dossier. Rien n'est installé ailleurs sur ton PC. Il vérifie d'abord ta carte graphique : sans carte NVIDIA et
   son pilote, il s'arrête avant de télécharger quoi que ce soit.
2. Lance le jeu. **F3** → **Moteur de voix** → **Local (PC)**.
3. Le premier lancement télécharge Whisper et Qwen3-TTS (~4 Go) — la ligne **Service local** du menu affiche
   *chargement des modèles…*, puis *prêt*.
4. **Voix d'accent** : avec une **clé Gemini**, le mod crée avec Gemini une voix par accent, âge et sexe (une seule
   fois, quelques-unes à la fois), et le service local les imite. **F3** → **Voix d'accent prêtes** → **Entrée**
   prépare tout de suite les plus courantes. Tant qu'un accent n'est pas prêt, le PNJ prend la voix prête la plus
   proche, ou une voix de secours (Piper).

### Les deux versions

Pas assez de place sur `C:` ? Installe-le sur un autre disque : ouvre PowerShell dans le dossier `service` et lance
`powershell -ExecutionPolicy Bypass -File install.ps1 -Dest E:\LeonidaVoices`, puis ajoute ceci dans
`mods\LeonidaVoices.ini` :

```ini
[local]
home=E:\LeonidaVoices
```

**Autres langues.** Seules les voix anglaises et françaises sont installées. L'arabe, le russe et le portugais ne se téléchargent que si tu le demandes, de trois façons :

- **En jeu :** **F3** → **Langue des PNJ**, choisis la langue, puis **Télécharger cette langue**, juste sous **Service local**. Tu peux continuer à jouer.
- **Dans le Setup :** active la langue, puis clique sur **Installer**, **Mettre à jour** ou **Ajouter les voix**.
- **À la main :** dans le dossier `service`, `install.bat -Lang ar` (ou `ru`, `pt` ; plusieurs : `-Lang ar,pt`). Si tu as utilisé `-Dest`, remets-le.

| Langue | Version NVIDIA | Version AMD |
|---|---|---|
| **Arabe** (`ar`) | ~400 Mo, nécessaire | ~400 Mo, nécessaire |
| **Russe** (`ru`) | ~120 Mo, facultatif : voix de secours, Qwen3-TTS parle déjà russe | ~120 Mo, nécessaire |
| **Portugais** (`pt`) | ~60 Mo, facultatif : une voix de secours pour les hommes, Qwen3-TTS parle déjà portugais | ~420 Mo, nécessaire |

Là où les voix sont nécessaires et absentes, le mod utilise les voix Gemini. Une mise à jour garde les langues que tu as déjà.
L'arabe a dix voix toutes faites, cinq hommes et cinq femmes ([Supertonic 3](https://huggingface.co/Supertone/supertonic-3)). Elles tournent sur le processeur et n'ont pas besoin
d'une clé Gemini pour être créées, mais les 15 accents se les partagent : on n'entend pas les accents.

Le mod démarre le service tout seul au lancement du jeu, et le service se ferme quand le jeu se ferme. Avec la version
NVIDIA, il met les voix en priorité temps réel sur la carte graphique pour qu'elles restent rapides pendant que le jeu
l'utilise.

## Première conversation

1. Approche-toi de quelqu'un (quelques mètres).
2. **Maintiens B**, dis *« Salut, tu t'appelles comment ? »*, **relâche B**.
3. Il se tourne vers toi et répond. Continue : *« Suis-moi. »* — *« Monte dans la voiture et conduis-moi à mon point
   GPS. »* — *« Je te donne 50 dollars si tu danses. »*
4. Pour parler à quelqu'un d'autre, regarde-le et maintiens B à nouveau.

Idées : demande-lui de **voler une voiture et de t'emmener quelque part**, de **te défendre**, d'**attaquer quelqu'un**
à côté, de **voler** quelqu'un, d'**appeler ses potes**, de **danser**, de **te donner son flingue**, d'**appeler la
police**, de **se cacher**… Plusieurs choses à la fois, ça marche : *« Suis-moi et tire sur ceux qui nous attaquent. »*

## Le menu F3

<p align="center"><img src="docs/images/menu.png" alt="Le menu F3" width="60%"></p>

**↑ ↓** naviguer · **← →** régler · **Entrée** valider · **Suppr** effacer une clé · **F3** fermer.
À la manette : **croix / stick gauche** naviguer et régler · **A / Croix** valider · **X / Carré** effacer · **B / Rond**
fermer · **croix bas** l'ouvre.

Le menu est en **anglais** par défaut ; **NPC language** (*Langue des PNJ* une fois en français) le fait passer, avec les PNJ, en **français**, en **turc**, en **russe**, en **portugais**, en **arabe**, puis de nouveau en anglais.
L'image montre le menu en anglais ; il passe en français avec **Langue des PNJ**.

| Section | Réglage | Ce qu'il fait |
|---|---|---|
| | **Mod actif** | Active ou coupe le mod |
| **Intelligence artificielle** | **Priorité IA** | Gemini → Groq ou Groq → Gemini |
| | **Modèle** | Le modèle Gemini (Flash-Lite est le plus rapide et a le plus de requêtes gratuites) |
| | **Clé Gemini / Clé Groq** | **Entrée** colle ta clé depuis le presse-papiers, **Suppr** l'efface |
| **Audio** | **Micro / Sortie de la voix** | Quels périphériques utiliser |
| | **Tester le micro** | Enregistre 3 s et les réécoute, avec un niveau |
| **Voix des PNJ** | **Moteur de voix** | **Local (PC)** (conseillé) · **Gemini** (accents, petite limite par jour) · **Windows** (hors ligne, basique) |
| | **Service local** | Son état ; **Entrée** le revérifie |
| | **Voix d'accent prêtes** | Combien de voix d'accent existent ; **Entrée** crée les plus courantes |
| | **Écouter un accent** | Fait entendre chaque accent |
| **PNJ** | **Langue des PNJ** | Anglais, français, turc, russe, portugais ou arabe (aussi la langue du menu) |
| | **Docilité des PNJ** | Facile · Normal · Difficile |
| **Affichage & son** | **Sous-titres · Voix dans l'espace (3D) · Volume des voix** | |
| | **Couper les voix du jeu autour** | Les passants se taisent pendant que tu parles |
| | **Réactions spontanées** | Les PNJ réagissent à ce qui se passe ; tes compagnons lancent des sujets |
| **Contacts** | **Téléphone : messages** | Ouvre le téléphone (**F2**) |
| | **Tes contacts t'écrivent d'eux-mêmes** | Un ami t'écrit de temps en temps, toutes les 15 minutes au plus |
| | *(une ligne par contact)* | **Entrée** : il vient te voir · **Suppr** : l'oublier |
| **Données** | **Oublier les conversations** | Efface ce dont les PNJ se souviennent pour cette session |
| | **Utilisation** | Jetons utilisés et leur coût estimé si tu étais sur une offre payante |
| **Touches** | **Menu (clavier) · Parler, maintenir (clavier) · Téléphone (clavier) · Écrire au PNJ (clavier)** | **Entrée**, puis appuie sur la nouvelle touche (**Échap** annule). **F3**, **B**, **F2** et **T** par défaut |
| | **Menu (manette) · Parler, maintenir (manette)** | **A / Croix**, puis le bouton ou la combinaison (3 boutons au plus) ; **X / Carré** l'enlève. **croix bas** et **croix droite** par défaut |

### Lèvres et sous-titres du jeu

Dans **F3**, **Lèvres synchronisées (jeu)** génère une animation faciale à partir du volume de la voix IA.
Le mod lit les poses dans ton fichier `audio.rpf` et crée un cache privé `LeonidaVoices-lips.bin`.
Ne partage pas ce cache. Le mod ne déclenche aucun dialogue pour animer la bouche.
En cas de problème, désactive cette option ou règle `game_lips=0` dans `[general]`. Les gestes restent actifs.

Pour les sous-titres natifs, choisis **Style des sous-titres → Jeu** et active les sous-titres dans le jeu.
Le russe garde toujours les sous-titres du mod : on ne sait pas si la police des sous-titres du jeu contient le cyrillique.
Ces fonctions sont expérimentales sur la version 1.0.2.1. Les voix passent toujours par XAudio2.

## Conseils et limites

- **Limites gratuites.** Les offres gratuites ont des limites par minute et par jour (elles changent ; regarde tes
  tableaux de bord Google AI Studio et Groq). Avec les deux clés, le mod passe à l'autre quand l'une est épuisée.
  Sur Groq, chaque réplique utilise environ 1 200 jetons.
- **Les voix Gemini** (moteur de voix *Gemini*) ont une toute petite limite gratuite par jour : après, les PNJ
  passent aux voix Windows. Utilise **Local (PC)**.
- **Vitesse.** Avec les voix locales, les premiers mots arrivent environ 1 à 2 secondes après avoir relâché la touche.
- **Animations.** GTA VI ne laisse les mods jouer que des animations de « scénario ». Si le jeu n'a une animation que
  pour les femmes (ou que pour les hommes), le PNJ fait la plus proche.
- **Lèvres.** Si le jeu refuse de jouer les répliques d'un PNJ (certains personnages), le mod passe à une animation du visage.
- **Les contacts** reviennent avec le même modèle, la même voix et leurs souvenirs, mais le jeu peut les habiller autrement.
- **Tout n'est pas parfait.** « Remettre » un chapeau est seulement retenu, un gang rejoint ne dure que la session, la
  nouvelle tenue est choisie par le jeu, et un PNJ ivre parle ivre mais ne marche pas ivre.
- **Des hélicos, pas d'avions.** Les pilotes du jeu ne savent pas poser un avion : les PNJ pilotent seulement des hélicos.
- **Le blackjack** se joue sur les 103 tables de la carte où un jeu de cartes est posé ; le jeu n'a pas d'animation de
  cartes. Pas de billard non plus, pour la même raison.
- **La coupure de courant** a besoin d'un ViceHook qui laisse les mods changer les lumières. Celui du zip ne le fait pas
  encore : avec lui, le PNJ dit que ce n'est pas possible.
- **Solo uniquement.** Joue hors ligne.

## Problèmes courants

| Problème | Solution |
|---|---|
| Rien ne se passe quand je maintiens B (ou la croix droite) | Vérifie que **Mod actif** est allumé, que le bon **Micro** est choisi (**Tester le micro**), et regarde `mods\LeonidaVoices.log` |
| « Ouvre Leonida Voices Setup et laisse-le ouvert » | Ouvre **LeonidaVoices-Setup.exe** : le mod le trouve en quelques secondes, pas besoin de relancer le jeu |
| « IA : connexion impossible » | Le jeu est bloqué ou hors ligne : ouvre le Setup et vérifie ta connexion internet |
| « Ajoute ta clé API dans le menu (F3) » | Ajoute une clé : voir [Obtenir tes clés API gratuites](#obtenir-tes-clés-api-gratuites) |
| « Groq marche avec les voix Local (PC) » | Installe les [voix locales](#voix-locales-conseillé) et choisis **Moteur de voix** → **Local (PC)** |
| « IA : HTTP 400/403 » | Recolle ta clé (**F3** → clé → **Entrée**), après l'avoir recopiée sur le site |
| « IA : HTTP 429 » | Limite gratuite atteinte : ajoute l'autre clé, change la **Priorité IA**, ou attends |
| Service local : *pas installé* | Lance `mods\LeonidaVoices\service\install.bat`, ou règle `[local] home=` si tu l'as installé ailleurs |
| Le service local reste sur *chargement des modèles…* plusieurs minutes | Le premier démarrage après avoir allumé le PC peut prendre 3 à 5 minutes : Windows lit (et Windows Defender analyse) les ~4 Go de bibliothèques des voix ; les démarrages suivants sont plus rapides. Ajouter le dossier des voix aux exclusions de Defender (Sécurité Windows → Protection contre les virus et menaces → Gérer les paramètres → Exclusions) peut accélérer |
| Service local : *carte NVIDIA nécessaire* | Tu as la version NVIDIA du mod : installe la **version AMD**, qui marche avec toutes les cartes. Si tu as bien une carte NVIDIA, installe son [pilote](https://www.nvidia.com/drivers) et relance le jeu |
| Service local : *pilote NVIDIA trop ancien* | Mets à jour ton [pilote](https://www.nvidia.com/drivers) NVIDIA, puis relance le jeu |
| Service local : *erreur* | Lis `service.log` dans le dossier du service. Version NVIDIA : vérifie que ton pilote est récent et que la carte a ~5 Go libres. Version AMD : relance `install.bat` |
| Voix robotique | Le moteur de voix est sur *Windows*, ou la voix de cet accent n'est pas encore prête (**Voix d'accent prêtes** → **Entrée**, il faut une clé Gemini) |
| Le PNJ dit oui mais ne fait rien | Envoie les lignes de `LeonidaVoices.log` de ce moment dans une issue |

## Vie privée

- Avec les **voix locales, version NVIDIA**, ta voix ne quitte jamais ton PC : seuls le **texte** de ce que tu as dit et
  une courte description de la scène (heure, lieu, qui est le PNJ) partent vers Gemini ou Groq.
- Avec les **voix locales, version AMD**, ta réplique enregistrée et cette description sont envoyées à Gemini ou à Groq.
- Avec le moteur de voix **Gemini**, ta réplique enregistrée est envoyée à Gemini.
- **Leonida Voices Setup** transmet les demandes du mod à Gemini et ne garde rien. Il demande aussi à GitHub la dernière version du mod.
- Aucune image de ton jeu n'est jamais envoyée. Rien n'est envoyé ailleurs. Aucune télémétrie.
- Tes clés restent sur ton PC, chiffrées avec ton compte Windows.

## Compiler le code source

Il faut **Visual Studio 2022** (ou les Build Tools) avec *Développement Desktop en C++*.

```bat
git clone https://github.com/ssyst3mfr/leonida-voices
cd leonida-voices
build.bat
```

Ça donne `build\LeonidaVoices.asi`. Tout le nécessaire est dans le dépôt (`third_party\vicehook` contient les en-têtes
du SDK ViceHook ; la bibliothèque d'import est faite à partir de `ViceHook.def`).

| Dossier | Contenu |
|---|---|
| `src/` | Le mod : `voices.cpp` (boucle, menu, PNJ), `actions.inc`, `living.inc`, `more.inc` (ce que font les PNJ), `world.inc` (ce qu'ils voient autour), `persona.h` (les consignes de l'IA et la liste des actions), `ru.inc`, `pt.inc` et `ar.inc` (les textes russes, portugais et arabes), `llm.h` (requêtes Gemini), `audio.h` (micro, voix 3D), `local*.inc` (dialogue avec le service local) |
| `service/` | Le service de voix locales (`server.py` : Whisper, Qwen3-TTS, Groq) et son installateur |
| `data/` | Étiquettes des animations, noms des scénarios, points des quartiers |
| `tools/` | `gen_ids.py` (identifiants des natives), `gen_peds.py` (profils des PNJ), programmes de test, `make_readme_images.py` + `readme-images/` (les images de cette page, du HTML rendu par Chrome) |

## Crédits

Leonida Voices est fait par **syst3m**, avec l'aide de ces projets — merci à eux.

| Projet | Par | Licence | Sert à |
|---|---|---|---|
| SixNG | SixNG | GPL-3.0-only | Décodeur d’animations adapté de `crates/sixng-core/src/anim.rs` |
| [ViceHook](https://github.com/0x000NULL/vicehook) · [`larp-support`](https://github.com/ACDevkit/vicehook) | Ethan Aldrich (0x000NULL) · ACDevkit | MIT | Script hook, chargeur de `.asi`, natives, menu à l'écran, touches |
| [Kerosene](https://github.com/ACDevkit/Kerosene) | ACDevkit et contributeurs | MIT | Argent du joueur, armes, les 1 424 animations étiquetées, réglages de combat de GTA VI, noms de la météo |
| [ViceNET](https://github.com/trevaun23/ViceNET) | trevaun23 et contributeurs (catalogue d'animations à deux : RageMC) | MIT | Idées et méthodes : lèvres par répliques muettes du jeu, passants qui se taisent, animations à deux et gestes, souvenirs et contacts, événements du monde, bagarres jusqu'à mi-vie, protection contre les natives qui plantent, et ses autres actions (dettes, couple, voiture à soi, commissions, surnoms, formation, ivresse, style de combat, changement de tenue) |
| [ScriptHook VI](https://github.com/modpapi/scripthook-vi) NativeDB | modpapi et contributeurs | CC BY 4.0 | Noms et identifiants des natives de GTA VI |
| [ai-npcs](https://github.com/AvixWinner/ai-npcs) | AvixWinner | GPL-3.0 | Noms des scénarios et points des quartiers de Leonida (fichiers de données) |
| [Menyoo DX12](https://github.com/joeplenty/menyoo-dx12) | joeplenty | — | Les noms des modèles du jeu, pour donner un profil à chaque PNJ |
| [SixNG](https://github.com/holdmysocks/SixNG) | holdmysocks | GPL-3.0 | Outil de recherche (non fourni) : les gestes de conversation du jeu, les vrais noms des gestes, les groupes de PNJ et la façon dont les scripts du jeu arrêtent et menottent |
| [heavy-chassis](https://github.com/ssyst3mfr/leonida-voices/issues/1) | heavy-chassis | — | Recherches sur le jeu : sous-titres natifs, format des clips du visage, famille de voix de chaque PNJ |
| [Whisper](https://huggingface.co/openai/whisper-large-v3-turbo) | OpenAI | MIT | Ta voix en texte, sur ton PC |
| [Qwen3-TTS](https://github.com/Qwen/Qwen3-TTS) | équipe Qwen d'Alibaba | Apache-2.0 | Voix des PNJ, sur ton PC |
| [faster-qwen3-tts](https://github.com/andimarafioti/faster-qwen3-tts) | Andrés Marafioti | MIT | Qwen3-TTS rapide |
| [Pocket TTS](https://github.com/kyutai-labs/pocket-tts) · [voix](https://huggingface.co/kyutai/tts-voices) | Kyutai | MIT · CC BY 4.0 | Voix des PNJ de la version AMD |
| [Parakeet TDT 0.6B v3](https://huggingface.co/nvidia/parakeet-tdt-0.6b-v3) · [sherpa-onnx](https://github.com/k2-fsa/sherpa-onnx) | NVIDIA · k2-fsa | CC BY 4.0 · Apache-2.0 | Écoute de secours de la version AMD |
| [Piper](https://github.com/OHF-voice/piper1-gpl) · [voix](https://huggingface.co/rhasspy/piper-voices) | Open Home Foundation / Rhasspy | GPL-3.0 · selon la voix | Voix de secours |
| [PyTorch](https://pytorch.org) · [Transformers](https://github.com/huggingface/transformers) · [FastAPI](https://github.com/fastapi/fastapi) · [uv](https://docs.astral.sh/uv/) | leurs auteurs | BSD · Apache-2.0 · MIT | Le service local |
| [API Gemini](https://ai.google.dev/) · [Groq](https://groq.com/) | Google · Groq | leurs conditions | Le cerveau des PNJ (tes propres clés) |
| VODKA | skuza | — | Le runtime sur lequel le mod est fait et testé |

- Inspiration : *Scam With Your Friends*, pour l'idée de faire la voix en local et de n'envoyer que du texte à l'IA.
- Microsoft XAudio2, X3DAudio, WinHTTP, DPAPI, SAPI · polices Bahnschrift, Segoe UI et Consolas (Windows, non redistribuées).
- Fait avec l'aide de [Claude Code](https://claude.com/claude-code) (Anthropic).

Licences complètes et détails : [THIRD-PARTY.md](THIRD-PARTY.md).

---

<sub>Leonida Voices est un mod gratuit, fait par un fan, non commercial et pour le solo. Il ne contient aucun code,
donnée ni fichier du jeu. GTA VI est une marque de Rockstar Games / Take-Two Interactive ; ce projet n'est ni affilié
ni approuvé par eux. Utilise les mods hors ligne uniquement, à tes risques. Licence : [GPL-3.0](LICENSE).</sub>

<p align="center">
  <a href="https://github.com/ssyst3mfr/leonida-voices" title="Clique sur Star en haut à droite de la page"><img src="docs/images/button-star-fr.png" alt="Mets une étoile sur GitHub" width="49%"></a>
</p>

<p align="center">
  <a href="https://ko-fi.com/ssyst3m" title="Tu veux me soutenir ? Paie-moi un café"><img src="docs/images/button-support-fr.png" alt="Tu veux me soutenir ? Paie-moi un café" width="49%"></a>
</p>
