// src/f4staging/f4blk_142500000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14250a1c0
namespace f4m_14250a1c0 {
class BSPathingCell;
class BSPathingRequest;

namespace Movement
{
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (uint32_t i = 0; i < 28; ++i) {
                values[i] = 0.0f;
            }
        }
        float values[28];
    };
}

typedef Movement::MaxSpeeds MovementRates;

void FUN_142488da0(void*);
const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& FUN_142489a50(const class BSPathingLocation*) throw();
void FUN_1424891c0(void*);
float FUN_1424eb130(float, const Movement::MaxSpeeds&, bool);
bool FUN_1424ea5d0(const NiPoint3&, const NiPoint3&, float, float, const MovementRates&);

class BSPathingLocation
{
public:
    BSPathingLocation() { FUN_142488da0(this); }
    ~BSPathingLocation() { FUN_1424891c0(this); }
    NiPoint3 pos;
    uint8_t pad[0x1e];
    uint8_t flags;
    uint8_t pad2[0x5];
};

class MovementState
{
public:
    virtual void F0() const;
    virtual void F1() const;
    virtual void GetLocation(BSPathingLocation& location) const;
    virtual void F3() const;
    virtual void GetRotation(NiPoint3A& rotation) const;
    virtual void F5() const;
    virtual void F6() const;
    virtual void F7() const;
    virtual void F8() const;
    virtual void F9() const;
    virtual bool GetMaxSpeeds(Movement::MaxSpeeds& maxSpeeds) const;
};

class SpeedProvider
{
public:
    virtual void F0();
    virtual float GetSpeed();
};

class BSPathingCell
{
public:
    virtual void F0();
    virtual void F1();
    virtual void F2();
    virtual void F3();
    virtual void F4();
    virtual void F5();
    virtual void F6();
    virtual void F7();
    virtual void F8();
    virtual void F9();
    virtual void F10();
    virtual bool CanReach(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& cell);
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class MovementAgentPathFollowerStandard
{
public:
    bool FUN_14250a1c0(const BSPathingRequest& arRequestC) const;
};

bool MovementAgentPathFollowerStandard::FUN_14250a1c0(const BSPathingRequest& arRequestC) const
{
    Movement::MaxSpeeds maxSpeeds;

    bool result = true;
    const MovementState* state = *reinterpret_cast<const MovementState* const*>(
        reinterpret_cast<const uint8_t*>(this) + 0x10);

    if (state->GetMaxSpeeds(maxSpeeds)) {
        BSPathingLocation curLoc;

        state = *reinterpret_cast<const MovementState* const*>(
            reinterpret_cast<const uint8_t*>(this) + 0x10);
        state->GetLocation(curLoc);

        if (*reinterpret_cast<BSPathingCell* const*>(&FUN_142489a50(&curLoc)) != 0) {
            const uint8_t* requestBytes = reinterpret_cast<const uint8_t*>(&arRequestC);
            const BSPathingLocation* requestLocation =
                reinterpret_cast<const BSPathingLocation*>(requestBytes + 0x58);

            if (static_cast<uint32_t>(requestLocation->flags & 2) <= 0u &&
                *reinterpret_cast<BSPathingCell* const*>(&FUN_142489a50(requestLocation)) != 0 &&
                (*reinterpret_cast<BSPathingCell* const*>(&FUN_142489a50(&curLoc)))->CanReach(FUN_142489a50(requestLocation))) {
                SpeedProvider* speedProvider =
                    *reinterpret_cast<SpeedProvider* const*>(requestBytes + 0x100);

                if (speedProvider != 0) {
                    float speed = FUN_1424eb130(
                        speedProvider->GetSpeed(), maxSpeeds, false);

                    NiPoint3A curEuler;
                    curEuler.x = DAT_145c08da0;
                    curEuler.y = DAT_145c08da4;
                    curEuler.z = DAT_145c08da8;

                    state = *reinterpret_cast<const MovementState* const*>(
                        reinterpret_cast<const uint8_t*>(this) + 0x10);
                    state->GetRotation(curEuler);

                    result = FUN_1424ea5d0(
                        curLoc.pos,
                        requestLocation->pos,
                        curEuler.z,
                        speed,
                        maxSpeeds);
                }
            }
        }
    }

    return result;
}
}   // namespace f4m_14250a1c0

