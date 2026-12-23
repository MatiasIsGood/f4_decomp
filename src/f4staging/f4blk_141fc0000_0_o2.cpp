// src/f4staging/f4blk_141fc0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141fc0010
namespace f4m_141fc0010 {
extern __m128i DAT_142eab150;

void FUN_141fc0010(__m128i* result, const __m128i* source1, const __m128i* source2)
{
    __m128i mask = DAT_142eab150;
    __m128i first = _mm_load_si128(source1);
    __m128i selected = _mm_or_si128(_mm_andnot_si128(mask, _mm_load_si128(source2)), _mm_and_si128(first, DAT_142eab150));
    _mm_store_si128(result, selected);
}
}   // namespace f4m_141fc0010

// @f4 0x141fc0040
namespace f4m_141fc0040 {
extern __m128i DAT_142eab180;

void FUN_141fc0040(__m128i* result, const __m128i* source1, const __m128i* source2)
{
    __m128i mask = DAT_142eab180;
    __m128i first = _mm_load_si128(source1);
    __m128i selected = _mm_or_si128(_mm_andnot_si128(mask, _mm_load_si128(source2)), _mm_and_si128(first, DAT_142eab180));
    _mm_store_si128(result, selected);
}
}   // namespace f4m_141fc0040

// @f4 0x141fc0070
namespace f4m_141fc0070 {
// Stores the integer vector shifted left by 4 bits in each 32-bit lane into the output.
void FUN_141fc0070(__m128i* out, const __m128i* value)
{
    *out = _mm_slli_epi32(*value, 4);
}
}   // namespace f4m_141fc0070

// @f4 0x141fc0080
namespace f4m_141fc0080 {
extern const __m128i DAT_142eab340;  // a constant integer vector

// Stores the constant integer vector DAT_142eab340 into the output.
void FUN_141fc0080(__m128i* out)
{
    *out = DAT_142eab340;
}
}   // namespace f4m_141fc0080

// @f4 0x141fc00c0
namespace f4m_141fc00c0 {
void FUN_141fc00c0(__m128i* out, const uint8_t* table, const uint8_t* in)
{
    union { uint8_t b[16]; __m128i v; } tmp;
    for (int i = 0; i < 16; ++i)
        tmp.b[i] = table[in[i]];
    *out = tmp.v;
}
}   // namespace f4m_141fc00c0

// @f4 0x141fc0450
namespace f4m_141fc0450 {
void FUN_141fc0460();

void FUN_141fc0450(void)
{
    FUN_141fc0460();
    return;
}
}   // namespace f4m_141fc0450

// @f4 0x141fc0830
namespace f4m_141fc0830 {
struct Type_141fc0830 { float x,y,z,w; Type_141fc0830(float a,float b,float c,float d); }; Type_141fc0830::Type_141fc0830(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}
}   // namespace f4m_141fc0830

// @f4 0x141fc0860
namespace f4m_141fc0860 {
struct FourDwordValue {
    FourDwordValue& operator=(const FourDwordValue& other);

    uint32_t part0;
    uint32_t part1;
    uint32_t part2;
    uint32_t part3;
};

// src: reasoned name (field-by-field assignment)
FourDwordValue& FourDwordValue::operator=(const FourDwordValue& other)
{
    part0 = other.part0;
    part1 = other.part1;
    part2 = other.part2;
    part3 = other.part3;
    return *this;
}
}   // namespace f4m_141fc0860

// @f4 0x141fc0880
namespace f4m_141fc0880 {
struct Components
{
    float w, x, y, z;
    Components& FUN_141fc0880(const Components& other);
};

Components& Components::FUN_141fc0880(const Components& other)
{
    w = other.w + w;
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
}
}   // namespace f4m_141fc0880

// @f4 0x141fc08d0
namespace f4m_141fc08d0 {
// A 4-component float vector.
struct Vector4141fc08d0 {
    float x, y, z, w;

    Vector4141fc08d0& FUN_141fc08d0(const Vector4141fc08d0& other);
};

// operator-=: component-wise subtraction.
Vector4141fc08d0& Vector4141fc08d0::FUN_141fc08d0(const Vector4141fc08d0& other)
{
    x -= other.x;
    y -= other.y;
    z -= other.z;
    w -= other.w;
    return *this;
}
}   // namespace f4m_141fc08d0

// @f4 0x141fc0920
namespace f4m_141fc0920 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4& FUN_141fc0920(float factor);
};

Vector4& Vector4::FUN_141fc0920(float factor)
{
    x *= factor;
    y *= factor;
    z *= factor;
    w *= factor;
    return *this;
}
}   // namespace f4m_141fc0920

