// Outils communs : texte UTF-8 / UTF-16, base64, JSON minimal, protection de la cle API (DPAPI).
#pragma once
#include <windows.h>
#include <wincrypt.h>

#include <cstdint>
#include <cstdio>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace lv {

inline std::wstring widen(const std::string& s) {
    if (s.empty()) return {};
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0);
    std::wstring w(size_t(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), w.data(), n);
    return w;
}

inline std::string narrow(const std::wstring& w) {
    if (w.empty()) return {};
    const int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), nullptr, 0, nullptr, nullptr);
    std::string s(size_t(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), s.data(), n, nullptr, nullptr);
    return s;
}

// Nombre de lettres (et non d'octets) d'un texte UTF-8 : une lettre russe fait deux octets.
inline size_t letters(const std::string& s) {
    size_t n = 0;
    for (unsigned char c : s) n += (c & 0xC0) != 0x80;
    return n;
}
// Les n premieres lettres, sans jamais en couper une en deux.
inline std::string firstLetters(const std::string& s, size_t n) {
    size_t i = 0;
    for (; i < s.size(); ++i)
        if ((uint8_t(s[i]) & 0xC0) != 0x80 && n-- == 0) break;
    return s.substr(0, i);
}
// Arabe ecrit de plusieurs facons -> une seule, pour comparer des mots : alef sans hamza, ya pour alef maqsura, ha pour ta marbuta, sans
// voyelles, allongement ni ponctuation, chiffres 0-9. Les mots arabes cherches dans une phrase (hasWord, paceAsked...) s'ecrivent comme ca.
inline std::string foldArabic(const std::string& s) {
    std::string o;
    for (size_t i = 0; i < s.size(); ++i) {
        const unsigned char c = uint8_t(s[i]), d = i + 1 < s.size() ? uint8_t(s[i + 1]) : 0;
        if (c != 0xD8 && c != 0xD9) {
            o += char(c);
            continue;
        }
        ++i;
        if (c == 0xD8 && (d == 0x8C || d == 0x9B || d == 0x9F)) o += ' ';  // virgule, point-virgule, point d'interrogation
        else if (c == 0xD8 && (d == 0xA2 || d == 0xA3 || d == 0xA5)) o += "\xD8\xA7";
        else if (c == 0xD9 && d == 0xB1) o += "\xD8\xA7";
        else if (c == 0xD8 && d == 0xA9) o += "\xD9\x87";
        else if (c == 0xD9 && d == 0x89) o += "\xD9\x8A";
        else if (c == 0xD9 && d >= 0xA0 && d <= 0xA9) o += char('0' + d - 0xA0);
        else if (!(c == 0xD9 && (d == 0x80 || (d >= 0x8B && d <= 0x92)))) o += char(c), o += char(d);
    }
    return o;
}
// Minuscules : lettres simples et cyrillique (A-YA, YO) ; arabe : foldArabic.
inline std::string lowerStr(std::string s) {
    for (size_t i = 0; i < s.size(); ++i) {
        const unsigned char c = uint8_t(s[i]);
        if (c >= 'A' && c <= 'Z') s[i] = char(c + 32);
        if (c != 0xD0 || i + 1 >= s.size()) continue;
        const unsigned char d = uint8_t(s[++i]);
        if (d >= 0x90 && d <= 0x9F) s[i] = char(d + 0x20);
        else if (d >= 0xA0 && d <= 0xAF) s[i - 1] = char(0xD1), s[i] = char(d - 0x20);
        else if (d == 0x81) s[i - 1] = char(0xD1), s[i] = char(0x91);
    }
    return foldArabic(s);
}

inline std::string base64(const uint8_t* p, size_t n) {
    static const char* T = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string o;
    o.reserve((n + 2) / 3 * 4);
    for (size_t i = 0; i < n; i += 3) {
        const uint32_t v = uint32_t(p[i]) << 16 | (i + 1 < n ? uint32_t(p[i + 1]) << 8 : 0) | (i + 2 < n ? p[i + 2] : 0);
        o += T[v >> 18 & 63];
        o += T[v >> 12 & 63];
        o += i + 1 < n ? T[v >> 6 & 63] : '=';
        o += i + 2 < n ? T[v & 63] : '=';
    }
    return o;
}

