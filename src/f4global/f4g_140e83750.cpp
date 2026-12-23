#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSPointerHandle.h"

// AIProcess::ProcessUseFurniture_MiddleHigh (AIProcess_MiddleHigh.obj)  // src: PC_PDB_2019 0x140e83750
// Runs an actor's use of a piece of furniture: resolves the middle-high process's current furniture
// handle, compares it with the reference the actor was told to use, and drives the sit/sleep state.

enum SIT_SLEEP_STATE   // src: PDB 1.10.155
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_IS_SITTING = 3,
    SIT_SLEEP_IS_SLEEPING = 7,
    SIT_SLEEP_COUNT = 9
};

class TESFurniture;

// BSFaceGenAnimationData  // src: PDB 1.10.155
struct BSFaceGenAnimationData
{
    unsigned char pad_0000[0x2db];
    bool bDead;   // 0x2db
};

// MiddleHighProcessData  // src: PDB 1.10.155
struct MiddleHighProcessData
{
    unsigned char pad_0000[0x3a4];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hCurrentFurniture;   // 0x3a4
};

// The reference a handle resolves into; this function holds one handle reference on it.  // src: F4SE
struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject;
};

// Actor's ActorState subobject, the base Actor carries at +0x128  // src: PDB 1.10.155
struct ActorStateHolder
{
    unsigned char pad_0000[0x128];
    ActorState ActorState;   // 0x128
};

// ActorState's sit/sleep query: slot 36 of its vtable, unnamed in the shared header.  // src: PDB 1.10.155
struct ActorStateVtbl
{
    void* reserved[36];
    SIT_SLEEP_STATE (*DoGetSitSleepState)(const ActorState* apState);   // slot 36 (+0x120)
};

// Actor's slot +0x7c8; the shared header emits no virtual list for Actor.  // src: PDB 1.10.155
struct ActorVtbl
{
    void* reserved[249];
    void (*InitiateGetUpPackage)(Actor* apActor);   // slot 249 (+0x7c8)
};

extern unsigned int DAT_1438cce04;   // BSUntypedPointerHandle<21,5>::hNull

// the two handle helpers write only their out parameter
__declspec(noalias) void FUN_14000a8a0(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >* apHandle, TESObjectREFR* apRef);   // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::CreateHandle  // src: PDB 1.10.155
__declspec(noalias) void FUN_14000ab60(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >* apHandle, BSPointerHandleSmartPointer* apOut);   // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
bool FUN_1403150f0(TESFurniture* apFurniture);   // TESFurniture::CanSleepOn  // src: PDB 1.10.155
bool FUN_14047c9a0(TESObjectREFR* apRef);   // TESObjectREFR::IsFurniture  // src: PDB 1.10.155
void FUN_140668840(BSFaceGenAnimationData* apData, bool abDead, bool abInstant);   // BSFaceGenAnimationData::SetDead  // src: PDB 1.10.155
bool FUN_140daf860(Actor* apActor);   // Actor::DidPathingFail  // src: PDB 1.10.155
void FUN_140e2a1f0(AIProcess* apProcess, bool abComplete);   // AIProcess::SetCurrentActionComplete  // src: PDB 1.10.155
void FUN_140e2a2a0(AIProcess* apProcess, Actor* apActor, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >* apTarget);   // AIProcess::SetTarget  // src: PDB 1.10.155
void FUN_140e2a800(AIProcess* apProcess, Actor* apActor, int aiIndex);   // AIProcess::AddToProcedureIndexRunning  // src: PDB 1.10.155
void FUN_140e6fbc0(AIProcess* apProcess, Actor* apActor, int aeSitSleepState);   // AIProcess::ClearFurniture  // src: PDB 1.10.155
BSFaceGenAnimationData* FUN_140e703c0(AIProcess* apProcess, Actor* apActor);   // AIProcess::GetFaceAnimationData  // src: PDB 1.10.155
void FUN_140e80ba0(AIProcess* apProcess, Actor* apActor, bool abActivate);   // AIProcess::ProcessActivate_MiddleHigh  // src: PDB 1.10.155

