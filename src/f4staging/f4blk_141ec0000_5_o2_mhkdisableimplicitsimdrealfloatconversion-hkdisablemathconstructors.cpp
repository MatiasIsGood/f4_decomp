// src/f4staging/f4blk_141ec0000_5_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ec5780
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ec5780 {
// hkaSplineCompressedAnimation::evaluateSimple  // src: PC_PDB_2019 0x141ec5780
// Written after the Havok 2014.1.0 SDK (Animation/Animation/Animation/SplineCompressed/hkaSplineCompressedAnimation.h).
// Evaluates a B-spline of degree p (at most 3) at uR from its knots U and the p+1 control points P: the basis functions
// are built degree by degree from the knot differences left and right of uR, then blended with the control points.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/SplineCompressed/hkaSplineCompressedAnimation.h (the member
// this file defines); a private stand-in until include/ has the class
class hkaSplineCompressedAnimation
{
private:
    static void evaluateSimple(hkReal uR, int p, const hkReal* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
};

void hkaSplineCompressedAnimation::evaluateSimple(hkReal uR, int p, const hkReal* __restrict U, const hkVector4f* __restrict P, hkVector4f& out)
{
    const hkSimdReal u = hkSimdReal::fromFloat(uR);
    const int i = p - 1;

    hkSimdReal N[4];
    hkSimdReal left[4];
    hkSimdReal right[4];

    N[0] = hkSimdReal::getConstant<HK_QUADREAL_1>();
    for (int j = 1; j <= p; j++)
    {
        hkSimdReal U0; U0.load<1>(&U[i + 1 - j]);
        hkSimdReal U1; U1.load<1>(&U[i + j]);

        left[j] = u - U0;
        right[j] = U1 - u;

        hkSimdReal saved; saved.setZero();
        for (int r = 0; r < j; r++)
        {
            hkSimdReal temp; temp.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(N[r], right[r + 1] + left[j - r]);
            N[r] = saved + right[r + 1] * temp;
            saved = left[j - r] * temp;
        }
        N[j] = saved;
    }

    hkVector4f tempOut;
    tempOut.setZero();
    for (int k = 0; k <= p; k++)
    {
        tempOut.addMul(N[k], P[k]);
    }
    out = tempOut;
}
}   // namespace f4m_141ec5780
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ec59a0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ec59a0 {
// hkaSplineCompressedAnimation::evaluateSimple2  // src: PC_PDB_2019 0x141ec59a0
// Written after the Havok 2014.1.0 SDK (Animation/Animation/Animation/SplineCompressed/hkaSplineCompressedAnimation.h).
// Evaluates a degree-2 B-spline at uR from its four knots U and three control points P: the basis functions are built
// degree by degree from the knot differences left and right, then the control points are blended with them.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION   // kit 2026-12-06.6 opt-in

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/SplineCompressed/hkaSplineCompressedAnimation.h (the member
// this file defines); a private stand-in until include/ has the class
class hkaSplineCompressedAnimation
{
private:
    static void evaluateSimple2(hkReal uR, int p, const hkReal* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
};

void hkaSplineCompressedAnimation::evaluateSimple2(hkReal uR, int p, const hkReal* __restrict U, const hkVector4f* __restrict P, hkVector4f& out)
{
    // p is the degree, always 2 here (the SDK asserts it in debug builds)
    const hkSimdReal u = hkSimdReal::fromFloat(uR);

    hkSimdReal left[3];
    hkSimdReal right[3];
    hkSimdReal N0, N1, N2;

    hkVector4f U0123; U0123.load<4>(&U[0]);

    // degree 1
    {
        const hkSimdReal U0 = U0123.getComponent<1>();
        const hkSimdReal U1 = U0123.getComponent<2>();
        left[1] = u - U0;
        right[1] = U1 - u;

        hkSimdReal temp; temp.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(right[1] + left[1]);
        N0 = right[1] * temp;
        N1 = left[1] * temp;
    }

    // degree 2
    {
        const hkSimdReal U0 = U0123.getComponent<0>();
        const hkSimdReal U1 = U0123.getComponent<3>();
        left[2] = u - U0;
        right[2] = U1 - u;

        hkSimdReal saved;
        {
            hkSimdReal temp; temp.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(N0, right[1] + left[2]);
            N0 = right[1] * temp;
            saved = left[2] * temp;
        }
        {
            hkSimdReal temp; temp.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(N1, right[2] + left[1]);
            N1 = saved + right[2] * temp;
            N2 = left[1] * temp;
        }
    }

    hkVector4f tmpOut;
    tmpOut.setMul(N0, P[0]);
    tmpOut.addMul(N1, P[1]);
    tmpOut.addMul(N2, P[2]);
    out = tmpOut;
}
}   // namespace f4m_141ec59a0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
