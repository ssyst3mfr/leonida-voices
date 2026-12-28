// Audio : liste des peripheriques (WASAPI), enregistrement du micro en 16 kHz mono, lecture par XAudio2 sur la
// sortie choisie.
#pragma once
#include <windows.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <functiondiscoverykeys_devpkey.h>
#include <xaudio2.h>
#include <x3daudio.h>

#include <atomic>
#include <cmath>
#include <cstdint>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include "util.h"

namespace lv {

struct AudioDevice {
    std::wstring id;   // identifiant WASAPI (vide = peripherique par defaut de Windows)
    std::string name;  // nom affiche, UTF-8
};

template <class T>
void release(T*& p) {
    if (p) p->Release(), p = nullptr;
}

// Peripheriques actifs ; capture = micros, sinon sorties. Le premier element est "par defaut".
inline std::vector<AudioDevice> listDevices(bool capture) {
    std::vector<AudioDevice> out;
    out.push_back({L"", ""});
    const HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IMMDeviceEnumerator* en = nullptr;
    IMMDeviceCollection* col = nullptr;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&en))) &&
        SUCCEEDED(en->EnumAudioEndpoints(capture ? eCapture : eRender, DEVICE_STATE_ACTIVE, &col))) {
        UINT n = 0;
        col->GetCount(&n);
        for (UINT i = 0; i < n; ++i) {
            IMMDevice* d = nullptr;
            if (FAILED(col->Item(i, &d))) continue;
            LPWSTR idw = nullptr;
            IPropertyStore* ps = nullptr;
            AudioDevice dev;
            if (SUCCEEDED(d->GetId(&idw))) dev.id = idw, CoTaskMemFree(idw);
            if (SUCCEEDED(d->OpenPropertyStore(STGM_READ, &ps))) {
                PROPVARIANT v;
                PropVariantInit(&v);
                if (SUCCEEDED(ps->GetValue(PKEY_Device_FriendlyName, &v)) && v.vt == VT_LPWSTR) dev.name = narrow(v.pwszVal);
                PropVariantClear(&v);
                release(ps);
            }
            if (!dev.id.empty()) out.push_back(dev);
            release(d);
        }
    }
    release(col);
    release(en);
    if (SUCCEEDED(co)) CoUninitialize();
    return out;
}

// Fichier WAV PCM 16 bits mono en memoire.
inline std::vector<uint8_t> wavBytes(const std::vector<int16_t>& pcm, int rate) {
    const uint32_t data = uint32_t(pcm.size() * 2);
    std::vector<uint8_t> w(44 + data);
    auto u32 = [&](size_t at, uint32_t v) { memcpy(&w[at], &v, 4); };
    auto u16 = [&](size_t at, uint16_t v) { memcpy(&w[at], &v, 2); };
    memcpy(&w[0], "RIFF", 4), u32(4, 36 + data), memcpy(&w[8], "WAVEfmt ", 8);
    u32(16, 16), u16(20, 1), u16(22, 1), u32(24, uint32_t(rate)), u32(28, uint32_t(rate * 2)), u16(32, 2), u16(34, 16);
    memcpy(&w[36], "data", 4), u32(40, data);
    if (data) memcpy(&w[44], pcm.data(), data);
    return w;
}

// Enregistrement du micro choisi, sur un thread a part. Le son est garde en mono a la frequence du peripherique,
// puis ramene a 16 kHz (format prefere des IA) a l'arret.
inline const char kTagCapture = 0;

class Capture {
public:
    // Pas de join a la destruction : elle peut arriver pendant le dechargement du mod (verrou du chargeur).
    ~Capture() {
        run_ = false;
        if (th_.joinable()) th_.detach();
    }

    bool start(const std::wstring& deviceId) {
        stop();
        {
            std::lock_guard<std::mutex> l(m_);
            mono_.clear();
            err_.clear();
        }
        level_ = 0.f;
        rate_ = 0;
        run_ = true;
        ready_ = false;
        th_ = std::thread([this, deviceId] { loop(deviceId); });
        return true;  // ne bloque pas la fibre du jeu : recording() dit quand le micro est ouvert
    }

