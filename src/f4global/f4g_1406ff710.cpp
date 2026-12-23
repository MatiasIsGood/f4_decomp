#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "Actor.h"
#include "AIProcess.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
template<class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* object) {
        if (m_pObject != object) {
            T* old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned bits = aHandle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(entry.spPointer.m_pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
enum SEX { SEX_MALE, SEX_FEMALE };
enum SIT_SLEEP_STATE { SS_SITTING = 3, SS_SLEEPING = 7 };

class TESObjectCELL {
public:
    char cellData[0x44];
    unsigned char cellState;
};

struct ReferenceMethods {
    void *inherited[140];
    void *(*Get3D)(TESObjectREFR *);
};
struct ActorMethods {
    void *inherited[145];
    TESRace *(*GetRace)(Actor *);
    void *actorMethods[59];
    void (*UseFurniture)(Actor *, TESObjectREFR *, unsigned);
};
struct StateMethods {
    void *inherited[35];
    void (*SetSitSleepState)(ActorState *, int);
};

extern bool FUN_140daf800(const Actor *);
extern bool FUN_14047c9a0(const TESObjectREFR *);
extern bool FUN_1403eb220(const TESObjectREFR *, const TESObjectREFR *, bool);
extern bool FUN_14047f770(const TESObjectREFR *, const Actor *, bool, bool);
extern unsigned FUN_140e75310(const AIProcess *);
extern bool FUN_14047c9d0(const TESObjectREFR *);
extern unsigned FUN_14047c640(TESObjectREFR *, Actor &, bool);
extern SEX FUN_140d74610(const Actor *);
extern bool FUN_14047c180(TESObjectREFR *, unsigned, Actor *, bool, bool);
extern void FUN_140e749c0(AIProcess *, Actor *, SIT_SLEEP_STATE);

// The handle getters return the address of the caller's result object in the second argument.
extern ActorHandle *FUN_140d89690(Actor *, ActorHandle *);
extern ActorHandle *FUN_14047bd90(const TESObjectREFR *, ActorHandle *, unsigned, bool);
// Both setters receive an address of a fresh handle copy in the third argument.
extern void FUN_140e77e90(AIProcess *, Actor &, ObjectRefHandle *);
extern void FUN_140e2a2a0(AIProcess *, Actor *, ObjectRefHandle *);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    struct IteratorBase { ~IteratorBase() {} };
    struct Iterator : IteratorBase {
        T *p;
        Iterator(T *p) : p(p) {}
        Iterator &operator++() { ++p; return *this; }
        T &operator*() const { return *p; }
        bool operator!=(const Iterator &rhs) const { return p != rhs.p; }
    };
    Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(data)); }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(data) + size); }
    __forceinline BSScrapArray() {}
    __forceinline ~BSScrapArray() {
        if (data) {
            T *item = static_cast<T *>(data);
            unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                item[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

namespace InteractionUtils {
struct MarkerData {
    unsigned uiIndex;
    BSScrapArray<unsigned> entries;
};
bool GetAllAvailableExitPoints(const TESObjectREFR &arInteractingObject, const TESRace &arInteractingRace, SEX aInteractingSex, bool abForPlayer, bool abCollideWithPlayer, TESObjectREFR &arInteractionObject, BSScrapArray<MarkerData> &arMarkerDataA);
}

// The current handle returns through a caller-owned slot in the second argument.
extern ObjectRefHandle *FUN_140e75370(const AIProcess *, ObjectRefHandle *);

class TESPackage;
struct AITargetContext {
    Actor *pActor;
    TESPackage *pPackage;
};

class IAITarget {
public:
    virtual ~IAITarget();
    virtual void vfp1(); virtual void vfp2(); virtual void vfp3();
    // The virtual getter writes its result to a handle before the context argument.
    virtual ObjectRefHandle *GetTargetHandle(ObjectRefHandle *, const AITargetContext &arContext) const;
    virtual void vfp5(); virtual void vfp6(); virtual void vfp7();
    virtual bool HasMoreTargets();
    virtual void NextTarget();
};

static inline bool IsDisabled(TESObjectREFR *ref) { return ((ref->iFormFlags >> 11) & 1) != 0; }

struct SleepExecState {
    virtual ~SleepExecState();
    IAITarget *pTarget;
    char targetState[16];
    bool bSleep;
};

struct PackageContext {
    Actor *pActor;
    TESPackage *pPackage;
    char packageData[36];
    bool bActive;
};

class BGSProcessContext {
public:
    PackageContext *pPackageContext;
    SleepExecState *pExecState;
    void SetNodeFailed();
};

extern Actor *DAT_1459d6fd0;

class BGSProcedureSleep {
public:
    virtual ~BGSProcedureSleep();
    virtual void vfq1();
    virtual void vfq2();
    virtual void vfq3();
    virtual void vfq4();
    virtual void vfq5();
    virtual void vfq6();
    virtual void vfq7();
    virtual void vfq8();
    virtual void InitExecState(BGSProcessContext &arContext) const;
    virtual void InitActorAnimPose(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406ff710
void BGSProcedureSleep::InitActorAnimPose(BGSProcessContext &arContext) const {
    SleepExecState *pExecState = arContext.pExecState;
    if (!arContext.pPackageContext->bActive)
        return;
    if (!pExecState->pTarget)
        InitExecState(arContext);
    IAITarget *pTarget = pExecState->pTarget;
    Actor *pActor = arContext.pPackageContext->pActor;
    AIProcess *pProcess = pActor->pCurrentProcess;
    if (!pTarget || FUN_140daf800(pActor) || !pProcess)
        return;
    TESPackage *pPackage = arContext.pPackageContext->pPackage;
    AITargetContext targContext = { pActor, pPackage };
    ObjectRefHandle hfurniture;
    pExecState->pTarget->GetTargetHandle(&hfurniture, targContext);
    NiPointer<TESObjectREFR> spfurniture;
    for (;;) {
        FUN_14000ab60(hfurniture, spfurniture);
        bool bMore = pExecState->pTarget->HasMoreTargets();
        TESObjectREFR *pFurniture = spfurniture.m_pObject;
        if (pFurniture && FUN_14047c9a0(pFurniture) && !IsDisabled(pFurniture) &&
            FUN_1403eb220(pFurniture, pActor, false) && FUN_14047f770(pFurniture, pActor, true, false)) {
            TESObjectCELL *pCell = pFurniture->pParentCell;
            unsigned iMarker = (unsigned)-1;
            bool bOccupied = false;
            if ((*reinterpret_cast<ReferenceMethods **>(pFurniture))->Get3D(pFurniture) || (pCell && pCell->cellState >= 2)) {
                bOccupied = true;
                ObjectRefHandle hCurrent;
                ActorHandle actorHandle, user;
                if (*FUN_140e75370(pProcess, &hCurrent) == hfurniture &&
                    *FUN_14047bd90(pFurniture, &user, FUN_140e75310(pProcess), false) == *FUN_140d89690(pActor, &actorHandle)) {
                    iMarker = FUN_140e75310(pProcess);
                    if (iMarker != (unsigned)-1)
                        goto found; // An occupied marker skips the reservation search.
                }
            }
            if (FUN_14047c9d0(pFurniture) == true) {
                Actor &actor = *arContext.pPackageContext->pActor;
                iMarker = FUN_14047c640(pFurniture, actor, true);
            } else {
                BSScrapArray<InteractionUtils::MarkerData> markerDataA;
                TESRace *pRace = (*reinterpret_cast<ActorMethods **>(pActor))->GetRace(pActor);
                if (pRace && InteractionUtils::GetAllAvailableExitPoints(
                        *pActor, *pRace, FUN_140d74610(pActor), pActor == DAT_1459d6fd0,
                        false, *pFurniture, markerDataA)) {
                    for (InteractionUtils::MarkerData &markerData : markerDataA) {
                        if (FUN_14047c180(pFurniture, markerData.uiIndex, pActor, true, false)) {
                            iMarker = markerData.uiIndex;
                            break;
                        }
                    }
                }
            }
            if (iMarker != (unsigned)-1) {
            found:
                if (bOccupied)
                    (*reinterpret_cast<StateMethods **>(static_cast<ActorState *>(pActor)))->SetSitSleepState(pActor, 0);
                ObjectRefHandle furniture = hfurniture;
                FUN_140e77e90(pProcess, *pActor, &furniture);
                ObjectRefHandle target = hfurniture;
                FUN_140e2a2a0(pProcess, pActor, &target);
                if (bOccupied)
                    (*reinterpret_cast<ActorMethods **>(pActor))->UseFurniture(pActor, pFurniture, iMarker);
                else
                    FUN_140e749c0(pActor->pCurrentProcess, pActor, pExecState->bSleep ? SS_SLEEPING : SS_SITTING);
                return;
            }
        }
        if (!bMore) {
            arContext.SetNodeFailed();
            return;
        }
        pExecState->pTarget->NextTarget();
        ObjectRefHandle next;
        hfurniture = *pExecState->pTarget->GetTargetHandle(&next, targContext);
    }
}
