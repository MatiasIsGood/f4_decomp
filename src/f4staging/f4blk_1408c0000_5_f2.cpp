// src/f4staging/f4blk_1408c0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1408c5020
namespace f4m_1408c5020 {
class CombatMathUtilities
{
public:
    class NiPoint3
    {
    public:
        float x;
        float y;
        float z;

        float Dot(const NiPoint3& arOther) const
        {
            return x * arOther.x + y * arOther.y + z * arOther.z;
        }
    };

    class LineSegment
    {
    public:
        NiPoint3 Start;
        NiPoint3 Vector;
        float fSquaredLength;
    };

    class Plane
    {
    public:
        NiPoint3 Normal;
        float fPosition;
    };

    static bool CheckIntersection(LineSegment const& arLineSegment, Plane const& arPlane);
};

// src: PC_PDB_2019 0x1408c5020
bool CombatMathUtilities::CheckIntersection(LineSegment const& arLineSegment, Plane const& arPlane)
{
    bool bResult = false;
    float fDenom = arLineSegment.Vector.Dot(arPlane.Normal);
    if (fabsf(fDenom) > 0.0f)
    {
        float fT = -((arLineSegment.Start.Dot(arPlane.Normal) - arPlane.fPosition) / fDenom);
        if (fT < 1.0f)
        {
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1408c5020

// @f4 0x1408c50c0
namespace f4m_1408c50c0 {
extern float DAT_142c48d60;

struct Ray1408c50c0 {
    float origin[3];      
    float direction[3];   
};

struct Bounds1408c50c0 {
    float unk00;          
    float minimum[3];     
    float maximum[3];     
};

bool FUN_1408c50c0(const Ray1408c50c0* ray, const Bounds1408c50c0* bounds)
{
    const float one = DAT_142c48d60;
    float upper = 0.0f;
    float lower = one;
    bool cont = true;

    for (uint32_t i = 0; i < 3; ++i) {
        if (!cont)
            break;

        const float denom = ray->direction[i];
        if (denom) {
            const float inv = one / denom;
            const float t1 = (bounds->minimum[i] - ray->origin[i]) * inv;
            const float t2 = (bounds->maximum[i] - ray->origin[i]) * inv;

            float small;
            if (t1 < t2)
                small = t1;
            else
                small = t2;
            if (upper <= small)
                upper = small;

            float large = t1;
            if (t1 <= t2)
                large = t2;
            if (lower >= large)
                lower = large;

            cont = (lower >= upper);
        } else {
            const float pos = ray->origin[i];
            if (pos < bounds->minimum[i] || pos > bounds->maximum[i])
                cont = false;
        }
    }
    return cont;
}
}   // namespace f4m_1408c50c0

// @f4 0x1408c5870
namespace f4m_1408c5870 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The distance from the segment to the sphere's surface, or 0 when they touch.
float FUN_1408c5870(const float* segment, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c5e00(segment, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1408c5870

// @f4 0x1408c5970
namespace f4m_1408c5970 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-distance template). The distance from the point to the capsule's
// surface, or 0 when the point is inside.
float FUN_1408c5970(CapsuleShape* capsule, PointShape* other)
{
    float distanceSquared = FUN_1408c5e00(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1408c5970

// @f4 0x1408c59c0
namespace f4m_1408c59c0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the capsule and the sphere, or 0 when they overlap.
float FUN_1408c59c0(CapsuleShape* capsule, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c5e00(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1408c59c0

// @f4 0x1408c5a20
namespace f4m_1408c5a20 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float FUN_1408c5f50(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float FUN_1408c5a20(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float distanceSquared = FUN_1408c5f50(capsuleFirst->segment, capsuleSecond->segment);
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1408c5a20

// @f4 0x1408c5a80
namespace f4m_1408c5a80 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& arRhs) {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }
};

namespace CombatMathUtilities {
    template<class T>
    class ShapeT {
    public:
        int uiUnknown00;  // meaning unknown
    };

    class LineSegment {
    public:
        NiPoint3 Start;
        NiPoint3 Vector;
        float fSquaredLength;
    };

    class Parallelogram {
    public:
        LineSegment Segment;     // guessed name
        NiPoint3 Translation;    // guessed name
    };

    class Capsule : public ShapeT<Capsule> {
    public:
        LineSegment Segment;
        float fRadius;
    };

    template<class T>
    class SweptShape : public ShapeT<SweptShape<T> > {
    public:
        T mShape;
        NiPoint3 Translation;
    };

    float CalculateDistanceSquared(const Parallelogram& arParallelogram, const LineSegment& arSegment);
    float CalculateDistance(const SweptShape<Capsule>& arSweptCapsule, const Capsule& arCapsule);
}

// src: PC_PDB_2019 0x1408c5a80
float CombatMathUtilities::CalculateDistance(const SweptShape<Capsule>& arSweptCapsule, const Capsule& arCapsule)
{
    Parallelogram parallelogram;
    parallelogram.Segment = arSweptCapsule.mShape.Segment;
    parallelogram.Translation = arSweptCapsule.Translation;

    float fDistanceSquared = CalculateDistanceSquared(parallelogram, arCapsule.Segment);
    float fRadius = arSweptCapsule.mShape.fRadius + arCapsule.fRadius;
    if (fDistanceSquared <= fRadius * fRadius)
        return 0.0f;
    return sqrtf(fDistanceSquared) - fRadius;
}
}   // namespace f4m_1408c5a80

// @f4 0x1408c5b40
namespace f4m_1408c5b40 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_1408c5b40(const void* shape, PointShape* other)
{
    float distanceSquared = FUN_1408c6a40(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_1408c5b40

// @f4 0x1408c5b70
namespace f4m_1408c5b70 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float FUN_1408c5b70(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6a40(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1408c5b70

// @f4 0x1408c5bb0
namespace f4m_1408c5bb0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_1408c5bb0(const void* shape, PointShape* other)
{
    float distanceSquared = FUN_1408c6df0(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_1408c5bb0

// @f4 0x1408c5be0
namespace f4m_1408c5be0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float FUN_1408c5be0(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6df0(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1408c5be0

// @f4 0x1408c5c20
namespace f4m_1408c5c20 {
float FUN_1408c6ea0(const void* first, const void* second);  // squared distance between the two shapes

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_1408c5c20(const void* shapeA, const void* shapeB)
{
    float distanceSquared = FUN_1408c6ea0(shapeA, shapeB);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_1408c5c20

// @f4 0x1408c5c50
namespace f4m_1408c5c50 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_1408c5c50(const void* shape, PointShape* other)
{
    float distanceSquared = FUN_1408c6f50(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_1408c5c50

// @f4 0x1408c5c80
namespace f4m_1408c5c80 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float FUN_1408c5c80(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6f50(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1408c5c80

// @f4 0x1408c5f50
namespace f4m_1408c5f50 {
struct SegmentPoint {
    float x, y, z;
    SegmentPoint(const SegmentPoint& other) : x(other.x), y(other.y), z(other.z) {}
    SegmentPoint(float x, float y, float z) : x(x), y(y), z(z) {}

    SegmentPoint operator-(const SegmentPoint& rhs) const {
        return SegmentPoint(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    SegmentPoint operator+(const SegmentPoint& rhs) const {
        return SegmentPoint(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    SegmentPoint operator*(float scale) const {
        return SegmentPoint(x * scale, y * scale, z * scale);
    }

    float Dot(const SegmentPoint& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

struct LineSegment {
    SegmentPoint origin, direction;
    float lengthSquared;
    SegmentPoint Direction() const { return direction; }
};

static inline float ClampFraction(float t)
{
    if (t > 1.0f)
        return 1.0f;
    if (t < 0.0f)
        return 0.0f;
    return t;
}

// src: reasoned from the clamped closest points on both segments
float SegmentDistanceSquared(const LineSegment& a, const LineSegment& b)
{
    const SegmentPoint offset = a.origin - b.origin;
    const float firstLengthSquared = a.lengthSquared;
    const float secondLengthSquared = b.lengthSquared;
    const float uv = a.direction.Dot(b.direction);
    const float determinant = firstLengthSquared * secondLengthSquared - uv * uv;
    const float uw = a.Direction().Dot(offset);
    const float vw = b.Direction().Dot(offset);
    float s = 0.0f;
    if (determinant > 1.0e-4f)
        s = ClampFraction((uv * vw - b.lengthSquared * uw) / determinant);
    float t = s * uv + vw;
    if (t < 0.0f) {
        t = 0.0f;
        s = ClampFraction(-uw / firstLengthSquared);
    } else if (t > secondLengthSquared) {
        t = 1.0f;
        s = ClampFraction((uv - uw) / firstLengthSquared);
    } else {
        t /= secondLengthSquared;
    }
    SegmentPoint nearestA = a.origin + a.Direction() * s;
    SegmentPoint nearestB = b.origin + b.Direction() * t;
    SegmentPoint separation = nearestA - nearestB;
    return separation.Dot(separation);
}
}   // namespace f4m_1408c5f50
