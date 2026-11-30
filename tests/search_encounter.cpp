#include "../plugin/Includes/SearchEncounter.hpp"

constexpr bool CheckSearchRecords() {
    uint8_t archive[56]{};
    archive[2] = 1;
    archive[4] = 12;
    archive[8] = sizeof(archive);
    archive[12] = 2;
    for (unsigned index = 16; index <= 36; index += 20) {
        archive[index + 2] = 9;
        archive[index + 4] = 3;
        archive[index + 8] = 42;
        archive[index + 17] = 25;
    }
    auto flag = [](uint16_t id) { return id == 42; };
    auto allowed = [&] { return OWE::OrdinaryGrassAllowed(archive, sizeof(archive), 9, 3, flag); };
    if (allowed() || !OWE::OrdinaryGrassAllowed(archive, sizeof(archive), 9, 7, flag)) return false;
    archive[16 + 17] = 0; // Native lookup stops at the first active matching record.
    if (!allowed()) return false;
    archive[16 + 8] = 43;
    if (allowed()) return false;
    archive[36 + 8] = 43;
    if (!allowed()) return false;
    archive[12] = 3;
    return !allowed() && !OWE::OrdinaryGrassAllowed(nullptr, 0, 9, 3, flag);
}

static_assert(CheckSearchRecords(), "Native search encounter must keep precedence in its active zone and table");
