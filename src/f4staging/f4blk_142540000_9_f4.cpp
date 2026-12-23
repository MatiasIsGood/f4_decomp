// src/f4staging/f4blk_142540000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <type_traits>

// @f4 0x142549480
namespace f4m_142549480 {
// src: RTTI and reasoned field names from the point operations
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        NiPoint3 result = {x - rhs.x, y - rhs.y, z - rhs.z};
        return result;
    }

    float SqrLength() const { return y * y + x * x + z * z; }

    void operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
    }
};

class BSPathingCell;
class BSNavmeshInfo;
class BSNavmesh;
class BSPathingSolution;

// src: PC_PDB_2019 0x142488da0, with reasoned names for the location data
class BSPathingLocation {
public:
    BSPathingLocation() throw();
    ~BSPathingLocation() throw();

    NiPoint3 position;
    unsigned int flags;
    BSPathingCell* cell;
    const BSNavmeshInfo* navmeshInfo;
    BSNavmesh* navmesh;
    unsigned short triangleIndex;
};

// src: PC_PDB_2019, MovementPlannerAgentNavmeshBounds layout
class BSReadWriteLock {
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();

private:
    unsigned int owningThread;
    unsigned int lockCount;
};

// src: reasoned from the write-lock operations
template <class T>
struct BSWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

// src: PC_PDB_2019, MovementPathManagerUpdateData layout
struct MovementPathManagerUpdateData {
    enum UPDATE_TYPE : int;

    float fTimeDelta;
    UPDATE_TYPE eUpdateType;
};

// src: PC_PDB_2019, MovementPathManagerAgentReturnData layout
struct MovementPathManagerAgentReturnData {
    enum AGENT_RESULT {
        kContinue = 0,
        kBlocked = 3
    };

    AGENT_RESULT eResult;
    BSPathingLocation FailureLocation;
    float fFailureRadius;
};

// src: RTTI and reasoned names for the relevant virtual slots
struct IMovementState {
    virtual ~IMovementState();
    virtual void GetPosition(NiPoint3&) const = 0;
    virtual void GetPathingLocation(BSPathingLocation&) const throw() = 0;

    void GetDirectionVector(NiPoint3&, bool) const throw();
    float DenormalizeSpeed(float) const throw();
    float DenormalizeAcceleration(float) const throw();
};

class BSFixedString;

// src: RTTI and the virtual interface lookup
struct IMovementInterface {
    virtual ~IMovementInterface();
    virtual const BSFixedString& GetInterfaceName() const = 0;
};

class IMovementQueryPathingState : public IMovementInterface {
public:
    virtual bool HasPath() const = 0;
    virtual bool HasPendingPath() const = 0;
    virtual bool HasFailedPath() const = 0;
    virtual bool IsPathing() const throw() = 0;
};

// src: RTTI and the controller's interface lookup
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface(IMovementInterface&) = 0;
    virtual void UnregisterInterface(IMovementInterface&) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const throw() = 0;
};

// src: PC_PDB_2019, MovementPlannerAgentNavmeshBounds bases
class MovementAgent {
public:
    virtual ~MovementAgent();

protected:
    unsigned int refCount;
    const IMovementState* pMovementState;
};

struct IMovementPlannerAgent {
    virtual ~IMovementPlannerAgent();
};

struct IMovementPathManagerAgent {
    virtual ~IMovementPathManagerAgent();
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData&,
                                   MovementPathManagerAgentReturnData&) = 0;
};

namespace VelocityObstacle {
class ObstaclePolygon;
}

// src: PC_PDB_2019, obstacle array Adopt specialization and inline allocator capacity
template <class T, unsigned int Count>
class BSTSmallArray;

template <>
class BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> {
public:
    template <unsigned int Count>
    void Adopt(BSTSmallArray<VelocityObstacle::ObstaclePolygon, Count>& source) throw();

private:
    unsigned int capacity;
    union {
        std::aligned_storage<0x2A0, 8>::type inlineStorage;
        VelocityObstacle::ObstaclePolygon* heapStorage;
    };
    unsigned int size;
};

// src: PC_PDB_2019, intrusive smart pointers in the agent layout
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019, operation type, with reasoned names from the completed obstacle set
class NavmeshBoundsBuildObstacleOperation {
public:
    enum RESULT {
        kComplete = 0,
        kFailed = 1
    };

