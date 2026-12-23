#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <float.h>
#include <intrin.h>
#include <new>

class BGSProcedureSandboxExecState;
class BSFurnitureMarker;
class TESIdleForm;
class TESQuest;
struct REFR_LOCK;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

#include "NiPointer.h"

// Our stand-in for BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry.
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The mutable handle lookup keeps each resolved target live through the settle call.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                   NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// The const handle lookup keeps spallowedTarget non-escaped across PackageTarget::GetRef.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        BSHandleRefObject* object = rEntry.spPointer;
        spSmartPointerOut = static_cast<TESObjectREFR*>(object);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// PC_PDB_2019 BSPointerHandleManagerInterface and BSPointerHandleSmartPointer wrappers.
class HandleManager {};
template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spOut) {
        return FUN_14000ab60(aHandle, spOut);
    }
    static bool GetSmartPointer(const ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spOut) {
        return FUN_14000ac90(aHandle, spOut);
    }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
template <class Manager> class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(const ObjectRefHandle& aHandle) { Manager::GetSmartPointer(aHandle, *this); }
    BSPointerHandleSmartPointer(ObjectRefHandle& aHandle) { Manager::GetSmartPointer(aHandle, *this); }
    // Q14: Our Get/IsValid helpers align the inline layer count for the tail-loop base/index tie (L0475).
    TESObjectREFR* Get() const { return static_cast<TESObjectREFR*>(*this); }
    bool IsValid() const { return Get() != 0; }
};
typedef BSPointerHandleSmartPointer<RefManager> RefHandleSmartPointer;

// These member calls pass the object first. The sex and package enums travel as 32-bit integers.
extern bool FUN_14047f770(const TESObjectREFR* self, const Actor* apTestOwner, bool abUseFaction,
                          bool abRequiresOwner);                                  // TESObjectREFR::IsAnOwner
extern bool FUN_140da7680(const Actor* self, TESObjectREFR* apObjectRef);         // Actor::CanChildUseObject
extern REFR_LOCK* FUN_14047fee0(const TESObjectREFR* self);                       // TESObjectREFR::GetLock
extern void FUN_1403f4c10(TESObjectREFR* self, bool abVal);            // TESObjectREFR::SetBypassHavokSettleOnLoad
inline void SetBypassHavokSettleOnLoad(TESObjectREFR* self, bool abVal) { FUN_1403f4c10(self, abVal); }
extern int FUN_140d74630(const Actor* self);                                      // Actor::GetAnimationSex (enum SEX)
extern bool FUN_140328bd0(TESObjectREFR& arActorRef, TESObjectREFR& arActivatorRef);   // TESObjectACTI::GetCanInteract
extern bool FUN_1406faf80(TESObjectREFR* apRef, TESForm* apAllowedTargetDefinition,
                          bool abRecurseIntoLists);                               // anonymous IsTargetRefAllowed
extern bool FUN_14071e0c0(TESForm* apForm, int aeType);               // TESPackage::FormMatchesPackageObjectType

// GetHandle passes the return buffer after the reference object, requiring a member call.
class RefrCalls {
public:
    ObjectRefHandle FUN_140411410();
};

inline bool ActorIsChild(Actor* apActor) {
    typedef bool (*Slot)(Actor*);
    return (*reinterpret_cast<Slot**>(apActor))[126](apActor);
}
inline TESRace* ActorGetRace(Actor* apActor) {
    typedef TESRace* (*Slot)(Actor*);
    return (*reinterpret_cast<Slot**>(apActor))[145](apActor);
}

struct REFR_LOCK {
    unsigned char cBaseLevel;
    void* pKey;
    char cFlags;
    unsigned int uiNumTries;
};

class TESFurniture {
public:
    bool CanSleepOn();
    bool IsSpecial();
    char furnitureData[0x188];
    BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator> MarkersArray;
};

