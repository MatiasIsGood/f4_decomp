// src/f4staging/f4blk_1408c0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1408c9750
namespace f4m_1408c9750 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
  NiPoint3 cross(const NiPoint3 &v) const {
    return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
  }
  NiPoint3 unit() const {
    NiPoint3 n(*this);
    float length = sqrtf(n.dot(n));
    if (length > 1.0e-6f) {
      float inverse = 1.0f / length;
      n.x *= inverse;
      n.y *= inverse;
      n.z *= inverse;
    } else {
      n.x = 0.0f;
      n.y = 0.0f;
      n.z = 0.0f;
    }
    return n;
  }
};

struct ScrapPointStorage {
  void *heap;
  NiPoint3 *data;
  unsigned int capacity;
};
struct ScrapPoints {
  ScrapPointStorage storage;
  BSTArrayBase items;
  unsigned int size() const { return items.size; }
  bool empty() const { return !items.size; }
  struct Iterator {
    const NiPoint3 *p;
    Iterator(const NiPoint3 *address) : p(address) {}
    const NiPoint3 &operator*() const { return *p; }
    Iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const Iterator &other) const { return p != other.p; }
  };
  Iterator begin() const { return empty() ? 0 : storage.data; }
  Iterator end() const { return empty() ? 0 : storage.data + size(); }
};

extern const NiPoint3 DAT_145c08da0, DAT_1438487c0;
extern unsigned char DAT_145a5cfcc;
extern const __m128 DAT_142c5af30, DAT_142c5aed0;
extern void FUN_141c945f0(const NiPoint3 &, float angle, NiPoint3 &result,
                          int axis);
extern void FUN_14018a1b0(float *sine, float *cosine, float angle);

struct BoxAttributes {
  unsigned short flags;
  unsigned char group, options;
  BoxAttributes() : flags(0), group(DAT_145a5cfcc), options(0) {}
};

struct BoxAxis {
  float x, y, z, w;
  BoxAxis &operator=(__m128 v) {
    x = v.m128_f32[0];
    y = v.m128_f32[1];
    z = v.m128_f32[2];
    w = v.m128_f32[3];
    return *this;
  }
  BoxAxis &operator=(const BoxAxis &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
  }
};

struct OrientedBox {
  BoxAttributes attributes;
  __declspec(align(16)) BoxAxis axes[3];
  NiPoint3 center, extent;

  void setRotation(float angle) {
    float sine, cosine;
    FUN_14018a1b0(&sine, &cosine, angle);
    __m128 right = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    axes[0] = right;
    axes[1] = _mm_mul_ps(_mm_shuffle_ps(right, right, 0xe1), DAT_142c5af30);
    axes[2] = DAT_142c5aed0;
  }
};

void FUN_1408c9750(const ScrapPoints &points, float angle,
                   const NiPoint3 &padding, OrientedBox &result) {
  NiPoint3 center = DAT_145c08da0;
  for (const NiPoint3 &point : points)
    center += point;
  center = center * (1.0f / points.items.size);

  NiPoint3 minimum = DAT_145c08da0, maximum = DAT_145c08da0;
  const NiPoint3 forward(sinf(angle), cosf(angle), 0.0f);
  const NiPoint3 right = forward.cross(DAT_1438487c0).unit();
  for (const NiPoint3 &point : points) {
    const NiPoint3 offset = point - center;
    NiPoint3 local;
    local.x = offset.dot(right);
    local.y = offset.dot(forward);
    local.z = offset.z;
    minimum = NiPoint3(minimum.x < local.x ? minimum.x : local.x,
                       minimum.y < local.y ? minimum.y : local.y,
                       minimum.z < local.z ? minimum.z : local.z);
    maximum = NiPoint3(maximum.x > local.x ? maximum.x : local.x,
                       maximum.y > local.y ? maximum.y : local.y,
                       maximum.z > local.z ? maximum.z : local.z);
  }
  const NiPoint3 hi = maximum + padding;
  NiPoint3 lo = minimum;
  lo -= padding;
  OrientedBox box;
  const NiPoint3 span = hi - lo;
  box.extent.x = span.x * 0.5f;
  box.extent.y = span.y * 0.5f;
  box.extent.z = span.z * 0.5f;
  FUN_141c945f0((lo + hi) * 0.5f, -angle, box.center, 2);
  const NiPoint3 worldCenter = box.center + center;
  box.setRotation(-angle);
  box.center = worldCenter;
  result = box;
}
}   // namespace f4m_1408c9750
