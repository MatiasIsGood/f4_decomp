// src/f4staging/f4blk_1424c0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x1424c81f0
namespace f4m_1424c81f0 {
// src: PC_PDB_2019 0x1424c81f0 (function name, parameter names)
// src: PDB 1.10.155 (class and struct keys, members, layouts and sizes of NiPoint2, Sphere and AngleSinCos; NiPoint2's
// constructor from two floats and SqrLength with their parameter names; BSNavmeshMath's class key)

// src: PDB 1.10.155 (members, the constructor from two floats, SqrLength; the size, 8): a private stand-in until a
// shared NiPoint2 exists
class NiPoint2
{
public:
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    float SqrLength() const { return x * x + y * y; }

    float x;
    float y;
};

// src: PDB 1.10.155 (members; the size, 0x10)
struct Sphere
{
    NiPoint3 Center;
    float fRadius;
};

// src: PDB 1.10.155 (members; the size, 8): an angle kept as its cosine and sine
struct AngleSinCos
{
    float fCos;
    float fSin;
};

// src: PDB 1.10.155 (class key, ComputeNormalAngleToTangentsFromPoint)
class BSNavmeshMath
{
public:
    static bool ComputeNormalAngleToTangentsFromPoint(const Sphere& arSphere, const NiPoint3& arPoint, AngleSinCos& arOutRightTangentNormAngle, AngleSinCos& arOutLeftTangentNormAngle);
};

// src: PC_PDB_2019 0x1424c81f0
// The directions of the normals of the two tangents from the point to the sphere's circle in the XY plane: the point's
// direction from the centre turned by the tangent's angle either way (the angle sum and difference, with the tangent's
// cosine and sine scaled by the inverse squared distance); false when the point is inside the circle.
bool BSNavmeshMath::ComputeNormalAngleToTangentsFromPoint(const Sphere& arSphere, const NiPoint3& arPoint, AngleSinCos& arOutRightTangentNormAngle, AngleSinCos& arOutLeftTangentNormAngle)
{
    // Q14: the PDB lists no locals for this function; each local below is ours (rounds without them in the notes)
    NiPoint2 kDelta(arPoint.x - arSphere.Center.x, arPoint.y - arSphere.Center.y);
    float fRadiusSquared = arSphere.fRadius;   // Q14
    fRadiusSquared *= fRadiusSquared;
    float fDistanceSquared = kDelta.SqrLength();   // Q14
    if (fDistanceSquared < fRadiusSquared || fRadiusSquared <= 0.0f)
        return false;
    float fCos = arSphere.fRadius / fDistanceSquared;   // Q14
    float fSin = sqrtf(fDistanceSquared - fRadiusSquared) / fDistanceSquared;   // Q14
    arOutRightTangentNormAngle.fCos = kDelta.x * fCos - kDelta.y * fSin;
    arOutRightTangentNormAngle.fSin = kDelta.y * fCos + kDelta.x * fSin;
    arOutLeftTangentNormAngle.fCos = kDelta.y * fSin + kDelta.x * fCos;
    arOutLeftTangentNormAngle.fSin = kDelta.y * fCos - kDelta.x * fSin;
    return true;
}
}   // namespace f4m_1424c81f0

// @f4 0x1424c8440
namespace f4m_1424c8440 {
// src: reasoned name unknown; kept as the placeholder.
// Area of the triangle a, b, c in the xy plane: half the length of the cross product of its edges.

struct Point2_1424c8440
{
    float x, y;
};

struct Vector3_1424c8440
{
    Vector3_1424c8440(float x, float y, float z) : x(x), y(y), z(z) {}

    Vector3_1424c8440 Cross(const Vector3_1424c8440& o) const
    {
        return Vector3_1424c8440(y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x);
    }

    float Length() const
    {
        return sqrtf(x * x + y * y + z * z);
    }

    float x, y, z;
};

float FUN_1424c8440(const Point2_1424c8440* a, const Point2_1424c8440* b, const Point2_1424c8440* c)
{
    Vector3_1424c8440 ab(b->x - a->x, b->y - a->y, 0.0f);
    Vector3_1424c8440 ac(c->x - a->x, c->y - a->y, 0.0f);
    return ab.Cross(ac).Length() * 0.5f;
}
}   // namespace f4m_1424c8440

// @f4 0x1424c8650
namespace f4m_1424c8650 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& arOther) const {
        NiPoint3 result;
        result.x = x - arOther.x;
        result.y = y - arOther.y;
        result.z = z - arOther.z;
        return result;
    }

    float Length() const {
        return sqrtf(x * x + y * y + z * z);
    }
};

