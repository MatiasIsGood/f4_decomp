// src/f4staging/f4blk_140990000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x140998040
namespace f4m_140998040 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408ee6b0();

void FUN_140998040(void)
{
    FUN_1408ee6b0();
    return;
}
}   // namespace f4m_140998040

// @f4 0x140998050
namespace f4m_140998050 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408eebc0();

void FUN_140998050(void)
{
    FUN_1408eebc0();
    return;
}
}   // namespace f4m_140998050

// @f4 0x140998060
namespace f4m_140998060 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408ef0c0();

void FUN_140998060(void)
{
    FUN_1408ef0c0();
    return;
}
}   // namespace f4m_140998060

// @f4 0x140998070
namespace f4m_140998070 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408ef6a0();

void FUN_140998070(void)
{
    FUN_1408ef6a0();
    return;
}
}   // namespace f4m_140998070

// @f4 0x140998080
namespace f4m_140998080 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408efba0();

void FUN_140998080(void)
{
    FUN_1408efba0();
    return;
}
}   // namespace f4m_140998080

// @f4 0x140998090
namespace f4m_140998090 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408f00a0();

void FUN_140998090(void)
{
    FUN_1408f00a0();
    return;
}
}   // namespace f4m_140998090

// @f4 0x1409980a0
namespace f4m_1409980a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098ab50();

void FUN_1409980a0(void)
{
    FUN_14098ab50();
    return;
}
}   // namespace f4m_1409980a0

