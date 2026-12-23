// src/f4staging/f4blk_1408e0000_f_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <new>

// @f4 0x1408ef0c0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408ef0c0 {
// CombatMathUtilities::CalculateDistance<SweptShape<AABB>,Capsule>: GJK distance. Built under /fp:fast.
// Builds on an earlier contributor's exact-size near miss of 2026-12-04 (best_1, one swapped load pair left); the
// final change is the CopyPoint form of the loop-site translation add below.
// Port of the matched SweptShape<AABB>,AABB (0x1408ee6b0) with the Capsule loop twin of the matched Cone/Capsule
// (0x140914fe0); both supports are called out of line at the first push and inlined in the loop.
// Builds on the Cone/AABB and Box/AABB recipes by earlier contributors (noalias UpdateClosestPoint declaration,
// both support results named before subtracting) and the SweptShape<AABB>/Box near miss.
// CalculateSupport<AABB>(SweptShape) matches its own address 0x1409382c0 on a local pack (AABB ctor form + operator+=);
// the game calls it out of line at the first push and inlines it in the loop via a __forceinline helper (Q14).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(a.y * a.y + a.x * a.x + a.z * a.z); }

extern const float DAT_142c4caf0;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
extern const float DAT_142c48d60;
extern const float DAT_142c4b190;
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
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
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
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

// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection);
// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z)) + kDir * arCapsule.fRadius;
}

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
// Q14: the loop-site swept support adds the translation through a member-wise copy (the game keeps the translation in
// registers, loaded in the Dot's first-use order y, x, z, and copies the direction for the Dot; a named kT local
// copies the translation instead, and a plain += leaves Translation.x as a memory operand).
inline NiPoint3 CopyPoint(const NiPoint3 &a) { NiPoint3 r(a.x, a.y, a.z); return r; }
template <class T> __forceinline NiPoint3 SweptLoopA(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arShape.Translation, arDirection) > 0.0f)
    kSupport += CopyPoint(arShape.Translation);
  return kSupport;
}
// Q14: the game calls the swept support out of line at the first push and inlines it in the loop;
// __forceinline on this loop-site helper reproduces that.
template <class First, class Second>
__forceinline NiPoint3 SupportLoop(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = SweptLoopA(a, d);
  NiPoint3 q = CalculateSupportInlined(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408ef0c0
float CalculateDistance(const SweptShape<AABB> &arShape1, const Capsule &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, DAT_1438487a0));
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
}   // namespace f4m_1408ef0c0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408ef6a0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408ef6a0 {
// CombatMathUtilities::CalculateDistance<SweptShape<AABB>,Cone>: GJK distance.
// Port of the SweptShape<AABB>,Box match at 0x1408eebc0 (same layout; Cone support called out of line at both sites).
// Builds on the Cone/AABB and Box/AABB recipes by earlier contributors (noalias UpdateClosestPoint declaration,
// both support results named before subtracting).
// CalculateSupport<AABB>(SweptShape) matches its own address 0x1409382c0 on a local pack (AABB ctor form + operator+=);
// the game calls it out of line at the first push and inlines it in the loop: loop site uses a __forceinline twin (Q14).
// Q14: the six local reference aliases (rDirection, rShape, rInitial, rShape2, rSimplex, rPoint) come from a /fp:fast
// permuter run; together (not singly) they give the game's operand order in the loop-inlined Dot(d, Translation).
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
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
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
class Cone;
// src: PC_PDB_2019 0x1408cb980
NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

