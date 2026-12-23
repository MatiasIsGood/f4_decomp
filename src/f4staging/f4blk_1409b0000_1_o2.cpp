// src/f4staging/f4blk_1409b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x1409b1010
namespace f4m_1409b1010 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A line segment: start, direction (end - start) and the direction's squared length.
struct SegmentShape
{
	NiPoint3 m_start;
	NiPoint3 m_direction;
	float m_lengthSquared;

	SegmentShape(const NiPoint3& a_start, const NiPoint3& a_end)
	{
		m_direction = a_end - a_start;
		m_lengthSquared = m_direction.SqrLength();
		m_start = a_start;
	}
};

extern bool DAT_145a5cfb8;

// A shape header: kind, a flag from a global setting.
struct ShapeHeader
{
	unsigned short m_kind;
	bool m_flag;
	bool m_unk03;

	ShapeHeader() : m_kind(0), m_flag(DAT_145a5cfb8), m_unk03(false) {}
};

// A capsule built on the stack: the header, the segment and the radius.
struct CapsuleShape : ShapeHeader
{
	SegmentShape m_segment;
	float m_radius;

	CapsuleShape(const NiPoint3& a_start, const NiPoint3& a_end, float a_radius) :
		m_segment(a_start, a_end), m_radius(a_radius)
	{
	}
};

// The part of the target handed on to the query (at +0x10 in the target).
struct QueryTarget70Part
{
	int m_unk00;  // 10 in the target
	int m_unk04;  // 14 in the target
	int m_unk08;  // 18 in the target
	int m_unk0C;  // 1C in the target
	int m_unk10;  // 20 in the target
	int m_unk14;  // 24 in the target
	int m_unk18;  // 28 in the target
	int m_unk1C;  // 2C in the target
	int m_unk20;  // 30 in the target
	int m_unk24;  // 34 in the target
	int m_unk28;  // 38 in the target
	int m_unk2C;  // 3C in the target
	int m_unk30;  // 40 in the target
	int m_unk34;  // 44 in the target
	int m_unk38;  // 48 in the target
	int m_unk3C;  // 4C in the target
	int m_unk40;  // 50 in the target
	int m_unk44;  // 54 in the target
	int m_unk48;  // 58 in the target
	int m_unk4C;  // 5C in the target
	int m_unk50;  // 60 in the target
	int m_unk54;  // 64 in the target
	int m_unk58;  // 68 in the target
	int m_unk5C;  // 6C in the target
};

// The target: flag bits at +3, the part at +0x10, its position at +0x70.
struct QueryTarget70
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	QueryTarget70Part m_part;  // 10
	NiPoint3 m_position;     // 70

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// A bounding sphere: centre and radius.
struct NiBound
{
	NiPoint3 m_center;
	float m_radius;

	NiBound(const NiBound& a_other) : m_center(a_other.m_center), m_radius(a_other.m_radius) {}
};

// A capsule query shape: flag bits at +3 (bit 1: active), start at +8, radius at +0x14, end at +0x18.
struct CapsuleQuery
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	int m_unk04;             // 04
	NiBound m_bound;         // 08
	NiPoint3 m_end;          // 18

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_140973b50(CapsuleShape* a_capsule, QueryTarget70Part* a_target);
void FUN_1409a3850(CapsuleQuery* a_shape, QueryTarget70* a_target);

// When both are active, queries a capsule from the shape's start to its end placed relative to the target (header
// kind 0, flag from the global setting); otherwise falls back to FUN_1409a3850.
void FUN_1409b1010(CapsuleQuery* a_shape, QueryTarget70* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		NiBound bound = a_shape->m_bound;
		CapsuleShape capsule(bound.m_center, bound.m_center + (a_shape->m_end - a_target->m_position), bound.m_radius);
		FUN_140973b50(&capsule, &a_target->m_part);
	}
	else
	{
		FUN_1409a3850(a_shape, a_target);
	}
}
}   // namespace f4m_1409b1010

// @f4 0x1409b1130
namespace f4m_1409b1130 {
extern "C" uint32_t DAT_145a5cfb8;
extern "C" uint32_t DAT_145a5cfbc;
extern "C" uint32_t DAT_145a5cfc4;
extern "C" uint32_t DAT_145a5cfd4;
extern "C" uint32_t DAT_145a5cfd8;
extern "C" uint32_t DAT_145a5cfdc;
extern "C" uint32_t DAT_145a5cfe0;
extern "C" uint32_t DAT_145a5cff8;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(DAT_145a5cfb8), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return DAT_145a5cfbc; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return DAT_145a5cfc4; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return DAT_145a5cfd8; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return DAT_145a5cfdc; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return DAT_145a5cfe0; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return DAT_145a5cff8; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return DAT_145a5cfd4; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b1130
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<Capsule> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<Capsule>& s2 = static_cast<const SweptShape<Capsule>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, Capsule>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Capsule> >::CheckIntersection(s1, s2);
}



}  // namespace CombatMathUtilities
}   // namespace f4m_1409b1130

