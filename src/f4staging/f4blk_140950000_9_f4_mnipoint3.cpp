// src/f4staging/f4blk_140950000_9_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <new>

// @f4 0x140959850
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140959850 {
// CombatMathUtilities::CheckIntersection<SweptShape<AABB>,Cone>: GJK intersection test.
// Builds on the SweptShape<AABB>,Box near miss (byte-identical apart from the call) and earlier contributors' recipes.
// CalculateSupport<AABB>(SweptShape) is called out of line at the first push and inlined in the loop: the loop site uses
// a __forceinline twin (Q14). CalculateSupport(Cone) declared noalias; UpdateSimplex not (the game reloads the direction).
// Loop twin: the box part through the plain CalculateSupport(AABB) call (fixes the y/z support registers), and the Dot
// with named Translation locals for x and z (used in the Dot and the add) and a named y product term.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  float fY = a.y * b.y;
  return a.x * b.x + fY + a.z * b.z;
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
__declspec(noalias) NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc180
bool UpdateSimplex(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arDirection);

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
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  const float tx = arShape.Translation.x;
  float fy = arDirection.y * arShape.Translation.y;
  const float tz = arShape.Translation.z;
  if (arDirection.x * tx + fy + arDirection.z * tz > 0.0f) {
    kSupport.x += tx;
    kSupport.y += arShape.Translation.y;
    kSupport.z += tz;
  }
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
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
bool CheckIntersection(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140959850
bool CheckIntersection(const SweptShape<AABB> &arShape1, const Cone &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, DAT_1438487a0));
  NiPoint3 direction = -simplex.back();
  char result = -1;
  unsigned iteration = 0;
  do {
    if (iteration >= 20)
      break;
    simplex.push_back(SupportLoop(arShape1, arShape2, direction));
    if (!(Dot(simplex.back(), direction) >= 0.0f))
      result = 0;
    else if (UpdateSimplex(simplex, direction))
      result = 1;
    ++iteration;
  } while (result == -1);
  return result == 1;
}

} // namespace CombatMathUtilities
}   // namespace f4m_140959850
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140959ca0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140959ca0 {
// CombatMathUtilities::CheckIntersection<SweptShape<AABB>,HalfSpace>: GJK intersection test.
// Builds on the SweptShape<AABB>,Box near miss (byte-identical apart from the call) and earlier contributors' recipes.
// CalculateSupport<AABB>(SweptShape) is called out of line at the first push and inlined in the loop: the loop site uses
// a __forceinline twin (Q14). CalculateSupport(HalfSpace) declared noalias; UpdateSimplex not (the game reloads the direction).
// Loop twin: the box part through the plain CalculateSupport(AABB) call (fixes the y/z support registers), and the Dot
// with named Translation locals for x and z (used in the Dot and the add) and a named y product term.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  float fY = a.y * b.y;
  return a.x * b.x + fY + a.z * b.z;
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
__declspec(noalias) NiPoint3 CalculateSupport(const HalfSpace &arHalfSpace, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc180
bool UpdateSimplex(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arDirection);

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
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  const float tx = arShape.Translation.x;
  float fy = arDirection.y * arShape.Translation.y;
  const float tz = arShape.Translation.z;
  if (arDirection.x * tx + fy + arDirection.z * tz > 0.0f) {
    kSupport.x += tx;
    kSupport.y += arShape.Translation.y;
    kSupport.z += tz;
  }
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
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
bool CheckIntersection(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140959ca0
bool CheckIntersection(const SweptShape<AABB> &arShape1, const HalfSpace &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, DAT_1438487a0));
  NiPoint3 direction = -simplex.back();
  char result = -1;
  unsigned iteration = 0;
  do {
    if (iteration >= 20)
      break;
    simplex.push_back(SupportLoop(arShape1, arShape2, direction));
    if (!(Dot(simplex.back(), direction) >= 0.0f))
      result = 0;
    else if (UpdateSimplex(simplex, direction))
      result = 1;
    ++iteration;
  } while (result == -1);
  return result == 1;
}

} // namespace CombatMathUtilities
}   // namespace f4m_140959ca0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
