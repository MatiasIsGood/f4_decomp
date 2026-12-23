// src/f4staging/f4blk_142010000_1_o2_mhkmasktocmpfdat142eacf40.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142eacf40
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int DAT_142eacf40[16 * 4];

// @f4 0x142011070
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_142011070 {
// Havok's float comparison mask table for this unit, and its SSE float constants.

#define HK_MASKTOCMP_F DAT_142eacf40
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0


extern "C" const float DAT_142c4b18c;

// src: RTTI and reasoned constraint set layout
class hclConstraintSet : public hkReferencedObject
{
    hkStringPtr m_name;
    hkInt32 m_type;
};

// src: PC_PDB_2019 0x142011070
class hclVolumeConstraint : public hclConstraintSet
{
private:
    // src: Reasoned from the weighted frame contribution
    struct FrameData
    {
        hkVector4f m_frameVector;
        hkUint16 m_particleIndex;
        float m_weight;
    };

protected:
    void _calculateFrameRotation(hkTransformf& instanceTransform, hkMatrix3f& cachedEigenVec,
                                 const hkVector4f* positionsIn) const;

private:
    struct ApplyData;
    hkArray<FrameData, hkContainerHeapAllocator> m_frameDatas;
    hkArray<ApplyData, hkContainerHeapAllocator> m_applyDatas;
};

// Recover the rotation by removing the symmetric stretch from the weighted covariance.
// src: PC_PDB_2019 0x142011070
void hclVolumeConstraint::_calculateFrameRotation(hkTransformf& instanceTransform,
                                                  hkMatrix3f& cachedEigenVec,
                                                  const hkVector4f* positionsIn) const
{
    hkVector4f eps(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    hkVector4f accX(eps);
    hkVector4f accY(eps);
    hkVector4f accZ(eps);

    const int numFrames = m_frameDatas.getSize();
    const FrameData* frameData = m_frameDatas.begin();
    for (int i = 0; i < numFrames; ++i)
    {
        const FrameData& frame = *frameData;
        hkVector4f rel = positionsIn[frame.m_particleIndex];
        rel.sub(instanceTransform.getTranslation());

        hkVector4f frameX;
        hkVector4f frameY;
        hkVector4f frameZ;
        frameX.setBroadcast(0, frame.m_frameVector);
        frameY.setBroadcast(1, frame.m_frameVector);
        frameZ.setBroadcast(2, frame.m_frameVector);

        hkVector4f weight;
        weight.setAll(frame.m_weight);

        hkVector4f term;
        term.setMul(frameX, rel);
        term.mul(weight);
        accX.add(term);
        term.setMul(frameY, rel);
        term.mul(weight);
        accY.add(term);
        term.setMul(frameZ, rel);
        term.mul(weight);
        accZ.add(term);
        ++frameData;
    }

    hkMatrix3f rotation;
    rotation.setCols(accX, accY, accZ);

    hkMatrix3f rigidTransformTrans;
    rigidTransformTrans = rotation;
    rigidTransformTrans.transpose();

    hkMatrix3f M;
    M.setMul(rigidTransformTrans, rotation);

    hkVector4f eigenVal;
    M.diagonalizeSymmetricWarmStart(cachedEigenVec, eigenVal, 20, DAT_142c4b18c);

    hkVector4f eigenValSq;
    eigenVal.setAbs(eigenVal);
    eigenValSq.setSqrt(eigenVal);
    eigenValSq.add(eps);

    hkMatrix3f eigenValDiag;
    eigenValDiag.setDiagonalMul(eigenValSq, hkMatrix3f::getIdentity());

    hkMatrix3f cachedEigenVecTrans;
    cachedEigenVecTrans = cachedEigenVec;
    cachedEigenVecTrans.transpose();

    hkMatrix3f symmetricInv;
    symmetricInv.setMul(eigenValDiag, cachedEigenVecTrans);
    symmetricInv.setMul(cachedEigenVec, symmetricInv);
    symmetricInv.invertSymmetric();

    hkMatrix3f frameRotation;
    frameRotation.setMul(rotation, symmetricInv);

    hkMatrix3f& outRotation = instanceTransform.getRotation();
    outRotation = frameRotation;
}
}   // namespace f4m_142011070
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
