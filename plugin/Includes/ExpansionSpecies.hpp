#pragma once

#include <stdint.h>

namespace OWE {

// Base-form records audited by tools/check_expansion_assets.py against 1.42.
// Dynamic Randomizer v0.2 omits Terapagos (1024) from its encounter pool.
constexpr unsigned ExpansionSpeciesCount(bool extended) {
    return extended ? 1024u : 807u;
}

constexpr bool ExpansionSpeciesAt(bool extended, unsigned index, uint16_t &species, uint8_t &form) {
    if (index >= ExpansionSpeciesCount(extended))
        return false;
    species = static_cast<uint16_t>(index == 1023u ? 1025u : index + 1u);
    form = 0;
    return true;
}

} // namespace OWE
