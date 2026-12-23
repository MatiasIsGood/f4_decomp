// src/f4staging/f4blk_142520000_e_f5_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <utility>
#include "BSPathingLocation.h"
#include "IMovementState.h"

// @f4 0x14252e6e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14252e6e0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// The location constructors return their destination, which the assignment takes directly.
extern BSPathingLocation *FUN_142488da0(BSPathingLocation *);
extern BSPathingLocation *FUN_142489110(BSPathingLocation *, const NiPoint3 &,
                                        const BSPathingLocation &);
extern BSPathingLocation &FUN_1424891f0(BSPathingLocation *, const BSPathingLocation &);
extern void FUN_1424891c0(BSPathingLocation *);

class MovementErrorTracker {
  public:
    char Frames[24];
    float fTimeWindow, fTotalTime, fTotalError, fTotalErrorXY;
    float fTotalPredictedDisplacement, fTotalActualDisplacement;
    unsigned short ErrorBufferSize, ErrorFrameCurrentIndex;
    bool Buffering;
    void AddFrame(const NiPoint3 &, const NiPoint3 &, float);
    bool IsActorStuck() const;
};

class BSPathingAvoidNode {
  public:
    NiPoint3 Point1, Point2;
    float fRadius, fCost;
    enum AVOID_NODE_TYPE { kPoint } eType;
    BSPathingAvoidNode(const NiPoint3 &where, float radius, float cost)
        : Point1(where), fRadius(radius), fCost(cost), eType(kPoint) {}
};

template <int N> class BSTSmallArrayHeapAllocator;
template <> class BSTSmallArrayHeapAllocator<36> {
  public:
    unsigned capacityAndFlags;
    union {
        void *heap;
        unsigned char local[36];
    };
    unsigned QAllocSize() const { return capacityAndFlags & 0x7fffffff; }
    void *QBuffer() { return capacityAndFlags & 0x80000000 ? local : heap; }
};

template <>
class BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>
    : public BSTSmallArrayHeapAllocator<36>, public BSTArrayBase {};
typedef BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>> AvoidNodesArray;

// Add receives the array first and the node by rvalue reference.
// @f4-second-body 0x14252f370
unsigned FUN_14252f370(AvoidNodesArray *self, BSPathingAvoidNode &&amValue) {
    unsigned capacity = self->QAllocSize();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36>> allocator(self);
    unsigned index = self->AddUninitialized(allocator, capacity, sizeof(BSPathingAvoidNode));
    new (static_cast<BSPathingAvoidNode *>(self->QBuffer()) + index)
        BSPathingAvoidNode(std::move(amValue));
    return index;
}

struct BSPathingActorAttributes {
    float fRadius;
};

class BSPathingRequest {
  public:
    char requestData[192];
    BSPathingActorAttributes ActorAttributes;
};

class MovementMessage {
  public:
    virtual ~MovementMessage();
    long uiRefCount;
};

template <class T> struct MovementMessagePtr {
    T *pObject;
    MovementMessagePtr(const MovementMessagePtr &rhs) : pObject(rhs.pObject) {
        if (rhs.pObject)
            _InterlockedIncrement(&rhs.pObject->uiRefCount);
    }
    ~MovementMessagePtr() {
        T *message = pObject;
        if (message && _InterlockedDecrement(&message->uiRefCount) == 0)
            delete message;
    }
};

struct MovementDefaults {
    void *arbitrators[4];
    MovementMessagePtr<MovementMessage> spMessage;
};
extern MovementDefaults *DAT_146593dc0;
struct IMovementMessageInterface {
    virtual ~IMovementMessageInterface();
    virtual void ProcessMessages();
    virtual void QueueMessage(const MovementMessagePtr<MovementMessage> &);
};

struct IMovementQueryDesiredDeltas {
    virtual ~IMovementQueryDesiredDeltas();
    virtual float GetMovementSpeed() const;
    virtual void GetDirection(NiPoint3 &) const;
    virtual void GetVelocity(NiPoint3 &) const;
    virtual void GetPredictedLocation(NiPoint3 &) const;
};

struct IMovementControllerRegisterInterface {
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void UnregisterInterface();
    virtual void *GetInterface(const char *);
};
// Slots two and three fill the pathing location and world position respectively.
struct MovementLocationQueries {
    void *baseQueries[2];
    void (*GetPathingLocation)(const IMovementState *, BSPathingLocation &);
    void (*GetLocation)(const IMovementState *, NiPoint3 &);
};
extern char DAT_1465946a0[], DAT_146594b18[];
extern SettingT<INISettingCollection> DAT_1438a6ea0, DAT_1438a6f00, DAT_1438a6f18, DAT_1438a6f30;
extern const float DAT_142c4b1b8;