inline std::vector<uint8_t> unbase64(const std::string& s) {
    std::vector<uint8_t> o;
    uint32_t v = 0;
    int bits = 0;
    for (char c : s) {
        int d = c >= 'A' && c <= 'Z' ? c - 'A' : c >= 'a' && c <= 'z' ? c - 'a' + 26 : c >= '0' && c <= '9' ? c - '0' + 52
              : c == '+' ? 62 : c == '/' ? 63 : -1;
        if (d < 0) continue;
        v = v << 6 | uint32_t(d);
        bits += 6;
        if (bits >= 8) bits -= 8, o.push_back(uint8_t(v >> bits & 0xFF));
    }
    return o;
}

// Chaine JSON echappee, guillemets compris.
inline std::string jstr(const std::string& s) {
    std::string o = "\"";
    for (unsigned char c : s) {
        switch (c) {
        case '"': o += "\\\""; break;
        case '\\': o += "\\\\"; break;
        case '\n': o += "\\n"; break;
        case '\r': o += "\\r"; break;
        case '\t': o += "\\t"; break;
        default:
            if (c < 0x20) {
                char b[8];
                snprintf(b, sizeof b, "\\u%04x", c);
                o += b;
            } else {
                o += char(c);
            }
        }
    }
    return o + "\"";
}

// ---- JSON minimal (lecture des reponses des fournisseurs) ----
struct Json {
    enum Kind { Null, Bool, Num, Str, Arr, Obj } kind = Null;
    bool b = false;
    double n = 0;
    std::string s;
    std::vector<Json> a;
    std::vector<std::pair<std::string, Json>> o;

    const Json& operator[](const char* k) const {
        static const Json none;
        if (kind == Obj)
            for (const auto& kv : o)
                if (kv.first == k) return kv.second;
        return none;
    }
    const Json& operator[](size_t i) const {
        static const Json none;
        return kind == Arr && i < a.size() ? a[i] : none;
    }
    std::string str(const std::string& def = {}) const { return kind == Str ? s : def; }
    double num(double def = 0) const { return kind == Num ? n : kind == Str ? atof(s.c_str()) : def; }
    bool has(const char* k) const { return (*this)[k].kind != Null; }
};

