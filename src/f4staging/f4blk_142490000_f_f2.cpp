// src/f4staging/f4blk_142490000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <float.h>

// @f4 0x14249f330
namespace f4m_14249f330 {
extern const float DAT_142c48d68;

struct PathSpaceRef;

class PathSpace {
public:
    virtual ~PathSpace();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual bool IsCompatible(const PathSpaceRef& other) const;
};

struct PathSpaceRef {
    PathSpace* object;

    PathSpace* operator->() const { return object; }
};

// A position on a path together with the space it lies in.
struct PathLocation {
    float x;
    float y;
    float z;
    float unk0C;
    void* unk10;
    void* unk18;
    PathSpaceRef space;

    const PathSpaceRef& FUN_142489a50() const;
};

struct PathProjection {
    float x;
    float y;
    float z;
    float distance;
    float horizontalDistance;
    float distanceFromStart;
    float distanceToEnd;
};

struct PathLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t GetSize() const { return size; }
    const PathLocation* GetData() const { return size == 0 ? 0 : static_cast<const PathLocation*>(data); }
};

float FUN_1424a07f0(const void* path, float parameter);

class PathFollower {
public:
    bool FUN_14249f330(const PathLocation& location, PathProjection& projection);

    void FUN_1424a0c20(float (*distance)(const void*, float), const PathLocation& location, float start, float* parameter, PathProjection& projection);
    float FUN_14249d410(float from, float to);

    PathLocationArray& GetLocations() { return *reinterpret_cast<PathLocationArray*>(reinterpret_cast<uint8_t*>(this) + 0x90); }
};

bool PathFollower::FUN_14249f330(const PathLocation& location, PathProjection& projection) {
    if (GetLocations().size != 0) {
        PathSpace* space = location.FUN_142489a50().object;
        const PathSpaceRef& other = GetLocations().GetData()->FUN_142489a50();
        if (space->IsCompatible(other)) {
            float parameter = DAT_142c48d68;
            FUN_1424a0c20(FUN_1424a07f0, location, 0.0f, &parameter, projection);
            float dx = projection.x - location.x;
            float dy = projection.y - location.y;
            float dz = projection.z - location.z;
            projection.distance = sqrtf(dx * dx + dy * dy + dz * dz);
            projection.horizontalDistance = sqrtf(dx * dx + dy * dy);
            projection.distanceFromStart = FUN_14249d410(0.0f, parameter);
            projection.distanceToEnd = FUN_14249d410(parameter, static_cast<float>(GetLocations().GetSize() - 1));
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14249f330

// @f4 0x14249f470
namespace f4m_14249f470 {
// src: PC_PDB_2019 0x14249f470
class NiPoint3
{
public:
    float GetZAngleFromVector() const;
    float x, y, z;
};
extern const NiPoint3 DAT_145c08da0; // NiPoint3::ZERO

namespace MovementUtils
{
    float ComputeSpeedToReachMaxSpeedOnCurveAtDistance(float afA, float afB, float afC, float afDistance, float afAngle);
}

static inline float NormalizeAngle_14249f470(float afAngle)
{
    if (afAngle > 3.14159265f)
        return fmodf(afAngle - -3.14159265f, 6.28318531f) - 3.14159265f;
    if (afAngle < -3.14159265f)
        return fmodf(afAngle - -3.14159265f, 6.28318531f) + 3.14159265f;
    return afAngle;
}

class BSPathingSolution
{
public:
    bool FindTangentOnPath(float afParameter, NiPoint3& arTangent) const;
    float FindMaximumSpeedAtParameter(float aCurrentYawAngleC, float aParameterC, float aParameterDistanceC, float afA, float afB, float afC) const;
};

float BSPathingSolution::FindMaximumSpeedAtParameter(float aCurrentYawAngleC, float aParameterC, float aParameterDistanceC, float afA, float afB, float afC) const
{
    float fSpeed = 3.402823466e+38f;
    NiPoint3 tangentOnPath = DAT_145c08da0;
    if (FindTangentOnPath(aParameterC, tangentOnPath) && (tangentOnPath.x != 0.0f || tangentOnPath.y != 0.0f))
    {
        float fAngle = NormalizeAngle_14249f470(tangentOnPath.GetZAngleFromVector() - aCurrentYawAngleC);
        fSpeed = MovementUtils::ComputeSpeedToReachMaxSpeedOnCurveAtDistance(afA, afB, afC, aParameterDistanceC, fAngle);
    }
    return fSpeed;
}
}   // namespace f4m_14249f470

// @f4 0x14249f590
namespace f4m_14249f590 {
class NiPoint3 {
public:
    float GetZAngleFromVector() const;
    bool IsZeroXY() const { return x == 0.0f && y == 0.0f; }

    float x;
    float y;
    float z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class BSPathingNode;

class BSPathingSpline {
public:
    class SqrLengthFromPointFunctor {
    public:
        explicit SqrLengthFromPointFunctor(const NiPoint3& point) : point(&point) {}

    private:
        const NiPoint3* point;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSPathingSolution {
public:
    bool ComputeLocationFromParameter(float parameter, NiPoint3A& location) const;
    bool FindTangentOnPath(float parameter, NiPoint3& tangent) const;
    float FindMaximumSpeedAtParameter(float heading, float parameter, float distance, float acceleration,
                                      float maxTurnRate, float maxSpeed);
    float FindMaximumSpeedAtDistanceAheadOfParameter(float parameter, float distance, float acceleration,
                                                     float maxTurnRate, float maxSpeed);


    bool FindPointOnPath(float parameter, float distance, bool forward, float& parameterOut,
                         NiPoint3A& locationOut, float tolerance) const
    {
        bool found = HasPath();
        if (found) {
            NiPoint3A location;
            ComputeLocationFromParameter(parameter, location);
            BSPathingSpline::SqrLengthFromPointFunctor distanceFromLocation(location);
            found = FindPointOnPathImpl(distanceFromLocation, parameter, distance, forward, parameterOut, locationOut,
                                        tolerance);
        }
        return found;
    }
private:
    template <class Functor>
    bool FindPointOnPathImpl(Functor& functor, float parameter, float distance, bool forward,
                             float& parameterOut, NiPoint3& locationOut, float tolerance) const;

    bool HasPath() const { return nodes.size > 0; }

    unsigned char pathState[0x90];
    BSTArray<BSPathingNode> nodes;
};

// src: PC_PDB_2019 0x14249f590
float BSPathingSolution::FindMaximumSpeedAtDistanceAheadOfParameter(float parameter, float distance,
                                                                   float acceleration, float maxTurnRate,
                                                                   float maxSpeed)
{
    float speed = FLT_MAX;
    float parameterAhead = parameter;
    NiPoint3 tangent;
    NiPoint3A locationAhead;
    if (FindPointOnPath(parameter, distance, true, parameterAhead, locationAhead, 1.0f) &&
        FindTangentOnPath(parameter, tangent) && !tangent.IsZeroXY()) {
        speed = FindMaximumSpeedAtParameter(tangent.GetZAngleFromVector(), parameterAhead, distance, acceleration,
                                            maxTurnRate, maxSpeed);
    }
    return speed;
}
}   // namespace f4m_14249f590
