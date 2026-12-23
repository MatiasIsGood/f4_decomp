// src/f4staging/f4blk_142010000_1_o2_mhkmasktocmpfdat142ead080.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142ead080
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int DAT_142ead080[16*4];

// @f4 0x1420113b0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1420113b0 {
#define HK_MASKTOCMP_F DAT_142ead080
   // float comparison mask table

extern "C" const hkVector4f DAT_143828680;   // g_vectorfConstants[HK_QUADREAL_EPS]

void FUN_14169cdf0(hkMatrix3f& m, const hkMatrix3f& a);   // hkMatrix3f::add

// src: PC_PDB_2019 0x1420113b0 (layouts from the same symbols)
class hclConstraintSet : public hkReferencedObject
{
public:
    const char* m_name;         // 10
    hkUint32 m_constraintId;    // 18
    int m_type;                 // 1c
};

class hclVolumeConstraintMx : public hclConstraintSet
{
public:
    struct FrameBatchData;
    struct FrameSingleData
    {
        hkVector4f m_frameVector;   // 00
        hkUint16 m_particleIndex;   // 10
        hkFloat32 m_weight;         // 14
    };

    void _calculateSinglesOptimalRigidTransform(const hkTransformf& instanceTransform, hkMatrix3f& rigidTransform, const hkVector4f* positionsIn) const;

    hkArray<FrameBatchData, hkContainerHeapAllocator> m_frameBatchDatas;     // 20
    hkArray<FrameSingleData, hkContainerHeapAllocator> m_frameSingleDatas;   // 30
};

// src: PC_PDB_2019 0x1420113b0
void hclVolumeConstraintMx::_calculateSinglesOptimalRigidTransform(const hkTransformf& instanceTransform, hkMatrix3f& rigidTransform, const hkVector4f* positionsIn) const
{
    hkVector4f col0 = DAT_143828680;
    hkVector4f col1 = col0;
    hkVector4f col2 = col0;

    const int numSingles = m_frameSingleDatas.getSize();
    const FrameSingleData* data = m_frameSingleDatas.begin();
    for (int i = 0; i < numSingles; i++, data++)
    {
        hkVector4f diff;
        diff.setSub(positionsIn[data->m_particleIndex], instanceTransform.getTranslation());
        const hkVector4f& frame = data->m_frameVector;
        const hkSimdFloat32 x = frame.getComponent(0);
        const hkSimdFloat32 y = frame.getComponent(1);
        const hkSimdFloat32 z = frame.getComponent(2);
        hkSimdFloat32 weight; weight.setFromFloat(data->m_weight);

        hkVector4f v;
        v.setMul(x, diff); v.mul(weight); col0.add(v);
        v.setMul(y, diff); v.mul(weight); col1.add(v);
        v.setMul(z, diff); v.mul(weight); col2.add(v);
    }

    hkMatrix3f singlesRigidTransform;
    singlesRigidTransform.setCols(col0, col1, col2);
    FUN_14169cdf0(rigidTransform, singlesRigidTransform);
}
}   // namespace f4m_1420113b0
#pragma pop_macro("HK_MASKTOCMP_F")
