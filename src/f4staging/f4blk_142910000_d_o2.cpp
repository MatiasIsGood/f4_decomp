// src/f4staging/f4blk_142910000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <intrin.h>
#include <math.h>

// @f4 0x14291d420
namespace f4m_14291d420 {
void* FUN_14291d420(void* self) {
    return self;
}
}   // namespace f4m_14291d420

// @f4 0x14291d430
namespace f4m_14291d430 {
namespace Umbra {

class OutputStream;

// PatchWriter: writes a list of patch entries.
class PatchWriter {
public:
    PatchWriter();  // src: modding community (Buffout 4 PDB)

private:
    OutputStream* stream;
    uint8_t* base;
    bool started;
};

// Constructs a writer with no stream yet.
PatchWriter::PatchWriter() : stream(nullptr), base(nullptr), started(false)
{
}

}  // namespace Umbra
}   // namespace f4m_14291d430

// @f4 0x14291d490
namespace f4m_14291d490 {
namespace Umbra {

// PatchWriter: writes a list of patch entries.
class PatchWriter {
public:
    static size_t computeSize(int count);  // src: modding community (Buffout 4 PDB)

private:
    // One patch entry.
    struct Entry {
        uint32_t offset;
        uint32_t size;
        uint32_t value;
    };
};

// The bytes needed for count entries plus the terminating one.
size_t PatchWriter::computeSize(int count)
{
    return (count + 1) * sizeof(Entry);
}

}  // namespace Umbra
}   // namespace f4m_14291d490

