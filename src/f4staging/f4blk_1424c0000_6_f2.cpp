// src/f4staging/f4blk_1424c0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x1424c6560
namespace f4m_1424c6560 {
class BSNavmeshMath
{
public:
    static bool IsPointInsideTriangle(NiPoint3 const& aTriVert1Loc, NiPoint3 const& aTriVert2Loc, NiPoint3 const& aTriVert3Loc, NiPoint3 const& aLocation, float& afZDiff, float afMaxZdistAbove, float afMaxZdistBelow);
};

extern float DAT_142c48d60;
extern float DAT_142c49190[4];

// src: PC_PDB_2019 0x1424c6560
bool BSNavmeshMath::IsPointInsideTriangle(NiPoint3 const& aTriVert1Loc, NiPoint3 const& aTriVert2Loc, NiPoint3 const& aTriVert3Loc, NiPoint3 const& aLocation, float& afZDiff, float afMaxZdistAbove, float afMaxZdistBelow)
{
    float y0 = aTriVert1Loc.y;
    float x0 = aTriVert1Loc.x;
    float y2 = aTriVert2Loc.y;
    float x2 = aTriVert2Loc.x;
    float y3 = aTriVert3Loc.y;
    float x3 = aTriVert3Loc.x;

    float area = (x2 - x0) * (y3 - y0) - (x3 - x0) * (y2 - y0);
    if (area == 0.0f)
        return false;

    float x1 = aLocation.x;
    float y1 = aLocation.y;
    float dx2 = x2 - x1;
    float dx3 = x3 - x1;
    float dy2 = y2 - y1;
    float dy3 = y3 - y1;
    float invArea = DAT_142c48d60 / area;

    float w0 = (dy3 * dx2 - dy2 * dx3) * invArea;
    if (!(w0 >= 0.0f))
        return false;

    float dy0 = y0 - y1;
    float dx0 = x0 - x1;
    float w1 = (dy0 * dx3 - dx0 * dy3) * invArea;
    if (!(w1 >= 0.0f))
        return false;

    float w2 = (dx0 * dy2 - dy0 * dx2) * invArea;
    if (!(w2 >= 0.0f))
        return false;

    float z = aLocation.z - (w1 * aTriVert2Loc.z + w0 * aTriVert1Loc.z + w2 * aTriVert3Loc.z);
    if (z > afMaxZdistAbove)
        return false;

    float lower = -afMaxZdistBelow;
    if (!(z >= lower))
        return false;

    afZDiff = z;
    return true;
}
}   // namespace f4m_1424c6560

// @f4 0x1424c66e0
namespace f4m_1424c66e0 {
class __declspec(align(16)) NiPoint3A {
public:
  float x, y, z, w;
  __m128 Get() const { return _mm_load_ps(&x); }
};

extern const NiPoint3A DAT_146593ed0;

static __forceinline __m128 Cross2D(__m128 aU, __m128 aV) {
  __m128 prod = _mm_mul_ps(_mm_shuffle_ps(aV, aV, 0x11), aU);
  prod = _mm_sub_ss(prod, _mm_shuffle_ps(prod, prod, 0x55));
  return _mm_shuffle_ps(prod, prod, 0);
}

static __forceinline bool Equal2D(__m128 aA, __m128 aB) {
  return (_mm_movemask_ps(_mm_cmpeq_ps(aA, aB)) & 3) == 3;
}

static __forceinline bool LessEqual2D(__m128 aA, __m128 aB) {
  return (_mm_movemask_ps(_mm_cmple_ps(aA, aB)) & 3) == 3;
}

class BSNavmeshMath {
public:
  static bool IsPointInsideTriangle(const NiPoint3A &arTriPos0, const NiPoint3A &arTriPos1,
                                    const NiPoint3A &arTriPos2, const NiPoint3A &arPoint,
                                    float &arOUTZDiff, float aMaxDistAbove, float aMaxDistBelow);
};

// src: PC_PDB_2019 0x1424c66e0
bool BSNavmeshMath::IsPointInsideTriangle(const NiPoint3A &arTriPos0, const NiPoint3A &arTriPos1,
                                          const NiPoint3A &arTriPos2, const NiPoint3A &arPoint,
                                          float &arOUTZDiff, float aMaxDistAbove, float aMaxDistBelow) {
  __m128 zero = DAT_146593ed0.Get();
  __m128 p0 = arTriPos0.Get();
  __m128 p1 = arTriPos1.Get();
  __m128 p2 = arTriPos2.Get();
  __m128 denom = Cross2D(_mm_sub_ps(p1, p0), _mm_sub_ps(p2, p0));
  if (!Equal2D(denom, zero)) {
    __m128 point = arPoint.Get();
    __m128 toP2 = _mm_sub_ps(p2, point);
    __m128 toP1 = _mm_sub_ps(p1, point);
    __m128 w0 = _mm_div_ps(Cross2D(toP1, toP2), denom);
    if (LessEqual2D(zero, w0)) {
      __m128 toP0 = _mm_sub_ps(p0, point);
      __m128 w1 = _mm_div_ps(Cross2D(toP2, toP0), denom);
      if (LessEqual2D(zero, w1)) {
        __m128 w2 = _mm_div_ps(Cross2D(toP0, toP1), denom);
        if (LessEqual2D(zero, w2)) {
          __m128 surface =
              _mm_add_ps(_mm_add_ps(_mm_mul_ps(w2, p2), _mm_mul_ps(w1, p1)), _mm_mul_ps(w0, p0));
          __m128 diff = _mm_sub_ps(arPoint.Get(), surface);
          float zDiff = _mm_cvtss_f32(_mm_shuffle_ps(diff, diff, 0xaa));
          arOUTZDiff = zDiff;
          if (zDiff < -aMaxDistBelow || zDiff > aMaxDistAbove)
            return false;
          return true;
        }
        return false;
      }
      return false;
    }
    return false;
  }
  return false;

}
}   // namespace f4m_1424c66e0

