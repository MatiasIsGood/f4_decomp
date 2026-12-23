// src/f4staging/f4blk_1428c0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <immintrin.h>

// @f4 0x1428ccda0
namespace f4m_1428ccda0 {
struct __declspec(align(16)) ClipVector {
  float x, y, z, w;
  ClipVector(__m128 value) { _mm_store_ps(&x, value); }

  operator __m128() const { return _mm_load_ps(&x); }
  ClipVector operator+(const ClipVector &rhs) const {
    return _mm_add_ps(*this, rhs);
  }
  ClipVector operator-(const ClipVector &rhs) const {
    return _mm_sub_ps(*this, rhs);
  }
  ClipVector operator-() const { return _mm_sub_ps(_mm_setzero_ps(), *this); }
};
extern const __m128 DAT_142c4a520;
struct ClipPlane {
  float x, y, z, distance;
  ClipPlane &operator=(const ClipPlane &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    distance = other.distance;
    return *this;
  }
};
struct ClipVolume {
  ClipPlane planes[6];
  unsigned active;
};
extern ClipPlane *FUN_141baad10(ClipPlane *, const ClipVector &,
                                const ClipVector &, const ClipVector &);
extern ClipPlane *FUN_141baacc0(ClipPlane *, const ClipVector &,
                                const ClipVector &);

static inline float edgeLength(__m128 difference) {
  __m128 square = _mm_mul_ps(difference, difference);
  __m128 zy = _mm_shuffle_ps(square, square, 0x66);
  __m128 sum = _mm_add_ss(square, zy);
  sum = _mm_add_ss(sum, _mm_shuffle_ps(zy, zy, 0x55));
  __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
  return _mm_cvtss_f32(
      _mm_and_ps(_mm_cmp_ps(DAT_142c4a520, length, _CMP_NEQ_UQ), length));
}

void FUN_1428ccda0(void *, ClipVolume &volume, const ClipVector *vertices,
                   const unsigned *indices, unsigned count,
                   const ClipVector &direction, const ClipVector &translation,
                   unsigned faceVertex) {
  volume.active = 0;
  float lengths[5];
  unsigned shortest = 0;
  ClipPlane plane;
  unsigned i = 0;
  for (; i < count; ++i) {

    unsigned slot = i;
    float length =
        edgeLength(vertices[indices[i]] - vertices[indices[(i + 1) % count]]);
    if (i > 4 && length > lengths[shortest]) {
      lengths[shortest] = length;
      slot = shortest;
      shortest = 0;
      for (unsigned j = 1; j < i; ++j) {
        if (j >= 5)
          break;
        if (lengths[j] < lengths[shortest])
          shortest = j;
      }
    }
    if (slot < 5) {
      lengths[slot] = length;
      if (length < lengths[shortest])
        shortest = slot;

      volume.planes[slot] =
          *FUN_141baad10(&plane, vertices[indices[i]] + translation,
                         vertices[indices[(i + 1) % count]] + translation,
                         vertices[indices[i]] + translation - direction);
      volume.active |= 1u << slot;
    }
  }
  unsigned cap = i < 5 ? i : 5;
  volume.planes[cap] =
      *FUN_141baacc0(&plane, -direction, vertices[faceVertex] + translation);
  volume.active |= 1u << cap;
}
}   // namespace f4m_1428ccda0