struct BSNavmeshMath {
    static bool IsSphereContained(
        const NiPoint3& arSphereACenter,
        float aSphereARadius,
        const NiPoint3& arSphereBCenter,
        float aSphereBRadius);
};

bool BSNavmeshMath::IsSphereContained(
    const NiPoint3& arSphereACenter,
    float aSphereARadius,
    const NiPoint3& arSphereBCenter,
    float aSphereBRadius)
{
    float fDistance = (arSphereBCenter - arSphereACenter).Length();
    float fMaxRadius = (aSphereARadius > aSphereBRadius) ? aSphereARadius : aSphereBRadius;
    float fMinRadius = (aSphereARadius < aSphereBRadius) ? aSphereARadius : aSphereBRadius;
    return fMaxRadius >= fMinRadius + fDistance;
}

bool FUN_1424c8650(
    const NiPoint3& arSphereACenter,
    float aSphereARadius,
    const NiPoint3& arSphereBCenter,
    float aSphereBRadius)
{
    return BSNavmeshMath::IsSphereContained(arSphereACenter, aSphereARadius, arSphereBCenter, aSphereBRadius);
}
}   // namespace f4m_1424c8650

// @f4 0x1424c8830
namespace f4m_1424c8830 {
struct PlanePoint {
  float x, y;
  PlanePoint(float xValue, float yValue) : x(xValue), y(yValue) {}
  PlanePoint(const PlanePoint &p) : x(p.x), y(p.y) {}
  PlanePoint &operator=(const PlanePoint &p) {
    x = p.x;
    y = p.y;
    return *this;
  }
  PlanePoint &operator+=(const PlanePoint &p) {
    x += p.x;
    y += p.y;
    return *this;
  }
  PlanePoint operator-(const PlanePoint &p) const {
    return PlanePoint(x - p.x, y - p.y);
  }
  PlanePoint &operator*=(float scale) {
    x *= scale;
    y *= scale;
    return *this;
  }
  PlanePoint operator-() const { return PlanePoint(-x, -y); }
};
struct InputPoint : PlanePoint {
  float z;
};
struct Circle3 {
  InputPoint center;
  float radius;
};
struct Segment3 {
  InputPoint first, second;
};
struct LineCircleHit {
  int type;
  struct Intersection {
    int flags;
    PlanePoint point;
    float fraction;
  };
  Intersection first, second;
};

static inline void swapCoordinates(float &a, float &b) {
  float tmp = b;
  b = a;
  a = tmp;
}

bool FUN_1424c8830(const Circle3 &circle, const Segment3 &line,
                   LineCircleHit &hit) {
  bool found = false;
  hit.type = 0;
  if (circle.radius >= 0.001f) {
    PlanePoint start = line.first;
    PlanePoint end = line.second;
    PlanePoint offset = -circle.center;
    start += offset;
    end += offset;
    const float scale = 1.0f / circle.radius;
    start *= scale;
    end *= scale;
    PlanePoint delta = end - start;
    bool swapAxes = fabsf(delta.x) < fabsf(delta.y);
    if (swapAxes) {
      swapCoordinates(delta.x, delta.y);
      swapCoordinates(start.x, start.y);
    }
    const float invDx = 1.0f / delta.x;
    const float slope = delta.y * invDx;
    const float intercept = start.y - slope * start.x;
    const float norm = 1.0f + slope * slope;
    const float intercept2 = intercept * intercept;
    const float discriminant = norm - intercept2;
    if (discriminant >= -0.001f) {
      found = true;
      if (discriminant < 0.001f) {
        const float invNorm = 1.0f / norm;
        hit.type = 3;
        PlanePoint point(-(intercept * slope), intercept);
        point *= invNorm;
        hit.first.point = point;
        hit.first.fraction = (hit.first.point.x - start.x) * invDx;
      } else {
        const float invNorm = 1.0f / norm;
        float root = sqrtf(discriminant);
        float xPlus = (root - intercept * slope) * invNorm;
        float xMinus = (-(intercept * slope) - root) * invNorm;
        float yPlus = (root * slope + intercept) * invNorm;
        float yMinus = (intercept - root * slope) * invNorm;
        hit.type = 4;
        if (delta.x < 0.0f) {
          hit.first.point.x = xPlus;
          hit.first.point.y = yPlus;
          hit.second.point.x = xMinus;
          hit.second.point.y = yMinus;
        } else {
          hit.first.point.x = xMinus;
          hit.first.point.y = yMinus;
          hit.second.point.x = xPlus;
          hit.second.point.y = yPlus;
        }
        hit.first.fraction = (xPlus - start.x) * invDx;
        hit.second.fraction = (xMinus - start.x) * invDx;
      }
    }
    if (swapAxes) {
      swapCoordinates(hit.first.point.x, hit.first.point.y);
      swapCoordinates(hit.second.point.x, hit.second.point.y);
    }
  }
  return found;
}
}   // namespace f4m_1424c8830

