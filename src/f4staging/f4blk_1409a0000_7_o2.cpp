// src/f4staging/f4blk_1409a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1409a7010
namespace f4m_1409a7010 {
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

void FUN_14099e360(QueryShape90* a_shape, QueryTarget18Part* a_target, QueryShape90* a_source);
void FUN_1409a1b30(QueryShape90* a_shape, QueryTarget18* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1409a1b30.
void FUN_1409a7010(QueryShape90* a_shape, QueryTarget18* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_14099e360(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1409a1b30(a_shape, a_target);
	}
}
}   // namespace f4m_1409a7010

// @f4 0x1409a7160
namespace f4m_1409a7160 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140945de0();

void FUN_1409a7160(void)
{
    FUN_140945de0();
    return;
}
}   // namespace f4m_1409a7160

// @f4 0x1409a7170
namespace f4m_1409a7170 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140946070();

void FUN_1409a7170(void)
{
    FUN_140946070();
    return;
}
}   // namespace f4m_1409a7170

// @f4 0x1409a7180
namespace f4m_1409a7180 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140946300();

void FUN_1409a7180(void)
{
    FUN_140946300();
    return;
}
}   // namespace f4m_1409a7180

// @f4 0x1409a7190
namespace f4m_1409a7190 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140946590();

void FUN_1409a7190(void)
{
    FUN_140946590();
    return;
}
}   // namespace f4m_1409a7190

// @f4 0x1409a71a0
namespace f4m_1409a71a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140946820();

void FUN_1409a71a0(void)
{
    FUN_140946820();
    return;
}
}   // namespace f4m_1409a71a0

// @f4 0x1409a71b0
namespace f4m_1409a71b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140946ab0();

void FUN_1409a71b0(void)
{
    FUN_140946ab0();
    return;
}
}   // namespace f4m_1409a71b0

// @f4 0x1409a71c0
namespace f4m_1409a71c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14099e360();

void FUN_1409a71c0(void)
{
    FUN_14099e360();
    return;
}
}   // namespace f4m_1409a71c0

// @f4 0x1409a71d0
namespace f4m_1409a71d0 {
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

bool FUN_140946d40(ShapeBound* a, BoundTarget* b);
bool FUN_1409a7b70(ShapeBound* a, float* b);

bool FUN_1409a71d0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409a7b70(&local, other->body);
    }
    return FUN_140946d40(self, other);
}
}   // namespace f4m_1409a71d0

// @f4 0x1409a72e0
namespace f4m_1409a72e0 {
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

bool FUN_140946fd0(ShapeBound* a, BoundTarget* b);
bool FUN_1409a7950(ShapeBound* a, float* b);

bool FUN_1409a72e0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409a7950(&local, other->body);
    }
    return FUN_140946fd0(self, other);
}
}   // namespace f4m_1409a72e0

// @f4 0x1409a73f0
namespace f4m_1409a73f0 {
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

bool FUN_140947260(ShapeBound* a, BoundTarget* b);
bool FUN_1409a7a60(ShapeBound* a, float* b);

bool FUN_1409a73f0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409a7a60(&local, other->body);
    }
    return FUN_140947260(self, other);
}
}   // namespace f4m_1409a73f0

// @f4 0x1409a7510
namespace f4m_1409a7510 {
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
    float body[14];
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

bool FUN_1409474f0(ShapeBound* a, BoundTarget* b);
bool FUN_1409a7c80(ShapeBound* a, float* b);

bool FUN_1409a7510(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409a7c80(&local, other->body);
    }
    return FUN_1409474f0(self, other);
}
}   // namespace f4m_1409a7510

// @f4 0x1409a7620
namespace f4m_1409a7620 {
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
    float body[12];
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

bool FUN_140947780(ShapeBound* a, BoundTarget* b);
bool FUN_1409a7d90(ShapeBound* a, float* b);

bool FUN_1409a7620(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409a7d90(&local, other->body);
    }
    return FUN_140947780(self, other);
}
}   // namespace f4m_1409a7620

// @f4 0x1409a7730
namespace f4m_1409a7730 {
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
    float body[8];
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

bool FUN_140947a10(ShapeBound* a, BoundTarget* b);
bool FUN_1409a7ea0(ShapeBound* a, float* b);

bool FUN_1409a7730(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409a7ea0(&local, other->body);
    }
    return FUN_140947a10(self, other);
}
}   // namespace f4m_1409a7730

// @f4 0x1409a7840
namespace f4m_1409a7840 {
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
    float body[9];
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

bool FUN_140947ca0(ShapeBound* a, BoundTarget* b);
bool FUN_1409a7fb0(ShapeBound* a, float* b);

bool FUN_1409a7840(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409a7fb0(&local, other->body);
    }
    return FUN_140947ca0(self, other);
}
}   // namespace f4m_1409a7840

// @f4 0x1409a7950
namespace f4m_1409a7950 {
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
    float body[7];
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

bool FUN_140947f30(ShapeBound* a, BoundTarget* b);
bool FUN_140948e90(ShapeBound* a, float* b);

bool FUN_1409a7950(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_140948e90(&local, other->body);
    }
    return FUN_140947f30(self, other);
}
}   // namespace f4m_1409a7950

// @f4 0x1409a7a60
namespace f4m_1409a7a60 {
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
    float head[3];
    float body[24];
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

bool FUN_1409481c0(ShapeBound* a, BoundTarget* b);
bool FUN_140949120(ShapeBound* a, float* b);

bool FUN_1409a7a60(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_140949120(&local, other->body);
    }
    return FUN_1409481c0(self, other);
}
}   // namespace f4m_1409a7a60

// @f4 0x1409a7b70
namespace f4m_1409a7b70 {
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
    float body[9];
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

bool FUN_140948450(ShapeBound* a, BoundTarget* b);
bool FUN_1409493b0(ShapeBound* a, float* b);

bool FUN_1409a7b70(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409493b0(&local, other->body);
    }
    return FUN_140948450(self, other);
}
}   // namespace f4m_1409a7b70

// @f4 0x1409a7c80
namespace f4m_1409a7c80 {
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
    float body[10];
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

bool FUN_1409486e0(ShapeBound* a, BoundTarget* b);
bool FUN_140949640(ShapeBound* a, float* b);

bool FUN_1409a7c80(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_140949640(&local, other->body);
    }
    return FUN_1409486e0(self, other);
}
}   // namespace f4m_1409a7c80

// @f4 0x1409a7d90
namespace f4m_1409a7d90 {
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
    float body[8];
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

bool FUN_140948970(ShapeBound* a, BoundTarget* b);
bool FUN_1409498d0(ShapeBound* a, float* b);

bool FUN_1409a7d90(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409498d0(&local, other->body);
    }
    return FUN_140948970(self, other);
}
}   // namespace f4m_1409a7d90

// @f4 0x1409a7ea0
namespace f4m_1409a7ea0 {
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
    float body[4];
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

bool FUN_140948c00(ShapeBound* a, BoundTarget* b);
bool FUN_140949b60(ShapeBound* a, float* b);

bool FUN_1409a7ea0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_140949b60(&local, other->body);
    }
    return FUN_140948c00(self, other);
}
}   // namespace f4m_1409a7ea0

// @f4 0x1409a7fb0
namespace f4m_1409a7fb0 {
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
    float body[5];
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

bool FUN_1409a1d10(ShapeBound* a, BoundTarget* b);
bool FUN_14099e580(ShapeBound* a, float* b);

bool FUN_1409a7fb0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_14099e580(&local, other->body);
    }
    return FUN_1409a1d10(self, other);
}
}   // namespace f4m_1409a7fb0
