// src/f4staging/f4blk_140990000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14099f140
namespace f4m_14099f140 {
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
bool CheckIntersection<AABB, Capsule>(const AABB &arShape1, const Capsule &arShape2);

template <>
// src: PC_PDB_2019 0x14099f140
bool CheckIntersectionDispatcher2<SweptShape<AABB>, Sphere>::CheckIntersection(
    const SweptShape<AABB> &arShape1, const Sphere &arShape2) {
  return CombatMathUtilities::CheckIntersection(arShape1.mShape, Capsule(arShape2, -arShape1.Translation));
}
} // namespace CombatMathUtilities
}   // namespace f4m_14099f140

// @f4 0x14099f360
namespace f4m_14099f360 {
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
bool CheckIntersection<Box, Capsule>(const Box &arShape1, const Capsule &arShape2);

template <>
// src: PC_PDB_2019 0x14099f360
bool CheckIntersectionDispatcher2<SweptShape<Box>, Sphere>::CheckIntersection(
    const SweptShape<Box> &arShape1, const Sphere &arShape2) {
  return CombatMathUtilities::CheckIntersection(arShape1.mShape, Capsule(arShape2, -arShape1.Translation));
}
} // namespace CombatMathUtilities
}   // namespace f4m_14099f360

// @f4 0x14099f580
namespace f4m_14099f580 {
// addr: 0x14099f580
// src: public PC_PDB_2019 0x14099f580 CombatMathUtilities::CheckIntersectionDispatcher2<SweptShape<Capsule>,Sphere>::CheckIntersection

extern const unsigned char DAT_145a5cfb8;

class NiPoint3_14099f580
{
public:
    float x, y, z;
    NiPoint3_14099f580() {}
    NiPoint3_14099f580(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3_14099f580(const NiPoint3_14099f580& a) : x(a.x), y(a.y), z(a.z) {}
    NiPoint3_14099f580 operator+(const NiPoint3_14099f580& a) const { return NiPoint3_14099f580(x + a.x, y + a.y, z + a.z); }
    NiPoint3_14099f580 operator-(const NiPoint3_14099f580& a) const { return NiPoint3_14099f580(x - a.x, y - a.y, z - a.z); }
    NiPoint3_14099f580 operator-() const { return NiPoint3_14099f580(-x, -y, -z); }
    float Dot(const NiPoint3_14099f580& a) const { return x * a.x + y * a.y + z * a.z; }
};

// common shape header: flags, shape type, padding
class Shape_14099f580
{
public:
    uint16_t usFlags;
    uint8_t ucType;
    uint8_t ucPad;
    Shape_14099f580(uint8_t aType) : usFlags(0), ucType(aType), ucPad(0) {}
};

class LineSegment_14099f580
{
public:
    NiPoint3_14099f580 Start;
    NiPoint3_14099f580 Direction;
    float fLengthSquared;
    LineSegment_14099f580(const NiPoint3_14099f580& aStart, const NiPoint3_14099f580& aEnd)
        : Start(aStart), Direction(aEnd - aStart)
    {
        fLengthSquared = Direction.Dot(Direction);
    }
};

class Sphere_14099f580
{
public:
    uint32_t uiHeader;
    NiPoint3_14099f580 Center;
    float fRadius;
};

class Capsule_14099f580 : public Shape_14099f580
{
public:
    LineSegment_14099f580 Segment;
    float fRadius;
    Capsule_14099f580(const NiPoint3_14099f580& aStart, const NiPoint3_14099f580& aTranslation, float aRadius)
        : Shape_14099f580(DAT_145a5cfb8), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

class SweptCapsule_14099f580
{
public:
    uint32_t uiHeader;
    Capsule_14099f580 mShape;
    NiPoint3_14099f580 Translation;
};

// SegmentDistanceSquared(LineSegment const&, LineSegment const&)
extern float FUN_1408c5f50(const LineSegment_14099f580& arSeg1, const LineSegment_14099f580& arSeg2);

// capsule against capsule: segment distance compared with the summed radii
inline bool CheckIntersection_14099f580(const Capsule_14099f580& arShape1, const Capsule_14099f580& arShape2)
{
    float fRadius = arShape1.fRadius + arShape2.fRadius;
    return FUN_1408c5f50(arShape1.Segment, arShape2.Segment) <= fRadius * fRadius;
}

class CheckIntersectionDispatcher2_14099f580
{
public:
    static bool FUN_14099f580(const SweptCapsule_14099f580& arShape1, const Sphere_14099f580& arShape2);
};

bool CheckIntersectionDispatcher2_14099f580::FUN_14099f580(const SweptCapsule_14099f580& arShape1, const Sphere_14099f580& arShape2)
{
    // the sweep is folded into the sphere, which becomes a capsule along the reversed translation
    return CheckIntersection_14099f580(arShape1.mShape, Capsule_14099f580(arShape2.Center, -arShape1.Translation, arShape2.fRadius));
}
}   // namespace f4m_14099f580

// @f4 0x14099f7b0
namespace f4m_14099f7b0 {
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
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius)
      : Shape(DAT_145a5cfb8), Segment(arStart, arEnd), fRadius(afRadius) {}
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
template <>
bool CheckIntersection<Cone, Capsule>(const Cone &arShape1, const Capsule &arShape2);

template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
// src: PC_PDB_2019 0x14099f7b0
bool CheckIntersectionDispatcher2<SweptShape<Cone>, Sphere>::CheckIntersection(
    const SweptShape<Cone> &arShape1, const Sphere &arShape2) {
  return CombatMathUtilities::CheckIntersection(
      arShape1.mShape,
      Capsule(arShape2, -arShape1.Translation));
}
} // namespace CombatMathUtilities
}   // namespace f4m_14099f7b0

