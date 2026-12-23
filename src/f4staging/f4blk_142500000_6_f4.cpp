// src/f4staging/f4blk_142500000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "IMovementInterface.h"
#include <xmmintrin.h>

// @f4 0x142506540
namespace f4m_142506540 {
class BSPathingRequest;

// src: PC_PDB_2019 0x141b10930, 0x141b10bf0
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PC_PDB_2019 0x14249df60, 0x14249e0b0
class BSPathingSolution
{
public:
    bool FindPointOnPath(float afFirstParameter, float afDistance, bool abUseSplineLength, float& arfRetParameter,
                         NiPoint3A& arRetPoint, float afTolerance) const;
    bool FindTangentOnPath(float afParameter, NiPoint3& arRetTangent) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    BSTArrayHeapAllocator CurrentPathingNodesAllocator;
    BSTArrayBase CurrentPathingNodesBase;
};

class MovementAgent
{
public:
    virtual ~MovementAgent();

    uint64_t unk08;
    uint64_t unk10;
};

struct IMovementPlannerAgent : public IMovementInterface
{
};

struct IMovementPathManagerAgent : public IMovementInterface
{
};

class IMovementQueryPathFollowing : public IMovementInterface
{
public:
    virtual bool FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent,
                                 float& arParameter) const;
};

struct IMovementSetPathFollowing : public IMovementInterface
{
};

class IMovementPlayIdleResult : public IMovementInterface
{
};

struct IMovementHandlerAgent : public IMovementInterface
{
};

struct IMovementTweenerAgent : public IMovementInterface
{
};

// src: PC_PDB_2019 0x142506540
class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent
{
public:
    enum PATH_FOLLOWER_STATE
    {
        IDLE = 0,
        PATH_START = 1,
        PLAYING_START_IDLE = 2,
        ROTATE_BEFORE_MOVING = 3,
        FOLLOWING_PATH_FIRST_HALF = 4,
        UNUSED_WAS_PICK_END_IDLE = 5,
        PLAYING_END_IDLE = 6,
        ROTATE_AFTER_MOVING = 7,
        WAITING_FOR_FULL_STOP = 8,
        PATH_INTERRUPTED = 9,
        LOADED_PATH_COMPLETE = 10,
        WAITING_FOR_PATH_UPDATE = 11,
        PATH_COMPLETE = 12,
        FOLLOWING_PATH_SECOND_HALF = 13,
        WAITING_TO_PLAY_PATH_START_IDLE = 14,
        DOING_SHORTCUT = 15,
        ROTATE_WHILE_MOVING_FIRST_HALF = 16,
        ROTATE_WHILE_MOVING_SECOND_HALF = 17
    };

    virtual bool FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent,
                                 float& arParameter) const;

    bool HasValidPath() const
    {
        return (eState == PATH_START || eState == PLAYING_START_IDLE || eState == ROTATE_BEFORE_MOVING ||
                eState == FOLLOWING_PATH_FIRST_HALF || eState == PLAYING_END_IDLE || eState == ROTATE_AFTER_MOVING ||
                eState == WAITING_FOR_FULL_STOP || eState == FOLLOWING_PATH_SECOND_HALF || eState == DOING_SHORTCUT ||
                eState == ROTATE_WHILE_MOVING_FIRST_HALF || eState == ROTATE_WHILE_MOVING_SECOND_HALF) &&
               spPath != 0 && spPath->CurrentPathingNodesBase.size != 0;
    }

    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    NiPoint3A LastMovementEuler;
    NiPoint3A LastPointOnPath;
    float fLastParameter;
    unsigned int MyID;
    void* pRegisterInterface;
    mutable BSReadWriteLock Lock;
    PATH_FOLLOWER_STATE eState;
    BSPathingRequest* spRequest;
    BSPathingSolution* spPath;
};

// src: PC_PDB_2019 0x142506540
bool MovementAgentPathFollowerStandard::FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent,
                                                        float& arParameter) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
    bool bResult = false;
    if (HasValidPath())
    {
        bResult = spPath->FindPointOnPath(fLastParameter, afDistance, true, arParameter, arRetPoint, 1.0f) &&
                  spPath->FindTangentOnPath(arParameter, arRetTangent);
    }
    return bResult;
}
}   // namespace f4m_142506540

// @f4 0x142506640
namespace f4m_142506640 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class IMovementState {
public:
    bool IsCharacterStateGroundBased() const;
};

class MovementAgent {
public:
    virtual ~MovementAgent();

protected:
    char agentContext[8];
    IMovementState* movementState;
};

