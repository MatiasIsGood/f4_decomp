// src/f4staging/f4blk_1419a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419a88a0
namespace f4m_1419a88a0 {
class hkaSkeleton;

class hkaSkeletonMapperData
{
public:
    struct SimpleMapping
    {
        hkInt16 m_boneA;
        hkInt16 m_boneB;
        hkQsTransformf m_aFromBTransform;
    };

    struct ChainMapping
    {
        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };

    const hkaSkeleton* m_skeletonA;
    const hkaSkeleton* m_skeletonB;
    hkUint8 m_partitionData[0x30];
    hkArray<SimpleMapping> m_simpleMappings;
    hkArray<ChainMapping> m_chainMappings;
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    hkaSkeletonMapperData m_mapping;
};

class hkaSkeletonMapperUtils
{
public:
    static void scaleMapping(hkaSkeletonMapper& mapper, hkReal scale);
};

// src: PC_PDB_2019 0x1419a88a0
void hkaSkeletonMapperUtils::scaleMapping(hkaSkeletonMapper& mapper, hkReal scale)
{
    hkSimdFloat32 scaleFactor;
    scaleFactor.setFromFloat(scale);
    hkaSkeletonMapperData& mapping = mapper.m_mapping;
    hkArray<hkaSkeletonMapperData::SimpleMapping>& simpleMappings = mapping.m_simpleMappings;
    for (int i = 0; i < simpleMappings.getSize(); ++i) {
        hkVector4f& translation = simpleMappings.begin()[i].m_aFromBTransform.m_translation;
        translation.mul(scaleFactor);
    }

    for (int i = 0; i < mapping.m_chainMappings.getSize(); ++i) {
        mapping.m_chainMappings[i].m_startAFromBTransform.m_translation.mul(scaleFactor);
        hkQsTransformf& endTransform = mapping.m_chainMappings[i].m_endAFromBTransform;
        hkVector4f endTranslation = endTransform.getTranslation();
        endTranslation.mul(scaleFactor);
        endTransform.setTranslation(endTranslation);
    }
}
}   // namespace f4m_1419a88a0

// @f4 0x1419a8930
namespace f4m_1419a8930 {
class hkQsTransformf { public: uint64_t data[6]; };
class hkaSkeletonMapperData { public: enum MappingType { HK_RAGDOLL_MAPPING, HK_RETARGETING_MAPPING }; };
class hkaSkeletonMapperUtils {
private:
    static void computeMappingTransform(hkaSkeletonMapperData::MappingType mappingType, const hkQsTransformf& a, const hkQsTransformf& b, hkQsTransformf& out, float w1, float w2);
    static void computeMappingTransform(hkaSkeletonMapperData::MappingType mappingType, const hkQsTransformf* poseA, short boneA, const hkQsTransformf* poseB, short boneB, hkQsTransformf& out, float w1, float w2);
};

// src: PC_PDB_2019 0x1419a8930
void hkaSkeletonMapperUtils::computeMappingTransform(hkaSkeletonMapperData::MappingType mappingType, const hkQsTransformf* poseA, short boneA, const hkQsTransformf* poseB, short boneB, hkQsTransformf& out, float w1, float w2) {
    computeMappingTransform(mappingType, poseA[boneA], poseB[boneB], out, w1, w2);
}
}   // namespace f4m_1419a8930
