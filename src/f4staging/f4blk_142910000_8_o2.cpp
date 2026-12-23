// src/f4staging/f4blk_142910000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x1429187e0
namespace f4m_1429187e0 {
// Reads count bits starting at bit position pos from a little-endian array of 32-bit words.
uint32_t FUN_1429187e0(const uint32_t* words, int pos, uint32_t count)
{
    uint32_t index = pos >> 5;
    uint32_t shift = pos & 31;
    uint32_t low = words[index] >> shift;
    uint32_t high = words[index + 1] << (32 - shift);
    uint32_t highMask = ~((1u << (31 - shift)) - 1);
    return ((high & highMask) | low) & ((1u << count) - 1);
}
}   // namespace f4m_1429187e0

// @f4 0x142918c90
namespace f4m_142918c90 {
namespace Umbra {
class Vector3 {
public:
  float x, y, z;

  Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
};

class Vector4 {
public:
  float x, y, z, w;
};

class Matrix4x4 {
public:
  Vector4 rows[4];

  Vector3 project(const Vector3 &v) const {
    const double invW = 1.0 /
        (rows[3].x * v.x + rows[3].y * v.y + rows[3].z * v.z + rows[3].w);
    return Vector3(
        static_cast<float>((rows[0].x * v.x + rows[0].y * v.y + rows[0].z * v.z + rows[0].w) * invW),
        static_cast<float>((rows[1].x * v.x + rows[1].y * v.y + rows[1].z * v.z + rows[1].w) * invW),
        static_cast<float>((rows[2].x * v.x + rows[2].y * v.y + rows[2].z * v.z + rows[2].w) * invW));
  }
};

class AABB {
public:
  Vector3 low, high;
};

static inline const float &smaller(const float &a, const float &b) {
  return a <= b ? a : b;
}
static inline const float &larger(const float &a, const float &b) {
  return a >= b ? a : b;
}

static inline void grow(Vector3 &low, Vector3 &high, Vector3 p) {
  const float x = smaller(p.x, low.x);
  const float y = smaller(p.y, low.y);
  low.z = smaller(p.z, low.z);
  low.x = x;
  low.y = y;

  high = Vector3(larger(p.x, high.x), larger(p.y, high.y), larger(p.z, high.z));
}

class ShadowUtils {
public:
  static void getAABB(AABB &bounds, const Matrix4x4 &matrix, const Vector3 *points, int count);
};

// src: PDB 1.10.155
void ShadowUtils::getAABB(AABB &bounds, const Matrix4x4 &matrix,
                          const Vector3 *points, int count) {
  Vector3 low(FLT_MAX, FLT_MAX, FLT_MAX);
  Vector3 high(-FLT_MAX, -FLT_MAX, -FLT_MAX);
  for (int i = 0; i < count; ++i) {
    grow(low, high, matrix.project(points[i]));
  }
  bounds.low.x = low.x;
  bounds.high.x = high.x;
  bounds.low.y = low.y;
  bounds.high.y = high.y;
  bounds.low.z = low.z;
  bounds.high.z = high.z;
}

} // namespace Umbra
}   // namespace f4m_142918c90

// @f4 0x142918f40
namespace f4m_142918f40 {
namespace Umbra
{
class Vector3
{
 public:
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float length() const
    {
        return sqrtf(x * x + y * y + z * z);
    }

    Vector3& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    float x;
    float y;
    float z;
};

class Matrix4x4
{
 public:
    float m[4][4];
};

class ShadowUtils
{
 public:
    static Vector3 getCameraDof(const Matrix4x4& cameraToWorld);
};

// src: PDB 1.10.155 0x142918f40 (Umbra::ShadowUtils::getCameraDof)
Vector3 ShadowUtils::getCameraDof(const Matrix4x4& cameraToWorld)
{
    Vector3 dof(cameraToWorld.m[2][0], cameraToWorld.m[2][1], cameraToWorld.m[2][2]);
    dof *= 1.0f / dof.length();
    return dof;
}
}
}   // namespace f4m_142918f40

// @f4 0x142918fd0
namespace f4m_142918fd0 {
struct Normal {
    float x, y, z;
    float length() const {
        return sqrtf(x * x + y * y + z * z);
    }
};
static float dot(Normal a, const Normal &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
struct Plane {
    float x, y, z, w;
    Plane() {}
    Plane(const Plane &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
    Plane(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Plane operator+(const Plane &b) const {
        Plane v = *this;
        v.x += b.x;
        v.y += b.y;
        v.z += b.z;
        v.w += b.w;
        return v;
    }
    Plane operator-(const Plane &b) const {
        Plane v = *this;
        v.x -= b.x;
        v.y -= b.y;
        v.z -= b.z;
        v.w -= b.w;
        return v;
    }
    Normal getNormal() const {
        Normal n = {x, y, z};
        return n;
    }
    float length() const {
        return sqrtf(x * x + y * y + z * z);
    }
    void normalize() {
        float inverse = 1.0f / length();
        Plane scaled = Plane(inverse * x, inverse * y, inverse * z, inverse * w);
        *this = scaled;
    }
};

struct FrustumMatrix {
    float m[16];
    Plane row(unsigned n) const {
        Plane v;
        v.x = m[n * 4 + 0];
        v.y = m[n * 4 + 1];
        v.z = m[n * 4 + 2];
        v.w = m[n * 4 + 3];
        return v;
    }
};
// src: reasoned from the six frustum planes extracted by the camera setup caller
void ExtractCameraFrustumPlanes(const FrustumMatrix &matrix, Plane *planes, bool *hasFarPlane) {
    const Plane last = matrix.row(3);
    planes[0] = matrix.row(2);
    planes[1] = last - matrix.row(2);
    planes[2] = last - matrix.row(0);
    planes[3] = matrix.row(0) + last;
    planes[4] = last - matrix.row(1);
    planes[5] = matrix.row(1) + last;

    const Normal farNormal = planes[1].getNormal();
    *hasFarPlane = farNormal.length() > 0.0f && dot(planes[0].getNormal(), farNormal) < 0.0f;
    for (unsigned i = 0; i < 6; ++i)
        planes[i].normalize();
}
}   // namespace f4m_142918fd0
