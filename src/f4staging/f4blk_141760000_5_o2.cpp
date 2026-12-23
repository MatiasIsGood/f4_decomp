// src/f4staging/f4blk_141760000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141765020
namespace f4m_141765020 {
// Four-lane float type of the engine's math library.
typedef __m128 hkQuadReal;

// The approximation's polynomial and the point where it switches to its large-argument
// form. They live in the read-only data of the image.
extern const hkQuadReal DAT_142dc45e0;
extern const hkQuadReal DAT_142dc45f0;
extern const hkQuadReal DAT_142dc4600;
extern const hkQuadReal DAT_142dc4610;
extern const hkQuadReal DAT_142dc4620;
extern const hkQuadReal DAT_142dc4630;

// True lanes select the first value, false lanes the second.
static inline hkQuadReal hkQuadSelect(const hkQuadReal& mask, const hkQuadReal& whenSet, const hkQuadReal& whenClear)
{
    return _mm_or_ps(_mm_and_ps(mask, whenSet), _mm_andnot_ps(mask, whenClear));
}

// True lanes where a is below b.
static inline hkQuadReal hkQuadLess(const hkQuadReal& a, const hkQuadReal& b)
{
    return _mm_cmplt_ps(a, b);
}

// src: PC_PDB_2019 0x141765020
namespace hkMath {

hkQuadReal quadAsin_141765020(const hkQuadReal& xx)
{
    hkQuadReal signBits = _mm_and_ps(xx, _mm_set1_ps(-0.0f));
    hkQuadReal magnitude = _mm_andnot_ps(_mm_set1_ps(-0.0f), xx);

    hkQuadReal clamped = _mm_min_ps(_mm_set1_ps(1.0f), magnitude);
    hkQuadReal isSmall = hkQuadLess(clamped, DAT_142dc45e0);
    hkQuadReal gap = _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(1.0f), clamped), _mm_set1_ps(0.5f));
    hkQuadReal root = _mm_sqrt_ps(gap);
    hkQuadReal isLarge = hkQuadLess(_mm_set1_ps(0.5f), clamped);

    hkQuadReal scale = hkQuadSelect(isLarge, root, clamped);
    hkQuadReal argument = hkQuadSelect(isLarge, gap, _mm_mul_ps(clamped, clamped));

    hkQuadReal series = _mm_mul_ps(DAT_142dc45f0, argument);
    series = _mm_add_ps(series, DAT_142dc4600);
    series = _mm_mul_ps(series, argument);
    series = _mm_add_ps(series, DAT_142dc4610);
    series = _mm_mul_ps(series, argument);
    series = _mm_add_ps(series, DAT_142dc4620);
    series = _mm_mul_ps(series, argument);
    series = _mm_add_ps(series, DAT_142dc4630);

    hkQuadReal correction = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(series, argument), scale), scale);
    hkQuadReal result = hkQuadSelect(isLarge, _mm_sub_ps(_mm_set1_ps(1.5707964f), _mm_add_ps(correction, correction)), correction);
    result = hkQuadSelect(isSmall, clamped, result);

    return _mm_xor_ps(result, signBits);
}
}
}   // namespace f4m_141765020

// @f4 0x141765120
namespace f4m_141765120 {
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e30;
extern "C" const __m128 DAT_142db9e80;
extern "C" const __m128 DAT_142db9eb0;
extern "C" const __m128 DAT_142dc45e0;
extern "C" const __m128 DAT_142dc45f0;
extern "C" const __m128 DAT_142dc4600;
extern "C" const __m128 DAT_142dc4610;
extern "C" const __m128 DAT_142dc4620;
extern "C" const __m128 DAT_142dc4630;

namespace hkMath {

// src: PC_PDB_2019 0x141765120
__m128 quadAcos_141765120(__m128 xx) {
    __m128 absx = _mm_andnot_ps(DAT_142db9e00, xx);
    __m128 sign = _mm_and_ps(xx, DAT_142db9e00);
    __m128 one = DAT_142db9e80;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, DAT_142dc45e0);
    __m128 half = DAT_142db9eb0;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, DAT_142dc45f0);
    p = _mm_add_ps(p, DAT_142dc4600);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dc4610);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dc4620);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dc4630);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = DAT_142db9e30;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace f4m_141765120