// @f4 0x1409b1260
namespace f4m_1409b1260 {
extern "C" uint32_t DAT_145a5cfb8;
extern "C" uint32_t DAT_145a5cfbc;
extern "C" uint32_t DAT_145a5cfc4;
extern "C" uint32_t DAT_145a5cfd4;
extern "C" uint32_t DAT_145a5cfd8;
extern "C" uint32_t DAT_145a5cfdc;
extern "C" uint32_t DAT_145a5cfe0;
extern "C" uint32_t DAT_145a5cff8;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(DAT_145a5cfb8), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return DAT_145a5cfbc; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return DAT_145a5cfc4; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return DAT_145a5cfd8; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return DAT_145a5cfdc; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return DAT_145a5cfe0; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return DAT_145a5cff8; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return DAT_145a5cfd4; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC1.Segment, arC2.Segment);
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    return arC1.fRadius * arC1.fRadius >= CalculateDistanceSquared(arC1.Segment, arP2.Position);
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    return arC2.fRadius * arC2.fRadius >= CalculateDistanceSquared(arC2.Segment, arP1.Position);
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC2.Segment, arS1.Center);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, AABB>(const SweptShape<Sphere>& arS1, const AABB& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, AABB>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Cone>(const SweptShape<Sphere>& arS1, const Cone& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Cone>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, HalfSpace>(const SweptShape<Sphere>& arS1, const HalfSpace& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, HalfSpace>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Capsule>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Point>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Capsule>, Capsule>(const SweptShape<Capsule>& arS1, const Capsule& arS2) {
    Parallelogram para(arS1.mShape.Segment, arS1.Translation);
    float distSq = CalculateDistanceSquared(para, arS2.Segment);
    float r = arS1.mShape.fRadius + arS2.fRadius;
    return r * r >= distSq;
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b1260
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<Cone> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<Cone>& s2 = static_cast<const SweptShape<Cone>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, Cone>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Cone> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1409b1260

// @f4 0x1409b1380
namespace f4m_1409b1380 {
extern "C" uint32_t DAT_145a5cfb8;
extern "C" uint32_t DAT_145a5cfbc;
extern "C" uint32_t DAT_145a5cfc4;
extern "C" uint32_t DAT_145a5cfd4;
extern "C" uint32_t DAT_145a5cfd8;
extern "C" uint32_t DAT_145a5cfdc;
extern "C" uint32_t DAT_145a5cfe0;
extern "C" uint32_t DAT_145a5cff8;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(DAT_145a5cfb8), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return DAT_145a5cfbc; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return DAT_145a5cfc4; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return DAT_145a5cfd8; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return DAT_145a5cfdc; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return DAT_145a5cfe0; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return DAT_145a5cff8; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return DAT_145a5cfd4; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC1.Segment, arC2.Segment);
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    return arC1.fRadius * arC1.fRadius >= CalculateDistanceSquared(arC1.Segment, arP2.Position);
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    return arC2.fRadius * arC2.fRadius >= CalculateDistanceSquared(arC2.Segment, arP1.Position);
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC2.Segment, arS1.Center);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, AABB>(const SweptShape<Sphere>& arS1, const AABB& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, AABB>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Cone>(const SweptShape<Sphere>& arS1, const Cone& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Cone>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, HalfSpace>(const SweptShape<Sphere>& arS1, const HalfSpace& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, HalfSpace>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Capsule>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Point>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Capsule>, Capsule>(const SweptShape<Capsule>& arS1, const Capsule& arS2) {
    Parallelogram para(arS1.mShape.Segment, arS1.Translation);
    float distSq = CalculateDistanceSquared(para, arS2.Segment);
    float r = arS1.mShape.fRadius + arS2.fRadius;
    return r * r >= distSq;
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b1380
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<HalfSpace> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<HalfSpace>& s2 = static_cast<const SweptShape<HalfSpace>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, HalfSpace>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<HalfSpace> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1409b1380

// @f4 0x1409b14a0
namespace f4m_1409b14a0 {
extern "C" uint32_t DAT_145a5cfb8;
extern "C" uint32_t DAT_145a5cfbc;
extern "C" uint32_t DAT_145a5cfc4;
extern "C" uint32_t DAT_145a5cfd4;
extern "C" uint32_t DAT_145a5cfd8;
extern "C" uint32_t DAT_145a5cfdc;
extern "C" uint32_t DAT_145a5cfe0;
extern "C" uint32_t DAT_145a5cff8;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(DAT_145a5cfb8), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return DAT_145a5cfbc; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return DAT_145a5cfc4; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return DAT_145a5cfd8; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return DAT_145a5cfdc; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return DAT_145a5cfe0; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return DAT_145a5cff8; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return DAT_145a5cfd4; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b14a0
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<Point> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<Point>& s2 = static_cast<const SweptShape<Point>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, Point>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Point> >::CheckIntersection(s1, s2);
}



}  // namespace CombatMathUtilities
}   // namespace f4m_1409b14a0

// @f4 0x1409b15d0
namespace f4m_1409b15d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a3c50();

void FUN_1409b15d0(void)
{
    FUN_1409a3c50();
    return;
}
}   // namespace f4m_1409b15d0

// @f4 0x1409b15e0
namespace f4m_1409b15e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a3d00();

void FUN_1409b15e0(void)
{
    FUN_1409a3d00();
    return;
}
}   // namespace f4m_1409b15e0

// @f4 0x1409b15f0
namespace f4m_1409b15f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a3db0();

void FUN_1409b15f0(void)
{
    FUN_1409a3db0();
    return;
}
}   // namespace f4m_1409b15f0

// @f4 0x1409b1600
namespace f4m_1409b1600 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a3e80();

void FUN_1409b1600(void)
{
    FUN_1409a3e80();
    return;
}
}   // namespace f4m_1409b1600

// @f4 0x1409b1610
namespace f4m_1409b1610 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a3f30();

void FUN_1409b1610(void)
{
    FUN_1409a3f30();
    return;
}
}   // namespace f4m_1409b1610

