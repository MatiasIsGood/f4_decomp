// src/f4staging/f4blk_1408e0000_7_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <new>

// @f4 0x1408e7240
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408e7240 {
// CombatMathUtilities::CalculateDistance<SweptShape<SweptShape<Point>>,Point> 0x1408e7240: GJK distance between a twice
// swept point and a point. Built under /fp:fast; the tolerance is a named constant so it stays a memory operand.
// Builds on earlier contributors' attempts of 2026-12-04 (best_1/best_2: both supports inlined, the swept support
// __forceinline) and the matched sibling recipes of this file.
// Q14 debt: the loop site uses a twin of the double swept support whose outer sweep is written in the mixed form the
// game shows (x and y of the sweep as float locals multiplied with the direction in place, z through a reference alias
// of the sweep, which the game copies); the reference aliases rDirection and rSimplex were found with the offline
// permuter (each moves a register/schedule choice to the game's).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

static const float kTolerance = 0.0001f;
extern const NiPoint3 DAT_1438487a0;
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { FUN_141b10d00(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class HalfSpace : public ShapeT<HalfSpace> {
public:
  NiPoint3 Normal;
  float Distance;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T Shape;
  NiPoint3 Sweep;
};
extern const float DAT_142c48d60;
extern const float DAT_142c4b1f0;
inline float Sign(float v) { return v > 0.0f ? DAT_142c48d60 : (v < 0.0f ? DAT_142c4b1f0 : 0.0f); }
inline NiPoint3 operator*(const NiPoint3 &a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
__declspec(noalias) NiPoint3 CalculateSupport(const HalfSpace &arShape, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}
inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.Position; }
template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  const NiPoint3 &rDirection = arDirection;
  NiPoint3 r = CalculateSupport(arShape.Shape, rDirection);
  if (Dot(arShape.Sweep, arDirection) > 0.0f)
    r += arShape.Sweep;
  return r;
}

template <class First, class Second>
inline NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
// Q14: loop-site twin of the double swept support (outer sweep written out).
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<SweptShape<Point> > &arShape, const NiPoint3 &arDirection) {
  NiPoint3 r = CalculateSupport(arShape.Shape, arDirection);
  const NiPoint3 &kT = arShape.Sweep;
  const float fTy = arShape.Sweep.y;
  const float fTx = arShape.Sweep.x;
  if (arDirection.x * fTx + arDirection.y * fTy + arDirection.z * kT.z > 0.0f)
    { r.x += fTx; r.y += fTy; r.z += kT.z; }
  return r;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<SweptShape<Point> > &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408e7240
float CalculateDistance(const SweptShape<SweptShape<Point> > &arShape1, const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, DAT_1438487a0));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportLoop(arShape1, arShape2, -point));
    distance = Length(point);
    BSTSmallArray<NiPoint3, 4> &rSimplex = simplex;
    const float projection = Dot(point, rSimplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * kTolerance) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  FUN_141b10fc0(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace f4m_1408e7240
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
