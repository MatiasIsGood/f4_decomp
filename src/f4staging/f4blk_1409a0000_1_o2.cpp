// src/f4staging/f4blk_1409a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1409a10d0
namespace f4m_1409a10d0 {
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
bool CheckIntersection<Capsule, AABB>(const Capsule &arShape1, const AABB &arShape2);

template <>
// src: PC_PDB_2019 0x1409a10d0
bool CheckIntersectionDispatcher2<Sphere, SweptShape<AABB> >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<AABB> &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace f4m_1409a10d0

// @f4 0x1409a11b0
namespace f4m_1409a11b0 {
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
bool CheckIntersection<Capsule, Box>(const Capsule &arShape1, const Box &arShape2);

template <>
// src: PC_PDB_2019 0x1409a11b0
bool CheckIntersectionDispatcher2<Sphere, SweptShape<Box> >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<Box> &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace f4m_1409a11b0

// @f4 0x1409a1290
namespace f4m_1409a1290 {
class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
	NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

extern bool DAT_145a5cfb8;

namespace CombatMathUtilities
{
	template <class T> class ShapeT
	{
	public:
		ShapeT() : usFlags(0), bDebugDraw(DAT_145a5cfb8), bDrawn(false) {}

		unsigned short usFlags;
		bool bDebugDraw;
		bool bDrawn;
	};

	class LineSegment
	{
	public:
		LineSegment(const NiPoint3& arStart, const NiPoint3& arEnd) :
			Start(arStart), Direction(arEnd - arStart)
		{
			fLengthSquared = Direction.SqrLength();
		}

		NiPoint3 Start;
		NiPoint3 Direction;
		float fLengthSquared;
	};

	float CalculateDistanceSquared(const LineSegment& arSegment1, const LineSegment& arSegment2);

	class Sphere : public ShapeT<Sphere>
	{
	public:
		NiPoint3 Center;
		float fRadius;
	};

	class Capsule : public ShapeT<Capsule>
	{
	public:
		Capsule(const Sphere& arSphere, const NiPoint3& arTranslation) :
			Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius)
		{
		}

		LineSegment Segment;
		float fRadius;
	};

	template <class T> class SweptShape : public ShapeT<SweptShape<T> >
	{
	public:
		T mShape;
		NiPoint3 Translation;
	};

	template <class T1, class T2> struct CheckIntersectionDispatcher2
	{
		static bool CheckIntersection(const T1& arShape1, const T2& arShape2);
	};