// @f4 0x1409b1620
namespace f4m_1409b1620 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a3fe0();

void FUN_1409b1620(void)
{
    FUN_1409a3fe0();
    return;
}
}   // namespace f4m_1409b1620

// @f4 0x1409b1630
namespace f4m_1409b1630 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14099fe10();

void FUN_1409b1630(void)
{
    FUN_14099fe10();
    return;
}
}   // namespace f4m_1409b1630

// @f4 0x1409b1640
namespace f4m_1409b1640 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<AABB, AABB>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const AABB& box = static_cast<const AABB&>(shapeA);
    const AABB& otherBox = static_cast<const AABB&>(shapeB);
    if (otherBox.minimum.x > box.maximum.x || !(otherBox.maximum.x >= box.minimum.x) ||
        otherBox.minimum.y > box.maximum.y || !(otherBox.maximum.y >= box.minimum.y) ||
        otherBox.minimum.z > box.maximum.z || !(otherBox.maximum.z >= box.minimum.z))
        return false;
    return true;
}

}
}   // namespace f4m_1409b1640

// @f4 0x1409b1690
namespace f4m_1409b1690 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096a710();

void FUN_1409b1690(void)
{
    FUN_14096a710();
    return;
}
}   // namespace f4m_1409b1690

// @f4 0x1409b16a0
namespace f4m_1409b16a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096a9a0();

void FUN_1409b16a0(void)
{
    FUN_14096a9a0();
    return;
}
}   // namespace f4m_1409b16a0

// @f4 0x1409b16b0
namespace f4m_1409b16b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096ac30();

void FUN_1409b16b0(void)
{
    FUN_14096ac30();
    return;
}
}   // namespace f4m_1409b16b0

// @f4 0x1409b16c0
namespace f4m_1409b16c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096aec0();

void FUN_1409b16c0(void)
{
    FUN_14096aec0();
    return;
}
}   // namespace f4m_1409b16c0

// @f4 0x1409b16d0
namespace f4m_1409b16d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096b150();

void FUN_1409b16d0(void)
{
    FUN_14096b150();
    return;
}
}   // namespace f4m_1409b16d0

// @f4 0x1409b16e0
namespace f4m_1409b16e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096b3e0();

void FUN_1409b16e0(void)
{
    FUN_14096b3e0();
    return;
}
}   // namespace f4m_1409b16e0

// @f4 0x1409b16f0
namespace f4m_1409b16f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096b670();

void FUN_1409b16f0(void)
{
    FUN_14096b670();
    return;
}
}   // namespace f4m_1409b16f0

// @f4 0x1409b1700
namespace f4m_1409b1700 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096b900();

void FUN_1409b1700(void)
{
    FUN_14096b900();
    return;
}
}   // namespace f4m_1409b1700

// @f4 0x1409b1710
namespace f4m_1409b1710 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096bb90();

void FUN_1409b1710(void)
{
    FUN_14096bb90();
    return;
}
}   // namespace f4m_1409b1710

// @f4 0x1409b1720
namespace f4m_1409b1720 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096be20();

void FUN_1409b1720(void)
{
    FUN_14096be20();
    return;
}
}   // namespace f4m_1409b1720

