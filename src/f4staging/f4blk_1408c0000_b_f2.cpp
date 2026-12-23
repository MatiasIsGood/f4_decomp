// src/f4staging/f4blk_1408c0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1408cb6d0
namespace f4m_1408cb6d0 {
struct Ray
{
    float origin[3];
    float direction[3];
};

struct Bounds
{
    uint32_t flags;
    float minimum[3];
    float maximum[3];
};

bool FUN_1408cb6d0(const Ray* ray, const Bounds* bounds, float* nearDistance, float* farDistance)
{
    bool intersects = true;
    for (uint32_t axis = 0; axis < 3; ++axis)
    {
        if (!intersects)
            break;

        const float direction = ray->direction[axis];
        if (direction != 0.0f)
        {
            const float inverse = 1.0f / direction;
            const float first = (bounds->minimum[axis] - ray->origin[axis]) * inverse;
            const float second = (bounds->maximum[axis] - ray->origin[axis]) * inverse;
            const float entry = first < second ? first : second;
            *nearDistance = *nearDistance > entry ? *nearDistance : entry;
            const float exit = first > second ? first : second;
            *farDistance = !(*farDistance >= exit) ? *farDistance : exit;
            intersects = *farDistance >= *nearDistance;
        }
        else if (ray->origin[axis] < bounds->minimum[axis] || ray->origin[axis] > bounds->maximum[axis])
            intersects = false;
    }
    return intersects;
}
}   // namespace f4m_1408cb6d0

// @f4 0x1408cb7c0
namespace f4m_1408cb7c0 {
extern float DAT_142c4b190;
extern float DAT_142c48d60;

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
    void Unitize() {   // same body as the game's out-of-line NiPoint3::Unitize (0x1400269b0)
        float fLength = Length();
        if (fLength > DAT_142c4b190) {
            float fInv = DAT_142c48d60 / fLength;
            x *= fInv; y *= fInv; z *= fInv;
        } else {
            x = 0.0f; y = 0.0f; z = 0.0f;
        }
    }
};

namespace CombatMathUtilities
{
    template <class T> class ShapeT {
    public:
        uint32_t uiUnknown00;  // meaning unknown
    };

    class Sphere : public ShapeT<Sphere> {
    public:
        NiPoint3 Center;
        float fRadius;
    };

    NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection);
}

// src: PC_PDB_2019 0x1408cb7c0
NiPoint3 CombatMathUtilities::CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection)
{
    NiPoint3 kDir = arDirection;
    kDir.Unitize();
    return kDir * arSphere.fRadius + arSphere.Center;
}
}   // namespace f4m_1408cb7c0

// @f4 0x1408cb980
namespace f4m_1408cb980 {
struct ConePoint {
  float x, y, z;
  ConePoint(float a, float b, float c) : x(a), y(b), z(c) {}
  ConePoint(const ConePoint &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const ConePoint &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  ConePoint operator*(float scale) const {
    return ConePoint(x * scale, y * scale, z * scale);
  }
  ConePoint operator+(const ConePoint &rhs) const {
    return ConePoint(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  ConePoint operator-(const ConePoint &rhs) const {
    return ConePoint(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  ConePoint cross(const ConePoint &rhs) const {
    return ConePoint(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z, x * rhs.y - y * rhs.x);
  }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = ConePoint(0, 0, 0);
    }
  }
};

struct ConeAxisSegment {
  ConePoint origin;
  ConePoint axis;
  ConePoint end() const { return origin + axis; }
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

ConePoint FUN_1408cb980(const TruncatedCone &cone, const ConePoint &direction) {
  ConePoint radial = cone.segment.axis.cross(direction).cross(cone.segment.axis);
  radial.normalize();
  const ConePoint base = cone.segment.origin + radial * cone.baseRadius;
  const ConePoint top = radial * cone.topRadius + cone.segment.end();
  return direction.dot(top - base) < 0.0f ? base : top;
}
}   // namespace f4m_1408cb980

// @f4 0x1408cbc50
namespace f4m_1408cbc50 {
struct Point {
  float x, y, z;
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point operator*(float scale) const {
    return Point(x * scale, y * scale, z * scale);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point(const Point &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
struct BoxAxis {
  float x, y, z;
  float w;
  operator Point() const { return Point(x, y, z); }
};
struct OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

Point FUN_1408cbc50(const OrientedBox &box, const Point &direction) {
  Point result = box.center;
  for (unsigned i = 0; i < 3; ++i) {
    const Point axis = box.axes[i];
    const float projection = direction.dot(axis);
    const float sign =
        projection > 0.0f ? 1.0f : (projection < 0.0f ? -1.0f : 0.0f);
    result += axis * box.extents[i] * sign;
  }
  return result;
}
}   // namespace f4m_1408cbc50
