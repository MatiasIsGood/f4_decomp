// src/f4staging/f4blk_142900000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x142900000
namespace f4m_142900000 {
struct __declspec(align(16)) ClipDepth {
  float z, w, otherZ, otherW;
  ClipDepth() : z(0.f), w(0.f) {}
};
struct Point3 {
  float x, y, z;
};
struct __declspec(align(16)) HPoint {
  float x, y, z, w;
  HPoint(const Point3 &p) : x(p.x), y(p.y), z(p.z), w(1.f) {}
  __m128 load() const { return _mm_load_ps(&x); }
};
template <class T> const T &smaller(const T &a, const T &b) {
  if (a <= b)
    return a;
  return b;
}
template <class T> const T &larger(const T &a, const T &b) {
  return a >= b ? a : b;
}

struct Int2 {
  int x, y;
};
struct OcclusionQuery {
  __m128 rows[4];
  __declspec(align(16)) float clipColumns[4][4];
  char frustumData[0x2c0];
  __m128 depthMask;
  char cameraData[0x170];
  __m128 prediction;
  char rasterState[0xa0];
  __m128i clip;
  char queryState[0x10];
  void *depthBuffer;
};
extern bool FUN_1428fc280(const OcclusionQuery *, const void *, const __m128 &,
                          const __m128 &);
extern bool FUN_1428fd930(const OcclusionQuery *, const Int2 &, const Int2 &,
                          float);
extern __declspec(align(16)) const float DAT_142c5b760[4];

extern const __m128i DAT_142ea1ca0;

static __m128 choose(__m128 mask, __m128 a, __m128 b) {
  return _mm_or_ps(_mm_and_ps(mask, a), _mm_andnot_ps(mask, b));
}
template <int n> static __m128 splat(__m128 x) {
  return _mm_shuffle_ps(x, x, n * 0x55);
}
static __m128 dot4(__m128 a, __m128 b) {
  __m128 v = _mm_mul_ps(a, b);
  return _mm_add_ps(
      _mm_add_ps(_mm_add_ps(splat<0>(v), splat<1>(v)), splat<2>(v)),
      splat<3>(v));
}
static __forceinline __m128 minimumXY(__m128 x, __m128 y) {
  return _mm_min_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}
static __forceinline __m128 maximumXY(__m128 x, __m128 y) {
  return _mm_max_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}
static __forceinline void transformBox(const OcclusionQuery &query,
                                       __m128i &pixels, __m128 boxMin,
                                       __m128 boxMax, __m128i bounds,
                                       float &area) {
  const __m128 extent = _mm_sub_ps(boxMax, boxMin);
  const __m128 dx = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0),
                               _mm_load_ps(query.clipColumns[0]));
  const __m128 dy = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0x55),
                               _mm_load_ps(query.clipColumns[1]));
  const __m128 dz = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0xaa),
                               _mm_load_ps(query.clipColumns[2]));
  __m128 origin = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0xaa),
                                        _mm_load_ps(query.clipColumns[2])),
                             _mm_load_ps(query.clipColumns[3]));
  origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0x55),
                                         _mm_load_ps(query.clipColumns[1])));
  origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0),
                                         _mm_load_ps(query.clipColumns[0])));
  const __m128 right = _mm_add_ps(dx, origin);
  const __m128 diagonal = _mm_add_ps(right, dy);
  const __m128 top = _mm_add_ps(origin, dy);
  const __m128 lowA = _mm_unpacklo_ps(origin, diagonal);
  const __m128 lowB = _mm_unpacklo_ps(right, top);
  const __m128 highA = _mm_unpackhi_ps(origin, diagonal);
  const __m128 highB = _mm_unpackhi_ps(right, top);
  const __m128 x = _mm_unpacklo_ps(lowA, lowB);
  const __m128 y = _mm_unpackhi_ps(lowA, lowB);
  const __m128 w = _mm_unpackhi_ps(highA, highB);
  const __m128 &farX = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0), x);
  const __m128 &farY = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0x55), y);
  const __m128 farW = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0xff), w);
  const __m128 &zeroW = _mm_cmpeq_ps(_mm_setzero_ps(), w);
  const __m128 safeW = choose(zeroW, _mm_load_ps(DAT_142c5b760), w);
  const __m128 invW = _mm_rcp_ps(safeW);
  const __m128 &zeroFarW = _mm_cmpeq_ps(_mm_setzero_ps(), farW);
  const __m128 safeFarW =
      _mm_or_ps(_mm_and_ps(zeroFarW, _mm_load_ps(DAT_142c5b760)),
                _mm_andnot_ps(_mm_cmpeq_ps(_mm_setzero_ps(), farW), farW));
  const __m128 invFarW = _mm_rcp_ps(safeFarW);
  const __m128 px = _mm_mul_ps(invW, x);
  const __m128 py = _mm_mul_ps(invW, y);
  const __m128 fx = _mm_mul_ps(invFarW, farX);
  const __m128 fy = _mm_mul_ps(invFarW, farY);
  __m128 lower, upper;
  lower = minimumXY(_mm_min_ps(px, fx), _mm_min_ps(py, fy));
  upper = maximumXY(_mm_max_ps(px, fx), _mm_max_ps(py, fy));
  lower = _mm_min_ps(lower, _mm_movehl_ps(lower, lower));
  upper = _mm_max_ps(upper, _mm_movehl_ps(upper, upper));
  const __m128 limits = _mm_movelh_ps(lower, upper);
  const __m128 normalized = _mm_max_ps(
      _mm_min_ps(limits, _mm_load_ps(DAT_142c5b760)), _mm_set1_ps(-1.0f));
  const __m128 size =
      _mm_sub_ps(_mm_movehl_ps(normalized, normalized), normalized);
  _mm_store_ss(&area, _mm_mul_ps(_mm_shuffle_ps(size, size, 0x55), size));
  const __m128i screen = _mm_cvttps_epi32(_mm_add_ps(
      _mm_mul_ps(_mm_set1_ps(32.f), limits),
      _mm_set_ps(32.999996185302734f, 32.999996185302734f, 32.f, 32.f)));
  const __m128i &leftTop = _mm_set_epi32(0, 0, -1, -1);
  const __m128i greater = _mm_cmpgt_epi32(screen, bounds);
  const __m128i smaller = _mm_or_si128(_mm_and_si128(greater, bounds),
                                       _mm_andnot_si128(greater, screen));
  const __m128i larger = _mm_or_si128(_mm_and_si128(greater, screen),
                                      _mm_andnot_si128(greater, bounds));
  _mm_store_si128(&pixels, _mm_castps_si128(_mm_or_ps(
                               _mm_andnot_ps(_mm_castsi128_ps(leftTop),
                                             _mm_castsi128_ps(smaller)),
                               _mm_and_ps(_mm_castsi128_ps(DAT_142ea1ca0),
                                          _mm_castsi128_ps(larger)))));
}
bool FUN_142900000(const OcclusionQuery &query, const Point3 &low,
                   const Point3 &high) {
  HPoint low4(low), high4(high);
  __m128 minimum = _mm_sub_ps(low4.load(), query.prediction);
  __m128 maximum = _mm_add_ps(high4.load(), query.prediction);
  _mm_store_ps(&low4.x, minimum);
  _mm_store_ps(&high4.x, maximum);
  if (FUN_1428fc280(&query, 0, low4.load(), high4.load())) {
    if (!query.depthBuffer)
      return true;
    __m128 point = choose(query.depthMask, maximum, minimum);

    ClipDepth zw;
    _mm_store_ps(&zw.z, _mm_unpacklo_ps(dot4(query.rows[2], point),
                                        dot4(query.rows[3], point)));
    float ratio = zw.z <= 0.f ? 0.f : zw.z / zw.w;
    float positive = larger(ratio, 0.f);
    float depth = smaller(positive, 1.f);
    float area;
    __m128i pixels;
    _mm_store_si128(&pixels, _mm_setzero_si128());
    transformBox(query, pixels, minimum, maximum, query.clip, area);
    Int2 end = {_mm_cvtsi128_si32(_mm_srli_si128(pixels, 8)),
                _mm_cvtsi128_si32(_mm_srli_si128(pixels, 12))};
    Int2 start = {_mm_cvtsi128_si32(pixels),
                  _mm_cvtsi128_si32(_mm_srli_si128(pixels, 4))};
    return FUN_1428fd930(&query, start, end, depth);
  }
  return false;
}
}   // namespace f4m_142900000

