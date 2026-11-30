#pragma once
#include "GameOffsets.hpp"
#include "Owe.hpp"

namespace OWE {

// Each fingerprint covers consecutive little-endian ARM words.
struct ExpectedCode {
    u32 Offsets::*offset;
    u32 fingerprint;
    const char *label;
};
#define OWE_SIGNATURE(field, value) {&Offsets::field, value, #field}

static constexpr ExpectedCode kExpansionStatic[] = {
    OWE_SIGNATURE(RoManager_StartModule, 0xB3C5A81Eu),
    OWE_SIGNATURE(GameManager_GetInstance, 0x833BD995u),
    OWE_SIGNATURE(Heap_CreateHeap, 0x074F60F4u),
    OWE_SIGNATURE(Heap_DeleteHeap, 0x656B7EFCu),
    OWE_SIGNATURE(Heap_CreateFromBuffer, 0xDAE0D58Fu),
    OWE_SIGNATURE(Heap_GetHeapByHeapId, 0x4F50069Fu),
    OWE_SIGNATURE(BaseModel_GetPosition, 0x81BABAB5u),
    OWE_SIGNATURE(BaseModel_SetPositionF, 0x4AA04890u),
    OWE_SIGNATURE(BaseModel_SetRotationF, 0x2DEED5E4u),
    OWE_SIGNATURE(BaseModel_SetScaleF, 0x4AA04890u),
    OWE_SIGNATURE(BaseModel_SetVisible, 0xE4A2AC92u),
    OWE_SIGNATURE(PokeModel_ChangeAnimation, 0xD1D14074u),
    OWE_SIGNATURE(GetAlolaTimeZone, 0xD66BAFAFu),
    OWE_SIGNATURE(MyItem_GetItemNum, 0x653A9C91u),
    OWE_SIGNATURE(PokeSet_SetupMons, 0xE4D2A88Bu),
    OWE_SIGNATURE(PokeSet_SelectSlots, 0xCA66FFBEu),
    OWE_SIGNATURE(InitialSpec_Normalize, 0xD7CE63F0u),
    OWE_SIGNATURE(nngxGetPhysicalAddr, 0x98953887u),
    OWE_SIGNATURE(Core_IsRare, 0xDE29B023u),
    OWE_SIGNATURE(Core_BeginAccess, 0x7969B023u),
    OWE_SIGNATURE(Core_GetBlockA, 0x09D0466Fu),
    OWE_SIGNATURE(Core_EndAccess, 0xFE601983u),
    OWE_SIGNATURE(RoManager_DisposeModule, 0xBC98781Eu),
    OWE_SIGNATURE(BinLinker_GetDataMax, 0x306F47B7u),
    OWE_SIGNATURE(BinLinker_GetData, 0x91F457B7u),
    OWE_SIGNATURE(Attribute_IsGrass, 0xF54497FAu),
    OWE_SIGNATURE(PokeModel_CanDelete, 0xCBF54768u),
    OWE_SIGNATURE(PokeModelSystem_CreatePokeModelHeap, 0x8AC34AF4u),
    OWE_SIGNATURE(PokeModel_IsAvailableAnimation, 0xD57891B3u),
    OWE_SIGNATURE(Sound_PlayVoice, 0x8E07FE1Eu),
    OWE_SIGNATURE(Sound_ChangeVoiceVolume, 0xBBDA70F4u),
    OWE_SIGNATURE(PokeModel_GetMotionCollision, 0x06969ED8u),
    OWE_SIGNATURE(Sound_ChangeVoicePitch, 0x3165712Du),
    OWE_SIGNATURE(Sound_IsVoiceFinished, 0x3821C03Fu),
    OWE_SIGNATURE(SceneRenderPath_SetCamera, 0x11D05307u),
    OWE_SIGNATURE(PokeIcon_GetIndex, 0x6E8C64F8u),
    OWE_SIGNATURE(PokeParty_GetMemberCount, 0x139DAE51u),
    OWE_SIGNATURE(PokeParty_GetMember, 0xAA1E1CC2u),
    OWE_SIGNATURE(Core_IsNull, 0x7DFBD7A2u),
    OWE_SIGNATURE(Core_IsEgg, 0xDE29B023u),
    OWE_SIGNATURE(PokeTool_GetSimpleParam, 0x4DDBD174u),
    OWE_SIGNATURE(EventWork_CheckEventFlag, 0x19D4E6A6u),
    OWE_SIGNATURE(BinLinker_GetDataSize, 0x0D72DCEDu),
};

static constexpr ExpectedCode kExpansionField[] = {
    OWE_SIGNATURE(FR_EncountCheck, 0x940A2F43u),
    OWE_SIGNATURE(FR_EventCheckFrame, 0xDA29A9D7u),
    OWE_SIGNATURE(FR_Raycast, 0x099F17AAu),
    OWE_SIGNATURE(FR_TMF_Initialize, 0xAD0955EFu),
    OWE_SIGNATURE(FR_TMF_IsInitialized, 0x00B0F7B7u),
    OWE_SIGNATURE(FR_TMF_CreateHeapPool, 0x2A16909Bu),
    OWE_SIGNATURE(FR_TMF_CreateModel, 0xCC3D5FADu),
    OWE_SIGNATURE(FR_TMF_DeleteModel, 0xDE4065BAu),
    OWE_SIGNATURE(FR_TMF_TermRequest, 0x0F8355EFu),
    OWE_SIGNATURE(FR_TMF_IsTermDone, 0x9BD0F624u),
    OWE_SIGNATURE(FR_TMF_TermFinal, 0xEA29C307u),
    OWE_SIGNATURE(FR_TM_IsLoaded, 0xAC949A13u),
    OWE_SIGNATURE(FR_TM_Setup, 0xCA2990A7u),
    OWE_SIGNATURE(FR_TM_SetAmbient, 0x9D876117u),
    OWE_SIGNATURE(FR_TM_SetVisible, 0x1A3CF3FBu),
    OWE_SIGNATURE(FR_TMF_Destructor, 0xA5A02C67u),
};

#undef OWE_SIGNATURE

static bool MatchWords(u32 address, unsigned count, u32 expected, const char *label) {
    u32 hash = 2166136261u;
    for (unsigned i = 0; i < count; ++i) {
        u32 word = 0;
        if (!CTRPluginFramework::Process::Read32(address + 4 * i, word)) {
            Log("Cannot read %s at %08lX", label, address + 4 * i);
            return false;
        }
        hash = (hash ^ word) * 16777619u;
    }
    if (hash == expected) return true;
    Log("Incompatible %s at %08lX (fingerprint %08lX)", label, address, hash);
    return false;
}

template <unsigned N>
static bool MatchExpansionCode(const ExpectedCode (&entries)[N], u32 base) {
    for (const auto &entry : entries) {
        u32 address = base + (kUSUM_Expansion_1_0.*(entry.offset));
        if (!MatchWords(address, 3, entry.fingerprint, entry.label)) return false;
    }
    return true;
}

static bool MatchV02() {
    return MatchWords(0x003A7328, 1, 0x0ACA7A7Bu, "v0.2 encounter branch")
        && MatchWords(0x005B9A20, 15, 0x99A694C9u, "v0.2 species selection")
        && MatchWords(0x00393D28, 20, 0x47D34E24u, "search area, table and flag")
        && MatchWords(0x00393DC4, 16, 0x89759773u, "search encounter chance");
}

static bool MatchBattleLayout() {
    return MatchWords(0x003A73A0, 15, 0xA10CB872u, "normal encounter slot count and stride")
        && MatchWords(0x003A7064, 5, 0x4AA6B221u, "native empty slot check")
        && MatchWords(0x004BAD6C, 11, 0xD0E1711Fu, "encounter identity transfer")
        && MatchWords(0x004BADE8, 22, 0xDFDD11DFu, "encounter shiny mode")
        && MatchWords(0x00320620, 18, 0xF3257E97u, "PID normalization");
}

} // namespace OWE