class JsonParser {
public:
    explicit JsonParser(const std::string& t) : t_(t) {}
    bool parse(Json& out) {
        ws();
        if (!value(out, 0)) return false;
        ws();
        return true;
    }

private:
    const std::string& t_;
    size_t i_ = 0;
    void ws() {
        while (i_ < t_.size() && (t_[i_] == ' ' || t_[i_] == '\n' || t_[i_] == '\r' || t_[i_] == '\t')) ++i_;
    }
    bool lit(const char* w) {
        const size_t n = strlen(w);
        if (t_.compare(i_, n, w) != 0) return false;
        i_ += n;
        return true;
    }
    static void put(std::string& o, uint32_t cp) {
        if (cp < 0x80) o += char(cp);
        else if (cp < 0x800) o += char(0xC0 | cp >> 6), o += char(0x80 | (cp & 63));
        else if (cp < 0x10000) o += char(0xE0 | cp >> 12), o += char(0x80 | (cp >> 6 & 63)), o += char(0x80 | (cp & 63));
        else o += char(0xF0 | cp >> 18), o += char(0x80 | (cp >> 12 & 63)), o += char(0x80 | (cp >> 6 & 63)), o += char(0x80 | (cp & 63));
    }
    bool hex4(uint32_t& v) {
        if (i_ + 4 > t_.size()) return false;
        v = 0;
        for (int k = 0; k < 4; ++k) {
            const char c = t_[i_++];
            v <<= 4;
            if (c >= '0' && c <= '9') v |= uint32_t(c - '0');
            else if (c >= 'a' && c <= 'f') v |= uint32_t(c - 'a' + 10);
            else if (c >= 'A' && c <= 'F') v |= uint32_t(c - 'A' + 10);
            else return false;
        }
        return true;
    }
    bool string(std::string& o) {
        if (t_[i_] != '"') return false;
        ++i_;
        while (i_ < t_.size()) {
            const char c = t_[i_++];
            if (c == '"') return true;
            if (c != '\\') {
                o += c;
                continue;
            }
            if (i_ >= t_.size()) return false;
            const char e = t_[i_++];
            switch (e) {
            case 'n': o += '\n'; break;
            case 't': o += '\t'; break;
            case 'r': o += '\r'; break;
            case 'b': o += '\b'; break;
            case 'f': o += '\f'; break;
            case 'u': {
                uint32_t cp;
                if (!hex4(cp)) return false;
                if (cp >= 0xD800 && cp < 0xDC00 && i_ + 6 <= t_.size() && t_[i_] == '\\' && t_[i_ + 1] == 'u') {
                    i_ += 2;
                    uint32_t lo;
                    if (!hex4(lo)) return false;
                    cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                }
                put(o, cp);
                break;
            }
            default: o += e;
            }
        }
        return false;
    }
    bool value(Json& v, int depth) {
        if (depth > 64 || i_ >= t_.size()) return false;
        const char c = t_[i_];
        if (c == '{') {
            v.kind = Json::Obj;
            ++i_;
            ws();
            if (i_ < t_.size() && t_[i_] == '}') return ++i_, true;
            while (true) {
                ws();
                std::string k;
                if (i_ >= t_.size() || !string(k)) return false;
                ws();
                if (i_ >= t_.size() || t_[i_++] != ':') return false;
                ws();
                Json child;
                if (!value(child, depth + 1)) return false;
                v.o.emplace_back(std::move(k), std::move(child));
                ws();
                if (i_ < t_.size() && t_[i_] == ',') { ++i_; continue; }
                if (i_ < t_.size() && t_[i_] == '}') return ++i_, true;
                return false;
            }
        }
        if (c == '[') {
            v.kind = Json::Arr;
            ++i_;
            ws();
            if (i_ < t_.size() && t_[i_] == ']') return ++i_, true;
            while (true) {
                ws();
                Json child;
                if (!value(child, depth + 1)) return false;
                v.a.push_back(std::move(child));
                ws();
                if (i_ < t_.size() && t_[i_] == ',') { ++i_; continue; }
                if (i_ < t_.size() && t_[i_] == ']') return ++i_, true;
                return false;
            }
        }
        if (c == '"') return v.kind = Json::Str, string(v.s);
        if (lit("true")) return v.kind = Json::Bool, v.b = true, true;
        if (lit("false")) return v.kind = Json::Bool, v.b = false, true;
        if (lit("null")) return v.kind = Json::Null, true;
        char* end = nullptr;
        v.n = strtod(t_.c_str() + i_, &end);
        if (end == t_.c_str() + i_) return false;
        i_ = size_t(end - t_.c_str());
        v.kind = Json::Num;
        return true;
    }
};

inline bool parseJson(const std::string& t, Json& out) { return JsonParser(t).parse(out); }

// ---- Cle API chiffree avec le compte Windows (DPAPI) : illisible copiee sur un autre PC ----
inline std::string protect(const std::string& plain) {
    if (plain.empty()) return {};
    DATA_BLOB in{DWORD(plain.size()), (BYTE*)plain.data()}, out{};
    if (!CryptProtectData(&in, L"LeonidaVoices", nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out)) return {};
    std::string s = base64(out.pbData, out.cbData);
    LocalFree(out.pbData);
    return s;
}

inline std::string unprotect(const std::string& b64) {
    if (b64.empty()) return {};
    std::vector<uint8_t> raw = unbase64(b64);
    DATA_BLOB in{DWORD(raw.size()), raw.data()}, out{};
    if (!CryptUnprotectData(&in, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out)) return {};
    std::string s(reinterpret_cast<char*>(out.pbData), out.cbData);
    SecureZeroMemory(out.pbData, out.cbData);
    LocalFree(out.pbData);
    return s;
}

inline std::string clipboardText() {
    std::string s;
    if (!OpenClipboard(nullptr)) return s;
    if (HANDLE h = GetClipboardData(CF_UNICODETEXT)) {
        if (const wchar_t* w = static_cast<const wchar_t*>(GlobalLock(h))) {
            s = narrow(w);
            GlobalUnlock(h);
        }
    }
    CloseClipboard();
    // espaces et retours a la ligne autour d'une cle copiee
    const size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n");
    return a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
}

}  // namespace lv