// @f4 0x14099f9d0
namespace f4m_14099f9d0 {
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
extern bool FUN_14097b320(const SweptPoint_14099ec60& arShape1, const Capsule_14099ec60& arShape2);

class CheckIntersectionDispatcher2_14099ec60
{
public:
    static bool FUN_14099f9d0(const SweptSweptPoint_14099ec60& arShape1, const Sphere_14099ec60& arShape2);
};

bool CheckIntersectionDispatcher2_14099ec60::FUN_14099f9d0(const SweptSweptPoint_14099ec60& arShape1, const Sphere_14099ec60& arShape2)
{
    // the outer sweep is folded into the sphere, which becomes a capsule along the reversed translation
    return FUN_14097b320(arShape1.mShape, Capsule_14099ec60(arShape2.Center, -arShape1.Translation, arShape2.fRadius));
}
}   // namespace f4m_14099f9d0

// @f4 0x14099fbf0
namespace f4m_14099fbf0 {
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

float CalculateDistanceSquared(const LineSegment &arSegment, const NiPoint3 &arPoint);
inline bool CheckIntersection(const Point &arPoint, const Capsule &arCapsule) {
  float fRadius = arCapsule.fRadius;
  return CalculateDistanceSquared(arCapsule.Segment, arPoint.m_Point) <= fRadius * fRadius;
}

template <>
// src: PC_PDB_2019 0x14099fbf0
bool CheckIntersectionDispatcher2<SweptShape<Point>, Sphere>::CheckIntersection(
    const SweptShape<Point> &arShape1, const Sphere &arShape2) {
  return CombatMathUtilities::CheckIntersection(arShape1.mShape, Capsule(arShape2, -arShape1.Translation));
}
} // namespace CombatMathUtilities
}   // namespace f4m_14099fbf0

// @f4 0x14099fe10
namespace f4m_14099fe10 {
// src: PC_PDB_2019 0x14099fe10 (Game/AI/Combat/CombatMathUtilities.cpp)
// CheckIntersectionDispatcher2<SweptShape<Sphere>, Sphere>::CheckIntersection: sweeps the static sphere backwards
// along the moving sphere's translation (a capsule) and tests the moving sphere's centre against it.

// src: modding community (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}

    NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    float SqrLength() const { return x * x + y * y + z * z; }

    float x;   // 00
    float y;   // 04
    float z;   // 08
};

namespace CombatMathUtilities
{
    // The shape kind of each shape class, set up at start-up.  Reasoned name.
    extern unsigned char DAT_145a5cfb8;   // ShapeT<Capsule> kind

    // src: PC_PDB_2019 (CombatMathUtilities::ShapeT<T>: the 4-byte shape header)
    template <class T>
    class ShapeT
    {
    public:
        ShapeT(unsigned char aucKind) : usFlags(0), ucKind(aucKind), ucPad(0) {}

        unsigned short usFlags;   // 00
        unsigned char ucKind;     // 02
        unsigned char ucPad;      // 03
    };

    // src: PC_PDB_2019 (CombatMathUtilities::LineSegment)
    class LineSegment
    {
    public:
        LineSegment(const NiPoint3& arStart, const NiPoint3& arEnd)
            : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength())
        {
        }

        NiPoint3 Start;          // 00
        NiPoint3 Direction;      // 0c
        float fLengthSquared;    // 18
    };

    // src: PC_PDB_2019 (CombatMathUtilities::Capsule)
    class Capsule : public ShapeT<Capsule>
    {
    public:
        template <class T>
        Capsule(const T& arShape, const NiPoint3& arTranslation)
            : ShapeT<Capsule>(DAT_145a5cfb8), Segment(arShape.Center, arShape.Center + arTranslation), fRadius(arShape.fRadius)
        {
        }

        LineSegment Segment;   // 04
        float fRadius;         // 20
    };

    // src: PC_PDB_2019 (CombatMathUtilities::Sphere)
    class Sphere
    {
    public:
        unsigned int uiHeader;   // 00 (ShapeT<Sphere>)
        NiPoint3 Center;         // 04
        float fRadius;           // 10
    };

    // src: PC_PDB_2019 (CombatMathUtilities::SweptShape<T>)
    template <class T>
    class SweptShape
    {
    public:
        unsigned int uiHeader;   // 00 (ShapeT<SweptShape<T> >)
        T mShape;                // 04
        NiPoint3 Translation;    // 18
    };

    float CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);

    // src: PC_PDB_2019 (CombatMathUtilities::CheckIntersectionDispatcher2<T1, T2>)
    template <class T1, class T2>
    struct CheckIntersectionDispatcher2
    {
        static bool CheckIntersection(const T1& arShape1, const T2& arShape2);
    };

    // src: PC_PDB_2019 0x14099fe10
    template <>
    bool CheckIntersectionDispatcher2<SweptShape<Sphere>, Sphere>::CheckIntersection(const SweptShape<Sphere>& arShape1,
        const Sphere& arShape2)
    {
        Capsule kCapsule(arShape2, -arShape1.Translation);
        float fRadius = kCapsule.fRadius + arShape1.mShape.fRadius;
        return CalculateDistanceSquared(kCapsule.Segment, arShape1.mShape.Center) <= fRadius * fRadius;
    }
}
}   // namespace f4m_14099fe10
