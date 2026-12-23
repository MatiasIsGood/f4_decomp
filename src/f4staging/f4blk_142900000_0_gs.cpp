// src/f4staging/f4blk_142900000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1429003c0
namespace f4m_1429003c0 {
extern "C" {
extern __declspec(align(16)) const float DAT_142c5b760[4];
extern const __m128i DAT_142c49190, DAT_142ea1ca0;
}
namespace Umbra {

// The class layouts are inferred from the frustum, scissor and camera routines.
// Field, parameter, local and inline helper names are ours.

class Vector4i {
public:
  __declspec(align(16)) int v[4];
  __forceinline __m128i load() const {
    return _mm_load_si128(reinterpret_cast<const __m128i *>(v));
  }
};

class Vector3 {
public:
  float v[3];
};

class Transformer {
public:
  __m128 rows[4];
  __m128 clipColumns[4];
  float planeCoefficients[22][4];
  __m128 equations[22];
  __m128 positiveCornerMasks[22];
  Vector3 camera;
  int numPlanes, projectionType;
  bool reflected;
  __m128 prediction;
  bool usePrediction;
  int activePlanes[22];
  __m128 boundsMin, boundsMax, cameraPlane;
  bool finiteFar, orthographic;
  Vector4i scissor;
  int threadIndex, threadCount, requestedColumns;

