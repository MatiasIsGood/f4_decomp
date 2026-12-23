// src/f4staging/f4blk_1409a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1409ad0e0
namespace f4m_1409ad0e0 {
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

// A global setting byte that every new query shape takes as its flag.
extern unsigned char DAT_145a5cfd8;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(DAT_145a5cfd8), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget24Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x24.
struct QueryTarget24
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget24Part m_part;  // 04
	NiPoint3 m_position;     // 24

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_14095cfa0(QueryShape* a_shape, QueryTarget24Part* a_target, QueryShape* a_source);
void FUN_14095c040(QueryShape* a_shape, QueryTarget24* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_14095c040.
void FUN_1409ad0e0(QueryShape* a_shape, QueryTarget24* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_14095cfa0(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_14095c040(a_shape, a_target);
	}
}
}   // namespace f4m_1409ad0e0

// @f4 0x1409ad1f0
namespace f4m_1409ad1f0 {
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

// A global setting byte that every new query shape takes as its flag.
extern unsigned char DAT_145a5cfd8;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(DAT_145a5cfd8), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget14Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x14.
struct QueryTarget14
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget14Part m_part;  // 04
	NiPoint3 m_position;     // 14

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_14095d230(QueryShape* a_shape, QueryTarget14Part* a_target, QueryShape* a_source);
void FUN_14095c2d0(QueryShape* a_shape, QueryTarget14* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_14095c2d0.
void FUN_1409ad1f0(QueryShape* a_shape, QueryTarget14* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_14095d230(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_14095c2d0(a_shape, a_target);
	}
}
}   // namespace f4m_1409ad1f0

// @f4 0x1409ad300
namespace f4m_1409ad300 {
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

// A global setting byte that every new query shape takes as its flag.
extern unsigned char DAT_145a5cfd8;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(DAT_145a5cfd8), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget18Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x18.
struct QueryTarget18
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget18Part m_part;  // 04
	NiPoint3 m_position;     // 18

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_14099f360(QueryShape* a_shape, QueryTarget18Part* a_target, QueryShape* a_source);
void FUN_1409a2850(QueryShape* a_shape, QueryTarget18* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1409a2850.
void FUN_1409ad300(QueryShape* a_shape, QueryTarget18* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_14099f360(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1409a2850(a_shape, a_target);
	}
}
}   // namespace f4m_1409ad300

// @f4 0x1409ad410
namespace f4m_1409ad410 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14095c560();

void FUN_1409ad410(void)
{
    FUN_14095c560();
    return;
}
}   // namespace f4m_1409ad410

// @f4 0x1409ad420
namespace f4m_1409ad420 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14095c7f0();

void FUN_1409ad420(void)
{
    FUN_14095c7f0();
    return;
}
}   // namespace f4m_1409ad420

// @f4 0x1409ad430
namespace f4m_1409ad430 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14095ca80();

void FUN_1409ad430(void)
{
    FUN_14095ca80();
    return;
}
}   // namespace f4m_1409ad430

// @f4 0x1409ad440
namespace f4m_1409ad440 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14095cd10();

void FUN_1409ad440(void)
{
    FUN_14095cd10();
    return;
}
}   // namespace f4m_1409ad440

// @f4 0x1409ad450
namespace f4m_1409ad450 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14095cfa0();

void FUN_1409ad450(void)
{
    FUN_14095cfa0();
    return;
}
}   // namespace f4m_1409ad450

// @f4 0x1409ad460
namespace f4m_1409ad460 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14095d230();

void FUN_1409ad460(void)
{
    FUN_14095d230();
    return;
}
}   // namespace f4m_1409ad460

// @f4 0x1409ad470
namespace f4m_1409ad470 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14099f360();

void FUN_1409ad470(void)
{
    FUN_14099f360();
    return;
}
}   // namespace f4m_1409ad470

