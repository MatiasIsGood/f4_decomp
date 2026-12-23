// src/f4staging/f4blk_1416a0000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416a0d20
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416a0d20 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

extern hkSimdFloat32 getVolumeFromAxes(const float* vertexArray, int numVertices, int striding,
                                       const hkVector4f* axes);

// takeStepAxes keeps the step length by reference at all five call sites.
// @f4-second-body 0x1416a0b80
static void FUN_1416a0b80(const hkVector4f* axesIn, const hkVector4f* direction,
                         const hkVector4f& stepLength, hkVector4f* axesOut)
{
    for (int i = 0; i < 2; ++i)
    {
        axesOut[i] = axesIn[i];
        axesOut[i].addMul(direction[i], stepLength);
    }
    axesOut[0].normalize<3>();
    axesOut[1].subMul(axesOut[0].dot<3>(axesOut[1]), axesOut[0]);
    axesOut[1].normalize<3>();
    axesOut[2].setCross(axesOut[0], axesOut[1]);
    axesOut[2].normalize<3>();
}

// src: PC_PDB_2019 0x1416a0d20
hkVector4f lineMinimize(const float* vertexArray, int numVertices, int striding, const hkVector4f* axes,
                        const hkVector4f& stepIn, const hkVector4f* direction, int maxIter)
{
    hkVector4f a, b, c;
    a.setZero();
    hkVector4f tempAxes[3];
    hkSimdFloat32 fa, fTemp;
    hkSimdFloat32 fb, fc;
    {
        const hkSimdFloat32 initial = getVolumeFromAxes(vertexArray, numVertices, striding, axes);
        fb.setZero();
        fc.setZero();
        FUN_1416a0b80(axes, direction, stepIn, tempAxes);
        const hkSimdFloat32 trial = getVolumeFromAxes(vertexArray, numVertices, striding, tempAxes);
        fa = initial;
        fTemp = trial;
    }

    // Expand an improving step, or bisect until the middle sample is best.
    if (fTemp < fa)
    {
        b = stepIn;
        fb = fTemp;
        c = b;
        for (int i = 0; i < maxIter; ++i)
        {
            c.mul(hkSimdFloat32::fromFloat(1.2f));
            hkVector4f step;
            step.m_quad = c.m_quad;
            FUN_1416a0b80(axes, direction, step, tempAxes);
            fc = getVolumeFromAxes(vertexArray, numVertices, striding, tempAxes);
            if (fb < fc)
                break;
            b = c;
            fb = fc;
            if (i == maxIter - 1)
                return c;
        }
    }
    else
    {
        c = stepIn;
        fc = fTemp;
        b = c;
        for (int i = 0; i < maxIter; ++i)
        {
            b.m_quad = _mm_add_ps(b.m_quad, a.m_quad);
            b.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            hkVector4f step;
            step.m_quad = b.m_quad;
            FUN_1416a0b80(axes, direction, step, tempAxes);
            fb = getVolumeFromAxes(vertexArray, numVertices, striding, tempAxes);
            if (fb < fa && fb < fc)
                break;
            if (i == maxIter - 1)
            {
                hkVector4f failure;
                failure.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>());
                return failure;
            }
        }
    }

    if (hkSimdFloat32::convert(a.m_quad) > hkSimdFloat32::convert(b.m_quad) ||
        hkSimdFloat32::convert(b.m_quad) > hkSimdFloat32::convert(c.m_quad) || fa < fb || fc < fb)
    {
        hkVector4f failure;
        failure.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>());
        return failure;
    }

    // Refine the wider side of the bracket by the golden section.
    const hkSimdFloat32 fraction = hkSimdFloat32::fromFloat(0.38196602f);
    for (int i = 0; i < maxIter; ++i)
    {
        hkVector4f left, right;
        left.setSub(b, a);
        right.setSub(c, b);
        if (hkSimdFloat32::convert(left.m_quad) > hkSimdFloat32::convert(right.m_quad))
        {
            hkVector4f x;
            x.setSubMul(b, left, fraction);
            hkVector4f step;
            step.m_quad = x.m_quad;
            FUN_1416a0b80(axes, direction, step, tempAxes);
            const hkSimdFloat32 fx = getVolumeFromAxes(vertexArray, numVertices, striding, tempAxes);
            if (fx < fb)
            {
                c = b;
                fb = fx;
                b = x;
            }
            else
                a = x;
        }
        else
        {
            hkVector4f x;
            x.setAddMul(b, right, fraction);
            hkVector4f step;
            step.m_quad = x.m_quad;
            FUN_1416a0b80(axes, direction, step, tempAxes);
            const hkSimdFloat32 fx = getVolumeFromAxes(vertexArray, numVertices, striding, tempAxes);
            if (fx < fb)
            {
                a = b;
                fb = fx;
                b = x;
            }
            else
                c = x;
        }
    }
    return b;
}
}   // namespace f4m_1416a0d20
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
