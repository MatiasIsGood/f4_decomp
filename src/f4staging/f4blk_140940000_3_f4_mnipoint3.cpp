// src/f4staging/f4blk_140940000_3_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x140943830
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140943830 {
// CombatMathUtilities::CheckIntersection<SweptShape<SweptShape<AABB>>,Point>: GJK intersection test of a twice-swept box
// and a point. Port of the matched CheckIntersection<SweptShape<Capsule>,Point> (0x1409603d0) and the
// SweptShape<AABB> loops of earlier contributors (0x140959300, 0x140959850): the inner swept support 0x1409382c0 is
// called out of line at the first push and inlined in the loop (Q14 twin). Outer translation: Dot and add written member
// by member at the first push; named y,x,z locals in the loop (rule A).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }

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
  ~BSTArray() {
    if (data()) {
      this->ExtendedBuffer.allocator.Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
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
class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
// src: PC_PDB_2019 0x1408cc180
bool UpdateSimplex(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arDirection);

inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y, d.z > 0.0f ? a.Max.z : a.Min.z);
}

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) {
  NiPoint3 kResult(arPoint.m_Point.x, arPoint.m_Point.y, arPoint.m_Point.z);
  return kResult;
}

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection);

inline NiPoint3 CalculateSupport(const SweptShape<SweptShape<AABB> > &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (arDirection.x * arShape.Translation.x + arDirection.y * arShape.Translation.y + arDirection.z * arShape.Translation.z > 0.0f) {
    kSupport.x += arShape.Translation.x;
    kSupport.y += arShape.Translation.y;
    kSupport.z += arShape.Translation.z;
  }
  return kSupport;
}
template <class First, class Second>
inline NiPoint3 CalculateSupport(const First &arShape1, const Second &arShape2, const NiPoint3 &arDirection) {
  NiPoint3 p = CalculateSupport(arShape1, arDirection);
  NiPoint3 q = CalculateSupport(arShape2, -arDirection);
  return p - q;
}

inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}
// Q14: loop-site twin of the inner swept support 0x1409382c0 (called out of line at the first push, inlined in the
// loop), after the matched CheckIntersection<SweptShape<AABB>,Capsule> twin.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<AABB> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport;
  kSupport.z = arDirection.z > 0.0f ? arShape.mShape.Max.z : arShape.mShape.Min.z;
  kSupport.y = arDirection.y > 0.0f ? arShape.mShape.Max.y : arShape.mShape.Min.y;
  kSupport.x = arDirection.x > 0.0f ? arShape.mShape.Max.x : arShape.mShape.Min.x;
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport = kSupport + CopyPoint(arShape.Translation);
  return kSupport;
}
__forceinline NiPoint3 SupportLoop(const SweptShape<SweptShape<AABB> > &arShape1, const Point &arShape2, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupportLoop(arShape1.mShape, arDirection);
  const float ty = arShape1.Translation.y;
  const float tx = arShape1.Translation.x;
  const float tz = arShape1.Translation.z;
  if (arDirection.x * tx + arDirection.y * ty + arDirection.z * tz > 0.0f) {
    kSupport.x += tx;
    kSupport.y += ty;
    kSupport.z += tz;
  }
  NiPoint3 q = CalculateSupport(arShape2, -arDirection);
  return kSupport - q;
}
template <class First, class Second>
bool CheckIntersection(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140943830
bool CheckIntersection(const SweptShape<SweptShape<AABB> > &arShape1, const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  NiPoint3 kFirst = CalculateSupport(arShape1, arShape2, DAT_1438487a0);
  simplex.push_back(kFirst);
  NiPoint3 dir = -simplex.back();
  char result = -1;
  unsigned iteration = 0;
  do {
    if (iteration >= 20)
      break;
    simplex.push_back(SupportLoop(arShape1, arShape2, dir));
    if (!(Dot(simplex.back(), dir) >= 0.0f))
      result = 0;
    else if (UpdateSimplex(simplex, dir))
      result = 1;
    ++iteration;
  } while (result == -1);
  return result == 1;
}

} // namespace CombatMathUtilities
}   // namespace f4m_140943830
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
