#include "f4_common.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "BSSimpleList.h"
#include "ActorPackage.h"
#include "TESForm.h"
#include "Actor.h"
#include <intrin.h>

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject) {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        if (pObject != arOther.pObject) {
            T* pOld = pObject;
            if (arOther.pObject)
                arOther.pObject->IncRefCount();
            pObject = arOther.pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

static __forceinline bool ResolveRef(ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arOut)
{
    arOut.pObject = 0;
    return RefHandleManager::GetSmartPointer(arHandle, arOut);
}

static __forceinline bool ResolveRefConst(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arOut)
{
    arOut.pObject = 0;
    return RefHandleManager::GetSmartPointer(arHandle, arOut);
}

static __forceinline bool ResolveActor(const ActorHandle& arHandle, NiPointer<Actor>& arOut)
{
    arOut.pObject = 0;
    return ActorHandleManager::GetSmartPointer(arHandle, arOut);
}

class TBO_InstanceData;
class DoorTeleportData;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class TESBoundObject : public TESForm {};
class TESActorBase : public TESForm {};
class TESNPC : public TESActorBase {};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    TESActorBase* GetLevCreaOriginalBase() const;
    void SetOwnership(TESForm* apOwner, bool abForce);
    void GetUniqueID(unsigned short& ausUniqueID, unsigned int& auiContainerID) const;
};

class TESValueForm
{
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apInstance);
};

struct ObjectstoAcquire
{
    ObjectRefHandle hRef;        // 0x0
    TESBoundObject* pObject;     // 0x8
    int iamount;                 // 0x10
    int iWantValue;              // 0x14
    ExtraDataList* spExtra;      // 0x18
    int eType;                   // 0x20
    bool bSteal;                 // 0x24
    bool bKill;                  // 0x25
};

ObjectstoAcquire* FUN_140e33e70(ObjectstoAcquire* apObject, unsigned int auiFlags);

class TESPackage : public TESForm
{
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual bool unresolved_vfunc_76(Actor* apActor, bool abA);
};

class ProcessLists
{
public:
    ActorHandle GetActorRefInHigh(TESNPC* apNPC, bool abFlag);
};

struct SmallAllocFields
{
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        void* pHeap;
        unsigned char cLocal[16];
    };
};

void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11be0(void* apAlloc);

__declspec(align(16)) struct RemoveItemData
{
    BSTSmallArrayHeapAllocator<16> Allocator; // 0x00
    BSTArrayBase Base;                        // 0x18
    TESBoundObject* pItem;                    // 0x20
    int iCount;                               // 0x28
    int eReason;                              // 0x2c
    TESObjectREFR* pTarget;                   // 0x30
    NiPoint3* pDropLoc;                       // 0x38
    NiPoint3* pDropRot;                       // 0x40

    RemoveItemData(TESBoundObject* apItem, int aiCount, int aeReason, TESObjectREFR* apTarget)
    {
        SmallAllocFields* pA = reinterpret_cast<SmallAllocFields*>(&Allocator);
        pA->uiCapacity = 0;
        pA->bLocal = 1;
        FUN_141b10d00(&Base);
        pItem = apItem;
        iCount = aiCount;
        eReason = aeReason;
        pTarget = apTarget;
        pDropLoc = 0;
        pDropRot = 0;
    }

    ~RemoveItemData()
    {
        SmallAllocFields* pA = reinterpret_cast<SmallAllocFields*>(&Allocator);
        if (pA->bLocal || pA->pHeap) {
            FUN_141b11be0(&Allocator);
            Base.size = 0;
        }
        FUN_141b10fc0(&Base);
    }

    void PushIndex(unsigned int auiVal)
    {
        SmallAllocFields* pA = reinterpret_cast<SmallAllocFields*>(&Allocator);
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > kFunctor(&Allocator);
        unsigned int uiIdx = Base.AddUninitialized(kFunctor, pA->uiCapacity, sizeof(unsigned int));
        if (uiIdx != 0xffffffffu) {
            unsigned int* pBuf = pA->bLocal ? reinterpret_cast<unsigned int*>(pA->cLocal) : reinterpret_cast<unsigned int*>(pA->pHeap);
            if (&pBuf[uiIdx])
                pBuf[uiIdx] = auiVal;
        }
    }
};

