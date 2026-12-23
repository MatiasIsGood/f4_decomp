// src/f4staging/f4blk_140950000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x140950090
namespace f4m_140950090 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3 &pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }

  float dot(const NiPoint3 &rhs) const {
    float v = y * rhs.y;
    v += x * rhs.x;
    v += z * rhs.z;
    return v;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class HalfSpace;
extern NiPoint3 CalculateSupport(const HalfSpace &, const NiPoint3 &);
class HalfSpace : public Shape {
public:
  struct {
    NiPoint3 Normal;
    float fPosition;
  } m_Plane;
  NiPoint3 Point;
  NiPoint3 Support(const NiPoint3 &dir) const {
    return CalculateSupport(*this, dir);
  }
};
extern const NiPoint3 DAT_1438487c0;
extern const float DAT_142d0fa00;

inline NiPoint3 CalculateSupport(const HalfSpace &space, const NiPoint3 &dir) {
  const NiPoint3 &n = space.m_Plane.Normal;
  if (dir.dot(n) < 0.f) {
    NiPoint3 delta = dir * (DAT_142d0fa00 / sqrtf(dir.dot(dir)));
    return space.Point + delta;
  }
  NiPoint3 right = n.UnitCross(DAT_1438487c0);
  NiPoint3 forward = n.cross(right);
  forward.normalize();
  float r = dir.dot(right), f = dir.dot(forward);
  right *= (r > 0.f ? 1.f : r < 0.f ? -1.f : 0.f) * DAT_142d0fa00;
  forward *= (f > 0.f ? 1.f : f < 0.f ? -1.f : 0.f) * DAT_142d0fa00;
  return space.Point + right + forward;
}
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);
    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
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
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool FUN_1408cc180(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 DAT_1438487a0;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

extern NiPoint3 FUN_140928470(const SweptShape<SweptShape<HalfSpace>> &,
                              const Point &, const NiPoint3 &);
template <>
// src: PC_PDB_2019 0x140950090
bool CheckIntersection<SweptShape<SweptShape<HalfSpace>>, Point>(
    const SweptShape<SweptShape<HalfSpace>> &arShape1, const Point &arShape2) {
  Simplex simplex;
  simplex.Push(FUN_140928470(arShape1, arShape2, DAT_1438487a0));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (FUN_1408cc180(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140950090