// @f4 0x1409b1730
namespace f4m_1409b1730 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096c0b0();

void FUN_1409b1730(void)
{
    FUN_14096c0b0();
    return;
}
}   // namespace f4m_1409b1730

// @f4 0x1409b1740
namespace f4m_1409b1740 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096c340();

void FUN_1409b1740(void)
{
    FUN_14096c340();
    return;
}
}   // namespace f4m_1409b1740

// @f4 0x1409b1750
namespace f4m_1409b1750 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096c5d0();

void FUN_1409b1750(void)
{
    FUN_14096c5d0();
    return;
}
}   // namespace f4m_1409b1750

// @f4 0x1409b1760
namespace f4m_1409b1760 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a41c0();

void FUN_1409b1760(void)
{
    FUN_1409a41c0();
    return;
}
}   // namespace f4m_1409b1760

// @f4 0x1409b1770
namespace f4m_1409b1770 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096c9d0();

void FUN_1409b1770(void)
{
    FUN_14096c9d0();
    return;
}
}   // namespace f4m_1409b1770

// @f4 0x1409b1780
namespace f4m_1409b1780 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096cd40();

void FUN_1409b1780(void)
{
    FUN_14096cd40();
    return;
}
}   // namespace f4m_1409b1780

// @f4 0x1409b1790
namespace f4m_1409b1790 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096d1b0();

void FUN_1409b1790(void)
{
    FUN_14096d1b0();
    return;
}
}   // namespace f4m_1409b1790

// @f4 0x1409b17a0
namespace f4m_1409b17a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096d520();

void FUN_1409b17a0(void)
{
    FUN_14096d520();
    return;
}
}   // namespace f4m_1409b17a0

// @f4 0x1409b17f0
namespace f4m_1409b17f0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409b17f0(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return FUN_1408c6df0(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409b17f0

// @f4 0x1409b1820
namespace f4m_1409b1820 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096d890();

void FUN_1409b1820(void)
{
    FUN_14096d890();
    return;
}
}   // namespace f4m_1409b1820

// @f4 0x1409b1830
namespace f4m_1409b1830 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096dc00();

void FUN_1409b1830(void)
{
    FUN_14096dc00();
    return;
}
}   // namespace f4m_1409b1830

// @f4 0x1409b1840
namespace f4m_1409b1840 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096de90();

void FUN_1409b1840(void)
{
    FUN_14096de90();
    return;
}
}   // namespace f4m_1409b1840

// @f4 0x1409b1850
namespace f4m_1409b1850 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096e120();

void FUN_1409b1850(void)
{
    FUN_14096e120();
    return;
}
}   // namespace f4m_1409b1850

// @f4 0x1409b1860
namespace f4m_1409b1860 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096e3b0();

void FUN_1409b1860(void)
{
    FUN_14096e3b0();
    return;
}
}   // namespace f4m_1409b1860

// @f4 0x1409b1870
namespace f4m_1409b1870 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096e640();

void FUN_1409b1870(void)
{
    FUN_14096e640();
    return;
}
}   // namespace f4m_1409b1870

// @f4 0x1409b1880
namespace f4m_1409b1880 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096e8d0();

void FUN_1409b1880(void)
{
    FUN_14096e8d0();
    return;
}
}   // namespace f4m_1409b1880

// @f4 0x1409b1890
namespace f4m_1409b1890 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096eb60();

void FUN_1409b1890(void)
{
    FUN_14096eb60();
    return;
}
}   // namespace f4m_1409b1890

// @f4 0x1409b18a0
namespace f4m_1409b18a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096edf0();

void FUN_1409b18a0(void)
{
    FUN_14096edf0();
    return;
}
}   // namespace f4m_1409b18a0

// @f4 0x1409b18b0
namespace f4m_1409b18b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096f080();

void FUN_1409b18b0(void)
{
    FUN_14096f080();
    return;
}
}   // namespace f4m_1409b18b0

// @f4 0x1409b18c0
namespace f4m_1409b18c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096f310();

void FUN_1409b18c0(void)
{
    FUN_14096f310();
    return;
}
}   // namespace f4m_1409b18c0

// @f4 0x1409b18d0
namespace f4m_1409b18d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096f5a0();

void FUN_1409b18d0(void)
{
    FUN_14096f5a0();
    return;
}
}   // namespace f4m_1409b18d0

// @f4 0x1409b18e0
namespace f4m_1409b18e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096f830();

void FUN_1409b18e0(void)
{
    FUN_14096f830();
    return;
}
}   // namespace f4m_1409b18e0

// @f4 0x1409b18f0
namespace f4m_1409b18f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096fac0();

void FUN_1409b18f0(void)
{
    FUN_14096fac0();
    return;
}
}   // namespace f4m_1409b18f0

