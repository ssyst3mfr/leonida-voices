// Reconnaissance de "accelere" / "ralentis" (src/pace.h).
#include <windows.h>
#include <cstdio>
#include "../src/pace.h"
struct T { const char* s; int want; bool sped; };
int main() {
    const T t[] = {{"Accélère.", 1}, {"Accélère encore !", 1, true}, {"Tu peux accélérer s'il te plaît ?", 1}, {"Va plus vite", 1}, {"Encore plus vite !", 1, true}, {"Encore !", 1, true}, {"Encore !", 0},
        {"Fonce !", 1}, {"Allez, fonce", 1}, {"T'es complètement défoncé", 0}, {"Appuie sur le champignon", 1}, {"Dépêche-toi", 1}, {"Ralentis.", -1}, {"Tu peux ralentir un peu ?", -1}, {"Va moins vite", -1},
        {"Tu roules trop vite", -1}, {"Pas si vite !", -1}, {"N’accélère pas", -1}, {"Roule normalement", -1}, {"Ne ralentis pas", 0}, {"Mets la musique moins fort, doucement", 0}, {"Emmène-moi à Belleville", 0},
        {"Tu fais quoi dans la vie ?", 0}, {"Tu viens encore souvent ici ?", 0, true}, {"Speed up!", 1}, {"Go faster", 1}, {"Even faster!", 1, true}, {"More!", 1, true}, {"Step on it", 1}, {"Slow down", -1}, {"You're going too fast", -1},
        {"Don't speed up", -1}, {"Don't slow down", 0}, {"What's your name?", 0}, {"Hızlan", 1}, {"Daha hızlı", 1}, {"Yavaşla", -1}, {"Çok hızlı gidiyorsun", -1}, {"Acelera!", 1}, {"Mais rápido", 1}, {"Vai mais devagar", -1},
        {"Desacelera", -1}, {"Tá muito rápido", -1}, {"Быстрее!", 1}, {"Гони!", 1}, {"Прогони его", 0}, {"Не гони", -1}, {"Помедленнее", -1}, {"Ещё!", 1, true}, {"Не так быстро", -1}, {"", 0},
        {"أسرع!", 1}, {"امشِ بسرعة", 1}, {"زيد السرعة شوي", 1}, {"دوس بنزين يا زلمة", 1}, {"أبطئ قليلًا", -1}, {"خفّف السرعة", -1}, {"لا تسرع", -1}, {"على مهلك", -1}, {"مش بسرعة كذا", -1},
        {"لا تبطئ", 0}, {"الضابطين هناك", 0}, {"خفف صوت الموسيقى", 0}, {"أكثر", 1, true}, {"كمان!", 1, true}, {"أكثر", 0}, {"خذني إلى الشاطئ", 0}};
    int bad = 0;
    for (const T& x : t) if (const int g = lv::paceAsked(x.s, x.sped); g != x.want) ++bad, printf("RATE \"%s\" : %d au lieu de %d\n", x.s, g, x.want);
    printf("%d phrases, %d ratee(s)\n", int(sizeof t / sizeof *t), bad);
    return bad;
}
