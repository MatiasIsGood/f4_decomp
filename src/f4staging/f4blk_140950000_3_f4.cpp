// src/f4staging/f4blk_140950000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1409532b0
namespace f4m_1409532b0 {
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
  NiPoint3 operator-() const {
    return NiPoint3(-x, -y, -z);
  }

};

namespace CombatMathUtilities {
class Point {
public:
    unsigned int shapeType;
    NiPoint3 Position;
    NiPoint3 Support(const NiPoint3&) const { return Position; }
};
template<class Shape> class SweptShape {
public:
    unsigned int shapeType;
    Shape mShape;
    NiPoint3 Translation;
    NiPoint3 Support(const NiPoint3& dir) const {
        NiPoint3 v = mShape.Support(dir);
        if (Translation.dot(dir) > 0.0f) v = v + Translation;
        return v;
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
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
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool FUN_1408cc180(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 DAT_1438487a0;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x1409532b0
bool CheckIntersection<SweptShape<SweptShape<Point> >, Point>(const SweptShape<SweptShape<Point> > &arShape1, const Point &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = arShape1.Support(DAT_1438487a0);
  NiPoint3 support2 = arShape2.Support(-DAT_1438487a0);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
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
}
}   // namespace f4m_1409532b0
