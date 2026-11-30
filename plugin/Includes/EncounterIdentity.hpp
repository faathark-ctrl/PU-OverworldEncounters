#pragma once
#include <stdint.h>

namespace OWE {

struct EncounterIdentity {
    uint16_t species;
    uint8_t form, level;
    bool shiny;
};

// The normal constructor reads ten four-byte slots, and rejects a zero species
// before it calls SetupMons. Only the low halfword stores the species/form.
constexpr void MakeTouchSlots(const uint32_t *area, uint32_t (&slots)[10], const EncounterIdentity &touch) {
    const uint32_t packed = touch.species | (uint32_t(touch.form) << 11);
    for (unsigned i = 0; i < 10; ++i)
        slots[i] = (area[i] & 0xFFFF0000u) | packed;
}

// v0.2 may roll a new species inside setup. Pass the visible identity into
// setup and restore it afterward for the primary opponent of a touch battle.
template <typename Setup>
constexpr void SetupEncounterEntry(const EncounterIdentity *touch, void *pokeSet, uint8_t *entry,
                                   uint32_t *maxLevel, uint16_t *slot, Setup original) {
    if (!touch || !entry || entry != pokeSet || !maxLevel || !slot) {
        original(slot);
        return;
    }
    uint16_t chosen = static_cast<uint16_t>(touch->species | (touch->form << 11));
    uint32_t previousMax = *maxLevel;
    original(&chosen);
    entry[0] = static_cast<uint8_t>(touch->species);
    entry[1] = static_cast<uint8_t>(touch->species >> 8);
    entry[4] = touch->level;
    entry[5] = touch->form;
    // The v1.0 wild builder converts these modes to a guaranteed shiny/ordinary PID.
    entry[6] = touch->shiny ? 1 : 2;
    *maxLevel = previousMax < touch->level ? touch->level : previousMax;
}

} // namespace OWE