    // Arrete et rend le son en 16 kHz mono 16 bits.
    std::vector<int16_t> stop() {
        if (th_.joinable()) {
            run_ = false;
            th_.join();
        }
        std::lock_guard<std::mutex> l(m_);
        return resample16k(mono_, rate_);
    }

    bool recording() const { return run_ && ready_; }
    float level() const { return level_; }  // crete recente, 0..1
    float seconds() {
        std::lock_guard<std::mutex> l(m_);
        return rate_ ? float(mono_.size()) / float(rate_) : 0.f;
    }
    std::string error() {
        std::lock_guard<std::mutex> l(m_);
        return err_;
    }

private:
    std::thread th_;
    std::atomic<bool> run_{false}, ready_{false};
    std::atomic<float> level_{0.f};
    std::mutex m_;
    std::vector<float> mono_;
    int rate_ = 0;
    std::string err_;

    void fail(const char* what, HRESULT hr) {
        std::lock_guard<std::mutex> l(m_);
        char b[96];
        snprintf(b, sizeof b, "%s (0x%08lX)", what, unsigned long(hr));
        err_ = b;
    }

    static std::vector<int16_t> resample16k(const std::vector<float>& in, int rate) {
        std::vector<int16_t> out;
        if (in.empty() || rate <= 0) return out;
        const double step = double(rate) / 16000.0;
        const size_t n = size_t(double(in.size()) / step);
        out.reserve(n);
        for (size_t i = 0; i < n; ++i) {
            // moyenne sur la fenetre de l'echantillon de sortie (filtre anti-repliement simple)
            const double a = double(i) * step, b = a + step;
            size_t ia = size_t(a), ib = std::min(in.size(), size_t(std::ceil(b)));
            double s = 0;
            size_t c = 0;
            for (size_t k = ia; k < ib; ++k) s += in[k], ++c;
            const double v = c ? s / double(c) : 0.0;
            out.push_back(int16_t(std::max(-32768.0, std::min(32767.0, v * 32767.0))));
        }
        return out;
    }

    void loop(std::wstring deviceId) {
        HMODULE self = nullptr;  // garde le mod charge pendant l'enregistrement (rechargement par Inser)
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&kTagCapture), &self);
        const HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        IMMDeviceEnumerator* en = nullptr;
        IMMDevice* dev = nullptr;
        IAudioClient* ac = nullptr;
        IAudioCaptureClient* cc = nullptr;
        WAVEFORMATEX* wf = nullptr;
        HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&en));
        if (SUCCEEDED(hr)) hr = deviceId.empty() ? en->GetDefaultAudioEndpoint(eCapture, eConsole, &dev) : en->GetDevice(deviceId.c_str(), &dev);
        if (SUCCEEDED(hr)) hr = dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&ac));
        if (SUCCEEDED(hr)) hr = ac->GetMixFormat(&wf);
        if (SUCCEEDED(hr)) hr = ac->Initialize(AUDCLNT_SHAREMODE_SHARED, 0, 2000000, 0, wf, nullptr);  // tampon de 200 ms
        if (SUCCEEDED(hr)) hr = ac->GetService(IID_PPV_ARGS(&cc));
        if (SUCCEEDED(hr)) hr = ac->Start();
        if (FAILED(hr)) {
            fail("micro indisponible", hr);
            run_ = false;
        } else {
            bool isFloat = wf->wFormatTag == WAVE_FORMAT_IEEE_FLOAT;
            if (wf->wFormatTag == WAVE_FORMAT_EXTENSIBLE)
                isFloat = reinterpret_cast<WAVEFORMATEXTENSIBLE*>(wf)->SubFormat == KSDATAFORMAT_SUBTYPE_IEEE_FLOAT;
            const int ch = std::max<int>(1, wf->nChannels), bits = wf->wBitsPerSample;
            {
                std::lock_guard<std::mutex> l(m_);
                rate_ = int(wf->nSamplesPerSec);
            }
            ready_ = true;
            float peak = 0.f;
            while (run_) {
                Sleep(10);
                UINT32 pkt = 0;
                while (SUCCEEDED(cc->GetNextPacketSize(&pkt)) && pkt > 0) {
                    BYTE* data = nullptr;
                    UINT32 frames = 0;
                    DWORD flags = 0;
                    if (FAILED(cc->GetBuffer(&data, &frames, &flags, nullptr, nullptr))) break;
                    std::vector<float> block(frames);
                    for (UINT32 f = 0; f < frames; ++f) {
                        float s = 0.f;
                        if (!(flags & AUDCLNT_BUFFERFLAGS_SILENT)) {
                            for (int c = 0; c < ch; ++c) {
                                const BYTE* p = data + (size_t(f) * ch + c) * (bits / 8);
                                if (isFloat && bits == 32) s += *reinterpret_cast<const float*>(p);
                                else if (bits == 16) s += float(*reinterpret_cast<const int16_t*>(p)) / 32768.f;
                                else if (bits == 32) s += float(*reinterpret_cast<const int32_t*>(p)) / 2147483648.f;
                                else if (bits == 24) s += float(int32_t(uint32_t(p[0]) << 8 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 24)) / 2147483648.f;
                            }
                            s /= float(ch);
                        }
                        block[f] = s;
                        peak = std::max(peak * 0.9995f, std::fabs(s));
                    }
                    cc->ReleaseBuffer(frames);
                    level_ = std::min(1.f, peak);
                    std::lock_guard<std::mutex> l(m_);
                    if (mono_.size() < size_t(rate_) * 30) mono_.insert(mono_.end(), block.begin(), block.end());  // 30 s max
                }
            }
            ac->Stop();
        }
        if (wf) CoTaskMemFree(wf);
        release(cc);
        release(ac);
        release(dev);
        release(en);
        if (SUCCEEDED(co)) CoUninitialize();
        ready_ = false;
        if (self) FreeLibraryAndExitThread(self, 0);  // ne revient jamais dans le code du mod
    }
};

