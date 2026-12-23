// src/f4staging/f4blk_1408f0000_8_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <new>

// @f4 0x1408f8170
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408f8170 {
// CombatMathUtilities::CalculateDistance<SweptShape<Capsule>,Point>: GJK distance between a swept capsule and a point.
// Port of the matched CalculateDistance<AABB,Capsule> (0x1409084f0) and <Cone,Capsule> by earlier contributors
// (noalias UpdateClosestPoint, support results named, Capsule support inlined in the loop via a __forceinline twin,
// Q14) and the matched CalculateDistance<Capsule,AABB> 0x140910140 / <Capsule,SweptShape<Point>> 0x14090fc10. The first
// push inlines the support difference (the Capsule support stays a call); the loop inlines a swept twin.
// Builds on this account's earlier exact-size 3-row near miss (best_1 of 2026-12-04, worker 6).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float DAT_142c4caf0;
extern const float DAT_142c48d60;
extern const float DAT_142c4b190;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > DAT_142c4b190) {
    float fRecip = DAT_142c48d60 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline void UnitizeYX(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > DAT_142c4b190) {
    float fRecip = DAT_142c48d60 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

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
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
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
class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection);

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  return (Dot(kDir, kAxis) > 0.0f ? NiPoint3(arCapsule.Segment.Direction.x + arCapsule.Segment.Start.x, arCapsule.Segment.Direction.y + arCapsule.Segment.Start.y, arCapsule.Segment.Direction.z + arCapsule.Segment.Start.z) : CopyPoint(arCapsule.Segment.Start)) + kDir * arCapsule.fRadius;
}

inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

// The Point support builds its result member by member (a plain `return arPoint.m_Point;` leaves the two
// allocator-functor vtable registers r12/r13 swapped: the extra copy lengthens the loop before register allocation).
inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) {
  NiPoint3 kResult(arPoint.m_Point.x, arPoint.m_Point.y, arPoint.m_Point.z);
  return kResult;
}

template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}
template <class First, class Second>
inline NiPoint3 CalculateSupport(const First &arShape1, const Second &arShape2, const NiPoint3 &arDirection) {
  NiPoint3 p = CalculateSupport(arShape1, arDirection);
  NiPoint3 q = CalculateSupport(arShape2, -arDirection);
  return p - q;
}

// Q14: loop-site twin of the swept support: Capsule support inlined, direction multiplied in place by the translation.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<Capsule> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupportInlined(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}
template <class Second>
__forceinline NiPoint3 SupportInlined(const SweptShape<Capsule> &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408f8170
float CalculateDistance(const SweptShape<Capsule> &arShape1, const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  NiPoint3 kFirst = CalculateSupport(arShape1, arShape2, DAT_1438487a0);
  simplex.push_back(kFirst);
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float minimum = 0.0f;
  float distance = FLT_MAX;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportInlined(arShape1, arShape2, -point));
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
}   // namespace f4m_1408f8170
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