class BGSIdleCollection {
public:
    bool HasIdleForActor(Actor* apActor, TESObjectREFR* apTargetRef);
};
class BGSIdleMarker {
public:
    char markerData[0xb8];
    BGSIdleCollection idleCollection;
    char collectionData[0x1f];
    void* pAnimArchType;
    void* pFlavorAnim;
};

class IAIWorldLocation {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsRefAtLocation(TESObjectREFR* apRef) const;
    virtual void Slot6();
    virtual const NiPoint3& GetLocation() const;
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual bool IsUnbounded() const;
};

class AITargetContext {
public:
    AITargetContext(TESObjectREFR& arUser, const TESQuest* apQuest) : rUser(arUser), pQuest(apQuest) {}
    TESObjectREFR& rUser;
    const TESQuest* pQuest;
};

enum PACK_TARG_TYPE {};
enum PACKAGE_OBJECT_TYPE {};
class PackageTarget {
public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
    ObjectRefHandle GetRef(AITargetContext& arContext) const;
    // The caller tests the full pointer and passes it to IsTargetRefAllowed as a form.
    TESForm* FUN_140729530() const;
};

struct EVENT_COLLECT_FILTER {
    EVENT_COLLECT_FILTER();
    unsigned int AnimationFilter;
    bool bDefaultCheckConditions;
};

class SubgraphIdentifier;
// The out-of-line constructor takes the address of the embedded identifier.
extern SubgraphIdentifier* FUN_1414a5bd0(SubgraphIdentifier* self);
class SubgraphIdentifier {
public:
    SubgraphIdentifier() { FUN_1414a5bd0(this); }
    unsigned __int64 ulIdentifier;
};

