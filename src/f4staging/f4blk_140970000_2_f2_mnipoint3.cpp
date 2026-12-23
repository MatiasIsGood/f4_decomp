// src/f4staging/f4blk_140970000_2_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x140972f50
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140972f50 {
// CombatMathUtilities::CheckIntersection<Capsule,SweptShape<Point>>: GJK intersection test (capsule vs swept point).
// Port of the CheckIntersection<Capsule,Sphere> near miss (itself from an earlier contributor's exact-size attempt of
// 2026-11-27) with the swept support recipe of the CombatMath family. Q14: __forceinline loop twin; throw() on externs.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 CopyPoint(const NiPoint3 &a) { return NiPoint3(a.x, a.y, a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline NiPoint3 operator*(const NiPoint3 &a, float scale) {
  NiPoint3 p(a.x, a.y, a.z);
  p.x *= scale;
  p.y *= scale;
  p.z *= scale;
  return p;
}
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  NiPoint3 result(a.x, a.y, a.z);
  result.x -= b.x;
  result.y -= b.y;
  result.z -= b.z;
  return result;
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
// Capsule-support unitize: x is divided by the length, y and z use the reciprocal (under /fp:fast the game
// copies the reciprocal for the x product).
inline void UnitizeC(NiPoint3 &a) {
  float length = sqrtf(Dot(a, a));
  if (length > 0.000001f) {
    const float inverse = 1.0f / length;
    a.x /= length;
    a.y *= inverse;
    a.z *= inverse;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline void Unitize(NiPoint3 &a) {
  float length = sqrtf(Dot(a, a));
  if (length > 0.000001f) {
    const float inverse = 1.0f / length;
    a.x *= inverse;
    a.y *= inverse;
    a.z *= inverse;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.Position; }
template <class T> inline NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  const NiPoint3 &kT = arShape.Translation;
  if (Dot(arDirection, kT) > 0.0f)
    kSupport += kT;
  return kSupport;
}

class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern void FUN_141b11be0(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

extern unsigned FUN_141b10d80(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { FUN_141b10d00(this); }
  ~Simplex() {
    if (GetData()) {
      FUN_141b11be0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = FUN_141b10d80(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool FUN_1408cc180(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 DAT_1438487a0;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit = CopyPoint(d);
  UnitizeC(unit);
  const NiPoint3 &kAxis = c.segment.direction;
  return (Dot(unit, kAxis) > 0.0f ? c.segment.start + c.segment.direction : NiPoint3(c.segment.start.x, c.segment.start.y, c.segment.start.z)) + unit * c.radius;
}

extern NiPoint3 FUN_14093c240(const Capsule &, const SweptShape<Point> &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140972f50
bool CheckIntersection<Capsule, SweptShape<Point> >(const Capsule &arShape1,
                                     const SweptShape<Point> &arShape2) {
  Simplex simplex;
  simplex.Push(FUN_14093c240(arShape1, arShape2, DAT_1438487a0));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(Dot(simplex.Back(), dir) >= 0.0f))
      result = 0;
    else if (FUN_1408cc180(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140972f50
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
