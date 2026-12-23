// src/f4staging/f4blk_140990000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14099e140
namespace f4m_14099e140 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

extern uint8_t DAT_145a5cfb8;

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t pad0;
    uint8_t type;
    uint8_t pad3;

    explicit Shape(uint8_t aType) : pad0(0), type(aType), pad3(0) {}
};

template <typename T>
class ShapeT : public Shape {
public:
    explicit ShapeT(uint8_t aType) : Shape(aType) {}
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

template <typename T>
class SweptShape : public ShapeT<SweptShape<T>> {
public:
    T mShape;
    NiPoint3 Translation;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class LineSegment {
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
    LineSegment(const NiPoint3& start, const NiPoint3& end) : Start(start), Vector(end - start) {
        fSquaredLength = Vector.y * Vector.y + Vector.x * Vector.x + Vector.z * Vector.z;
    }
};
class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;
    Capsule(const Sphere& sphere, const NiPoint3& translation)
        : ShapeT<Capsule>(DAT_145a5cfb8), Segment(sphere.Center, sphere.Center + translation), fRadius(sphere.fRadius) {}
};

template <typename T1, typename T2>
bool CheckIntersection(const T1& arShape1, const T2& arShape2);

template <typename T1, typename T2>
struct CheckIntersectionDispatcher2 {
    static bool CheckIntersection(const T1& arShape1, const T2& arShape2);
};

// src: PC_PDB_2019 0x14099e140
template <>
bool CheckIntersectionDispatcher2<SweptShape<SweptShape<AABB>>, Sphere>::CheckIntersection(
    const SweptShape<SweptShape<AABB>>& arShape1,
    const Sphere& arShape2) {
    const NiPoint3 negTrans(-arShape1.Translation.x, -arShape1.Translation.y, -arShape1.Translation.z);
    Capsule capsule(arShape2, negTrans);
    return CombatMathUtilities::CheckIntersection<SweptShape<AABB>, Capsule>(arShape1.mShape, capsule);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_14099e140

// @f4 0x14099e360
namespace f4m_14099e360 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char DAT_145a5cfb8;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(DAT_145a5cfb8), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<SweptShape<Box>, Capsule>(const SweptShape<Box> &arShape1, const Capsule &arShape2);

template <>
// src: PC_PDB_2019 0x14099e360
bool CheckIntersectionDispatcher2<SweptShape<SweptShape<Box> >, Sphere>::CheckIntersection(
    const SweptShape<SweptShape<Box> > &arShape1, const Sphere &arShape2) {
  return CombatMathUtilities::CheckIntersection(arShape1.mShape, Capsule(arShape2, -arShape1.Translation));
}
} // namespace CombatMathUtilities
}   // namespace f4m_14099e360

// @f4 0x14099e820
namespace f4m_14099e820 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char DAT_145a5cfb8;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(DAT_145a5cfb8), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<SweptShape<Cone>, Capsule>(const SweptShape<Cone> &arShape1, const Capsule &arShape2);

template <>
// src: PC_PDB_2019 0x14099e820
bool CheckIntersectionDispatcher2<SweptShape<SweptShape<Cone> >, Sphere>::CheckIntersection(
    const SweptShape<SweptShape<Cone> > &arShape1, const Sphere &arShape2) {
  return CombatMathUtilities::CheckIntersection(arShape1.mShape, Capsule(arShape2, -arShape1.Translation));
}
} // namespace CombatMathUtilities
}   // namespace f4m_14099e820

// @f4 0x14099ea40
namespace f4m_14099ea40 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char DAT_145a5cfb8;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(DAT_145a5cfb8), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<SweptShape<HalfSpace>, Capsule>(const SweptShape<HalfSpace> &arShape1, const Capsule &arShape2);