// BSScrapArray with PC_PDB_2019 Reserve, QSize, DestructItems and Clear(bool) layers.
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    __forceinline void Reserve(unsigned int auiReserveSize) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        this->InitialReserve(functor, auiReserveSize, sizeof(T));
    }
    explicit BSScrapArray(unsigned int auiReserveSize) { Reserve(auiReserveSize); }
    unsigned int QSize() const { return this->size; }
    // Our typed wrapper over BSScrapArrayAllocator::QBuffer().
    T* QBufferTyped() { return static_cast<T*>(this->QBuffer()); }
    __forceinline void DestructItems(unsigned int auiStart, unsigned int auiCount) {
        T* p = QBufferTyped() + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i, ++p)
            p->~T();
    }
    __forceinline void Clear(bool abFreeMemory) {
        if (this->QBuffer()) {
            DestructItems(0, QSize());
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
    __forceinline ~BSScrapArray() { Clear(true); }
    T& operator[](int i) { return QBufferTyped()[i]; }
};

namespace AnimationSystemUtils {
struct UtilsClipData {
    ~UtilsClipData();
    const void* pClipData;
    const void* pAnimData;
    float fPlaybackSpeed;
    float fMotionWeight;
    float fCurrentTime;
};
}

namespace InteractionUtils {
struct EntryPoint {
    NiPoint3 Position;
    const TESIdleForm* pIdle;
    SubgraphIdentifier SubGraphID;
    float fRotation;
    float fLeftFootAnimTime;
    float fRightFootAnimTime;
};
struct InteractionData {
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    SubgraphIdentifier Identifier;
    const BSFixedString DynamicAnimationFilename;
    const TESIdleForm& rIdleToPlay;
};
struct MarkerData {
    unsigned int iMarkerId;
    BSScrapArray<EntryPoint> EntriesA;
};
}
// Both routines pass sex as a 32-bit enum. CollectInteractionData passes the role the same way.
extern bool FUN_140199140(const TESRace& arRaceC, int aeSexC, bool abFirstC, int aeRoleC, unsigned int auiActionC,
                          const TESObjectREFR* apActionRefrC, const TESObjectREFR& arInteractionRefrC,
                          const EVENT_COLLECT_FILTER* apFilterC,
                          BSScrapArray<InteractionUtils::InteractionData>& arEntryDataA);   // CollectInteractionData
extern bool FUN_14019b1c0(TESObjectREFR& arInteractingObject, const TESRace& arInteractingRace, int aInteractingSex,
                          bool abForPlayer, bool abCollideWithPlayer, TESObjectREFR& arInteractionObject,
                          BSScrapArray<InteractionUtils::MarkerData>& arMarkerDataA);   // GetAllAvailableEntryPoints

// PC_PDB_2019 SandBoxTarget (4-arg constructor: hTarget, eProcedure, iBaseScore, iFurnitureIndex).
struct SandBoxTarget {
    // Q14: Our helper keeps the settle call in its own inline frame (symbol-key count, L0475).
    __forceinline void NotifyBypassHavokSettle() {
        RefHandleSmartPointer ref(hTarget);
        if (ref.IsValid())
            SetBypassHavokSettleOnLoad(ref.Get(), true);
    }
    SandBoxTarget(const ObjectRefHandle& ahTarget, int aeProcedure, int aiBaseScore = 1, unsigned int aiFurnitureIndex = ~0u)
        : hTarget(ahTarget), eProcedure(aeProcedure), iBaseScore(aiBaseScore), iFurnitureIndex(aiFurnitureIndex),
          iCachedScore(0) {
        NotifyBypassHavokSettle();
    }
    // Our accessors for operator==; hTarget == rhs.hTarget uses kit BSUntypedPointerHandle::operator== (0x14000a410).
    const ObjectRefHandle& GetTarget() const { return hTarget; }
    int GetProcedure() const { return eProcedure; }
    bool operator==(const SandBoxTarget& rhs) const { return GetTarget() == rhs.GetTarget() && GetProcedure() == rhs.GetProcedure(); }
    // Q14: Explicit field-by-field copy constructor keeps the 5 AddUnique sites matching.
    SandBoxTarget(const SandBoxTarget& other)
        : hTarget(other.hTarget), eProcedure(other.eProcedure), iBaseScore(other.iBaseScore),
          iFurnitureIndex(other.iFurnitureIndex), iCachedScore(other.iCachedScore) {}
    ObjectRefHandle hTarget;
    int eProcedure;
    int iBaseScore;
    unsigned int iFurnitureIndex;
    int iCachedScore;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long uiRefCount;
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
};
// Our stand-in for PC_PDB_2019 BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>.
struct PathReqRefPolicy {
    static void Release(BSPathingRequest* p) {
        if (p && p->DecRef() == 0)
            delete p;
    }
};
struct PathReqSmartPtr {
    BSPathingRequest* _ptr;
    PathReqSmartPtr() : _ptr(0) {}
    ~PathReqSmartPtr() { PathReqRefPolicy::Release(_ptr); }
};
class SandboxFurnitureInfo {
public:
    SandboxFurnitureInfo()
        : uiCurrentPathToEntryIndex(0), spPathToRequest(), uiCurrentPathToMarkerID(~0u), bHasWalkingEnter(false) {}
    ~SandboxFurnitureInfo() {}
    unsigned int uiCurrentPathToEntryIndex;
    PathReqSmartPtr spPathToRequest;
    InteractionUtils::EntryPoint CurrentPathToEntry;
    unsigned int uiCurrentPathToMarkerID;
    unsigned int uiCurrentProcedureTargetIndex;
    bool bHasWalkingEnter;
};
// The furniture array is the receiver and the temporary is passed by address.
extern unsigned int FUN_1406fcbd0(BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>* self,
                                  SandboxFurnitureInfo&& amValue);

// PC_PDB_2019 ArrayEqualFunctor and free Find<T, ArrayEqualFunctor<T, T>> (cf. 0x140fbcce0).
template <class T, class U> struct ArrayEqualFunctor {
    bool operator()(const T& a, const U& b) const { return a == b; }
};
template <class T, class Functor, class ArrayT, class U>
static __forceinline unsigned int Find(const ArrayT& arArray, const U& arItem, unsigned int auiStartIndex, const Functor& arFunctor) {
    unsigned int idx = ~0u;
    for (unsigned int i = auiStartIndex; i < arArray.GetSize() && idx == ~0u; ++i) {
        if (arFunctor(arArray[i], arItem))
            idx = i;
    }
    return idx;
}

// Our stand-in for PC_PDB_2019 SandBoxTargetArray / BSTArray<T, BSTArrayHeapAllocator>
// with PDB AddUninitialized, ConstructItems, Add, Find and AddUnique layers.
template <class T> class SandboxArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
    T* GetBuffer() { return static_cast<T*>(this->QBuffer()); }
    const T* GetBuffer() const { return static_cast<const T*>(this->QBuffer()); }
    const T& operator[](unsigned int i) const { return GetBuffer()[i]; }
    T& operator[](unsigned int i) { return GetBuffer()[i]; }
    unsigned int GetSize() const { return this->size; }
    __forceinline unsigned int Find(const T& item, unsigned int auiStartIndex = 0) const {
        ArrayEqualFunctor<T, T> eq;
        return ::Find<T>(*this, item, auiStartIndex, eq);
    }
    // Q14: Our Contains helper aligns the inline symbol-key count for the tail-loop ucomiss tie (L0475).
    __forceinline bool Contains(const T& item) const { return Find(item, 0) != ~0u; }
    __forceinline void AddUnique(const T& item) {
        if (!Contains(item)) {
            Add(item);
        }
    }
    __forceinline void ConstructItems(unsigned int auiStart, unsigned int auiCount, const T& arValue) {
        T* pItem = GetBuffer() + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i, ++pItem)
            new (pItem) T(arValue);
    }
    __forceinline unsigned int AddUninitialized() {
        unsigned int cap = this->QAllocSize();
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, cap, sizeof(T));
    }
    __forceinline unsigned int Add(const T& item) {
        unsigned int next = AddUninitialized();
        if (next != ~0u)
            ConstructItems(next, 1, item);
        return next;
    }
};

