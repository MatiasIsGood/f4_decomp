#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <math.h>
#include "Actor.h"
#include "AIProcess.h"
#include "ActorPackage.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"

class TESWorldSpace;
class TESObjectCELL;
class DoorTeleportData;
class ExtraDataList;
class ProcessLists;
class TESPackage;


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T> class NiPointer
{
  public:
    T *ptr;
    NiPointer() : ptr(nullptr)
    {
    }
    void Swap(NiPointer &other)
    {
        T *old = ptr;
        ptr = other.ptr;
        other.ptr = old;
    }
    T *operator->() const { return ptr; }
    operator T *() const { return ptr; }
    NiPointer &operator=(const NiPointer &other)
    {
        if (ptr != other.ptr)
        {
            T *previous = ptr;
            if (other.ptr)
                static_cast<BSHandleRefObject *>(other.ptr)->IncRefCount();
            ptr = other.ptr;
            if (previous)
                static_cast<BSHandleRefObject *>(previous)->DecRefCount();
        }
        return *this;
    }
    NiPointer &operator=(T *incoming)
    {
        T *previous = ptr;
        if (previous != incoming)
        {
            if (incoming)
                static_cast<BSHandleRefObject *>(incoming)->IncRefCount();
            ptr = incoming;
            if (previous)
                static_cast<BSHandleRefObject *>(previous)->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (ptr)
            static_cast<BSHandleRefObject *>(ptr)->DecRefCount();
    }

  private:
    NiPointer(const NiPointer &);
};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface
{
  public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> Handle;
    static bool GetSmartPointer(Handle &handle, NiPointer<T> &reference);
    static bool GetSmartPointer(const Handle &handle, NiPointer<T> &reference);
};
// src: inferred from the handle lookup at 0x14000ab60.
struct HandleTableEntry
{
    unsigned int state;
    BSHandleRefObject *object;
};
static_assert(sizeof(HandleTableEntry) == 16, "handle entry size");
extern HandleTableEntry DAT_1438cd030[];

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(Handle &handle, NiPointer<T> &reference)
{
    const unsigned int bits = handle.iBits;
    if (bits)
    {
        const unsigned int index = bits & 0x1fffff;
        const unsigned int generation = bits & 0x3e00000;
        const HandleTableEntry &entry = DAT_1438cd030[index];
        reference = static_cast<T *>(entry.object);
        if (!(entry.state & (1u << 26)) ||
            (entry.state & 0x3e00000) != generation ||
            (reference.ptr->BSHandleRefObject::m_uiRefCount >> 11) != index)
        {
            handle.iBits = 0;
            reference = nullptr;
        }
    }
    else
    {
        reference = nullptr;
    }
    return reference.ptr != nullptr;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandles;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;

struct SmartPtr_14000ac90;
bool ResolveHandle_14000ac90(const unsigned int*, SmartPtr_14000ac90&);
struct Owner_140e33e70;

class TESBoundObject : public TESForm {};
class PackageLocation;
struct Owner_140e33e70;
Owner_140e33e70* ReleaseOwner(Owner_140e33e70*, unsigned int);
bool FUN_140e81f30(AIProcess* apProcess, Actor* apActor);
class PackageTarget
{
    friend bool FUN_140e81f30(AIProcess* apProcess, Actor* apActor);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargReference() const;
};
class TESPackage : public TESForm
{
public:
    unsigned char pad20[0x4];
    unsigned char ucPackType;    // 0x24
    unsigned char pad25[0x13];
    PackageLocation* pPackLoc;   // 0x38
    PackageTarget* pPackTarg;    // 0x40

    bool GetIsCreated();
    int GetInitialTargetCount();
    float GetPackageRadiusActorToRefTarget(Actor* apActor, bool abUseRefTarget);
    TESWorldSpace* GetLocationWorld(Actor* apActor);
    const NiPoint3 GetLocationCoord(Actor* apActor);
};

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);
    volatile long iRefCount;
};

