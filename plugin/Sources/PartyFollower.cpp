// Ultra Moon party access based on Aqua's Gen-VII-Follower-Pokemon (MIT),
// commit 354a1e1809c400dc1387d70eb7d22b0d44bbca45, GameAbi.hpp,
// RuntimePartyModels.inl and the ultra_moon_1_0 retail profile.
#include <3ds.h>
#include <CTRPluginFramework.hpp>
#include "GameOffsets.hpp"
#include "PartyFollower.hpp"

namespace OWE {

bool ReadPartyLead(const Offsets &offsets, const void *manager, SimpleParam &out) {
    using CTRPluginFramework::Process;
    u32 data = 0, party = 0;
    if (!manager || !Process::Read32(reinterpret_cast<u32>(manager) + 0x24, data)
        || !data || !Process::Read32(data + 0x0c, party) || !party
        || !Process::CheckAddress(party, MEMPERM_READ))
        return false;

    const auto countMembers = reinterpret_cast<u32 (*)(const void *)>(offsets.PokeParty_GetMemberCount);
    const auto getMember = reinterpret_cast<const void *(*)(const void *, u32)>(offsets.PokeParty_GetMember);
    const auto isNull = reinterpret_cast<bool (*)(const void *)>(offsets.Core_IsNull);
    const auto isEgg = reinterpret_cast<bool (*)(const void *, int)>(offsets.Core_IsEgg);
    const auto readIdentity = reinterpret_cast<void (*)(SimpleParam *, const void *)>(offsets.PokeTool_GetSimpleParam);
    const void *roster = reinterpret_cast<const void *>(party);
    const u32 count = countMembers(roster);
    if (count > 6) return false;
    for (u32 slot = 0; slot < count; ++slot) {
        const void *member = getMember(roster, slot);
        if (!member || !Process::CheckAddress(reinterpret_cast<u32>(member), MEMPERM_READ)
            || isNull(member) || isEgg(member, 2)) // CHECK_BOTH_EGG from the retail ABI
            continue;
        SimpleParam identity{};
        readIdentity(&identity, member);
        if (!identity.mons || identity.mons > 1025 || identity.egg || identity.sex > 2)
            return false;
        out = identity;
        return true;
    }
    return false;
}

} // namespace OWE
