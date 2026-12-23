// src/f4staging/f4blk_140f30000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// @f4 0x140f3d7e0
namespace f4m_140f3d7e0 {
extern SettingT<INISettingCollection> DAT_143799e98; // bWarpOnConsecutiveFailures:Pathfinding
extern SettingT<INISettingCollection> DAT_143799eb0; // iWarpMaxPathFailureCount:Pathfinding
extern SettingT<INISettingCollection> DAT_143799f10; // fMinFailureDistance:Pathfinding

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct BSIntrusiveRefCounted {
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* pPtr;
};

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& aOther);
    bool IsCloseTo(const BSPathingLocation& aOther, float afDistance) const;

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingStart : public BSPathingLocation {
public:
    unsigned int uiUnknown30; // meaning unknown
};

class BSPathingGoal {
public:
    NiPoint3 ptUnknown00;      // meaning unknown
    float fUnknown0C;          // meaning unknown
    BSPathingLocation Unknown10; // meaning unknown
    unsigned int uiUnknown40, uiUnknown44, uiUnknown48; // meaning unknown
};

class BSPathingRestrictions {
public:
    void* pUnknown00; // meaning unknown
    unsigned int uiUnknown08, uiUnknown0C, uiUnknown10, uiUnknown14; // meaning unknown
};

class BSPathingSearchParameters {
public:
    unsigned int uiUnknown00, uiUnknown04;     // meaning unknown
    unsigned short uiUnknown08, uiUnknown0A;   // meaning unknown
};

class BSPathingActorAttributes {
public:
    float fUnknown00; // meaning unknown
    unsigned int uiUnknown04, uiUnknown08; // meaning unknown
    void* pUnknown10;          // meaning unknown
    unsigned int uiUnknown18;  // meaning unknown; bit 10 allows warping (guess)
    unsigned char uiUnknown1C; // meaning unknown
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    ~BSPathingSolution();
};

class BSActorPathingMessageQueue;

class BSPathManager {
public:
    static BSPathManager* QInstance();
    bool BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                   const BSTSmartPointer<BSActorPathingMessageQueue>& aspQueue, bool abFlag);
};

// Actor, only as far as its ActorState base.
class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };

