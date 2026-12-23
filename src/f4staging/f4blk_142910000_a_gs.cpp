// src/f4staging/f4blk_142910000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14291a190
namespace f4m_14291a190 {
struct FrustumPoint {
    float x, y, z;
    FrustumPoint(const FrustumPoint &v) : x(v.x), y(v.y), z(v.z) {}
    FrustumPoint(float px, float py, float pz) : x(px), y(py), z(pz) {}
    FrustumPoint cross(FrustumPoint rhs) const {
        return FrustumPoint(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z, x * rhs.y - y * rhs.x);
    }
    float dot(const FrustumPoint &rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    FrustumPoint operator*(float scale) const {
        return FrustumPoint(x * scale, y * scale, z * scale);
    }
    FrustumPoint operator+(const FrustumPoint &rhs) const {
        return FrustumPoint(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    FrustumPoint operator/(float divisor) const {
        return *this * (1.0f / divisor);
    }
    FrustumPoint operator-() const {
        return FrustumPoint(-x, -y, -z);
    }
};

struct FrustumPlane {
    float x, y, z, constant;
    FrustumPlane(const FrustumPlane &v) : x(v.x), y(v.y), z(v.z), constant(v.constant) {}
    FrustumPoint normal() const {
        return FrustumPoint(x, y, z);
    }
};

static inline void swapCorners(FrustumPoint &left, FrustumPoint &right) {
    const FrustumPoint saved = left;
    left = right;
    right = saved;
}

// @f4-second-body 0x142919450
void ComputeFrustumCorners(FrustumPoint *corners, const FrustumPlane *planes) {
    for (int corner = 0; corner < 8; ++corner) {
        const FrustumPlane a = planes[corner >> 2];
        const FrustumPlane b = planes[2 + ((corner >> 1) & 1)];
        const FrustumPlane c = planes[4 + (corner & 1)];
        const FrustumPoint bc = b.normal().cross(c.normal());
        const FrustumPoint ca = c.normal().cross(a.normal());
        const FrustumPoint ab = a.normal().cross(b.normal());
        const FrustumPoint weightedAB = ab * c.constant;
        corners[corner] = -(weightedAB + (bc * a.constant + ca * b.constant))
            / a.normal().dot(bc);
    }
    swapCorners(corners[0], corners[1]);
    swapCorners(corners[4], corners[5]);
}

namespace Umbra
{
class Vector3
{
  public:
    float x, y, z;
    Vector3() : x(0), y(0), z(0) {}
    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    Vector3 operator-(const Vector3& b) const { return Vector3(x - b.x, y - b.y, z - b.z); }
    Vector3 operator-() const { return Vector3(-x, -y, -z); }
    Vector3 operator*(float scale) const { return Vector3(x * scale, y * scale, z * scale); }
    Vector3& operator+=(const Vector3& v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    float dot(const Vector3& b) const { return x * b.x + y * b.y + z * b.z; }
    Vector3 cross(const Vector3& b) const
    {
        return Vector3(y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x);
    }
    Vector3 normalized() const { return *this * (1.0f / sqrtf(x * x + y * y + z * z)); }
};
class Vector4
{
  public:
    float x, y, z, w;
    Vector4(const Vector3& v, float d) : x(v.x), y(v.y), z(v.z), w(d) {}
    void set(const Vector3& v, float d)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        w = d;
    }
};
class ShadowUtils
{
  public:
    static void getShadowClipPlanes(const Vector3& lightDir, Vector4 planes[], Vector4 clipPlanes[],
                                    int& count);
};

// src: PDB 1.10.155 0x14291a190
void ShadowUtils::getShadowClipPlanes(const Vector3& lightDir, Vector4 planes[], Vector4 clipPlanes[],
                                      int& count)
{
    count = 0;
    for (int i = 0; i < 6; ++i)
    {
        if (planes[i].x * lightDir.x + planes[i].y * lightDir.y + planes[i].z * lightDir.z < 0.0f)
        {
            clipPlanes[count] = planes[i];
            ++count;
        }
    }
    Vector3 corners[8];
    ComputeFrustumCorners(reinterpret_cast<FrustumPoint*>(corners), reinterpret_cast<const FrustumPlane*>(planes));
    struct Face
    {
        int vertex[4];
        Vector3 normal;
    };
    Face faces[6] = {{{0, 1, 2, 3}}, {{7, 6, 5, 4}}, {{4, 5, 1, 0}},
                     {{5, 6, 2, 1}}, {{6, 7, 3, 2}}, {{7, 4, 0, 3}}};
    for (int i = 0; i < 6; ++i)
    {
        Face& face = faces[i];
        Vector3 b = corners[face.vertex[1]] - corners[face.vertex[2]];
        Vector3 a = corners[face.vertex[3]] - corners[face.vertex[2]];
        face.normal = a.cross(b).normalized();
    }
    struct Edge
    {
        int first, second, left, right;
    };
    const Edge edges[12] = {{0, 1, 0, 2}, {1, 2, 0, 3}, {2, 3, 0, 4}, {3, 0, 0, 5},
                            {7, 6, 1, 4}, {6, 5, 1, 3}, {5, 4, 1, 2}, {4, 7, 1, 5},
                            {7, 3, 4, 5}, {5, 1, 2, 3}, {2, 6, 4, 3}, {0, 4, 2, 5}};
    Vector3 center;
    for (int i = 0; i < 8; ++i)
        center += corners[i];
    center = center * 0.125f;
    for (int i = 0; i < 12; ++i)
    {
        float left = faces[edges[i].left].normal.dot(lightDir);
        float right = faces[edges[i].right].normal.dot(lightDir);
        if ((left > 0 && right <= 0) || (left <= 0 && right > 0))
        {
            Vector3 first = corners[edges[i].first];
            Vector3 direction = corners[edges[i].second] - first;
            Vector3 normal = direction.cross(lightDir).normalized();
            // Q14: the y term is written first; the sum's value is the same and the listing adds x + y.
            if (normal.y * (center.y - first.y) + normal.x * (center.x - first.x) + normal.z * (center.z - first.z) < 0)
                normal = -normal;
            float d = -first.dot(normal);
            float length = sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z + d * d);
            Vector4 plane(normal, d);
            if (length != 0.0f)
            {
                float scale = float(1.0 / length);
                plane.set(normal * scale, d * scale);
            }
            clipPlanes[count] = plane;
            ++count;
        }
    }
}
}
}   // namespace f4m_14291a190

// @f4 0x14291ad80
namespace f4m_14291ad80 {
void UmbraMatrix4x4SetIdentity(float *);
void UmbraMatrix4x4Transpose(float (*)[4]);
namespace Umbra {
class Vector3 {
public:
  float v[3];
  Vector3() {}
  Vector3(float a, float b, float c) {
    v[0] = a;
    v[1] = b;
    v[2] = c;
  }
  Vector3 &operator=(const Vector3 &src) {
    v[0] = src.v[0];
    v[1] = src.v[1];
    v[2] = src.v[2];
    return *this;
  }
  float dot(const Vector3 &other) const {
    return v[0] * other.v[0] + v[1] * other.v[1] + v[2] * other.v[2];
  }
  Vector3 scaled(float scale) const {
    Vector3 result(v[0] * scale, v[1] * scale, v[2] * scale);
    return result;
  }
  void normalize() {
    float scale = 1.0f / sqrtf(dot(*this));
    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
  }
  Vector3 cross(const Vector3 &other) const {
    Vector3 out(v[1] * other.v[2] - v[2] * other.v[1],
                v[2] * other.v[0] - v[0] * other.v[2],
                v[0] * other.v[1] - v[1] * other.v[0]);
    return out;
  }
};
class Matrix4x4 {
public:
  float m[4][4];
  Matrix4x4 &operator=(const Matrix4x4 &src) {
    for (int y = 0; y < 4; ++y)
      for (int x = 0; x < 4; ++x)
        m[y][x] = src.m[y][x];
    return *this;
  }
  Vector3 column(int i) const {
    Vector3 v(m[0][i], m[1][i], m[2][i]);
    return v;
  }
  void setColumn(int i, const Vector3 &v) {
    m[0][i] = v.v[0];
    m[1][i] = v.v[1];
    m[2][i] = v.v[2];
  }
};
class MatrixFactory {
public:
  static Matrix4x4 FUN_1428fada0(const Vector3 &);
};
class ShadowUtils {
public:
  static void getWorldToLightMatrix(Matrix4x4 &, const Matrix4x4 &,
                                    const Vector3 &);
};
// src: PDB 1.10.155
void ShadowUtils::getWorldToLightMatrix(Matrix4x4 &out, const Matrix4x4 &camera,
                                        const Vector3 &light) {
  Vector3 forward(camera.m[2][0], camera.m[2][1], camera.m[2][2]);
  forward.normalize();
  Matrix4x4 basis = MatrixFactory::FUN_1428fada0(light);
  Vector3 y = basis.column(1), x = basis.column(0);
  y = y.scaled(y.dot(forward));
  x = x.scaled(x.dot(forward));
  Vector3 right(x.v[0] + y.v[0], x.v[1] + y.v[1], x.v[2] + y.v[2]);
  float lengthSquared = right.dot(right);
  if (sqrtf(lengthSquared) > 0.001f) {
    double len = lengthSquared;
    if (len != 0.0) {
      double inv = 1.0 / sqrt(len);
      right.v[0] = float(right.v[0] * inv);
      right.v[1] = float(right.v[1] * inv);
      right.v[2] = float(right.v[2] * inv);
    }
    Vector3 up = light.cross(right);
    up.normalize();
    UmbraMatrix4x4SetIdentity(out.m[0]);
    out.setColumn(0, right);
    out.setColumn(1, up);
    out.setColumn(2, light);
  } else
    out = basis;
  UmbraMatrix4x4Transpose(out.m);
}
} // namespace Umbra
}   // namespace f4m_14291ad80