class BGSProcedureSandboxExecState {
public:
    // Q14: Our bit-flag and member accessors keep the inline symbol-key count aligned for L0475.
    bool TestFlag(unsigned int bit) const { return ((uiBitFlag >> bit) & 1) != 0; }
    bool GetAllowSleep() const { return TestFlag(1); }
    bool GetAllowSpecial() const { return TestFlag(6); }
    bool GetAllowSitting() const { return TestFlag(4); }
    bool GetAllowFurniture() const { return TestFlag(0); }
    bool GetAllowIdleMarkers() const { return TestFlag(3); }
    __forceinline void AddPotentialTarget(const SandBoxTarget& arTarget) { PotentialTargets.AddUnique(arTarget); }
    __forceinline unsigned int GetNumPotentialFurnitures() const { return PotentialFurnitures.GetSize(); }
    bool GetUseOwnedOnly() const { return bUseOwnedOnly; }
    const IAIWorldLocation* GetLocation() const { return pLocation; }
    float GetHeightUp() const { return HeightUp; }
    float GetHeightDown() const { return HeightDown; }
    void SetHasBed(bool abVal) { bBed = abVal; }
    void SetHasChair(bool abVal) { bChair = abVal; }

    void* vftable;
    int eState;
    SandboxArray<SandBoxTarget> PotentialTargets;
    SandboxArray<SandboxFurnitureInfo> PotentialFurnitures;
    const IAIWorldLocation* pLocation;
    const PackageTarget* pAllowedTargets;
    void* spPathRequest;
    void* spPathToFurnitureQueue;
    int iNumPendingPathRequests;
    unsigned int uiBitFlag;
    int eProcedure;
    void* pProcedureExecState;
    char TargetWrapper[32];
    float fProcedureDuration;
    float fLastTimeChanged;
    float NextTimeToChangeLocations;
    float NextTimeToScanWorld;
    float AtLocationLongEnough;
    int iIdleMarkers;
    float HeightUp;
    float HeightDown;
    ObjectRefHandle hCurrentTargetObject;
    unsigned char cCurrentTargetMarker;
    ObjectRefHandle hPrevTargetObject;
    unsigned int iActivityStartDay;
    float fActivityStartHour;
    float fActivityDuration;
    float fEnergy;
    float fMinWanderDist;
    int eActivity;
    unsigned char ucProcedureWeight[7];
    bool bStarted;
    bool bShouldPickNewProcedure;
    bool bChair;
    bool bBed;
    bool bWanderPreferred;
    bool bMightHaveNextLocation;
    bool bReservationWasStolen;
    bool bUseOwnedOnly;
    bool bSceneFiller;

protected:
    static bool EvaluateReferenceforUse(TESObjectREFR* apRef, __int64 aiFilterData);
};

