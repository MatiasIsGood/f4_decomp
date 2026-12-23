// src/f4staging/f4blk_140990000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x140992110
namespace f4m_140992110 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
};

struct NiMatrix3 {
    __m128 rows[3];
    NiMatrix3(const NiMatrix3& m) {
        rows[0] = m.rows[0];
        rows[1] = m.rows[1];
        rows[2] = m.rows[2];
    }
};

extern unsigned char DAT_145a5cfd4;

namespace CombatMathUtilities {
struct ShapeFlags {
    unsigned char flag0 : 1;
    unsigned char moving : 1;
    unsigned char remaining : 6;

    ShapeFlags() : flag0(0), moving(0), remaining(0) {}
};
static_assert(sizeof(ShapeFlags) == 1, "Shape flags occupy one byte");

class Shape {
public:
    unsigned short index;
    unsigned char type;
    ShapeFlags flags;

    Shape(unsigned char shapeType) : index(0), type(shapeType), flags() {}
    bool HasFlag(unsigned bit) const {
        const char packed = *reinterpret_cast<const char*>(&flags);
        return ((static_cast<unsigned>(packed) >> bit) & 1) != 0;
    }
    void SetMoving(bool enabled) { flags.moving = enabled; }
};

class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};

class Point : public Shape {
public:
    NiPoint3 Position;
};

template<class T> class SweptShape : public Shape {
public:
    T shape;
    NiPoint3 sweep;
    SweptShape(const T& shape, const NiPoint3& sweep, bool abMoving = false);
};

template<>
inline SweptShape<SweptShape<Box> >::SweptShape(
    const SweptShape<Box>& baseShape, const NiPoint3& translation, bool abMoving)
    : Shape(DAT_145a5cfd4), shape(baseShape), sweep(translation)
{
    SetMoving(abMoving);
}

template<class S1, class S2> class CalculateDistanceDispatcher {
public:
    static float CalculateDistance(const Shape& arShape1, const Shape& arShape2);
};
typedef SweptShape<SweptShape<Box> > SweptBox2;
typedef SweptShape<SweptShape<Point> > SweptPoint2;
}

extern float FUN_140992a40(const CombatMathUtilities::Shape&, const CombatMathUtilities::Shape&);
extern float FUN_1408d3ba0(const CombatMathUtilities::SweptBox2&, const CombatMathUtilities::SweptPoint2&);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140992110
float CalculateDistanceDispatcher<SweptBox2, SweptPoint2>::CalculateDistance(const Shape& arShape1, const Shape& arShape2)
{
    const SweptBox2& box = static_cast<const SweptBox2&>(arShape1);
    const SweptPoint2& point = static_cast<const SweptPoint2&>(arShape2);
    if (box.HasFlag(1) && point.HasFlag(1)) {
        SweptBox2 relative(box.shape, box.sweep - point.sweep);
        return FUN_140992a40(relative, point.shape);
    }
    return FUN_1408d3ba0(box, point);
}
}
}   // namespace f4m_140992110