// @f4 0x1409b1900
namespace f4m_1409b1900 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a4400();

void FUN_1409b1900(void)
{
    FUN_1409a4400();
    return;
}
}   // namespace f4m_1409b1900

// @f4 0x1409b1910
namespace f4m_1409b1910 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096fe80();

void FUN_1409b1910(void)
{
    FUN_14096fe80();
    return;
}
}   // namespace f4m_1409b1910

// @f4 0x1409b1920
namespace f4m_1409b1920 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140970200();

void FUN_1409b1920(void)
{
    FUN_140970200();
    return;
}
}   // namespace f4m_1409b1920

// @f4 0x1409b1930
namespace f4m_1409b1930 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409706c0();

void FUN_1409b1930(void)
{
    FUN_1409706c0();
    return;
}
}   // namespace f4m_1409b1930

// @f4 0x1409b1940
namespace f4m_1409b1940 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140970a30();

void FUN_1409b1940(void)
{
    FUN_140970a30();
    return;
}
}   // namespace f4m_1409b1940

// @f4 0x1409b1950
namespace f4m_1409b1950 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408c5650();

void FUN_1409b1950(void)
{
    FUN_1408c5650();
    return;
}
}   // namespace f4m_1409b1950

// @f4 0x1409b1960
namespace f4m_1409b1960 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409b1960(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6f50(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace f4m_1409b1960

// @f4 0x1409b1990
namespace f4m_1409b1990 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float FUN_1408c5f50(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409b1990(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return FUN_1408c5f50(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}
}   // namespace f4m_1409b1990

// @f4 0x1409b19d0
namespace f4m_1409b19d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140971320();

void FUN_1409b19d0(void)
{
    FUN_140971320();
    return;
}
}   // namespace f4m_1409b19d0

// @f4 0x1409b19e0
namespace f4m_1409b19e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409715b0();

void FUN_1409b19e0(void)
{
    FUN_1409715b0();
    return;
}
}   // namespace f4m_1409b19e0

// @f4 0x1409b19f0
namespace f4m_1409b19f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140971840();

void FUN_1409b19f0(void)
{
    FUN_140971840();
    return;
}
}   // namespace f4m_1409b19f0

// @f4 0x1409b1a00
namespace f4m_1409b1a00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140971ad0();

void FUN_1409b1a00(void)
{
    FUN_140971ad0();
    return;
}
}   // namespace f4m_1409b1a00

// @f4 0x1409b1a10
namespace f4m_1409b1a10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140971d60();

void FUN_1409b1a10(void)
{
    FUN_140971d60();
    return;
}
}   // namespace f4m_1409b1a10

// @f4 0x1409b1a20
namespace f4m_1409b1a20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140971ff0();

void FUN_1409b1a20(void)
{
    FUN_140971ff0();
    return;
}
}   // namespace f4m_1409b1a20

// @f4 0x1409b1a30
namespace f4m_1409b1a30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140972280();

void FUN_1409b1a30(void)
{
    FUN_140972280();
    return;
}
}   // namespace f4m_1409b1a30

// @f4 0x1409b1a40
namespace f4m_1409b1a40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140972510();

void FUN_1409b1a40(void)
{
    FUN_140972510();
    return;
}
}   // namespace f4m_1409b1a40

// @f4 0x1409b1a50
namespace f4m_1409b1a50 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409727a0();

void FUN_1409b1a50(void)
{
    FUN_1409727a0();
    return;
}
}   // namespace f4m_1409b1a50

// @f4 0x1409b1a60
namespace f4m_1409b1a60 {
// Same code as 0x141654f60 (matched). Original name unknown.

void FUN_1408c53e0(void*, void*);

void FUN_1409b1a60(void* apArg1, void* apArg2)
{
    FUN_1408c53e0(apArg2, apArg1);
}
}   // namespace f4m_1409b1a60

// @f4 0x1409b1a70
namespace f4m_1409b1a70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140972a30();

void FUN_1409b1a70(void)
{
    FUN_140972a30();
    return;
}
}   // namespace f4m_1409b1a70

// @f4 0x1409b1a80
namespace f4m_1409b1a80 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140972cc0();

void FUN_1409b1a80(void)
{
    FUN_140972cc0();
    return;
}
}   // namespace f4m_1409b1a80

// @f4 0x1409b1a90
namespace f4m_1409b1a90 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140972f50();

void FUN_1409b1a90(void)
{
    FUN_140972f50();
    return;
}
}   // namespace f4m_1409b1a90

// @f4 0x1409b1aa0
namespace f4m_1409b1aa0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a4640();

void FUN_1409b1aa0(void)
{
    FUN_1409a4640();
    return;
}
}   // namespace f4m_1409b1aa0