class TESForm {
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    long uiRefCount;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

template <class Event>
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR {
    unsigned long long uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28; // meaning unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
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

class MagicTarget {
public:
    virtual ~MagicTarget();
    void* pUnknown08;          // meaning unknown
    unsigned char uiUnknown10; // meaning unknown
};

class IMovementState {
public:
    virtual ~IMovementState();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10(BSPathingLocation& arLocation) const; // fills the pathing location
    void GetPathingLocation(BSPathingLocation& arLocation) const { UnknownVirtual10(arLocation); }
};

class ActorState : public IMovementState {
public:
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiUnknown0C; // meaning unknown
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {};

// The movement planner classes.
class MovementAgent {
public:
    virtual ~MovementAgent();
    unsigned int uiUnknown08;       // meaning unknown
    IMovementState* pMovementState; // inferred from the default movement state
};

class IMovementPlannerAgent {
public:
    virtual ~IMovementPlannerAgent();
};

class MovementPlannerAgent : public MovementAgent, public IMovementPlannerAgent {};

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

class IMovementSetWarp : public IMovementInterface {
public:
    virtual void OnPathFailed(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                              const BSTSmartPointer<BSPathingSolution>& aspPath) = 0;
    // Slots 0x10-0x28: not used here.
    virtual void UnknownVirtual10() = 0;
    virtual void UnknownVirtual18() = 0;
    virtual void UnknownVirtual20() = 0;
    virtual void UnknownVirtual28() = 0;
    virtual void ResetStateToIdle() = 0;
};

class IMovementControllerRegisterInterface;

class MovementPlannerAgentWarp : public MovementPlannerAgent, public IMovementSetWarp {
public:
    virtual void OnPathFailed(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                              const BSTSmartPointer<BSPathingSolution>& aspPath);
    virtual void ResetStateToIdle();

private:
    enum STATE { Idle = 0, State1 = 1, State2 = 2, State3 = 3, State4 = 4 }; // names other than Idle unknown

    bool BuildBackwardRequest(BSTSmartPointer<BSPathingRequest>& aspOutRequest,
                              const BSPathingRequest& arPreviousRequest,
                              BSTSmartPointer<BSPathingSolution> aspPath);
    bool BuildForwardRequest(BSTSmartPointer<BSPathingRequest>& aspOutRequest,
                             const BSPathingRequest& arPreviousRequest);

    BSPathingLocation LastFailureLocation;
    BSPathingLocation WarpLocation;
    float fWarpTimer;
    Actor* pActor;
    BSTSmartPointer<BSActorPathingMessageQueue> spBackwardPathQueue;
    BSTSmartPointer<BSActorPathingMessageQueue> spForwardPathQueue;
    IMovementControllerRegisterInterface* pRegisterInterface;
    STATE eState;
    unsigned int uiPathFailureCount;
    BSSpinLock Lock;
    bool ForceWarpBehavior;
    bool DisableWarping;
};

// src: PC_PDB_2019 0x140f3d7e0
void MovementPlannerAgentWarp::OnPathFailed(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                                            const BSTSmartPointer<BSPathingSolution>& aspPath)
{
    BSAutoLock<BSSpinLock> lock(Lock);
    if (pActor && DAT_143799e98.uValue.b && !DisableWarping) {
        bool bWarpAllowed = (aspRequest->ActorAttributes.uiUnknown18 >> 10) & 1; // name guessed
        if (!bWarpAllowed) {
            ResetStateToIdle();
            return;
        }
        switch (eState) {
        case Idle:
            eState = State1;
            uiPathFailureCount = 0;
            break;
        case State1:
            break;
        case State2:
            return;
        case State3:
            return;
        case State4:
            eState = State3;
            return;
        default:
            return;
        }
        BSPathingLocation actorLoc;
        pActor->GetPathingLocation(actorLoc);
        if (uiPathFailureCount > 0 && !actorLoc.IsCloseTo(LastFailureLocation, DAT_143799f10.uValue.f))
            uiPathFailureCount = 0;
        LastFailureLocation = actorLoc;
        ++uiPathFailureCount;
        if (uiPathFailureCount >= DAT_143799eb0.uValue.u || ForceWarpBehavior) {
            BSTSmartPointer<BSPathingRequest> spbackwardPathRequest;
            BSTSmartPointer<BSPathingRequest> spforwardPathRequest;
            if (BuildBackwardRequest(spbackwardPathRequest, *aspRequest, aspPath)
                && BuildForwardRequest(spforwardPathRequest, *aspRequest)) {
                BSPathManager::QInstance()->BuildPath(spbackwardPathRequest, spBackwardPathQueue, true);
                BSPathManager::QInstance()->BuildPath(spforwardPathRequest, spForwardPathQueue, true);
                eState = State2;
            }
        }
    }
}
}   // namespace f4m_140f3d7e0

// @f4 0x140f3de60
namespace f4m_140f3de60 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, unsigned*) throw();
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool) throw();
extern void FUN_141b0f2e0(MemoryManager*, void*, bool) throw();
static inline MemoryManager* Memory() throw() {
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
    return &DAT_1438cc980;
}
struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() throw() {}
    virtual bool Check() = 0;
};
struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    float minZ, maxZ;
};
struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilterCheckDeltaZ {
    unsigned char ucTraversalFlags;
    FindTriangleForLocationTraversableFilter(unsigned char, float, float) throw();
    bool Check();
};
class BSPathingLocation {
public:
    NiPoint3 Location;
    void* pNavMesh;
    void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    BSPathingLocation() throw();
    ~BSPathingLocation() throw();
    BSPathingLocation& operator=(const BSPathingLocation&) throw();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter&) throw();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter&) throw();
    bool HasNavMeshData() const throw();
};
struct MovementState {
    struct Methods {
        void* identity[2];
        void (*getPathingLocation)(MovementState*, BSPathingLocation&);
        void* orientationAndSpeed[8];
        float (*getMovementRadius)(MovementState*);
        void* dimensions[2];
        float (*getMovementHeight)(MovementState*);
    } *methods;
};
class Actor {
public:
    char actorData[0x128];
    MovementState movement;
    unsigned char GetTraversalFlags() const throw();
};
extern bool FUN_140d719e0(const Actor*) throw();
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy=BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer(T* p=0) : ptr(p) { if (p) p->IncRefCount(); }
    BSTSmartPointer(const BSTSmartPointer& p) : ptr(p.ptr) { if (ptr) ptr->IncRefCount(); }
    ~BSTSmartPointer() throw() { T* old=ptr; if (old) old->DecRefCount(); }
    operator bool() const { return ptr != 0; }
    T* operator->() const { return ptr; }
    void Assign(const BSTSmartPointer& p) {
        T* old=ptr;
        if (old != p.ptr) {
            if (p.ptr) p.ptr->IncRefCount();
            ptr=p.ptr;
            if (old) old->DecRefCount();
        }
    }
    void Set(T* p) {
        T* old=ptr;
        if (p != old) {
            if (p) p->IncRefCount();
            ptr=p;
            if (old) old->DecRefCount();
        }
    }
};
struct BSVirtualPathingNode { BSPathingLocation Location; void* spActionAtNode; };
class BSPathingSolution {
public:
    long refs;
    unsigned solutionFlags;
    unsigned capacity;
    union { void* data; unsigned char embedded[0x70]; } nodes;
    unsigned count, arrayAlignment;
    int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
    void IncRefCount() { _InterlockedIncrement(&refs); }
    ~BSPathingSolution() throw();
    static void operator delete(void* p) throw() { FUN_141b0f2e0(Memory(),p,false); }
    void DecRefCount() { if (!_InterlockedDecrement(&refs)) delete this; }
    __forceinline const BSVirtualPathingNode* LastLoaded() const {
        if (iLastLoadedVirtualNodeIndex >= 0) {
            const unsigned index = static_cast<unsigned>(iLastLoadedVirtualNodeIndex);
            const BSVirtualPathingNode* data;
            if (capacity & 0x80000000) data = reinterpret_cast<const BSVirtualPathingNode*>(nodes.embedded);
            else data = static_cast<const BSVirtualPathingNode*>(nodes.data);
            return data + index;
        }
        return 0;
    }
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator*) throw();
extern void FUN_141b10d00(BSTArrayBase*) throw();
class AvoidArray;
extern void FUN_1406d84d0(AvoidArray*) throw();
extern unsigned FUN_140f3e6a0(AvoidArray*, const NiPoint3&, float, float, int) throw();
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};
class BSPathingAvoidNode;
class AvoidArray : public BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator> {
public:
    long refs;
    static void* operator new(size_t bytes) throw() { return FUN_141b0efd0(Memory(),bytes,0,false); }
    __forceinline AvoidArray() throw() {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
        refs=0;
    }
    void IncRefCount() { _InterlockedIncrement(&refs); }
    void DecRefCount() { FUN_1406d84d0(this); }
};
struct BSPathingStart { BSPathingLocation Location; float Tangent; };
struct BSPathingGoal { NiPoint3 TargetPoint; float fTargetAngleTolerance; BSPathingLocation Location; float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal; };
struct BSPathingRestrictions {
    BSTSmartPointer<AvoidArray> spAvoidNodeArray;
    char AreaRestrictions[16];
};
struct BSPathingSearchParameters {
    float fPreferredCostFactor, fTangentSmoothingFactor;
    unsigned short uiRetryCount, uiFlags;
};
struct BSPathingActorAttributes {
    float fRadius, fHeight, fFloatHeight;
    void* spLockData;
    unsigned uiData;
    unsigned char ucTraversalFlags;
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest() throw();
    long refs;
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    char requestData[0x140 - 0xe0];
    void IncRefCount() { _InterlockedIncrement(&refs); }
    void DecRefCount() { if (!_InterlockedDecrement(&refs)) delete this; }
    void SetStart(const BSPathingLocation& loc) {
        unsigned char flags=Start.Location.uiClientData;
        Start.Location=loc;
        Start.Location.uiClientData=flags;
    }
    void SetGoal(const BSPathingLocation& loc) {
        unsigned char flags=Goal.Location.uiClientData;
        Goal.Location=loc;
        Goal.Location.uiClientData=flags;
    }
};
extern void FUN_1424c26d0(BSPathingRequest*, void const*) throw();
class PathingRequest : public BSPathingRequest {
public:
    static void* operator new(size_t bytes) throw() { return FUN_141b0efd0(Memory(),bytes,0,false); }
    PathingRequest() throw();
};
class MovementAvoidancePriority {
public:
    unsigned iPriority, iTieBreaker;
    MovementAvoidancePriority() : iPriority(~0u), iTieBreaker(0) {}
};
class IMovementAvoidanceManager {
public:
    struct AvoidanceData {
        NiPoint3 Location, MovementDirection;
        MovementAvoidancePriority Priority;
        unsigned ActorID;
        float ActorRadius, MovementSpeed;
    };
    virtual ~IMovementAvoidanceManager();
    virtual unsigned GetNClosestActorsWithinRangeOfPoint(const NiPoint3&, float, AvoidanceData*, unsigned) const = 0;
};
extern IMovementAvoidanceManager* DAT_145ad2fc0;
class MovementPlannerAgentWarp {
    char agentState[0x10];
    MovementState* movement;
    char warpState[0x90-0x18];
    Actor* pActor;
    bool BuildBackwardRequest(BSTSmartPointer<BSPathingRequest>&,const BSPathingRequest&,BSTSmartPointer<BSPathingSolution>);
};