// Lecture des voix sur la sortie choisie (XAudio2 sait ouvrir un peripherique par son identifiant WASAPI).
// Voix dans l'espace (comme les sons du mode zombie) : X3DAudio place chaque voix a la position de la bouche du PNJ
// (volume selon la distance, gauche / droite, un peu moins forte derriere). Positions et oreilles : repere du jeu (x est, y nord,
// z haut), donnees chaque image par la fibre du jeu ; une voix sans etiquette (tag 0) reste au centre.
inline void (*g_onVoicePcm)(uint64_t, const int16_t*, size_t, int) = nullptr;

class Player {
public:
    ~Player() {}  // XAudio2 est ferme explicitement par close() (jamais pendant le dechargement du mod)

    bool open(const std::wstring& deviceId) {
        // Ouvrir la sortie prend 60 a 80 ms : hors du verrou, sinon l'image du jeu qui demande « qui parle ? » attend tout ce temps.
        IXAudio2* xa = nullptr;
        IXAudio2MasteringVoice* mv = nullptr;
        bool ok = SUCCEEDED(XAudio2Create(&xa, 0, XAUDIO2_DEFAULT_PROCESSOR));
        if (ok && FAILED(xa->CreateMasteringVoice(&mv, XAUDIO2_DEFAULT_CHANNELS, XAUDIO2_DEFAULT_SAMPLERATE, 0, deviceId.empty() ? nullptr : deviceId.c_str())))
            release(xa), ok = false;
        std::lock_guard<std::mutex> l(m_);
        closeLocked();
        if (!ok) return false;
        xa_ = xa, mv_ = mv;
        DWORD mask = 0;
        mv_->GetChannelMask(&mask);
        XAUDIO2_VOICE_DETAILS d{};
        mv_->GetVoiceDetails(&d);
        outCh_ = d.InputChannels < 1 ? 1 : d.InputChannels > 8 ? 8 : d.InputChannels;
        x3dOk_ = SUCCEEDED(X3DAudioInitialize(mask ? mask : SPEAKER_STEREO, X3DAUDIO_SPEED_OF_SOUND, x3d_));
        // derriere soi : un peu moins fort, pour sentir l'avant et l'arriere au casque. Pas de filtre passe-bas :
        // le coefficient LPF de X3DAudio vaut 0 devant soi, et le filtre XAudio2 a 0 coupe tout (mesure)
        cone_.InnerAngle = X3DAUDIO_PI * 0.9f;
        cone_.OuterAngle = X3DAUDIO_2PI;
        cone_.InnerVolume = 1.f, cone_.OuterVolume = 0.75f;
        cone_.InnerLPF = 1.f, cone_.OuterLPF = 0.55f;
        cone_.InnerReverb = cone_.OuterReverb = 1.f;
        dev_ = deviceId;
        return true;
    }
    void close() {
        std::lock_guard<std::mutex> l(m_);
        closeLocked();
    }
    bool isOpen() {
        std::lock_guard<std::mutex> l(m_);
        return mv_ != nullptr;
    }
    const std::wstring& device() const { return dev_; }
    unsigned channels() const { return outCh_; }

