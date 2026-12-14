// Voix des PNJ : synthese vocale Windows (SAPI), voix classiques et voix OneCore (Paul, Julie, Hortense...).
// Le texte est rendu en memoire (22 kHz mono 16 bits) puis joue par Player sur la sortie choisie.
#pragma once
#include <windows.h>
#include <sapi.h>

#include <string>
#include <vector>

#include "audio.h"
#include "util.h"

namespace lv {

struct VoiceInfo {
    std::wstring category;  // registre de la categorie (classique ou OneCore)
    std::wstring tokenId;
    std::string name;
    LANGID lang = 0;
    bool male = false;
};

constexpr int kTtsRate = 22050;

inline const wchar_t* kVoiceCategories[] = {
    L"HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Speech_OneCore\\Voices",
    L"HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Speech\\Voices",
};

inline std::string tokenString(ISpObjectToken* t, const wchar_t* sub, const wchar_t* value) {
    std::string s;
    ISpDataKey* k = nullptr;
    if (sub ? SUCCEEDED(t->OpenKey(sub, &k)) : (t->AddRef(), k = t, true)) {
        LPWSTR w = nullptr;
        if (SUCCEEDED(k->GetStringValue(value, &w)) && w) s = narrow(w), CoTaskMemFree(w);
        k->Release();
    }
    return s;
}

// Voix installees (doublons classique / OneCore retires : on garde la OneCore, plus naturelle).
// A appeler depuis un thread ou COM est initialise.
inline std::vector<VoiceInfo> listVoices() {
    std::vector<VoiceInfo> out;
    for (const wchar_t* cat : kVoiceCategories) {
        ISpObjectTokenCategory* c = nullptr;
        IEnumSpObjectTokens* en = nullptr;
        if (SUCCEEDED(CoCreateInstance(CLSID_SpObjectTokenCategory, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&c))) &&
            SUCCEEDED(c->SetId(cat, FALSE)) && SUCCEEDED(c->EnumTokens(nullptr, nullptr, &en))) {
            ISpObjectToken* t = nullptr;
            while (en->Next(1, &t, nullptr) == S_OK) {
                VoiceInfo v;
                v.category = cat;
                LPWSTR id = nullptr;
                if (SUCCEEDED(t->GetId(&id)) && id) v.tokenId = id, CoTaskMemFree(id);
                v.name = tokenString(t, L"Attributes", L"Name");
                if (v.name.empty()) v.name = tokenString(t, nullptr, nullptr);
                v.male = tokenString(t, L"Attributes", L"Gender") == "Male";
                v.lang = LANGID(strtoul(tokenString(t, L"Attributes", L"Language").c_str(), nullptr, 16));
                bool dup = false;
                for (const VoiceInfo& o : out) dup = dup || o.name == v.name;
                if (!dup && !v.tokenId.empty()) out.push_back(v);
                t->Release();
            }
        }
        release(en);
        release(c);
    }
    return out;
}

inline std::wstring xmlEscape(const std::wstring& s) {
    std::wstring o;
    for (wchar_t c : s) {
        if (c == L'<') o += L"&lt;";
        else if (c == L'>') o += L"&gt;";
        else if (c == L'&') o += L"&amp;";
        else o += c;
    }
    return o;
}

// Rend le texte avec la voix donnee ; hauteur -10..10, debit -10..10. Vide en cas d'echec.
inline std::vector<int16_t> synthesize(const VoiceInfo& voice, const std::string& text, int pitch, int rate) {
    std::vector<int16_t> pcm;
    ISpObjectTokenCategory* cat = nullptr;
    ISpObjectToken* token = nullptr;
    ISpVoice* sv = nullptr;
    ISpStream* sp = nullptr;
    IStream* mem = nullptr;
    WAVEFORMATEX wf{WAVE_FORMAT_PCM, 1, kTtsRate, kTtsRate * 2, 2, 16, 0};
    HRESULT hr = CoCreateInstance(CLSID_SpObjectToken, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&token));
    if (SUCCEEDED(hr)) hr = token->SetId(voice.category.c_str(), voice.tokenId.c_str(), FALSE);
    if (SUCCEEDED(hr)) hr = CoCreateInstance(CLSID_SpVoice, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&sv));
    if (SUCCEEDED(hr)) hr = sv->SetVoice(token);
    if (SUCCEEDED(hr)) hr = CreateStreamOnHGlobal(nullptr, TRUE, &mem);
    if (SUCCEEDED(hr)) hr = CoCreateInstance(CLSID_SpStream, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&sp));
    if (SUCCEEDED(hr)) hr = sp->SetBaseStream(mem, SPDFID_WaveFormatEx, &wf);
    if (SUCCEEDED(hr)) hr = sv->SetOutput(sp, TRUE);
    if (SUCCEEDED(hr)) {
        wchar_t head[96];
        swprintf(head, 96, L"<pitch absmiddle=\"%d\"><rate absspeed=\"%d\">", pitch, rate);
        const std::wstring xml = head + xmlEscape(widen(text)) + L"</rate></pitch>";
        hr = sv->Speak(xml.c_str(), SPF_IS_XML | SPF_PURGEBEFORESPEAK, nullptr);
    }
    if (SUCCEEDED(hr)) {
        STATSTG st{};
        if (SUCCEEDED(mem->Stat(&st, STATFLAG_NONAME)) && st.cbSize.QuadPart > 0) {
            pcm.resize(size_t(st.cbSize.QuadPart / 2));
            LARGE_INTEGER zero{};
            mem->Seek(zero, STREAM_SEEK_SET, nullptr);
            ULONG got = 0;
            mem->Read(pcm.data(), ULONG(pcm.size() * 2), &got);
            pcm.resize(got / 2);
        }
    }
    if (sv) sv->SetOutput(nullptr, FALSE);
    release(sp);
    release(mem);
    release(sv);
    release(token);
    release(cat);
    return pcm;
}

}  // namespace lv
