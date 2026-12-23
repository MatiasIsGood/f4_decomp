// src/f4staging/f4blk_140700000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stddef.h>

// @f4 0x140704470
namespace f4m_140704470 {
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class AIProcess;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

void* AllocateDefaultAlignedBytes(size_t uiSize);

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y, RefManager>& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            RefManager::Acquire(aOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOld = pPtr;
        if (apPtr != pOld)
        {
            if (apPtr)
                RefManager::Acquire(apPtr);
            pPtr = apPtr;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }
    long uiRefCount;
};

struct BSPathingStart
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
};

struct BSPathingGoal
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint8_t uiUnknown38;   // meaning unknown
    uint8_t uiUnknown39;   // meaning unknown
    uint8_t uiUnknown3A;   // meaning unknown
    uint8_t uiRadiusFlags;   // name is a guess; the low two bits pick the goal radius kind (1 soft, 2 hard)
    uint32_t uiUnknown3C;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
};

struct BSPathingRestrictions
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

struct BSPathingSearchParameters
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
};

struct BSPathingActorAttributes
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

struct MovementActorAvoidanceParameters
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

struct MeanderSettingsData
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class IMovementParameters;
struct BSPathingStartArray;

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    BSTArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
    static void* operator new(size_t uiSize) { return AllocateDefaultAlignedBytes(uiSize); }
};

class TESObjectREFR;
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual void UnknownVirtual18();
    virtual float GetRefDistanceSqFrom(TESObjectREFR*) const;
    virtual bool IsRefAt(TESObjectREFR*) const;
    virtual float UnknownVirtual30() const;
    virtual const NiPoint3& UnknownVirtual38() const;
    virtual TESObjectCELL* UnknownVirtual40() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float UnknownVirtual58() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    long uiRefCount;
};

class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class ActorState
{
public:
    virtual ~ActorState();
    uint32_t uiUnknown08;   // meaning unknown; bits 14-16 are the flight state
    uint32_t uiUnknown0C;   // meaning unknown
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class TESForm;
class BGSLocation;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    void StopMoving(float);
    bool IsImmobile() const;
    void SetHeading(float);
    void BuildRequest(const BSTSmartPointer<BSPathingRequest>&, const NiPoint3&, TESObjectCELL*, TESWorldSpace*,
        float, BSPathingAvoidNodeArray*, bool);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>&);

    uint32_t m_uFlags;               // NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

static_assert(sizeof(BSPathingRequest) == 0x140, "BSPathingRequest size");
static_assert(sizeof(TESObjectREFR) == 0x110, "TESObjectREFR size");
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "Actor layout");

unsigned int FUN_14077b640();  // PathingRequest::GetClassType
unsigned int FUN_1407926c0();  // PathingRequestFly::GetClassType
void* FUN_140e2a710(AIProcess* pProcess);  // AIProcess::GetPackageThatIsRunning
bool FUN_140daf7e0(Actor* pActor);         // Actor::IsPathing (pack name; a second function under the same name)
bool FUN_140daf800(Actor* pActor);         // Actor::IsPathing

class BGSProcessParams
{
public:
    Actor* pActor;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcessContext
{
public:
    void SetNodeSucceeded();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureBase
{
public:
    static bool MountOrDismountHorse(BGSProcessContext& arContext, bool abRideHorse);
};

class IPackageDataAIWorldLocationHandle;

class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
protected:
    void ProcessLow(BGSProcessContext& arContext, bool abRideHorse);
    void ProcessNonHighFlight(BGSProcessContext& arContext);
    bool GetUseSoftRadius() const;

public:
    const IAIWorldLocation* pDestination;
    const IPackageDataAIWorldLocationHandle* pPackLocData;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    bool bNewPackage;
    bool bDoneClothesChange;
    bool bPreferPreferredPath;
    bool bAtDestination;
    bool bForceSoftRadius;
    bool bForceHardRadius;
    bool bIgnoreHeading;
    bool bSearchForLandingSite;
    bool bAllowWarpingInDialogue;
    bool bTriggeredLandingProcedure;
};

// src: PC_PDB_2019 0x140704470
void BGSProcedureTravelExecState::ProcessLow(BGSProcessContext& arContext, bool abRideHorse)
{
    Actor* pActor = arContext.rParams.pActor;
    bNewPackage = false;
    if (!pActor->pCurrentProcess || !FUN_140e2a710(pActor->pCurrentProcess) || FUN_140daf7e0(pActor))
        return;

    unsigned int flightState = (pActor->ActorState::uiUnknown08 >> 14) & 7;
    if (flightState != 0 && flightState != 5)
    {
        ProcessNonHighFlight(arContext);
        return;
    }

    // Drop a request left over from flying (reading of the check is a guess).
    if (spRequest.pPtr && FUN_14077b640() == FUN_1407926c0())
        spRequest = 0;

    bAtDestination = pDestination->IsRefAt(pActor);
    if (bAtDestination)
    {
        if (FUN_140daf800(pActor))
            pActor->StopMoving(1.0f);
        arContext.SetNodeSucceeded();
        return;
    }

    float fRadius = pDestination->UnknownVirtual58();
    bool bNotPathing = !FUN_140daf800(pActor);
    if (BGSProcedureBase::MountOrDismountHorse(arContext, abRideHorse))
        return;

    if (!bAtDestination)
    {
        if (bNotPathing && !pActor->IsImmobile())
        {
            AutoMemContext kContext(static_cast<MEM_CONTEXT>(0x4a), false, 0, 0);
            spRequest = new PathingRequest;
            pActor->BuildRequest(spRequest, pDestination->UnknownVirtual38(), pDestination->UnknownVirtual40(),
                pDestination->GetWorldSpace(), fRadius, 0, false);
            PathingRequest* pRequest = spRequest.pPtr;
            bool bSoftRadius = GetUseSoftRadius();
            pRequest->Goal.uiRadiusFlags &= ~3;
            pRequest->Goal.uiRadiusFlags |= bSoftRadius ? 1 : 2;
            pActor->SetPathfindingGoal(spRequest);
        }
    }
    else
    {
        if (pDestination->GetPathingShouldOrientAtEnd() && !bIgnoreHeading)
            pActor->SetHeading(pDestination->UnknownVirtual30());
        arContext.SetNodeSucceeded();
    }
}
}   // namespace f4m_140704470
