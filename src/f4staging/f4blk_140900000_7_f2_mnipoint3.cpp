// src/f4staging/f4blk_140900000_7_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <new>

// @f4 0x140907c40
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140907c40 {
// CombatMathUtilities::CalculateDistance<AABB,SweptShape<Point> >: GJK distance.
// Port of the matched SweptShape<AABB>,SweptShape<Point> (0x1408ee1e0); the first push calls the support difference
// CalculateSupport<AABB,SweptShape<Point> > (0x140939700) out of line; the loop inlines both supports.
// Builds on the Cone/AABB and Box/AABB recipes by earlier contributors (noalias UpdateClosestPoint declaration,
// both support results named before subtracting) and the SweptShape<AABB>/Box near miss.
// CalculateSupport<AABB>(SweptShape) matches its own address 0x1409382c0 on a local pack (AABB ctor form + operator+=);
// the game calls it out of line at the first push and inlines it in the loop via a __forceinline helper (Q14).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float DAT_142c4caf0;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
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
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

// src: PC_PDB_2019 0x140939700
template <class First, class Second>
NiPoint3 CalculateSupport(const First &arShape1, const Second &arShape2, const NiPoint3 &arDirection);
// Q14: loop-site twins of CalculateSupport(SweptShape) (same results, the game's inlined schedule): Point part
// member-copied x,y,z; Translation read once into floats in y,x,z order.
template <class T> __forceinline NiPoint3 SweptLoopB(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport;
  kSupport.x = arShape.mShape.m_Point.x;
  kSupport.y = arShape.mShape.m_Point.y;
  kSupport.z = arShape.mShape.m_Point.z;
  const float fTy = arShape.Translation.y, fTx = arShape.Translation.x, fTz = arShape.Translation.z;
  if (arDirection.x * fTx + arDirection.y * fTy + arDirection.z * fTz > 0.0f) {
    kSupport.x += fTx;
    kSupport.y += fTy;
    kSupport.z += fTz;
  }
  return kSupport;
}
// Q14: the game calls the swept support out of line at the first push and inlines it in the loop;
// __forceinline on this loop-site helper reproduces that.
template <class First, class Second>
__forceinline NiPoint3 SupportLoop(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = SweptLoopB(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140907c40
float CalculateDistance(const AABB &arShape1, const SweptShape<Point> &arShape2) {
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
}   // namespace f4m_140907c40
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
