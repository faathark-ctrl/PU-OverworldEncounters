#include "../plugin/Includes/EncounterIdentity.hpp"

constexpr bool checkSetup(bool touching, bool primary, bool shiny, uint32_t initialMax) {
    OWE::EncounterIdentity visible{1025, 3, 64, shiny};
    uint8_t entries[88]{};
    uint8_t *entry = entries + (primary ? 0 : 44);
    uint32_t maxLevel = initialMax;
    uint16_t slot = 25;
    unsigned calls = 0;
    uint16_t observedSlot = 0;
    OWE::SetupEncounterEntry(touching ? &visible : nullptr, entries, entry, &maxLevel, &slot,
        [&](uint16_t *actual) {
            ++calls;
            observedSlot = *actual;
            if (touching && primary) maxLevel = 100; // a level modifier on the temporary roll
            entry[0] = 55; // simulate v0.2 selecting a different species
            entry[4] = 10;
            entry[5] = 0;
            entry[6] = 0;
        });
    if (calls != 1 || slot != 25) return false;
    bool selected = touching && primary;
    if (observedSlot != (selected ? (1025 | (3 << 11)) : 25)) return false;
    if (maxLevel != (selected && initialMax < visible.level ? visible.level : initialMax)) return false;
    for (unsigned i = 0; i < sizeof(entries); ++i) {
        uint8_t expected = 0;
        if (entries + i == entry) expected = selected ? 1 : 55;
        if (entries + i == entry + 1) expected = selected ? 4 : 0;
        if (entries + i == entry + 4) expected = selected ? 64 : 10;
        if (entries + i == entry + 5) expected = selected ? 3 : 0;
        if (entries + i == entry + 6 && selected) expected = shiny ? 1 : 2;
        if (entries[i] != expected) return false;
    }
    return true;
}

static_assert(checkSetup(true, true, true, 20), "shiny primary and level increase");
static_assert(checkSetup(true, true, false, 90), "ordinary primary and preserved maximum");
static_assert(checkSetup(true, false, true, 20), "additional opponents use the game's setup");
static_assert(checkSetup(false, true, true, 20), "normal encounter retains v0.2 roll");

constexpr bool checkTouchSlots() {
    uint32_t area[10]{}, slots[10]{};
    for (unsigned i = 0; i < 10; ++i)
        area[i] = (i << 16) | (i % 2 ? 25u : 0u);
    OWE::MakeTouchSlots(area, slots, {1025, 3, 15, true});
    for (unsigned i = 0; i < 10; ++i) {
        if (slots[i] != ((i << 16) | (3u << 11) | 1025u)) return false;
        if (area[i] != ((i << 16) | (i % 2 ? 25u : 0u))) return false;
    }
    return true;
}
static_assert(checkTouchSlots(), "an empty or edited static slot still produces the visible species");