// @f4 0x1409ad480
namespace f4m_1409ad480 {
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
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    float r = arC1.fRadius + arC2.fRadius;
    if (r * r >= distSq) return true;
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    return CalculateDistanceSquared(arC1.Segment, arP2.Position) <= arC1.fRadius * arC1.fRadius;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    return CalculateDistanceSquared(arC2.Segment, arP1.Position) <= arC2.fRadius * arC2.fRadius;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    float r = arS1.fRadius + arC2.fRadius;
    if (r * r >= distSq) return true;
    return false;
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

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    Capsule cap(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius);
    return CheckIntersection<T1, Capsule>(arS1.mShape, cap);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Capsule>, Capsule>(const SweptShape<Capsule>& arS1, const Capsule& arS2) {
    Parallelogram para(arS1.mShape.Segment, arS1.Translation);
    float distSq = CalculateDistanceSquared(para, arS2.Segment);
    float r = arS1.mShape.fRadius + arS2.fRadius;
    if (r * r >= distSq) return true;
    return false;
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409ad480
template <>
bool CheckIntersectionDispatcher<SweptShape<Capsule>, SweptShape<Capsule> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Capsule>& s1 = static_cast<const SweptShape<Capsule>&>(arShape1);
    const SweptShape<Capsule>& s2 = static_cast<const SweptShape<Capsule>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Capsule> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Capsule>, Capsule>(rel, s2.mShape);
    }
    return CombatMathUtilities::CheckIntersection<SweptShape<Capsule>, SweptShape<Capsule> >(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1409ad480

// @f4 0x1409ad5a0
namespace f4m_1409ad5a0 {
extern "C" uint8_t DAT_145a5cfdc;

struct _1409ad5a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ad5a0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ad5a0_Vec3 pos;
};

struct _1409ad5a0_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409ad5a0_Vec3 pos;
};

struct _1409ad5a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ad5a0_InnerA inner;
};

struct _1409ad5a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ad5a0_InnerB inner;
};

struct _1409ad5a0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ad5a0_Vec3 pos;
};

extern "C" uint64_t FUN_1409adc30(_1409ad5a0_Query* q, const _1409ad5a0_InnerB* bInner);
extern "C" uint64_t FUN_14095d840(const _1409ad5a0_ShapeA* a, const _1409ad5a0_ShapeB* b);

inline bool IsPairFlagSet_1409ad5a0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ad5a0(const _1409ad5a0_ShapeA* a, const _1409ad5a0_ShapeB* b) {
    if (IsPairFlagSet_1409ad5a0(a->flags) && IsPairFlagSet_1409ad5a0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ad5a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ad5a0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409adc30(&q, &b->inner);
    }
    return FUN_14095d840(a, b);
}
}   // namespace f4m_1409ad5a0

// @f4 0x1409ad690
namespace f4m_1409ad690 {
extern "C" uint8_t DAT_145a5cfdc;

struct _1409ad690_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ad690_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ad690_Vec3 pos;
};

struct _1409ad690_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409ad690_Vec3 pos;
};

struct _1409ad690_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ad690_InnerA inner;
};

struct _1409ad690_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409ad690_InnerB inner;
};

struct _1409ad690_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ad690_Vec3 pos;
};

extern "C" uint64_t FUN_1409add20(_1409ad690_Query* q, const _1409ad690_InnerB* bInner);
extern "C" uint64_t FUN_14095dad0(const _1409ad690_ShapeA* a, const _1409ad690_ShapeB* b);

inline bool IsPairFlagSet_1409ad690(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ad690(const _1409ad690_ShapeA* a, const _1409ad690_ShapeB* b) {
    if (IsPairFlagSet_1409ad690(a->flags) && IsPairFlagSet_1409ad690(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ad690_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ad690_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409add20(&q, &b->inner);
    }
    return FUN_14095dad0(a, b);
}
}   // namespace f4m_1409ad690

// @f4 0x1409ad780
namespace f4m_1409ad780 {
extern "C" uint8_t DAT_145a5cfdc;

struct _1409ad780_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ad780_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ad780_Vec3 pos;
};

struct _1409ad780_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409ad780_Vec3 pos;
};

struct _1409ad780_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ad780_InnerA inner;
};

struct _1409ad780_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ad780_InnerB inner;
};

struct _1409ad780_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ad780_Vec3 pos;
};

extern "C" uint64_t FUN_1409ad480(_1409ad780_Query* q, const _1409ad780_InnerB* bInner);
extern "C" uint64_t FUN_14095dd60(const _1409ad780_ShapeA* a, const _1409ad780_ShapeB* b);

inline bool IsPairFlagSet_1409ad780(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ad780(const _1409ad780_ShapeA* a, const _1409ad780_ShapeB* b) {
    if (IsPairFlagSet_1409ad780(a->flags) && IsPairFlagSet_1409ad780(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ad780_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ad780_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409ad480(&q, &b->inner);
    }
    return FUN_14095dd60(a, b);
}
}   // namespace f4m_1409ad780

// @f4 0x1409ad870
namespace f4m_1409ad870 {
extern "C" uint8_t DAT_145a5cfdc;

struct _1409ad870_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ad870_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ad870_Vec3 pos;
};

struct _1409ad870_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409ad870_Vec3 pos;
};

struct _1409ad870_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ad870_InnerA inner;
};

struct _1409ad870_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ad870_InnerB inner;
};

struct _1409ad870_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ad870_Vec3 pos;
};

extern "C" uint64_t FUN_1409ade10(_1409ad870_Query* q, const _1409ad870_InnerB* bInner);
extern "C" uint64_t FUN_14095dff0(const _1409ad870_ShapeA* a, const _1409ad870_ShapeB* b);

