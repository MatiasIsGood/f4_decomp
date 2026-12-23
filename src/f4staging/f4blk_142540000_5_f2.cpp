// src/f4staging/f4blk_142540000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>
#include <float.h>
#include "NiPoint3.h"

// @f4 0x1425451f0
namespace f4m_1425451f0 {
extern NiPoint3 DAT_145c08da0;

struct __declspec(align(16)) NiPoint3A {
    float x, y, z;
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3A operator-(const NiPoint3A& p) const {
        NiPoint3A r;
        _mm_store_ps(&r.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&p.x)));
        return r;
    }
};

struct MovementAvoidancePriority {
    int priority;
    unsigned flags;
};
struct AvoidActorInfo {
    NiPoint3 CurrentLocation, AvoidNodeLocation, MovementDirection;
    MovementAvoidancePriority Priority;
    unsigned iActorID;
    float fActorRadius, fTimeSinceLastCheck, fMovementSpeed;
    bool bTriggerRepath;
};

class IMovementPathManager {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual bool GetClosestPointOnPathImpl(const NiPoint3A& arPosition, const float& afDistanceAhead, NiPoint3A& arClosestPoint, NiPoint3A& arTangent) const;
    bool GetClosestPointOnPath(const NiPoint3A& arPosition, float afDistanceAhead, NiPoint3A& arClosestPoint, NiPoint3A& arTangent) const { return GetClosestPointOnPathImpl(arPosition, afDistanceAhead, arClosestPoint, arTangent); }
};
class IMovementControllerRegisterInterface {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual IMovementPathManager* QueryInterface(const void* apID) const;
};
extern char DAT_1465948e0[];

class IMovementState {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual float GetWidth() const;
    virtual void v13();
    virtual float GetHeight() const;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    void* pAgentName;
    IMovementState* pMovementState;
};
class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };
class IMovementQueryActorAvoidance { public: virtual ~IMovementQueryActorAvoidance(); };

class MovementAgentActorAvoider : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent, public IMovementQueryActorAvoidance {
public:
    unsigned MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
private:
    bool IsActorOverlappingPath(const AvoidActorInfo& arInfo) const;
};

// src: PC_PDB_2019 0x1425451f0
bool MovementAgentActorAvoider::IsActorOverlappingPath(const AvoidActorInfo& arInfo) const
{
    bool bOverlapping = false;
    float fDistanceSquared = FLT_MAX;
    NiPoint3A closestPointOnPath(arInfo.CurrentLocation);
    NiPoint3A ignoreTangent(DAT_145c08da0);
    if (pRegisterInterface) {
        IMovementPathManager* pPathManager = pRegisterInterface->QueryInterface(DAT_1465948e0);
        if (pPathManager && pPathManager->GetClosestPointOnPath(arInfo.CurrentLocation, 0.0f, closestPointOnPath, ignoreTangent)) {
            NiPoint3A position(arInfo.CurrentLocation);
            NiPoint3A offset = closestPointOnPath - position;
            fDistanceSquared = offset.y * offset.y + offset.x * offset.x;
            bOverlapping = fabsf(closestPointOnPath.z - position.z) < pMovementState->GetHeight() * 1.1f;
        }
    }
    float fRadius = pMovementState->GetWidth() * 0.5f + arInfo.fActorRadius;
    return bOverlapping && fDistanceSquared < fRadius * fRadius;
}
}   // namespace f4m_1425451f0