extern ObjectRefHandle DAT_1438cce04;
extern float DAT_14371b438;
extern ProcessLists* DAT_1458cee98;

DoorTeleportData* FUN_14047fc20(const TESObjectREFR* apRef);
const NiPoint3* FUN_14047fc40(const TESObjectREFR* apRef);
TESWorldSpace* FUN_14040f290(TESObjectREFR* apRef);
TESForm* FUN_14047ed20(const TESObjectREFR* apRef);
bool FUN_14040c750(TESObjectREFR* apRef, TESObjectREFR* apActivator, TESBoundObject* apObject, int aiCount, bool abA, bool abB, bool abC);
ObjectRefHandle* FUN_140411410(TESObjectREFR* apRef, ObjectRefHandle* apOut);
void FUN_1403fa9c0(TESObjectREFR* apRef, TESObjectREFR* apContainer, int aiGold);
bool FUN_140dae3f0(Actor* apActor, const NiPoint3& arLoc, TESObjectCELL* apCell, TESWorldSpace* apWorld, float afRadius, BSPathingAvoidNodeArray* apAvoid);
bool FUN_140daf7c0(Actor* apActor);
bool FUN_140daf860(Actor* apActor);

namespace TESObjectREFR_Events {
    void SendSellEvent(const NiPointer<TESObjectREFR>& arSeller, unsigned int auiContainerID, unsigned short ausUniqueID);
}

static inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