struct MovementPathManagerUpdateData {
    float fFrameDelta;
    int eState;
};

struct MovementPathManagerAgentReturnData {
    int eResult;
    BSPathingLocation FailureLocation;
    float fFailureRadius;
};

struct MovementAgent {
    virtual ~MovementAgent();
    long uiRefCount;
    IMovementState *pMovementState;
};

struct IMovementPathManagerAgent {
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData &,
                                   MovementPathManagerAgentReturnData &) = 0;
};

struct MovementPathManagerAgent : MovementAgent, IMovementPathManagerAgent {};

struct IMovementQueryStaticAvoider {
    virtual ~IMovementQueryStaticAvoider();
};

struct IMovementSetStaticAvoider {
    virtual ~IMovementSetStaticAvoider();
};

class MovementPathManagerAgentStaticAvoider : public MovementPathManagerAgent,
                                              public IMovementQueryStaticAvoider,
                                              public IMovementSetStaticAvoider {
  public:
    unsigned MyID;
    IMovementControllerRegisterInterface *pRegisterInterface;
    MovementErrorTracker ErrorTracker;
    AvoidNodesArray AvoidNodes;
    BSPathingRequest *spRequest;
    float fErrorDistanceThreshold, fErrorTimeThreshold;
    int eState;
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData &,
                                   MovementPathManagerAgentReturnData &);
};

// src: PC_PDB_2019 0x14252e6e0
void MovementPathManagerAgentStaticAvoider::PathManagerUpdate(
    const MovementPathManagerUpdateData &arUpdateData,
    MovementPathManagerAgentReturnData &arReturnData) {
    arReturnData.eResult = 0;
    if (arUpdateData.eState != 0)
        return;
    NiPoint3 currentLocation;
    const MovementLocationQueries *queries =
        *reinterpret_cast<const MovementLocationQueries *const *>(pMovementState);
    queries->GetLocation(pMovementState, currentLocation);
    NiPoint3 lastPredictedLocation(currentLocation);
    if (pRegisterInterface) {
        IMovementQueryDesiredDeltas *prediction =
            static_cast<IMovementQueryDesiredDeltas *>(pRegisterInterface->GetInterface(DAT_146594b18));
        if (prediction && prediction->GetMovementSpeed() > DAT_142c4b1b8)
            prediction->GetPredictedLocation(lastPredictedLocation);
    }
    ErrorTracker.AddFrame(lastPredictedLocation, currentLocation, arUpdateData.fFrameDelta);
    if (eState == 0 && ErrorTracker.fTotalTime > fErrorTimeThreshold &&
        ErrorTracker.fTotalError > ErrorTracker.fTotalPredictedDisplacement * DAT_1438a6f00.uValue.f) {
        if (ErrorTracker.fTotalPredictedDisplacement > fErrorDistanceThreshold ||
            ErrorTracker.IsActorStuck()) {
            arReturnData.eResult = 4;
            NiPoint3 nodeLocation(lastPredictedLocation);
            NiPoint3 delta = lastPredictedLocation - currentLocation;
            delta.Unitize();
            nodeLocation += delta * spRequest->ActorAttributes.fRadius;
            FUN_14252f370(&AvoidNodes,
                          BSPathingAvoidNode(nodeLocation, spRequest->ActorAttributes.fRadius,
                                             DAT_1438a6f18.uValue.f));
            if (DAT_1438a6ea0.uValue.b && pRegisterInterface) {
                IMovementMessageInterface *queue = static_cast<IMovementMessageInterface *>(
                    pRegisterInterface->GetInterface(DAT_1465946a0));
                if (queue) {
                    MovementMessagePtr<MovementMessage> message = DAT_146593dc0->spMessage;
                    queue->QueueMessage(message);
                }
            }
            BSPathingLocation actorLoc;
            FUN_142488da0(&actorLoc);
            queries = *reinterpret_cast<const MovementLocationQueries *const *>(pMovementState);
            queries->GetPathingLocation(pMovementState, actorLoc);
            BSPathingLocation failure;
            FUN_1424891f0(&arReturnData.FailureLocation,
                          *FUN_142489110(&failure, nodeLocation, actorLoc));
            FUN_1424891c0(&failure);
            arReturnData.fFailureRadius = DAT_1438a6f30.uValue.f;
            FUN_1424891c0(&actorLoc);
        } else {
            arReturnData.eResult = 1;
        }
    }
}
}   // namespace f4m_14252e6e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