// @f4 0x14291d4f0
namespace f4m_14291d4f0 {
struct Object_14291d4f0
{
    void FUN_14291d4f0(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object_14291d4f0::FUN_14291d4f0(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace f4m_14291d4f0

// @f4 0x14291d5e0
namespace f4m_14291d5e0 {
extern const float DAT_142c4b1f0;
extern const float DAT_142c48d60;

struct Vec3_14291d5e0
{
    float x, y, z;
};

struct Quat_14291d5e0
{
    float v[4];
};

Quat_14291d5e0* FUN_14291d5e0(Vec3_14291d5e0* axes, Quat_14291d5e0* out, int flags)
{
    int index = (flags >> 1) & 3;
    int flip = flags & 1;
    const Vec3_14291d5e0* src = flip ? axes + 1 : axes;
    float tmp[3];
    tmp[0] = src->x;
    tmp[1] = src->y;
    tmp[2] = src->z;
    float value = tmp[index];
    out->v[0] = 0.0f;
    out->v[1] = 0.0f;
    out->v[2] = 0.0f;
    out->v[3] = 0.0f;
    out->v[index] = flip ? DAT_142c4b1f0 : DAT_142c48d60;
    out->v[3] = flip ? value : -value;
    return out;
}
}   // namespace f4m_14291d5e0

// @f4 0x14291d720
namespace f4m_14291d720 {
// Face -> corner-index table (6 faces x 4 corners).
extern const unsigned int DAT_1430a1a30[];

struct UmbraVec3
{
    float x, y, z;
    UmbraVec3() {}
    UmbraVec3(float a, float b, float c) : x(a), y(b), z(c) {}
};

struct UmbraAABB
{
    UmbraVec3 mn, mx;
    // Corner i: bit 0 picks max x, bit 1 max y, bit 2 max z.
    UmbraVec3 GetCorner(unsigned int i) const
    {
        return UmbraVec3((i & 1) ? mx.x : mn.x, (i & 2) ? mx.y : mn.y, (i & 4) ? mx.z : mn.z);
    }
};

// src: reasoned name (Umbra visibility library): the four corners of one face of a box.
void UmbraAABBGetFaceCorners(const UmbraAABB* box, int face, UmbraVec3* out)
{
    for (int k = 0; k < 4; k++)
        out[k] = box->GetCorner(DAT_1430a1a30[face * 4 + k]);
}
}   // namespace f4m_14291d720

// @f4 0x14291d860
namespace f4m_14291d860 {
// Does nothing (an empty override or callback).
void FUN_14291d860()
{
}
}   // namespace f4m_14291d860

// @f4 0x14291d870
namespace f4m_14291d870 {
void FUN_14291d950(void*, uint32_t);

void* FUN_14291d870(void* object, uint32_t value)
{
    FUN_14291d950(object, value | 0xffffffff);
    return object;
}
}   // namespace f4m_14291d870

// @f4 0x14291d890
namespace f4m_14291d890 {
namespace Umbra
{
    // src: PDB 1.10.155
    struct Random
    {
        int32_t unknown000;
        int32_t unknown004;
        uint32_t unknown008[11];

        float get();
    };

    float Random::get()
    {
        uint32_t value = unknown008[unknown004] + unknown008[unknown000];
        value = (value << 13) | (value >> 19);
        unknown008[unknown000] = value;
        unknown000 -= 1;
        unknown000 += (unknown000 >> 31) & 11;
        uint32_t bits = (value & 0x7fffff) | 0x3f800000;
        unknown004 -= 1;
        unknown004 += (unknown004 >> 31) & 11;
        return *reinterpret_cast<float*>(&bits) - 1.0f;
    }
}
}   // namespace f4m_14291d890

// @f4 0x14291d900
namespace f4m_14291d900 {
namespace Umbra
{
class Random
{
 public:
    unsigned int getI();

 private:
    int m_i;
    int m_j;
    unsigned int m_table[11];
};

// src: PDB 1.10.155 0x14291d900 (Umbra::Random::getI)
unsigned int Random::getI()
{
    unsigned int result = m_table[m_i] = _rotl(m_table[m_j] + m_table[m_i], 13);
    m_i--;
    m_i += (m_i >> 31) & 11;
    m_j--;
    m_j += (m_j >> 31) & 11;
    return result;
}
}
}   // namespace f4m_14291d900

// @f4 0x14291d950
namespace f4m_14291d950 {
namespace Umbra
{
class Random
{
 public:
    unsigned int getI()
    {
        unsigned int result = m_table[m_i] = _rotl(m_table[m_j] + m_table[m_i], 13);
        m_i--;
        m_i += (m_i >> 31) & 11;
        m_j--;
        m_j += (m_j >> 31) & 11;
        return result;
    }

    float get();
    void reset(unsigned int seed);

 private:
    int m_i;
    int m_j;
    unsigned int m_table[11];
};

// src: PDB 1.10.155 0x14291d950 (Umbra::Random::reset)
void Random::reset(unsigned int seed)
{
    if (!seed)
        seed = 0xffffffff;
    for (int i = 0; i < 11; i++)
    {
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        m_table[i] = seed;
    }
    m_i = 0;
    m_j = 7;
    for (int i = 0; i < 9; i++)
        getI();
}
}
}   // namespace f4m_14291d950

// @f4 0x14291da00
namespace f4m_14291da00 {
// src: REASONED rotates the 32-bit value left by the requested count.
uint32_t RotateDwordLeft(uint32_t value, int count) {
    return _rotl(value, count);
}
}   // namespace f4m_14291da00

// @f4 0x14291da10
namespace f4m_14291da10 {
struct Arg1;
struct Object;
struct Arg2;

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
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



Object* FUN_14291da10(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg2->u0;
	apThis->u10 = apArg2->u4;
	apThis->u14 = apArg2->u8;
	return apThis;
}
}   // namespace f4m_14291da10

// @f4 0x14291da40
namespace f4m_14291da40 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_14291da40(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_14291da40

// @f4 0x14291da60
namespace f4m_14291da60 {
struct Vec3_14291da60
{
    Vec3_14291da60(float x, float y, float z) : x(x), y(y), z(z) {}

    float x, y, z;
};

// Component-wise absolute value.
Vec3_14291da60 FUN_14291da60(const Vec3_14291da60& v)
{
    return Vec3_14291da60((float)fabs(v.x), (float)fabs(v.y), (float)fabs(v.z));
}
}   // namespace f4m_14291da60

// @f4 0x14291dab0
namespace f4m_14291dab0 {
// Returns the bits of a float as an integer.
uint32_t FUN_14291dab0(float value)
{
    return *reinterpret_cast<uint32_t*>(&value);
}
}   // namespace f4m_14291dab0

// @f4 0x14291dac0
namespace f4m_14291dac0 {
// Umbra float vector and axis-aligned box.
struct UmbraVec3
{
    float x, y, z;
};

struct UmbraAABB
{
    UmbraVec3 mn, mx;
};

inline int SignBit(const float& value, int mask)
{
    return (*reinterpret_cast<const int*>(&value) >> 31) & mask;
}

// src: reasoned name (sets one bit for each box plane the point lies outside of)
int UmbraAABB_ComputeOutcode(const UmbraAABB& box, const UmbraVec3& p)
{
    float maxX = box.mx.x - p.x;
    float maxY = box.mx.y - p.y;
    float maxZ = box.mx.z - p.z;
    float minX = p.x - box.mn.x;
    float minY = p.y - box.mn.y;
    float minZ = p.z - box.mn.z;
    return SignBit(maxX, 1) | SignBit(maxY, 2) | SignBit(maxZ, 4) | SignBit(minX, 8) | SignBit(minY, 0x10) |
           SignBit(minZ, 0x20);
}
}   // namespace f4m_14291dac0

// @f4 0x14291dc40
namespace f4m_14291dc40 {
namespace Umbra {
class Vector3 {
public:
    float x, y, z;

    Vector3 operator-(const Vector3& rhs) const {
        Vector3 result;
        result.x = x - rhs.x;
        result.y = y - rhs.y;
        result.z = z - rhs.z;
        return result;
    }
};

struct LineSegment {
    Vector3 start, end;
};

struct Quad { Vector3 a, b, c, d; };

static __forceinline float signedVolume(const Vector3& a, const Vector3& b, const Vector3& c, const Vector3& origin) {
    Vector3 u = a - origin;
    Vector3 v = b - origin;
    Vector3 w = c - origin;
    return u.x * (v.y * w.z - v.z * w.y)
         + v.x * (u.z * w.y - u.y * w.z)
         + w.x * (u.y * v.z - u.z * v.y);
}

// The sign bit distinguishes the two signed zeros on the boundary.
static __forceinline unsigned nonnegative(float value) {
    union { float volume; unsigned bits; } sign;
    sign.volume = value;
    return ~(sign.bits >> 31) & 1;
}

// src: PDB 1.10.155 0x14291dc40
bool intersect(const LineSegment& segment, const Quad& quad) {
    float startSideVolume = signedVolume(quad.a, quad.b, quad.c, segment.start);
    float endSideVolume = signedVolume(quad.a, quad.b, quad.c, segment.end);
    unsigned startSide = nonnegative(startSideVolume);
    unsigned endSide = nonnegative(endSideVolume);

    if (startSide != endSide) {
        bool first = nonnegative(signedVolume(segment.start, segment.end, quad.a, quad.b)) != 0;
        bool second = nonnegative(signedVolume(segment.start, segment.end, quad.b, quad.c)) != 0;
        bool third = nonnegative(signedVolume(segment.start, segment.end, quad.c, quad.d)) != 0;
        bool fourth = nonnegative(signedVolume(segment.start, segment.end, quad.d, quad.a)) != 0;
        if (first == second && first == third && first == fourth)
            return true;
    }
    return false;
}

}
}   // namespace f4m_14291dc40
