# Turkish translation notes

Every in-game string that has a French version also has a Turkish one. English and French texts are unchanged.
Turkish is casual ("sen"), like the French ("tu"). Strings are UTF-8 and written as `\x` escapes in the source, like the French ones.

- The overlay (ViceHook) draws text with DirectWrite / GDI and Windows fonts (Segoe UI, Bahnschrift, Impact), which have the
  Turkish letters ç ğ ı İ ö ş ü. Menu, notifications and the mod's own subtitles use full Turkish.
- The game's own subtitle renderer (`subtitles_style=game`) is not known to have ğ ı İ ş, so in Turkish those four
  letters (and capitals) are sent to it as g i I s. ç ö ü are kept.
- Turkish word order differs from English, so a few messages put the name first or in brackets
  ("%s veriyor: %s (alan: %s)") rather than adding case endings to a name.

| English | Turkish | File |
|---|---|---|
| %s arrested the suspect | %s şüpheliyi tutukladı | actions.inc |
| %s gives you $%d (wallet: $%lld) | %s sana %d $ veriyor (cüzdan: %lld $) | actions.inc |
| %s wants to give you $%d: %s | %s sana %d $ vermek istiyor: %s | actions.inc |
| You give $%d to %s | %d $ veriyorsun (%s) | actions.inc |
| Couldn't pay $%d: %s | %d $ ödeyemedin: %s | actions.inc |
| not enough cash | yeterli paran yok | actions.inc |
| %s robbed you: -$%lld | %s seni soydu: -%lld $ | actions.inc |
| %s couldn't take anything | %s hiçbir şey alamadı | actions.inc |
| %s gives you: %s | %s sana veriyor: %s | actions.inc |
| %s couldn't hand you the weapon | %s silahını sana veremedi | actions.inc |
| You're not holding a weapon | Elinde silah yok | actions.inc |
| You give %s: %s | %s alıyor: %s | actions.inc |
| %s couldn't take the weapon | %s silahı alamadı | actions.inc |
| Hold your weapon to get ammo | Mermi almak için silahını eline al | actions.inc |
| %s gives you ammo | %s sana mermi veriyor | actions.inc |
| %s won the fight | %s kavgayı kazandı | actions.inc |
| %s lost the fight | %s kavgayı kaybetti | actions.inc |
| %s called %d friends | %s yardıma %d kankasını çağırdı | actions.inc |
| Their friends didn't show up | Kankaları gelmedi | actions.inc |
| Set a waypoint or name a district | GPS noktası koy ya da bir semt söyle | actions.inc |
| No car of yours around | Yakında senin araban yok | actions.inc |
| No free seat in your car | Arabanda boş yer yok | actions.inc |
| No car around | Etrafta araba yok | actions.inc |
| No car to steal around | Etrafta çalınacak araba yok | actions.inc |
| No car to come and get you | Seni almaya gelecek araba yok | actions.inc |
| They need a car: yours or theirs | Araba lazım: ya seninki ya onunki | actions.inc |
| They aren't driving | Arabayı o sürmüyor | actions.inc |
| No car | Araba yok | actions.inc |
| Car locked | Araba kilitlendi | actions.inc |
| Car unlocked | Arabanın kilidi açıldı | actions.inc |
| Wanted level cleared | Aranma seviyesi silindi | actions.inc |
| %s is here with a car | %s arabayla geldi | actions.inc |
| %s brought you a car | %s sana bir araba getirdi | actions.inc |
| %s is here, get in | %s geldi, bin | actions.inc |
| Let them drive: get out or move over | Direksiyonu ona bırak: in ya da yan koltuğa geç | actions.inc |
| Get in as a passenger | Yolcu koltuğuna bin | actions.inc |
| Set a waypoint (or name a district) | GPS noktası koy (ya da ona bir semt söyle) | actions.inc |
| We're here | Geldik | actions.inc |
| %s: this is it | %s: işte burası | actions.inc |
| %s is waiting for you | %s seni bekliyor | actions.inc |
| %s patched you up | %s yaralarını sardı | actions.inc |
| Get out of that car first | Önce o arabadan in | actions.inc |
| %s fixed the car | %s arabayı tamir etti | actions.inc |
| %s washed the car | %s arabayı yıkadı | actions.inc |
| %s opened the trunk | %s bagajı açtı | actions.inc |
| %s sabotaged the engine | %s motoru sabote etti | actions.inc |
| %s slashed the tires | %s lastikleri patlattı | actions.inc |
| Bomb planted: get away! | Bomba kuruldu: uzaklaş! | actions.inc |
| Bomb defused: you're in the car | Bomba devre dışı: sen arabadasın | actions.inc |
| Get away from the car! | Arabadan uzaklaş! | actions.inc |
| %s lost the target | %s hedefi kaybetti | actions.inc |
| Heads up, cops! Move! | Dikkat, polis! Kaç oradan! | actions.inc |
| Not in a car | Arabadayken olmaz | living.inc |
| %s gave you their number (F3 menu > Contacts) | %s sana numarasını verdi (F3 menüsü > Rehber) | living.inc |
| %s is coming | %s geliyor | living.inc |
| Calling %s... | %s aranıyor... | living.inc |
| %s doesn't pick up | %s açmıyor | living.inc |
| %s is on the way | %s yolda | living.inc |
| You're dating %s | %s ile çıkıyorsun | living.inc |
| You married %s | %s ile evlendin | living.inc |
| You and %s broke up | %s ile ayrıldınız | living.inc |
| Local service down: Groq can't hear you without it | Yerel servis çöktü: o olmadan Groq seni duyamaz | local.inc |
| not installed (service\install.ps1) | kurulu değil (service\install.ps1) | local_service.inc |
| error (see service.log) | hata (service.log dosyasına bak) | local_service.inc |
| needs an NVIDIA card | NVIDIA ekran kartı gerekli | local_service.inc |
| NVIDIA driver too old | NVIDIA sürücüsü çok eski | local_service.inc |
| Update your NVIDIA driver, then restart the game | NVIDIA sürücünü güncelle, sonra oyunu yeniden başlat | local_service.inc |
| This is the NVIDIA version of the mod: on this PC, install the AMD version (or set Voice engine to Gemini) | Bu, modun NVIDIA sürümü: bu bilgisayara AMD sürümünü kur (ya da Ses motorunu Gemini yap) | local_service.inc |
| Local (PC): the voices run on your processor, with any graphics card. Needed for Groq | Yerel (PC): sesler işlemcinde çalışır, her ekran kartıyla. Groq için gerekli. Türkçede Gemini sesleri kullanılır | voices.cpp |
| ready, %d voices%s | hazır, %d ses%s | local_service.inc |
|  (+ preparing) |  (+ hazırlanıyor) | local_service.inc |
| loading models... | modeller yükleniyor... | local_service.inc |
| starting... | başlatılıyor... | local_service.inc |
| The police are already on their way | Polis zaten yolda | more.inc |
| Calling the police... | Polis aranıyor... | more.inc |
| The police aren't coming | Polis gelmiyor | more.inc |
| The police are on their way | Polis geliyor | more.inc |
| The police | Polis | more.inc |
| The police have arrived | Polis geldi | more.inc |
| %s has no car around here | %s: buralarda arabası yok | more.inc |
| %s's car isn't around | %s: arabası burada değil | more.inc |
| %s passed your message to %s | %s mesajını iletti (alan: %s) | more.inc |
| Couldn't change outfit | Kıyafet değiştirilemedi | more.inc |
| %s changed outfit | %s kıyafetini değiştirdi | more.inc |
| %s gives %s to %s | %s veriyor: %s (alan: %s) | more.inc |
| %s is shaking you down: $%d within 3 min, or else | %s sana haraç kesiyor: 3 dakikada %d $, yoksa... | more.inc |
| %s puts $%d on your tab (you owe $%d) | %s hesabına %d $ yazdı (ona %d $ borçlusun) | more.inc |
| %s wants their $%d within %d min | %s %d $ istiyor, %d dakika içinde | more.inc |
| %s lets your debt go%s | %s borcunu sildi%s | more.inc |
|  in part |  (bir kısmını) | more.inc |
| %s now calls you "%s" | %s artık sana "%s" diyor | more.inc |
| %s gave you %s's number (F3 > Contacts) | %s sana bir numara verdi: %s (F3 > Rehber) | more.inc |
| Group formation: %s | Grup dizilişi: %s | more.inc |
| %s's backup heads home | %s: destek ekibi evine dönüyor | more.inc |
| You didn't pay %s in time | %s: zamanında ödemedin | more.inc |
| %s doesn't have the money | %s: parası yok | more.inc |
| %s proposed to you | %s sana evlenme teklif etti | more.inc |
| %s confessed to cheating | %s seni aldattığını itiraf etti | more.inc |
| %s forgives you | %s seni affetti | more.inc |
| %s has no car at hand | %s: elinin altında araba yok | more.inc |
| %s isn't in a gang | %s bir çeteye üye değil | more.inc |
| You're in %s's crew: their people leave you alone | Artık %s çetesindesin: adamları sana dokunmaz | more.inc |
| You and %s: no strings attached | %s ile takılıyorsunuz, ciddi bir şey yok | more.inc |
| You're engaged to %s | %s ile nişanlandın | more.inc |
| %s called off the engagement | %s nişanı attı | more.inc |
| You and %s are divorced | %s ile boşandınız | more.inc |
| Wait for the answer... | Cevabını bekle... | voices.cpp |
| Add your API key in the menu (%s) | Menüden API anahtarını ekle (%s) | voices.cpp |
| Groq needs the Local (PC) voices: pick them in the menu (%s) | Türkçede Groq çalışmıyor: menüden Gemini anahtarı ekle (%s) | voices.cpp |
| Nobody in front of you to talk to | Önünde konuşacak kimse yok | voices.cpp |
| Groq needs the local service. Using Gemini for this turn. | Türkçede Groq kullanılamıyor, bu turu Gemini cevaplıyor | voices.cpp |
| The local service isn't ready: Groq can't hear you without it | Yerel servis hazır değil: o olmadan Groq seni duyamaz | voices.cpp |
| They are gone | Gitti bile | voices.cpp |
| No button pressed: cancelled | Tuşa basılmadı: ayar iptal | voices.cpp |
| Three buttons at most | En fazla üç tuş | voices.cpp |
| Already used for something else | Bu zaten başka bir şeye atanmış | voices.cpp |
| Windows default | Windows varsayılanı | voices.cpp |
| (unplugged) | (takılı değil) | voices.cpp |
| none | yok | voices.cpp |
| Yes | Evet | voices.cpp |
| No | Hayır | voices.cpp |
| Test the mic (3 s then playback) | Mikrofonu dene (3 sn, sonra dinlet) | voices.cpp |
| Mod enabled | Mod açık | voices.cpp |
| AI priority | Yapay zeka önceliği | voices.cpp |
| Groq first, Gemini when Groq hits its limit (Local voices) | Önce Groq, sınırına gelince Gemini (Yerel sesler) | voices.cpp |
| Gemini first, Groq when Gemini hits its limit (Local voices) | Önce Gemini, sınırına gelince Groq (Yerel sesler) | voices.cpp |
| Who answers first; the other takes over when its limit is hit | İlk kim cevap verir; sınırına gelince diğeri devralır | voices.cpp |
| Model | Model | voices.cpp |
| Gemini key | Gemini anahtarı | voices.cpp |
| Gemini key cleared | Gemini anahtarı silindi | voices.cpp |
| Copy your Gemini key first (aistudio.google.com/apikey) | Önce Gemini anahtarını kopyala (aistudio.google.com/apikey) | voices.cpp |
| Key saved (encrypted with your Windows account) | Anahtar kaydedildi (Windows hesabınla şifreli) | voices.cpp |
| Copy your key (aistudio.google.com/apikey), then Enter to paste | Anahtarını kopyala (aistudio.google.com/apikey), yapıştırmak için Enter'a bas | voices.cpp |
| Groq key | Groq anahtarı | voices.cpp |
| Groq key cleared | Groq anahtarı silindi | voices.cpp |
| Copy your Groq key first (console.groq.com/keys) | Önce Groq anahtarını kopyala (console.groq.com/keys) | voices.cpp |
| Groq key saved (encrypted with your Windows account) | Groq anahtarı kaydedildi (Windows hesabınla şifreli) | voices.cpp |
| Copy your key (console.groq.com/keys), then Enter to paste | Anahtarını kopyala (console.groq.com/keys), yapıştırmak için Enter'a bas | voices.cpp |
| Microphone | Mikrofon | voices.cpp |
| Voice output | Ses çıkışı | voices.cpp |
| speak... | konuş... | voices.cpp |
| playing | çalıyor | voices.cpp |
| Voice engine | Ses motoru | voices.cpp |
| Local (PC): Whisper + Qwen on your NVIDIA card, needed for Groq | Yerel (PC): NVIDIA ekran kartında Whisper + Qwen, Groq için gerekli. Türkçede Gemini sesleri kullanılır | voices.cpp |
| checking... | kontrol ediliyor... | voices.cpp |
|    Local service |    Yerel servis | voices.cpp |
| Accent voices ready | Hazır aksan sesleri | voices.cpp |
| %zu (+%d being made) | %zu (+%d hazırlanıyor) | voices.cpp |
| Making the common voices in the background | Sık kullanılan sesler arka planda hazırlanıyor | voices.cpp |
| Listen to an accent | Bir aksan dinle | voices.cpp |
| Voice being made (once), try again in 20 s | Ses hazırlanıyor (bir kerelik), 20 sn sonra tekrar dene | voices.cpp |
| Hey, you! What do you want? I don't have all day. <sigh> | Hey, sen! Ne istiyorsun? Bütün günüm sana mı kaldı? <sigh> | voices.cpp |
| NPC language | NPC dili | voices.cpp |
| NPC compliance | NPC'lerin uysallığı | voices.cpp |
| Easy: they accept everything. Normal: convince them. Hard: almost never | Kolay: her şeyi kabul ederler. Normal: ikna etmen lazım. Zor: neredeyse hiç | voices.cpp |
| Subtitles | Altyazı | voices.cpp |
| Subtitle style | Altyazı stili | voices.cpp |
| Game | Oyun | voices.cpp |
| Game subtitles not found in this version: the mod's stay | Bu sürümde oyunun altyazıları yok: modunkiler kalıyor | voices.cpp |
| Game: the game's own subtitles, bottom centre (follows the game's settings) | Oyun: oyunun kendi altyazıları, altta ortada (oyunun ayarlarına göre) | voices.cpp |
| Lip sync (game engine) | Dudak senkronu (oyun motoru) | voices.cpp |
| Animate the mouth without starting game dialogue | Oyunun diyaloğunu başlatmadan ağzı oynatır | voices.cpp |
| Running | Çalışıyor | voices.cpp |
| Start | Başlat | voices.cpp |
| Voices in 3D space | Sesler 3B ortamda | voices.cpp |
| Voice volume | Ses seviyesi | voices.cpp |
| Mute game voices around | Etraftaki oyun seslerini sustur | voices.cpp |
| While you talk, passers-by go quiet (never story characters) | Sen konuşurken etraftakiler susar (hikâye karakterleri hariç) | voices.cpp |
| Spontaneous reactions | Kendiliğinden tepkiler | voices.cpp |
| They react to gunfire, deaths, crashes, cops; companions bring things up | Silah sesine, ölümlere, kazalara, polise tepki verirler; arkadaşların laf açar | voices.cpp |
| No contacts yet | Rehberde henüz kimse yok | voices.cpp |
| Ask an NPC who likes you for their number | Seni seven bir NPC'den numarasını iste | voices.cpp |
| Call | Ara | voices.cpp |
| %s removed from contacts | %s rehberden silindi | voices.cpp |
| Enter: they come to you. Delete: forget this contact | Enter: yanına gelir. Delete: bu kişiyi unut | voices.cpp |
| Forget conversations | Konuşmaları unut | voices.cpp |
| Usage (AI + voice) | Kullanım (yapay zeka + ses) | voices.cpp |
| press... | bas... | voices.cpp |
| Enter, then press the new key (Esc cancels) | Enter'a bas, sonra yeni tuşa bas (Esc iptal eder) | voices.cpp |
| A / Cross, then the button or combination (3 at most). X / Square: none | A / Çarpı, sonra tuş ya da kombinasyon (en fazla 3). X / Kare: yok | voices.cpp |
| Opens a box to type to the NPC: Enter sends, ←/→ picks someone else | NPC'ye yazman için bir kutu açar: Enter gönderir, ←/→ başka birini seçer | voices.cpp |
| DISABLED | KAPALI | voices.cpp |
| LOCAL READY | YEREL HAZIR | voices.cpp |
| Nobody around to type to | Etrafta yazacak kimse yok | voices.cpp |
| this man | bu adam | voices.cpp |
| this woman | bu kadın | voices.cpp |
| Type to  | Yaz:  | voices.cpp |
| Enter send   ·   Esc cancel   ·   ←/→ someone else | Enter gönder   ·   Esc iptal   ·   ←/→ başka biri | voices.cpp |
| No sound: check the chosen mic | Ses gelmiyor: seçili mikrofonu kontrol et | voices.cpp |
| Mic OK (level %d%%), playing back... | Mikrofon tamam (seviye %%%d), dinletiyorum... | voices.cpp |
| Talking to %s | %s ile konuşuyorsun | voices.cpp |
| %s is thinking | %s düşünüyor | voices.cpp |
| Thinking | Düşünüyor | voices.cpp |
| ARTIFICIAL INTELLIGENCE | YAPAY ZEKA | voices.cpp |
| AUDIO | SES | voices.cpp |
| NPC VOICES | NPC SESLERİ | voices.cpp |
| NPCS | NPC'LER | voices.cpp |
| DISPLAY & SOUND | GÖRÜNTÜ VE SES | voices.cpp |
| CONTACTS | REHBER | voices.cpp |
| DATA | VERİLER | voices.cpp |
| CONTROLS | TUŞLAR | voices.cpp |
| Menu (keyboard) | Menü (klavye) | voices.cpp |
| Push-to-talk, hold (keyboard) | Konuş, basılı tut (klavye) | voices.cpp |
| Type to the NPC (keyboard) | NPC'ye yaz (klavye) | voices.cpp |
| Menu (gamepad) | Menü (oyun kolu) | voices.cpp |
| Push-to-talk, hold (gamepad) | Konuş, basılı tut (oyun kolu) | voices.cpp |
| English / Français | Türkçe | voices.cpp (NPC language value) |
| Gemini (accents) | Gemini (aksanlı) | voices.cpp |
| Local (PC) | Yerel (PC) | voices.cpp |
| (Turkish + Local engine) | Yerel (PC) → Gemini | voices.cpp (voice engine value) |
| (new notice) | Yerel ses motoru Türkçe bilmiyor: Gemini sesleri kullanılıyor | voices.cpp |
| Easy / Normal / Hard | Kolay / Normal / Zor | voices.cpp |
| Open relationship with %s | %s ile artık açık ilişki | more.inc |
| Exclusive again with %s | %s ile yine sadece ikiniz | more.inc |
| The alarm went off! | Alarm çaldı! | acts_crime.inc |
| The power is back | Elektrik geri geldi | acts_crime.inc |
| Your businesses | İşlerin | acts_crime.inc |
| Nothing left on them | Üzerlerinde bir şey kalmamış | acts_crime.inc |
| Charge set: stay back! | Patlayıcı yerleşti: geri çekil! | acts_crime.inc |
| The prisoner is free | Tutuklu serbest | acts_crime.inc |
| %d officers leave for the false alarm | %d polis sahte ihbara gidiyor | acts_crime.inc |
| Dispatch is looking elsewhere | Merkez başka yere bakıyor | acts_crime.inc |
| They can't reach the safe | Kasaya ulaşamıyor | acts_crime.inc |
| Cracking the safe... | Kasa açılıyor... | acts_crime.inc |
| Nobody wanted to buy | Kimse almak istemedi | acts_crime.inc |
| This shop now pays you about $%d a day | Bu dükkan sana günde yaklaşık %d $ ödeyecek | acts_crime.inc |
| The bag is in the trunk | Çanta bagajda | acts_crime.inc |
| The scene is clean | Olay yeri temizlendi | acts_crime.inc |
| already emptied | zaten boşaltılmış | acts_crime.inc |
| The shopkeeper saw the theft! | Satıcı hırsızlığı gördü! | acts_crime.inc |
| No mask fits them | Hiçbir maske uymuyor | acts_crime.inc |
| Pistol $350, SMG $900, shotgun $1,200, rifle $2,200: say which one | Tabanca 350 $, hafif makineli 900 $, pompalı 1.200 $, tüfek 2.200 $: hangisi? | acts_crime.inc |
| the weapon | silah | acts_crime.inc |
| %s hands you: %s | %s sana uzatıyor: %s | acts_crime.inc |
| You can't carry that weapon | Bu silahı taşıyamazsın | acts_crime.inc |
| no shopkeeper here | burada satıcı yok | acts_crime.inc |
| no armored truck here | burada zırhlı araç yok | acts_crime.inc |
| %s calls in a false alarm... | %s sahte ihbar veriyor... | acts_crime.inc |
| %s jams the police radio for 30 seconds | %s polis telsizini 30 saniye karıştırıyor | acts_crime.inc |
| no electrical box here | burada elektrik kutusu yok | acts_crime.inc |
| Alarms are off here for 5 minutes | Buradaki alarmlar 5 dakika kapalı | acts_crime.inc |
| Power cut for 90 seconds | Elektrik 90 saniye kesik | acts_crime.inc |
| Footage erased, but a cop can still see you | Görüntüler silindi ama bir polis seni hâlâ görüyor | acts_crime.inc |
| The footage is gone | Görüntüler silindi | acts_crime.inc |
| no vehicle nearby | yakında araç yok | acts_crime.inc |
| Tracker removed: this car isn't reported anymore | Takip cihazı söküldü: bu araba artık aranmıyor | acts_crime.inc |
| no parked car nearby | yakında park etmiş araba yok | acts_crime.inc |
| The launderer | Aklayıcı | acts_crime.inc |
| %s launders it: clean money in a minute, minus 15%% | %s aklıyor: bir dakikaya temiz para, %%15 komisyon | acts_crime.inc |
| nothing left to sell for now | şimdilik satacak bir şey kalmadı | acts_crime.inc |
| someone already runs it for you | zaten biri senin için ilgileniyor | acts_crime.inc |
| %s runs the grow for you: about $%d a day | %s ekim alanını yönetiyor: günde yaklaşık %d $ | acts_crime.inc |
| this shop already pays you | bu dükkan sana zaten ödüyor | acts_crime.inc |
| cops too close | polisler çok yakın | acts_crime.inc |
| already stripped | zaten parçalanmış | acts_crime.inc |
| no wall in front | önünde duvar yok | acts_crime.inc |
| Your record is clear | Sicilin temiz | acts_crime.inc |
| Bail paid: they're free to go | Kefalet ödendi: serbest | acts_crime.inc |
| nobody around | etrafta kimse yok | acts_fight.inc |
| %s put them in the car: you can ask for a ransom | %s onu arabaya koydu: fidye isteyebilirsin | acts_fight.inc |
| Ransom | Fidye | acts_fight.inc |
| The family drops $%d at the marker: you have 10 minutes | Aile işarete %d $ bırakıyor: 10 dakikan var | acts_fight.inc |
| The family | Aile | acts_fight.inc |
| It's a trap! | Bu bir tuzak! | acts_fight.inc |
| Too late: the family called the police | Çok geç: aile polisi aradı | acts_fight.inc |
| The hitmen didn't come | Tetikçiler gelmedi | acts_fight.inc |
| The hitmen are on their way | Tetikçiler yolda | acts_fight.inc |
| The contract is done | İş tamam | acts_fight.inc |
| The target got away | Hedef kurtuldu | acts_fight.inc |
| Air strike on its way: stay away | Hava saldırısı yolda: uzak dur | acts_fight.inc |
| Truce with %s's people: they leave you alone for 3 days | %s ve adamlarıyla ateşkes: 3 gün seni rahat bırakacaklar | acts_fight.inc |
| Enemy | Düşman | acts_fight.inc |
| %s warns you: %d of them near you, %s | %s uyarıyor: yakınında %d kişi var, %s | acts_fight.inc |
| ahead of you | önünde | voices.cpp |
| behind you | arkanda | voices.cpp |
| on your left | solunda | voices.cpp |
| on your right | sağında | voices.cpp |
| The hideout is yours | Mekan artık senin | acts_fight.inc |
| The hideout | Mekan | acts_fight.inc |
| %s starts a riot | %s isyan başlatıyor | acts_fight.inc |
| no enemy around | etrafta düşman yok | acts_fight.inc |
| They back off | Vazgeçiyor | acts_fight.inc |
| you don't have that much money | o kadar paran yok | acts_fight.inc |
| Bare-knuckle fight with %s for $%d | %s ile %d $ için yumruk yumruğa | acts_fight.inc |
| %s calls the family... | %s aileyi arıyor... | acts_fight.inc |
| Safe | Kasa | acts_fight.inc |
| Jewels | Mücevher | acts_fight.inc |
| Stash | Zula | acts_fight.inc |
| Cash register | Yazar kasa | acts_fight.inc |
| no gang here | burada çete yok | acts_fight.inc |
| Your crew attacks the hideout: %d of them | Ekibin mekana saldırıyor: %d kişiler | acts_fight.inc |
| put a marker on the map, 25 to 300 m away | haritaya 25 ile 300 m arasında bir işaret koy | acts_fight.inc |
| %s marks your enemies on the map | %s düşmanlarını haritada işaretliyor | acts_fight.inc |
| %s joins them and will warn you before they come | %s aralarına sızıyor ve gelmeden önce seni uyaracak | acts_fight.inc |
| They're already on their way | Zaten yoldalar | acts_law.inc |
| a weapon | bir silah | acts_law.inc |
| $%d of robbery cash | %d $ soygun parası | acts_law.inc |
| drugs | uyuşturucu | acts_law.inc |
| You | Sen | acts_law.inc |
| This person | Bu kişi | acts_law.inc |
| wanted by the police | polis tarafından aranıyor | acts_law.inc |
| expired ID | kimliğin süresi dolmuş | acts_law.inc |
| papers in order | belgeler tamam | acts_law.inc |
| Breath test: %.2f g/L, %s | Alkol testi: %.2f g/L, %s | acts_law.inc |
| over the limit | sınırın üstünde | acts_law.inc |
| under the limit | sınırın altında | acts_law.inc |
| Search: nothing on them | Arama: üzerinde bir şey yok | acts_law.inc |
| Search: %s | Arama: %s | acts_law.inc |
| a hidden gun | gizlenmiş bir silah | acts_law.inc |
| drugs in the trunk | bagajda uyuşturucu | acts_law.inc |
| reported stolen | çalıntı ihbarı var | acts_law.inc |
| Vehicle search: %s | Araç araması: %s | acts_law.inc |
| nothing | bir şey yok | acts_law.inc |
| They got away | Kaçtı | acts_law.inc |
| No road to block here | Burada kapatılacak yol yok | acts_law.inc |
| The roadblock couldn't be set up | Barikat kurulamadı | acts_law.inc |
| Roadblock in place: spike strips across the road | Barikat kuruldu: yola çivili şerit serildi | acts_law.inc |
| Roadblock | Barikat | acts_law.inc |
| The street is closed | Sokak kapatıldı | acts_law.inc |
| No helicopter available | Helikopter yok | acts_law.inc |
| Police helicopter overhead | Polis helikopteri tepede | acts_law.inc |
| SWAT isn't coming | SWAT gelmiyor | acts_law.inc |
| SWAT is on its way | SWAT yolda | acts_law.inc |
| A patrol car is coming to pick them up | Bir devriye onu almaya geliyor | acts_law.inc |
| They're off to the station | Karakola götürülüyor | acts_law.inc |
| It's too late for them | Onun için artık çok geç | acts_law.inc |
| They're back on their feet | Yeniden ayağa kalktı | acts_law.inc |
| No ambulance available | Ambulans yok | acts_law.inc |
| An ambulance is on its way | Ambulans yolda | acts_law.inc |
| The medics treated the injured | Sağlık ekibi yaralıları tedavi etti | acts_law.inc |
| Nobody left to treat | Tedavi edilecek kimse kalmadı | acts_law.inc |
| The fire is out | Yangın söndü | acts_law.inc |
| The fire is already out | Yangın zaten sönmüş | acts_law.inc |
| No fire truck available | İtfaiye yok | acts_law.inc |
| The firefighters are on their way | İtfaiye yolda | acts_law.inc |
| No tow truck available | Çekici yok | acts_law.inc |
| A tow truck is on its way | Çekici yolda | acts_law.inc |
| The car is being towed away | Araba çekiliyor | acts_law.inc |
| nobody under arrest here | burada tutuklu kimse yok | acts_law.inc |
| no driver to stop here | burada durdurulacak sürücü yok | acts_law.inc |
| Just a warning this time | Bu seferlik sadece uyarı | acts_law.inc |
| $%d ticket for the driver | Sürücüye %d $ ceza | acts_law.inc |
| $%d ticket for them | Bu kişiye %d $ ceza | acts_law.inc |
| The testimony cleared you | Tanıklık seni akladı | acts_law.inc |
| The police don't believe the testimony | Polis tanıklığa inanmıyor | acts_law.inc |
| nobody is down | yerde kimse yok | acts_law.inc |
| Payday: $%d for your staff | Maaş günü: çalışanların için %d $ | acts_life.inc |
| You can't pay your staff: you owe them $%d | Çalışanlarına ödeyemiyorsun: onlara %d $ borçlusun | acts_life.inc |
| %s now works for you: $%d a day (in your contacts) | %s artık senin için çalışıyor: günde %d $ (rehberinde) | acts_life.inc |
| %s now gets $%d a day | %s artık günde %d $ alıyor | acts_life.inc |
| already at the top level | zaten en üst seviyede | acts_life.inc |
| %s is now level %d | %s artık %d. seviye | acts_life.inc |
| nothing earned yet | henüz kazanç yok | acts_life.inc |
| Drive %s to %s: $%d | %s yolcusunu götür (%s): %d $ | acts_life.inc |
| %s rates your driving %d/5 | %s sürüşüne %d/5 verdi | acts_life.inc |
| %s found no customer | %s müşteri bulamadı | acts_life.inc |
| You missed your meeting with %s | %s ile buluşmayı kaçırdın | acts_life.inc |
| %s's friend can't come | %s: arkadaşı gelemiyor | acts_life.inc |
| %s, a friend of %s, is on the way | %s geliyor (arkadaşı: %s) | acts_life.inc |
| %s and %s leave together | %s ve %s birlikte gidiyor | acts_life.inc |
| %d likes, %d comments | %d beğeni, %d yorum | acts_life.inc |
| no customer here | burada müşteri yok | acts_life.inc |
| %s will wait for you at %02d:00: %s (on your map) | %s seni saat %02d:00'da bekleyecek: %s (haritanda) | acts_life.inc |
| %s is on your map for 20 minutes | %s 20 dakika boyunca haritanda | acts_life.inc |
| unknown place | bilinmeyen yer | acts_life.inc |
| not enough people around | etrafta yeterince insan yok | acts_life.inc |
| %s couldn't get the same outfit | %s aynı kıyafeti giyemedi | acts_life.inc |
| %s lives here now | %s artık burada yaşıyor | acts_life.inc |
| Look who I ran into | Bakın kime rastladım | acts_life.inc |
| Trouble in %s: a witness speaks | %s karıştı: bir tanık konuştu | acts_life.inc |
| %s can't get there | %s oraya gidemiyor | acts_play.inc |
| You can't cover the $%d bet | %d $ bahse paran yetmiyor | acts_play.inc |
| You win $%d | %d $ kazandın | acts_play.inc |
| You lose $%d | %d $ kaybettin | acts_play.inc |
| Tie: you get your bet back | Berabere: bahsin iade | acts_play.inc |
| Deal again | Yeniden | acts_play.inc |
| Card | Kart | acts_play.inc |
| Stay | Dur | acts_play.inc |
| Leave | Kalk | acts_play.inc |
| %s waits for you at the card table | %s seni kart masasında bekliyor | acts_play.inc |
| no free seat | boş yer yok | acts_play.inc |
| no swimming pool here | burada havuz yok | acts_play.inc |
| no basketball hoop here | burada basket potası yok | acts_play.inc |
| you're already playing | zaten oynuyorsun | acts_play.inc |
| no card table here | burada kart masası yok | acts_play.inc |
| Tell %s where to go (a district, or your map waypoint) | %s: nereye gideceğini söyle (bir semt ya da GPS noktan) | acts_ride.inc |
| %s couldn't get to the controls | %s kumandaya geçemedi | acts_ride.inc |
| %s finds no room to land there | %s orada inecek yer bulamıyor | acts_ride.inc |
| This is as close as the boat gets | Tekne daha fazla yaklaşamıyor | acts_ride.inc |
| No parachute here | Burada paraşüt yok | acts_ride.inc |
| Parachute on: jump when you want, %s follows you | Paraşüt sırtında: istediğinde atla, %s peşinden gelir | acts_ride.inc |
| Nobody can sit in the back of this pickup | Bu pikabın kasasına kimse oturamıyor | acts_ride.inc |
| %s couldn't bring your car | %s arabanı getiremedi | acts_ride.inc |
| %s brought your car | %s arabanı getirdi | acts_ride.inc |
| The riding pose couldn't be loaded | Binici pozu yüklenemedi | acts_ride.inc |
| %s buys your car for $%d: get out and it's a deal | %s arabanı %d $'a alıyor: in, anlaşma tamam | acts_ride.inc |
| no helicopter here | burada helikopter yok | acts_ride.inc |
| no boat here | burada tekne yok | acts_ride.inc |
| you're already in it | zaten içindesin | acts_ride.inc |
| someone else is driving it | onu başkası kullanıyor | acts_ride.inc |
| the pilot can't shoot while flying | pilot uçarken ateş edemez | acts_ride.inc |
| unknown color | bilinmeyen renk | acts_ride.inc |
| Engine tuned: more power and top speed | Motor güçlendirildi: daha fazla güç ve hız | acts_ride.inc |
| Brakes tuned: it stops shorter | Frenler güçlendirildi: daha kısa mesafede durur | acts_ride.inc |
| Bulletproof tires fitted | Kurşun geçirmez lastik takıldı | acts_ride.inc |
| the car isn't next to a pump | araba pompanın yanında değil | acts_ride.inc |
| Full tank | Depo dolu | acts_ride.inc |
| no vehicle next to the trailer to tow it | römorkun yanında onu çekecek araç yok | acts_ride.inc |
| Trailer hitched | Römork bağlandı | acts_ride.inc |
| This vehicle can't tow that trailer | Bu araç o römorku çekemez | acts_ride.inc |
| not with people after you | peşinde birileri varken olmaz | acts_ride.inc |
| you're too far apart | birbirinizden çok uzaksınız | acts_ride.inc |
| %s pays for the room | %s odayı ödüyor | acts_ride.inc |
| your car isn't here | araban burada değil | acts_ride.inc |
| not from inside a vehicle | araç içinden olmaz | possible.inc |
| you have to be on foot | yaya olmalısın | possible.inc |
| only outdoors | sadece dışarıda | possible.inc |
| only a police officer can | bunu sadece polis yapabilir | possible.inc |
| a police officer won't do that | polis bunu yapmaz | possible.inc |
| not in a gang | bir çetede değil | possible.inc |
| not an arms dealer | silah satıcısı değil | possible.inc |
| not their thing | ona göre değil | possible.inc |
| no weapon | silahı yok | possible.inc |
| doesn't work for you | senin için çalışmıyor | possible.inc |
| they have their own story | bu karakterin kendi hikayesi var | possible.inc |
| already has a job | zaten bir işi var | possible.inc |
| no mask to put on | takacak maske yok | possible.inc |
| clothes can't be changed right now | şu an kıyafet değiştirilemiyor | possible.inc |
| this ViceHook version can't switch the lights off | bu ViceHook sürümü ışıkları kapatamıyor | possible.inc |
| you have no dirty money | kara paran yok | possible.inc |
| no bag to carry | taşıyacak çanta yok | possible.inc |
| no police around | etrafta polis yok | possible.inc |
| nobody is held captive | tutulan kimse yok | possible.inc |
| nobody is hurt | yaralı kimse yok | possible.inc |
| no body around | burada ceset yok | possible.inc |
| no pickup here | burada pikap yok | possible.inc |
| no trailer here | burada römork yok | possible.inc |
| no horse here | burada at yok | possible.inc |
| you have no car | araban yok | possible.inc |
| not at the wheel | direksiyonda değil | possible.inc |
| not in a car | arabada değil | possible.inc |
| not at the wheel of a service vehicle | görev aracının direksiyonunda değil | possible.inc |
| you're not driving a car with a free seat | boş yeri olan bir araç kullanmıyorsun | possible.inc |
| not in a helicopter | helikopterde değil | possible.inc |
| not high enough in the air | yeterince yüksekte değil | possible.inc |
| no radio here | burada radyo yok | possible.inc |
| no road here | burada yol yok | possible.inc |
| no fire here | burada yangın yok | possible.inc |
| not inside a home | bir evin içinde değil | possible.inc |
| nothing has happened here | burada bir şey olmadı | possible.inc |
| no bed and no parked car to sleep in | uyuyacak yatak ya da park etmiş araba yok | possible.inc |
| no sun right now | şu an güneş yok | possible.inc |
| no pool or sunbeds here | burada havuz ya da şezlong yok | possible.inc |
| no alarm here | burada alarm yok | possible.inc |
| %s can't do that here: %s | %s bunu burada yapamaz: %s | possible.inc |
| no shop here | burada dükkan yok | possible.inc |
| not at a shop counter | bir dükkan tezgahında değil | possible.inc |
| no safe here | burada kasa yok | possible.inc |
| no security camera here | burada güvenlik kamerası yok | possible.inc |
| no ATM here | burada ATM yok | possible.inc |
| no gas pump here | burada benzin pompası yok | possible.inc |
| no plantation here | burada ekim alanı yok | possible.inc |
| no kitchen or grill here | burada mutfak ya da ızgara yok | possible.inc |
| no garden here | burada bahçe yok | possible.inc |
| no building site here | burada şantiye yok | possible.inc |
| no chair here | burada sandalye yok | possible.inc |
| no TV here | burada televizyon yok | possible.inc |
| no shelves here | burada raf yok | possible.inc |
| no shop window here | burada vitrin yok | possible.inc |
| no gym equipment here | burada spor aleti yok | possible.inc |
| No free seat in that car | Bu arabada boş yer yok | ride.inc |
| %s: get in next to %s | %s: %s yanına bin | ride.inc |
| %s hands you the wheel | %s direksiyonu sana bırakıyor | ride.inc |
| loose / line / column / wedge / circle | dağınık / yan yana / arka arkaya / V düzeni / çember | more.inc |
| (dating) (married) (ex) (lover) (engaged) | (sevgili) (evli) (eski) (kaçamak) (nişanlı) | voices.cpp |
| move / change / select / clear / close | gez / değiştir / seç / sil / kapat | voices.cpp (key bar) |
| Cross / Circle / Square / Triangle | Çarpı / Daire / Kare / Üçgen | pad_names.h |
| none (no button) | yok | pad_names.h |
