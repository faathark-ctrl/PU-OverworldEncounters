#pragma once
#include <stdint.h>

namespace OWE {

struct EncounterIdentity {
    uint16_t species;
    uint8_t form, level;
    bool shiny;
};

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
    original(&chosen);
    entry[0] = static_cast<uint8_t>(touch->species);
    entry[1] = static_cast<uint8_t>(touch->species >> 8);
    entry[4] = touch->level;
    entry[5] = touch->form;
    // The v1.0 wild builder converts these modes to a guaranteed shiny/ordinary PID.
    entry[6] = touch->shiny ? 1 : 2;
    if (*maxLevel < touch->level) *maxLevel = touch->level;
}

} // namespace OWE
