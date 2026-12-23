// src/f4staging/f4blk_140fc0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140fc1b00
namespace f4m_140fc1b00 {
extern const float DAT_142c48d60;
extern const float DAT_142c4b198;

struct BSPHandle
{
    unsigned int iBits;
};

struct HandleRefVtbl
{
    void* destructor;
    void (*deleteThis)(void* self);
};

struct HandleRef
{
    HandleRefVtbl* vtable;
    volatile long count;
};

struct ActorMethods
{
    void* base[182];
    void* (*isProjectile)(void* self);
};

struct Actor
{
    ActorMethods* vtable;
    char pad0[0x20 - 8];
    HandleRef handleRef;
    char pad1[0x260 - 0x30];
    unsigned int formFlags;
};

struct TESObjectREFR
{
    ActorMethods* vtable;
    char pad0[0x20 - 8];
    HandleRef handleRef;
    char pad1[0x260 - 0x30];
    unsigned long long formFlags;
};

struct ActorRef
{
    Actor* ptr;
};

struct RefrRef
{
    TESObjectREFR* ptr;
};

struct TESObjectWEAP
{
    char pad0[0x210];
    void* criticalEffect;
    char pad1[0x29c - 0x218];
    float criticalMultiplier;
    char pad2[0x2a8 - 0x2a0];
    unsigned int flags2a8;
    char pad3[0x2cf - 0x2ac];
    unsigned char type;
};

struct TBO_InstanceDataVtbl
{
    void (*destructor)(void* self, int flag);
};

struct TBO_InstanceData
{
    TBO_InstanceDataVtbl* vtable;
    volatile long refCount;
    char pad0[0x78 - 0x10];
    void* criticalEffect;
    char pad1[0x104 - 0x80];
    float criticalMultiplier;
    char pad2[0x110 - 0x108];
    unsigned int flags;
};

struct BGSObjectInstance
{
    void* pObject;
    TBO_InstanceData* spInstanceData;
};

struct VATSCommand
{
    char pad0[0x122];
    unsigned char criticalAttack;
};

struct HitData
{
    char pad0[0x40];
    BSPHandle hAggressor;
    BSPHandle hTarget;
    BSPHandle hSourceRef;
    char pad1[0x58 - 0x4c];
    TESObjectWEAP* pWeapon;
    TBO_InstanceData* pInstanceData;
    void* pCriticalEffect;
    char pad2[0x78 - 0x70];
    VATSCommand* pVATSCommand;
    char pad3[0x90 - 0x80];
    float fHealthDamage;
    char pad4[0xc0 - 0x94];
    float fCriticalDamageMult;
    unsigned int uiFlags;

