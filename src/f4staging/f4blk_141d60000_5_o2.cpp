// src/f4staging/f4blk_141d60000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>

// @f4 0x141d65860
namespace f4m_141d65860 {
extern "C" void FUN_141d66270(void* self, void* a, uint8_t b);

struct Cls_141d65860 {
    float unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    void* unk08;
    uint8_t unk10[0x600];
    uint8_t unk610[0xC0];
};

extern "C" Cls_141d65860* FUN_141d65860(Cls_141d65860* self, void* a, uint8_t b)
{
    self->unk00 = 3.402823466e38f;
    self->unk04 = b;
    self->unk05 = 0;
    self->unk06 = 0;
    self->unk08 = a;
    uint8_t* rdi = self->unk610;
    void* rbx = a;
    uint64_t ebp = 0x10;
    do {
        uint8_t r8b = self->unk04;
        FUN_141d66270(rdi, rbx, r8b);
        rbx = static_cast<uint8_t*>(rbx) + 0x10;
        rdi += 0xC;
        --ebp;
    } while (ebp != 0);
    return self;
}
}   // namespace f4m_141d65860

// @f4 0x141d65a00
namespace f4m_141d65a00 {
uintptr_t FUN_141d65a00(uintptr_t value, uint64_t count)
{
    switch (count)
    {
    case 0:
        return value;
    case 1:
        return value + 1;
    case 2:
        return value + 2;
    case 3:
        return value + 3;
    default:
        return value;
    }
}
}   // namespace f4m_141d65a00

// @f4 0x141d65a30
namespace f4m_141d65a30 {
uintptr_t FUN_141d65a30(uintptr_t value, uint64_t count)
{
    switch (count)
    {
    case 0:
        return value;
    case 1:
        return value + 1;
    case 2:
        return value + 2;
    case 3:
        return value + 3;
    default:
        return value;
    }
}
}   // namespace f4m_141d65a30

// @f4 0x141d65a60
namespace f4m_141d65a60 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4 FUN_141d65a60(float factor) const;
};

Vector4 Vector4::FUN_141d65a60(float factor) const
{
    Vector4 product = {
        factor * x,
        factor * y,
        factor * z,
        factor * w
    };
    return product;
}
}   // namespace f4m_141d65a60

// @f4 0x141d65aa0
namespace f4m_141d65aa0 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

struct V4_141d65aa0 { float x, y, z, w; float FUN_141d65aa0(const V4_141d65aa0& o) const; };
float V4_141d65aa0::FUN_141d65aa0(const V4_141d65aa0& o) const
{
    return x * o.x + y * o.y + z * o.z + w * o.w;
}
}   // namespace f4m_141d65aa0

// @f4 0x141d65ae0
namespace f4m_141d65ae0 {
struct Float4_141d65ae0 { float x, y, z, w; Float4_141d65ae0(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {} Float4_141d65ae0 operator-(const Float4_141d65ae0& o) const; };
Float4_141d65ae0 Float4_141d65ae0::operator-(const Float4_141d65ae0& o) const { return Float4_141d65ae0(x - o.x, y - o.y, z - o.z, w - o.w); }
}   // namespace f4m_141d65ae0

// @f4 0x141d65b30
namespace f4m_141d65b30 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4 FUN_141d65b30(const Vector4& right) const;
};

Vector4 Vector4::FUN_141d65b30(const Vector4& right) const
{
    Vector4 sum = {
        right.x + x,
        right.y + y,
        right.z + z,
        right.w + w
    };
    return sum;
}
}   // namespace f4m_141d65b30

// @f4 0x141d65b80
namespace f4m_141d65b80 {
struct Vec4_FUN_141d65b80 {
    float x, y, z, w;
};

Vec4_FUN_141d65b80* FUN_141d65b80(Vec4_FUN_141d65b80* v, float s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
    v->w *= s;
    return v;
}
}   // namespace f4m_141d65b80

// @f4 0x141d65bc0
namespace f4m_141d65bc0 {
struct Float4 { float w,x,y,z; Float4& FUN_141d65bc0(const Float4& other); };
// Accumulates four scalar components in place.
Float4& Float4::FUN_141d65bc0(const Float4& other) {
 w=other.w+w; x+=other.x; y+=other.y; z+=other.z; return *this;
}
}   // namespace f4m_141d65bc0

// @f4 0x141d65c00
namespace f4m_141d65c00 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



Object* FUN_141d65c00(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apThis->u0 + apArg1->u0;
	apThis->u4 = apThis->u4 + apArg1->u4;
	apThis->u8 = apThis->u8 + apArg1->u8;
	return apThis;
}
}   // namespace f4m_141d65c00

// @f4 0x141d65c20
namespace f4m_141d65c20 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



Object* FUN_141d65c20(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apThis->u0 - apArg1->u0;
	apThis->u4 = apThis->u4 - apArg1->u4;
	apThis->u8 = apThis->u8 - apArg1->u8;
	return apThis;
}
}   // namespace f4m_141d65c20

// @f4 0x141d65c40
namespace f4m_141d65c40 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



Object* FUN_141d65c40(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apThis->u0 & apArg1->u0;
	apThis->u4 = apThis->u4 & apArg1->u4;
	apThis->u8 = apThis->u8 & apArg1->u8;
	return apThis;
}
}   // namespace f4m_141d65c40