    void setSpatial(bool on) {
        std::lock_guard<std::mutex> l(m_);
        spatial_ = on;
    }
    // Oreilles : position, regard (avant) et haut, repere du jeu.
    void setListener(float x, float y, float z, float fx, float fy, float fz, float ux, float uy, float uz) {
        std::lock_guard<std::mutex> l(m_);
        lis_.Position = {x, z, y};
        lis_.OrientFront = {fx, fz, fy};
        lis_.OrientTop = {ux, uz, uy};
        lis_.pCone = &cone_;
        hasLis_ = true;
    }
    // Bouche d'une source (tag != 0), repere du jeu. gain : 1 normal, >1 crie, <1 chuchote. range : portee (x 50 m).
    void setSource(uint64_t tag, float x, float y, float z, float gain = 1.f, float range = 1.f) {
        std::lock_guard<std::mutex> l(m_);
        if (tag) src_[tag] = {{x, z, y}, gain, range};
    }
    // Ce PNJ est-il en train de parler (une de ses voix joue encore) ?
    bool speaking(uint64_t tag) {
        std::lock_guard<std::mutex> l(m_);
        for (auto& v : live_) {
            if (v.tag != tag) continue;
            XAUDIO2_VOICE_STATE st{};
            v.sv->GetState(&st, XAUDIO2_VOICE_NOSAMPLESPLAYED);
            if (st.BuffersQueued) return true;
        }
        return false;
    }
    // Lire 60 ms au curseur de la voix locale, sans enregistrer le son.
    bool voiced(uint64_t tag) {
        std::lock_guard<std::mutex> l(m_);
        for (auto& v : live_) {
            if (v.tag != tag || v.rate <= 0) continue;
            XAUDIO2_VOICE_STATE st{};
            v.sv->GetState(&st);
            if (!st.BuffersQueued || st.SamplesPlayed >= v.pcm->size()) continue;
            const size_t start = size_t(st.SamplesPlayed);
            const size_t end = std::min(v.pcm->size(), start + size_t(v.rate) * 60 / 1000);
            double power = 0;
            for (size_t i = start; i < end; ++i) {
                const double sample = (*v.pcm)[i];
                power += sample * sample;
            }
            if (power > 160.0 * 160.0 * double(end - start)) return true;
        }
        return false;
    }
    // Chaque image : les voix suivent la source et les oreilles.
    void update() {
        std::lock_guard<std::mutex> l(m_);
        for (auto& v : live_)
            if (v.spatial) placeLocked(v);
    }

    // Joue un son PCM 16 bits mono ; volume 0..1 ; tag : la source qui parle (0 = au centre).
    bool play(std::vector<int16_t> pcm, int rate, float volume = 1.f, uint64_t tag = 0) {
        std::lock_guard<std::mutex> l(m_);
        reapLocked();
        if (!mv_ || pcm.empty()) return false;
        if (tag && g_onVoicePcm) g_onVoicePcm(tag, pcm.data(), pcm.size(), rate);
        const bool sp = spatial_ && tag && x3dOk_;
        WAVEFORMATEX wf{WAVE_FORMAT_PCM, 1, DWORD(rate), DWORD(rate * 2), 2, 16, 0};
        IXAudio2SourceVoice* sv = nullptr;
        if (FAILED(xa_->CreateSourceVoice(&sv, &wf))) return false;
        live_.push_back({sv, std::make_unique<std::vector<int16_t>>(std::move(pcm)), tag, sp, rate, volume});
        XAUDIO2_BUFFER b{};
        b.Flags = XAUDIO2_END_OF_STREAM;
        b.AudioBytes = UINT32(live_.back().pcm->size() * 2);
        b.pAudioData = reinterpret_cast<const BYTE*>(live_.back().pcm->data());
        sv->SetVolume(volume);
        sv->SubmitSourceBuffer(&b);
        if (sp) placeLocked(live_.back());  // place avant de jouer : pas de depart au centre
        sv->Start();
        return true;
    }
    bool busy() {
        std::lock_guard<std::mutex> l(m_);
        reapLocked();
        return !live_.empty();
    }
    void stopAll() {
        std::lock_guard<std::mutex> l(m_);
        for (auto& v : live_) v.sv->DestroyVoice();
        live_.clear();
    }

