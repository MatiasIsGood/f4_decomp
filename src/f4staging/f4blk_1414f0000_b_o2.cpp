// src/f4staging/f4blk_1414f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414fb320
namespace f4m_1414fb320 {
extern __declspec(align(16)) const float DAT_142dbc410[4];

// Each lane is split into two signed-convertible 16-bit halves.
static __forceinline void ConvertUnsignedLanes(const hkIntVector& vector, hkVector4f& vOut)
{
    hkQuadUint hi = _mm_srli_epi32(vector.m_quad, 16);
    hkQuadUint lo = _mm_srli_epi32(_mm_slli_epi32(vector.m_quad, 16), 16);
    __m128 fHi = _mm_mul_ps(_mm_cvtepi32_ps(hi), *reinterpret_cast<const __m128*>(DAT_142dbc410));
    __m128 fLo = _mm_cvtepi32_ps(lo);
    __m128 result = _mm_add_ps(fHi, fLo);
    vOut.m_quad = result;
}

class hknpMinMaxQuadTree
{
public:
    struct MinMaxLevel
    {
        hkUint32* m_minMaxTerrainCells;
        hkUint64 m_uiUnknown08;   // meaning unknown
        hkUint16 m_xRes;
        hkUint16 m_zRes;
    };

    void getMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const;

    hkArray<MinMaxLevel, hkContainerHeapAllocator> m_coarseTreeData;
    hkVector4f m_offset;
    float m_multiplier;
    float m_invMultiplier;
};

// src: PC_PDB_2019 0x1414fb320
void hknpMinMaxQuadTree::getMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const
{
    const MinMaxLevel& coarseLevel = m_coarseTreeData[level];
    if (x < coarseLevel.m_xRes && z < coarseLevel.m_zRes)
    {
        const int index = (x * coarseLevel.m_zRes + z) * 4;
        hkIntVector minMax;
        minMax.loadNotAligned<4>(&coarseLevel.m_minMaxTerrainCells[index]);

        const hkSimdFloat32 multiplier = hkSimdFloat32::fromFloat(m_multiplier);
        hkIntVector minIntVector;
        hkIntVector maxIntVector;
        hkVector4f minF;
        hkVector4f maxF;

        minIntVector.setConvertLowerU16ToU32(minMax);
        ConvertUnsignedLanes(minIntVector, minF);
        minOut->setAddMul(m_offset, minF, multiplier);
        maxIntVector.setConvertUpperU16ToU32(minMax);
        ConvertUnsignedLanes(maxIntVector, maxF);
        maxOut->setAddMul(m_offset, maxF, multiplier);

    }
}
}   // namespace f4m_1414fb320
