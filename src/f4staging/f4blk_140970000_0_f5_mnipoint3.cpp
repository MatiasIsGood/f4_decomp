// src/f4staging/f4blk_140970000_0_f5_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x140970da0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140970da0 {
// CombatMathUtilities::CheckIntersection<Capsule,Capsule>: GJK intersection test of two capsules.
// Builds on an earlier contributor's exact-size CheckIntersection<Capsule,Sphere> attempt of 2026-11-27 (small-array
// stand-in and loop shape) and the matched CalculateDistance<Cone,Capsule> (out-of-line first supports, inlined loop
// supports). Uses __forceinline twins (Q14) and throw() on the extern callees. The loop test is written
// `if (!(Dot(back, dir) >= 0)) result = 0; else if (UpdateSimplex(..)) result = 1;`: that polarity keeps the small
// array's flag word in a register (bt/btr) as the game does.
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
class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
    NiPoint3 End2() const { return NiPoint3(direction.x + start.x, direction.y + start.y, direction.z + start.z); }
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
// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection);

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (the first support calls stay calls); two
// __forceinline twins stand for the two inlined sites (the game builds the end point differently at each).
static __forceinline NiPoint3 SupportInlined(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit = CopyPoint(d);
  Unitize(unit);
  return (Dot(unit, c.segment.direction) > 0.0f ? c.segment.End()
                                               : CopyPoint(c.segment.Start())) +
         unit * c.radius;
}

// Q14: second loop-site twin (end point as a three-float constructor, start copied member-wise).
static __forceinline NiPoint3 SupportInlined2(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit = CopyPoint(d);
  Unitize(unit);
  return (Dot(unit, c.segment.direction) > 0.0f ? c.segment.End2() : NiPoint3(c.segment.start.x, c.segment.start.y, c.segment.start.z)) + unit * c.radius;
}

inline NiPoint3 Support(const Capsule &a, const Capsule &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140970da0
bool CheckIntersection<Capsule, Capsule>(const Capsule &arShape1,
                                     const Capsule &arShape2) {
  Simplex simplex;
  simplex.Push(Support(arShape1, arShape2, DAT_1438487a0));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = SupportInlined(arShape1, dir);
    NiPoint3 opposite = SupportInlined2(arShape2, -dir);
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
}   // namespace f4m_140970da0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