// @f4 0x142900c40
namespace f4m_142900c40 {
// FUN_142900c40: without the object at +0x590 the answer is true. Otherwise the amount is first mapped from -1..1 to
// 0..1 when the mode at +0x4b0 is 1; the two inputs are converted (FUN_1428fd590, the third one with its flag set)
// and FUN_1428fd930 compares them with the amount and gives the answer. The owner and the converted value are
// private stand-ins in own words.

// A converted value, returned by value.
class ConvertedValue
{
public:
    ConvertedValue() {}

    uint8_t unknown000[0x8];
};

class Owner
{
public:
    bool FUN_142900c40(const void* first, const void* second, float amount);
    ConvertedValue FUN_1428fd590(const void* input, bool flag);
    bool FUN_1428fd930(const ConvertedValue& first, const ConvertedValue& second, float amount);

    uint8_t unknown000[0x4b0];
    uint32_t unknown4b0;
    uint8_t unknown4b4[0xdc];
    void* unknown590;
};

bool Owner::FUN_142900c40(const void* first, const void* second, float amount)
{
    if (!unknown590)
        return true;
    if (unknown4b0 == 1)
        amount = amount * 0.5f + 0.5f;
    return FUN_1428fd930(FUN_1428fd590(first, false), FUN_1428fd590(second, true), amount);
}
}   // namespace f4m_142900c40

// @f4 0x142900ce0
namespace f4m_142900ce0 {
// Handle to a navigation location; non-trivial, so it is returned through memory.
struct LocationHandle
{
    void* location;

    LocationHandle() {}
    LocationHandle(const LocationHandle& other) : location(other.location) {}
};

struct PositionInput;

// Path query with an owner at 0x590 and a mode at 0x4b0.
struct PathQuery
{
    uint8_t header[0x4b0];
    int mode;       // 0x4b0
    uint8_t pad4b4[0xdc];
    void* owner;    // 0x590

    LocationHandle FUN_1428fd590(const PositionInput* position, bool isGoal);
    bool FUN_1428fdd10(const LocationHandle& start, const LocationHandle& goal, float weight);
    bool FUN_142900ce0(const PositionInput* start, const PositionInput* goal, float weight);
};

// Resolves both ends and runs the query; in mode 1 the weight is remapped from [-1, 1] to [0, 1].
bool PathQuery::FUN_142900ce0(const PositionInput* start, const PositionInput* goal, float weight)
{
    if (!owner)
        return true;
    if (mode == 1)
        weight = weight * 0.5f + 0.5f;
    return FUN_1428fdd10(FUN_1428fd590(start, false), FUN_1428fd590(goal, true), weight);
}
}   // namespace f4m_142900ce0