static inline bool TestFlagBit(const unsigned int& auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

static inline int GetSitSleepState(Actor* apActor)
{
    __assume(apActor != 0);
    ActorState* pState = static_cast<ActorState*>(apActor);
    typedef int (__fastcall *Fn)(ActorState*);
    return (*reinterpret_cast<Fn**>(pState))[0x120 / 8](pState);
}

static inline void InitiateDoNothingPackage(Actor* apActor)
{
    typedef void (__fastcall *Fn)(Actor*);
    (*reinterpret_cast<Fn**>(apActor))[0x7c8 / 8](apActor);
}

static inline ObjectRefHandle RemoveItemVirtual(Actor* apActor, const RemoveItemData& arData)
{
    typedef ObjectRefHandle* (__fastcall *Fn)(Actor*, ObjectRefHandle*, const RemoveItemData&);
    ObjectRefHandle hOut;
    (*reinterpret_cast<Fn**>(apActor))[0x368 / 8](apActor, &hOut, arData);
    return hOut;
}

class AIProcess
{
public:
    TESPackage* FUN_140e2a710();
    bool SetTargetForPackage(Actor* apActor);
    void AddToProcedureIndexRunning(Actor* apActor, int aiAmount);
    void ClearTarget();
    void SetActorsAnimation(Actor* apActor, int aiAnim, bool abFlag);
    TESBoundObject* GetAcquireItem() const { return pAcquireObject->pObject; }

private:
    void ProcessBuyObject_High(Actor* apActor);

public:
    void* pMiddleLow;                  // 0x0
    void* pMiddleHigh;                 // 0x8
    void* pHigh;                       // 0x10
    ActorPackage CurrentPackage;       // 0x18
    unsigned char pad_048[0x40];
    ObjectstoAcquire* pAcquireObject;  // 0x88
    unsigned char pad_090[0x2c];
    ObjectRefHandle hTarget;           // 0xbc
};

// src: PC_PDB_2019 0x140e59b50
void AIProcess::ProcessBuyObject_High(Actor* apActor)
{
    TESPackage* pPackage = FUN_140e2a710();
    NiPointer<TESObjectREFR> sptarget;
    ResolveRef(hTarget, sptarget);
    if (!sptarget) {
        SetTargetForPackage(apActor);
        RefHandleManager::GetSmartPointer(hTarget, sptarget);
    }
    if (!sptarget || TestFlagBit(sptarget->iFormFlags, 5) || TestFlagBit(sptarget->iFormFlags, 11)) {
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    if (pAcquireObject) {
        TBO_InstanceData* pInst;
        if (pAcquireObject->spExtra)
            pInst = pAcquireObject->spExtra->GetInstanceData();
        else
            pInst = 0;
        int iCost = TESValueForm::GetFormValue(GetAcquireItem(), pInst) * pAcquireObject->iamount;

        NiPointer<TESObjectREFR> spref;
        ResolveRef(pAcquireObject->hRef, spref);

        DoorTeleportData* pTeleport = FUN_14047fc20(sptarget);
        bool bAtLocation = false;
        if (pTeleport) {
            const NiPoint3* pPos = FUN_14047fc40(sptarget);
            float dx = pPos->x - apActor->data.Location.x;
            float dy = pPos->y - apActor->data.Location.y;
            float dz = pPos->z - apActor->data.Location.z;
            float fDistSq = (dy * dy + dx * dx) + dz * dz;
            float fThresh = DAT_14371b438 * DAT_14371b438;
            if (fDistSq < fThresh || !(fDistSq > fThresh))
                bAtLocation = true;
        } else {
            bAtLocation = pPackage->unresolved_vfunc_76(apActor, false);
        }

        if (bAtLocation || FUN_140daf860(apActor)) {
            FUN_140daf7c0(apActor);
            if (FUN_140daf860(apActor) && !bAtLocation) {
                ClearTarget();
            } else {
                NiPointer<TESObjectREFR> spref2;
                ResolveRef(pAcquireObject->hRef, spref2);
                ActorHandle hInvalid;
                hInvalid.iBits = DAT_1438cce04.iBits;
                NiPointer<Actor> spact;
                ResolveActor(hInvalid, spact);

                if (spref2 && AsActor(spref2)) {
                    spact = AsActor(sptarget);
                    if (spact) {
                        RemoveItemData data(pAcquireObject->pObject, 1, 2, apActor);
                        data.PushIndex(0);
                        RemoveItemVirtual(spact, data);
                    }
                } else {
                    TESForm* pOwner = FUN_14047ed20(spref2);
                    if (pOwner && pOwner->cFormType == 0x2d) {
                        TESForm* pOwner2 = FUN_14047ed20(spref2);
                        if (pOwner2) {
                            NiPointer<Actor> spOwner;
                            ResolveActor(
                                DAT_1458cee98->GetActorRefInHigh(static_cast<TESNPC*>(pOwner2), false),
                                spOwner
                            );
                            spact = spOwner;
                        }
                    }
                    TESForm* pBase = reinterpret_cast<ExtraDataList*>(apActor->spExtraList.pPtr)->GetLevCreaOriginalBase();
                    if (!pBase)
                        pBase = apActor->data.pObjectReference;
                    reinterpret_cast<ExtraDataList*>(spref2->spExtraList.pPtr)->SetOwnership(pBase, false);
                    FUN_14040c750(spref2, apActor, pAcquireObject->pObject, 1, false, false, false);
                    if (spact) {
                        if (pAcquireObject->spExtra) {
                            unsigned int uicontainerID = 0;
                            unsigned short usuniqueID = 0;
                            pAcquireObject->spExtra->GetUniqueID(usuniqueID, uicontainerID);
                            if (usuniqueID != 0) {
                                NiPointer<TESObjectREFR> spSellRef;
                                ObjectRefHandle hTmp;
                                ResolveRefConst(*FUN_140411410(spact, &hTmp), spSellRef);
                                TESObjectREFR_Events::SendSellEvent(spSellRef, uicontainerID, usuniqueID);
                            }
                        }
                    }
                }
                if (spact && spact != apActor)
                    FUN_1403fa9c0(apActor, spact, iCost);
            }
            if (pAcquireObject)
                FUN_140e33e70(pAcquireObject, 1);
            pAcquireObject = 0;
        } else {
            if (GetSitSleepState(apActor) != 0) {
                InitiateDoNothingPackage(apActor);
                return;
            }
            if (FUN_140daf7c0(apActor)) {
                bool bOk;
                if (!pTeleport) {
                    TESObjectCELL* pCell = sptarget->pParentCell;
                    bOk = FUN_140dae3f0(apActor, sptarget->data.Location, pCell, FUN_14040f290(sptarget), 0.0f, 0);
                } else {
                    TESObjectCELL* pCell = sptarget->pParentCell;
                    bOk = FUN_140dae3f0(apActor, *FUN_14047fc40(sptarget), pCell, FUN_14040f290(sptarget), 0.0f, 0);
                }
                if (!bOk)
                    return;
            }
            if (!FUN_140daf7c0(apActor))
                if (pTeleport) SetActorsAnimation(apActor, 0x41, true); else SetActorsAnimation(apActor, 0x41, true);
        }
    }
}