struct SandboxScanData {
    Actor* pActor;
    TESQuest* pQuest;
    BGSProcedureSandboxExecState* pState;
    const PackageTarget* pAllowedTargets;
    float fRadius;
    void* pPackageLocation;
    const IAIWorldLocation* pFilter;
};

// Our inline wrappers for TESForm/TESObjectREFR flag and field getters (kit headers are data-only).
inline bool FormFlag(const TESForm* apForm, unsigned int bit) { return (apForm->iFormFlags >> bit) & 1; }
inline bool IsDeleted(const TESForm* f) { return FormFlag(f, 5); }
inline bool IsIgnored(const TESForm* f) { return FormFlag(f, 14); }
inline bool IsDisabled(const TESForm* f) { return FormFlag(f, 11); }
inline TESForm* GetBaseObject(const TESObjectREFR* r) { return reinterpret_cast<TESForm*>(r->data.pObjectReference); }
inline ENUM_FORM_ID GetFormType(const TESForm* f) { return static_cast<ENUM_FORM_ID>(f->cFormType); }
inline float GetPositionZ(const TESObjectREFR* r) { return r->data.Location.z; }

// src: PC_PDB_2019 0x1406f7dc0
bool BGSProcedureSandboxExecState::EvaluateReferenceforUse(TESObjectREFR* apRef, __int64 aiFilterData) {
    SandboxScanData* pdata = reinterpret_cast<SandboxScanData*>(aiFilterData);
    Actor* pactor = pdata->pActor;
    TESQuest* pquest = pdata->pQuest;
    BGSProcedureSandboxExecState* pstate = pdata->pState;
    const IAIWorldLocation* pfilter = pdata->pFilter;
    const PackageTarget* pallowed = pdata->pAllowedTargets;
    ENUM_FORM_ID eformType = GetFormType(GetBaseObject(apRef));
    if (!pstate || !pactor->data.pObjectReference)
        return false;
    if (pstate->GetUseOwnedOnly() && !FUN_14047f770(apRef, pactor, true, true))
        return false;
    if (IsDeleted(apRef) || IsIgnored(apRef) || IsDisabled(apRef))
        return false;
    if (ActorIsChild(pactor) && !FUN_140da7680(pactor, apRef))
        return false;
    ObjectRefHandle href = reinterpret_cast<RefrCalls*>(apRef)->FUN_140411410();
    RefHandleSmartPointer spref(href);
    if (apRef->GetIgnoredBySandbox())
        return false;
    if (pstate->GetLocation()->IsUnbounded()) {
        float fheight = GetPositionZ(apRef) - pstate->GetLocation()->GetLocation().z;
        if (fheight > pstate->GetHeightUp() || fheight < pstate->GetHeightDown())
            return false;
    }
    bool ballowed = true;
    if (pfilter) {
        ballowed = pfilter->IsRefAtLocation(apRef);
        if (!ballowed)
            return false;
    }
    if (pallowed) {
        PACK_TARG_TYPE etargType = pallowed->GetTargType();
        switch (etargType) {
        case 1: {
            TESForm* pform = pallowed->FUN_140729530();
            if (pform)
                ballowed = FUN_1406faf80(apRef, pform, true);
            break;
        }
        case 2: {
            PACKAGE_OBJECT_TYPE eobjectType = pallowed->GetTargObjectType();
            if (eobjectType)
                ballowed = FUN_14071e0c0(apRef, eobjectType);
            break;
        }
        case 6:
            ballowed = apRef == pactor;
            break;
        case 0:
        case 3:
        case 4:
        case 8: {
            AITargetContext targetContext(*pactor, pquest);
            RefHandleSmartPointer spallowedTarget(pallowed->GetRef(targetContext));
            ballowed = apRef == spallowedTarget;
            break;
        }
        }
    }
    if (!ballowed)
        return false;
    switch (eformType) {
    case 0x2a:
    case 0x37: {
        if (FUN_14047fee0(apRef) && (FUN_14047fee0(apRef)->cFlags & 1) != 0)
            return false;
        TESFurniture* pfurniture = reinterpret_cast<TESFurniture*>(apRef->data.pObjectReference);
        if (pfurniture->MarkersArray.size == 0)
            return false;
        if (!FUN_140328bd0(*pactor, *apRef))
            return false;
        if (!FUN_14047f770(apRef, pactor, true, false))
            return false;
        TESRace* prace = ActorGetRace(pactor);
        if (!prace)
            return false;
        EVENT_COLLECT_FILTER filter;
        BSScrapArray<InteractionUtils::InteractionData> interactionTempA(9);
        if (FUN_140199140(*prace, FUN_140d74630(pactor), false, 2, 0x8a, pactor, *apRef, &filter, interactionTempA)) {
            if (pfurniture->CanSleepOn()) {
                if (pstate->GetAllowSleep()) {
                    pstate->AddPotentialTarget(SandBoxTarget(href, 1, 1, pstate->GetNumPotentialFurnitures()));
                    pstate->SetHasBed(true);
                }
            } else if (pfurniture->IsSpecial()) {
                if (pstate->GetAllowSpecial())
                    pstate->AddPotentialTarget(SandBoxTarget(href, 6, 1, pstate->GetNumPotentialFurnitures()));
            } else {
                if (pstate->GetAllowSitting()) {
                    pstate->AddPotentialTarget(SandBoxTarget(href, 0, 1, pstate->GetNumPotentialFurnitures()));
                    pstate->SetHasChair(true);
                }
                if (pstate->GetAllowFurniture()) {
                    pstate->AddPotentialTarget(SandBoxTarget(href, 3, 1, pstate->GetNumPotentialFurnitures()));
                    pstate->SetHasChair(true);
                }
            }
            unsigned int uiindex = FUN_1406fcbd0(&pstate->PotentialFurnitures, SandboxFurnitureInfo());
            bool bwalkingEnter = false;
            BSScrapArray<InteractionUtils::MarkerData> markersA;
            if (spref.IsValid())
                FUN_14019b1c0(*pactor, *prace, FUN_140d74630(pactor), false, true, *spref, markersA);
            for (unsigned int i = 0; i < markersA.size && !bwalkingEnter; ++i) {
                for (unsigned int j = 0; j < markersA[i].EntriesA.size && !bwalkingEnter; ++j) {
                    if (markersA[i].EntriesA[j].fLeftFootAnimTime != FLT_MAX ||
                        markersA[i].EntriesA[j].fRightFootAnimTime != FLT_MAX)
                        bwalkingEnter = true;
                }
            }
            pstate->PotentialFurnitures[uiindex].bHasWalkingEnter = bwalkingEnter;
        }
        break;
    }
    case 0x31: {
        if (!pstate->GetAllowIdleMarkers())
            return false;
        if (!FUN_14047f770(apRef, pactor, true, false))
            return false;
        BGSIdleMarker* pmarker = reinterpret_cast<BGSIdleMarker*>(apRef->data.pObjectReference);
        if (pmarker->idleCollection.HasIdleForActor(pactor, apRef) || pmarker->pAnimArchType || pmarker->pFlavorAnim)
            pstate->AddPotentialTarget(SandBoxTarget(href, 5));
        break;
    }
    }
    return false;
}