// src: PC_PDB_2019 0x140f3de60
bool MovementPlannerAgentWarp::BuildBackwardRequest(BSTSmartPointer<BSPathingRequest>& aspOutRequest,
        const BSPathingRequest& arPreviousRequest, BSTSmartPointer<BSPathingSolution> aspFailedPath) {
    bool result = false;
    if (pActor) {
        BSPathingLocation backwardEndLoc;
        movement->methods->getPathingLocation(movement,backwardEndLoc);
        FindTriangleForLocationTraversableFilter filter(pActor->GetTraversalFlags(),0.0f,64.0f);
        backwardEndLoc.ResolveToClosestNavmeshAndTriangle(filter);
        BSPathingLocation backwardStartLoc;
        bool usePath=aspFailedPath;
        if (usePath) usePath=aspFailedPath->count > 1 && aspFailedPath->iLastLoadedVirtualNodeIndex != -1;
        if (usePath) {
            result=true;
            backwardStartLoc=aspFailedPath->LastLoaded()->Location;
        } else {
            backwardStartLoc=arPreviousRequest.Goal.Location;
            FindTriangleForLocationTraversableFilter filter2(pActor->GetTraversalFlags(),0.0f,64.0f);
            result=backwardStartLoc.ResolveNavMeshInfo(filter2) && backwardStartLoc.HasNavMeshData();
        }
        if (result) {
            aspOutRequest.Set(new PathingRequest);
            aspOutRequest->ActorAttributes.ucTraversalFlags=pActor->GetTraversalFlags();
            aspOutRequest->SetStart(backwardStartLoc);
            aspOutRequest->SetGoal(backwardEndLoc);
            IMovementAvoidanceManager::AvoidanceData avoidActorsA[32];
            unsigned count=DAT_145ad2fc0->GetNClosestActorsWithinRangeOfPoint(backwardEndLoc.Location,512.0f,avoidActorsA,32);
            if (count) {
                BSTSmartPointer<AvoidArray> nodes(new AvoidArray);
                for (unsigned i=0; i<count; ++i) {
                    const NiPoint3& position = avoidActorsA[i].Location;
                    float radius = avoidActorsA[i].ActorRadius;
                    FUN_140f3e6a0(nodes.ptr,position,radius,radius,2);
                }
                aspOutRequest->Restrictions.spAvoidNodeArray.Assign(nodes);
            }
            aspOutRequest->SearchParameters.uiFlags |= 1;
            BSPathingRequest* request=aspOutRequest.ptr;
            if (FUN_140d719e0(pActor)) request->ActorAttributes.ucTraversalFlags |= 2;
            else request->ActorAttributes.ucTraversalFlags &= ~2u;
            float radius = pActor->movement.methods->getMovementRadius(&pActor->movement);
            aspOutRequest->ActorAttributes.fRadius = radius;
            float height = pActor->movement.methods->getMovementHeight(&pActor->movement);
            aspOutRequest->ActorAttributes.fHeight = height;
            FUN_1424c26d0(aspOutRequest.ptr,&arPreviousRequest.ActorAttributes.spLockData);
        }
    }
    return result;
}
}   // namespace f4m_140f3de60
