// src/f4staging/f4blk_142500000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x142508810
namespace f4m_142508810 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float GetZAngleFromVector() const;

    float x, y, z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    explicit NiPoint3A(const NiPoint3& point) : NiPoint3(point) {}
    NiPoint3A operator-(const NiPoint3A& right) const
    {
        NiPoint3A result;
        _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&right.x)));
        return result;
    }

private:
    NiPoint3A() {}
    float w;
};

class BSPathingSolution;
class BSPathingRequest {
public:
    float GetActorRadius() const { return actorRadius; }

private:
    unsigned char requestData[0xc0];
    float actorRadius;
};

struct PathFollowerStateUpdateData {
    NiPoint3A position;
    float pitch;
    float roll;
    float yaw;
};

class PathFollowerStateFollowPathToParameter {
public:
    static bool ComputeCurrentPathDirection(const BSPathingSolution& path, const NiPoint3A& pathOffset,
                                            float actorRadius, float parameter, const NiPoint3A& pathStart,
                                            NiPoint3A& direction);
};

extern "C" const NiPoint3 DAT_145c08da0;
extern "C" const NiPoint3 DAT_1438487e0;
extern "C" const float DAT_1438a6078;
extern "C" const float DAT_1438a6024;

struct BSPathingFaceTarget {
    enum Mode { kAngle = 1 };

    BSPathingFaceTarget(float angle, float angleTolerance, float distanceTolerance)
        : mode(kAngle), target(DAT_1438487e0), angle(angle), angleTolerance(angleTolerance),
          distanceTolerance(distanceTolerance) {}

    Mode mode;
    NiPoint3 target;
    float angle;
    float angleTolerance;
    float distanceTolerance;
};

class IPathFollowerState {
public:
    virtual ~IPathFollowerState();
};

class PathFollowerStateTurnToAngle : public IPathFollowerState {
public:
    void Init(const BSPathingFaceTarget& faceTarget);

private:
    BSPathingFaceTarget faceTarget;
};

struct IMovementState;
class MovementAgent {
public:
    virtual ~MovementAgent();

protected:
    unsigned int refCount;
    const IMovementState* movementState;
};

struct IMovementPlannerAgent { virtual ~IMovementPlannerAgent(); };
struct IMovementPathManagerAgent { virtual ~IMovementPathManagerAgent(); };
struct IMovementQueryPathFollowing { virtual ~IMovementQueryPathFollowing(); };
struct IMovementSetPathFollowing { virtual ~IMovementSetPathFollowing(); };
struct IMovementPlayIdleResult { virtual ~IMovementPlayIdleResult(); };
struct IMovementHandlerAgent { virtual ~IMovementHandlerAgent(); };
struct IMovementTweenerAgent { virtual ~IMovementTweenerAgent(); };

class BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lockState;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T& operator*() const { return *pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent {
    void StartRotateTowardsPathState(const PathFollowerStateUpdateData& update);

    enum State { kRotatingTowardsPath = 3 };
    unsigned char precedingStates[0x18];
    PathFollowerStateTurnToAngle turnToAngle;
    unsigned char otherPathStates[0xf0];
    NiPoint3A pathStart;
    float currentParameter;
    unsigned char goalParameters[0xc];
    BSReadWriteLock pathLock;
    State state;
    BSTSmartPointer<BSPathingRequest> request;
    BSTSmartPointer<BSPathingSolution> solution;
    unsigned char pathStateData[0x18];
    IPathFollowerState* activeState;
};

// src: PC_PDB_2019 0x142508810
void MovementAgentPathFollowerStandard::StartRotateTowardsPathState(const PathFollowerStateUpdateData& update)
{
    NiPoint3A direction(DAT_145c08da0);
    PathFollowerStateFollowPathToParameter::ComputeCurrentPathDirection(
        *solution, pathStart - update.position, request->GetActorRadius(), currentParameter, pathStart, direction);

    const float tolerance = DAT_1438a6024 * DAT_1438a6078;
    const float angle = direction.x == 0.0f && direction.y == 0.0f ? update.yaw : direction.GetZAngleFromVector();
    const BSPathingFaceTarget faceTarget(angle, tolerance, tolerance);
    turnToAngle.Init(faceTarget);
    activeState = &turnToAngle;
    state = kRotatingTowardsPath;
}
}   // namespace f4m_142508810

// @f4 0x142508960
namespace f4m_142508960 {
// FUN_142508960  src: PDB 1.10.155 (MovementAgentPathFollowerStandard::StartRotateDuringPathState)

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_1438a6078;
extern float DAT_1438a6024;
extern float DAT_1438487e0;
extern float DAT_1438487e4;
extern float DAT_1438487e8;

struct PathFollowerStateUpdateData {
    uint8_t unk_00[0x18];
    float angle;  // +0x18
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    float GetZAngleFromVector() const;
};

// The engine's aligned point sits at a 16-byte boundary.
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

struct BSPathingFaceTarget {
    uint32_t type;      // +0x00
    NiPoint3 location;  // +0x04
    float angle;        // +0x10
    float minSpeed;     // +0x14
    float maxSpeed;     // +0x18
};

class PathFollowerStateFollowPathToParameter {
public:
    static bool ComputeCurrentMovementDirection(const PathFollowerStateUpdateData& data, NiPoint3A& direction);
};

class PathFollowerStateTurnToAngle {
public:
    void Init(const BSPathingFaceTarget& target);
};

class MovementAgentPathFollowerStandard {
public:
    uint8_t unk_00[0x68];               // +0x000
    PathFollowerStateTurnToAngle turnToAngle;  // +0x068
    uint8_t unk_69[0x13f];              // +0x069
    uint32_t state;                     // +0x1a8
    uint8_t unk_1ac[0x2c];              // +0x1ac
    PathFollowerStateTurnToAngle* currentState;  // +0x1d8
};

uint32_t FUN_142508960(MovementAgentPathFollowerStandard* agent, const PathFollowerStateUpdateData& data)
{
    NiPoint3A direction;
    direction.x = DAT_145c08da0;
    direction.y = DAT_145c08da4;
    direction.z = DAT_145c08da8;
    PathFollowerStateFollowPathToParameter::ComputeCurrentMovementDirection(data, direction);

    float turnSpeed = DAT_1438a6024 * DAT_1438a6078;
    float angle = (direction.x == 0.0f && direction.y == 0.0f) ? data.angle : direction.GetZAngleFromVector();

    BSPathingFaceTarget target;
    target.type = 1;
    target.location.x = DAT_1438487e0;
    target.location.y = DAT_1438487e4;
    target.location.z = DAT_1438487e8;
    target.angle = angle;
    target.minSpeed = turnSpeed;
    target.maxSpeed = turnSpeed;

    PathFollowerStateTurnToAngle* turnState = &agent->turnToAngle;
    turnState->Init(target);

    uint32_t nextState = agent->state != 4 ? 0x11 : 0x10;
    agent->currentState = turnState;
    agent->state = nextState;
    return nextState;
}
}   // namespace f4m_142508960
