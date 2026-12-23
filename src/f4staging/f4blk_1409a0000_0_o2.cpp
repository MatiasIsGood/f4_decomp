// src/f4staging/f4blk_1409a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1409a00b0
namespace f4m_1409a00b0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409a00b0(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return FUN_1408c6df0(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409a00b0

// @f4 0x1409a0220
namespace f4m_1409a0220 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409a0220(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6f50(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace f4m_1409a0220

// @f4 0x1409a0250
namespace f4m_1409a0250 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float FUN_1408c5f50(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409a0250(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return FUN_1408c5f50(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}
}   // namespace f4m_1409a0250

// @f4 0x1409a03b0
namespace f4m_1409a03b0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-overlap template). True when the point lies inside the capsule
// (squared distance to the segment at most the radius squared).
bool FUN_1409a03b0(CapsuleShape* capsule, PointShape* other)
{
    float radius = capsule->radius;
    return FUN_1408c5e00(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1409a03b0

// @f4 0x1409a03e0
namespace f4m_1409a03e0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the capsule and the sphere overlap.
bool FUN_1409a03e0(CapsuleShape* capsule, SphereShape* sphere)
{
    float radius = capsule->radius + sphere->radius;
    return FUN_1408c5e00(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409a03e0

// @f4 0x1409a0560
namespace f4m_1409a0560 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409a0560(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6a40(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace f4m_1409a0560

// @f4 0x1409a0870
namespace f4m_1409a0870 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the point lies inside the capsule.
bool FUN_1409a0870(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return FUN_1408c5e00(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1409a0870

// @f4 0x1409a0990
namespace f4m_1409a0990 {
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
bool CheckIntersection<Capsule, SweptShape<AABB> >(const Capsule &arShape1, const SweptShape<AABB> &arShape2);

template <>
// src: PC_PDB_2019 0x1409a0990
bool CheckIntersectionDispatcher2<Sphere, SweptShape<SweptShape<AABB> > >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<SweptShape<AABB> > &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace f4m_1409a0990

// @f4 0x1409a0a70
namespace f4m_1409a0a70 {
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
bool CheckIntersection<Capsule, SweptShape<Box> >(const Capsule &arShape1, const SweptShape<Box> &arShape2);

template <>
// src: PC_PDB_2019 0x1409a0a70
bool CheckIntersectionDispatcher2<Sphere, SweptShape<SweptShape<Box> > >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<SweptShape<Box> > &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace f4m_1409a0a70

// @f4 0x1409a0cb0
namespace f4m_1409a0cb0 {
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
bool CheckIntersection<Capsule, SweptShape<Cone> >(const Capsule &arShape1, const SweptShape<Cone> &arShape2);

template <>
// src: PC_PDB_2019 0x1409a0cb0
bool CheckIntersectionDispatcher2<Sphere, SweptShape<SweptShape<Cone> > >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<SweptShape<Cone> > &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace f4m_1409a0cb0

// @f4 0x1409a0d90
namespace f4m_1409a0d90 {
// addr: 0x1409a0d90
// src: public PC_PDB_2019 0x1409a0d90 CombatMathUtilities::CheckIntersectionDispatcher2<Sphere,SweptShape<SweptShape<HalfSpace> > >::CheckIntersection

extern const unsigned char DAT_145a5cfb8;

class NiPoint3_1409a0d90
{
public:
    float x, y, z;
    NiPoint3_1409a0d90() {}
    NiPoint3_1409a0d90(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3_1409a0d90(const NiPoint3_1409a0d90& a) : x(a.x), y(a.y), z(a.z) {}
    NiPoint3_1409a0d90 operator+(const NiPoint3_1409a0d90& a) const { return NiPoint3_1409a0d90(x + a.x, y + a.y, z + a.z); }
    NiPoint3_1409a0d90 operator-(const NiPoint3_1409a0d90& a) const { return NiPoint3_1409a0d90(x - a.x, y - a.y, z - a.z); }
    NiPoint3_1409a0d90 operator-() const { return NiPoint3_1409a0d90(-x, -y, -z); }
    float Dot(const NiPoint3_1409a0d90& a) const { return x * a.x + y * a.y + z * a.z; }
};

// common shape header: flags, shape type, padding
class Shape_1409a0d90
{
public:
    uint16_t usFlags;
    uint8_t ucType;
    uint8_t ucPad;
    Shape_1409a0d90(uint8_t aType) : usFlags(0), ucType(aType), ucPad(0) {}
};

class LineSegment_1409a0d90
{
public:
    NiPoint3_1409a0d90 Start;
    NiPoint3_1409a0d90 Direction;
    float fLengthSquared;
    LineSegment_1409a0d90(const NiPoint3_1409a0d90& aStart, const NiPoint3_1409a0d90& aEnd)
        : Start(aStart), Direction(aEnd - aStart)
    {
        fLengthSquared = Direction.Dot(Direction);
    }
};

class Sphere_1409a0d90
{
public:
    uint32_t uiHeader;
    NiPoint3_1409a0d90 Center;
    float fRadius;
};

class HalfSpace_1409a0d90
{
public:
    uint32_t uiHeader;
    NiPoint3_1409a0d90 Normal;
    float fDistance;
    char pad14[0x0c];
};

class SweptHalfSpace_1409a0d90
{
public:
    uint32_t uiHeader;
    HalfSpace_1409a0d90 mShape;
    NiPoint3_1409a0d90 Translation;
};

class SweptSweptHalfSpace_1409a0d90
{
public:
    uint32_t uiHeader;
    SweptHalfSpace_1409a0d90 mShape;
    NiPoint3_1409a0d90 Translation;
};

class Capsule_1409a0d90 : public Shape_1409a0d90
{
public:
    LineSegment_1409a0d90 Segment;
    float fRadius;
    Capsule_1409a0d90(const NiPoint3_1409a0d90& aStart, const NiPoint3_1409a0d90& aTranslation, float aRadius)
        : Shape_1409a0d90(DAT_145a5cfb8), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

// CombatMathUtilities::CheckIntersection<Capsule,SweptShape<HalfSpace> >
extern bool FUN_140972cc0(const Capsule_1409a0d90& arShape1, const SweptHalfSpace_1409a0d90& arShape2);

class CheckIntersectionDispatcher2_1409a0d90
{
public:
    static bool FUN_1409a0d90(const Sphere_1409a0d90& arShape1, const SweptSweptHalfSpace_1409a0d90& arShape2);
};

bool CheckIntersectionDispatcher2_1409a0d90::FUN_1409a0d90(const Sphere_1409a0d90& arShape1, const SweptSweptHalfSpace_1409a0d90& arShape2)
{
    // the moving sphere is tested as a capsule swept along the reversed translation
    Capsule_1409a0d90 capsule(arShape1.Center, -arShape2.Translation, arShape1.fRadius);
    return FUN_140972cc0(capsule, arShape2.mShape);
}
}   // namespace f4m_1409a0d90

// @f4 0x1409a0e70
namespace f4m_1409a0e70 {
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
bool CheckIntersection<Capsule, SweptShape<Point> >(const Capsule &arShape1, const SweptShape<Point> &arShape2);

template <>
// src: PC_PDB_2019 0x1409a0e70
bool CheckIntersectionDispatcher2<Sphere, SweptShape<SweptShape<Point> > >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<SweptShape<Point> > &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace f4m_1409a0e70
