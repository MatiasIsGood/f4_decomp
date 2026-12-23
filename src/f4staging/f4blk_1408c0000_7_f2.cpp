// src/f4staging/f4blk_1408c0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <float.h>

// @f4 0x1408c72a0
namespace f4m_1408c72a0 {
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

    float Length() const { return sqrtf(Dot(*this)); }

    float Dot(const SegmentPoint& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

struct LineSegment {
    SegmentPoint origin, direction;
    float lengthSquared;
};

// src: reasoned from the weighted distances sampled along the segment
float SegmentAverageDistance(const LineSegment& segment, const SegmentPoint& point)
{
    const SegmentPoint fromStart = point - segment.origin;
    const SegmentPoint fromEnd = point - (segment.origin + segment.direction);
    if (segment.lengthSquared > 0.0f) {
        const float fraction = segment.direction.Dot(fromStart) / segment.lengthSquared;
        if (fraction > 0.0f && fraction < 1.0f) {
            const SegmentPoint nearest = segment.origin + segment.direction * fraction;
            const float distance = (nearest - point).Length();
            return ((fromEnd.Length() + distance) * (1.0f - fraction) +
                    (fromStart.Length() + distance) * fraction) * 0.5f;
        }
        const SegmentPoint midpoint = segment.origin + segment.direction * 0.5f;
        return (fromStart.Length() + 2.0f * (point - midpoint).Length() +
                fromEnd.Length()) * 0.25f;
    }
    return fromStart.Length();
}
}   // namespace f4m_1408c72a0

// @f4 0x1408c76b0
namespace f4m_1408c76b0 {
// src: PC_PDB_2019 0x1408c76b0

namespace CombatMathUtilities {

template <class T>
class ShapeT {
public:
    unsigned char ucType;
    unsigned char ucFlags;
    unsigned short usUnknown02;
};

class LineSegment {
public:
    NiPoint3 Start;
    NiPoint3 Direction;
    float fLengthSquared;
};

class Line : public LineSegment {
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

bool CalculateIntersection(const Line& arLine, const Sphere& arSphere, float& arfIntersection1, float& arfIntersection2)
{
    float fDX = arSphere.Center.x - arLine.Start.x;
    float fDY = arSphere.Center.y - arLine.Start.y;
    float fDZ = arSphere.Center.z - arLine.Start.z;
    float fB = fDX * arLine.Direction.x + fDY * arLine.Direction.y + fDZ * arLine.Direction.z;
    float fC = (fDX * fDX + fDY * fDY + fDZ * fDZ - arSphere.fRadius * arSphere.fRadius) * arLine.fLengthSquared;
    float fDisc = fB * fB - fC;
    if (fDisc >= 0.0f) {
        float fRoot = sqrtf(fDisc);
        fRoot = fRoot > 0.0001f ? fRoot : 0.0001f;
        float fInv = 1.0f / arLine.fLengthSquared;
        float fT1 = (fB - fRoot) * fInv;
        arfIntersection1 = fT1 > -FLT_MAX ? fT1 : -FLT_MAX;
        float fT2 = (fRoot + fB) * fInv;
        arfIntersection2 = fT2 < FLT_MAX ? fT2 : FLT_MAX;
        return true;
    }
    return false;
}

}
}   // namespace f4m_1408c76b0

// @f4 0x1408c7790
namespace f4m_1408c7790 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    float operator*(const NiPoint3& arPoint) const { return x * arPoint.x + y * arPoint.y + z * arPoint.z; }
};

namespace CombatMathUtilities
{
    template <class T> class ShapeT {
    public:
        uint32_t uiUnknown00;  // meaning unknown
    };

    class LineSegment {
    public:
        NiPoint3 Start;
        NiPoint3 Vector;
        float fSquaredLength;
    };

    class Sphere : public ShapeT<Sphere> {
    public:
        NiPoint3 Center;
        float fRadius;
    };

    float CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);
    bool CalculateIntersection(const LineSegment& arSegment, const Sphere& arSphere, float& arfIntersection1, float& arfIntersection2);
}

// src: PC_PDB_2019 0x1408c7790
bool CombatMathUtilities::CalculateIntersection(const LineSegment& arSegment, const Sphere& arSphere, float& arfIntersection1, float& arfIntersection2)
{
    arfIntersection1 = -1.0f;
    arfIntersection2 = -1.0f;

    float fRadiusSquared = arSphere.fRadius * arSphere.fRadius;
    bool bIntersects = false;
    if (CalculateDistanceSquared(arSegment, arSphere.Center) <= fRadiusSquared)
    {
        NiPoint3 kToCenter = arSphere.Center - arSegment.Start;
        float fDot = kToCenter * arSegment.Vector;
        float fInvLength = arSegment.fSquaredLength > 0.0f ? 1.0f / arSegment.fSquaredLength : FLT_MAX;

        float fRoot = sqrtf((fDot * fDot * fInvLength - kToCenter * kToCenter + fRadiusSquared) * fInvLength);
        float fMid = fInvLength * fDot;

        float fNear = fMid - fRoot;
        arfIntersection1 = fNear > 0.0f ? fNear : 0.0f;
        float fFar = fMid + fRoot;
        arfIntersection2 = fFar < 1.0f ? fFar : 1.0f;
        bIntersects = true;
    }
    return bIntersects;
}
}   // namespace f4m_1408c7790

