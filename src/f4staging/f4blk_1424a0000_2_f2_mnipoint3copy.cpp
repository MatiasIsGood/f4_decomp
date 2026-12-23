// src/f4staging/f4blk_1424a0000_2_f2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include <emmintrin.h>
#include <float.h>
#include <math.h>

// @f4 0x1424a2490
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1424a2490 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct __declspec(align(16)) PathVector : NiPoint3 {
  float w;
  PathVector() {}
  PathVector(const NiPoint3 &point) : NiPoint3(point) {}

  operator __m128() const { return _mm_load_ps(&x); }
  PathVector &operator=(__m128 v) {
    _mm_store_ps(&x, v);
    return *this;
  }
};
// Data members of the PDB's BSPathingSolution and BSPathingNode (BSPathingNode's
// members after its BSPathingLocation base are not named in the facts).
class BSPathingNode : public BSPathingLocation {
public:
  uint64_t uiUnknown30;  // meaning unknown
  NiPoint3 kUnknown38;   // meaning unknown
};
class BSVirtualPathingNode;
template <class T, int N> class BSTSmallArray;
template <>
class BSTSmallArray<BSVirtualPathingNode, 2>
    : public BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > {};

extern const __m128 DAT_142c4a520;
extern unsigned DAT_1438a3688; // iFindMaxSpeedMinIterationCount
extern float DAT_1438a36a0;    // fFindMaxSpeedMinParamIncrementPercent

extern const float DAT_142c5442c;
namespace {
struct FindMinimumTurnRadiusFunctor {
  float fMinimumRadius;
};
}

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
  template <class T>
  void IterateOverPathTangentAndAcceleration(T &arFunctor, float afParameter,
                                             float afMaxLookAheadDistance);
  BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex;
  int iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;

  unsigned length() const { return CurrentPathingNodes.size; }
  NiPoint3 positionAt(unsigned index) const {
    const BSPathingNode *p = &static_cast<const BSPathingNode *>(CurrentPathingNodes.data)[index];
    return p->Location;
  }
  bool FUN_14249dde0(float parameter, PathVector &point) const;
  bool FUN_14249e220(float parameter, PathVector &first,
                     PathVector &second) const;
  bool FUN_1424a1270(const PathVector *const &origin, float start,
                     float distance, bool forward, float &end,
                     PathVector &point, float scale) const;
};
static inline float distanceBetween(const PathVector &a, const PathVector &b) {
  __m128 v = _mm_sub_ps(a, b);
  __m128 square = _mm_mul_ps(v, v);
  __m128 other = _mm_shuffle_ps(square, square, 0x66);
  square = _mm_add_ss(square, other);
  other = _mm_shuffle_ps(other, other, 0x55);
  square = _mm_add_ss(square, other);
  __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(square, square, 0));
  return _mm_cvtss_f32(
      _mm_and_ps(_mm_cmpneq_ps(length, DAT_142c4a520), length));
}
static inline float curvatureRadius(const PathVector &first, const PathVector &second) {
  float speed = sqrtf(first.x * first.x + first.y * first.y);
  float radius = FLT_MAX;
  float cross = fabsf(first.y * second.x - first.x * second.y);
  if (cross > DAT_142c5442c)
    radius = speed * speed * speed / cross;
  return radius;
}
// src: PC_PDB_2019 0x1424a2490
template <>
void BSPathingSolution::IterateOverPathTangentAndAcceleration<FindMinimumTurnRadiusFunctor>(
    FindMinimumTurnRadiusFunctor &arFunctor, float parameter, float distance) {
  const BSPathingSolution &path = *this;
  float &minimumRadius = arFunctor.fMinimumRadius;
  float maxStep = 1.0f / DAT_1438a3688;
  float minStep = DAT_1438a36a0 * maxStep;
  float step = 1.0f / DAT_1438a3688;
  float sampled = step;
  PathVector end;
  const bool hasPoints = path.length() > 0;
  bool found = hasPoints;
  if (hasPoints) {
    PathVector origin;
    path.FUN_14249dde0(parameter, origin);
    found = path.FUN_1424a1270(&origin, parameter, distance, true, sampled, end,
                               1.0f);
  }
  if (found) {
    float value = (sampled - parameter) * maxStep;
    step = value < maxStep ? value : maxStep;
  } else if (hasPoints) {
    step = sampled;
  }
  if (hasPoints && step > maxStep)
    step = maxStep;
  else if (step < minStep)
    step = minStep;
  float current = parameter;
  PathVector position;
  path.FUN_14249dde0(current, position);
  bool finished = false;
  float travelled = 0;
  while (travelled <= distance && !finished) {
    PathVector first(NiPoint3::ZERO), second(NiPoint3::ZERO);
    path.FUN_14249e220(current, first, second);
    float radius = curvatureRadius(first, second);
    if (radius < minimumRadius)
      minimumRadius = radius;

    float next = current + step;
    unsigned index = static_cast<unsigned>(next);
    unsigned oldIndex = static_cast<unsigned>(current);
    if (oldIndex + 1 == index) {
      NiPoint3 point = path.positionAt(index);
      PathVector knot(point);
      travelled += distanceBetween(position, knot);
      position.x = point.x;
      position.y = point.y;
      position.z = point.z;
      current = static_cast<float>(index);
      path.FUN_14249e220(current, first, second);
      radius = curvatureRadius(first, second);
      if (radius < minimumRadius)
        minimumRadius = radius;
    }
    finished = next > static_cast<float>(path.length() - 1);
    if (!finished) {
      path.FUN_14249dde0(next, end);
      travelled += distanceBetween(position, end);
      position = static_cast<__m128>(end);
      current = next;
    }
  }
}
}   // namespace f4m_1424a2490
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