    float DetermineCriticalDamage();  // src: PC_PDB_2019 0x140fc1b00
};

extern "C" __declspec(noalias) bool FUN_140023870(const BSPHandle* handle, Actor** out);
extern "C" __declspec(noalias) bool FUN_14000ab60(BSPHandle* handle, TESObjectREFR** out);
extern "C" void FUN_1402f7b50(BGSObjectInstance* self, void* form, TBO_InstanceData* instance);
extern "C" float FUN_140660980(Actor* actor);
extern "C" bool FUN_140560d00(int entry, void* actor, ...);
extern "C" float FUN_141b12ec0();

float HitData::DetermineCriticalDamage()  // src: PC_PDB_2019 0x140fc1b00
{
    bool bCritical = false;

    ActorRef spaggressor;
    spaggressor.ptr = nullptr;
    BSPHandle aggressorHandle;
    aggressorHandle.iBits = hAggressor.iBits;
    FUN_140023870(&aggressorHandle, &spaggressor.ptr);

    ActorRef sptarget;
    sptarget.ptr = nullptr;
    BSPHandle targetHandle;
    targetHandle.iBits = hTarget.iBits;
    FUN_140023870(&targetHandle, &sptarget.ptr);

    BGSObjectInstance aggressorInstance;
    FUN_1402f7b50(&aggressorInstance, spaggressor.ptr, nullptr);
    BGSObjectInstance targetInstance;
    FUN_1402f7b50(&targetInstance, sptarget.ptr, nullptr);

    if (!(((unsigned char)(uiFlags >> 12) & 1) ||
          ((unsigned char)(uiFlags >> 14) & 1) ||
          ((unsigned char)(uiFlags >> 13) & 1)))
    {
        float fchance = FUN_140660980(spaggressor.ptr);
        FUN_140560d00(1, spaggressor.ptr, &pWeapon, &targetInstance, &fchance);
        FUN_140560d00(17, sptarget.ptr, &pWeapon, &aggressorInstance, &fchance);
        if (((unsigned char)(uiFlags >> 18) & 1) && pWeapon != nullptr && pWeapon->type == 9)
            FUN_140560d00(154, spaggressor.ptr, &pWeapon, &fchance);

        float chance = fchance * 0.01f;
        bCritical = chance >= FUN_141b12ec0();

        RefrRef spsource;
        spsource.ptr = nullptr;
        FUN_14000ab60(&hSourceRef, &spsource.ptr);
        if (spsource.ptr != nullptr)
        {
            if (spsource.ptr->vtable->isProjectile(spsource.ptr) != nullptr &&
                (bCritical || (((unsigned char)(spsource.ptr->formFlags >> 24) & 1) != 0)))
                bCritical = true;
            HandleRef* ref = &spsource.ptr->handleRef;
            if ((_InterlockedDecrement(&ref->count) & 0x3ff) == 0)
                ref->vtable->deleteThis(ref);
        }
    }

    if (!bCritical && pVATSCommand != nullptr)
        bCritical = ((unsigned char)(pVATSCommand->criticalAttack >> 1) & 1) != 0;

    float result = 0.0f;
    if (bCritical)
    {
        uiFlags |= 8;
        if (pWeapon != nullptr)
        {
            float mult = (pInstanceData != nullptr) ? pInstanceData->criticalMultiplier : pWeapon->criticalMultiplier;
            fCriticalDamageMult = mult;
            FUN_140560d00(2, spaggressor.ptr, &pWeapon, &targetInstance, &fCriticalDamageMult);
            result = (fCriticalDamageMult - 1.0f) * fHealthDamage;
            if (pWeapon->type != 9 || !((unsigned char)(uiFlags >> 18) & 1))
            {
                bool significant = (pInstanceData != nullptr)
                    ? (((pInstanceData->flags >> 8) & 1) != 0)
                    : (((pWeapon->flags2a8 >> 8) & 1) != 0);
                if (significant)
                    uiFlags |= 0x10;
                else
                    uiFlags &= ~0x10u;
                pCriticalEffect = (pInstanceData != nullptr) ? pInstanceData->criticalEffect : pWeapon->criticalEffect;
            }
        }
    }

    TBO_InstanceData* targetInst = targetInstance.spInstanceData;
    if (targetInst != nullptr && _InterlockedDecrement(&targetInst->refCount) == 0)
        targetInst->vtable->destructor(targetInst, 1);

    TBO_InstanceData* aggressorInst = aggressorInstance.spInstanceData;
    if (aggressorInst != nullptr && _InterlockedDecrement(&aggressorInst->refCount) == 0)
        aggressorInst->vtable->destructor(aggressorInst, 1);

    if (sptarget.ptr != nullptr)
    {
        HandleRef* ref = &sptarget.ptr->handleRef;
        if ((_InterlockedDecrement(&ref->count) & 0x3ff) == 0)
            ref->vtable->deleteThis(ref);
    }

    if (spaggressor.ptr != nullptr)
    {
        HandleRef* ref = &spaggressor.ptr->handleRef;
        if ((_InterlockedDecrement(&ref->count) & 0x3ff) == 0)
            ref->vtable->deleteThis(ref);
    }

    return result;
}
}   // namespace f4m_140fc1b00

// @f4 0x140fc1e70
namespace f4m_140fc1e70 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140fc1e70(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140fc1e70

// @f4 0x140fc1ea0
namespace f4m_140fc1ea0 {
// Appends an element to the container held by the wrapper. src: reasoned name
void FUN_1400115b0(void* array, const void* element);

int WrapperArrayAppend(void** owner, const void* element)
{
    FUN_1400115b0(*owner, element);
    return 1;
}
}   // namespace f4m_140fc1ea0