// Q14: loop-site twin of CalculateSupport<AABB>(SweptShape) above: the game calls the template out of line at the first
// push and inlines it in the loop with a different load/store schedule; __forceinline twin reproduces the loop copy.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<AABB> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport;
  kSupport.z = arDirection.z > 0.0f ? arShape.mShape.Max.z : arShape.mShape.Min.z;
  kSupport.y = arDirection.y > 0.0f ? arShape.mShape.Max.y : arShape.mShape.Min.y;
  kSupport.x = arDirection.x > 0.0f ? arShape.mShape.Max.x : arShape.mShape.Min.x;
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<AABB> &a, const Second &b, const NiPoint3 &d) {
  const NiPoint3 &rDirection = d;
  const SweptShape<AABB> &rShape = a;
  NiPoint3 p = CalculateSupportLoop(rShape, rDirection);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408ef6a0
float CalculateDistance(const SweptShape<AABB> &arShape1, const Cone &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  const NiPoint3 &rInitial = DAT_1438487a0;
  simplex.push_back(Support(arShape1, arShape2, rInitial));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration)
  {
      const Cone &rShape2 = arShape2;
      const NiPoint3 point = currentPoint;
      simplex.push_back(SupportLoop(arShape1, rShape2, -point));
      distance = Length(point);
      BSTSmallArray<NiPoint3, 4> &rSimplex = simplex;
      const NiPoint3 &rPoint = point;
      const float projection = Dot(rPoint, rSimplex.back()) / distance;
      minimum = minimum > projection ? minimum : projection;
      if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
        if (UpdateClosestPoint(simplex, currentPoint))
          result = 1;
      }
      else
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
}   // namespace f4m_1408ef6a0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408efba0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408efba0 {
// CombatMathUtilities::CalculateDistance<SweptShape<AABB>,HalfSpace>: GJK distance.
// Port of the SweptShape<AABB>,Box match at 0x1408eebc0 (same layout; HalfSpace support called out of line at both sites).
// Builds on the Cone/AABB and Box/AABB recipes by earlier contributors (noalias UpdateClosestPoint declaration,
// both support results named before subtracting).
// CalculateSupport<AABB>(SweptShape) matches its own address 0x1409382c0 on a local pack (AABB ctor form + operator+=);
// the game calls it out of line at the first push and inlines it in the loop: loop site uses a __forceinline twin (Q14).
// Q14: the six local reference aliases (rDirection, rShape, rInitial, rShape2, rSimplex, rPoint) come from a /fp:fast
// permuter run; together (not singly) they give the game's operand order in the loop-inlined Dot(d, Translation).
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
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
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
class HalfSpace;
// src: PC_PDB_2019 0x1408cbe90
NiPoint3 CalculateSupport(const HalfSpace &arHalfSpace, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

// Q14: loop-site twin of CalculateSupport<AABB>(SweptShape) above: the game calls the template out of line at the first
// push and inlines it in the loop with a different load/store schedule; __forceinline twin reproduces the loop copy.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<AABB> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport;
  kSupport.z = arDirection.z > 0.0f ? arShape.mShape.Max.z : arShape.mShape.Min.z;
  kSupport.y = arDirection.y > 0.0f ? arShape.mShape.Max.y : arShape.mShape.Min.y;
  kSupport.x = arDirection.x > 0.0f ? arShape.mShape.Max.x : arShape.mShape.Min.x;
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<AABB> &a, const Second &b, const NiPoint3 &d) {
  const NiPoint3 &rDirection = d;
  const SweptShape<AABB> &rShape = a;
  NiPoint3 p = CalculateSupportLoop(rShape, rDirection);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408efba0
float CalculateDistance(const SweptShape<AABB> &arShape1, const HalfSpace &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  const NiPoint3 &rInitial = DAT_1438487a0;
  simplex.push_back(Support(arShape1, arShape2, rInitial));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration)
  {
      const HalfSpace &rShape2 = arShape2;
      const NiPoint3 point = currentPoint;
      simplex.push_back(SupportLoop(arShape1, rShape2, -point));
      distance = Length(point);
      BSTSmallArray<NiPoint3, 4> &rSimplex = simplex;
      const NiPoint3 &rPoint = point;
      const float projection = Dot(rPoint, rSimplex.back()) / distance;
      minimum = minimum > projection ? minimum : projection;
      if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
        if (UpdateClosestPoint(simplex, currentPoint))
          result = 1;
      }
      else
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
}   // namespace f4m_1408efba0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
