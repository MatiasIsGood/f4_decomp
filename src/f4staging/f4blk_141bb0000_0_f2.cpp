// src/f4staging/f4blk_141bb0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>

// @f4 0x141bb03b0
namespace f4m_141bb03b0 {
// A four-float vector.  src: reasoned name
struct Vec4 {
    float m_fX, m_fY, m_fZ, m_fW;
};

// Tells whether the two vectors differ.  src: reasoned name
bool FUN_141bb03b0(const Vec4* a, const Vec4* b)
{
    int nEqual = a->m_fX == b->m_fX && a->m_fY == b->m_fY &&
                 a->m_fZ == b->m_fZ && a->m_fW == b->m_fW;

    return (uint8_t)nEqual == 0;
}
}   // namespace f4m_141bb03b0

// @f4 0x141bb03f0
namespace f4m_141bb03f0 {
struct Vector4 { float x; float y; float z; float w; };
static __forceinline bool Equal4(const Vector4& a, const Vector4& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w;
}
bool FUN_141bb03f0(const Vector4* a, const Vector4* b)
{
    return !Equal4(*a, *b);
}
}   // namespace f4m_141bb03f0

// @f4 0x141bb0f40
namespace f4m_141bb0f40 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  bool operator==(const NiPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
};
extern const NiPoint3 DAT_145c08da0;
struct __declspec(align(16)) AlignedPoint {
  float x, y, z;
};
struct NiTransform {
  __m128 rows[3];
  NiPoint3 translation;
  float scale;
  AlignedPoint rotate(const NiPoint3 &v) const {
    AlignedPoint r;
    r.x = v.x * rows[0].m128_f32[0] + v.y * rows[1].m128_f32[0] +
          v.z * rows[2].m128_f32[0];
    r.y = v.x * rows[0].m128_f32[1] + v.y * rows[1].m128_f32[1] +
          v.z * rows[2].m128_f32[1];
    r.z = v.x * rows[0].m128_f32[2] + v.y * rows[1].m128_f32[2] +
          v.z * rows[2].m128_f32[2];
    return r;
  }
};
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int radiusBits;
  };
  NiBound() : center(DAT_145c08da0), radiusBits(0) {}
  NiBound &operator=(const NiBound &b) {
    center = b.center;
    radius = b.radius;
    return *this;
  }
  void FUN_141bb19a0(const NiBound &, const NiTransform &);
  bool operator==(const NiBound &b) const {
    return center == b.center && radius == b.radius;
  }
};
struct SkinInstance {
  void FUN_141bb3090(NiBound &bound);
};
struct BSGeometry {
  char sceneState[0x70];
  NiTransform world;
  NiBound worldBound;
  char previousWorld[0x48];
  unsigned __int64 flags;
  char geometryState[0x10];
  NiBound modelBound;
  void *properties[2];
  SkinInstance *skin;
  bool fixedBound() const { return ((flags >> 13) & 1) != 0; }
  bool boundUnchanged() const { return ((flags >> 30) & 1) != 0; }
  void setBoundUnchanged(bool b) {
    unsigned __int64 next = flags;
    if (b)
      next |= 1ull << 30;
    else
      next &= ~(1ull << 30);
    flags = next;
  }
  void FUN_141bb0f40();
};
void BSGeometry::FUN_141bb0f40() {
  NiBound &out = worldBound;
  NiBound previous = out;
  if (fixedBound() && previous.radius != 0)
    return;
  if (skin) {
    NiBound bound;
    skin->FUN_141bb3090(bound);
    if (_isnan(bound.radius) || !_finite(bound.radius))
      bound = previous;
    AlignedPoint rotated = world.rotate(bound.center);
    __m128 p = _mm_mul_ps(_mm_load_ps(&rotated.x), _mm_set1_ps(world.scale));
    out.center.x = p.m128_f32[0];
    out.center.y = p.m128_f32[1];
    out.center.z = p.m128_f32[2];
    out.center += world.translation;
    out.radius = world.scale * bound.radius;
  } else
    out.FUN_141bb19a0(modelBound, world);
  if (boundUnchanged())
    setBoundUnchanged(previous == out);
}
}   // namespace f4m_141bb0f40
