#include "../plugin/Includes/ExpansionSpecies.hpp"

constexpr bool checkPool(bool extended) {
    const unsigned count = OWE::ExpansionSpeciesCount(extended);
    if (count != (extended ? 1024u : 807u))
        return false;
    for (unsigned i = 0; i < count; ++i) {
        uint16_t species = 0;
        uint8_t form = 255;
        if (!OWE::ExpansionSpeciesAt(extended, i, species, form) || form != 0)
            return false;
        const unsigned expected = (i + 1 == 1024u) ? 1025u : i + 1;
        if (species != expected)
            return false;
    }
    uint16_t species = 77;
    uint8_t form = 2;
    return !OWE::ExpansionSpeciesAt(extended, count, species, form)
        && !OWE::ExpansionSpeciesAt(extended, ~0u, species, form)
        && species == 77 && form == 2;
}

static_assert(checkPool(false), "classic base-form pool");
static_assert(checkPool(true), "Expansion 1.42 / Dynamic Randomizer v0.2 base-form pool");