  // Q14: Read each packed column by value through a local reference.
  __forceinline __m128 column(int i) const {
    const __m128 &values = clipColumns[i];
    return values;
  }
  void transformBox(__m128i &rect, __m128 boxMin, __m128 boxMax, bool clipNear,
                    float &area) const;
};
// Q14: Inline the vector helpers and pass the selection operands by value.
static __forceinline __m128 select(__m128 condition, __m128 yes, __m128 no) {
  return _mm_or_ps(_mm_and_ps(condition, yes), _mm_andnot_ps(condition, no));
}

static __forceinline __m128 safeReciprocal(__m128 w) {
  return _mm_rcp_ps(
      select(_mm_cmpeq_ps(_mm_setzero_ps(), w), _mm_load_ps(DAT_142c5b760), w));
}

static __forceinline __m128i max32(__m128i a, __m128i b) {
  const __m128i greater = _mm_cmpgt_epi32(a, b);
  return _mm_or_si128(_mm_and_si128(greater, a), _mm_andnot_si128(greater, b));
}

static __forceinline __m128 minimumXY(__m128 x, __m128 y) {
  return _mm_min_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}

static __forceinline __m128 maximumXY(__m128 x, __m128 y) {
  return _mm_max_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}
// Q14: Inline both projections with a raw SIMD output rectangle.
__forceinline void Transformer::transformBox(__m128i &rect, __m128 boxMin,
                                             __m128 boxMax, bool clipNear,
                                             float &area) const {
  const __m128 extent = _mm_sub_ps(boxMax, boxMin);
  const __m128 dx = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0), column(0));
  const __m128 dy = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0x55), column(1));
  const __m128 dz = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0xaa), column(2));
  __m128 origin = _mm_add_ps(
      _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0xaa), column(2)), column(3));
  origin = _mm_add_ps(
      origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0x55), column(1)));
  origin = _mm_add_ps(origin,
                      _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0), column(0)));
  // Q14: Build the diagonal from the right corner before computing the top.
  const __m128 right = _mm_add_ps(dx, origin);
  const __m128 diagonal = _mm_add_ps(right, dy);
  const __m128 top = _mm_add_ps(origin, dy);
  const __m128 lowA = _mm_unpacklo_ps(origin, diagonal);
  const __m128 lowB = _mm_unpacklo_ps(right, top);
  const __m128 highA = _mm_unpackhi_ps(origin, diagonal);
  const __m128 highB = _mm_unpackhi_ps(right, top);
  const __m128 x = _mm_unpacklo_ps(lowA, lowB);
  const __m128 y = _mm_unpackhi_ps(lowA, lowB);
  // Q14: Read the scissor after X and Y, before unpacking W.
  const __m128i bounds = scissor.load();
  const __m128 w = _mm_unpackhi_ps(highA, highB);
  const __m128 farX = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0), x);
  const __m128 farY = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0x55), y);
  const __m128 farW = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0xff), w);
  // Q14: Name the near zero mask and use the reciprocal helper on the far face.
  const __m128 nearZero = _mm_cmpeq_ps(_mm_setzero_ps(), w);
  const __m128 invW =
      _mm_rcp_ps(select(nearZero, _mm_load_ps(DAT_142c5b760), w));
  const __m128 invFarW = safeReciprocal(farW);
  const __m128 px = _mm_mul_ps(invW, x);
  const __m128 py = _mm_mul_ps(invW, y);
  const __m128 fx = _mm_mul_ps(invFarW, farX);
  const __m128 fy = _mm_mul_ps(invFarW, farY);
  __m128 lower, upper;
  if (clipNear &&
      _mm_movemask_ps(_mm_cmplt_ps(_mm_min_ps(w, farW), _mm_setzero_ps()))) {
    // Q14: Pair the tests per coordinate. Bind the lower tests by reference
    // and repeat each comparison in its inside mask.
    const __m128 &nxAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), w), x);
    const __m128 nxBelow = _mm_cmplt_ps(x, w);
    const __m128 &nyAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), w), y);
    const __m128 nyBelow = _mm_cmplt_ps(y, w);
    const __m128 &fxAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), farW),
        farX);
    const __m128 fxBelow = _mm_cmplt_ps(farX, farW);
    const __m128 &fyAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), farW),
        farY);
    const __m128 fyBelow = _mm_cmplt_ps(farY, farW);
    const __m128 nxInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), w), x),
        nxBelow);
    const __m128 nyInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), w), y),
        nyBelow);
    const __m128 fxInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), farW),
            farX),
        fxBelow);
    const __m128 fyInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), farW),
            farY),
        fyBelow);
    const __m128 nxLo =
        select(nxAbove, select(nxInside, px, _mm_load_ps(DAT_142c5b760)),
               _mm_set1_ps(-1.0f));
    const __m128 nyLo =
        select(nyAbove, select(nyInside, py, _mm_load_ps(DAT_142c5b760)),
               _mm_set1_ps(-1.0f));
    const __m128 fxLo =
        select(fxAbove, select(fxInside, fx, _mm_load_ps(DAT_142c5b760)),
               _mm_set1_ps(-1.0f));
    const __m128 fyLo =
        select(fyAbove, select(fyInside, fy, _mm_load_ps(DAT_142c5b760)),
               _mm_set1_ps(-1.0f));
    lower = minimumXY(_mm_min_ps(nxLo, fxLo), _mm_min_ps(nyLo, fyLo));
    const __m128 nxHi =
        select(nxBelow, select(nxInside, px, _mm_set1_ps(-1.0f)),
               _mm_load_ps(DAT_142c5b760));
    const __m128 nyHi =
        select(nyBelow, select(nyInside, py, _mm_set1_ps(-1.0f)),
               _mm_load_ps(DAT_142c5b760));
    const __m128 fxHi =
        select(fxBelow, select(fxInside, fx, _mm_set1_ps(-1.0f)),
               _mm_load_ps(DAT_142c5b760));
    const __m128 fyHi =
        select(fyBelow, select(fyInside, fy, _mm_set1_ps(-1.0f)),
               _mm_load_ps(DAT_142c5b760));
    upper = maximumXY(_mm_max_ps(nxHi, fxHi), _mm_max_ps(nyHi, fyHi));
  } else {
    lower = minimumXY(_mm_min_ps(px, fx), _mm_min_ps(py, fy));
    upper = maximumXY(_mm_max_ps(px, fx), _mm_max_ps(py, fy));
  }
  lower = _mm_min_ps(lower, _mm_movehl_ps(lower, lower));
  upper = _mm_max_ps(upper, _mm_movehl_ps(upper, upper));
  const __m128 limits = _mm_movelh_ps(lower, upper);
  // Q14: Load positive one from the shared vector and broadcast negative one.
  // Store the area before applying the quarter scale.
  const __m128 normalized = _mm_max_ps(
      _mm_min_ps(limits, _mm_load_ps(DAT_142c5b760)), _mm_set1_ps(-1.0f));
  const __m128 size =
      _mm_sub_ps(_mm_movehl_ps(normalized, normalized), normalized);
  _mm_store_ss(&area, _mm_mul_ps(_mm_shuffle_ps(size, size, 0x55), size));
  area *= 0.25f;
  // Q14: Keep the pixel scale and offsets literal. Repeat truncation in the
  // inline minimum and the call to max32. Bind the left/top mask by reference
  // and read the same mask from the shared vector for the other half.
  const __m128 scaled =
      _mm_add_ps(_mm_mul_ps(_mm_set1_ps(32.0f), limits),
                 _mm_setr_ps(32.f, 32.f, 32.999996f, 32.999996f));
  const __m128i &leftTop = _mm_set_epi32(0, 0, -1, -1);
  const __m128i greater = _mm_cmpgt_epi32(_mm_cvttps_epi32(scaled), bounds);
  const __m128i smaller =
      _mm_or_si128(_mm_and_si128(greater, bounds),
                   _mm_andnot_si128(greater, _mm_cvttps_epi32(scaled)));
  const __m128i larger = max32(_mm_cvttps_epi32(scaled), bounds);
  _mm_store_si128(&rect, _mm_castps_si128(_mm_or_ps(
                             _mm_andnot_ps(_mm_castsi128_ps(leftTop),
                                           _mm_castsi128_ps(smaller)),
                             _mm_and_ps(_mm_castsi128_ps(DAT_142ea1ca0),
                                        _mm_castsi128_ps(larger)))));
}