// @f4 0x140992260
namespace f4m_140992260 {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char DAT_145a5cfd4;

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

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(DAT_145a5cfd4), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget28Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x28.
struct QueryTarget28
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget28Part m_part;  // 04
	NiPoint3 m_position;     // 28

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_140992b90(QueryShape90* a_shape, QueryTarget28Part* a_target, QueryShape90* a_source);
void FUN_1408d3f10(QueryShape90* a_shape, QueryTarget28* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408d3f10.
void FUN_140992260(QueryShape90* a_shape, QueryTarget28* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_140992b90(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408d3f10(a_shape, a_target);
	}
}
}   // namespace f4m_140992260

// @f4 0x1409923b0
namespace f4m_1409923b0 {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char DAT_145a5cfd4;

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

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(DAT_145a5cfd4), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget20Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x20.
struct QueryTarget20
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget20Part m_part;  // 04
	NiPoint3 m_position;     // 20

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_1408d5720(QueryShape90* a_shape, QueryTarget20Part* a_target, QueryShape90* a_source);
void FUN_1408d4280(QueryShape90* a_shape, QueryTarget20* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408d4280.
void FUN_1409923b0(QueryShape90* a_shape, QueryTarget20* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_1408d5720(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408d4280(a_shape, a_target);
	}
}
}   // namespace f4m_1409923b0

// @f4 0x140992500
namespace f4m_140992500 {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char DAT_145a5cfd4;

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

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(DAT_145a5cfd4), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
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

void FUN_1408d5a90(QueryShape90* a_shape, QueryTarget70Part* a_target, QueryShape90* a_source);
void FUN_1408d45f0(QueryShape90* a_shape, QueryTarget70* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408d45f0.
void FUN_140992500(QueryShape90* a_shape, QueryTarget70* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_1408d5a90(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408d45f0(a_shape, a_target);
	}
}
}   // namespace f4m_140992500

// @f4 0x140992650
namespace f4m_140992650 {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char DAT_145a5cfd4;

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

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(DAT_145a5cfd4), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget28Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x28.
struct QueryTarget28
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget28Part m_part;  // 04
	NiPoint3 m_position;     // 28

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_1408d5e00(QueryShape90* a_shape, QueryTarget28Part* a_target, QueryShape90* a_source);
void FUN_1408d4960(QueryShape90* a_shape, QueryTarget28* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408d4960.
void FUN_140992650(QueryShape90* a_shape, QueryTarget28* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_1408d5e00(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408d4960(a_shape, a_target);
	}
}
}   // namespace f4m_140992650

// @f4 0x1409927a0
namespace f4m_1409927a0 {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char DAT_145a5cfd4;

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

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(DAT_145a5cfd4), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget2CPart
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x2C.
struct QueryTarget2C
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget2CPart m_part;  // 04
	NiPoint3 m_position;     // 2C

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_1408d6170(QueryShape90* a_shape, QueryTarget2CPart* a_target, QueryShape90* a_source);
void FUN_1408d4cd0(QueryShape90* a_shape, QueryTarget2C* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408d4cd0.
void FUN_1409927a0(QueryShape90* a_shape, QueryTarget2C* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_1408d6170(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408d4cd0(a_shape, a_target);
	}
}
}   // namespace f4m_1409927a0

// @f4 0x1409928f0
namespace f4m_1409928f0 {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char DAT_145a5cfd4;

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

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(DAT_145a5cfd4), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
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

void FUN_1408d64e0(QueryShape90* a_shape, QueryTarget24Part* a_target, QueryShape90* a_source);
void FUN_1408d5040(QueryShape90* a_shape, QueryTarget24* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408d5040.
void FUN_1409928f0(QueryShape90* a_shape, QueryTarget24* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_1408d64e0(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408d5040(a_shape, a_target);
	}
}
}   // namespace f4m_1409928f0

// @f4 0x140992a40
namespace f4m_140992a40 {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char DAT_145a5cfd4;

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

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(DAT_145a5cfd4), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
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

void FUN_1408d6850(QueryShape90* a_shape, QueryTarget14Part* a_target, QueryShape90* a_source);
void FUN_1408d53b0(QueryShape90* a_shape, QueryTarget14* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408d53b0.
void FUN_140992a40(QueryShape90* a_shape, QueryTarget14* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_1408d6850(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408d53b0(a_shape, a_target);
	}
}
}   // namespace f4m_140992a40

// @f4 0x140992b90
namespace f4m_140992b90 {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char DAT_145a5cfd4;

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

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(DAT_145a5cfd4), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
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

void FUN_140989e90(QueryShape90* a_shape, QueryTarget18Part* a_target, QueryShape90* a_source);
void FUN_14098d5f0(QueryShape90* a_shape, QueryTarget18* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_14098d5f0.
void FUN_140992b90(QueryShape90* a_shape, QueryTarget18* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_140989e90(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_14098d5f0(a_shape, a_target);
	}
}
}   // namespace f4m_140992b90

// @f4 0x140992ce0
namespace f4m_140992ce0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408d5720();

void FUN_140992ce0(void)
{
    FUN_1408d5720();
    return;
}
}   // namespace f4m_140992ce0

// @f4 0x140992cf0
namespace f4m_140992cf0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408d5a90();

void FUN_140992cf0(void)
{
    FUN_1408d5a90();
    return;
}
}   // namespace f4m_140992cf0

// @f4 0x140992d00
namespace f4m_140992d00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408d5e00();

void FUN_140992d00(void)
{
    FUN_1408d5e00();
    return;
}
}   // namespace f4m_140992d00

// @f4 0x140992d10
namespace f4m_140992d10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408d6170();

void FUN_140992d10(void)
{
    FUN_1408d6170();
    return;
}
}   // namespace f4m_140992d10

// @f4 0x140992d20
namespace f4m_140992d20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408d64e0();

void FUN_140992d20(void)
{
    FUN_1408d64e0();
    return;
}
}   // namespace f4m_140992d20

// @f4 0x140992d30
namespace f4m_140992d30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408d6850();

void FUN_140992d30(void)
{
    FUN_1408d6850();
    return;
}
}   // namespace f4m_140992d30

// @f4 0x140992d40
namespace f4m_140992d40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140989e90();

void FUN_140992d40(void)
{
    FUN_140989e90();
    return;
}
}   // namespace f4m_140992d40

// @f4 0x140992d50
namespace f4m_140992d50 {
extern "C" uint8_t DAT_145a5cff4;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff4) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[13];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408d6bc0(ShapeBound* a, BoundTarget* b);
bool FUN_1409936f0(ShapeBound* a, float* b);

bool FUN_140992d50(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409936f0(&local, other->body);
    }
    return FUN_1408d6bc0(self, other);
}
}   // namespace f4m_140992d50

// @f4 0x140992e60
namespace f4m_140992e60 {
extern "C" uint8_t DAT_145a5cff4;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff4) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[11];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408d6f30(ShapeBound* a, BoundTarget* b);
bool FUN_1409934d0(ShapeBound* a, float* b);

bool FUN_140992e60(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409934d0(&local, other->body);
    }
    return FUN_1408d6f30(self, other);
}
}   // namespace f4m_140992e60

// @f4 0x140992f70
namespace f4m_140992f70 {
extern "C" uint8_t DAT_145a5cff4;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5cff4) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    uint32_t head[3];
    float body[32];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1408d72a0(ShapeBound* a, BoundTarget* b);
bool FUN_1409935e0(ShapeBound* a, float* b);

bool FUN_140992f70(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409935e0(&local, other->body);
    }
    return FUN_1408d72a0(self, other);
}
}   // namespace f4m_140992f70