// @f4 0x141765240
namespace f4m_141765240 {
// src: PC_PDB_2019 0x141765240

class hkSimdFloat32
{
public:
	__m128 m_real;

	hkSimdFloat32() {}
	hkSimdFloat32(hkSimdFloat32 const& o) : m_real(o.m_real) {}
	hkSimdFloat32(float x) { m_real = _mm_shuffle_ps(_mm_set_ss(x), _mm_set_ss(x), 0); }

	void setMul(hkSimdFloat32 const& r, hkSimdFloat32 const& v) { m_real = _mm_mul_ps(r.m_real, v.m_real); }
};

class hkVector4f
{
public:
	__m128 m_quad;
};

class hkMatrix3f
{
public:
	hkVector4f m_col0;
	hkVector4f m_col1;
	hkVector4f m_col2;
};

class hkMassProperties
{
public:
	void scaleToDensity(hkSimdFloat32 const& density);
	void scaleToMass(hkSimdFloat32 const& mass);

	float m_volume;
	float m_mass;
	uint32_t m_unkC;
	hkVector4f m_centerOfMass;
	hkMatrix3f m_inertiaTensor;
};

void hkMassProperties::scaleToDensity(hkSimdFloat32 const& density)
{
	hkSimdFloat32 newMass;
	newMass.setMul(m_volume, density);
	scaleToMass(newMass);
}
}   // namespace f4m_141765240

// @f4 0x141765270
namespace f4m_141765270 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkSimdFloat32
{
public:
    __m128 value;
};

class hkMatrix3f
{
public:
    void mul(const hkSimdFloat32& scale);
};

class hkMassProperties
{
public:
    uint8_t unknown000[4];
    float mass;
    uint8_t unknown008[0x18];
    hkMatrix3f inertia;
};

void FUN_141765270(hkMassProperties* object, const hkSimdFloat32& scale)
{
    __m128 mass = _mm_load_ss(&object->mass);
    __m128 normalized = _mm_div_ps(scale.value, _mm_shuffle_ps(mass, mass, 0));
    object->mass = _mm_cvtss_f32(scale.value);
    hkSimdFloat32 factor;
    factor.value = normalized;
    object->inertia.mul(factor);
}
}   // namespace f4m_141765270

// @f4 0x1417652b0
namespace f4m_1417652b0 {
struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

class hkInertiaTensorComputer
{
public:
    static hkResult computeSphereVolumeMassProperties(float radius, float mass, hkMassProperties& result);
};

// src: PC_PDB_2019 0x1417652b0
hkResult hkInertiaTensorComputer::computeSphereVolumeMassProperties(float radius, float mass, hkMassProperties& result)
{
    const hkSimdFloat32 massSimd(mass);
    if (massSimd.isLessEqualZero())
    {
        return HK_FAILURE;
    }
    const hkSimdFloat32 radiusSimd(radius);
    if (radiusSimd.isLessEqualZero())
    {
        return HK_FAILURE;
    }
    const hkSimdFloat32 inertia = radiusSimd * massSimd * radiusSimd * hkSimdFloat32::fromFloat(0.4f);
    hkVector4f diagonal;
    diagonal.setAll(inertia);
    hkVector4f column0;
    column0.setMul(diagonal, hkVector4f::getConstant<HK_QUADREAL_1000>());
    hkVector4f column1;
    column1.setMul(diagonal, hkVector4f::getConstant<HK_QUADREAL_0100>());
    hkVector4f column2;
    column2.setMul(diagonal, hkVector4f::getConstant<HK_QUADREAL_0010>());
    result.m_inertiaTensor.setCols(column0, column1, column2);
    result.m_centerOfMass.setZero();
    const hkSimdFloat32 volume = radiusSimd * hkSimdFloat32::getConstant<HK_QUADREAL_FOUR_PI_THIRD>() * radiusSimd * radiusSimd;
    volume.store<1>(&result.m_volume);
    result.m_mass = mass;
    return HK_SUCCESS;
}

}   // namespace f4m_1417652b0

