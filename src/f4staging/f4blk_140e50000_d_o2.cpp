// src/f4staging/f4blk_140e50000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140e5d4b0
namespace f4m_140e5d4b0 {
extern "C" long _InterlockedDecrement(volatile long* addend);

extern unsigned __int64 DAT_145aa4288;  // src: PDB 1.10.155 -- tes

struct Actor;
class AIProcess;
struct TESForm;

// TBO_InstanceData  // src: PDB 1.10.155
struct TBO_InstanceData
{
    void** __vftable;
    volatile long refCount;  // BSIntrusiveRefCounted
};

// BSTSmartPointer<TBO_InstanceData>  // src: PDB 1.10.155
struct TBOInstancePtr
{
    TBO_InstanceData* pPtr;
};

// BGSObjectInstanceT<TESObjectARMO>  // src: PDB 1.10.155
struct BGSObjectInstanceT
{
    void* pad0;
    TBOInstancePtr spInstanceData;
};

// The head of the object returned by GetCurrentShield.  // src: PDB 1.10.155
struct ShieldResult
{
    TESForm* pObject;
};

// An entry of the loaded-subgraph array (0x20 bytes each).  // src: PDB 1.10.155
struct SubgraphEntry
{
    unsigned char data[0x20];
};

// MiddleHighProcessData  // src: PDB 1.10.155
struct MiddleHighProcessData
{
    char pad0[0xd0];
    NiPoint3 ActorMountPosition;  // 0xd0
    char pad1[0x2b8 - 0xd0 - sizeof(NiPoint3)];
    SubgraphEntry* SubGraphHandleA_pBuffer;  // 0x2b8
};

// IKeywordFormBase  // src: PDB 1.10.155
struct IKeywordFormBase
{
    void** __vftable;
};

// Weapon state bitfield at offset 0x134.  // src: PDB 1.10.155
struct WeaponStateBits
{
    unsigned int unused0 : 1;
    unsigned int nWeaponState : 3;
    unsigned int unused1 : 28;
};

// Actor  // src: PDB 1.10.155
struct Actor
{
    void** __vftable;  // 0x00
    char pad0[0x1a - 0x08];
    unsigned char cFormType;  // 0x1a
    char pad1[0x50 - 0x1b];
    IKeywordFormBase keywordForm;  // 0x50
    char pad2[0xb8 - 0x58];
    void* pParentCell;  // 0xb8
    char pad3[0x134 - 0xc0];
    WeaponStateBits weaponBits;  // 0x134
};

// AIProcess  // src: PDB 1.10.155
class AIProcess
{
public:
    void* pMiddleLow;                 // 0x00
    MiddleHighProcessData* pMiddleHigh;  // 0x08

