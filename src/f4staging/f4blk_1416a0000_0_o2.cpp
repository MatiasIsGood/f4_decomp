// src/f4staging/f4blk_1416a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x1416a05d0
namespace f4m_1416a05d0 {
// The starting bound of the box search (a vector constant of the unit; not named in the shared map).
extern const hkQuadFloat32 DAT_142dc03a0;

// Fits a box with the given axes around the vertices: its half extents along the axes and its centre.
// src: PC_PDB_2019 0x1416a05d0
void makeOBBUsingAxes(const char* vertexArray, int numVertices, int striding,
                      hkVector4f* extents, const hkMatrix3f* axes, hkVector4f* position)
{
    hkVector4f minVf(DAT_142dc03a0);
    hkVector4f maxVf; maxVf.setNeg<4>(minVf);
    __m128 minV = minVf.m_quad;
    __m128 maxV = maxVf.m_quad;

    const char* vertex = vertexArray;

    const hkVector4f& ax0 = axes->getColumn<0>();
    const hkVector4f& ax1 = axes->getColumn<1>();
    const hkVector4f& ax2 = axes->getColumn<2>();
    for (int i = 0; i < numVertices; i++)
    {
        hkVector4f pos;
        pos.load<3>((const hkFloat32*)vertex);
        vertex += striding;

        hkVector4f dots;
        hkVector4UtilImpl<hkFloat32>::dot3_1vs3(pos, ax0, ax1, ax2, dots);

        minV = _mm_min_ps(minV, dots.m_quad);
        maxV = _mm_max_ps(maxV, dots.m_quad);
    }

    hkVector4f maxVec(maxV);
    hkVector4f minVec(minV);
    hkVector4f center;
    center.setAdd(maxVec, minVec);
    center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    extents->setSub(maxVec, minVec);
    extents->mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f cy; cy.setBroadcast<1>(center);
    hkVector4f cx; cx.setBroadcast<0>(center);
    hkVector4f cz; cz.setBroadcast<2>(center);
    position->setMul(cx, axes->getColumn<0>());
    position->addMul(cy, axes->getColumn<1>());
    position->addMul(cz, axes->getColumn<2>());
}
}   // namespace f4m_1416a05d0

// @f4 0x1416a0700
namespace f4m_1416a0700 {
// makeOBBUsingAxes (pdb name); not bound in the symbol map
void FUN_1416a05d0(const hkFloat32* vertexArray, int numVertices, int striding, hkVector4f& extents,
                   const hkVector4f* axes, hkVector4f& position);

// src: PC_PDB_2019 0x1416a0700
hkSimdFloat32 getVolumeFromAxes(const hkFloat32* vertexArray, int numVertices, int striding, const hkVector4f* axes)
{
    hkVector4f tempAxes[3];
    tempAxes[1] = axes[1];
    tempAxes[0] = axes[0];
    tempAxes[0].normalize<3>();
    const hkQuadFloat32 prod = _mm_mul_ps(_mm_load_ps((const float*)&axes[1]), axes[0].m_quad);
    const hkQuadFloat32 xySum = _mm_add_ps(_mm_shuffle_ps(prod, prod, 0x55), _mm_shuffle_ps(prod, prod, 0x00));
    const hkQuadFloat32 zPart = _mm_shuffle_ps(prod, prod, 0xaa);
    const hkQuadFloat32 dotQuad = _mm_add_ps(zPart, xySum);
    tempAxes[1].subMul(hkSimdFloat32::convert(dotQuad), axes[0]);
    tempAxes[1].normalize<3>();
    tempAxes[2].setCross(axes[0], axes[1]);
    tempAxes[2].normalize<3>();

    hkVector4f extents;
    hkVector4f position;
    FUN_1416a05d0(vertexArray, numVertices, striding, extents, tempAxes, position);

    return extents.horizontalMul<3>();
}
}   // namespace f4m_1416a0700

// @f4 0x1416a0b80
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1416a0b80 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

// src: PC_PDB_2019 0x1416a0b80
// takeStepAxes: build a stepped, orthonormal frame from two input axes.

void takeStepAxes(const hkVector4f* axesIn, const hkVector4f* direction,
                  hkVector4fParameter stepLength, hkVector4f* axesOut)
{
    for (int i = 0; i < 2; ++i)
    {
        axesOut[i] = axesIn[i];
        axesOut[i].addMul(direction[i], stepLength);
    }

    axesOut[0].normalize<3>();
    hkSimdFloat32 d = axesOut[1].dot3(axesOut[0]);
    axesOut[1].setSubMul(axesOut[1], axesOut[0], d);
    axesOut[1].normalize<3>();
    axesOut[2].setCross(axesOut[0], axesOut[1]);
    axesOut[2].normalize<3>();
}
}   // namespace f4m_1416a0b80
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
