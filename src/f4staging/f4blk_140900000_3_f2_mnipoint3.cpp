// src/f4staging/f4blk_140900000_3_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <new>

// @f4 0x140903800
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140903800 {
// CombatMathUtilities::CalculateDistance<SweptShape<Point>,AABB> 0x140903800 (from the matched HalfSpace/AABB siblings).
// Under /fp:fast. Both supports inline; the tolerance is a named constant so it stays a memory operand.
// Builds on an earlier contributor's best attempt of 2026-12-04 (3 rows); the loop-site twin and the while-loop
// form were found with the offline permuter and tidied by hand (statement order / loop form are Q14 debt).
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
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}
inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.Position; }
template <class T>
inline NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 r = CalculateSupport(arShape.Shape, arDirection);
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
// Q14: loop-site twin of the swept-point support. The game keeps the sweep in registers (x, z loaded before the
// direction is negated, y after) and multiplies copies of the direction by them; the sweep components are named
// float locals read y, x, z and the point is reached through a reference alias (Q14 alias), which gives that schedule.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<Point> &arShape, const NiPoint3 &arDirection) {
  const Point &rShape = arShape.Shape;
  NiPoint3 r = CalculateSupport(rShape, arDirection);
  const float fTy = arShape.Sweep.y;
  const float fTx = arShape.Sweep.x;
  const float fTz = arShape.Sweep.z;
  if (arDirection.x * fTx + arDirection.y * fTy + arDirection.z * fTz > 0.0f)
    { r.x += fTx; r.y += fTy; r.z += fTz; }
  return r;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<Point> &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140903800
float CalculateDistance(const SweptShape<Point> &arShape1, const AABB &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, DAT_1438487a0));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  unsigned iteration = 0;
  while (result == -1 && iteration < 20)
  {
      const NiPoint3 point = currentPoint;
      simplex.push_back(SupportLoop(arShape1, arShape2, -point));
      distance = Length(point);
      const float projection = Dot(point, simplex.back()) / distance;
      // Q14: the max is written as a negated compare (the ?: form leaves 4 rows in the loop).
      if (!(minimum > projection))
        minimum = projection;
      if (distance >= 0.01 && distance >= minimum + distance * kTolerance) {
        if (UpdateClosestPoint(simplex, currentPoint))
          result = 1;
      }
      else
        result = 0;
      ++iteration;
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
}   // namespace f4m_140903800
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140903c90
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140903c90 {
// CombatMathUtilities::CalculateDistance<SweptShape<Point>,Box>: GJK distance between a swept point and an oriented box.
// Builds on earlier contributors' work on this family: the CalculateDistance<Box,AABB> recipe (__declspec(noalias)
// on the UpdateClosestPoint declaration, support bodies in the same file) and this function's exact-size near miss
// of 2026-12-04 by another contributor, which differed only in which callee-saved register held arShape1.
// Q14 here: CalculateSupport(SweptShape<Point>) reads the point's position through arShape directly, and
// CalculateSupport(Box) reads the half extent twice (see both below).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float DAT_142c4caf0;
extern const float DAT_142c4b190;
extern const float DAT_142c48d60;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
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
class Point : public ShapeT<Point> {
public:
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T Shape;
  NiPoint3 Sweep;
};
extern const float DAT_142c4b1f0;
inline float Sign(float v) { return v > 0.0f ? DAT_142c48d60 : (v < 0.0f ? DAT_142c4b1f0 : 0.0f); }
inline NiPoint3 operator*(const NiPoint3 &a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
class Box : public ShapeT<Box> {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
// CalculateSupport(Box): the box centre plus, per axis, the axis scaled by its half extent towards the direction.
// Q14: the half extent is a named local for the x and z products and is read from the box again for the y product
// (operand order extent * axis.y). That is what makes the compiler keep axis.y as a memory operand and copy the
// extent for it, as the game does; one local for all three products multiplies all three rows in place.
// @f4-second-body 0x1408cbc50
// src: PC_PDB_2019 0x1408cbc50
NiPoint3 CalculateSupport(const Box &arBox, const NiPoint3 &arDirection) {
  NiPoint3 r(arBox.Center.x, arBox.Center.y, arBox.Center.z);
  for (int i = 0; i < 3; ++i) {
    const NiPoint3 &axis = Row(arBox.Orientation, i);
    const float s = Sign(Dot(arDirection, axis));
    const float e = (&arBox.HalfExtents.x)[i];
    r += NiPoint3(axis.x * e, (&arBox.HalfExtents.x)[i] * axis.y, axis.z * e) * s;
  }
  return r;
}
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// CalculateSupport(SweptShape<Point>): the point, moved by the sweep when the sweep points along the direction.
// Q14: the point's position is read member by member through arShape here (not through a CalculateSupport(Point)
// helper). The three direct uses of arShape in the loop's inlined copy are what make the compiler keep arShape1 in
// rdi and the iteration counter in esi, as the game does; with a helper call (one use) the two swap.
inline NiPoint3 CalculateSupport(const SweptShape<Point> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 r(arShape.Shape.Position.x, arShape.Shape.Position.y, arShape.Shape.Position.z);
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
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140903c90
float CalculateDistance(const SweptShape<Point> &arShape1, const Box &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, DAT_1438487a0));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(CalculateSupport(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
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
}   // namespace f4m_140903c90
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