// @f4 0x1409b1ab0
namespace f4m_1409b1ab0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409736b0();

void FUN_1409b1ab0(void)
{
    FUN_1409736b0();
    return;
}
}   // namespace f4m_1409b1ab0

// @f4 0x1409b1ac0
namespace f4m_1409b1ac0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140973b50();

void FUN_1409b1ac0(void)
{
    FUN_140973b50();
    return;
}
}   // namespace f4m_1409b1ac0

// @f4 0x1409b1ad0
namespace f4m_1409b1ad0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140973fc0();

void FUN_1409b1ad0(void)
{
    FUN_140973fc0();
    return;
}
}   // namespace f4m_1409b1ad0

// @f4 0x1409b1ae0
namespace f4m_1409b1ae0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140974430();

void FUN_1409b1ae0(void)
{
    FUN_140974430();
    return;
}
}   // namespace f4m_1409b1ae0

// @f4 0x1409b1af0
namespace f4m_1409b1af0 {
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
bool FUN_1409b1af0(CapsuleShape* capsule, PointShape* other)
{
    float radius = capsule->radius;
    return FUN_1408c5e00(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1409b1af0

// @f4 0x1409b1b20
namespace f4m_1409b1b20 {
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
bool FUN_1409b1b20(CapsuleShape* capsule, SphereShape* sphere)
{
    float radius = capsule->radius + sphere->radius;
    return FUN_1408c5e00(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409b1b20

// @f4 0x1409b1b60
namespace f4m_1409b1b60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140974d50();

void FUN_1409b1b60(void)
{
    FUN_140974d50();
    return;
}
}   // namespace f4m_1409b1b60

// @f4 0x1409b1b70
namespace f4m_1409b1b70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409750c0();

void FUN_1409b1b70(void)
{
    FUN_1409750c0();
    return;
}
}   // namespace f4m_1409b1b70

// @f4 0x1409b1b80
namespace f4m_1409b1b80 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140975350();

void FUN_1409b1b80(void)
{
    FUN_140975350();
    return;
}
}   // namespace f4m_1409b1b80

// @f4 0x1409b1b90
namespace f4m_1409b1b90 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409755e0();

void FUN_1409b1b90(void)
{
    FUN_1409755e0();
    return;
}
}   // namespace f4m_1409b1b90

// @f4 0x1409b1ba0
namespace f4m_1409b1ba0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140975870();

void FUN_1409b1ba0(void)
{
    FUN_140975870();
    return;
}
}   // namespace f4m_1409b1ba0

// @f4 0x1409b1bb0
namespace f4m_1409b1bb0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140975b00();

void FUN_1409b1bb0(void)
{
    FUN_140975b00();
    return;
}
}   // namespace f4m_1409b1bb0

// @f4 0x1409b1bc0
namespace f4m_1409b1bc0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140975d90();

void FUN_1409b1bc0(void)
{
    FUN_140975d90();
    return;
}
}   // namespace f4m_1409b1bc0

// @f4 0x1409b1bd0
namespace f4m_1409b1bd0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140976020();

void FUN_1409b1bd0(void)
{
    FUN_140976020();
    return;
}
}   // namespace f4m_1409b1bd0

// @f4 0x1409b1be0
namespace f4m_1409b1be0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409762b0();

void FUN_1409b1be0(void)
{
    FUN_1409762b0();
    return;
}
}   // namespace f4m_1409b1be0

// @f4 0x1409b1bf0
namespace f4m_1409b1bf0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140976540();

void FUN_1409b1bf0(void)
{
    FUN_140976540();
    return;
}
}   // namespace f4m_1409b1bf0

// @f4 0x1409b1c00
namespace f4m_1409b1c00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409767d0();

void FUN_1409b1c00(void)
{
    FUN_1409767d0();
    return;
}
}   // namespace f4m_1409b1c00

// @f4 0x1409b1c10
namespace f4m_1409b1c10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140976a60();

void FUN_1409b1c10(void)
{
    FUN_140976a60();
    return;
}
}   // namespace f4m_1409b1c10

// @f4 0x1409b1c20
namespace f4m_1409b1c20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140976cf0();

void FUN_1409b1c20(void)
{
    FUN_140976cf0();
    return;
}
}   // namespace f4m_1409b1c20

// @f4 0x1409b1c30
namespace f4m_1409b1c30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140976f80();

void FUN_1409b1c30(void)
{
    FUN_140976f80();
    return;
}
}   // namespace f4m_1409b1c30

// @f4 0x1409b1c40
namespace f4m_1409b1c40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a48a0();

void FUN_1409b1c40(void)
{
    FUN_1409a48a0();
    return;
}
}   // namespace f4m_1409b1c40

// @f4 0x1409b1c50
namespace f4m_1409b1c50 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140977340();