// @f4 0x14250a7b0
namespace f4m_14250a7b0 {
struct PathFollowerStateUpdateData;

struct PathFollowerActionPrepareData {
    float normalizedSpeed;
};

class IPathFollowerAction {
public:
    virtual ~IPathFollowerAction();
    virtual bool Init(const PathFollowerStateUpdateData& update, float parameter, float& actionParameter);
    virtual bool Prepare(const PathFollowerStateUpdateData& update, PathFollowerActionPrepareData& data);
};

class MovementMessage {
public:
    virtual ~MovementMessage();
    virtual unsigned GetMessageType() const;
    virtual void GetClassType() const;
    virtual void Write() const;
    virtual void Read();
    virtual void CopyTo() const;
    virtual IPathFollowerAction* AsPathFollowerAction();

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(0) {}
    ~BSTSmartPointer()
    {
        RefCount::Release(object);
    }
    T* operator->() const { return object; }
    T* get() const { return object; }

private:
    T* object;
};

class BSPathingNode {
public:
    bool GetActionAtNode(BSTSmartPointer<MovementMessage>& message) const;
    bool IsTeleportDoorNode() const;

private:
    unsigned char nodeData[0x48];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(data)[index]; }
};

class BSPathingSolution {
public:
    const BSPathingNode* GetLastNode() const
    {
        if (!nodes.size) {
            return 0;
        }
        return &nodes[nodes.size - 1];
    }

    unsigned char solutionData[0x80];
    unsigned int virtualNodeCount;
    unsigned char virtualPathData[8];
    unsigned int lastVirtualNode;
    BSTArray<BSPathingNode> nodes;
    unsigned char detailedPathData[4];
    bool partialPath;
};

class IMovementSpeedParameters {
public:
    virtual ~IMovementSpeedParameters();
    virtual float GetNormalizedSpeed() const;
};

class BSPathingRequest {
public:
    unsigned char requestData[0x90];
    float normalizedSpeedAtGoal;
    unsigned char goalData[0x6c];
    const IMovementSpeedParameters* speedParameters;
};

class MovementAgentPathFollowerStandard {
    enum State {
        StartPath = 1,
        PlayStartIdle = 2,
        RotateTowardsPath = 3,
        MoveTowardsHalfwayPoint = 4,
        PlayEndIdle = 6,
        RotateTowardsGoal = 7,
        WaitForFullStop = 8,
        MoveTowardsGoal = 13,
        FollowDynamicPath = 15,
        RotateTowardsHalfwayPoint = 16,
        RotateDuringPath = 17
    };

    bool IsUsingDetailedPath() const
    {
        return (state == StartPath || state == PlayStartIdle || state == RotateTowardsPath ||
                state == MoveTowardsHalfwayPoint || state == PlayEndIdle || state == RotateTowardsGoal ||
                state == WaitForFullStop || state == MoveTowardsGoal || state == FollowDynamicPath ||
                state == RotateTowardsHalfwayPoint || state == RotateDuringPath) &&
            solution.get() && solution->nodes.size != 0;
    }

    void PrepareActionAtNode(const PathFollowerStateUpdateData& update, unsigned int nodeIndex);

    unsigned char followerData[0x1a8];
    State state;
    BSTSmartPointer<BSPathingRequest> request;
    BSTSmartPointer<BSPathingSolution> solution;
    unsigned char actionData[0x28];
    float actionSpeed;
    unsigned char actionTiming[0xc];
    bool useDefaultAction;
};

// src: reasoned name, confirmed by the registered symbol
void MovementAgentPathFollowerStandard::PrepareActionAtNode(const PathFollowerStateUpdateData& update, unsigned int nodeIndex)
{
    const BSPathingSolution& path = *solution.get();
    useDefaultAction = true;
    BSTSmartPointer<MovementMessage> message;
    if (nodeIndex < path.nodes.size) {
        const BSPathingNode* pathNodes = static_cast<const BSPathingNode*>(path.nodes.data);
        if (pathNodes[nodeIndex].GetActionAtNode(message)) {
            IPathFollowerAction* action = message->AsPathFollowerAction();
            PathFollowerActionPrepareData data = { 0.0f };
            if (action && action->Prepare(update, data)) {
                const float speed = data.normalizedSpeed;
                useDefaultAction = false;
                actionSpeed = speed;
                return;
            }
            actionSpeed = request->speedParameters->GetNormalizedSpeed();
            return;
        }
    }

    float speed = 0.0f;
    if (IsUsingDetailedPath()) {
        const BSPathingNode* lastNode = solution->GetLastNode();
        if (!lastNode || (!solution->partialPath && solution->lastVirtualNode == solution->virtualNodeCount - 1 && !lastNode->IsTeleportDoorNode())) {
            speed = request->normalizedSpeedAtGoal;
        }
    }
    actionSpeed = speed;
}
}   // namespace f4m_14250a7b0
