// src/f4staging/f4blk_140900000_c_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <new>

// @f4 0x14090c420
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14090c420 {
// 0x14090c420 CombatMathUtilities::CalculateDistance<Box,AABB> -- CHECKPOINT (worker 6, H086, kit 2026-12-03.2)
// f4check MATCH (/fp:fast) with: UpdateClosestPoint 0x1408cc960 as a plain DECLARATION with __declspec(noalias)
// (allowed since 2026-12-03; replaces the old stand-in body) + CalculateSupport(Box) 0x1408cbc50 BODY in the TU.
// noalias on CalculateSupport alone does NOT work: the compiler still assumes the callee may write *arDirection
// ([rsp+0x30]) and reloads it, so -point is not kept in xmm6-8 across the call. The body below is a near miss of
// 0x1408cbc50 (not exact), so this file is NOT submittable until it is replaced by the game-exact body.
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
class Box : public ShapeT<Box> {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
extern const float DAT_142c48d60;
extern const float DAT_142c4b1f0;
inline float Sign(float v) { return v > 0.0f ? DAT_142c48d60 : (v < 0.0f ? DAT_142c4b1f0 : 0.0f); }
inline NiPoint3 operator*(const NiPoint3 &a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
// NEAR-MISS RECONSTRUCTION of 0x1408cbc50 (564 vs 569 B, 72 rows under /fp:fast: register choice of row0.y and
// the z,x,y store order differ). NOT yet the game's body: needs the exact body before this can be submitted.
// @f4-second-body 0x1408cbc50
// src: PC_PDB_2019 0x1408cbc50
NiPoint3 CalculateSupport(const Box &arBox, const NiPoint3 &arDirection) {
  NiPoint3 r(arBox.Center.x, arBox.Center.y, arBox.Center.z);
  for (int i = 0; i < 3; ++i) {
    const NiPoint3 &axis = Row(arBox.Orientation, i);
    const float s = Sign(Dot(arDirection, axis));
    r += axis * (&arBox.HalfExtents.x)[i] * s;
  }
  return r;
}
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  return p - CalculateSupport(b, -d);
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x14090c420
float CalculateDistance(const Box &arShape1, const AABB &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, DAT_1438487a0));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(Support(arShape1, arShape2, -point));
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
}   // namespace f4m_14090c420
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14090c880
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14090c880 {
// CombatMathUtilities::CalculateDistance<Box,Capsule>: GJK distance between an oriented box and a capsule.
// Builds on an earlier contributor's CalculateDistance<Box,AABB> recipe (noalias UpdateClosestPoint declaration +
// the support functions' bodies in the same file, as the game built CombatMathUtilities.cpp whole) and on the
// matched CalculateDistance<Cone,AABB>. Uses __declspec(noalias) on the UpdateClosestPoint declaration; in
// CalculateSupport(Cone) the direction is copied member-wise in y,x,z statement order (Q14: statement order).
// Q14: Length is written y*y + x*x + z*z (gives the game's square order under /fp:fast); the support results are
// named before the subtraction; the game inlines CalculateSupport(Capsule) only at the loop's call (a __forceinline
// twin stands for that site, see below).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(a.y * a.y + a.x * a.x + a.z * a.z); }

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
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public ShapeT<Box> {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
extern const float DAT_142c4b1f0;
inline float Sign(float v) { return v > 0.0f ? DAT_142c48d60 : (v < 0.0f ? DAT_142c4b1f0 : 0.0f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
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

// @f4-second-body 0x1408cb860
// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir = arDirection;
  UnitizeYX(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? NiPoint3(arCapsule.Segment.Direction.x + arCapsule.Segment.Start.x, arCapsule.Segment.Direction.y + arCapsule.Segment.Start.y, arCapsule.Segment.Direction.z + arCapsule.Segment.Start.z) : CopyPoint(arCapsule.Segment.Start)) + kDir * arCapsule.fRadius;
}

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z)) + kDir * arCapsule.fRadius;
}

template <class First>
__forceinline NiPoint3 SupportInlined(const First &a, const Capsule &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupportInlined(b, -d);
  return p - q;
}
template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x14090c880
float CalculateDistance(const Box &arShape1, const Capsule &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, DAT_1438487a0));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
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
}   // namespace f4m_14090c880
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
