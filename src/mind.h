// Memoire et relations des PNJ : le fichier garde en memoire et ecrit en tache de fond, les souvenirs notes, tries et
// oublies, et ce qui a rapproche ou eloigne chacun du joueur.
// La recherche de souvenirs (empreinte de mots, poids, oubli) et le registre des relations sont adaptes en C++ de ViceNET
// 2.3.4 (companion/memory.go et companion/relprogress.go), Copyright (c) trevaun23 et contributeurs, licence MIT :
// third_party/LICENSE-ViceNET. Aucun appel au jeu ici : tools/mindtest.cpp essaie tout hors du jeu.
#pragma once
#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <vector>

#include "util.h"

namespace lv {
namespace mind {

// ---------------------------------------------------------------------------------------------------------------
// Le fichier LeonidaVoices-memoire.ini. Windows le relisait et le reecrivait en entier pour chaque valeur : 24 valeurs par
// reponse, 130 a 150 ms pendant lesquelles le jeu etait fige. Il est maintenant lu une fois, modifie en memoire, et ecrit
// d'un bloc par une tache de fond. Meme format : les versions d'avant le lisent encore.
// ---------------------------------------------------------------------------------------------------------------
class Store {
public:
    void load(const std::wstring& path) {
        std::lock_guard<std::mutex> l(m_);
        path_ = path, all_.clear(), dirty_ = 0;
        std::string raw;
        if (FILE* f = _wfsopen(path.c_str(), L"rb", _SH_DENYNO)) {
            char b[65536];
            for (size_t n; (n = fread(b, 1, sizeof b, f)) > 0;) raw.append(b, n);
            fclose(f);
        }
        if (raw.size() >= 2 && uint8_t(raw[0]) == 0xFF && uint8_t(raw[1]) == 0xFE)
            raw = narrow(std::wstring(reinterpret_cast<const wchar_t*>(raw.data() + 2), (raw.size() - 2) / 2));
        else if (std::any_of(raw.begin(), raw.end(), [](char c) { return uint8_t(c) >= 0x80; })) {  // ancien fichier : alphabet du PC
            std::wstring w(size_t(MultiByteToWideChar(CP_ACP, 0, raw.data(), int(raw.size()), nullptr, 0)), L'\0');
            MultiByteToWideChar(CP_ACP, 0, raw.data(), int(raw.size()), w.data(), int(w.size()));
            raw = narrow(w);
        }
        std::string sec;
        for (size_t at = 0; at < raw.size();) {
            size_t e = raw.find('\n', at);
            if (e == std::string::npos) e = raw.size();
            const std::string line = trim(raw.substr(at, e - at));
            at = e + 1;
            if (line.empty() || line[0] == ';') continue;
            if (line[0] == '[') {
                sec = line.substr(1, line.find(']') - 1);
                continue;
            }
            const size_t q = line.find('=');
            if (q == std::string::npos || sec.empty()) continue;
            std::string v = trim(line.substr(q + 1));
            if (v.size() >= 2 && (v[0] == '"' || v[0] == '\'') && v.back() == v[0]) v = v.substr(1, v.size() - 2);
            if (v.rfind("b64:", 0) == 0) {
                const std::vector<uint8_t> b = unbase64(v.substr(4));
                v.assign(b.begin(), b.end());
            }
            all_[sec].emplace(trim(line.substr(0, q)), v);  // une cle en double : la premiere compte, comme pour Windows
        }
    }
    std::string get(const std::string& sec, const std::string& key) {
        std::lock_guard<std::mutex> l(m_);
        const auto s = all_.find(sec);
        if (s == all_.end()) return {};
        const auto k = s->second.find(key);
        return k == s->second.end() ? std::string() : k->second;
    }
    void set(const std::string& sec, const std::string& key, const std::string& v) {
        std::lock_guard<std::mutex> l(m_);
        if (v.empty()) {
            const auto s = all_.find(sec);
            if (s != all_.end() && s->second.erase(key)) ++dirty_;
            return;
        }
        std::string& old = all_[sec][key];
        if (old != v) old = v, ++dirty_;
    }
    void erase(const std::string& sec) {
        std::lock_guard<std::mutex> l(m_);
        if (all_.erase(sec)) ++dirty_;
    }
    bool dirty() {
        std::lock_guard<std::mutex> l(m_);
        return dirty_ != 0;
    }
    // Tache de fond. Ecrit a cote puis remplace : une coupure de courant ne laisse jamais un fichier a moitie ecrit.
    bool flush() {
        std::string out;
        std::wstring path;
        unsigned seen;
        {
            std::lock_guard<std::mutex> l(m_);
            if (!dirty_) return true;
            seen = dirty_, path = path_;
            for (const auto& s : all_) {
                if (s.second.empty()) continue;
                out += "[" + s.first + "]\r\n";
                for (const auto& k : s.second) out += k.first + "=" + shown(k.second) + "\r\n";
            }
        }
        const std::wstring tmp = path + L".tmp";
        FILE* f = _wfsopen(tmp.c_str(), L"wb", _SH_DENYWR);
        if (!f) return false;
        const bool wrote = fwrite(out.data(), 1, out.size(), f) == out.size();
        if (fclose(f) != 0 || !wrote) return false;
        if (!MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return false;
        std::lock_guard<std::mutex> l(m_);
        dirty_ -= seen;  // ce qui a change pendant l'ecriture partira au prochain tour
        return true;
    }

private:
    static std::string trim(const std::string& s) {
        const size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n");
        return a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
    }
    static std::string shown(const std::string& v) {
        const bool odd = v.front() == ' ' || v.back() == ' ' || v.front() == '"' || v.front() == '\'' ||
                         std::any_of(v.begin(), v.end(), [](char c) { return uint8_t(c) >= 0x80 || uint8_t(c) < 0x20; });
        return odd ? "b64:" + base64(reinterpret_cast<const uint8_t*>(v.data()), v.size()) : v;
    }
    std::mutex m_;
    std::wstring path_;
    std::map<std::string, std::map<std::string, std::string>> all_;
    unsigned dirty_ = 0;
};

// ---------------------------------------------------------------------------------------------------------------
// Souvenirs
// ---------------------------------------------------------------------------------------------------------------
struct Memo {
    std::string text, place;
    int64_t at = 0, used = 0;  // heures reelles (secondes) : creation, derniere fois qu'il est revenu en tete
    float imp = 0.4f;          // 0 a 1
    std::vector<float> vec;    // empreinte de mots, calculee au besoin
    uint32_t ideas = 0;        // les idees dont il parle (un bit chacune), calculees en meme temps
};
constexpr size_t kDims = 384, kKeep = 90;

// Les memes idees dites en six langues : un souvenir ecrit en anglais est retrouve par une phrase francaise.
inline const char* conceptOf(const std::string& w) {
    static const struct { const char* id; std::initializer_list<const char*> stems; } k[] = {
        {"#money", {"money", "cash", "dollar", "argent", "fric", "thune", "pogn", "para", "dinheir", "grana", "деньг", "денег", "бабк", "فلوس", "نقود", "مصاري", "دولار", "دفع", "paid", "pay", "pai", "paye", "payé", "ödem"}},
        {"#debt", {"debt", "owe", "owes", "owed", "dette", "rembours", "borç", "borc", "dívid", "divid", "долг", "ديون", "مديون", "سلف", "قرض"}},
        {"#car", {"car", "cars", "truck", "voitur", "caiss", "bagnol", "arab", "carro", "машин", "тачк", "سيار", "عربيه", "شاحن", "drove", "drive", "condui", "roul"}},
        {"#gun", {"gun", "guns", "weapon", "pistol", "rifle", "arme", "armes", "flingu", "silah", "arma", "armas", "оруж", "пистол", "ствол", "سلاح", "اسلح", "مسدس", "بندقي", "رشاش"}},
        {"#cops", {"cop", "cops", "polic", "flic", "flics", "polis", "полиц", "копы", "arrest", "arrêt", "prison", "jail", "hapis", "cadeia", "тюрьм", "شرطه", "شرطي", "بوليس", "اعتقل", "سجن"}},
        {"#love", {"love", "lover", "dating", "kiss", "kissed", "marri", "marry", "engag", "amour", "aime", "embrass", "bisou", "mari", "marié", "coupl", "sevgil", "aşk", "öpt", "evlen", "amor", "beij", "namor", "casar", "любов", "любл", "поцел", "женат", "احب", "يحب", "تحب", "بحب", "حبيب", "عشق", "غرام", "بوسه", "تزوج", "زواج", "خطيب"}},
        {"#fight", {"fight", "fought", "beat", "punch", "bagarr", "frapp", "tapé", "tape", "kavga", "dövü", "brig", "bati", "драк", "удар", "избил", "ضرب", "شجار", "تشاجر", "خناق", "عراك"}},
        {"#kill", {"kill", "killed", "shot", "shoot", "dead", "tué", "tuer", "tue", "mort", "buté", "öldür", "mat", "matar", "morto", "убил", "убит", "мёртв", "قتل", "مات", "ميت", "اطلق"}},
        {"#job", {"job", "work", "works", "hired", "boss", "travail", "boulot", "taf", "embauch", "patron", "iş", "patron", "çalış", "trabalh", "empreg", "работ", "босс", "عمل", "يعمل", "شغل", "وظيف", "مدير"}},
        {"#meet", {"meet", "meeting", "met", "rendez", "rdv", "voir", "retrouv", "buluş", "encontr", "встреч", "встрет", "لقاء", "موعد", "قابل", "نلتق", "التق"}},
        {"#home", {"home", "house", "hous", "maison", "appart", "chez", "ev", "evde", "casa", "apartament", "дом", "дома", "квартир", "بيت", "منزل", "شقه"}},
        {"#family", {"mother", "mom", "father", "dad", "brother", "sister", "son", "daughter", "kid", "kids", "mère", "père", "frère", "sœur", "soeur", "fils", "fille", "enfant", "anne", "baba", "kardeş", "çocu", "mãe", "pai", "irmã", "irmão", "filh", "мам", "отец", "брат", "сестр", "сын", "дочь", "والد", "امي", "امه", "ابي", "ابوه", "ابوي", "اخي", "اخوه", "اخوي", "اخت", "ابن", "بنت", "طفل", "اطفال", "عائل", "عيال"}},
        {"#friend", {"friend", "buddy", "ami", "amie", "amis", "pote", "potes", "copain", "copine", "arkadaş", "dost", "amig", "друг", "друз", "подруг", "صديق", "صاحب", "اصدقا", "اصحاب", "رفيق"}},
        {"#gift", {"gift", "gave", "present", "cadeau", "donné", "offert", "hediye", "verdi", "presente", "deu", "подар", "هدي", "اهد", "اعط"}},
        {"#promise", {"promis", "swore", "jur", "juré", "söz", "promet", "обещ", "клял", "وعد", "حلف", "اقسم", "تعهد"}},
        {"#drink", {"drink", "drunk", "drank", "beer", "bar", "boire", "verre", "bière", "bourr", "bourré", "içki", "içt", "sarhoş", "beb", "cervej", "пить", "пиво", "пьян", "شرب", "مشروب", "سكران", "بيره", "خمر"}},
        {"#eat", {"food", "eat", "ate", "dinner", "lunch", "manger", "mang", "resto", "restau", "bouff", "yemek", "comer", "comid", "jantar", "еда", "есть", "ужин", "اكل", "طعام", "عشاء", "غداء", "مطعم"}},
        {"#robbery", {"rob", "robbed", "heist", "steal", "stole", "braqu", "vol", "volé", "voler", "soygun", "çal", "roub", "assalt", "ограб", "украл", "سرق", "سارق", "سطو", "نهب"}},
        {"#sorry", {"sorry", "apolog", "désol", "pardon", "excus", "özür", "affet", "desculp", "perdão", "прост", "извин", "اسف", "اعتذر", "سامح"}},
        {"#name", {"name", "called", "nom", "prénom", "appel", "adı", "ismi", "nome", "chama", "имя", "зовут", "اسم"}},
        {"#birthday", {"birthday", "anniv", "doğum", "aniversár", "aniversar", "рожден", "ميلاد"}},
        {"#hospital", {"hospital", "doctor", "hurt", "wound", "hôpital", "blessé", "soign", "médecin", "hastane", "doktor", "yaral", "ferid", "médic", "больниц", "врач", "ранен", "مستشف", "طبيب", "دكتور", "جرح", "مجروح", "اسعاف"}}};
    for (const auto& c : k)
        for (const char* s : c.stems) {
            const size_t n = strlen(s);
            if (n <= 3 ? w == s : w.compare(0, n, s) == 0) return c.id;
        }
    return nullptr;
}

inline bool stopWord(const std::string& w) {
    static const char* const k[] = {"the", "player", "you", "your", "and", "that", "with", "for", "was", "were", "are", "his", "her", "him", "them", "they", "this",
                                    "les", "des", "une", "est", "que", "qui", "pas", "pour", "dans", "avec", "toi", "moi", "tes", "mes", "sur", "joueur",
                                    "bir", "ben", "sen", "için", "que", "uma", "com", "para", "você", "não", "это", "что", "как", "для", "меня", "тебя", "لاعب", "هذا", "هذه", "الذي", "التي", "علي", "الي", "من", "في", "عن", "مع", "انا", "انت", "هو", "هي", "كان"};
    for (const char* s : k)
        if (w == s) return true;
    return false;
}

// "والسيارة", "بالسيارة", "السيارة" -> "سياره" : l'article et la petite preposition collee devant ne comptent pas.
inline std::string bareArabic(const std::string& w) {
    for (const char* p : {"وال", "بال", "فال", "كال", "لل", "ال"}) {
        const size_t n = strlen(p);
        if (w.compare(0, n, p) == 0 && w.size() >= n + 6) return w.substr(n);
    }
    if (w.size() >= 10 && w.compare(0, 4, "وا") == 0 && w.compare(0, 8, "والد") != 0) return w.substr(2);  // "واختي" : et ma soeur
    return w;
}

inline std::vector<std::string> wordsOf(const std::string& text) {
    std::vector<std::string> out;
    std::string cur;
    for (char c : lowerStr(text) + " ") {
        if (uint8_t(c) >= 0x80 || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) cur += c;
        else if (!cur.empty()) {
            cur = bareArabic(cur);
            if (letters(cur) > 1 && !stopWord(cur)) out.push_back(cur);
            cur.clear();
        }
    }
    return out;
}

inline uint32_t ideasOf(const std::string& text) {
    static std::vector<std::string> ids;
    static std::mutex m;
    uint32_t bits = 0;
    std::lock_guard<std::mutex> l(m);
    for (const std::string& w : wordsOf(text))
        if (const char* c = conceptOf(w)) {
            auto it = std::find(ids.begin(), ids.end(), c);
            if (it == ids.end()) ids.push_back(c), it = ids.end() - 1;
            bits |= 1u << (unsigned(it - ids.begin()) & 31u);
        }
    return bits;
}

// Empreinte d'un texte : mots, suites de deux mots, morceaux de trois lettres et idees, ranges dans 384 cases.
inline std::vector<float> embed(const std::string& text) {
    std::vector<float> v(kDims, 0.f);
    auto add = [&](const std::string& s, float w) {
        uint32_t h = 2166136261u;
        for (char c : s) h = (h ^ uint8_t(c)) * 16777619u;
        v[(h >> 1) % kDims] += (h & 1) ? w : -w;
    };
    const std::vector<std::string> ws = wordsOf(text);
    for (size_t i = 0; i < ws.size(); ++i) {
        add(ws[i], 1.f);
        if (i) add(ws[i - 1] + " " + ws[i], 0.5f);
        if (const char* c = conceptOf(ws[i])) add(c, 1.2f);
        const std::string p = "^" + ws[i] + "$";
        for (size_t k = 0; k + 3 <= p.size(); ++k) add("~" + p.substr(k, 3), 0.25f);
    }
    float n = 0.f;
    for (float x : v) n += x * x;
    if (n > 0.f)
        for (float& x : v) x /= std::sqrt(n);
    return v;
}
inline float cosine(const std::vector<float>& a, const std::vector<float>& b) {
    float s = 0.f;
    if (a.size() == b.size())
        for (size_t i = 0; i < a.size(); ++i) s += a[i] * b[i];
    return s;
}

// Ce qu'il en reste avec le temps : un detail s'efface en quelques jours, un moment fort dure des mois ; y repenser le ravive.
inline float strength(const Memo& m, int64_t t) {
    const float days = float(std::max<int64_t>(0, t - std::max(m.at, m.used))) / 86400.f;
    return m.imp * (0.4f + 0.6f * std::exp(-days / (14.f * (0.5f + m.imp))));
}

// Importance d'un souvenir quand personne ne la donne : d'apres ce dont il parle.
inline float guessImportance(const std::string& text) {
    float imp = 0.4f;
    static const struct { const char* id; float v; } k[] = {{"#kill", .85f}, {"#love", .75f}, {"#promise", .7f}, {"#robbery", .7f}, {"#debt", .65f}, {"#family", .65f},
                                                          {"#hospital", .65f}, {"#cops", .65f}, {"#fight", .6f}, {"#job", .6f}, {"#birthday", .7f}, {"#name", .6f}, {"#gift", .6f}, {"#meet", .5f}, {"#money", .5f}};
    for (const std::string& w : wordsOf(text)) {
        const char* c = conceptOf(w);
        for (const auto& x : k)
            if (c && !strcmp(c, x.id)) imp = std::max(imp, x.v);
        for (const char* s : {"hostage", "kidnap", "saved", "betray", "cheat", "never"})
            if (w.rfind(s, 0) == 0) imp = std::max(imp, 0.9f);
    }
    return imp;
}

// "7 the player..." : l'IA note l'importance de 1 a 9 devant le souvenir.
inline float takeImportance(std::string& text) {
    size_t i = 0;
    while (i < text.size() && (text[i] == ' ' || text[i] == '[' || text[i] == '(')) ++i;
    if (i < text.size() && text[i] >= '1' && text[i] <= '9' && (i + 1 >= text.size() || strchr(" ]):.-", text[i + 1]))) {
        const float imp = float(text[i] - '0') / 10.f + 0.05f;
        const size_t a = text.find_first_not_of(" ]):.-", i + 1);
        text = a == std::string::npos ? std::string() : text.substr(a);
        return imp;
    }
    return guessImportance(text);
}

inline void addMemo(std::vector<Memo>& all, std::string text, float imp, const std::string& place, int64_t t) {
    text = firstLetters(text, 160);
    if (text.empty()) return;
    std::vector<float> v = embed(text);
    for (Memo& m : all) {
        if (m.vec.empty()) m.vec = embed(m.text), m.ideas = ideasOf(m.text);
        if (m.text == text || cosine(m.vec, v) > 0.93f) {  // deja su : il le retient mieux, sans doublon
            m.text = text, m.vec = std::move(v), m.ideas = ideasOf(text), m.at = t, m.imp = std::min(0.95f, std::max(m.imp, imp) + 0.03f);
            return;
        }
    }
    all.push_back({text, place, t, 0, imp, std::move(v), ideasOf(text)});
    while (all.size() > kKeep)
        all.erase(std::min_element(all.begin(), all.end(), [t](const Memo& a, const Memo& b) { return strength(a, t) < strength(b, t); }));
}

// Les souvenirs utiles maintenant, le plus utile d'abord. about : ce dont on parle ; who : prenoms des gens autour.
inline std::vector<const Memo*> recall(std::vector<Memo>& all, const std::string& about, const std::string& place, const std::vector<std::string>& who, size_t most, int64_t t) {
    const std::vector<float> q = embed(about);
    const uint32_t ideas = ideasOf(about);
    std::vector<std::pair<float, Memo*>> l;
    for (Memo& m : all) {
        if (m.vec.empty()) m.vec = embed(m.text), m.ideas = ideasOf(m.text);
        const float sem = std::max(0.f, cosine(q, m.vec)), st = strength(m, t);
        const float idea = (ideas & m.ideas) ? 1.f : 0.f;
        float actor = 0.f;
        for (const std::string& n : who)
            if (n.size() > 2 && m.text.find(n) != std::string::npos) actor = 1.f;
        float s = 0.45f * sem + 0.17f * std::exp(-float(std::max<int64_t>(0, t - m.at)) / 3600.f / 72.f) + 0.13f * actor + 0.17f * idea +
                  0.08f * (!place.empty() && m.place == place ? 1.f : 0.f);
        s = s * (0.6f + 0.4f * st) + 0.22f * st * (m.imp >= 0.75f ? 1.f : 0.5f);
        if (m.used && t - m.used < 1200 && t - m.at > 600 && sem < 0.4f && idea < 1.f) s *= 0.45f;  // il vient d'en parler : il ne radote pas
        l.push_back({s, &m});
    }
    std::sort(l.begin(), l.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    std::vector<const Memo*> out;
    for (auto& [s, m] : l) {
        if (out.size() >= most || s < 0.08f) break;
        m->used = t;
        out.push_back(m);
    }
    return out;
}

inline std::string packMemos(const std::vector<Memo>& all) {
    std::string j;
    char b[96];
    for (const Memo& m : all) {
        snprintf(b, sizeof b, "%lld\x1f%lld\x1f%.2f\x1f", (long long)m.at, (long long)m.used, double(m.imp));
        j += (j.empty() ? "" : "\x1e") + std::string(b) + m.place + "\x1f" + m.text;
    }
    return j;
}
inline std::vector<std::string> cut(const std::string& t, char sep) {
    std::vector<std::string> out;
    if (t.empty()) return out;
    for (size_t at = 0;;) {
        const size_t e = t.find(sep, at);
        out.push_back(t.substr(at, e == std::string::npos ? std::string::npos : e - at));
        if (e == std::string::npos) return out;
        at = e + 1;
    }
}
inline std::vector<Memo> unpackMemos(const std::string& j) {
    std::vector<Memo> out;
    for (const std::string& r : cut(j, '\x1e')) {
        const std::vector<std::string> f = cut(r, '\x1f');
        if (f.size() == 5 && !f[4].empty()) out.push_back({f[4], f[3], _strtoi64(f[0].c_str(), nullptr, 10), _strtoi64(f[1].c_str(), nullptr, 10), float(atof(f[2].c_str())), {}});
    }
    return out;
}

// ---------------------------------------------------------------------------------------------------------------
// Relation avec le joueur : cinq valeurs et un registre de ce qui les a fait bouger
// ---------------------------------------------------------------------------------------------------------------
struct Kind {
    const char* id;
    float aff, trust, resp, loyal, fam, rom;
    const char* why;  // pour l'IA
};
inline const Kind kKinds[] = {
    {"talk", .3f, .2f, 0, 0, .4f, 0, ""},
    {"good_talk", 1.2f, .9f, 0, 0, .5f, 0, "you two had a good talk"},
    {"bad_talk", -1.5f, -1.2f, 0, 0, .2f, 0, "the player was unpleasant"},
    {"text", .3f, .2f, 0, 0, .3f, 0, ""},
    {"threat", -4, -4, .5f, -1, .3f, 0, "the player scared you"},
    {"paid", 1.5f, 2, 1, 0, .3f, 0, "the player paid you"},
    {"gift", 4, 1, 0, 0, .5f, 0, "the player gave you something"},
    {"favour", .8f, 1.5f, .5f, 1.5f, .8f, 0, "you did something for the player"},
    {"ride", 2, 3, 0, 0, .6f, 0, "the player drove you"},
    {"hired", 2, 2, 3, 3, .5f, 0, "the player gave you a job"},
    {"wage", .5f, 1.5f, .5f, 1, .2f, 0, ""},
    {"unpaid", -4, -8, -2, -3, 0, 0, "the player didn't pay you what they owed"},
    {"fired", -10, -5, -2, -10, 0, 0, "the player fired you"},
    {"trained", 3, 3, 3, 4, .5f, 0, "the player paid for your training"},
    {"repaid", 1, 5, 2, 1, .2f, 0, "the player paid back what they owed you"},
    {"met", 4, 6, 2, 1, 1.5f, 0, "the player came to your meeting"},
    {"stood_up", -6, -10, -2, -1, 0, -2, "the player stood you up"},
    {"saved", 8, 10, 8, 6, 1.5f, 0, "the player got you out of trouble"},
    {"hug", 1.5f, 1, 0, 0, .5f, .3f, ""},
    {"flirt", 1, .3f, 0, 0, .4f, 2, "you two flirted"},
    {"kiss", 2, 1, 0, 0, .5f, 4, "you two kissed"},
    {"night", 4, 3, 0, 1, 1.5f, 5, "you spent the night together"},
    {"couple", 8, 4, 0, 4, 2, 12, "you became a couple"},
    {"married", 12, 12, 2, 12, 3, 15, "you got married"},
    {"split", -12, -8, 0, -10, 0, -30, "you two broke up"},
    {"cheated", -15, -25, -4, -12, 0, -10, "the player cheated on you"},
    {"attacked", -15, -15, 0, -8, .3f, -5, "the player attacked you"},
    {"hostage", -25, -30, 0, -10, .3f, -10, "the player held you against your will"}};
inline const Kind* kindOf(const std::string& id) {
    for (const Kind& k : kKinds)
        if (id == k.id) return &k;
    return nullptr;
}

struct Fact {
    std::string kind;
    int64_t at = 0;
};
struct Bond {
    float aff = 0, trust = 0, resp = 0, loyal = 0, fam = 0, rom = 0;  // aff et trust : -100 a 100 ; le reste : 0 a 100
    std::vector<Fact> facts;                                         // les 30 derniers
    bool known() const { return fam > 0 || !facts.empty(); }
};

// Refaire dix fois la meme chose le meme jour rapporte de moins en moins ; les coups durs, eux, comptent toujours en entier.
inline void feel(Bond& b, const std::string& id, int64_t t) {
    const Kind* k = kindOf(id);
    if (!k) return;
    int same = 0;
    for (const Fact& f : b.facts) same += f.kind == id && t - f.at < 86400;
    const bool bad = k->aff < 0;
    const float w = bad ? 1.f : std::max(0.35f, 1.f / (1.f + 0.5f * float(same)));
    auto move = [](float& v, float d, float lo) { v = std::clamp(v + d, lo, 100.f); };
    move(b.aff, k->aff * w, -100), move(b.trust, k->trust * w, -100);
    move(b.resp, k->resp * w, 0), move(b.loyal, k->loyal * w, 0), move(b.fam, k->fam * w, 0), move(b.rom, k->rom * w, 0);
    b.facts.push_back({id, t});
    if (b.facts.size() > 30) b.facts.erase(b.facts.begin());
}

enum Level { Hostile, Disliked, Stranger, Acquaintance, Friend, GoodFriend, CloseFriend, Family };
inline Level levelOf(const Bond& b) {
    if (b.aff <= -50) return Hostile;
    if (b.aff <= -15) return Disliked;
    if (b.aff >= 65 && b.trust >= 70 && b.fam >= 45) return Family;
    if (b.aff >= 50 && b.trust >= 50 && b.fam >= 32) return CloseFriend;
    if (b.aff >= 32 && b.trust >= 30 && b.fam >= 20) return GoodFriend;
    if (b.aff >= 14 && b.fam >= 8) return Friend;
    return b.fam < 3 ? Stranger : Acquaintance;
}

// Ce que l'IA lit : comment il se comporte, et pourquoi ces derniers temps.
inline std::string bondLine(const Bond& b, int64_t t) {
    static const char* const how[] = {"you can't stand the player: cold, cutting", "you dislike the player: curt, wary", "", "you know the player a little",
                                      "the player is a friend: relaxed, you ask how they are", "the player is a good friend: warm, you open up, tease them",
                                      "the player is one of your closest friends: you tell them everything", "the player is like family: you'd do anything for them"};
    const Level l = levelOf(b);
    if (l == Stranger) return {};
    std::string s = how[l];
    if (b.rom >= 60) s += ", deeply in love";
    else if (b.rom >= 25) s += ", attracted to them";
    if (b.trust <= -20) s += ", you don't trust a word they say";
    else if (l >= Friend && b.trust < 5) s += ", but you don't fully trust them";
    if (b.loyal >= 60) s += ", loyal to them whatever happens";
    std::string late;
    int n = 0;
    for (size_t i = b.facts.size(); i-- > 0 && n < 2;) {
        const Kind* k = kindOf(b.facts[i].kind);
        if (!k || !*k->why || t - b.facts[i].at > 4 * 86400 || late.find(k->why) != std::string::npos) continue;
        late += (late.empty() ? "" : "; ") + std::string(k->why), ++n;
    }
    return s + (late.empty() ? "" : ". Lately " + late);
}

inline std::string packBond(const Bond& b) {
    char h[160];
    snprintf(h, sizeof h, "%.1f %.1f %.1f %.1f %.1f %.1f", double(b.aff), double(b.trust), double(b.resp), double(b.loyal), double(b.fam), double(b.rom));
    std::string s = h;
    for (const Fact& f : b.facts) s += ";" + f.kind + ":" + std::to_string(f.at);
    return s;
}
inline Bond unpackBond(const std::string& s) {
    Bond b;
    const std::vector<std::string> p = cut(s, ';');
    if (p.empty() || sscanf_s(p[0].c_str(), "%f %f %f %f %f %f", &b.aff, &b.trust, &b.resp, &b.loyal, &b.fam, &b.rom) != 6) return Bond{};
    for (size_t i = 1; i < p.size(); ++i)
        if (const size_t c = p[i].find(':'); c != std::string::npos) b.facts.push_back({p[i].substr(0, c), _strtoi64(p[i].c_str() + c + 1, nullptr, 10)});
    return b;
}
// Une fiche d'avant cette version : ce que disaient sa confiance (-5 a 5) et son statut.
inline Bond oldBond(int trust, const std::string& rel, size_t notes) {
    Bond b;
    b.aff = b.trust = float(std::clamp(trust, -5, 5)) * 8.f;
    b.fam = std::min(35.f, 10.f + 2.f * float(notes));
    if (rel == "dating" || rel == "engaged") b.aff = std::max(b.aff, 55.f), b.trust = std::max(b.trust, 45.f), b.rom = 60, b.fam = 35;
    if (rel == "married") b.aff = b.trust = 75, b.rom = 80, b.loyal = 60, b.fam = 50;
    if (rel == "lover") b.aff = std::max(b.aff, 35.f), b.rom = 45, b.fam = std::max(b.fam, 20.f);
    return b;
}

}  // namespace mind
}  // namespace lv