    void ProcessMountHorse_High(Actor* apActor, Actor* apTarget);
};

int FUN_1400f8b00(unsigned __int64 tes, void* cell, void* unused);                       // TES::GetCellPriority  // src: PDB 1.10.155
void* FUN_14019bee0();                                                                    // InteractionUtils::GetPassengerMountKeyword  // src: PDB 1.10.155
bool FUN_1409c56f0(Actor* apTarget);                                                      // PassengerInteraction::ActorsGettingOnOrOff  // src: PDB 1.10.155
void FUN_140d977b0(Actor* apActor, bool hide);                                            // Actor::HideShield  // src: PDB 1.10.155
void FUN_140db5250(Actor* apActor, Actor* apTarget);                                      // Actor::InitiateMountPackage  // src: PDB 1.10.155
ShieldResult* FUN_140e00200(Actor* apActor, BGSObjectInstanceT* out);                    // Actor::GetCurrentShield  // src: PDB 1.10.155
bool FUN_140e0f4a0(Actor* apActor, Actor* apTarget, bool instant);                        // Actor::Mount  // src: PDB 1.10.155
void FUN_140e2a800(AIProcess* apProc, Actor* apActor, unsigned int auIndex);              // AIProcess::AddToProcedureIndexRunning  // src: PDB 1.10.155
bool FUN_140f91e50(Actor* apActor, const void* apSubgraphs, int* apriority);              // BGSAnimationSystemUtils::IsAnimationSubGraphLoaded  // src: PDB 1.10.155

typedef void (__fastcall* DrawWeaponFn)(Actor*, bool);
typedef void (__fastcall* SetPositionFn)(Actor*, NiPoint3*, bool);
typedef bool (__fastcall* HasKeywordFn)(IKeywordFormBase*, const void*, void*);

// AIProcess::ProcessMountHorse_High  // src: PDB 1.10.155
void AIProcess::ProcessMountHorse_High(Actor* apActor, Actor* apTarget)
{
    if (apTarget == nullptr)
        return;
    if (apActor == nullptr)
        return;

    Actor* pHorse = apTarget->cFormType == 65 ? apTarget : nullptr;
    if (pHorse == nullptr)
        return;

    void* parentCell = apActor->pParentCell;
    int priority = FUN_1400f8b00(DAT_145aa4288, parentCell, nullptr);

    int weaponState = (int)apActor->weaponBits.nWeaponState;
    if (weaponState >= 3)
    {
        ((DrawWeaponFn)apActor->__vftable[0x648 / 8])(apActor, false);
        return;
    }
    if (weaponState != 0)
        return;

    if (!FUN_140f91e50(apActor, (const void*)((char*)this->pMiddleHigh->SubGraphHandleA_pBuffer + 0xc0), &priority))
        return;

    const void* keyword = FUN_14019bee0();
    if (((HasKeywordFn)pHorse->keywordForm.__vftable[1])(&pHorse->keywordForm, keyword, nullptr)
        && FUN_1409c56f0(pHorse))
        return;

    BGSObjectInstanceT shield;
    ShieldResult* shieldData = FUN_140e00200(apActor, &shield);
    TBO_InstanceData* inst = shield.spInstanceData.pPtr;
    TESForm* shieldObject = shieldData->pObject;
    if (inst != nullptr && _InterlockedDecrement(&inst->refCount) == 0)
        ((void (__fastcall*)(TBO_InstanceData*, int))inst->__vftable[0])(inst, 1);
    if (shieldObject != nullptr)
        FUN_140d977b0(apActor, true);

    ((SetPositionFn)apActor->__vftable[0x650 / 8])(apActor, &this->pMiddleHigh->ActorMountPosition, true);

    if (FUN_140e0f4a0(apActor, pHorse, false))
        FUN_140e2a800(this, apActor, 1);
    else
        FUN_140db5250(apActor, pHorse);
}
}   // namespace f4m_140e5d4b0

// @f4 0x140e5d640
namespace f4m_140e5d640 {
struct RefObject
{
    struct Table
    {
        void* slot0;
        void (*DeleteThis)(RefObject* object);
    };
    const Table* vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Entity
{
    uint8_t unk00[0x20];
    RefObject refBase;
    uint8_t unk30[0x104];
    uint32_t flags;
};

struct Manager;
struct Key;

extern Key* DAT_1459d6fd0;

bool FUN_140e0f2c0(Key* key, Entity** entity);
bool FUN_140e0f7d0(Entity* entity);
void FUN_140e0f600(Key* key, int32_t flag);
void FUN_140e2a800(Manager* manager, Key* key, int32_t flag);

struct EntityRef
{
    Entity* entity;

    void Release()
    {
        if (entity)
        {
            RefObject* base = &entity->refBase;
            if ((_InterlockedDecrement(&base->refCount) & 0x3ff) == 0)
            {
                base->vtable->DeleteThis(base);
            }
        }
    }
};

// Detaches the key from the manager unless its entity exists, differs from the default key and is not flagged.
void FUN_140e5d640(Manager* manager, Key* key)
{
    EntityRef ref;
    ref.entity = 0;
    if (!FUN_140e0f2c0(key, &ref.entity) || key == DAT_1459d6fd0 || FUN_140e0f7d0(ref.entity))
    {
        FUN_140e0f600(key, 0);
        FUN_140e2a800(manager, key, 1);
        if (ref.entity)
        {
            ref.entity->flags &= ~0x20u;
        }
    }
    ref.Release();
}
}   // namespace f4m_140e5d640
