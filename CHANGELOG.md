# Changelog

All notable changes to Leonida Voices. Versions follow [semantic versioning](https://semver.org/).

## [1.14.0] — 2027-01-01

### Added

- **Arabic**: menu, phone, messages and subtitles from right to left, voice recognition, and NPCs who answer in Arabic, in the dialect you speak.
- Ten local Arabic voices (Supertonic 3, on the processor, in both versions). They need no Gemini key to be created.
- **Languages on demand**: the voices of Arabic, Russian and Portuguese are downloaded only if you ask, from the menu of the mod (**Download this language**, while
  you play), from the Setup, or with `install.bat -Lang ar`. Gemini voices are used until then. An update keeps the languages already installed.
- The Setup is in the six languages of the mod too, with buttons at the top right. It starts in the language of Windows.
- The orders caught by the mod itself (speed, dances, money, what is possible around) and the memory search also understand Arabic.

### Changed

- The local voices install English and French only: about 190 MB less to download with the NVIDIA version, 550 MB less with the AMD version.

### Fixed

- In every language, an NPC could say "sure, I'm coming" and then do nothing: when the AI wrote an endless life story for someone you meet for the first time, the
  answer was cut and its actions were lost (6 answers out of 17 in a test with Gemini). The actions are now kept.

## [1.13.0] — 2026-12-29

### Added

- **Speed, by voice**: while someone drives you, say "faster", "speed up", "step on it"... Each time is one step more, up to three (about 86, 119, then 162 km/h, when
  the road allows it). "Slow down" goes back to normal speed. In the five languages.

### Fixed

- Getting in next to someone who agreed to drive you could end in a loop where the game stole their car and threw them out. From the moment they accept, the game now
  sees them as your partner.
- A driver already at the wheel left without waiting for you.
- Any trip longer than two minutes was dropped on the way: they now drive you to the end, and stop at the nearest road when the place itself is away from it.
- "Bellevue", "Belleville", "Bell View"... are understood as Belville.
- The log notes the distance left every 30 seconds, and a driver who stands still gets the route again.

## [1.12.0] — 2026-12-28

### Added

- **Phone** (**F2**, or **F3 → Phone**): text your contacts, wherever they are. They answer in their own way, remember it when you meet, agree to a
  meeting (place and hour), come to you, lend you money, share their location, put a place on your GPS. Someone within 10 m answers out loud. A contact
  who is near takes simple orders by text (follow, stay, wait in the car...). On a gamepad: quick replies with **D-pad ← →**, hold **Y / Triangle** to dictate.
- **Group chats**, up to 5 contacts: they answer you and each other, and can all come to the same meeting. One question to the AI for the whole group.
- **Contact page** (**Tab** in a chat): friendship, trust, respect, loyalty, romance, what they remember (**Delete** erases one memory), send money,
  cancel a meeting, forget them.
- Friends text you first now and then: every 15 minutes at most, never during a fight or while a text is waiting for you. Can be turned off.
- **Memory**: up to 90 memories per contact instead of a short list, each with a weight, a place and a date. Before every answer the mod picks the ones that
  fit what you are saying, in the five languages, on the PC, with no AI call. Small talk fades, important things stay.
- **Relationships**: five feelings moved by what really happens (paid, helped, threatened, stood up, attacked...) and eight levels, from hostile to family.
- Meetings: a reminder 30 minutes before; the person remembers whether you came, and texts you if you did not.
- Log: a line when the mod itself takes more than 8 ms in one image, with the part responsible.

### Fixed

- The game froze for about 0.13 s at **every answer** of a contact (measured: 131 to 166 ms): the memory file was rewritten line by line. It is now kept in memory and
  written in the background.
- Changing a setting in the menu caused the same freeze.
- The game froze for 60 to 80 ms at the first voice of a session, while the sound output was opening.
- A change of trust was only saved at the following answer.

Your contacts and memories are converted by themselves. A copy of the old file is kept: `LeonidaVoices-memoire-1.11.ini`.

## [1.11.2] — 2026-12-28

### Fixed

- Local voices, NVIDIA version: much lower FPS when the voices were loaded before the game with the Setup (issue #8). Whisper and Qwen kept about
  4.4 GB of video memory all the time, even when nobody was talking, and the game did not get it back. The voices now leave the graphics card
  after 10 seconds without speech, wait in the normal memory, and come back when you talk.

## [1.11.1] — 2026-12-27

### Fixed

- Local voices, NVIDIA version: the voices created while the game runs are now added by themselves. Before, the mod asked the local service for them
  only once per game: on the very first start, most of them were missing until **Enter** on **Local service** or a restart.
- A voice that could not be prepared is tried again later, by itself.

### Changed

- Welcome screen: the sentence about this problem is gone.

## [1.11.0] — 2026-12-27

### Added

- Welcome screen, the first time the menu is opened: choice of the language, then what to know before playing (the mod is free, the voices must be
  loaded first, where to follow their loading). To see it again: `welcome=0` under `[general]` in `mods\LeonidaVoices.ini`.
- The Setup shows the same information to someone who installs the mod for the first time, and gives the chosen language to the mod.

## [1.10.0] — 2026-12-26

### Added

- **Portuguese** (Brazilian): `language=pt`, or **NPC language → Português** in F3. The menu, the notifications and the NPCs' answers are in
  Portuguese, and you talk to them in Portuguese. It works with the Gemini, local and Windows voices.
- Local voices: Qwen3-TTS speaks Portuguese on NVIDIA cards, Pocket TTS on the processor (AMD version, ~360 MB more), and Piper has a male backup voice.
  If the local voices are already installed, click **Update** in the Setup or run `install.bat` again.
- The Setup creates the accent voices in Portuguese too.

Not tested in game yet, and not reviewed by a native speaker: corrections are welcome in `src/pt.inc`.

## [1.9.1] — 2026-12-26

### Added

- "Support me: buy me a coffee" in the F3 menu and in the Setup: it opens ko-fi.com/ssyst3m in your browser. The mod stays free, nothing is locked.

## [1.9.0] — 2026-12-26

### Changed

- The whole mod is now under **GPL-3.0**, original code included (it was MIT). Versions already released keep their licence.

### Added

- You can take the person you are talking to hostage: hands up, a call to the family, and the ransom drop on the map. They run off when you let them go or
  once the ransom is paid.
- The accent of an NPC follows the voice the game gave them (Latino, rural, Black Miami...), and their age when the model name doesn't tell it.
  Game version 1.0.2.1 only; on another one the model name decides, as before. Research by heavy-chassis (issue #1).

### Fixed

- The "enter vehicle" key next to a driver you were just talking to gets you in the passenger seat. It used to steal the car, unless they had already
  agreed to drive you. If the game still starts the theft, the driver is put back at the wheel. Aim at them to steal the car.
- A driver goes to the district you named when the AI forgot it. They also stop waiting (and repeating "Get in as a passenger") after 2 to 5 minutes.
- "Shoot everyone": an NPC can fight people of their own group (two construction workers), and changes target sooner when they cannot hit someone.
- Voices stayed on one side (always the right ear, for example) whatever the camera did, for a whole session: the camera direction could be misread while
  the game was loading. It is now checked all the time.
- NPCs no longer stay frozen in an animation. A talking gesture stops with the voice, and what you ask for (smoke, dance, sit...) ends after 15 to 90
  seconds; then they go back to their life. "Wait here" and "stand guard" last 10 minutes.
- When the game refuses the "cheer" or "read a map" animation, they give a thumbs up or look at their phone instead. "Smile" is understood.
- NPCs are told to write full words: text-message spelling sounded wrong once read aloud.
- An NPC who had no game voice yet when you met is checked again before the first answer.
- An NPC who has less money than promised says so, and is told never to offer more than they carry.

## [1.8.0] — 2026-12-25

You can block the game in your firewall and still talk to NPCs. Why: VODKA's GitHub repository was blocked after a DMCA notice, and people
now cut the game from the internet in case someone takes over an old update address. The mod runs inside the game, so it was cut off too.

### Added

- **Leonida Voices Setup** (`LeonidaVoices-Setup.exe`, a separate download): installs, updates and repairs the mod, loads the local voices
  before the game, sets your keys and shortcuts, explains errors. It also creates the missing accent voices when it loads the voices.
- The mod reaches Gemini through the Setup when it is open. If it is closed, the mod tries directly as before, and a message asks you to open it.
- Mouse shortcuts: wheel button and side buttons, in the F3 menu or in the Setup.
- Firewall instructions in the README.

### Fixed

- Closing the menu with **Backspace** made your character hit the people around. While the menu is open, every action of the game is now blocked
  (mouse included), until you release the key or button that closes it. The camera stays free.

### Changed

- **Leave the Setup open while you play.** It is needed if the game is blocked and you use the Gemini or Windows voices, or play in Turkish.

## [1.7.0] — 2026-12-24

The biggest update so far: 114 new actions (177 → 291), and you can ride next to an NPC without stealing their car.

### Added

- 114 new actions, each one only where it is really possible. Basketball needs a hoop, blackjack a table with a deck of
  cards, cooking a kitchen or a grill, a robbery a shop with its shopkeeper. If the place, object, vehicle or person is
  not there, the NPC says no and nothing happens.
  - **Threats and gangs (15)**: knock someone out, ambush, hitmen, riot, truce with a gang, raid on its hideout, step
    between you and an attacker, street fight with a bet, hostage, kidnapping, ransom, interrogation, set fire, air
    strike, enemies marked on your map.
  - **Robberies and shady business (26)**: rob a shop, shoplift, crack a safe, hack an ATM, rob an armored truck, cut the
    alarm, wipe the cameras, cut the power, jam the police radio, distract the cops, free an arrested person, pay bail,
    mask, search the bodies, clean the scene, carry the bag to the trunk, launder the money, sell your goods, sell you
    weapons, run a weed grow, protection money, chop a car, remove its tracker, set off car alarms, tag a wall, infiltrate
    a gang and warn you.
  - **Police and rescue (19)**: traffic stop, ticket, papers, breath test, search a person or a car, uncuff, take someone
    to the station, roadblock, close a street, SWAT, police helicopter, siren, testify for you, ambulance, firefighters,
    put out a fire, bring someone back to life, tow truck.
  - **Vehicles (19)**: helicopter and boat rides, parachute, shoot from the helicopter, horse, ride in the back of a
    pickup, bring you your car, buy it, paint it, tune it, refuel, hitch a trailer, horn, headlights, windows up and down,
    blinkers, radio, let you pass.
  - **Working for you (9)**: hire someone for a daily pay, fire them, give them a raise, train them, collect what they
    earned, serve or refuse a customer, taxi fare with you as the driver, delivery with the cash brought back.
  - **Social life (13)**: hold hands, meet at a set hour, share their location, set your GPS, bring a friend, matchmaking,
    party, gather a crowd, same outfit as you, move in, sleep until morning, photo posted online, talk to the press.
  - **Leisure and small jobs (13)**: basketball, blackjack with a real bet, gym, swimming pool, sunscreen, cook, garden,
    watch TV, window shopping, drill on a building site, stock check, clean a weapon, makeup.
- People who work for you, their pay, their level and where they live are kept between sessions.

### Changed

- Up to 10 long actions run at the same time, instead of 3: several NPCs can be busy at once.
- If you get out on the way, your driver stops, waits, and sets off again when you get back in.
- An NPC you ask to get in a car waits for you at the wheel for up to 10 minutes.
- The AI is told what is possible around the NPC, and what is not.

### Fixed

- When an NPC waits for you at the wheel, the enter-vehicle key puts you in a passenger seat instead of throwing them out
  of the car. Aim a weapon at the driver to steal the car anyway. Cars of strangers are stolen as before.

## [1.6.0] — 2026-12-24

### Added

- AMD version (`LeonidaVoices-v1.6.0-other-cards-AMD.zip`): the local voices run on the processor, with any graphics card. Pocket TTS
  speaks English and French with 23 voices shared between the 15 accents, Piper speaks Russian and takes over if Pocket
  TTS is missing, crashes or is too slow. Gemini listens to your recording itself; for Groq, its online Whisper turns it
  into text, then Parakeet on your PC when the free limit is reached. No PyTorch: ~2 GB instead of ~10 GB.
- `install.ps1 -Cpu` installs the AMD version from a copy of the repository.

### Changed

- The release has two zips, NVIDIA and AMD. The one-command install picks the right one. The NVIDIA version works as
  before.
- On a PC without an NVIDIA card, the NVIDIA version now points to the AMD version, in `install.bat` and in F3.
- Backup voice files get their name only once fully downloaded: a cut download no longer leaves a broken voice.

## [1.5.1] — 2026-12-24

### Changed

- The local voices check for an NVIDIA card before downloading anything. `install.bat` stops with a clear message on a PC
  without one (`install.bat -Force` skips the check), and the service no longer downloads its models (~4 GB) when it
  cannot use the card.
- F3 says *needs an NVIDIA card* or *NVIDIA driver too old* instead of *error (see service.log)*, with what to do in the
  help line. Picking **Local (PC)** without an NVIDIA driver shows a notification.

## [1.5.0] — 2026-12-23

### Added

- Russian: `language=ru` in `LeonidaVoices.ini`, or **NPC language** in F3 (← → cycles English → French → Turkish →
  Russian). The menu, help, notifications and contacts are translated, NPCs answer in spoken street-style Russian,
  Gemini gets a Russian hint for your voice, and the local service transcribes Russian with Whisper. English, French
  and Turkish are unchanged.
- Russian voices with all three engines: **Gemini** (accent voices made with `ru-RU`, kept in a new `[voices_ru]`
  section), **Local (PC)** (Qwen3-TTS speaks Russian) and **Windows** (needs a Russian voice installed in Windows).
- Two Russian backup voices (Piper, Dmitri and Irina) for the local service. If it is already installed, update its
  files and run `install.bat` again to get them.
- With **Subtitle style** on **Game**, Russian uses the mod's own subtitles: it is not known whether the game's subtitle
  font has Cyrillic.
- The Russian texts are in `src/ru.inc`. No native speaker has reviewed them yet, and corrections are welcome. Russian
  has not been tested in game yet.

### Fixed

- What an NPC remembers about you and who they are could be cut in the middle of a letter, or saved as `?`, in alphabets
  other than Latin (some Turkish letters too). Texts are now cut by letters, and those letters survive in
  `LeonidaVoices-memoire.ini` on any Windows language.
- The menu's Delete key is shown as `Del` outside French (it said `Suppr` in every language), and the French
  "vérification..." is no longer garbled.

Thanks to @Kuronamiqp, who made their own Russian version of v1.4.0 and offered to share it in
[#7](https://github.com/ssyst3mfr/leonida-voices/issues/7). We have not received that code: this is a separate
implementation, built on the structure of the Turkish contribution by @tarikkemalyanik
([#5](https://github.com/ssyst3mfr/leonida-voices/pull/5)). Thanks to both.

## [1.4.1] — 2026-12-23

### Fixed

- Typing to an NPC (T) no longer moves your character or throws punches. Under VISE, the keyboard block the mod asked
  for only stopped window messages, while VODKA polls the keys directly, so the game still received them. The mod now
  also turns the game's own controls off on every frame while the text box is open, with any loader. Enter and Esc stay
  blocked until you release them, so closing the box does not jump or open the pause menu. The camera stays free.
  Thanks to @thuslarro for [#6](https://github.com/ssyst3mfr/leonida-voices/issues/6).

## [1.4.0] — 2026-12-19

### Added

- Turkish: `language=tr` in `LeonidaVoices.ini`, or **NPC language** in F3 (← → cycles English → French → Turkish).
  The menu, help, notifications and contacts are translated, NPCs answer in spoken street-style Turkish, Gemini
  gets a Turkish hint for your voice, and the local service transcribes Turkish with Whisper. Turkish accent voices
  are made with `tr-TR` and kept in a new `[voices_tr]` section. The local voice engine (Qwen3-TTS) has no Turkish,
  so Turkish falls back to Gemini voices and says so. English and French are unchanged.

## [1.3.1] — 2026-12-16

### Fixed

- Fixed a freeze in French when formatting a controller binding containing Y / Triangle, alone or in a combination. Thanks to @bruno32600 for [#3](https://github.com/ssyst3mfr/leonida-voices/issues/3).

## [1.3.0] — 2026-12-15

### Added

- Configure Xbox and PlayStation controls in F3. D-pad down opens the menu. Hold right to talk.
  Navigate with the D-pad or left stick. Thanks to AmirBasy for [#2](https://github.com/ssyst3mfr/leonida-voices/issues/2).
- Optional native subtitles and facial animation driven by the generated voice on game build 1.0.2.1.
  Thanks to heavy-chassis for the [engine notes](https://github.com/ssyst3mfr/leonida-voices/issues/1)
  and to SixNG for the animation decoder. The local pose cache stays on the player's PC.
- Optional 60-second XApu diagnostics. Voice playback still uses XAudio2 and X3DAudio.

### Changed

- NPCs usually answer in one short sentence and can develop a story on request. Conversation gestures
  vary across nearby NPCs and resume after paired actions.
- Choosing Groq with a configured key activates local voices. The service waits for voice warm-up
  and tries the other configured provider sooner after a failed request.

### Fixed

- A damaged response could show an unreadable-reply warning even while the NPC spoke. Keep a complete
  spoken line, discard incomplete actions and retry unusable responses before speech starts.
- Lip sync no longer starts a second audible game line. The animation follows voice intensity.
- Controller input no longer arrives twice through keyboard events.

### Updating

Close the game and local voice service, then replace the files in the mods folder. For a separate local
service folder, update server.py and fastloop.py there too. Keep existing settings, memories and voices.

## [1.2.0] — 2026-12-14

Built with what [SixNG](https://github.com/holdmysocks/SixNG) reads from the game files (animation names, relationship
groups, native calls in the game's own scripts).

### Changed

- **NPCs talk with their hands**: while speaking they play the game's own conversation gestures (390 clips), picked by
  mood, instead of switching between unrelated scenarios (squats, gym machines, browsing shelves...) at every line.
- **Gestures fixed**: nod and shake head no longer use sitting animations, laugh and shrug are real body gestures
  (they were face-only), wave is a real greeting, hug is the game's warm embrace (it was a selfie pose).
- **Dances**: hip-hop, sexy, awkward and slow dances added; the style the player names (twerk, salsa, techno, rock,
  hip-hop, robot...) is the one played, even when the AI picks a generic dance.
- **Police**: called officers ignore stray events (no more shooting at everyone), arrest an unarmed suspect instead of
  shooting, and only fight an armed one; they patrol once the suspect is down.
- **New black and white look**: subtitles are a centred dark card with the speaker's name in spaced capitals and
  shadowed text, fading in and out. Notifications (money, weapons, police...) are cards stacked at the top right that
  slide in and show the time left. The "talking to" and "thinking" banners and the menu use the same black and white theme.
- **Arrests**: "arrest him" now really arrests a person: the officer (or guard) runs over, the suspect raises their
  hands, then gets handcuffed. The game's arrest task only works on the player (its own scripts only use it that way).
- **Long actions no longer hold up the others**: the police visit, arrests, outfit changes and a few timed actions run
  on their own, so money, weapons and other orders given meanwhile happen right away.
- **Faster actions with Groq**: the action starts as soon as the reply arrives, while the voice is still being made.
- **Relationship groups**: GTA VI's own groups (COP, CIV, GEN_POP, CITY_URBAN, tourists, homeless, the REL_GANG_*
  gangs, guards, bouncers...) are recognised, so the AI knows who is a gang member, a tourist or security, and
  "join the gang" only works with real gangs.

## [1.1.3] — 2026-12-14

### Fixed

- **Calling the police twice**: a second NPC could not call while the first patrol was still on the scene. A new call
  works as soon as the previous patrol has arrived.
- **"Shoot everyone"**: the NPC no longer locks onto people 40+ m away that the game won't let them fight; they search
  within 30 m and drop a target they can't engage after two tries.
- **"Plant a bomb on a car"** now blows the car up instead of sabotaging the engine.
- **Photos**: when the game refuses the camera animation, three phone/camera fallbacks are tried.
- Made-up action names `look_at`, `look`, `stare_at`, `bomb_car`, `plant_bomb`, `bring_car` now map to real actions.

## [1.1.2] — 2026-12-14

### Changed

- **Calling the police** no longer gives *you* a wanted level. A patrol of two officers really comes to the scene (in a
  police car if one was seen around, otherwise on foot) and deals with the person reported, or patrols the area, then
  leaves.

### Fixed

- **"Shoot everyone"**: once their target was down (dying on the ground, not yet counted as dead by the game) the NPC
  kept aiming at the body. They now move on to the next person, and go looking for someone when nobody is in range.
- **Cops, soldiers and guards told to fight** aimed at their own colleagues and stood still: the game won't let them
  fight their own group. They now skip them, and prefer people they can see.
- A target the NPC can't fight for 12 seconds is skipped.
- **Change outfit**, **contacts** and **backup** NPCs could appear invisible: the game creates them hidden. They are now
  made visible.

## [1.1.1] — 2026-12-14

### Fixed

- **An NPC agreed to fight someone but did nothing.** The pose they took while talking (a game scenario) kept the fight
  order from starting. It is now stopped before the fight, and a fist fight is no longer given up while they are still
  closing in.
- **"Go on, hit him"** without saying who again: the NPC now goes for the last person you pointed out, instead of doing
  nothing.
- After you paid an NPC for something, they kept saying "you already paid" and could do unrelated things. Once the paid
  job is started, it is no longer brought up.

### Docs

- The menu is in **English** by default: **F3 → NPC language** switches the menu and the NPCs to French (and back).
- Troubleshooting: why the local voices can take a few minutes to load on the first start.

## [1.1.0] — 2026-12-14

The big "living NPCs" update: NPCs now move their lips, remember you, know what is going on around them, and can do
**177 actions** (up from about 100). Many ideas and methods come from [ViceNET](https://github.com/trevaun23/ViceNET)
(MIT) — thank you to its authors.

> This update was written and checked outside the game (build, real AI replies for every new action). It has not been
> played in game yet: if an action misbehaves, open an issue with the lines of `LeonidaVoices.log` around that moment.

### New

- **Type instead of talking.** Press **T**: a text box opens, **← →** picks who you talk to, **Enter** sends. The key can
  be changed in **F3 → Type-to-talk key**.
- **Lips move.** While the AI voice plays, the NPC says one of their own game lines at volume 0, so the game animates the
  mouth and face. A facial animation is used when the game refuses.
- **Quiet around you.** Passers-by stop their own chatter while you talk (never story characters). Option in **F3**.
- **Memories and a bio.** On your first words an NPC makes up who they are (age, job, a line of story) and keeps it. They
  write down what matters (your name, a promise, a deal, an insult).
- **Contacts.** NPCs who like you can give you their number. **F3 → Contacts**: pick one and they come to you, with the
  same model, voice, memories and relationship — even after you restart the game.
- **Aware of the world.** Weather (and whether it is really raining), indoors or not, your health, who around is armed and
  what people are doing, and recent events nearby: gunshots, deaths, explosions, crashes, cops.
- **Spontaneous reactions.** Someone you talked to reacts on their own when something happens; companions bring things up
  by themselves. Option in **F3**.
- **Face-to-face animations** with you or someone nearby: hug, side hug, kiss, handshake, slap, headbutt, chest bump,
  stare-down, flip off. **Gestures**: wave, laugh, shrug, nod, thumbs up, heart hands, "call me", calm down…
- **Fist fights** stop when one of them is down to half health, and both remember who won.
- **Debts.** Lend you money, borrow from you, get paid back, put it on your tab, demand payment by a deadline (miss it
  and they come for you), forgive the debt, shake you down.
- **Relationships.** Casual fling, dating, engagement, marriage, open relationship, break-up, divorce, confessing,
  exposing or forgiving an affair, nicknames for you.
- **Their own car.** They go get the car you saw them drive (brought to the road if it is far), follow you in it, give
  someone a ride, leave in it, switch seats, step out for a few minutes, change destination on the way.
- **Errands and group.** Pass a message to someone, hand an item or money to someone, use what is nearby (vending
  machine, bench…), group formation (line, file, V, circle), pace, combat style, send backup home, let you join their gang.
- **Drinks.** NPCs get tipsy, drunk or wasted as they drink — it shows in how they talk and sound — and sober up over time.
- **Change outfit**, take off a hat or glasses.
- **Better hearing.** The names of the people around are given to Whisper as a hint, so it writes them right.

### Changed

- The AI reply can carry a memory note and a bio; replies can be a little longer (no more cut-off replies).
- Several actions in one reply are cleaned up: duplicates are dropped, and an item given to someone else is not also
  given to you.
- A crash guard around game calls: a refused call is logged and skipped instead of closing the game.
- New black and white images on the GitHub page.

### Fixed

- A hug or a handshake could be cut short when the NPC was also asked to follow you.

### Known limits

- "Put on" a hat or glasses is only remembered (the game gives no simple way to put one back).
- Joining a gang works with real gang NPCs only, and lasts for the session.
- A changed outfit is picked by the game.
- Drunk NPCs talk drunk but do not walk drunk.

## [1.0.0] — 2026-12-14

First release: talk to any NPC with your microphone (English or French), voices with accents (local Qwen3-TTS, Gemini
or Windows), Gemini and Groq with free keys, about 100 actions and 60 animations, trust, fear and short memory, the F3
menu, one-command install.

[1.1.3]: https://github.com/ssyst3mfr/leonida-voices/releases/tag/v1.1.3
[1.1.2]: https://github.com/ssyst3mfr/leonida-voices/releases/tag/v1.1.2
[1.1.1]: https://github.com/ssyst3mfr/leonida-voices/releases/tag/v1.1.1
[1.1.0]: https://github.com/ssyst3mfr/leonida-voices/releases/tag/v1.1.0
[1.0.0]: https://github.com/ssyst3mfr/leonida-voices/releases/tag/v1.0.0
[1.3.1]: https://github.com/ssyst3mfr/leonida-voices/releases/tag/v1.3.1
[1.3.0]: https://github.com/ssyst3mfr/leonida-voices/releases/tag/v1.3.0