struct __declspec(align(16)) ClipDepth {
  float z, w, otherZ, otherW;
  // Q14: Initialize Z and W before the packed store, as in the depth query.
  ClipDepth() : z(0.f), w(0.f) {}
};

struct __declspec(align(16)) Vector4 {
  float x, y, z, w;
  // Q14: Read the three coordinates through a pointer into scalar locals.
  __forceinline Vector4(const Vector3 &p) {
    const float *point = p.v;
    const float px = point[0];
    const float py = point[1];
    const float pz = point[2];
    x = px;
    y = py;
    z = pz;
    w = 1.f;
  }
  __forceinline __m128 load() const { return _mm_load_ps(&x); }
};

class Vector2i {
public:
  int x, y;
};

struct ActivePlaneSet {
  int count;
  int indices[22];
};

class ImpOcclusionBuffer {
public:
  Transformer transformer;
  const __m128 *depthBuffer;
  bool isAABBVisible(const Vector3 &minimum, const Vector3 &maximum,
                     float *contribution) const;
};
extern bool FUN_1428acba0(const Transformer *, __m128, __m128);
extern bool FUN_1428fbe00(const Transformer *, ActivePlaneSet &,
                          const ActivePlaneSet *, __m128, __m128);
extern void FUN_1428fbf10(const Transformer *, const ActivePlaneSet *, __m128,
                          __m128, __m128 &, __m128 &);
extern bool FUN_1428fdd10(const ImpOcclusionBuffer *, const Vector2i &,
                          const Vector2i &, float);

// Q14: Clamp by reference so the selected depth can be read after projection.
static __forceinline const float &smaller(const float &a, const float &b) {
  return a <= b ? a : b;
}

template <int n> static __forceinline __m128 splat(__m128 x) {
  return _mm_shuffle_ps(x, x, n * 0x55);
}
// Q14: Start the sum with Y and X before adding Z and W.
static __forceinline __m128 dot4(__m128 a, __m128 b) {
  __m128 v = _mm_mul_ps(a, b);
  return _mm_add_ps(
      _mm_add_ps(_mm_add_ps(splat<1>(v), splat<0>(v)), splat<2>(v)),
      splat<3>(v));
}

// src: PDB 1.10.155 0x1429003c0
bool ImpOcclusionBuffer::isAABBVisible(const Vector3 &minimum,
                                       const Vector3 &maximum,
                                       float *contribution) const {
  float area;
  if (!contribution)
    contribution = &area;
  __m128 low = Vector4(minimum).load();
  __m128 high = Vector4(maximum).load();
  low = _mm_sub_ps(low, transformer.prediction);
  high = _mm_add_ps(high, transformer.prediction);
  // Q14: Preserve both expanded corners for the active plane test.
  const __m128 queryLow = low, queryHigh = high;
  *contribution = 0.f;
  if (FUN_1428acba0(&transformer, low, high)) {
    ActivePlaneSet planes;
    if (FUN_1428fbe00(&transformer, planes, 0, queryLow, queryHigh))
      FUN_1428fbf10(&transformer, &planes, low, high, low, high);
    if (!depthBuffer) {
      __m128i rect;
      transformer.transformBox(rect, low, high, true, *contribution);
      return true;
    }
    __m128 point = select(transformer.positiveCornerMasks[0], low, high);
    ClipDepth zw;
    _mm_store_ps(&zw.z, _mm_unpacklo_ps(dot4(transformer.rows[2], point),
                                        dot4(transformer.rows[3], point)));
    // Q14: Bind the projection by reference, then copy it for the zero test and
    // clamp.
    const float &projected = zw.z <= 0.f ? 0.f : zw.z / zw.w;
    float ratio = projected;
    if (ratio != 0.f) {
      float depth = smaller(ratio, 1.f);
      __m128i rect;
      // Q14: Clear only the depth path rectangle. The other path writes
      // its rectangle directly even though only the area is returned.
      _mm_store_si128(&rect, _mm_setzero_si128());
      transformer.transformBox(rect, low, high, false, *contribution);
      // Q14: Extract the end point before the start point.
      Vector2i end = {
          _mm_cvtsi128_si32(_mm_srli_si128(_mm_load_si128(&rect), 8)),
          _mm_cvtsi128_si32(_mm_srli_si128(_mm_load_si128(&rect), 12))};
      Vector2i start = {
          _mm_cvtsi128_si32(_mm_load_si128(&rect)),
          _mm_cvtsi128_si32(_mm_srli_si128(_mm_load_si128(&rect), 4))};
      return FUN_1428fdd10(this, start, end, depth);
    }
    *contribution = 1.f;
    return true;
  }
  return false;
}
} // namespace Umbra
}   // namespace f4m_1429003c0