// @f4 0x141d65cf0
namespace f4m_141d65cf0 {
struct IntTriple
{
    int unknown000;
    int unknown004;
    int unknown008;
};

IntTriple* FUN_141d65cf0(IntTriple* object, int lo, int hi)
{
    object->unknown000 = std::min(hi, std::max(lo, object->unknown000));
    object->unknown004 = std::min(hi, std::max(lo, object->unknown004));
    object->unknown008 = std::min(hi, std::max(lo, object->unknown008));
    return object;
}
}   // namespace f4m_141d65cf0

// @f4 0x141d65df0
namespace f4m_141d65df0 {
extern "C" uint8_t FUN_141d65df0(const uint8_t* self, uint64_t* pos, uint64_t count)
{
    if (count == 0) {
        return 0;
    }
    uint64_t bitPos = *pos;
    uint64_t byteIndex = bitPos >> 3;
    uint64_t bitOffset = bitPos - (byteIndex << 3);
    uint8_t result;
    if (bitOffset + count > 8) {
        uint8_t first = self[byteIndex];
        uint64_t shift = 8 - bitOffset;
        uint8_t mask = static_cast<uint8_t>((1U << (count - shift)) - 1U);
        uint8_t second = static_cast<uint8_t>(mask & self[byteIndex + 1]);
        result = static_cast<uint8_t>((second << shift) | (first >> bitOffset));
    } else {
        uint8_t byte = self[byteIndex];
        uint8_t mask = static_cast<uint8_t>((1U << count) - 1U);
        result = static_cast<uint8_t>(mask & (byte >> bitOffset));
    }
    *pos = bitPos + count;
    return result;
}
}   // namespace f4m_141d65df0

// @f4 0x141d65ec0
namespace f4m_141d65ec0 {
extern "C" const int DAT_142e3c3e0[4];
extern "C" const int DAT_142e3c3f0[8];
extern "C" const int DAT_142e3c410[16];
namespace DirectX {
static const uint32_t BC67_WEIGHT_MAX = 64;
static const uint32_t BC67_WEIGHT_SHIFT = 6;
static const uint32_t BC67_WEIGHT_ROUND = 32;
class LDRColorA {
public:
    uint8_t r, g, b, a;
    static void InterpolateRGB(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wcprec, LDRColorA& out);
    static void InterpolateA(const LDRColorA& c0, const LDRColorA& c1, size_t wa, size_t waprec, LDRColorA& out);
    static void Interpolate(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wa, size_t wcprec, size_t waprec, LDRColorA& out);
};
}
namespace DirectX {
inline void LDRColorA::InterpolateA(const LDRColorA& c0, const LDRColorA& c1, size_t wa, size_t waprec, LDRColorA& out)
{
    const int* aWeights = nullptr;
    switch(waprec)
    {
    case 2: aWeights = DAT_142e3c3e0; break;
    case 3: aWeights = DAT_142e3c3f0; break;
    case 4: aWeights = DAT_142e3c410; break;
    default: out.a = 0; return;
    }
    out.a = uint8_t((uint32_t(c0.a) * uint32_t(BC67_WEIGHT_MAX - aWeights[wa]) + uint32_t(c1.a) * uint32_t(aWeights[wa]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
}
// src: PC_PDB_2019 0x141d65ec0
void LDRColorA::Interpolate(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wa, size_t wcprec, size_t waprec, LDRColorA& out)
{
    InterpolateRGB(c0, c1, wc, wcprec, out);
    InterpolateA(c0, c1, wa, waprec, out);
}
}
}   // namespace f4m_141d65ec0

// @f4 0x141d65fd0
namespace f4m_141d65fd0 {
extern "C" const int DAT_142e3c3e0[4];
extern "C" const int DAT_142e3c3f0[8];
extern "C" const int DAT_142e3c410[16];
namespace DirectX {
static const uint32_t BC67_WEIGHT_MAX = 64;
static const uint32_t BC67_WEIGHT_SHIFT = 6;
static const uint32_t BC67_WEIGHT_ROUND = 32;
class LDRColorA {
public:
    uint8_t r, g, b, a;
    static void InterpolateRGB(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wcprec, LDRColorA& out);
    static void InterpolateA(const LDRColorA& c0, const LDRColorA& c1, size_t wa, size_t waprec, LDRColorA& out);
    static void Interpolate(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wa, size_t wcprec, size_t waprec, LDRColorA& out);
};
}
namespace DirectX {
// src: PC_PDB_2019 0x141d65fd0
void LDRColorA::InterpolateRGB(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wcprec, LDRColorA& out)
{
    const int* aWeights = nullptr;
    switch(wcprec)
    {
    case 2: aWeights = DAT_142e3c3e0; break;
    case 3: aWeights = DAT_142e3c3f0; break;
    case 4: aWeights = DAT_142e3c410; break;
    default: out.r = out.g = out.b = 0; return;
    }
    out.r = uint8_t((uint32_t(c0.r) * uint32_t(BC67_WEIGHT_MAX - aWeights[wc]) + uint32_t(c1.r) * uint32_t(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
    out.g = uint8_t((uint32_t(c0.g) * uint32_t(BC67_WEIGHT_MAX - aWeights[wc]) + uint32_t(c1.g) * uint32_t(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
    out.b = uint8_t((uint32_t(c0.b) * uint32_t(BC67_WEIGHT_MAX - aWeights[wc]) + uint32_t(c1.b) * uint32_t(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
}
}
}   // namespace f4m_141d65fd0
