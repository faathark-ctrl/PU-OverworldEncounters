#pragma once

#include <cstddef>
#include <cstdint>

namespace OWE {

constexpr uint32_t SearchWord(const uint8_t *p) {
    return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}

// Asset 19 is itself a BinLinker archive. File 0 contains the records used by
// PokemonSearch::DataAccessor::IsSearchBattleCall. Check eligibility without taking
// its RNG roll, so a visible replacement never consumes a possible search encounter.
template<class CheckFlag>
constexpr bool OrdinaryGrassAllowed(const uint8_t *archive, size_t size, uint16_t zone, uint32_t table, CheckFlag flagSet) {
    if (!archive || size < 12) return false;
    const unsigned files = archive[2] | (unsigned(archive[3]) << 8);
    const uint32_t start = SearchWord(archive + 4);
    const uint32_t end = SearchWord(archive + 8);
    if (!files || start < 4u + 4u * (files + 1u) || start > end || end > size || end - start < 4)
        return false;
    const uint32_t count = SearchWord(archive + start);
    constexpr unsigned stride = 20;
    if (count > (end - start - 4) / stride) return false;
    const uint8_t *entry = archive + start + 4;
    for (uint32_t i = 0; i < count; ++i, entry += stride) {
        if ((entry[2] | (unsigned(entry[3]) << 8)) != zone || SearchWord(entry + 4) != table)
            continue;
        const uint16_t flag = uint16_t(entry[8] | (unsigned(entry[9]) << 8));
        if (flag < 0x4000 && flagSet(flag)) return entry[17] == 0;
    }
    return true;
}

} // namespace OWE
