// Version-specific addresses for Pokemon Ultra Sun / Ultra Moon.
//
// HOW THESE WERE FOUND (see docs/RE_NOTES.md for the full method):
//  * code.bin ("static") functions: exported by name in romfs:/static.crs
//    (4916 mangled C++ symbols).  Unnamed static functions were located by
//    disassembly next to the named ones, then matched between versions with
//    a masked byte pattern (tools/pmatch.py).
//  * FieldRo.cro functions: offsets are relative to the start of the CRO file
//    image in memory.  FieldRo is loaded at a runtime address; we recover it
//    from a code.bin import stub that RO patches with an absolute FieldRo
//    address (see FieldRoBase()).
#pragma once
#include <3ds/types.h>

namespace OWE {

struct Offsets {
    const char *name;
    // ---- code.bin (absolute addresses) ----
    u32 GameManager_GetInstance;     // gfl2::base::SingletonAccessor<GameSys::GameManager>::GetInstance()
    u32 Heap_CreateHeap;             // gfl2::heap::Manager::CreateHeap(parent, id, size, type, bool, name)
    u32 Heap_DeleteHeap;             // gfl2::heap::Manager::DeleteHeap(heap)
    u32 Heap_CreateFromBuffer;       // unnamed: create a gfl2 heap inside a raw buffer (buf, id, size, type, 0, 0)
    u32 Heap_GetHeapByHeapId;        // gfl2::heap::Manager::GetHeapByHeapId(int)
    u32 BaseModel_GetPosition;       // poke_3d::model::BaseModel::GetPosition() const -> Vector3*
    u32 BaseModel_SetPositionF;      // BaseModel::SetPosition(float,float,float)
    u32 BaseModel_SetRotationF;      // BaseModel::SetRotation(float,float,float,order)
    u32 BaseModel_SetScaleF;         // BaseModel::SetScale(float,float,float)
    u32 BaseModel_SetVisible;        // BaseModel::SetVisible(int)
    u32 PokeModel_ChangeAnimation;   // PokeTool::PokeModel::ChangeAnimation(MODEL_ANIME, bool)
    u32 GetAlolaTimeZone;            // Field::EvTime::GetAlolaTimeZone(GameData const*)
    u32 MyItem_GetItemNum;           // Savedata::MyItem::GetItemNum(u16) const
    u32 PokeSet_SetupMons;           // unnamed: fills one PokeSet entry (species/level/form) from a slot
    u32 PokeSet_SelectSlots;         // selects a four-byte slot and calls SetupMons
    u32 InitialSpec_Normalize;       // unnamed pml: resolves random PID / shiny mode of an InitialSpec
    u32 nngxGetPhysicalAddr;         // nngxGetPhysicalAddr(va) -> pa (0 if outside the device block)
    u32 Core_IsRare;                 // pml::pokepara::CoreParam::IsRare() const
    u32 Core_BeginAccess;            // unnamed: core data decode before field access (used by SetID)
    u32 Core_GetBlockA;              // unnamed: (coreData, writable) -> block with +4 ID, +0x10 PID
    u32 Core_EndAccess;              // unnamed: re-encode / checksum after write
    u32 RoManager_DisposeModule;     // gfl2::ro::RoManager::DisposeModule(nn::ro::Module*)
    u32 BinLinker_GetDataMax;        // gfl2::fs::BinLinkerAccessor::GetDataMax() const
    u32 BinLinker_GetData;           // gfl2::fs::BinLinkerAccessor::GetData(u32) const
    u32 Attribute_IsGrass;           // Field::Attribute::IsGrass(u32 attr)
    u32 Static_FieldRoStubWord;      // code.bin word patched by RO with FieldRo+FR_StubTarget
    // ---- FieldRo.cro (offsets from CRO image start) ----
    u32 FR_StubTarget;               // FieldRo offset that Static_FieldRoStubWord points at
    u32 FR_EncountCheck;             // Field encounter step check (this, force, encDataIdx, r3) -> bool
    u32 FR_EventCheckFrame;          // per-frame field event check (this)
    u32 FR_Raycast;                  // collision raycast (root, Vector4* from, Vector4* to, RayOut*) -> bool
    u32 FR_TMF_Initialize;           // TrialModelFactory: init system (fac, heap, heap, 1, 1)
    u32 FR_TMF_IsInitialized;        // (fac) -> bool
    u32 FR_TMF_CreateHeapPool;       // (fac, heap, 0, 0, 1)
    u32 FR_TMF_CreateModel;          // (fac, heap, SimpleParam*, SetupOption*) -> FieldTrialModel*
    u32 FR_TMF_DeleteModel;          // (fac, model)
    u32 FR_TMF_TermRequest;          // (fac)  start terminating the model system
    u32 FR_TMF_IsTermDone;           // (fac) -> bool
    u32 FR_TMF_TermFinal;            // (fac)
    u32 PokeModel_CanDelete;         // PokeTool::PokeModel::CanDelete() (code.bin)
    u32 PokeModelSystem_CreatePokeModelHeap; // PokeTool::PokeModelSystem::CreatePokeModelHeap(heap, HeapOption*)
    u32 FR_TM_IsLoaded;              // FieldTrialModel: (model) -> bool
    u32 FR_TM_Setup;                 // FieldTrialModel: (model)   create render instance
    u32 FR_TM_SetAmbient;            // FieldTrialModel: (model, int)
    u32 FR_TM_SetVisible;            // FieldTrialModel display on/off (model, bool)
    u32 PokeModel_IsAvailableAnimation; // PokeTool::PokeModel::IsAvailableAnimation(MODEL_ANIME) (code.bin)
    u32 FR_TMF_Destructor;           // FieldRo: TrialModelFactory destructor (asserts if still running)
    u32 Sound_PlayVoice;             // Sound::PlayVoice(u8 channel, MonsNo, u8 form, VoiceType, int, u32)
    u32 Sound_ChangeVoiceVolume;     // Sound::ChangeVoiceVolume(u8 channel, float, u32 frames)
    u32 Sound_VoiceTable;            // voice player table; +4 = channel count (checked by Sound::*Voice*)
    u32 PokeModel_GetMotionCollision; // PokeTool::PokeModel::GetMotionCollision(AABB*) (current motion)
    u32 Sound_ChangeVoicePitch;      // Sound::ChangeVoicePitch(u8 channel, float)
    u32 Sound_IsVoiceFinished;       // Sound::IsVoiceFinished(u8 channel)
    u32 SceneRenderPath_SetCamera;
    u32 PokeIcon_GetIndex;
    u32 RoManager_StartModule;
    u32 PokeParty_GetMemberCount;
    u32 PokeParty_GetMember;
    u32 Core_IsNull;
    u32 Core_IsEgg;
    u32 PokeTool_GetSimpleParam;
    u32 EventWork_CheckEventFlag;
    u32 BinLinker_GetDataSize;
};

// Ultra Moon v1.0 with Expansion 1.42 and Dynamic Randomizer v0.2.
static const Offsets kUSUM_Expansion_1_0 = {
    "Ultra Moon v1.0 / Expansion 1.42 / Randomizer v0.2",
    0x001048B4, // GameManager_GetInstance
    0x0036082C, // Heap_CreateHeap
    0x003608B8, // Heap_DeleteHeap
    0x001052E8, // Heap_CreateFromBuffer
    0x00107374, // Heap_GetHeapByHeapId
    0x004C1AD4, // BaseModel_GetPosition
    0x00429C80, // BaseModel_SetPositionF
    0x00429EB0, // BaseModel_SetRotationF
    0x0042B170, // BaseModel_SetScaleF
    0x00429BD4, // BaseModel_SetVisible
    0x00448EA4, // PokeModel_ChangeAnimation
    0x003A50F0, // GetAlolaTimeZone
    0x004C4AA4, // MyItem_GetItemNum
    0x003A7178, // PokeSet_SetupMons
    0x003A6FCC, // PokeSet_SelectSlots
    0x00320528, // InitialSpec_Normalize
    0x00279EA0, // nngxGetPhysicalAddr
    0x003232D0, // Core_IsRare
    0x0032258C, // Core_BeginAccess
    0x004AD590, // Core_GetBlockA
    0x00322514, // Core_EndAccess
    0x0034D104, // RoManager_DisposeModule
    0x004B382C, // BinLinker_GetDataMax
    0x004B38A0, // BinLinker_GetData
    0x003A8538, // Attribute_IsGrass
    0x0010F520, // Static_FieldRoStubWord
    0x00007F3C, // FR_StubTarget
    0x0007511C, // FR_EncountCheck
    0x00025518, // FR_EventCheckFrame
    0x0007398C, // FR_Raycast
    0x00007FCC, // FR_TMF_Initialize
    0x00007210, // FR_TMF_IsInitialized
    0x00007104, // FR_TMF_CreateHeapPool
    0x00007E08, // FR_TMF_CreateModel
    0x00007F3C, // FR_TMF_DeleteModel
    0x000071AC, // FR_TMF_TermRequest
    0x000086AC, // FR_TMF_IsTermDone
    0x00007DB0, // FR_TMF_TermFinal
    0x0044A0E8, // PokeModel_CanDelete
    0x0044380C, // PokeModelSystem_CreatePokeModelHeap
    0x00006F0C, // FR_TM_IsLoaded
    0x00006C1C, // FR_TM_Setup
    0x00006EF0, // FR_TM_SetAmbient
    0x000726F8, // FR_TM_SetVisible
    0x00448E10, // PokeModel_IsAvailableAnimation
    0x00008754, // FR_TMF_Destructor
    0x003BE194, // Sound_PlayVoice
    0x003BC934, // Sound_ChangeVoiceVolume
    0x0066FAEC, // Sound_VoiceTable
    0x00449510, // PokeModel_GetMotionCollision
    0x003BC5DC, // Sound_ChangeVoicePitch
    0x003BC3C8, // Sound_IsVoiceFinished
    0x0033F098, // SceneRenderPath_SetCamera
    0x0030C88C, // PokeIcon_GetIndex
    0x0034D010, // RoManager_StartModule
    0x004AFBC0, // PokeParty_GetMemberCount
    0x004AFF48, // PokeParty_GetMember
    0x004AEE38, // Core_IsNull
    0x004AEDE0, // Core_IsEgg
    0x00441AF0, // PokeTool_GetSimpleParam
    0x004BB1F8, // EventWork_CheckEventFlag
    0x004B3840, // BinLinker_GetDataSize
};

} // namespace OWE
