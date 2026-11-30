#include "../plugin/Includes/FollowerTrail.hpp"
#include <cassert>
#include <limits>

using OWE::FollowerPoint;
using OWE::FollowerTrail;

static bool Near(float a, float b) { return std::fabs(a - b) < 0.01f; }

int main() {
    FollowerTrail trail;
    FollowerPoint target{};
    assert(!trail.Update({0, 0, 0}, target));
    for (int i = 1; i < 70; ++i)
        assert(!trail.Update({static_cast<float>(i), 0, 0}, target));
    for (int i = 70; i <= 1000; ++i) {
        assert(trail.Update({static_cast<float>(i), 0, 0}, target));
        assert(Near(target.x, i - 70.0f));
    }

    for (int i = 1; i <= 100; ++i) {
        assert(trail.Update({1000, 0, static_cast<float>(i)}, target));
        assert(Near(target.x, i <= 70 ? 930.0f + i : 1000.0f));
        assert(Near(target.z, i <= 70 ? 0.0f : i - 70.0f));
    }
    for (int i = 0; i < 50; ++i) {
        assert(trail.Update({1000, 0, 100}, target));
        assert(Near(target.x, 1000) && Near(target.y, 0) && Near(target.z, 30));
    }

    // A map transition and a vertical jump both discard the previous path.
    assert(!trail.Update({2000, 0, 0}, target));
    assert(!trail.Update({2010, 0, 0}, target));
    assert(!trail.Update({2010, 60, 0}, target));
    assert(!trail.Update({2075, 60, 0}, target));
    assert(trail.Update({2085, 60, 0}, target));
    assert(Near(target.x, 2015) && Near(target.y, 60));

    trail.Reset();
    assert(!trail.Update({0, 0, 0}, target));
    for (int i = 1; i <= 30; ++i) {
        const bool ready = trail.Update({i * 3.0f, i * 4.0f, 0}, target);
        assert(ready == (i >= 14));
        if (ready) assert(Near(target.x, (i - 14) * 3.0f) && Near(target.y, (i - 14) * 4.0f));
    }
    assert(!trail.Update({0, std::numeric_limits<float>::quiet_NaN(), 0}, target));
    assert(!trail.Update({0, 0, 0}, target));
    assert(!trail.Update({std::numeric_limits<float>::infinity(), 0, 0}, target));
    assert(!trail.Update({90, 0, 0}, target));
}
