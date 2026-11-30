#pragma once

#include <3ds/types.h>

namespace OWE {

struct Offsets;

// Retail PokeTool::SimpleParam, including sex and personality-dependent appearance.
struct SimpleParam {
    u16 mons;
    u8 form, sex, rare, egg, pad[2];
    u32 perRand;
};
static_assert(sizeof(SimpleParam) == 12, "USUM model identity layout");

bool ReadPartyLead(const Offsets &offsets, const void *manager, SimpleParam &out);

inline bool SameAppearance(const SimpleParam &a, const SimpleParam &b) {
    return a.mons == b.mons && a.form == b.form && a.sex == b.sex
        && a.rare == b.rare && a.perRand == b.perRand;
}

} // namespace OWE
