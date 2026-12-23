// src/f4staging/f4blk_1428f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>

// @f4 0x1428fd590
namespace f4m_1428fd590 {
namespace Umbra
{
class Vector2
{
 public:
    float x;
    float y;
};

class Vector2i
{
 public:
    Vector2i(int ax, int ay) : i(ax), j(ay)
    {
    }

    int i;
    int j;
};

class Transformer
{
 public:
    Vector2i transformClipXYToRaster(const Vector2& clip, bool roundUp) const;
};

// src: PDB 1.10.155 0x1428fd590 (Umbra::Transformer::transformClipXYToRaster)
Vector2i Transformer::transformClipXYToRaster(const Vector2& clip, bool roundUp) const
{
    int bias = roundUp ? 1 : 0;
    return Vector2i((int)(clip.x * 32.0f + 32.0f + bias), (int)(clip.y * 32.0f + 32.0f + bias));
}
}
}   // namespace f4m_1428fd590

// @f4 0x1428fd5e0
namespace f4m_1428fd5e0 {
template <class T> const T &componentMin(const T &a, const T &b) {
  return a <= b ? a : b;
}
template <class T> const T &componentMax(const T &a, const T &b) {
  return a >= b ? a : b;
}

struct FrustumPoint {
  float x, y, z;
  static FrustumPoint min(const FrustumPoint &a, const FrustumPoint &b) {
    return FrustumPoint(componentMin(a.x, b.x), componentMin(a.y, b.y),
                        componentMin(a.z, b.z));
  }
  static FrustumPoint max(const FrustumPoint &a, const FrustumPoint &b) {
    return FrustumPoint(componentMax(a.x, b.x), componentMax(a.y, b.y),
                        componentMax(a.z, b.z));
  }

  FrustumPoint(float px, float py, float pz) : x(px), y(py), z(pz) {}
};
struct Bounds {
  FrustumPoint low, high;
  Bounds()
      : low(FLT_MAX, FLT_MAX, FLT_MAX), high(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
  void grow(const FrustumPoint &point) {
    low = FrustumPoint::min(low, point);
    high = FrustumPoint::max(high, point);
  }
};
struct FrustumPlane {
  float x, y, z, constant;
};
struct __declspec(align(16)) HomogeneousPoint {
  float x, y, z, w;
  HomogeneousPoint(const FrustumPoint &v) : x(v.x), y(v.y), z(v.z), w(1.0f) {}
  __m128 load() const { return _mm_load_ps(&x); }
};
struct ViewFrustum {
  float matrices[2][4][4];
  FrustumPlane planes[22];
  __m128 packed[22];
  __m128 positive[22];
  int clipState[3];
  int count;
  unsigned char clipping[0x20];
  bool unbounded;
  int order[22];
  __m128 minimum, maximum;
  unsigned char projection[0x10];
  bool hasFarPlane;
  FrustumPoint FUN_1428fc590(int corner) const;
  void FUN_1428fd5e0();
};
extern const __m128 DAT_142c7b730;

void ViewFrustum::FUN_1428fd5e0() {
  for (int i = 0; i < count; ++i) {
    order[i] = i;
    __m128 p = _mm_loadu_ps(&planes[i].x);
    packed[i] = p;
    positive[i] = _mm_cmpgt_ps(p, _mm_setzero_ps());
  }
  if (!unbounded && hasFarPlane) {
    Bounds bounds;
    for (int i = 0; i < 8; ++i) {

      bounds.grow(FUN_1428fc590(i));
    }
    minimum = HomogeneousPoint(bounds.low).load();
    maximum = HomogeneousPoint(bounds.high).load();
    __m128 margin = _mm_mul_ps(_mm_sub_ps(maximum, minimum), DAT_142c7b730);
    minimum = _mm_sub_ps(
        minimum, _mm_or_ps(_mm_and_ps(positive[1], margin),
                           _mm_andnot_ps(positive[1], _mm_setzero_ps())));
    maximum = _mm_add_ps(maximum,
                         _mm_or_ps(_mm_andnot_ps(positive[1], margin),
                                   _mm_and_ps(positive[1], _mm_setzero_ps())));
  } else {
    minimum = _mm_set1_ps(-FLT_MAX);
    maximum = _mm_set1_ps(FLT_MAX);
  }
}
}   // namespace f4m_1428fd5e0