bool FUN_140e83750(AIProcess* this_, Actor* apActor, TESObjectREFR* apFurniture)
{
    if (apFurniture == nullptr || !FUN_14047c9a0(apFurniture))
        return false;

    BSPointerHandleSmartPointer spCurrentFurniture;
    spCurrentFurniture.m_pObject = nullptr;
    FUN_14000ab60(&this_->pMiddleHigh->hCurrentFurniture, &spCurrentFurniture);

    // the young process's sit/sleep state decides whether the actor can take this furniture
    const ActorStateHolder* pStateHolder = reinterpret_cast<const ActorStateHolder*>(apActor);
    TESObjectREFR* pFurniture;
    SIT_SLEEP_STATE eSitSleepState =
        (*reinterpret_cast<const ActorStateVtbl* const*>(&pStateHolder->ActorState))->DoGetSitSleepState(&pStateHolder->ActorState);

    pFurniture = spCurrentFurniture.m_pObject;
    bool bResult;
    if (pFurniture != apFurniture)
    {
        if (eSitSleepState != SIT_SLEEP_NORMAL)
        {
            if (eSitSleepState == SIT_SLEEP_IS_SITTING || eSitSleepState == SIT_SLEEP_IS_SLEEPING)
                (*reinterpret_cast<const ActorVtbl* const*>(apActor))->InitiateGetUpPackage(apActor);
            bResult = true;
            goto release;
        }
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hNewFurniture;
        if ((apFurniture->m_uiRefCount & 0x3FF) == 0)
            hNewFurniture.iBits = DAT_1438cce04;
        else
            FUN_14000a8a0(&hNewFurniture, apFurniture);
        this_->pMiddleHigh->hCurrentFurniture.iBits = hNewFurniture.iBits;
        FUN_14000ab60(&this_->pMiddleHigh->hCurrentFurniture, &spCurrentFurniture);
    }

    FUN_14000ab60(&this_->pMiddleHigh->hCurrentFurniture, &spCurrentFurniture);
    pFurniture = spCurrentFurniture.m_pObject;
    if (pFurniture != nullptr)
    {
        // furniture the actor may sleep on wants SIT_SLEEP_IS_SLEEPING, anything else SIT_SLEEP_IS_SITTING
        bool bCanSleepOn = FUN_1403150f0(reinterpret_cast<TESFurniture*>(pFurniture->data.pObjectReference));
        SIT_SLEEP_STATE eWantedState = bCanSleepOn ? SIT_SLEEP_IS_SITTING : SIT_SLEEP_IS_SLEEPING;
        if (eSitSleepState != eWantedState)
        {
            if (this_->hTarget.iBits == 0)
            {
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hFurniture;
                hFurniture.iBits = this_->pMiddleHigh->hCurrentFurniture.iBits;
                FUN_140e2a2a0(this_, apActor, &hFurniture);
            }
            FUN_140e80ba0(this_, apActor, false);
        }
        else
        {
            FUN_140e2a1f0(this_, true);
        }
    }

    if (FUN_140daf860(apActor))
    {
        FUN_140e6fbc0(this_, apActor, SIT_SLEEP_COUNT);
        FUN_140e2a800(this_, apActor, 1);
        bResult = false;
        goto release;
    }
    if (eSitSleepState == SIT_SLEEP_IS_SLEEPING)
    {
        BSFaceGenAnimationData* pFaceAnimationData = FUN_140e703c0(this_, apActor);
        if (pFaceAnimationData != nullptr && !pFaceAnimationData->bDead)
            FUN_140668840(pFaceAnimationData, true, false);
    }
    bResult = true;

release:
    if (pFurniture != nullptr)
        pFurniture->DecRefCount();
    return bResult;
}