// @f4 0x1409980b0
namespace f4m_1409980b0 {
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

void FUN_1408f34d0(QueryShape* a_shape, QueryTarget70Part* a_target, QueryShape* a_source);
void FUN_1408f04b0(QueryShape* a_shape, QueryTarget70* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408f04b0.
void FUN_1409980b0(QueryShape* a_shape, QueryTarget70* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_1408f34d0(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408f04b0(a_shape, a_target);
	}
}
}   // namespace f4m_1409980b0

// @f4 0x1409981c0
namespace f4m_1409981c0 {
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
struct QueryTarget30Part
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
	int m_unk28;  // 2C in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x30.
struct QueryTarget30
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget30Part m_part;  // 04
	NiPoint3 m_position;     // 30

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_140998930(QueryShape* a_shape, QueryTarget30Part* a_target, QueryShape* a_source);
void FUN_1408f0820(QueryShape* a_shape, QueryTarget30* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408f0820.
void FUN_1409981c0(QueryShape* a_shape, QueryTarget30* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_140998930(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408f0820(a_shape, a_target);
	}
}
}   // namespace f4m_1409981c0

// @f4 0x1409983e0
namespace f4m_1409983e0 {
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
struct QueryTarget38Part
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
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
	int m_unk30;  // 34 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x38.
struct QueryTarget38
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget38Part m_part;  // 04
	NiPoint3 m_position;     // 38

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_140998a40(QueryShape* a_shape, QueryTarget38Part* a_target, QueryShape* a_source);
void FUN_1408f0f00(QueryShape* a_shape, QueryTarget38* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408f0f00.
void FUN_1409983e0(QueryShape* a_shape, QueryTarget38* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_140998a40(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408f0f00(a_shape, a_target);
	}
}
}   // namespace f4m_1409983e0

// @f4 0x1409984f0
namespace f4m_1409984f0 {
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
struct QueryTarget3CPart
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
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
	int m_unk30;  // 34 in the target
	int m_unk34;  // 38 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x3C.
struct QueryTarget3C
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget3CPart m_part;  // 04
	NiPoint3 m_position;     // 3C

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_140998b50(QueryShape* a_shape, QueryTarget3CPart* a_target, QueryShape* a_source);
void FUN_1408f1270(QueryShape* a_shape, QueryTarget3C* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408f1270.
void FUN_1409984f0(QueryShape* a_shape, QueryTarget3C* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_140998b50(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408f1270(a_shape, a_target);
	}
}
}   // namespace f4m_1409984f0

// @f4 0x140998600
namespace f4m_140998600 {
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
struct QueryTarget34Part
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
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x34.
struct QueryTarget34
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget34Part m_part;  // 04
	NiPoint3 m_position;     // 34

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_140998c60(QueryShape* a_shape, QueryTarget34Part* a_target, QueryShape* a_source);
void FUN_1408f15e0(QueryShape* a_shape, QueryTarget34* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408f15e0.
void FUN_140998600(QueryShape* a_shape, QueryTarget34* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_140998c60(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408f15e0(a_shape, a_target);
	}
}
}   // namespace f4m_140998600

// @f4 0x140998710
namespace f4m_140998710 {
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

void FUN_140998d70(QueryShape* a_shape, QueryTarget24Part* a_target, QueryShape* a_source);
void FUN_1408f1950(QueryShape* a_shape, QueryTarget24* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408f1950.
void FUN_140998710(QueryShape* a_shape, QueryTarget24* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_140998d70(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408f1950(a_shape, a_target);
	}
}
}   // namespace f4m_140998710

// @f4 0x140998820
namespace f4m_140998820 {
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

void FUN_140998e80(QueryShape* a_shape, QueryTarget28Part* a_target, QueryShape* a_source);
void FUN_1408f1cc0(QueryShape* a_shape, QueryTarget28* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408f1cc0.
void FUN_140998820(QueryShape* a_shape, QueryTarget28* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_140998e80(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408f1cc0(a_shape, a_target);
	}
}
}   // namespace f4m_140998820

// @f4 0x140998930
namespace f4m_140998930 {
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

// The part of the target handed on to the query.
struct QueryTargetPart
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08
	int m_unk08;  // 0C
	int m_unk0C;  // 10
	int m_unk10;  // 14
	int m_unk14;  // 18
	int m_unk18;  // 1C
};

// The target: flag bits at +3, the part at +4, its position at +0x20.
struct QueryTarget
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTargetPart m_part;  // 04
	NiPoint3 m_position;     // 20

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_1408f3160(QueryShape* a_shape, QueryTargetPart* a_target, QueryShape* a_source);
void FUN_1408f2030(QueryShape* a_shape, QueryTarget* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408f2030.
void FUN_140998930(QueryShape* a_shape, QueryTarget* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_1408f3160(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408f2030(a_shape, a_target);
	}
}
}   // namespace f4m_140998930

// @f4 0x140998a40
namespace f4m_140998a40 {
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

void FUN_1408f3840(QueryShape* a_shape, QueryTarget28Part* a_target, QueryShape* a_source);
void FUN_1408f23a0(QueryShape* a_shape, QueryTarget28* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408f23a0.
void FUN_140998a40(QueryShape* a_shape, QueryTarget28* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_1408f3840(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408f23a0(a_shape, a_target);
	}
}
}   // namespace f4m_140998a40

// @f4 0x140998b50
namespace f4m_140998b50 {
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

void FUN_1408f3bb0(QueryShape* a_shape, QueryTarget2CPart* a_target, QueryShape* a_source);
void FUN_1408f2710(QueryShape* a_shape, QueryTarget2C* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408f2710.
void FUN_140998b50(QueryShape* a_shape, QueryTarget2C* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_1408f3bb0(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408f2710(a_shape, a_target);
	}
}
}   // namespace f4m_140998b50

// @f4 0x140998c60
namespace f4m_140998c60 {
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

void FUN_1408f3f20(QueryShape* a_shape, QueryTarget24Part* a_target, QueryShape* a_source);
void FUN_1408f2a80(QueryShape* a_shape, QueryTarget24* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408f2a80.
void FUN_140998c60(QueryShape* a_shape, QueryTarget24* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_1408f3f20(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408f2a80(a_shape, a_target);
	}
}
}   // namespace f4m_140998c60

// @f4 0x140998d70
namespace f4m_140998d70 {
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

void FUN_1408f4290(QueryShape* a_shape, QueryTarget14Part* a_target, QueryShape* a_source);
void FUN_1408f2df0(QueryShape* a_shape, QueryTarget14* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408f2df0.
void FUN_140998d70(QueryShape* a_shape, QueryTarget14* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_1408f4290(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408f2df0(a_shape, a_target);
	}
}
}   // namespace f4m_140998d70

// @f4 0x140998e80
namespace f4m_140998e80 {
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

void FUN_14098ad70(QueryShape* a_shape, QueryTarget18Part* a_target, QueryShape* a_source);
void FUN_14098e310(QueryShape* a_shape, QueryTarget18* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_14098e310.
void FUN_140998e80(QueryShape* a_shape, QueryTarget18* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_14098ad70(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_14098e310(a_shape, a_target);
	}
}
}   // namespace f4m_140998e80

// @f4 0x140998f90
namespace f4m_140998f90 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408f3160();

void FUN_140998f90(void)
{
    FUN_1408f3160();
    return;
}
}   // namespace f4m_140998f90

// @f4 0x140998fa0
namespace f4m_140998fa0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408f34d0();

void FUN_140998fa0(void)
{
    FUN_1408f34d0();
    return;
}
}   // namespace f4m_140998fa0

// @f4 0x140998fb0
namespace f4m_140998fb0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408f3840();

void FUN_140998fb0(void)
{
    FUN_1408f3840();
    return;
}
}   // namespace f4m_140998fb0

// @f4 0x140998fc0
namespace f4m_140998fc0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408f3bb0();

void FUN_140998fc0(void)
{
    FUN_1408f3bb0();
    return;
}
}   // namespace f4m_140998fc0

// @f4 0x140998fd0
namespace f4m_140998fd0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408f3f20();

void FUN_140998fd0(void)
{
    FUN_1408f3f20();
    return;
}
}   // namespace f4m_140998fd0

// @f4 0x140998fe0
namespace f4m_140998fe0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408f4290();

void FUN_140998fe0(void)
{
    FUN_1408f4290();
    return;
}
}   // namespace f4m_140998fe0

// @f4 0x140998ff0
namespace f4m_140998ff0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098ad70();

void FUN_140998ff0(void)
{
    FUN_14098ad70();
    return;
}
}   // namespace f4m_140998ff0
