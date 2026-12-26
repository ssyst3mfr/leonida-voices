#pragma once
// Which way the camera looks, for the voices in space. The game gives its angles in radians (1.0.2.1); this is checked all the time against
// the camera -> player direction and corrects itself. It used to be decided once, sometimes on the loading screen: a wrong guess there
// left every voice on the same side for the whole session.
#include <algorithm>
#include <cmath>

namespace camdir {
inline float gap(float a, float b) {
    const float d = std::fmod(std::fabs(a - b), 6.2831853f);
    return d > 3.14159265f ? 6.2831853f - d : d;
}
struct Unit {
    bool degrees = false;
    int votes = 0;  // > 0: degrees, < 0: radians
    // One frame of normal play. toMe: camera -> player direction (radians), away: their distance on the ground. True when the unit changes.
    bool see(float rx, float rz, float toMe, float away) {
        if (!std::isfinite(rx) || !std::isfinite(rz) || away < 1.2f || away > 12.f) return false;
        const float rad = gap(rz, toMe), deg = gap(rz * 0.01745329f, toMe);
        if (std::fabs(rx) > 6.5f || std::fabs(rz) > 6.5f || (deg < 0.6f && rad > 1.2f)) votes = std::min(votes + 1, 120);
        else if (rad < 0.6f && deg > 1.2f) votes = std::max(votes - 1, -120);
        const bool now = votes >= 60 ? true : votes <= -60 ? false : degrees;
        if (now == degrees) return false;
        degrees = now;
        return true;
    }
    float radians(float a) const { return degrees ? a * 0.01745329f : a; }
};
// Front and up of the ears, in the game's axes.
inline void ears(float yaw, float pitch, float (&f)[3], float (&u)[3]) {
    f[0] = -std::sin(yaw) * std::cos(pitch), f[1] = std::cos(yaw) * std::cos(pitch), f[2] = std::sin(pitch);
    const float r[2] = {std::cos(yaw), std::sin(yaw)};
    u[0] = r[1] * f[2], u[1] = -r[0] * f[2], u[2] = r[0] * f[1] - r[1] * f[0];
}
}  // namespace camdir