// @f4 0x141fc0960
namespace f4m_141fc0960 {
// src: reasoned - four-component vector divided in place by a scalar (via one reciprocal).
struct Vector4
{
	Vector4& FUN_141fc0960(float a_scalar);

	float x;  // 00
	float y;  // 04
	float z;  // 08
	float w;  // 0C
};

Vector4& Vector4::FUN_141fc0960(float a_scalar)
{
	float inv = 1.0f / a_scalar;
	x *= inv;
	y *= inv;
	z *= inv;
	w *= inv;
	return *this;
}
}   // namespace f4m_141fc0960

// @f4 0x141fc09b0
namespace f4m_141fc09b0 {
// src: PC_PDB_2019 0x141fc09b0
class hkaNURBS {
public:
    class Point {
    public:
        Point& operator+=(const Point& a);
        Point& operator*=(float d);
        Point operator+(const Point& a) const;
        Point operator*(float d) const;
        float point[4];
    };
};
hkaNURBS::Point hkaNURBS::Point::operator+(const Point& a) const
{
    Point r = *this;
    return r += a;
}
}   // namespace f4m_141fc09b0

// @f4 0x141fc0a10
namespace f4m_141fc0a10 {
// src: PDB 1.10.155
// hkaNURBS::Point::operator- (Point const&) const.

namespace hkaNURBS
{
    class Point
    {
    public:
        float x;
        float y;
        float z;
        float w;

        Point& operator-=(const Point& rhs);
        Point operator-(const Point& rhs) const;
    };
}

hkaNURBS::Point hkaNURBS::Point::operator-(const hkaNURBS::Point& rhs) const
{
    Point difference = *this;
    return difference -= rhs;
}
}   // namespace f4m_141fc0a10

// @f4 0x141fc0a70
namespace f4m_141fc0a70 {
// src: PC_PDB_2019 0x141fc0a70
class hkaNURBS {
public:
    class Point {
    public:
        Point& operator+=(const Point& a);
        Point& operator*=(float d);
        Point operator+(const Point& a) const;
        Point operator*(float d) const;
        float point[4];
    };
};
hkaNURBS::Point hkaNURBS::Point::operator*(float d) const
{
    Point r = *this;
    return r *= d;
}
}   // namespace f4m_141fc0a70

// @f4 0x141fc0ad0
namespace f4m_141fc0ad0 {
// Four-float value with in-place scalar division and a by-value quotient.
struct Vec4f {
    float x;
    float y;
    float z;
    float w;

    Vec4f &FUN_141fc0960(float f);
    Vec4f FUN_141fc0ad0(float f) const;
};

Vec4f Vec4f::FUN_141fc0ad0(float f) const
{
    Vec4f result = *this;
    return result.FUN_141fc0960(f);
}
}   // namespace f4m_141fc0ad0

// @f4 0x141fc0b30
namespace f4m_141fc0b30 {
// src: reasoned - reads a float using a signed array index.
float GetIndexedFloat(const float* values, int index)
{
    return values[index];
}
}   // namespace f4m_141fc0b30

// @f4 0x141fc0b40
namespace f4m_141fc0b40 {
// src: REASONED returns the address of a 32-bit element at a signed index.
const uint32_t* AddressOfSignedIndexDword(const uint32_t* values, int32_t index) {
    return values + index;
}
}   // namespace f4m_141fc0b40

// @f4 0x141fc0b50
namespace f4m_141fc0b50 {
void FUN_141fc1080(void*, void*);

void FUN_141fc0b50(void* apArg1)
{
    FUN_141fc1080(apArg1, apArg1);
}
}   // namespace f4m_141fc0b50

// @f4 0x141fc0b60
namespace f4m_141fc0b60 {
float FUN_141fc0b50(const void* vector);

// Returns the square root of FUN_141fc0b50's result for the vector (its length from the squared length).
float FUN_141fc0b60(const void* vector)
{
    float squared = FUN_141fc0b50(vector);
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&squared)));
}
}   // namespace f4m_141fc0b60

// @f4 0x141fc0b80
namespace f4m_141fc0b80 {
namespace hkMath
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline float fabs(const float r)
    {
        __m128 v = _mm_load_ss(&r);
        v = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
        return _mm_cvtss_f32(v);
    }
}

class hkaNURBS
{
public:
    class Point
    {
    public:
        // Point::Point(float, float, float, float); the symbol map only has a folded placeholder name for it
        void FUN_141fc0830(float x, float y, float z, float w);
        // Point::operator()(int) const and Point::operator()(int), both identical-code-folded with other accessors
        float FUN_141fc0b30(int i) const;
        float& FUN_141fc0b40(int i);

        Point abs() const;

        float point[4];
    };
};