void FUN_1409b1c50(void)
{
    FUN_140977340();
    return;
}
}   // namespace f4m_1409b1c50

// @f4 0x1409b1c60
namespace f4m_1409b1c60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409776c0();

void FUN_1409b1c60(void)
{
    FUN_1409776c0();
    return;
}
}   // namespace f4m_1409b1c60

// @f4 0x1409b1c70
namespace f4m_1409b1c70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140977a30();

void FUN_1409b1c70(void)
{
    FUN_140977a30();
    return;
}
}   // namespace f4m_1409b1c70

// @f4 0x1409b1c80
namespace f4m_1409b1c80 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140977ef0();

void FUN_1409b1c80(void)
{
    FUN_140977ef0();
    return;
}
}   // namespace f4m_1409b1c80

// @f4 0x1409b1c90
namespace f4m_1409b1c90 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408c5490();

void FUN_1409b1c90(void)
{
    FUN_1408c5490();
    return;
}
}   // namespace f4m_1409b1c90

// @f4 0x1409b1ca0
namespace f4m_1409b1ca0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1409b1ca0(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6a40(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace f4m_1409b1ca0

// @f4 0x1409b1cd0
namespace f4m_1409b1cd0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140978640();

void FUN_1409b1cd0(void)
{
    FUN_140978640();
    return;
}
}   // namespace f4m_1409b1cd0

// @f4 0x1409b1ce0
namespace f4m_1409b1ce0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409789b0();

void FUN_1409b1ce0(void)
{
    FUN_1409789b0();
    return;
}
}   // namespace f4m_1409b1ce0

// @f4 0x1409b1cf0
namespace f4m_1409b1cf0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140978c40();

void FUN_1409b1cf0(void)
{
    FUN_140978c40();
    return;
}
}   // namespace f4m_1409b1cf0

// @f4 0x1409b1d00
namespace f4m_1409b1d00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140978ed0();

void FUN_1409b1d00(void)
{
    FUN_140978ed0();
    return;
}
}   // namespace f4m_1409b1d00

// @f4 0x1409b1d10
namespace f4m_1409b1d10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140979160();

void FUN_1409b1d10(void)
{
    FUN_140979160();
    return;
}
}   // namespace f4m_1409b1d10

// @f4 0x1409b1d20
namespace f4m_1409b1d20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409793f0();

void FUN_1409b1d20(void)
{
    FUN_1409793f0();
    return;
}
}   // namespace f4m_1409b1d20

// @f4 0x1409b1d30
namespace f4m_1409b1d30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140979680();

void FUN_1409b1d30(void)
{
    FUN_140979680();
    return;
}
}   // namespace f4m_1409b1d30

// @f4 0x1409b1d40
namespace f4m_1409b1d40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140979910();

void FUN_1409b1d40(void)
{
    FUN_140979910();
    return;
}
}   // namespace f4m_1409b1d40

// @f4 0x1409b1d50
namespace f4m_1409b1d50 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140979ba0();

void FUN_1409b1d50(void)
{
    FUN_140979ba0();
    return;
}
}   // namespace f4m_1409b1d50

// @f4 0x1409b1d60
namespace f4m_1409b1d60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140979e30();

void FUN_1409b1d60(void)
{
    FUN_140979e30();
    return;
}
}   // namespace f4m_1409b1d60

// @f4 0x1409b1d70
namespace f4m_1409b1d70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097a0c0();

void FUN_1409b1d70(void)
{
    FUN_14097a0c0();
    return;
}
}   // namespace f4m_1409b1d70

// @f4 0x1409b1d80
namespace f4m_1409b1d80 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097a350();

void FUN_1409b1d80(void)
{
    FUN_14097a350();
    return;
}
}   // namespace f4m_1409b1d80

// @f4 0x1409b1d90
namespace f4m_1409b1d90 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097a5e0();

void FUN_1409b1d90(void)
{
    FUN_14097a5e0();
    return;
}
}   // namespace f4m_1409b1d90

// @f4 0x1409b1da0
namespace f4m_1409b1da0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097a870();

void FUN_1409b1da0(void)
{
    FUN_14097a870();
    return;
}
}   // namespace f4m_1409b1da0

// @f4 0x1409b1db0
namespace f4m_1409b1db0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a4ab0();

void FUN_1409b1db0(void)
{
    FUN_1409a4ab0();
    return;
}
}   // namespace f4m_1409b1db0

// @f4 0x1409b1dc0
namespace f4m_1409b1dc0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097ac30();

void FUN_1409b1dc0(void)
{
    FUN_14097ac30();
    return;
}
}   // namespace f4m_1409b1dc0

// @f4 0x1409b1dd0
namespace f4m_1409b1dd0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097afb0();

