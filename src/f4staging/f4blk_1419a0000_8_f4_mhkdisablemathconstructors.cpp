// src/f4staging/f4blk_1419a0000_8_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419a8990
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419a8990 {
// src: rebuilt from the listing and PDB layouts; type 0 hand-inlines Havok 2014 SDK hkQsTransformf.inl:112-124 (setInverse) and :260-270 (setMul)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkaBone;
class hkaSkeleton;
class hkaSkeletonMapperData;
class hkaSkeletonMapperUtils;
class hkaSkeletonMapperData
{
public:
    struct ChainMapping;
    struct PartitionMappingRange;
    struct SimpleMapping;
    enum MappingType {};   // enumerators are not in the PDB facts
    // havok/source/animation/animation/mapper/hkaskeletonmapperdata.h:103  (size 0x8)
    struct PartitionMappingRange
    {
        int m_startMappingIndex;   // 0x0
        int m_numMappings;   // 0x4
    };
    // havok/source/animation/animation/mapper/hkaskeletonmapperdata.h:41  (size 0x40)
    struct SimpleMapping
    {
        short m_boneA;   // 0x0
        short m_boneB;   // 0x2
        hkQsTransformf m_aFromBTransform;   // 0x10
    };
    // havok/source/animation/animation/mapper/hkaskeletonmapperdata.h:66  (size 0x70)
    struct ChainMapping
    {
        short m_startBoneA;   // 0x0
        short m_endBoneA;   // 0x2
        short m_startBoneB;   // 0x4
        short m_endBoneB;   // 0x6
        hkQsTransformf m_startAFromBTransform;   // 0x10
        hkQsTransformf m_endAFromBTransform;   // 0x40
    };
    hkRefPtr<hkaSkeleton const > m_skeletonA;   // 0x0
    hkRefPtr<hkaSkeleton const > m_skeletonB;   // 0x8
    hkArray<short,hkContainerHeapAllocator> m_partitionMap;   // 0x10
    hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator> m_simpleMappingPartitionRanges;   // 0x20
    hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator> m_chainMappingPartitionRanges;   // 0x30
    hkArray<hkaSkeletonMapperData::SimpleMapping,hkContainerHeapAllocator> m_simpleMappings;   // 0x40
    hkArray<hkaSkeletonMapperData::ChainMapping,hkContainerHeapAllocator> m_chainMappings;   // 0x50
    hkArray<short,hkContainerHeapAllocator> m_unmappedBones;   // 0x60
    hkQsTransformf m_extractedMotionMapping;   // 0x70
    hkBool m_keepUnmappedLocal;   // 0xa0
    hkEnum<hkaSkeletonMapperData::MappingType,int> m_mappingType;   // 0xa4
};
class hkaSkeletonMapperUtils
{
public:
private:
    static void computeMappingTransform(hkaSkeletonMapperData::MappingType type, hkQsTransformf const & a, hkQsTransformf const & b, hkQsTransformf & mapOut, float tolerance, float defaultScaleR);   // the target
public:
};
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
};
extern "C" int FUN_1416ddfb0(int id, char const * description, char const * file, int line);   // hkError::messageAssert (its decorated name ?messageAssert@hkError@@SAHHPEBD0H@Z is not in the checker's symbol map, so the call binds by address)

void hkaSkeletonMapperUtils::computeMappingTransform(hkaSkeletonMapperData::MappingType type, hkQsTransformf const & a, hkQsTransformf const & b, hkQsTransformf & mapOut, float tolerance, float defaultScaleR)
{
    if (type == 0)
    {
        hkQsTransformf h;
        h.m_translation.setRotatedInverseDir(a.m_rotation, a.m_translation);
        h.m_translation.setNeg<4>(h.m_translation);
        h.m_rotation.setInverse(a.m_rotation);
        h.m_scale.setReciprocal(a.m_scale);
        h.m_scale.zeroComponent<3>();
        hkVector4f extraTrans;
        extraTrans._setRotatedDir(h.m_rotation, b.m_translation);
        mapOut.m_translation.setAdd(h.m_translation, extraTrans);
        mapOut.m_rotation.setMul(h.m_rotation, b.m_rotation);
        mapOut.m_scale.setMul(h.m_scale, b.m_scale);
    }
    else if (type == 1)
    {
        const hkSimdFloat32 tol = hkSimdFloat32::fromFloat(tolerance);
        if (!tol.isGreaterEqualZero())
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Tolerance must be positive";
            FUN_1416ddfb0(0xabba39c3, assertBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 1134);
        }
        const hkSimdFloat32 tolSq = tol * tol;
        const hkSimdFloat32 lenA = a.m_translation.lengthSquared<3>();
        const hkSimdFloat32 lenB = b.m_translation.lengthSquared<3>();
        const hkVector4fComparison aSmall = lenA.lessEqual(tolSq);
        const hkVector4fComparison bSmall = lenB.lessEqual(tolSq);
        hkVector4fComparison diff;
        diff.setXor(aSmall, bSmall);
        hkVector4fComparison either;
        either.setOr(aSmall, bSmall);
        if (diff.anyIsSet())
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Attempt to map a zero length bone to a non-zero length bone.  This may result in poor accuracy.";
            FUN_1416ddfb0(0xabba2b94, assertBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 1150);
        }
        hkSimdFloat32 def = hkSimdFloat32::fromFloat(defaultScaleR);
        hkSimdFloat32 ratio;
        ratio.setReciprocal(lenA);
        ratio = ratio * lenB;
        hkSimdFloat32 s = ratio.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        s.setSelect(either, def, s);
        mapOut.m_scale.setAll(s);
        mapOut.m_rotation.setMulInverse(b.m_rotation, a.m_rotation);
        mapOut.m_translation.setAddMul(b.m_translation, a.m_translation, -s);
    }
    else
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Unsupported mapping type";
        FUN_1416ddfb0(0xabbaef91, assertBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 1167);
    }
    if (!mapOut.isOk())
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Mapping is invalid";
        FUN_1416ddfb0(0xabba10fc, assertBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 1172);
    }
}
}   // namespace f4m_1419a8990
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