// @f4 0x1408c7920
namespace f4m_1408c7920 {
struct SlabPoint {
  SlabPoint() {}
  float x, y, z;
  SlabPoint(float x, float y, float z) : x(x), y(y), z(z) {}
  SlabPoint(const SlabPoint &p) : x(p.x), y(p.y), z(p.z) {}
  float dot(const SlabPoint &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  SlabPoint operator-(const SlabPoint &rhs) const {
    return SlabPoint(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  SlabPoint operator-() const { return SlabPoint(-x, -y, -z); }
  float operator[](unsigned axis) const {
    const char *bytes = reinterpret_cast<const char *>(this);
    return *reinterpret_cast<const float *>(bytes + axis * sizeof(float));
  }
};

static_assert(sizeof(SlabPoint) == 3 * sizeof(float),
              "Point coordinates must be contiguous");

struct SlabSegment {
  SlabPoint origin, direction;
  float lengthSquared;
  SlabSegment(const SlabPoint &p, const SlabPoint &d, float len)
      : origin(p), direction(d), lengthSquared(len) {}
};

struct SlabBoxAxis {
  SlabPoint vector;
  float w;
};

struct OrientedSlabBox {
  SlabBoxAxis frameOrigin, axes[3];
  SlabPoint center, extents;

  SlabPoint project(const SlabPoint &point) const {
    SlabPoint result;
    result.x = axes[0].vector.dot(point);
    result.y = axes[1].vector.dot(point);
    result.z = axes[2].vector.dot(point);
    return result;
  }
};

extern unsigned char DAT_145a5cfc8;
struct SlabBounds {
  unsigned short flags;
  unsigned char layer, group;
  SlabPoint minimum, maximum;
  SlabBounds(const SlabPoint &low, const SlabPoint &high)
      : flags(0), layer(DAT_145a5cfc8), group(0), minimum(low), maximum(high) {}
};

// src: reasoned from line clipping against three oriented box axes
bool ClipLineToOrientedBox(const SlabSegment &segment,
                              const OrientedSlabBox &box, float &enter,
                              float &leave) {
  const SlabSegment local(box.project(segment.origin - box.center),
                          box.project(segment.direction),
                          segment.lengthSquared);
  const SlabBounds bounds(-box.extents, box.extents);
  enter = -FLT_MAX;
  leave = FLT_MAX;
  bool hit = true;
  for (unsigned axis = 0; axis < 3 && hit; ++axis) {
    if (local.direction[axis] != 0.0f) {
      const float inv = 1.0f / local.direction[axis];
      const float a = (bounds.minimum[axis] - local.origin[axis]) * inv;
      const float b = (bounds.maximum[axis] - local.origin[axis]) * inv;
      const float nearHit = a < b ? a : b;
      enter = enter > nearHit ? enter : nearHit;
      const float farHit = a > b ? a : b;
      leave = leave < farHit ? leave : farHit;
      hit = leave >= enter;
    } else if (local.origin[axis] < bounds.minimum[axis] ||
               local.origin[axis] > bounds.maximum[axis]) {
      hit = false;
    }
  }
  return hit;
}
}   // namespace f4m_1408c7920

// @f4 0x1408c7c10
namespace f4m_1408c7c10 {
struct SlabPoint {
  SlabPoint() {}
  float x, y, z;
  SlabPoint(float x, float y, float z) : x(x), y(y), z(z) {}
  SlabPoint(const SlabPoint &p) : x(p.x), y(p.y), z(p.z) {}
  float dot(const SlabPoint &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  SlabPoint operator-(const SlabPoint &rhs) const {
    return SlabPoint(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  SlabPoint operator-() const { return SlabPoint(-x, -y, -z); }
  float operator[](unsigned axis) const {
    const char *bytes = reinterpret_cast<const char *>(this);
    return *reinterpret_cast<const float *>(bytes + axis * sizeof(float));
  }
};

static_assert(sizeof(SlabPoint) == 3 * sizeof(float),
              "Point coordinates must be contiguous");

struct SlabSegment {
  SlabPoint origin, direction;
  float lengthSquared;
  SlabSegment(const SlabPoint &p, const SlabPoint &d, float len)
      : origin(p), direction(d), lengthSquared(len) {}
};

struct SlabBoxAxis {
  SlabPoint vector;
  float w;
};

struct OrientedSlabBox {
  SlabBoxAxis frameOrigin, axes[3];
  SlabPoint center, extents;

  SlabPoint project(const SlabPoint &point) const {
    SlabPoint result;
    result.x = axes[0].vector.dot(point);
    result.y = axes[1].vector.dot(point);
    result.z = axes[2].vector.dot(point);
    return result;
  }
};

extern unsigned char DAT_145a5cfc8;
struct SlabBounds {
  unsigned short flags;
  unsigned char layer, group;
  SlabPoint minimum, maximum;
  SlabBounds(const SlabPoint &low, const SlabPoint &high)
      : flags(0), layer(DAT_145a5cfc8), group(0), minimum(low), maximum(high) {}
};

// src: reasoned from segment clipping against three oriented box axes
bool ClipSegmentToOrientedBox(const SlabSegment &segment,
                              const OrientedSlabBox &box, float &enter,
                              float &leave) {
  const SlabSegment local(box.project(segment.origin - box.center),
                          box.project(segment.direction),
                          segment.lengthSquared);
  const SlabBounds bounds(-box.extents, box.extents);
  enter = 0.0f;
  leave = 1.0f;
  bool hit = true;
  for (unsigned axis = 0; axis < 3 && hit; ++axis) {
    if (local.direction[axis] != 0.0f) {
      const float inv = 1.0f / local.direction[axis];
      const float a = (bounds.minimum[axis] - local.origin[axis]) * inv;
      const float b = (bounds.maximum[axis] - local.origin[axis]) * inv;
      const float nearHit = a < b ? a : b;
      enter = enter > nearHit ? enter : nearHit;
      const float farHit = a > b ? a : b;
      leave = leave < farHit ? leave : farHit;
      hit = leave >= enter;
    } else if (local.origin[axis] < bounds.minimum[axis] ||
               local.origin[axis] > bounds.maximum[axis]) {
      hit = false;
    }
  }
  return hit;
}
}   // namespace f4m_1408c7c10

// @f4 0x1408c7f00
namespace f4m_1408c7f00 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;
    float Dot(const NiPoint3& b) const { return x * b.x + y * b.y + z * b.z; }
};

class CombatMathUtilities
{
public:
    class LineSegment
    {
    public:
        NiPoint3 m_Point;
        NiPoint3 m_Direction;
    };

    class Line : public LineSegment
    {
    };

    class HalfSpace
    {
    public:
        unsigned int m_Type;
        NiPoint3 m_Plane;
        float m_Distance;
    };

    static bool CalculateIntersection(Line const& arLine, HalfSpace const& arHalfSpace, float& arfIntersection1, float& arfIntersection2);
};

// src: PC_PDB_2019 0x1408c7f00
bool CombatMathUtilities::CalculateIntersection(Line const& arLine, HalfSpace const& arHalfSpace, float& arfIntersection1, float& arfIntersection2)
{
    float numer = arHalfSpace.m_Plane.Dot(arLine.m_Point);
    float denom = arHalfSpace.m_Plane.Dot(arLine.m_Direction);

    if (denom == 0.0f && numer > arHalfSpace.m_Distance)
        return false;

    float t1;
    if (denom >= 0.0f)
        t1 = -3.402823466e+38f;
    else
        t1 = (arHalfSpace.m_Distance - numer) / denom;
    arfIntersection1 = t1;

    float t2;
    if (denom <= 0.0f)
        t2 = 3.402823466e+38f;
    else
        t2 = (arHalfSpace.m_Distance - numer) / denom;
    arfIntersection2 = t2;
    return true;
}
}   // namespace f4m_1408c7f00

// @f4 0x1408c7fb0
namespace f4m_1408c7fb0 {
extern float DAT_142c4b1f4;
extern float DAT_142c48d68;
extern float DAT_142c48d60;

// src: PC_PDB_2019 0x1408c7fb0
namespace CombatMathUtilities
{
class LineSegment
{
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

class HalfSpace
{
public:
    int eShapeType;
    NiPoint3 Normal;
    float Distance;
    NiPoint3 Point;
};

bool CalculateIntersection(const LineSegment& arSegment, const HalfSpace& arHalfSpace,
                           float& arfIntersection1, float& arfIntersection2)
{
    float nx = arHalfSpace.Normal.x;
    float ny = arHalfSpace.Normal.y;
    float nz = arHalfSpace.Normal.z;
    float fStartDot = ny * arSegment.Start.y + nx * arSegment.Start.x + nz * arSegment.Start.z;
    float fDot = ny * arSegment.Vector.y + nx * arSegment.Vector.x + nz * arSegment.Vector.z;

    if (fDot == 0.0f && fStartDot > arHalfSpace.Distance)
        return false;

    {
        float fParam1 = fDot >= 0.0f ? DAT_142c4b1f4 : (arHalfSpace.Distance - fStartDot) / fDot;
        float fParam2 = fDot <= 0.0f ? DAT_142c48d68 : (arHalfSpace.Distance - fStartDot) / fDot;
        float fMaxT = DAT_142c48d60;

        if (fParam1 > fMaxT || fParam2 < 0.0f)
            return false;

        if (fParam1 <= 0.0f)
            fParam1 = 0.0f;
        arfIntersection1 = fParam1;
        if (fParam2 >= fMaxT)
            fParam2 = fMaxT;
        arfIntersection2 = fParam2;
        return true;
    }
}
}
}   // namespace f4m_1408c7fb0
