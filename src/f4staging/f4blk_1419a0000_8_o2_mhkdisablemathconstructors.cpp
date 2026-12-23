// src/f4staging/f4blk_1419a0000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419a8e30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419a8e30 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaSkeleton;
class hkaSkeletonMapperData {
public:
    enum MappingType { HK_RAGDOLL_MAPPING, HK_RETARGETING_MAPPING };
    struct ChainMapping {
        short m_startBoneA, m_endBoneA, m_startBoneB, m_endBoneB;
        hkQsTransformf m_startAFromBTransform, m_endAFromBTransform;
    };
};

class hkaSkeletonMapperUtils {
    static void computeChainMapping(hkaSkeletonMapperData::MappingType type,
        const hkaSkeleton* skeletonA, const hkQsTransformf* poseA, short startA, short endA,
        const hkaSkeleton* skeletonB, const hkQsTransformf* poseB, short startB, short endB,
        hkaSkeletonMapperData::ChainMapping& mapAFromBOut);
    static void computeMappingTransform(hkaSkeletonMapperData::MappingType mappingType,
        const hkQsTransformf* poseA, short boneA, const hkQsTransformf* poseB, short boneB,
        hkQsTransformf& mapOut, float localSpaceTolerance, float defaultLocalSpaceScale);
};

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
};

// @f4-second-body 0x1419a9280
void FUN_1419a9280(const hkaSkeleton* skeleton, const hkQsTransformf* pose, short start, short end,
                   float& lengthOut, hkVector4f& posOut) {
    hkSimdFloat32 length;
    length.setZero();
    posOut.setZero();
    for (short bone = end; bone > start; bone = skeleton->m_parentIndices[bone]) {
        const hkQsTransformf& transform = pose[bone];
        const hkVector4f offset = posOut;
        posOut._setRotatedDir(transform.m_rotation, offset);
        posOut.add(transform.m_translation);
        length.add(transform.m_translation.length<3>());
    }
    lengthOut = length.getReal();
}

// src: PC_PDB_2019 0x1419a8e30
void hkaSkeletonMapperUtils::computeChainMapping(hkaSkeletonMapperData::MappingType type,
    const hkaSkeleton* skeletonA, const hkQsTransformf* poseA, short startA, short endA,
    const hkaSkeleton* skeletonB, const hkQsTransformf* poseB, short startB, short endB,
    hkaSkeletonMapperData::ChainMapping& mapAFromBOut) {
    mapAFromBOut.m_startBoneA = startA;
    mapAFromBOut.m_endBoneA = endA;
    mapAFromBOut.m_startBoneB = startB;
    mapAFromBOut.m_endBoneB = endB;
    computeMappingTransform(type, poseA, startA, poseB, startB, mapAFromBOut.m_startAFromBTransform, 1e-5f, 1.0f);

    float lengthA, lengthB;
    hkVector4f endPosA, endPosB;
    FUN_1419a9280(skeletonA, poseA, startA, endA, lengthA, endPosA);
    FUN_1419a9280(skeletonB, poseB, startB, endB, lengthB, endPosB);
    endPosA.normalize<3>();
    endPosB.normalize<3>();
    hkQuaternionf shortestRotation;
    hkQuaternionUtilImpl<float>::_computeShortestRotation(endPosB, endPosA, shortestRotation);
    hkQsTransformf& endTransform = mapAFromBOut.m_endAFromBTransform;
    endTransform.m_translation = shortestRotation.m_vec;
    hkVector4f length;
    length.setAll(lengthA);
    length.setReciprocal(length);
    endTransform.setScale(length);
    endTransform.m_rotation.setInverseMul(poseA[endA].m_rotation, poseB[endB].m_rotation);
}
}   // namespace f4m_1419a8e30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