	// src: PC_PDB_2019 0x1409a1290
	template <>
	bool CheckIntersectionDispatcher2<Sphere, SweptShape<Capsule> >::CheckIntersection(const Sphere& arShape1, const SweptShape<Capsule>& arShape2)
	{
		Capsule sweptSphere(arShape1, -arShape2.Translation);
		float fRadius = sweptSphere.fRadius + arShape2.mShape.fRadius;
		return CalculateDistanceSquared(sweptSphere.Segment, arShape2.mShape.Segment) <= fRadius * fRadius;
	}
}
}   // namespace f4m_1409a1290

// @f4 0x1409a1380
namespace f4m_1409a1380 {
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
bool CheckIntersection<Capsule, Cone>(const Capsule &arShape1, const Cone &arShape2);

template <>
// src: PC_PDB_2019 0x1409a1380
bool CheckIntersectionDispatcher2<Sphere, SweptShape<Cone> >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<Cone> &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace f4m_1409a1380

// @f4 0x1409a1460
namespace f4m_1409a1460 {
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
bool CheckIntersection<Capsule, HalfSpace>(const Capsule &arShape1, const HalfSpace &arShape2);

template <>
// src: PC_PDB_2019 0x1409a1460
bool CheckIntersectionDispatcher2<Sphere, SweptShape<HalfSpace> >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<HalfSpace> &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace f4m_1409a1460

// @f4 0x1409a1540
namespace f4m_1409a1540 {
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
inline bool CheckIntersection(const Capsule &arCapsule, const Point &arPoint) {
  float fRadius = arCapsule.fRadius;
  return CalculateDistanceSquared(arCapsule.Segment, arPoint.m_Point) <= fRadius * fRadius;
}

template <>
// src: PC_PDB_2019 0x1409a1540
bool CheckIntersectionDispatcher2<Sphere, SweptShape<Point> >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<Point> &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace f4m_1409a1540

// @f4 0x1409a1620
namespace f4m_1409a1620 {
// addr: 0x1409a1620
// src: public PC_PDB_2019 0x1409a1620 CombatMathUtilities::CheckIntersectionDispatcher2<Sphere,SweptShape<Sphere> >::CheckIntersection

extern const unsigned char DAT_145a5cfb8;

class NiPoint3_1409a1620
{
public:
    float x, y, z;
    NiPoint3_1409a1620() {}
    NiPoint3_1409a1620(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3_1409a1620(const NiPoint3_1409a1620& a) : x(a.x), y(a.y), z(a.z) {}
    NiPoint3_1409a1620 operator+(const NiPoint3_1409a1620& a) const { return NiPoint3_1409a1620(x + a.x, y + a.y, z + a.z); }
    NiPoint3_1409a1620 operator-(const NiPoint3_1409a1620& a) const { return NiPoint3_1409a1620(x - a.x, y - a.y, z - a.z); }
    NiPoint3_1409a1620 operator-() const { return NiPoint3_1409a1620(-x, -y, -z); }
    float Dot(const NiPoint3_1409a1620& a) const { return x * a.x + y * a.y + z * a.z; }
};

// common shape header: flags, shape type, padding
class Shape_1409a1620
{
public:
    uint16_t usFlags;
    uint8_t ucType;
    uint8_t ucPad;
    Shape_1409a1620(uint8_t aType) : usFlags(0), ucType(aType), ucPad(0) {}
};

class LineSegment_1409a1620
{
public:
    NiPoint3_1409a1620 Start;
    NiPoint3_1409a1620 Direction;
    float fLengthSquared;
    LineSegment_1409a1620(const NiPoint3_1409a1620& aStart, const NiPoint3_1409a1620& aEnd)
        : Start(aStart), Direction(aEnd - aStart)
    {
        fLengthSquared = Direction.Dot(Direction);
    }
};

class Sphere_1409a1620
{
public:
    uint32_t uiHeader;
    NiPoint3_1409a1620 Center;
    float fRadius;
};

class SweptSphere_1409a1620
{
public:
    uint32_t uiHeader;
    Sphere_1409a1620 mShape;
    NiPoint3_1409a1620 Translation;
};

class Capsule_1409a1620 : public Shape_1409a1620
{
public:
    LineSegment_1409a1620 Segment;
    float fRadius;
    Capsule_1409a1620(const NiPoint3_1409a1620& aStart, const NiPoint3_1409a1620& aTranslation, float aRadius)
        : Shape_1409a1620(DAT_145a5cfb8), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

// CombatMathUtilities::CalculateDistanceSquared(LineSegment const&, NiPoint3 const&)
extern float FUN_1408c5e00(const LineSegment_1409a1620& arSegment, const NiPoint3_1409a1620& arPoint);

class CheckIntersectionDispatcher2_1409a1620
{
public:
    static bool FUN_1409a1620(const Sphere_1409a1620& arShape1, const SweptSphere_1409a1620& arShape2);
};

bool CheckIntersectionDispatcher2_1409a1620::FUN_1409a1620(const Sphere_1409a1620& arShape1, const SweptSphere_1409a1620& arShape2)
{
    // the moving sphere is tested as a capsule swept along the reversed translation
    Capsule_1409a1620 capsule(arShape1.Center, -arShape2.Translation, arShape1.fRadius);
    const float fRadius = capsule.fRadius + arShape2.mShape.fRadius;
    return FUN_1408c5e00(capsule.Segment, arShape2.mShape.Center) <= fRadius * fRadius;
}
}   // namespace f4m_1409a1620

// @f4 0x1409a1710
namespace f4m_1409a1710 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409a1710(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return FUN_1408c6df0(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409a1710

// @f4 0x1409a1750
namespace f4m_1409a1750 {
extern "C" {
    float FUN_1408c6f50(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool FUN_1409a1750(TargetObject* self, void* param2) {
    float result_val = FUN_1408c6f50(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace f4m_1409a1750

// @f4 0x1409a1780
namespace f4m_1409a1780 {
// The records touched by this routine: a bounded point and a capsule whose
// segment is an origin, an axis and the length of that axis.
struct RangePoint {
    uint32_t kind;
    float x;
    float y;
    float z;
    float radius;
};

struct RangeCapsule {
    uint32_t kind;
    float x;
    float y;
    float z;
    float axisX;
    float axisY;
    float axisZ;
    float axisLength;
    float radius;
};

// Squared distance from a point to a capsule; both arguments start at the
// first coordinate of the corresponding geometry block.
float FUN_1408c5e00(const float* capsule, const float* point);

// No published symbol name is known at this address.
bool FUN_1409a1780(const RangePoint* point, const RangeCapsule* capsule) {
    float reach = capsule->radius + point->radius;
    float distanceSq = FUN_1408c5e00(&capsule->x, &point->x);
    return distanceSq <= reach * reach;
}
}   // namespace f4m_1409a1780

// @f4 0x1409a17c0
namespace f4m_1409a17c0 {
struct Point_1409a17c0
{
    float x, y, z;
};

struct Target_1409a17c0;

float FUN_1408c6a40(Target_1409a17c0* target, const Point_1409a17c0* point); // squared distance

struct Sphere_1409a17c0
{
    bool FUN_1409a17c0(Target_1409a17c0* target);

    uint32_t        unk00;
    Point_1409a17c0 center; // 0x04
    float           radius; // 0x10
};

// True when the target lies within the radius of the center.
bool Sphere_1409a17c0::FUN_1409a17c0(Target_1409a17c0* target)
{
    float distance = FUN_1408c6a40(target, &center);
    return radius * radius >= distance;
}
}   // namespace f4m_1409a17c0

// @f4 0x1409a1950
namespace f4m_1409a1950 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
uint64_t FUN_140943080(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t FUN_1409a1950(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return FUN_140943080(context, &segment);
}
}   // namespace f4m_1409a1950

// @f4 0x1409a1b30
namespace f4m_1409a1b30 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
uint64_t FUN_140946300(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t FUN_1409a1b30(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return FUN_140946300(context, &segment);
}
}   // namespace f4m_1409a1b30

// @f4 0x1409a1d10
namespace f4m_1409a1d10 {
extern bool DAT_145a5cfb8;

// src: modding community
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3 operator+(const NiPoint3& other) const
    {
        NiPoint3 result = { x + other.x, y + other.y, z + other.z };
        return result;
    }

    NiPoint3 operator-(const NiPoint3& other) const
    {
        NiPoint3 result = { x - other.x, y - other.y, z - other.z };
        return result;
    }

    float SqrLength() const { return x * x + y * y + z * z; }
};

struct SweepInput1409a1d10 {
    uint8_t unk00[0x8];
    NiPoint3 start;
    float radius;
    NiPoint3 offset;
};

struct SweepQuery1409a1d10 {
    uint16_t flags;
    bool useGlobalSetting;
    bool flag3;
    NiPoint3 start;
    NiPoint3 delta;
    float lengthSquared;
    float radius;
};

struct World1409a1d10;
bool FUN_1409493b0(World1409a1d10* world, SweepQuery1409a1d10* query);

// Sweeps a sphere from the input's start along its offset.
bool FUN_1409a1d10(World1409a1d10* world, const SweepInput1409a1d10* input)
{
    SweepQuery1409a1d10 query;
    query.flags = 0;
    query.useGlobalSetting = DAT_145a5cfb8;
    query.flag3 = false;
    query.start = input->start;
    NiPoint3 end = query.start + input->offset;
    query.delta = end - query.start;
    query.lengthSquared = query.delta.SqrLength();
    query.radius = input->radius;
    return FUN_1409493b0(world, &query);
}
}   // namespace f4m_1409a1d10

// @f4 0x1409a1ef0
namespace f4m_1409a1ef0 {
struct Point
{
    float x, y, z;

    Point operator+(const Point& other) const
    {
        Point sum = { x + other.x, y + other.y, z + other.z };
        return sum;
    }

    Point operator-(const Point& other) const
    {
        Point difference = { x - other.x, y - other.y, z - other.z };
        return difference;
    }

    float LengthSquared() const { return x * x + y * y + z * z; }
};

struct SearchInput
{
    uintptr_t unknown00;
    Point origin;
    float radius;
    Point offset;
};

struct SearchQuery
{
    uint16_t flags;
    uint8_t mode;
    uint8_t reserved;
    Point origin;
    Point direction;
    float distanceSquared;
    float radius;
};

struct SearchContext;
extern uint8_t DAT_145a5cfb8;
bool FUN_14094c6c0(SearchContext* context, const SearchQuery* query);

bool FUN_1409a1ef0(SearchContext* context, const SearchInput* input)
{
    const Point origin = input->origin;
    SearchQuery query;
    query.reserved = 0;
    query.flags = 0;
    query.mode = DAT_145a5cfb8;
    const Point end = origin + input->offset;
    query.direction = end - origin;
    query.origin = origin;
    query.distanceSquared = query.direction.LengthSquared();
    query.radius = input->radius;
    return FUN_14094c6c0(context, &query);
}
}   // namespace f4m_1409a1ef0
