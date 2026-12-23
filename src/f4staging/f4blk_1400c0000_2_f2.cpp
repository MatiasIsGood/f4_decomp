// src/f4staging/f4blk_1400c0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <float.h>

// @f4 0x1400c2710
namespace f4m_1400c2710 {
extern const float DAT_142c48d68;  // Largest finite float.

struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator+=(const NiPoint3& delta)
    {
        x += delta.x;
        y += delta.y;
        z += delta.z;
        return *this;
    }
    void operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};
extern NiPoint3 DAT_145c08da0;

class ExtraRefrPath {
public:
    uint8_t baseData[0x18];
    NiPoint3 startPosition, startTangent, startRotation;
    NiPoint3 endPosition, endTangent, endRotation;
    float speed, maxRotationSpeed;
    float distanceTraveled, elapsed;

    void SetTranslation(const NiPoint3& from, const NiPoint3& rotation,
                        const NiPoint3& to, const NiPoint3& targetRotation,
                        float linearSpeed, float angularSpeed);
};

static __forceinline void WrapAngle(float& angle)
{
    const float pi = 3.14159265358979323846f;
    if (angle > pi)
        angle = fmodf(angle - (-pi), 2 * pi) - pi;
    else if (angle < -pi)
        angle = fmodf(angle - (-pi), 2 * pi) + pi;
}

static __forceinline void WrapAngles(NiPoint3& angles)
{
    WrapAngle(angles.x);
    WrapAngle(angles.y);
    WrapAngle(angles.z);
}

// src: ExtraRefrPath RTTI and the moving-reference setup caller.
// The rotation difference is wrapped before adding it to the starting angles.
void ExtraRefrPath::SetTranslation(const NiPoint3& from, const NiPoint3& rotation,
                                   const NiPoint3& to, const NiPoint3& targetRotation,
                                   float linearSpeed, float angularSpeed)
{
    startPosition = from;
    startTangent = DAT_145c08da0;
    startRotation = rotation;
    endPosition = to;
    endTangent = DAT_145c08da0;

    NiPoint3 delta = {targetRotation.x - rotation.x, targetRotation.y - rotation.y,
                      targetRotation.z - rotation.z};
    WrapAngles(delta);
    endRotation = startRotation;
    endRotation += delta;
    WrapAngles(startRotation);
    WrapAngles(endRotation);
    speed = linearSpeed;
    maxRotationSpeed = angularSpeed == 0 ? DAT_142c48d68 : angularSpeed;
    distanceTraveled = 0;
    elapsed = 0;
}
}   // namespace f4m_1400c2710

// @f4 0x1400c2ac0
namespace f4m_1400c2ac0 {
extern "C" float fmodf(float value, float divisor);

struct PathPoint {
    float axis[3];
    void SetScaled(const float* direction, float scale) {
        axis[0] = direction[0] * scale;
        axis[1] = direction[1] * scale;
        axis[2] = direction[2] * scale;
    }
};

struct PathRotation {
    __declspec(align(16)) float rows[3][4];
};

extern void FUN_141b90da0(PathRotation* rotation, float x, float y, float z);

struct PathEndpoint {
    PathPoint position, tangent, angles;
};

struct PathSegment {
    PathPoint controlPoints[2];
    PathEndpoint start, end;
    float duration, limit, elapsed;
    unsigned int state;
};

void FUN_1400c2ac0(PathSegment* segment, const PathPoint& startPosition,
                   const PathPoint& startAngles, const PathPoint& endPosition,
                   const PathPoint& endAngles, float scale, float duration, float limit) {
    segment->start.position = startPosition;
    segment->end.position = endPosition;
    segment->start.angles = startAngles;
    segment->end.angles = endAngles;

    const float pi = 3.14159265358979323846f;
    const float lower = -pi;
    float& startX = segment->start.angles.axis[0];
    if (startX > pi)
        startX = fmodf(startX - lower, 2.0f * pi) - pi;
    else if (startX < lower)
        startX = fmodf(startX - lower, 2.0f * pi) + pi;
    float& startY = segment->start.angles.axis[1];
    if (startY > pi)
        startY = fmodf(startY - lower, 2.0f * pi) - pi;
    else if (startY < lower)
        startY = fmodf(startY - lower, 2.0f * pi) + pi;
    float& startZ = segment->start.angles.axis[2];
    if (startZ > pi)
        startZ = fmodf(startZ - lower, 2.0f * pi) - pi;
    else if (startZ < lower)
        startZ = fmodf(startZ - lower, 2.0f * pi) + pi;
    float& endX = segment->end.angles.axis[0];
    if (endX > pi)
        endX = fmodf(endX - lower, 2.0f * pi) - pi;
    else if (endX < lower)
        endX = fmodf(endX - lower, 2.0f * pi) + pi;
    float& endY = segment->end.angles.axis[1];
    if (endY > pi)
        endY = fmodf(endY - lower, 2.0f * pi) - pi;
    else if (endY < lower)
        endY = fmodf(endY - lower, 2.0f * pi) + pi;
    float& endZ = segment->end.angles.axis[2];
    if (endZ > pi)
        endZ = fmodf(endZ - lower, 2.0f * pi) - pi;
    else if (endZ < lower)
        endZ = fmodf(endZ - lower, 2.0f * pi) + pi;

    PathRotation start, end;
    FUN_141b90da0(&start, segment->start.angles.axis[0], segment->start.angles.axis[1], segment->start.angles.axis[2]);
    segment->start.tangent.SetScaled(start.rows[1], scale);
    FUN_141b90da0(&end, segment->end.angles.axis[0], segment->end.angles.axis[1], segment->end.angles.axis[2]);
    segment->end.tangent.SetScaled(end.rows[1], scale);
    segment->duration = duration;
    segment->limit = limit == 0.0f ? FLT_MAX : limit;
    segment->elapsed = 0.0f;
    segment->state = 1;
}
}   // namespace f4m_1400c2ac0
