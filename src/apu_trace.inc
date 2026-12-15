// XApu ABI from VODKA (skuza-oss/vodka, crates/larp-hle/src/modules/apu.rs).
// Audio threads only count packets. No PCM, addresses or dialogue in the log.
namespace apuTrace {
using Send = HRESULT (WINAPI*)(void*, const void*, uintptr_t);
using Receive = HRESULT (WINAPI*)(void*, void*);
Send sendOriginal = nullptr;
Receive receiveOriginal = nullptr;
std::atomic<bool> enabled{false};
struct Stats {
    std::atomic<unsigned> start{0}, stop{0}, reset{0}, packets{0}, results{0}, channels{0}, frames{0};
};
Stats streams[512];
std::atomic<unsigned> overflow{0};
unsigned field(const void* data, size_t offset) {
    unsigned v;
    memcpy(&v, static_cast<const unsigned char*>(data) + offset, sizeof(v));
    return v;
}
Stats* stream(unsigned id) {
    if (id < 512) return &streams[id];
    ++overflow;
    return nullptr;
}
HRESULT WINAPI send(void* handle, const void* cmd, uintptr_t flags) {
    if (cmd && enabled.load(std::memory_order_relaxed)) {
        if (auto* s = stream(field(cmd, 4))) {
            switch (field(cmd, 0)) {
            case 1: s->channels = field(cmd, 24); ++s->start; break;
            case 2: ++s->stop; break;
            case 3: s->frames = field(cmd, 36); ++s->packets; break;
            case 5: ++s->reset; break;
            }
        }
    }
    return sendOriginal(handle, cmd, flags);
}
HRESULT WINAPI receive(void* handle, void* result) {
    HRESULT hr = receiveOriginal(handle, result);
    if (hr == S_OK && result && enabled.load(std::memory_order_relaxed) && field(result, 0) == 3)
        if (auto* s = stream(field(result, 4))) ++s->results;
    return hr;
}
bool install() {
    auto* base = reinterpret_cast<unsigned char*>(gameModule());
    if (!base) return false;
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    if (nt->FileHeader.TimeDateStamp != 0x6af783d4 || nt->OptionalHeader.SizeOfImage < 0x6794160 ||
        !codeMatches(base + 0x5f40120, "ff 25 22 40 85 00") ||
        !codeMatches(base + 0x5f40140, "ff 25 12 40 85 00")) return false;
    auto** rx = reinterpret_cast<void**>(base + 0x6794148);
    auto** tx = reinterpret_cast<void**>(base + 0x6794158);
    if (!*rx || !*tx) return false;
    DWORD old;
    if (!VirtualProtect(rx, 24, PAGE_READWRITE, &old)) return false;
    sendOriginal = reinterpret_cast<Send>(*tx);
    receiveOriginal = reinterpret_cast<Receive>(*rx);
    auto swap = [](void** slot, void* expected, void* replacement) {
        return InterlockedCompareExchangePointer(slot, replacement, expected) == expected;
    };
    void* a = reinterpret_cast<void*>(sendOriginal);
    void* b = reinterpret_cast<void*>(receiveOriginal);
    bool ok = swap(tx, a, reinterpret_cast<void*>(&send));
    if (ok && !swap(rx, b, reinterpret_cast<void*>(&receive))) {
        swap(tx, reinterpret_cast<void*>(&send), a);
        ok = false;
    }
    VirtualProtect(rx, 24, old, &old);
    return ok;
}
void mark(uint64_t tag) {
    if (enabled) logf("XApu t=%llu replique PNJ=%llu", GetTickCount64(), tag);
}
void tick() {
    static uint64_t next = 0, end = 0;
    if (!enabled) return;
    static const bool installed = install();
    if (!installed) {
        enabled = false;
        logf("XApu : diagnostic indisponible");
        return;
    }
    const auto t = GetTickCount64();
    if (!end) {
        end = t + 60000;
        logf("XApu t=%llu diagnostic 60 s", t);
    }
    if (t < next) return;
    next = t + 250;
    for (unsigned i = 0; i < 512; ++i) {
        auto& s = streams[i];
        unsigned a = s.start.exchange(0), b = s.stop.exchange(0), r = s.reset.exchange(0);
        unsigned p = s.packets.exchange(0), q = s.results.exchange(0);
        if (a || b || r || p || q)
            logf("XApu t=%llu flux=%u debut=%u fin=%u reset=%u canaux=%u envois=%u retours=%u trames=%u",
                 t, i, a, b, r, s.channels.load(), p, q, s.frames.load());
    }
    if (auto n = overflow.exchange(0)) logf("XApu hors plage=%u", n);
    if (t >= end) {
        enabled = false;
        end = 0;
        logf("XApu fin diagnostic");
    }
}
}
