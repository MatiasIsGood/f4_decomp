// src/f4staging/f4blk_140260000_c_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"

// @f4 0x14026c160
namespace f4m_14026c160 {
extern float DAT_1458e1328;          // fBS2HkScaleSC
extern hkQuadReal DAT_142dc0030;     // hkIntSpaceUtil::s_aabb16Max
extern hkQuadReal DAT_142c67d70;     // hkIntVector::setConvertF32toS32 two31

struct hkAabb16
{
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

struct hkIntSpaceUtil
{
    hkVector4 m_bitOffsetLow;
    hkVector4 m_bitOffsetHigh;
    hkVector4 m_bitScale;
    hkVector4 m_bitScaleInv;
    hkAabb m_aabb;
};

struct hknpBSWorld
{
    unsigned char m_pad[0x180];
    hkIntSpaceUtil m_intSpaceUtil;
};

const hknpBSWorld* FUN_140274b10();

namespace NVFlex
{
class Simulation
{
public:
    hkAabb* computeBounds(hkAabb* bounds, hkAabb16& aabb);

private:
    unsigned char m_pad[0x738];
    NiPoint3* simLower;
    NiPoint3* simUpper;
};
}

// src: PC_PDB_2019 0x14026c160
hkAabb* NVFlex::Simulation::computeBounds(hkAabb* bounds, hkAabb16& aabb)
{
    const hknpBSWorld* world = FUN_140274b10();
    if (!world)
        return bounds;

    const float scale = DAT_1458e1328;

    hkVector4 aabbMin;
    aabbMin.m_quad.m128_f32[0] = scale * simLower->x;
    aabbMin.m_quad.m128_f32[1] = scale * simLower->y;
    aabbMin.m_quad.m128_f32[2] = scale * simLower->z;
    aabbMin.m_quad.m128_f32[3] = 0.0f;

    hkVector4 aabbMax;
    aabbMax.m_quad.m128_f32[0] = scale * simUpper->x;
    aabbMax.m_quad.m128_f32[1] = scale * simUpper->y;
    aabbMax.m_quad.m128_f32[2] = scale * simUpper->z;
    aabbMax.m_quad.m128_f32[3] = 0.0f;

    bounds->m_min = aabbMin;
    bounds->m_max = aabbMax;

    const hkIntSpaceUtil& intSpaceUtil = world->m_intSpaceUtil;

    hkVector4 mi;
    mi.setAdd(intSpaceUtil.m_bitOffsetLow, aabbMin);

    hkVector4 ma;
    ma.setAdd(intSpaceUtil.m_bitOffsetHigh, aabbMax);

    mi.mul(intSpaceUtil.m_bitScale);
    ma.mul(intSpaceUtil.m_bitScale);

    hkVector4 minVal;
    minVal.setZero();

    hkVector4 maxVal;
    maxVal.m_quad = DAT_142dc0030;

    mi.setMax(minVal, mi);
    ma.setMax(minVal, ma);

    mi.setMin(maxVal, mi);
    ma.setMin(maxVal, ma);

    hkIntVector imi;
    imi.m_quad = _mm_xor_si128(_mm_cvttps_epi32(mi.m_quad),
                               _mm_castps_si128(_mm_cmple_ps(DAT_142c67d70, mi.m_quad)));

    hkIntVector ima;
    ima.m_quad = _mm_xor_si128(_mm_cvttps_epi32(ma.m_quad),
                               _mm_castps_si128(_mm_cmple_ps(DAT_142c67d70, ma.m_quad)));

    ((hkIntVector&)aabb).setConvertU32ToU16(imi, ima);

    return bounds;
}
}   // namespace f4m_14026c160