// @f4 0x141765380
namespace f4m_141765380 {
// src: PC_PDB_2019 0x141765380 (Havok/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp)
// Mass properties of a solid box: the diagonalized inertia goes on the diagonal of the result's inertia tensor.

// src: PC_PDB_2019 (hkVector4f)
class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

// src: Havok (g_vectorfConstants[HK_QUADREAL_1000 .. HK_QUADREAL_0010])
extern const hkVector4f DAT_143828620;
extern const hkVector4f DAT_143828630;
extern const hkVector4f DAT_143828640;

// src: PC_PDB_2019 (hkMatrix3f)
class hkMatrix3f
{
public:
    void setDiagonal(const hkVector4f& d)
    {
        __m128 c0 = _mm_mul_ps(DAT_143828620.m_quad, d.m_quad);
        __m128 c1 = _mm_mul_ps(DAT_143828630.m_quad, d.m_quad);
        __m128 c2 = _mm_mul_ps(DAT_143828640.m_quad, d.m_quad);
        m_col0.m_quad = c0;
        m_col1.m_quad = c1;
        m_col2.m_quad = c2;
    }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

// src: PC_PDB_2019 (hkMassProperties)
struct hkMassProperties
{
    float m_volume;                 // 00
    float m_mass;                   // 04
    hkVector4f m_centerOfMass;      // 10
    hkMatrix3f m_inertiaTensor;     // 20
};

// src: PC_PDB_2019 (hkResultEnum / hkResult)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

// src: PC_PDB_2019 (hkInertiaTensorComputer)
class hkInertiaTensorComputer
{
public:
    static hkResult computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float mass, hkMassProperties& result);
    static hkResult computeBoxVolumeMassPropertiesDiagonalized(const hkVector4f& halfExtents, float mass,
                                                               hkVector4f& inertiaDiagonal, float& volume);
};

hkResult hkInertiaTensorComputer::computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float mass,
                                                                 hkMassProperties& result)
{
    result.m_mass = mass;
    result.m_centerOfMass.setZero();
    hkVector4f diagInertia;
    diagInertia.setZero();
    hkResult res = computeBoxVolumeMassPropertiesDiagonalized(halfExtents, mass, diagInertia, result.m_volume);
    result.m_inertiaTensor.setDiagonal(diagInertia);
    return res;
}
}   // namespace f4m_141765380

// @f4 0x141765400
namespace f4m_141765400 {
extern "C" {
    extern __m128 DAT_143828480;
    extern __m128 DAT_1438284f0;
    extern __m128 DAT_143828580;
}

int* FUN_141765400(int* status, const __m128* v, float scale, __m128* out, float* scalarOut)
{
    __m128 scaleVec = _mm_set1_ps(scale);
    __m128 zero = _mm_setzero_ps();
    if (!_mm_ucomigt_ss(scaleVec, zero))
    {
        *status = 1;
        return status;
    }

    __m128 source = *v;
    float* result = scalarOut;
    *status = 0;

    __m128 squared = source;
    squared = _mm_mul_ps(squared, squared);
    __m128 horizontal = squared;
    horizontal = _mm_shuffle_ps(horizontal, squared, 0x5a);
    squared = _mm_shuffle_ps(squared, squared, 0x41);
    horizontal = _mm_add_ps(horizontal, squared);

    __m128 factor = DAT_143828580;
    factor = _mm_mul_ps(factor, scaleVec);
    horizontal = _mm_mul_ps(horizontal, factor);
    *out = horizontal;

    __m128 mixed = horizontal;
    mixed = _mm_unpackhi_ps(mixed, DAT_143828480);
    horizontal = _mm_shuffle_ps(horizontal, mixed, 0xc4);
    *out = horizontal;

    __m128 tail = *v;
    __m128 lane1 = tail;
    __m128 lane0 = tail;
    lane1 = _mm_shuffle_ps(lane1, tail, 0x55);
    lane0 = _mm_shuffle_ps(lane0, tail, 0);
    tail = _mm_shuffle_ps(tail, tail, 0xaa);
    lane1 = _mm_mul_ps(lane1, lane0);
    lane1 = _mm_mul_ps(lane1, tail);
    lane1 = _mm_mul_ps(lane1, DAT_1438284f0);
    *result = _mm_cvtss_f32(lane1);

    return status;
}
}   // namespace f4m_141765400