template <>
// src: PC_PDB_2019 0x14099ea40
bool CheckIntersectionDispatcher2<SweptShape<SweptShape<HalfSpace> >, Sphere>::CheckIntersection(
    const SweptShape<SweptShape<HalfSpace> > &arShape1, const Sphere &arShape2) {
  return CombatMathUtilities::CheckIntersection(arShape1.mShape, Capsule(arShape2, -arShape1.Translation));
}
} // namespace CombatMathUtilities
}   // namespace f4m_14099ea40

// @f4 0x14099ec60
namespace f4m_14099ec60 {
// addr: 0x14099ec60
// src: public PC_PDB_2019 0x14099ec60 CombatMathUtilities::CheckIntersectionDispatcher2<SweptShape<SweptShape<Point> >,Sphere>::CheckIntersection

extern const unsigned char DAT_145a5cfb8;

class NiPoint3_14099ec60
{
public:
    float x, y, z;
    NiPoint3_14099ec60() {}
    NiPoint3_14099ec60(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3_14099ec60(const NiPoint3_14099ec60& a) : x(a.x), y(a.y), z(a.z) {}
    NiPoint3_14099ec60 operator+(const NiPoint3_14099ec60& a) const { return NiPoint3_14099ec60(x + a.x, y + a.y, z + a.z); }
    NiPoint3_14099ec60 operator-(const NiPoint3_14099ec60& a) const { return NiPoint3_14099ec60(x - a.x, y - a.y, z - a.z); }
    NiPoint3_14099ec60 operator-() const { return NiPoint3_14099ec60(-x, -y, -z); }
    float Dot(const NiPoint3_14099ec60& a) const { return x * a.x + y * a.y + z * a.z; }
};

// common shape header: flags, shape type, padding
class Shape_14099ec60
{
public:
    uint16_t usFlags;
    uint8_t ucType;
    uint8_t ucPad;
    Shape_14099ec60(uint8_t aType) : usFlags(0), ucType(aType), ucPad(0) {}
};

class LineSegment_14099ec60
{
public:
    NiPoint3_14099ec60 Start;
    NiPoint3_14099ec60 Direction;
    float fLengthSquared;
    LineSegment_14099ec60(const NiPoint3_14099ec60& aStart, const NiPoint3_14099ec60& aEnd)
        : Start(aStart), Direction(aEnd - aStart)
    {
        fLengthSquared = Direction.Dot(Direction);
    }
};

class Sphere_14099ec60
{
public:
    uint32_t uiHeader;
    NiPoint3_14099ec60 Center;
    float fRadius;
};

class SweptPoint_14099ec60
{
public:
    uint32_t uiHeader;
    NiPoint3_14099ec60 mShape;
    uint32_t uiPad;
    NiPoint3_14099ec60 Translation;
};

class SweptSweptPoint_14099ec60
{
public:
    uint32_t uiHeader;
    SweptPoint_14099ec60 mShape;
    NiPoint3_14099ec60 Translation;
};

class Capsule_14099ec60 : public Shape_14099ec60
{
public:
    LineSegment_14099ec60 Segment;
    float fRadius;
    Capsule_14099ec60(const NiPoint3_14099ec60& aStart, const NiPoint3_14099ec60& aTranslation, float aRadius)
        : Shape_14099ec60(DAT_145a5cfb8), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

// CombatMathUtilities::CheckIntersection(SweptShape<Point> const&, Capsule const&)
extern bool FUN_140969470(const SweptPoint_14099ec60& arShape1, const Capsule_14099ec60& arShape2);

class CheckIntersectionDispatcher2_14099ec60
{
public:
    static bool FUN_14099ec60(const SweptSweptPoint_14099ec60& arShape1, const Sphere_14099ec60& arShape2);
};

bool CheckIntersectionDispatcher2_14099ec60::FUN_14099ec60(const SweptSweptPoint_14099ec60& arShape1, const Sphere_14099ec60& arShape2)
{
    // the outer sweep is folded into the sphere, which becomes a capsule along the reversed translation
    return FUN_140969470(arShape1.mShape, Capsule_14099ec60(arShape2.Center, -arShape1.Translation, arShape2.fRadius));
}
}   // namespace f4m_14099ec60
