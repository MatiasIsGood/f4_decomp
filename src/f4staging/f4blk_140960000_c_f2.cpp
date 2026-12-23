// src/f4staging/f4blk_140960000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x14096cd40
namespace f4m_14096cd40 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class AABB {
public:
  unsigned shapeType;
  NiPoint3 minimum, maximum;
  NiPoint3 Support(const NiPoint3 &dir) const {
    return NiPoint3(dir.x > 0 ? maximum.x : minimum.x,
                    dir.y > 0 ? maximum.y : minimum.y,
                    dir.z > 0 ? maximum.z : minimum.z);
  }
};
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
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

template <class A, class B>
NiPoint3 CalculateSupport(const A &, const B &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14096cd40
bool CheckIntersection<AABB, Capsule>(const AABB &arShape1,
                                      const Capsule &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, DAT_1438487a0));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 boxPoint = arShape1.Support(dir);
    simplex.Push(boxPoint - Support(arShape2, -dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (FUN_1408cc180(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_14096cd40
