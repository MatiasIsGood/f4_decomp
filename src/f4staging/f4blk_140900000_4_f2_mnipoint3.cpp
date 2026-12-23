// src/f4staging/f4blk_140900000_4_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <new>

// @f4 0x1409040f0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1409040f0 {
// CombatMathUtilities::CalculateDistance<SweptShape<Point>,Capsule> 0x1409040f0: GJK distance between a swept point and a
// capsule. Built under /fp:fast. Builds on an earlier contributor's best_1 of 2026-12-04 (pair support out of line for
// the first push, __forceinline Capsule twin in the loop, noalias UpdateClosestPoint) and on the matched
// <SweptShape<Point>,HalfSpace> sibling (swept-point support reading the position through arShape directly).
// Q14 debt (found with the offline permuter, then minimised by hand): the loop passes arShape2 through a local
// reference alias, the capsule twin names its axis after unitizing the direction, and its false branch copies the start
// point through CopyPoint. Each is needed: without them the zero constant and the point move to other xmm registers,
// or the capsule's start point is not kept in registers across the branch.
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
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T Shape;
  NiPoint3 Sweep;
};

class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
// Q14: the point's position is read member by member through arShape (not through a CalculateSupport(Point)
// helper), as in the matched <SweptShape<Point>,HalfSpace> sibling; it keeps arShape1 in rdi and result in sil.
inline NiPoint3 CalculateSupport(const SweptShape<Point> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 r(arShape.Shape.Position.x, arShape.Shape.Position.y, arShape.Shape.Position.z);
  if (Dot(arShape.Sweep, arDirection) > 0.0f)
    r += arShape.Sweep;
  return r;
}
template <class First, class Second>
NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : CopyPoint(arCapsule.Segment.Start)) + kDir * arCapsule.fRadius;
}

template <class First>
__forceinline NiPoint3 SupportInlined(const First &a, const Capsule &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupportInlined(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1409040f0
float CalculateDistance(const SweptShape<Point> &arShape1, const Capsule &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, DAT_1438487a0));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    const Capsule &rShape2 = arShape2;
    simplex.push_back(SupportInlined(arShape1, rShape2, -point));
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
}   // namespace f4m_1409040f0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140904620
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140904620 {
// CombatMathUtilities::CalculateDistance<SweptShape<Point>,Cone>: GJK distance between a swept point and a cone.
// Builds on earlier contributors' work on this family: the CalculateDistance<Box,AABB> recipe (__declspec(noalias)
// on the UpdateClosestPoint declaration, support bodies in the same file), the matched CalculateSupport(Cone) body
// (direction copied member-wise in y,x,z statement order, Q14: statement order) and this function's own exact-size
// near miss of 2026-12-04, which differed only in which callee-saved register held arShape1.
// Q14 here: CalculateSupport(SweptShape<Point>) reads the point's position through arShape directly (see below).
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
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Cone : public ShapeT<Cone> {
public:
  LineSegment Segment;
  float fRadius1;
  float fRadius2;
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
// @f4-second-body 0x1408cb980
// src: PC_PDB_2019 0x1408cb980
NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCone.Segment.Direction;
  NiPoint3 kDir;
  kDir.y = arDirection.y;
  kDir.x = arDirection.x;
  kDir.z = arDirection.z;
  NiPoint3 kNormal = Cross(Cross(kAxis, kDir), kAxis);
  Unitize(kNormal);
  NiPoint3 kPoint1 = arCone.Segment.Start + kNormal * arCone.fRadius1;
  NiPoint3 kPoint2 = (arCone.Segment.Start + arCone.Segment.Direction) + kNormal * arCone.fRadius2;
  const NiPoint3 &kResult = Dot(arDirection, kPoint2 - kPoint1) < 0.0f ? kPoint1 : kPoint2;
  return kResult;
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
// src: PC_PDB_2019 0x140904620
float CalculateDistance(const SweptShape<Point> &arShape1, const Cone &arShape2) {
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
}   // namespace f4m_140904620
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140904a80
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140904a80 {
// CombatMathUtilities::CalculateDistance<SweptShape<Point>,HalfSpace>: GJK distance between a swept point and a half space.
// Builds on another contributor's exact-size near miss of 2026-12-04 (only the callee-saved register of arShape1 and
// of the loop counter were swapped) and on the matched <SweptShape<Point>,Box> sibling. Built with /fp:fast.
// Used here: __declspec(noalias) on the CalculateSupport(HalfSpace) and UpdateClosestPoint declarations (as in the
// matched CalculateDistance<Box,AABB>), and Q14: CalculateSupport(SweptShape<Point>) reads the point's position
// through arShape directly (see below).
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
class HalfSpace : public ShapeT<HalfSpace> {
public:
  NiPoint3 Normal;
  float Distance;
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
// src: PC_PDB_2019 0x140904a80
float CalculateDistance(const SweptShape<Point> &arShape1, const HalfSpace &arShape2) {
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
}   // namespace f4m_140904a80
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