// src: PC_PDB_2019 0x141fc0b80
hkaNURBS::Point hkaNURBS::Point::abs() const
{
    Point R;
    R.FUN_141fc0830(hkMath::fabs(point[0]), hkMath::fabs(point[1]), hkMath::fabs(point[2]), hkMath::fabs(point[3]));
    return R;
}
}   // namespace f4m_141fc0b80

// @f4 0x141fc0c20
namespace f4m_141fc0c20 {
typedef uint32_t hkUint32;

// 2^23 in each lane (hkMath's *(const __m128*)DAT_142eab4d0 constant)
extern __declspec(align(16)) const hkUint32 DAT_142eab4d0[4];

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline __m128 quadFloor(const __m128& r)
    {
        const __m128 b = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(r), 1), 1));
        const __m128 d = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(r, *(const __m128*)DAT_142eab4d0), *(const __m128*)DAT_142eab4d0), *(const __m128*)DAT_142eab4d0), *(const __m128*)DAT_142eab4d0);
        const __m128 largeMaskE = _mm_cmpgt_ps(b, *(const __m128*)DAT_142eab4d0);
        const __m128 g = _mm_cmplt_ps(r, d);
        const __m128 h = _mm_cvtepi32_ps(_mm_castps_si128(g));
        const __m128 t = _mm_add_ps(d, h);
        return _mm_or_ps(_mm_and_ps(largeMaskE, r), _mm_andnot_ps(largeMaskE, t));
    }

    __forceinline float floor(const float r)
    {
        const __m128 v = _mm_load_ss(&r);
        return _mm_cvtss_f32(quadFloor(v));
    }
}

class hkaNURBS
{
public:
    class Point
    {
    public:
        // Point::Point(float, float, float, float); the symbol map only has a folded placeholder name for it
        void FUN_141fc0830(float x, float y, float z, float w);
        // Point::operator()(int) const and Point::operator()(int), both identical-code-folded with other accessors
        float FUN_141fc0b30(int i) const;
        float& FUN_141fc0b40(int i);

        Point floor() const;

        float point[4];
    };
};

// Component-wise floor.
// src: PC_PDB_2019 0x141fc0c20
hkaNURBS::Point hkaNURBS::Point::floor() const
{
    Point R;
    R.FUN_141fc0830(hkMath::floor(point[0]), hkMath::floor(point[1]), hkMath::floor(point[2]), hkMath::floor(point[3]));
    return R;
}
}   // namespace f4m_141fc0c20

// @f4 0x141fc0e10
namespace f4m_141fc0e10 {
typedef uint32_t hkUint32;

// 2^23 in each lane (hkMath's *(const __m128*)DAT_142eab4d0 constant)
extern __declspec(align(16)) const hkUint32 DAT_142eab4d0[4];

// 1.0f in each lane
extern __declspec(align(16)) const hkUint32 DAT_142db9e80[4];

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline __m128 quadFloor(const __m128& r)
    {
        const __m128 b = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(r), 1), 1));
        const __m128 d = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(r, *(const __m128*)DAT_142eab4d0), *(const __m128*)DAT_142eab4d0), *(const __m128*)DAT_142eab4d0), *(const __m128*)DAT_142eab4d0);
        const __m128 largeMaskE = _mm_cmpgt_ps(b, *(const __m128*)DAT_142eab4d0);
        const __m128 g = _mm_cmplt_ps(r, d);
        const __m128 h = _mm_cvtepi32_ps(_mm_castps_si128(g));
        const __m128 t = _mm_add_ps(d, h);
        return _mm_or_ps(_mm_and_ps(largeMaskE, r), _mm_andnot_ps(largeMaskE, t));
    }

    // floor + 1 (so integral inputs come out one higher, as in the game)
    __forceinline float ceil(const float r)
    {
        const __m128 v = _mm_load_ss(&r);
        return _mm_cvtss_f32(_mm_add_ps(quadFloor(v), *(const __m128*)DAT_142db9e80));
    }
}

class hkaNURBS
{
public:
    class Point
    {
    public:
        // Point::Point(float, float, float, float); the symbol map only has a folded placeholder name for it
        void FUN_141fc0830(float x, float y, float z, float w);
        // Point::operator()(int) const and Point::operator()(int), both identical-code-folded with other accessors
        float FUN_141fc0b30(int i) const;
        float& FUN_141fc0b40(int i);

        Point ceil() const;

        float point[4];
    };
};

// Component-wise ceiling.
// src: PC_PDB_2019 0x141fc0e10
hkaNURBS::Point hkaNURBS::Point::ceil() const
{
    Point R;
    R.FUN_141fc0830(hkMath::ceil(point[0]), hkMath::ceil(point[1]), hkMath::ceil(point[2]), hkMath::ceil(point[3]));
    return R;
}
}   // namespace f4m_141fc0e10
