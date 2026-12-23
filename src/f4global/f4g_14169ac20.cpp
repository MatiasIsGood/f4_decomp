#define g_vectorfConstants DAT_143828450
#define hkSse_signMask DAT_142db9e00
#define hkSse_piOver2 DAT_142db9e30
#define hkSse_floatOne DAT_142db9e80
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#include "hkPlanarPrelude.h"

// Coefficient data for Havok's arcsine approximation.
extern "C" {
extern const __m128 DAT_142dc0170; // Linear approximation limit
extern const __m128 DAT_142dc0180; // Degree four
extern const __m128 DAT_142dc0190; // Degree three
extern const __m128 DAT_142dc01a0; // Degree two
extern const __m128 DAT_142dc01b0; // Degree one
extern const __m128 DAT_142dc01c0; // Degree zero
}

namespace
{
// Reduce magnitudes above 1/2 with the half-angle identity before evaluating asin.
__forceinline __m128 swingAsin(const __m128& dot)
{
    __m128 magnitude = _mm_andnot_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_signMask), dot);
    magnitude = _mm_min_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_floatOne), magnitude);
    __m128 sign = _mm_and_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_signMask), dot);

    __m128 useLinear = _mm_cmplt_ps(magnitude, DAT_142dc0170);
    __m128 upperSquared = _mm_mul_ps(
        *reinterpret_cast<const __m128*>(hkMath::hkSse_floatHalf),
        _mm_sub_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_floatOne), magnitude));
    __m128 upper = _mm_sqrt_ps(upperSquared);

    __m128 lower = magnitude;
    __m128 lowerSquared = _mm_mul_ps(lower, lower);
    __m128 useHalfAngle = _mm_cmpgt_ps(magnitude, *reinterpret_cast<const __m128*>(hkMath::hkSse_floatHalf));

    __m128 x = _mm_or_ps(_mm_andnot_ps(useHalfAngle, lower), _mm_and_ps(useHalfAngle, upper));
    __m128 z = _mm_or_ps(_mm_andnot_ps(useHalfAngle, lowerSquared), _mm_and_ps(useHalfAngle, upperSquared));

    __m128 polynomial = _mm_mul_ps(DAT_142dc0180, z);
    polynomial = _mm_add_ps(DAT_142dc0190, polynomial);
    polynomial = _mm_mul_ps(polynomial, z);
    polynomial = _mm_add_ps(DAT_142dc01a0, polynomial);
    polynomial = _mm_mul_ps(polynomial, z);
    polynomial = _mm_add_ps(DAT_142dc01b0, polynomial);
    polynomial = _mm_mul_ps(polynomial, z);
    polynomial = _mm_add_ps(DAT_142dc01c0, polynomial);
    polynomial = _mm_mul_ps(polynomial, z);
    polynomial = _mm_mul_ps(polynomial, x);
    polynomial = _mm_add_ps(polynomial, x);

    __m128 upperAsin = _mm_add_ps(polynomial, polynomial);
    upperAsin = _mm_sub_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_piOver2), upperAsin);
    polynomial = _mm_or_ps(_mm_andnot_ps(useHalfAngle, polynomial), _mm_and_ps(useHalfAngle, upperAsin));
    polynomial = _mm_or_ps(_mm_andnot_ps(useLinear, polynomial), _mm_and_ps(useLinear, magnitude));
    polynomial = _mm_xor_ps(polynomial, sign);
    return polynomial;
}

__forceinline __m128 swingAcos(const __m128& dot)
{
    return _mm_sub_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_piOver2), swingAsin(dot));
}

__forceinline hkSimdFloat32 swingAcos(hkSimdFloat32Parameter dot)
{
    hkSimdFloat32 angle;
    angle.m_real = swingAcos(dot.m_real);
    return angle;
}
}

// src: Havok 2014.1 declaration and matching decorated symbol
void hkQuaternionf::removeAxisComponent(hkVector4fParameter axis)
{
    hkVector4f rotatedAxis;
    rotatedAxis._setRotatedDir(*this, axis);

    const hkSimdFloat32 axisDot = axis.dot<3>(rotatedAxis);
    const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(0.001f);
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();

    if ((axisDot - one).isGreater(-tolerance))
    {
        setIdentity();
        return;
    }

    if ((axisDot + one).isLess(tolerance))
    {
        hkVector4f perpendicular;
        hkVector4fUtil::calculatePerpendicularVector(axis, perpendicular);
        perpendicular.normalize<3>();
        m_vec = perpendicular;
        m_vec.zeroComponent<3>();
        return;
    }

    const hkSimdFloat32 angle = swingAcos(axisDot);

    hkVector4f swingAxis;
    swingAxis.setCross(axis, rotatedAxis);
    swingAxis.normalize<3>();
    setAxisAngle(swingAxis, angle);
}