// @f4 0x1424c6880
namespace f4m_1424c6880 {
class NiPoint3
{
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const
    {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }

    float x;
    float y;
    float z;
};

class BSNavmeshMath
{
public:
    static int SegmentPlaneIntersection(const NiPoint3& start, const NiPoint3& end,
                                        const NiPoint3& planePoint, const NiPoint3& normal,
                                        NiPoint3* intersection);
};

// src: reasoned (intersection of a segment with the plane through planePoint)
int BSNavmeshMath::SegmentPlaneIntersection(const NiPoint3& start, const NiPoint3& end,
                                            const NiPoint3& planePoint, const NiPoint3& normal,
                                            NiPoint3* intersection)
{
    NiPoint3 direction = end - start;
    const NiPoint3 offset = start - planePoint;
    const float denominator = direction.Dot(normal);
    const float numerator = -offset.Dot(normal);
    if (fabsf(denominator) < 1.0e-7f) {
        return numerator == 0.0f ? -1 : 0;
    }

    const float t = numerator / denominator;
    if (t >= 0.0f && t <= 1.0f) {
        direction *= t;
        direction += start;
        *intersection = direction;
        return 1;
    }
    return 0;
}
}   // namespace f4m_1424c6880

// @f4 0x1424c69e0
namespace f4m_1424c69e0 {
struct NavPoint3 {
    float x, y, z;
    NavPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NavPoint3& operator=(const NavPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }

    NavPoint3 operator-(const NavPoint3& rhs) const {
        return NavPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NavPoint3 operator+(const NavPoint3& rhs) const {
        return NavPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NavPoint3 operator*(float scale) const {
        return NavPoint3(x * scale, y * scale, z * scale);
    }

    float Dot(const NavPoint3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

// src: reasoned from the closest-point equations for two lines
void ClosestPointsOnNavLines(const NavPoint3& a, const NavPoint3& b, const NavPoint3& c,
                             const NavPoint3& d, NavPoint3& firstPoint, NavPoint3& secondPoint)
{
    NavPoint3 u = b - a;
    NavPoint3 v = d - c;
    NavPoint3 w = a - c;
    float uu = u.Dot(u);
    float uv = u.Dot(v);
    float vv = v.Dot(v);
    float uw = u.Dot(w);
    float vw = v.Dot(w);
    float determinant = uu * vv - uv * uv;
    float s, t;
    if (determinant < 1.0e-7f) {
        s = 0.0f;
        t = uv > vv ? uw / uv : vw / vv;
    } else {
        float inverse = 1.0f / determinant;
        s = (uv * vw - vv * uw) * inverse;
        t = (uu * vw - uv * uw) * inverse;
    }
    firstPoint = a + u * s;
    secondPoint = c + v * t;
}
}   // namespace f4m_1424c69e0

// @f4 0x1424c6c40
namespace f4m_1424c6c40 {
struct NavPoint2 {
    float x, y;

    NavPoint2& operator-=(const NavPoint2& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    NavPoint2& operator+=(const NavPoint2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    NavPoint2 operator+(const NavPoint2& rhs) const {
        NavPoint2 copy(*this);
        copy += rhs;
        return copy;
    }
    NavPoint2 operator-(const NavPoint2& rhs) const {
        NavPoint2 copy(*this);
        copy -= rhs;
        return copy;
    }
    NavPoint2 operator*(float factor) const {
        NavPoint2 scaled = *this;
        scaled.x *= factor;
        scaled.y *= factor;
        return scaled;
    }
};

static inline float twiceArea(const NavPoint2& a, const NavPoint2& b, const NavPoint2& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

bool FUN_1424c6c40(const NavPoint2& a, const NavPoint2& b, const NavPoint2& c, const NavPoint2& d,
                   NavPoint2& result) {
    float sideD = twiceArea(d, a, b);
    float sideC = twiceArea(c, a, b);
    if (sideC * sideD < 0.0f || sideC == 0.0f) {
        float sideA = twiceArea(a, c, d);
        float sideB = sideA + sideC - sideD;
        if (fabsf(sideB) < 0.1f)
            sideB = twiceArea(b, c, d);
        if (sideA * sideB <= 0.0f) {
            float fraction = sideA / (sideA - sideB);
            result = a + (b - a) * fraction;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1424c6c40