void FUN_1409b1dd0(void)
{
    FUN_14097afb0();
    return;
}
}   // namespace f4m_1409b1dd0

// @f4 0x1409b1de0
namespace f4m_1409b1de0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097b320();

void FUN_1409b1de0(void)
{
    FUN_14097b320();
    return;
}
}   // namespace f4m_1409b1de0

// @f4 0x1409b1df0
namespace f4m_1409b1df0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097b7e0();

void FUN_1409b1df0(void)
{
    FUN_14097b7e0();
    return;
}
}   // namespace f4m_1409b1df0

// @f4 0x1409b1e70
namespace f4m_1409b1e70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097bb50();

void FUN_1409b1e70(void)
{
    FUN_14097bb50();
    return;
}
}   // namespace f4m_1409b1e70

// @f4 0x1409b1e80
namespace f4m_1409b1e80 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097bde0();

void FUN_1409b1e80(void)
{
    FUN_14097bde0();
    return;
}
}   // namespace f4m_1409b1e80

// @f4 0x1409b1e90
namespace f4m_1409b1e90 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097c070();

void FUN_1409b1e90(void)
{
    FUN_14097c070();
    return;
}
}   // namespace f4m_1409b1e90

// @f4 0x1409b1ea0
namespace f4m_1409b1ea0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097c300();

void FUN_1409b1ea0(void)
{
    FUN_14097c300();
    return;
}
}   // namespace f4m_1409b1ea0

// @f4 0x1409b1eb0
namespace f4m_1409b1eb0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097c590();

void FUN_1409b1eb0(void)
{
    FUN_14097c590();
    return;
}
}   // namespace f4m_1409b1eb0

// @f4 0x1409b1ec0
namespace f4m_1409b1ec0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097c820();

void FUN_1409b1ec0(void)
{
    FUN_14097c820();
    return;
}
}   // namespace f4m_1409b1ec0

// @f4 0x1409b1ed0
namespace f4m_1409b1ed0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097cab0();

void FUN_1409b1ed0(void)
{
    FUN_14097cab0();
    return;
}
}   // namespace f4m_1409b1ed0

// @f4 0x1409b1ee0
namespace f4m_1409b1ee0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097cd40();

void FUN_1409b1ee0(void)
{
    FUN_14097cd40();
    return;
}
}   // namespace f4m_1409b1ee0

// @f4 0x1409b1ef0
namespace f4m_1409b1ef0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097cfd0();

void FUN_1409b1ef0(void)
{
    FUN_14097cfd0();
    return;
}
}   // namespace f4m_1409b1ef0

// @f4 0x1409b1f00
namespace f4m_1409b1f00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097d260();

void FUN_1409b1f00(void)
{
    FUN_14097d260();
    return;
}
}   // namespace f4m_1409b1f00

// @f4 0x1409b1f10
namespace f4m_1409b1f10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097d4f0();

void FUN_1409b1f10(void)
{
    FUN_14097d4f0();
    return;
}
}   // namespace f4m_1409b1f10

// @f4 0x1409b1f20
namespace f4m_1409b1f20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097d780();

void FUN_1409b1f20(void)
{
    FUN_14097d780();
    return;
}
}   // namespace f4m_1409b1f20

// @f4 0x1409b1f30
namespace f4m_1409b1f30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097da10();

void FUN_1409b1f30(void)
{
    FUN_14097da10();
    return;
}
}   // namespace f4m_1409b1f30

// @f4 0x1409b1f40
namespace f4m_1409b1f40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14097dca0();

void FUN_1409b1f40(void)
{
    FUN_14097dca0();
    return;
}
}   // namespace f4m_1409b1f40

// @f4 0x1409b1f50
namespace f4m_1409b1f50 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409a4cf0();

void FUN_1409b1f50(void)
{
    FUN_1409a4cf0();
    return;
}
}   // namespace f4m_1409b1f50

// @f4 0x1409b1fa0
namespace f4m_1409b1fa0 {
// Same code as 0x141654f60 (matched). Original name unknown.

void FUN_1408c5650(void*, void*);

void FUN_1409b1fa0(void* apArg1, void* apArg2)
{
    FUN_1408c5650(apArg2, apArg1);
}
}   // namespace f4m_1409b1fa0

// @f4 0x1409b1fb0
namespace f4m_1409b1fb0 {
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
bool FUN_1409b1fb0(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return FUN_1408c5e00(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1409b1fb0

// @f4 0x1409b1ff0
namespace f4m_1409b1ff0 {
// Same code as 0x141654f60 (matched). Original name unknown.

void FUN_1408c5490(void*, void*);

void FUN_1409b1ff0(void* apArg1, void* apArg2)
{
    FUN_1408c5490(apArg2, apArg1);
}
}   // namespace f4m_1409b1ff0