struct BGSObjectInstance
{
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    inline ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0)
            pData->DeleteThis(1);
    }
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

struct ObjectstoAcquire {
    ObjectRefHandle hObject;      // 0x0
    TESBoundObject* pObject;      // 0x8
    int iCount;                   // 0x10
    ExtraDataList* pExtraList;    // 0x18
};

struct ActorVirtuals {
    void* otherFunctions[0x758 / 8];
    ObjectRefHandle* (*AddObjectToContainer)(Actor*, ObjectRefHandle*, BGSObjectInstance&, ExtraDataList*, int, const NiPoint3*, const NiPoint3*);   // 0x758
};

struct PackageVirtuals {
    void* otherFunctions[0x250 / 8];
    bool (*IsActorAtLocation)(TESPackage*, Actor*, bool, float, bool);   // 0x250
};

extern Actor* DAT_145aa4388;
extern TESBoundObject* DAT_1459d6f18;
extern const float DAT_14371b000;
extern const float DAT_14371afe8;
extern const float DAT_142c4b1f0;
extern const float DAT_142c48d60;

TESPackage* FUN_140e2a710(AIProcess*);
TESBoundObject* FUN_140d8de20(Actor*, unsigned int*);
bool FUN_1403fb1a0(const TESObjectREFR*, unsigned int, bool);
bool FUN_140e6fe70(AIProcess*, Actor*);
unsigned int FUN_1403fb480(const TESObjectREFR*, const TESBoundObject*);
bool FUN_140717cf0(TESPackage*);
void FUN_140e2a770(AIProcess*, int);
void FUN_140e2a800(AIProcess*, Actor*, int);
int FUN_1407295d0(const PackageTarget*);
TESObjectREFR* FUN_140726700(const PackageLocation*);
int FUN_14071c730(TESPackage*);
void FUN_140d8dd60(Actor*, TESBoundObject*, TESObjectREFR*, int, unsigned int);
int FUN_140729550(const PackageTarget*);
void FUN_140e34610(BSSimpleList<ObjectstoAcquire*>*, ObjectstoAcquire* const&, void (*)(BSSimpleList<ObjectstoAcquire*>*, void*), void*);
void FUN_140e2a2a0(AIProcess*, Actor*, ObjectRefHandle*);
void FUN_1403fe5f0(TESObjectREFR*, bool, bool);
void FUN_140e2a1f0(AIProcess*, bool);
void FUN_140e2a670(AIProcess*, Actor&);
bool FUN_140e28f80(AIProcess*, Actor*, bool);
float FUN_14071e7e0(TESPackage*, Actor*, bool);
void FUN_140daeda0(Actor*, float);
float FUN_14040f6f0(const TESObjectREFR*, const TESObjectREFR*, bool, bool, bool);
TESWorldSpace* FUN_14071a150(TESPackage*, Actor*);
TESObjectCELL* FUN_14071a3c0(TESPackage*, Actor*);
const NiPoint3 FUN_14071a5e0(TESPackage*, Actor*);
bool FUN_140dae3f0(Actor*, const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, void*);
void* FUN_1404011f0(TESObjectREFR*);
bool FUN_140daf7c0(Actor*);

static __forceinline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : nullptr;
}

static __forceinline bool IsEscortTarget(Actor* apActor, TESObjectREFR* apTarget)
{
    return AsActor(apTarget) || FUN_1403fb1a0(apActor, apTarget->iFormID, false);
}

static __forceinline const NiPoint3* GetDropLocation(PackageLocation* apLocation, TESObjectREFR* apGeneric)
{
    const NiPoint3* pDropLoc = nullptr;
    if (apLocation) {
        TESObjectREFR* pRef = FUN_140726700(apLocation);
        if (!pRef)
            pRef = apGeneric;
        if (pRef) {
            TESBoundObject* pBase = pRef->data.pObjectReference;
            if (pBase == DAT_1459d6f18 || pBase->IsHeadingMarker())
                pDropLoc = &pRef->data.Location;
        }
    }
    return pDropLoc;
}

