#pragma once

#include <cmath>

namespace OWE {

struct FollowerPoint {
    float x, y, z;
};

class FollowerTrail {
public:
    void Reset() {
        newest = 0;
        count = 0;
        residual = 0;
    }

    bool Update(FollowerPoint player, FollowerPoint &target) {
        if (!std::isfinite(player.x) || !std::isfinite(player.y) || !std::isfinite(player.z)) {
            Reset();
            return false;
        }

        if (count == 0) {
            Start(player);
            return false;
        }

        const float dx = player.x - previous.x;
        const float dy = player.y - previous.y;
        const float dz = player.z - previous.z;
        const float squared = dx * dx + dy * dy + dz * dz;
        // A walking player advances about four units per frame in the field.
        if (squared > 120.0f * 120.0f || std::fabs(dy) > 40.0f) {
            Start(player);
            return false;
        }
        if (squared > 0) {
            const float distance = std::sqrt(squared);
            float next = kSpacing - residual;
            residual += distance;
            while (residual >= kSpacing) {
                newest = (newest + 1) % kCapacity;
                samples[newest] = Interpolate(previous, player, next / distance);
                if (count < kCapacity) ++count;
                residual -= kSpacing;
                next += kSpacing;
            }
            previous = player;
        }

        if (count <= kGapSamples) return false;
        const unsigned first = (newest + kCapacity - kGapSamples) % kCapacity;
        target = Interpolate(samples[first], samples[(first + 1) % kCapacity], residual / kSpacing);
        return true;
    }

private:
    // Regular samples by distance keep the follower 70 units back regardless of walk speed.
    static constexpr float kSpacing = 5.0f;
    static constexpr unsigned kGapSamples = 14;
    static constexpr unsigned kCapacity = 16;
    FollowerPoint samples[kCapacity]{};
    FollowerPoint previous{};
    unsigned newest = 0;
    unsigned count = 0;
    float residual = 0;

    void Start(FollowerPoint player) {
        newest = 0;
        count = 1;
        residual = 0;
        samples[0] = previous = player;
    }

    static FollowerPoint Interpolate(FollowerPoint a, FollowerPoint b, float t) {
        return {a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t};
    }
};

} // namespace OWE