class IMovementPlannerAgent {
public:
    virtual ~IMovementPlannerAgent();
};
class IMovementPathManagerAgent {
public:
    virtual ~IMovementPathManagerAgent();
};
class IMovementQueryPathFollowing {
public:
    virtual ~IMovementQueryPathFollowing();
    virtual bool FindClosestPointOnPath(const NiPoint3A& position, float& parameter,
                                        NiPoint3A& closestPoint, NiPoint3A& direction) const = 0;
};
class IMovementSetPathFollowing {
public:
    virtual ~IMovementSetPathFollowing();
};
class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
};
class IMovementHandlerAgent {
public:
    virtual ~IMovementHandlerAgent();
};
class IMovementTweenerAgent {
public:
    virtual ~IMovementTweenerAgent();
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t owningThread;
    uint32_t lockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator bool() const { return pointer != 0; }
    T* operator->() const { return pointer; }
    T& operator*() const { return *pointer; }

private:
    T* pointer;
};

class BSPathingNode;

class BSPathingSolution {
public:
    void FUN_14249e350(const NiPoint3& position, float startParameter, float& parameter,
                       NiPoint3& closestPoint);
    void FUN_14249e380(const NiPoint3& position, float startParameter, float& parameter,
                       NiPoint3& closestPoint);

    char pathData[0x90];
    BSTArray<BSPathingNode> detailedPath;
};

class BSPathingRequest {
public:
    char requestData[0xc0];
    float pathRadius;
};

class PathFollowerStateFollowPathToParameter {
public:
    static bool ComputeCurrentPathDirection(const BSPathingSolution& solution,
                                            const NiPoint3A& offsetToPath, float pathRadius,
                                            float parameter, const NiPoint3A& closestPoint,
                                            NiPoint3A& direction);
};

class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent {
public:
    bool FindClosestPointOnPath(const NiPoint3A& position, float& parameter,
                                NiPoint3A& closestPoint, NiPoint3A& direction) const override;

private:
    enum PathState {
        StartingPath = 1,
        PlayingStartIdle = 2,
        RotatingTowardsPath = 3,
        MovingTowardsHalfwayPoint = 4,
        PlayingEndIdle = 6,
        RotatingTowardsGoal = 7,
        WaitingForFullStop = 8,
        MovingTowardsGoal = 13,
        TakingShortcut = 15,
        RotatingTowardsHalfwayPoint = 16,
        RotatingDuringFinalApproach = 17
    };

    char pathFollowerStates[0x140];
    float currentPathParameter;
    char goalData[0xc];
    mutable BSReadWriteLock pathLock;
    PathState pathState;
    BSTSmartPointer<BSPathingRequest> pathRequest;
    BSTSmartPointer<BSPathingSolution> pathSolution;
};

// src: PC_PDB_2019 0x142506640
bool MovementAgentPathFollowerStandard::FindClosestPointOnPath(const NiPoint3A& position,
                                                               float& parameter,
                                                               NiPoint3A& closestPoint,
                                                               NiPoint3A& direction) const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(pathLock);
    const bool followsPath =
        pathState == StartingPath || pathState == PlayingStartIdle ||
        pathState == RotatingTowardsPath || pathState == MovingTowardsHalfwayPoint ||
        pathState == PlayingEndIdle || pathState == RotatingTowardsGoal ||
        pathState == WaitingForFullStop || pathState == MovingTowardsGoal ||
        pathState == TakingShortcut || pathState == RotatingTowardsHalfwayPoint ||
        pathState == RotatingDuringFinalApproach;
    if (!followsPath || !pathSolution || !pathSolution->detailedPath.size) {
        return false;
    }

    parameter = currentPathParameter;
    const bool groundBased = movementState->IsCharacterStateGroundBased();
    if (groundBased) {
        pathSolution->FUN_14249e380(position, currentPathParameter, parameter, closestPoint);
    } else {
        pathSolution->FUN_14249e350(position, currentPathParameter, parameter, closestPoint);
    }

    NiPoint3A offsetToPath;
    _mm_store_ps(&offsetToPath.x, _mm_sub_ps(_mm_load_ps(&closestPoint.x), _mm_load_ps(&position.x)));
    if (groundBased) {
        offsetToPath.z = 0.0f;
    }
    const float pathRadius = pathRequest->pathRadius;
    return PathFollowerStateFollowPathToParameter::ComputeCurrentPathDirection(
        *pathSolution, offsetToPath, pathRadius, parameter, closestPoint, direction);
}
}   // namespace f4m_142506640