// @f4 0x1424c8ce0
namespace f4m_1424c8ce0 {
class NiPoint3
{
  public:
    float x, y, z;
    NiPoint3 operator-(const NiPoint3& b) const {NiPoint3 r; r.x=x-b.x; r.y=y-b.y; r.z=z-b.z; return r;}
    float GetSquaredXYLength() const {return x*x+y*y;}
    void ScaleByInverse(float f) {float inv=1.0f/f; x*=inv; y*=inv; z*=inv;}
};
class SineCosine
{
  public:
    float fCos, fSin;
    SineCosine operator-(const SineCosine&) const;
    bool FUN_006a06f0(const SineCosine&) const;
};
class Sphere
{
  public:
    NiPoint3 Center;
    float fRadius;
};
enum ANGLE_DIRECTION
{
    CLOCKWISE,
    COUNTERCLOCKWISE
};
class SphereTangent
{
  public:
    ANGLE_DIRECTION direction;
    SineCosine start, end;
};
class SphereTangents
{
  public:
    int count;
    SphereTangent tangents[2];
};

inline float FUN_004019b0(float x) {return sqrtf(x);}
// @fnv 0x006bb570
int FUN_1424c8ce0(const Sphere& aSphereA, const Sphere& aSphereB, ANGLE_DIRECTION direction,
                                         SphereTangents& aTangents)
{
    int sumSquared = 0;
    NiPoint3 r1 = aSphereB.Center - aSphereA.Center;
    float delta = aSphereA.fRadius;
    float count = aSphereB.fRadius;
    if (aSphereB.fRadius != 0.0)
    {
        count = 1.0f;
        delta = aSphereA.fRadius / aSphereB.fRadius;
        r1.ScaleByInverse(aSphereB.fRadius);
    }
    else if (aSphereA.fRadius != 0.0)
    {
        delta = 1.0f;
        count = aSphereB.fRadius / aSphereA.fRadius;
        r1.ScaleByInverse(aSphereA.fRadius);
    }
    float r2 = r1.GetSquaredXYLength();
    if (r2 == 0.0)
    {
        aTangents.count = 0;
        return 0;
    }
    float difference = delta - count;
    float distance = difference * difference;
    if (r2 >= distance)
    {
        float tangent = 1.0f / r2;
        float inverse = FUN_004019b0(r2 - distance);
        if (direction == 0)
        {
            aTangents.tangents[sumSquared].direction = CLOCKWISE;
            aTangents.tangents[sumSquared].start.fCos = (difference * r1.x + r1.y * inverse) * tangent;
            aTangents.tangents[sumSquared].start.fSin = (difference * r1.y - r1.x * inverse) * tangent;
        }
        else
        {
            aTangents.tangents[sumSquared].direction = COUNTERCLOCKWISE;
            aTangents.tangents[sumSquared].start.fCos = (difference * r1.x - r1.y * inverse) * tangent;
            aTangents.tangents[sumSquared].start.fSin = (difference * r1.y + r1.x * inverse) * tangent;
        }
        aTangents.tangents[sumSquared].end.fCos = aTangents.tangents[sumSquared].start.fCos;
        aTangents.tangents[sumSquared].end.fSin = aTangents.tangents[sumSquared].start.fSin;
        sumSquared++;
    }
    float sum = delta + count;
    float differenceSquared = sum * sum;
    if (r2 >= differenceSquared)
    {
        float inverse2 = 1.0f / r2;
        float tangent2 = FUN_004019b0(r2 - differenceSquared);
        if (direction == 0)
        {
            aTangents.tangents[sumSquared].direction = COUNTERCLOCKWISE;
            aTangents.tangents[sumSquared].start.fCos = (sum * r1.x + r1.y * tangent2) * inverse2;
            aTangents.tangents[sumSquared].start.fSin = (sum * r1.y - r1.x * tangent2) * inverse2;
        }
        else
        {
            aTangents.tangents[sumSquared].direction = CLOCKWISE;
            aTangents.tangents[sumSquared].start.fCos = (sum * r1.x - r1.y * tangent2) * inverse2;
            aTangents.tangents[sumSquared].start.fSin = (sum * r1.y + r1.x * tangent2) * inverse2;
        }
        aTangents.tangents[sumSquared].end.fCos = -aTangents.tangents[sumSquared].start.fCos;
        aTangents.tangents[sumSquared].end.fSin = -aTangents.tangents[sumSquared].start.fSin;
        sumSquared++;
    }
    aTangents.count = sumSquared;
    return sumSquared;
}
}   // namespace f4m_1424c8ce0