    unsigned int refCount;
    BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> obstacles;
    RESULT result;
    BSPathingLocation origin;
};

namespace MovementUtils {
bool ComputeTimeAndDistanceToStop(float speed, float deceleration, float& time, float& distance) throw();
}

// src: reasoned from the interface lookup and obstacle refresh thresholds
extern const BSFixedString DAT_1465948e0;
extern const float DAT_142c4b1b8;
extern const float DAT_142c5fdb0;
extern const float DAT_1438ab410;

// src: PC_PDB_2019 0x142549480
class MovementPlannerAgentNavmeshBounds : public MovementAgent,
                                         public IMovementPlannerAgent,
                                         public IMovementPathManagerAgent {
public:
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData& arUpdateData,
                                   MovementPathManagerAgentReturnData& arReturnData);

private:
    enum OBSTACLE_STATE {
        kNoObstacles = -1,
        kWaitingForObstacles = 0,
        kHaveObstacles = 1
    };

    bool RequestObstacleSet(BSPathingLocation& location, float distanceToStop) throw();
    bool CheckVelocity(BSPathingLocation& location, const NiPoint3& velocity, float deceleration,
                       float distanceToStop, float clearance) throw();

    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
    OBSTACLE_STATE eState;
    float fNormalizedDeceleration;
    float fTimeSinceLastRequest;
    BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, BSTSmartPointerIntrusiveRefCount>
        spPendingObstacles;
    BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> CurrentObstacles;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    float fNormalizedPathSpeed;
};

// src: PC_PDB_2019 0x142549480
void MovementPlannerAgentNavmeshBounds::PathManagerUpdate(
    const MovementPathManagerUpdateData& arUpdateData,
    MovementPathManagerAgentReturnData& arReturnData)
{
    BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> lock(Lock);
    arReturnData.eResult = MovementPathManagerAgentReturnData::kContinue;
    fTimeSinceLastRequest += arUpdateData.fTimeDelta;

    const IMovementQueryPathingState* pathingState = static_cast<const IMovementQueryPathingState*>(
        pRegisterInterface->GetInterface(DAT_1465948e0));
    if (pathingState && pathingState->IsPathing()) {
        BSPathingLocation currentLoc;
        pMovementState->GetPathingLocation(currentLoc);
        const float speed = pMovementState->DenormalizeSpeed(fNormalizedPathSpeed);
        const float deceleration = pMovementState->DenormalizeAcceleration(fNormalizedDeceleration);

        float ftimeToStop = 0.0f;
        float fdistanceToStop = 0.0f;
        if (deceleration >= DAT_142c4b1b8)
            MovementUtils::ComputeTimeAndDistanceToStop(speed, deceleration, ftimeToStop,
                                                       fdistanceToStop);

        switch (eState) {
        case kNoObstacles:
            RequestObstacleSet(currentLoc, fdistanceToStop);
            break;
        case kHaveObstacles: {
            const NiPoint3 movementSinceRequest = spPendingObstacles->origin.position - currentLoc.position;
            if (speed > 0.0f &&
                (movementSinceRequest.SqrLength() > fdistanceToStop * fdistanceToStop * DAT_142c5fdb0 ||
                 !(fdistanceToStop / speed >= fTimeSinceLastRequest)))
                RequestObstacleSet(currentLoc, fdistanceToStop);
            break;
        }
        case kWaitingForObstacles:
            switch (spPendingObstacles->result) {
            case NavmeshBoundsBuildObstacleOperation::kComplete:
                CurrentObstacles.Adopt(spPendingObstacles->obstacles);
                eState = kHaveObstacles;
                break;
            case NavmeshBoundsBuildObstacleOperation::kFailed:
                RequestObstacleSet(currentLoc, fdistanceToStop);
                break;
            }
            break;
        }

        NiPoint3 movementVector;
        pMovementState->GetDirectionVector(movementVector, true);
        movementVector *= speed;
        if (!CheckVelocity(currentLoc, movementVector, deceleration, fdistanceToStop, DAT_1438ab410))
            arReturnData.eResult = MovementPathManagerAgentReturnData::kBlocked;
    }
}
}   // namespace f4m_142549480