inline bool IsPairFlagSet_1409ad870(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ad870(const _1409ad870_ShapeA* a, const _1409ad870_ShapeB* b) {
    if (IsPairFlagSet_1409ad870(a->flags) && IsPairFlagSet_1409ad870(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ad870_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ad870_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409ade10(&q, &b->inner);
    }
    return FUN_14095dff0(a, b);
}
}   // namespace f4m_1409ad870

// @f4 0x1409ad960
namespace f4m_1409ad960 {
extern "C" uint8_t DAT_145a5cfdc;

struct _1409ad960_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ad960_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ad960_Vec3 pos;
};

struct _1409ad960_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409ad960_Vec3 pos;
};

struct _1409ad960_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ad960_InnerA inner;
};

struct _1409ad960_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ad960_InnerB inner;
};

struct _1409ad960_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ad960_Vec3 pos;
};

extern "C" uint64_t FUN_1409adf00(_1409ad960_Query* q, const _1409ad960_InnerB* bInner);
extern "C" uint64_t FUN_14095e280(const _1409ad960_ShapeA* a, const _1409ad960_ShapeB* b);

inline bool IsPairFlagSet_1409ad960(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ad960(const _1409ad960_ShapeA* a, const _1409ad960_ShapeB* b) {
    if (IsPairFlagSet_1409ad960(a->flags) && IsPairFlagSet_1409ad960(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ad960_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ad960_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409adf00(&q, &b->inner);
    }
    return FUN_14095e280(a, b);
}
}   // namespace f4m_1409ad960

// @f4 0x1409ada50
namespace f4m_1409ada50 {
extern "C" uint8_t FUN_145a5cfdc;

struct _1409ada50_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ada50_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ada50_Vec3 pos;
};

struct _1409ada50_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409ada50_Vec3 pos;
};

struct _1409ada50_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ada50_InnerA inner;
};

struct _1409ada50_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ada50_InnerB inner;
};

struct _1409ada50_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ada50_Vec3 pos;
};

extern "C" uint64_t FUN_1409adff0(_1409ada50_Query* q, const _1409ada50_InnerB* bInner);
extern "C" uint64_t FUN_14095e510(const _1409ada50_ShapeA* a, const _1409ada50_ShapeB* b);

inline bool IsPairFlagSet_1409ada50(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ada50(const _1409ada50_ShapeA* a, const _1409ada50_ShapeB* b) {
    if (IsPairFlagSet_1409ada50(a->flags) && IsPairFlagSet_1409ada50(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ada50_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ada50_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = FUN_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409adff0(&q, &b->inner);
    }
    return FUN_14095e510(a, b);
}
}   // namespace f4m_1409ada50

// @f4 0x1409adb40
namespace f4m_1409adb40 {
extern "C" uint8_t FUN_145a5cfdc;

struct _1409adb40_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409adb40_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409adb40_Vec3 pos;
};

struct _1409adb40_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409adb40_Vec3 pos;
};

struct _1409adb40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409adb40_InnerA inner;
};

struct _1409adb40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409adb40_InnerB inner;
};

struct _1409adb40_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409adb40_Vec3 pos;
};

extern "C" uint64_t FUN_1409ae0e0(_1409adb40_Query* q, const _1409adb40_InnerB* bInner);
extern "C" uint64_t FUN_14095e7a0(const _1409adb40_ShapeA* a, const _1409adb40_ShapeB* b);

inline bool IsPairFlagSet_1409adb40(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409adb40(const _1409adb40_ShapeA* a, const _1409adb40_ShapeB* b) {
    if (IsPairFlagSet_1409adb40(a->flags) && IsPairFlagSet_1409adb40(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409adb40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409adb40_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = FUN_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409ae0e0(&q, &b->inner);
    }
    return FUN_14095e7a0(a, b);
}
}   // namespace f4m_1409adb40

// @f4 0x1409adc30
namespace f4m_1409adc30 {
extern "C" uint8_t DAT_145a5cfdc;

struct _1409adc30_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409adc30_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409adc30_Vec3 pos;
};

struct _1409adc30_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409adc30_Vec3 pos;
};

struct _1409adc30_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409adc30_InnerA inner;
};

struct _1409adc30_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409adc30_InnerB inner;
};

struct _1409adc30_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409adc30_Vec3 pos;
};

extern "C" uint64_t FUN_14095f700(_1409adc30_Query* q, const _1409adc30_InnerB* bInner);
extern "C" uint64_t FUN_14095ea30(const _1409adc30_ShapeA* a, const _1409adc30_ShapeB* b);

