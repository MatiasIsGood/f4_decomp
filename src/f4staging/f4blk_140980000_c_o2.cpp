// src/f4staging/f4blk_140980000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14098c4e0
namespace f4m_14098c4e0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class AABB {
    ShapeData shape;
    NiPoint3 minimum, maximum;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_14090ee50(const Capsule&, const SweptShape<AABB>&);

template<>
// src: PC_PDB_2019 0x14098c4e0
float CalculateDistanceDispatcher2<Sphere, SweptShape<SweptShape<AABB> > >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<SweptShape<AABB> >& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return FUN_14090ee50(capsule, arShape2.baseShape);
}
}
}   // namespace f4m_14098c4e0

// @f4 0x14098c5c0
namespace f4m_14098c5c0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Box {
    ShapeData shape;
    __declspec(align(16)) float Orientation[3][4];
    NiPoint3 Center, HalfExtents;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_14090f1c0(const Capsule&, const SweptShape<Box>&);

template<>
// src: PC_PDB_2019 0x14098c5c0
float CalculateDistanceDispatcher2<Sphere, SweptShape<SweptShape<Box> > >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<SweptShape<Box> >& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return FUN_14090f1c0(capsule, arShape2.baseShape);
}
}
}   // namespace f4m_14098c5c0

// @f4 0x14098c6a0
namespace f4m_14098c6a0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};

template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_1408c5a80(const SweptShape<Capsule>&, const Capsule&);

template<>
// src: PC_PDB_2019 0x14098c6a0
float CalculateDistanceDispatcher2<Sphere, SweptShape<SweptShape<Capsule> > >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<SweptShape<Capsule> >& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return FUN_1408c5a80(arShape2.baseShape, capsule);
}
}
}   // namespace f4m_14098c6a0

// @f4 0x14098c780
namespace f4m_14098c780 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Cone { unsigned char shapeData[40]; };
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_14090f530(const Capsule&, const SweptShape<Cone>&);

template<>
// src: PC_PDB_2019 0x14098c780
float CalculateDistanceDispatcher2<Sphere, SweptShape<SweptShape<Cone> > >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<SweptShape<Cone> >& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return FUN_14090f530(capsule, arShape2.baseShape);
}
}
}   // namespace f4m_14098c780

// @f4 0x14098c860
namespace f4m_14098c860 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
struct Plane { NiPoint3 normal; float constant; };
class HalfSpace {
    ShapeData shape;
    Plane m_Plane;
    NiPoint3 Point;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_14090f8a0(const Capsule&, const SweptShape<HalfSpace>&);

template<>
// src: PC_PDB_2019 0x14098c860
float CalculateDistanceDispatcher2<Sphere, SweptShape<SweptShape<HalfSpace> > >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<SweptShape<HalfSpace> >& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return FUN_14090f8a0(capsule, arShape2.baseShape);
}
}
}   // namespace f4m_14098c860

// @f4 0x14098c940
namespace f4m_14098c940 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Point { ShapeData shape; NiPoint3 position; };
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_14090fc10(const Capsule&, const SweptShape<Point>&);

template<>
// src: PC_PDB_2019 0x14098c940
float CalculateDistanceDispatcher2<Sphere, SweptShape<SweptShape<Point> > >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<SweptShape<Point> >& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return FUN_14090fc10(capsule, arShape2.baseShape);
}
}
}   // namespace f4m_14098c940

// @f4 0x14098ca20
namespace f4m_14098ca20 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};

template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_140990060(const Capsule&, const SweptShape<Sphere>&);

template<>
// src: PC_PDB_2019 0x14098ca20
float CalculateDistanceDispatcher2<Sphere, SweptShape<SweptShape<Sphere> > >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<SweptShape<Sphere> >& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return FUN_140990060(capsule, arShape2.baseShape);
}
}
}   // namespace f4m_14098ca20

// @f4 0x14098cb00
namespace f4m_14098cb00 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class AABB {
    ShapeData shape;
    NiPoint3 minimum, maximum;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_140910140(const Capsule&, const AABB&);

template<>
// src: PC_PDB_2019 0x14098cb00
float CalculateDistanceDispatcher2<Sphere, SweptShape<AABB> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<AABB>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return FUN_140910140(capsule, arShape2.baseShape);
}
}
}   // namespace f4m_14098cb00

// @f4 0x14098cbe0
namespace f4m_14098cbe0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Box {
    ShapeData shape;
    __declspec(align(16)) float Orientation[3][4];
    NiPoint3 Center, HalfExtents;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_140910670(const Capsule&, const Box&);

template<>
// src: PC_PDB_2019 0x14098cbe0
float CalculateDistanceDispatcher2<Sphere, SweptShape<Box> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Box>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return FUN_140910670(capsule, arShape2.baseShape);
}
}
}   // namespace f4m_14098cbe0

// @f4 0x14098cdc0
namespace f4m_14098cdc0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Cone { unsigned char shapeData[40]; };
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_140910b70(const Capsule&, const Cone&);

template<>
// src: PC_PDB_2019 0x14098cdc0
float CalculateDistanceDispatcher2<Sphere, SweptShape<Cone> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Cone>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return FUN_140910b70(capsule, arShape2.baseShape);
}
}
}   // namespace f4m_14098cdc0

// @f4 0x14098cea0
namespace f4m_14098cea0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
struct Plane { NiPoint3 normal; float constant; };
class HalfSpace {
    ShapeData shape;
    Plane m_Plane;
    NiPoint3 Point;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_140911070(const Capsule&, const HalfSpace&);

template<>
// src: PC_PDB_2019 0x14098cea0
float CalculateDistanceDispatcher2<Sphere, SweptShape<HalfSpace> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<HalfSpace>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    return FUN_140911070(capsule, arShape2.baseShape);
}
}
}   // namespace f4m_14098cea0
