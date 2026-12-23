// src/f4staging/f4blk_140970000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <math.h>

// @f4 0x140977340
namespace f4m_140977340 {
class NiPoint3 {
public:
  float x, y, z;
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
  NiPoint3 operator-(const NiPoint3& right) const {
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
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
class AABB : public Shape {
public:
    NiPoint3 Min, Max;
    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(dir.x > 0.0f ? Max.x : Min.x,
                        dir.y > 0.0f ? Max.y : Min.y,
                        dir.z > 0.0f ? Max.z : Min.z);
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
// src: PC_PDB_2019 0x140977340
bool CheckIntersection<Cone, AABB>(const Cone &arShape1, const AABB &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = CalculateSupport(arShape1, DAT_1438487a0);
  NiPoint3 support2 = arShape2.Support(-DAT_1438487a0);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = CalculateSupport(arShape1, dir);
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
}   // namespace f4m_140977340

// @f4 0x1409776c0
namespace f4m_1409776c0 {
class NiPoint3 {
public:
  union { struct { float x, y, z; }; float component[3]; };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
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
    return x * rhs.x + y * rhs.y + z * rhs.z;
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
  NiPoint3 operator-(const NiPoint3& right) const {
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
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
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
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}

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
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x1409776c0
bool CheckIntersection<Cone, Box>(const Cone &arShape1, const Box &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, DAT_1438487a0));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (FUN_1408cc180(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_1409776c0

// @f4 0x140977ef0
namespace f4m_140977ef0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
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
    return x * rhs.x + y * rhs.y + z * rhs.z;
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
  NiPoint3 operator-(const NiPoint3& right) const {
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
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float DAT_142d0fa00;
extern const NiPoint3 DAT_1438487c0;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (DAT_142d0fa00 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(DAT_1438487c0);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= DAT_142d0fa00 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= DAT_142d0fa00 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}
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
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140977ef0
bool CheckIntersection<Cone, HalfSpace>(const Cone &arShape1, const HalfSpace &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, DAT_1438487a0));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (FUN_1408cc180(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace f4m_140977ef0