inline bool IsPairFlagSet_1409adc30(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409adc30(const _1409adc30_ShapeA* a, const _1409adc30_ShapeB* b) {
    if (IsPairFlagSet_1409adc30(a->flags) && IsPairFlagSet_1409adc30(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409adc30_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409adc30_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14095f700(&q, &b->inner);
    }
    return FUN_14095ea30(a, b);
}
}   // namespace f4m_1409adc30

// @f4 0x1409add20
namespace f4m_1409add20 {
extern "C" uint8_t DAT_145a5cfdc;

struct _1409add20_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409add20_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409add20_Vec3 pos;
};

struct _1409add20_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _1409add20_Vec3 pos;
};

struct _1409add20_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409add20_InnerA inner;
};

struct _1409add20_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409add20_InnerB inner;
};

struct _1409add20_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409add20_Vec3 pos;
};

extern "C" uint64_t FUN_14095f990(_1409add20_Query* q, const _1409add20_InnerB* bInner);
extern "C" uint64_t FUN_14095ecc0(const _1409add20_ShapeA* a, const _1409add20_ShapeB* b);

inline bool IsPairFlagSet_1409add20(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409add20(const _1409add20_ShapeA* a, const _1409add20_ShapeB* b) {
    if (IsPairFlagSet_1409add20(a->flags) && IsPairFlagSet_1409add20(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409add20_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409add20_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14095f990(&q, &b->inner);
    }
    return FUN_14095ecc0(a, b);
}
}   // namespace f4m_1409add20

// @f4 0x1409ade10
namespace f4m_1409ade10 {
extern "C" uint8_t DAT_145a5cfdc;

struct _1409ade10_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ade10_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ade10_Vec3 pos;
};

struct _1409ade10_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _1409ade10_Vec3 pos;
};

struct _1409ade10_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ade10_InnerA inner;
};

struct _1409ade10_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ade10_InnerB inner;
};

struct _1409ade10_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ade10_Vec3 pos;
};

extern "C" uint64_t FUN_14095feb0(_1409ade10_Query* q, const _1409ade10_InnerB* bInner);
extern "C" uint64_t FUN_14095ef50(const _1409ade10_ShapeA* a, const _1409ade10_ShapeB* b);

inline bool IsPairFlagSet_1409ade10(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ade10(const _1409ade10_ShapeA* a, const _1409ade10_ShapeB* b) {
    if (IsPairFlagSet_1409ade10(a->flags) && IsPairFlagSet_1409ade10(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ade10_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ade10_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14095feb0(&q, &b->inner);
    }
    return FUN_14095ef50(a, b);
}
}   // namespace f4m_1409ade10

// @f4 0x1409adf00
namespace f4m_1409adf00 {
extern "C" uint8_t DAT_145a5cfdc;

struct _1409adf00_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409adf00_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409adf00_Vec3 pos;
};

struct _1409adf00_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409adf00_Vec3 pos;
};

struct _1409adf00_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409adf00_InnerA inner;
};

struct _1409adf00_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409adf00_InnerB inner;
};

struct _1409adf00_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409adf00_Vec3 pos;
};

extern "C" uint64_t FUN_140960140(_1409adf00_Query* q, const _1409adf00_InnerB* bInner);
extern "C" uint64_t FUN_14095f1e0(const _1409adf00_ShapeA* a, const _1409adf00_ShapeB* b);

inline bool IsPairFlagSet_1409adf00(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409adf00(const _1409adf00_ShapeA* a, const _1409adf00_ShapeB* b) {
    if (IsPairFlagSet_1409adf00(a->flags) && IsPairFlagSet_1409adf00(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409adf00_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409adf00_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140960140(&q, &b->inner);
    }
    return FUN_14095f1e0(a, b);
}
}   // namespace f4m_1409adf00

// @f4 0x1409adff0
namespace f4m_1409adff0 {
extern "C" uint8_t FUN_145a5cfdc;

struct _1409adff0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409adff0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409adff0_Vec3 pos;
};

struct _1409adff0_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409adff0_Vec3 pos;
};

struct _1409adff0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409adff0_InnerA inner;
};

struct _1409adff0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409adff0_InnerB inner;
};

struct _1409adff0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409adff0_Vec3 pos;
};

extern "C" uint64_t FUN_1409603d0(_1409adff0_Query* q, const _1409adff0_InnerB* bInner);
extern "C" uint64_t FUN_14095f470(const _1409adff0_ShapeA* a, const _1409adff0_ShapeB* b);

inline bool IsPairFlagSet_1409adff0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409adff0(const _1409adff0_ShapeA* a, const _1409adff0_ShapeB* b) {
    if (IsPairFlagSet_1409adff0(a->flags) && IsPairFlagSet_1409adff0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409adff0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409adff0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = FUN_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409603d0(&q, &b->inner);
    }
    return FUN_14095f470(a, b);
}
}   // namespace f4m_1409adff0
