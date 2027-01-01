// "Accelere", "encore plus vite", "ralentis" : ce que le joueur, passager, demande a celui qui conduit.
#pragma once
#include <initializer_list>
#include <string>

#include "util.h"

namespace lv {

constexpr int kPaceMax = 3;
// Vitesse visee en m/s : normale (58 km/h), puis trois paliers (86, 119, 162 km/h).
constexpr float kPace[kPaceMax + 1] = {16.f, 24.f, 33.f, 45.f};

// 1 : plus vite, -1 : vitesse normale, 0 : il ne parle pas de vitesse. `sped` : il a deja demande d'accelerer ("encore !" suffit).
inline int paceAsked(const std::string& heard, bool sped) {
    std::string s = lowerStr(heard);
    for (size_t i; (i = s.find("\xE2\x80\x99")) != std::string::npos;) s.replace(i, 3, "'");  // apostrophe courbe
    for (size_t i = 0; (i = s.find("É", i)) != std::string::npos;) s.replace(i, 2, "é");
    for (size_t i = 0; (i = s.find("Ç", i)) != std::string::npos;) s.replace(i, 2, "ç");
    auto has = [&](std::initializer_list<const char*> ws) {
        for (const char* w : ws)
            if (s.find(w) != std::string::npos) return true;
        return false;
    };
    // une autre chose peut aller moins fort : la radio, sa voix
    if (has({"musique", "radio", "music", "müzik", "radyo", "música", "rádio", "музык", "радио", "موسيق", "راديو", "اغني", "الصوت"})) return 0;
    if (has({"ne ralenti", "ralentis pas", "ralentit pas", "don't slow", "do not slow", "yavaşlama", "não desaceler", "не тормоз", "не сбав", "не замедл", "لا تبط", "ما تبط", "لا تخفف", "ما تخفف"})) return 0;
    if (has({"ralenti", "moins vite", "trop vite", "pas si vite", "pas aussi vite", "pas plus vite", "roule pas vite", "plus lentement", "doucement", "lève le pied",
             "leve le pied", "vitesse normal", "allure normal", "roule normal", "conduis normal", "accélère pas", "accelere pas", "accélérer pas", "calme-toi sur la vitesse",
             "slow down", "slower", "slow it down", "too fast", "not so fast", "so fast", "normal speed", "drive normal", "ease off", "don't speed up", "stop speeding",
             "yavaş", "çok hızlı", "bu kadar hızlı", "normal hız", "hızlanma", "normal sür",
             "devagar", "desaceler", "reduz a veloc", "reduza a veloc", "diminui a veloc", "diminua a veloc", "vai com calma", "rápido demais", "muito rápido", "velocidade normal",
             "mais lento", "não aceler", "dirige normal",
             "медлен", "помедл", "замедл", "сбавь", "сбрось скорост", "тормози", "не так быстро", "слишком быстро", "не гони", "обычной скорост", "нормальной скорост", "не спеши",
             "ببطء", "بطيء", "تبطئ", "خفف", "علي مهل", "شوي شوي", "بشويش", "بالراحه", "هدي السرع", "هدئ السرع", "سريع جدا", "لا تسرع", "ما تسرع", "لا تستعجل", "ما تستعجل",
             "ليس بسرعه", "بهذه السرعه", "سرعه عاديه", "السرعه العاديه", "سرعه طبيعي", "السرعه الطبيعي"}))
        return -1;
    for (const char* w : {"ابطئ", "ابطي", "ابطء", "مش بسرعه", "مو بسرعه"})  // pas "ضابطين" (policiers), ni "امش بسرعه"
        if (s.find(w) == 0 || s.find(std::string(" ") + w) != std::string::npos) return -1;
    if (has({"accélèr", "accélér", "acceler", "accelèr", "plus vite", "plus rapide", "roule vite", "roulez vite", "va vite", "à fond la caisse", "roule à fond", "va à fond",
             "sur le champignon", "mets les gaz", "met les gaz", "mets la gomme", "dépêche", "depeche", "grouille", "magne-toi", "magne toi",
             "speed up", "speed it up", "faster", "quicker", "go fast", "drive fast", "step on it", "floor it", "hurry", "hit the gas", "punch it", "gun it", "pedal to the metal",
             "hızlan", "daha hızlı", "hızlı sür", "gaza bas", "gazla", "acele et",
             "aceler", "mais rápido", "mais rapido", "pisa fundo", "pisa no acelerador", "mete o pé", "depressa", "anda logo",
             "быстрее", "быстрей", "побыстр", "ускор", "скорее", "поднажми", "прибавь", "поддай", "жми на газ", "дави на газ", "давай газу",
             "اسرع", "بسرعه", "زيد السرع", "زد السرع", "زود السرع", "سرع شوي", "استعجل", "دوس بنزين", "دوس علي البنزين", "ادعس", "اضغط علي البنزين", "اقصي سرعه"}))
        return 1;
    for (const char* w : {"fonce", "гони"})  // pas "defonce", "enfonce", "прогони"
        if (s.find(w) == 0 || s.find(std::string(" ") + w) != std::string::npos) return 1;
    if (sped) {
        while (!s.empty() && (strchr(" .!?,", s.back()))) s.pop_back();
        while (!s.empty() && s.front() == ' ') s.erase(0, 1);
        for (const char* w : {"encore", "encore un peu", "encore plus", "encore une fois", "encore encore", "encore, encore", "allez encore", "allez, encore", "plus encore",
                              "again", "more", "a bit more", "even more", "one more time", "daha", "biraz daha", "bir daha", "mais", "mais um pouco", "mais uma vez", "de novo",
                              "ещё", "еще", "ещё раз", "еще раз", "ещё немного", "еще немного",
                              "اكثر", "اكتر", "كمان", "كمان شوي", "مره اخري", "مره ثانيه", "زياده"})
            if (s == w) return 1;
    }
    return 0;
}

}  // namespace lv
