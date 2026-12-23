// src/f4staging/f4blk_140960000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <math.h>

// @f4 0x1409690b0
namespace f4m_1409690b0 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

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
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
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
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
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
inline NiPoint3 CalculateSupport(const SweptShape<Point> &shape,
                                 const NiPoint3 &dir) {
  return shape.Support(dir);
}
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box &box, const NiPoint3 &direction) {
  NiPoint3 result = box.Center;
  for (int i = 0; i < 3; ++i) {
    const float *row = box.Orientation.m_pEntry[i];
    const NiPoint3 axis(row[0], row[1], row[2]);
    float projection = direction.dot(axis);
    float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
    result += axis * box.HalfExtents.component[i] * sign;
  }
  return result;
}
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
  unsigned AddSlot() {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        sizeof(NiPoint3));
    functor.vtable = DAT_142c496c8;
    return index;
  }
  void Push(const NiPoint3 &p) {
    unsigned index = AddSlot();
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool FUN_1408cc180(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 DAT_1438487a0;

namespace CombatMathUtilities {
template <class A, class B>
NiPoint3 CalculateSupport(const A &first, const B &second,
                          const NiPoint3 &dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x1409690b0
bool CheckIntersection<SweptShape<Point>, Box>(
    const SweptShape<Point> &arShape1, const Box &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, DAT_1438487a0));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (FUN_1408cc180(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_1409690b0

// @f4 0x140969930
namespace f4m_140969930 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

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
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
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
  NiPoint3 operator+(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x += right.x;
    result.y += right.y;
    result.z += right.z;
    return result;
  }
  NiPoint3 Cross(const NiPoint3 &pt) const {
    return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
  }
  void Unitize() {
    float fLength = sqrtf(x * x + y * y + z * z);
    if (fLength > 1e-06f) {
      float fRecip = 1.0f / fLength;
      x *= fRecip;
      y *= fRecip;
      z *= fRecip;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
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
inline NiPoint3 CalculateSupport(const SweptShape<Point> &shape,
                                 const NiPoint3 &dir) {
  return shape.Support(dir);
}
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection) {
  const NiPoint3 &axis = arCone.Segment.Direction;
  NiPoint3 side = axis.Cross(arDirection).Cross(axis);
  side.Unitize();
  NiPoint3 bottom = arCone.Segment.Start + side * arCone.fRadius1;
  NiPoint3 top = arCone.Segment.Start + axis + side * arCone.fRadius2;
  return (top - bottom).dot(arDirection) >= 0.0f ? top : bottom;
}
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
  unsigned AddSlot() {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        sizeof(NiPoint3));
    functor.vtable = DAT_142c496c8;
    return index;
  }
  void Push(const NiPoint3 &p) {
    unsigned index = AddSlot();
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool FUN_1408cc180(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 DAT_1438487a0;

namespace CombatMathUtilities {
template <class A, class B>
NiPoint3 CalculateSupport(const A &first, const B &second,
                          const NiPoint3 &dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140969930
bool CheckIntersection<SweptShape<Point>, Cone>(
    const SweptShape<Point> &arShape1, const Cone &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, DAT_1438487a0));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (FUN_1408cc180(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140969930

// @f4 0x140969cf0
namespace f4m_140969cf0 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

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
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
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
  NiPoint3 operator+(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x += right.x;
    result.y += right.y;
    result.z += right.z;
    return result;
  }
  NiPoint3 Cross(const NiPoint3 &pt) const {
    return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
  }
  NiPoint3 UnitCross(const NiPoint3 &pt) const {
    NiPoint3 cross = Cross(pt);
    cross.Unitize();
    return cross;
  }
  void Unitize() {
    float fLength = sqrtf(x * x + y * y + z * z);
    if (fLength > 1e-06f) {
      float fRecip = 1.0f / fLength;
      x *= fRecip;
      y *= fRecip;
      z *= fRecip;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};
extern NiPoint3 DAT_145c08da0;
extern NiPoint3 DAT_1438487c0;
extern float DAT_142d0fa00;
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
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
inline NiPoint3 CalculateSupport(const SweptShape<Point> &shape,
                                 const NiPoint3 &dir) {
  return shape.Support(dir);
}
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
inline float Sign(float afValue) {
  return afValue > 0.0f ? 1.0f : afValue < 0.0f ? -1.0f : 0.0f;
}
inline NiPoint3 CalculateSupport(const HalfSpace &arHalfSpace, const NiPoint3 &arDirection) {
  NiPoint3 result = DAT_145c08da0;
  const NiPoint3 &normal = arHalfSpace.m_PlaneNormal;
  if (!(arDirection.dot(normal) >= 0.0f)) {
    result = arHalfSpace.Point + arDirection * (DAT_142d0fa00 / sqrtf(arDirection.dot(arDirection)));
  } else {
    NiPoint3 tangent = normal.UnitCross(DAT_1438487c0);
    NiPoint3 bitangent = normal.Cross(tangent);
    bitangent.Unitize();
    result = arHalfSpace.Point + tangent * (Sign(arDirection.dot(tangent)) * DAT_142d0fa00) +
             bitangent * (Sign(arDirection.dot(bitangent)) * DAT_142d0fa00);
  }
  return result;
}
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
  unsigned AddSlot() {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        sizeof(NiPoint3));
    functor.vtable = DAT_142c496c8;
    return index;
  }
  void Push(const NiPoint3 &p) {
    unsigned index = AddSlot();
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool FUN_1408cc180(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 DAT_1438487a0;

namespace CombatMathUtilities {
template <class A, class B>
NiPoint3 CalculateSupport(const A &first, const B &second,
                          const NiPoint3 &dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140969cf0
bool CheckIntersection<SweptShape<Point>, HalfSpace>(
    const SweptShape<Point> &arShape1, const HalfSpace &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, DAT_1438487a0));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (FUN_1408cc180(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140969cf0