    // Reglage du volume selon la distance (en part de kHear metres) et de l'etouffement (1 = clair).
    static constexpr float kHear = 50.f;

private:
    struct Live {
        IXAudio2SourceVoice* sv;
        std::unique_ptr<std::vector<int16_t>> pcm;
        uint64_t tag;
        bool spatial;
        int rate;
        float volume;
    };
    struct Src {
        X3DAUDIO_VECTOR pos;
        float gain, range;
    };
    std::mutex m_;
    IXAudio2* xa_ = nullptr;
    IXAudio2MasteringVoice* mv_ = nullptr;
    std::vector<Live> live_;
    std::wstring dev_;
    X3DAUDIO_HANDLE x3d_{};
    bool x3dOk_ = false, spatial_ = true, hasLis_ = false;
    UINT32 outCh_ = 2;
    X3DAUDIO_LISTENER lis_{};
    X3DAUDIO_CONE cone_{};
    std::unordered_map<uint64_t, Src> src_;

    void placeLocked(Live& v) {
        IXAudio2SourceVoice* sv = v.sv;
        // pleine voix jusqu'a 3 m, moitie vers 10 m, a peine audible a 35 m, muet a 50 m
        static X3DAUDIO_DISTANCE_CURVE_POINT volPts[] = {{0.f, 1.f}, {0.06f, 1.f}, {0.2f, 0.55f}, {0.45f, 0.2f}, {0.75f, 0.05f}, {1.f, 0.f}};
        static X3DAUDIO_DISTANCE_CURVE volCurve{volPts, UINT32(std::size(volPts))};
        const auto it = src_.find(v.tag);
        if (!hasLis_ || it == src_.end()) return;  // position encore inconnue : au centre
        X3DAUDIO_EMITTER e{};
        e.OrientFront = {0, 0, 1};
        e.OrientTop = {0, 1, 0};
        const Src& s = it->second;
        e.Position = s.pos;
        e.ChannelCount = 1;
        e.CurveDistanceScaler = kHear * (s.range > 0.1f ? s.range : 0.1f);
        e.pVolumeCurve = &volCurve;
        e.InnerRadius = 0.5f;  // colle au joueur : des deux cotes
        e.InnerRadiusAngle = X3DAUDIO_PI / 4.f;
        float m[8] = {};
        X3DAUDIO_DSP_SETTINGS dsp{};
        dsp.SrcChannelCount = 1;
        dsp.DstChannelCount = outCh_;
        dsp.pMatrixCoefficients = m;
        X3DAudioCalculate(x3d_, &lis_, &e, X3DAUDIO_CALCULATE_MATRIX, &dsp);
        for (UINT32 i = 0; i < outCh_; ++i) m[i] *= s.gain;  // cri / chuchotement (le volume general reste sur la voix)
        sv->SetOutputMatrix(mv_, 1, outCh_, m);
    }
    void reapLocked() {
        for (size_t i = 0; i < live_.size();) {
            XAUDIO2_VOICE_STATE st{};
            live_[i].sv->GetState(&st);
            if (st.BuffersQueued == 0) {
                live_[i].sv->DestroyVoice();
                live_.erase(live_.begin() + long(i));
            } else {
                ++i;
            }
        }
    }
    void closeLocked() {
        for (auto& v : live_) v.sv->DestroyVoice();
        live_.clear();
        src_.clear();
        hasLis_ = false;
        if (mv_) mv_->DestroyVoice(), mv_ = nullptr;
        release(xa_);
    }
};

}  // namespace lv