static __forceinline bool IsBitSet(unsigned int auiFlags, int aiBit)
{
    return (auiFlags >> aiBit) & 1;
}

static __forceinline bool IsListEmpty(const BSSimpleList<ObjectstoAcquire*>* apList)
{
    return !apList->m_pkNext && !apList->m_item;
}

static __forceinline bool IsInteriorCell(TESObjectCELL* apCell)
{
    return (reinterpret_cast<const unsigned char*>(apCell)[0x40] & 1) != 0;
}

// src: PC_PDB_2019 0x140e81f30 AIProcess::ProcessEscortOneHour_MiddleHigh
bool FUN_140e81f30(AIProcess* apProcess, Actor* apActor)
{
    TESPackage* pPackage = FUN_140e2a710(apProcess);
    if (!pPackage)
        return false;
    unsigned int uiCount = 0;
    TESBoundObject* pObject = FUN_140d8de20(apActor, &uiCount);
    NiPointer<TESObjectREFR> spTarget;
    RefHandles::GetSmartPointer(apProcess->hTarget, spTarget);
    NiPointer<TESObjectREFR> spGeneric;
    RefHandles::GetSmartPointer(apProcess->hGenericLocation, spGeneric);
    if (!pObject) {
        if (!spTarget || !IsEscortTarget(apActor, spTarget)) {
            FUN_140e6fe70(apProcess, apActor);
            RefHandles::GetSmartPointer(apProcess->hTarget, spTarget);
            if (!spTarget || !IsEscortTarget(apActor, spTarget)) {
                FUN_140e2a800(apProcess, apActor, 1);
                FUN_140daf7c0(apActor);
                return false;
            }
        }
        if (apProcess->pAcquireObject) {
            NiPointer<TESObjectREFR> spHolder;
            RefHandles::GetSmartPointer(apProcess->pAcquireObject->hObject, spHolder);
            if (spHolder == apActor && FUN_1403fb480(apActor, apProcess->pAcquireObject->pObject))
                pObject = apProcess->pAcquireObject->pObject;
        }
    }

    Actor* pTargetActor = nullptr;
    if (spTarget)
        pTargetActor = AsActor(spTarget);
    if (pTargetActor && spTarget != apActor) {
        TESPackage* pTargetPackage = pTargetActor->pCurrentProcess->CurrentPackage.pPackage;
        if (pTargetActor != DAT_145aa4388 && (!pTargetPackage || (pTargetPackage->ucPackType != 1 && !FUN_140717cf0(pTargetPackage)))) {
            FUN_140e2a770(apProcess, 0);
            return false;
        }
    }

    NiPoint3 kDelta = apActor->data.Location;
    if (pTargetActor) {
        __declspec(align(16)) NiPoint3A kDiff;
        kDiff = apActor->data.Location - pTargetActor->data.Location;
        kDelta.y = kDiff.y;
        kDelta.x = kDiff.x;
        kDelta.z = kDiff.z;
    }
    float fRadius = 0.0f;
    if (pTargetActor) {
        int iRadius = FUN_1407295d0(pPackage->pPackTarg);
        if (iRadius <= 0)
            iRadius = 200;
        if (spTarget == DAT_145aa4388)
            fRadius = static_cast<float>(iRadius);
        else if (IsInteriorCell(apActor->pParentCell))
            fRadius = DAT_14371b000;
        else
            fRadius = static_cast<float>(iRadius) * DAT_14371afe8;
    }

    if (pPackage->pPackLoc && (*reinterpret_cast<const PackageVirtuals* const*>(pPackage))->IsActorAtLocation(pPackage, apActor, false, DAT_142c4b1f0, false)) {
        if (!pTargetActor) {
            PackageLocation* pLocation = pPackage->pPackLoc;
            PackageTarget* pTarget = pPackage->pPackTarg;
            if (pObject) {
                NiPointer<TESObjectREFR> spGenericHere;
                RefHandles::GetSmartPointer(apProcess->hGenericLocation, spGenericHere);
                TESObjectREFR* pDest = FUN_140726700(pPackage->pPackLoc);
                if (!pDest)
                    pDest = spGenericHere;
                if (pDest && FUN_1404011f0(pDest)) {
                    FUN_140d8dd60(apActor, pObject, pDest, FUN_14071c730(pPackage), uiCount);
                } else {
                    const NiPoint3* pDropLoc = GetDropLocation(pLocation, spGenericHere);
                    int iCount = 1;
                    if (!pTarget->GetTargReference().iBits)
                        iCount = FUN_14071c730(pPackage);
                    BGSObjectInstance kInstance(pObject, nullptr);
                    ObjectRefHandle hDropped;
                    (*reinterpret_cast<const ActorVirtuals* const*>(apActor))->AddObjectToContainer(apActor, &hDropped, kInstance, nullptr, iCount, pDropLoc, nullptr);
                }
                if (FUN_140729550(pTarget) == 0xb || (FUN_140729550(pTarget) >= 0x10 && FUN_140729550(pTarget) <= 0x14)) {
                    while (!IsListEmpty(&apProcess->ObjectList)) {
                        apProcess->pAcquireObject = apProcess->ObjectList.m_item;
                        FUN_140e34610(&apProcess->ObjectList, apProcess->pAcquireObject, nullptr, nullptr);
                        ObjectRefHandle hObject = apProcess->pAcquireObject->hObject;
                        FUN_140e2a2a0(apProcess, apActor, &hObject);
                        TESBoundObject* pItem = FUN_1403fb480(apActor, apProcess->pAcquireObject->pObject) ? apProcess->pAcquireObject->pObject : nullptr;
                        if (apProcess->pAcquireObject)
                            ReleaseOwner(reinterpret_cast<Owner_140e33e70*>(apProcess->pAcquireObject), 1);
                        apProcess->pAcquireObject = nullptr;
                        if (pDest && FUN_1404011f0(pDest)) {
                            FUN_140d8dd60(apActor, pItem, pDest, FUN_14071c730(pPackage), uiCount);
                        } else {
                            const NiPoint3* pDropLoc = GetDropLocation(pLocation, spGeneric);
                            int iCount = 1;
                            if (!pTarget->GetTargReference().iBits)
                                iCount = FUN_14071c730(pPackage);
                            BGSObjectInstance kInstance(pItem, nullptr);
                            ObjectRefHandle hDropped;
                            (*reinterpret_cast<const ActorVirtuals* const*>(apActor))->AddObjectToContainer(apActor, &hDropped, kInstance, nullptr, iCount, pDropLoc, nullptr);
                        }
                    }
                    ActorPackage* pActorPackage = apProcess->CurrentPackage.pPackage ? &apProcess->CurrentPackage : nullptr;
                    FUN_1403fe5f0(apActor, !(pActorPackage && IsBitSet(pActorPackage->iModifiedPackageFlag, 21)), true);
                }
                FUN_140e2a1f0(apProcess, true);
            }
            FUN_140e2a800(apProcess, apActor, 1);
            FUN_140daf7c0(apActor);
        } else {
            NiPoint3 kSpeedA;
            NiPoint3 kSpeedB;
            float fSpeedA = kSpeedA.Length();
            if (sqrtf(kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z) <= fRadius && !(fSpeedA > kSpeedB.Length())) {
                FUN_140e2a800(apProcess, apActor, 1);
                if (FUN_140e2a710(pTargetActor->pCurrentProcess)) {
                    FUN_140e2a800(pTargetActor->pCurrentProcess, apActor, 1);
                    if (FUN_140717cf0(FUN_140e2a710(pTargetActor->pCurrentProcess))) {
                        FUN_140e2a670(pTargetActor->pCurrentProcess, *apActor);
                        FUN_140e2a1f0(apProcess, true);
                        FUN_140e28f80(apProcess, apActor, false);
                        return false;
                    }
                }
            }
            FUN_140daf7c0(apActor);
        }
    }
    return false;
}
