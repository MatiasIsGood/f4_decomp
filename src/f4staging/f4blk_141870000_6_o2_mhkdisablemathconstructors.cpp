// src/f4staging/f4blk_141870000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141876e40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141876e40 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkaSkeletonMapper::setMulWithScaling (0x141876e40, 158 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?setMulWithScaling@hkaSkeletonMapper@@CAXW4MappingType@hkaSkeletonMapperData@@AEAVhkQsTransformf@@AEBV4@2@Z
// signature:  private: static void __cdecl hkaSkeletonMapper::setMulWithScaling(enum hkaSkeletonMapperData::MappingType,class hkQsTransformf &,class hkQsTransformf const &,class hkQsTransformf const &)
// params:     hkaSkeletonMapperData::MappingType type, hkQsTransformf & dst, hkQsTransformf const & map, hkQsTransformf const & src
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// lines:      7 statement groups from the dev PDB line table (1.10.155 rva 0x1876e30, identical)
//   +0x00..+0x03 hkaskeletonmapper.cpp:1106  1 ins
//   +0x04..+0x17 hkaskeletonmapper.cpp:1110  5 ins
//   +0x18..+0x8b hkaskeletonmapper.cpp:1113  34 ins
//   +0x8c..+0x90 hkaskeletonmapper.cpp:1116  1 ins
//   +0x91..+0x94 hkaskeletonmapper.cpp:1117  1 ins
//   +0x95..+0x98 hkaskeletonmapper.cpp:1116  1 ins
//   +0x99..+0x9d hkaskeletonmapper.cpp:1117  2 ins
//   statement order: 1106 1110 1113 1116 1117 1116 1117
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkaSkeletonMapper.obj  (module hkaSkeletonMapper.obj, compiler 17.0.61030.0, build_diff identical, tier high)
// source:     Havok/Animation/Animation/Mapper/hkaSkeletonMapper.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuAnimation/Animation/hkaAnimation.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_ANIMATION_BUILD _UNICODE UNICODE
// class hdr:  havok/source/animation/animation/mapper/hkaskeletonmapper.h:23
// types:      9 defined here, 1 forward-declared, 1 enums
// enums:      hkaSkeletonMapperData::MappingType (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkLocalFrame;
class hkaBone;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkaSkeletonMapperData;
// havok/source/animation/animation/mapper/hkaskeletonmapperdata.h:23  (size 0xb0)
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
// havok/source/animation/animation/mapper/hkaskeletonmapper.h:23  (size 0xc0)
class hkaSkeletonMapper : public hkReferencedObject
{
public:
private:
    static void setMulWithScaling(hkaSkeletonMapperData::MappingType type, hkQsTransformf & dst, hkQsTransformf const & map, hkQsTransformf const & src);   // the target
public:
    hkaSkeletonMapperData m_mapping;   // 0x10
};
// havok/source/animation/animation/rig/hkaskeleton.h:29  (size 0x88)
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    // havok/source/animation/animation/rig/hkaskeleton.h:41  (size 0x10)
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;   // 0x0
        short m_boneIndex;   // 0x8
    };
    // havok/source/animation/animation/rig/hkaskeleton.h:57  (size 0x10)
    struct Partition
    {
        hkStringPtr m_name;   // 0x0
        short m_startBoneIndex;   // 0x8
        short m_numBones;   // 0xa
    };
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
};
// havok/source/animation/animation/rig/hkabone.h:17  (size 0x10)
class hkaBone
{
public:
    hkStringPtr m_name;   // 0x0
    hkBool m_lockTranslation;   // 0x8
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkaSkeletonMapper hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 192 ? 1 : -1];
typedef char hkl_off0_m_mapping[offsetof(hkl_t0, m_mapping) == 16 ? 1 : -1];
typedef hkaSkeletonMapperData hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 176 ? 1 : -1];
typedef char hkl_off1_m_skeletonA[offsetof(hkl_t1, m_skeletonA) == 0 ? 1 : -1];
typedef char hkl_off1_m_skeletonB[offsetof(hkl_t1, m_skeletonB) == 8 ? 1 : -1];
typedef char hkl_off1_m_partitionMap[offsetof(hkl_t1, m_partitionMap) == 16 ? 1 : -1];
typedef char hkl_off1_m_simpleMappingPartitionRanges[offsetof(hkl_t1, m_simpleMappingPartitionRanges) == 32 ? 1 : -1];
typedef char hkl_off1_m_chainMappingPartitionRanges[offsetof(hkl_t1, m_chainMappingPartitionRanges) == 48 ? 1 : -1];
typedef char hkl_off1_m_simpleMappings[offsetof(hkl_t1, m_simpleMappings) == 64 ? 1 : -1];
typedef char hkl_off1_m_chainMappings[offsetof(hkl_t1, m_chainMappings) == 80 ? 1 : -1];
typedef char hkl_off1_m_unmappedBones[offsetof(hkl_t1, m_unmappedBones) == 96 ? 1 : -1];
typedef char hkl_off1_m_extractedMotionMapping[offsetof(hkl_t1, m_extractedMotionMapping) == 112 ? 1 : -1];
typedef char hkl_off1_m_keepUnmappedLocal[offsetof(hkl_t1, m_keepUnmappedLocal) == 160 ? 1 : -1];
typedef char hkl_off1_m_mappingType[offsetof(hkl_t1, m_mappingType) == 164 ? 1 : -1];
typedef hkaSkeleton hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 136 ? 1 : -1];
typedef char hkl_off2_m_name[offsetof(hkl_t2, m_name) == 16 ? 1 : -1];
typedef char hkl_off2_m_parentIndices[offsetof(hkl_t2, m_parentIndices) == 24 ? 1 : -1];
typedef char hkl_off2_m_bones[offsetof(hkl_t2, m_bones) == 40 ? 1 : -1];
typedef char hkl_off2_m_referencePose[offsetof(hkl_t2, m_referencePose) == 56 ? 1 : -1];
typedef char hkl_off2_m_referenceFloats[offsetof(hkl_t2, m_referenceFloats) == 72 ? 1 : -1];
typedef char hkl_off2_m_floatSlots[offsetof(hkl_t2, m_floatSlots) == 88 ? 1 : -1];
typedef char hkl_off2_m_localFrames[offsetof(hkl_t2, m_localFrames) == 104 ? 1 : -1];
typedef char hkl_off2_m_partitions[offsetof(hkl_t2, m_partitions) == 120 ? 1 : -1];
typedef hkaBone hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 16 ? 1 : -1];
typedef char hkl_off3_m_name[offsetof(hkl_t3, m_name) == 0 ? 1 : -1];
typedef char hkl_off3_m_lockTranslation[offsetof(hkl_t3, m_lockTranslation) == 8 ? 1 : -1];
typedef hkaSkeleton::LocalFrameOnBone hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 16 ? 1 : -1];
typedef char hkl_off4_m_localFrame[offsetof(hkl_t4, m_localFrame) == 0 ? 1 : -1];
typedef char hkl_off4_m_boneIndex[offsetof(hkl_t4, m_boneIndex) == 8 ? 1 : -1];
typedef hkaSkeleton::Partition hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 16 ? 1 : -1];
typedef char hkl_off5_m_name[offsetof(hkl_t5, m_name) == 0 ? 1 : -1];
typedef char hkl_off5_m_startBoneIndex[offsetof(hkl_t5, m_startBoneIndex) == 8 ? 1 : -1];
typedef char hkl_off5_m_numBones[offsetof(hkl_t5, m_numBones) == 10 ? 1 : -1];
typedef hkaSkeletonMapperData::PartitionMappingRange hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 8 ? 1 : -1];
typedef char hkl_off6_m_startMappingIndex[offsetof(hkl_t6, m_startMappingIndex) == 0 ? 1 : -1];
typedef char hkl_off6_m_numMappings[offsetof(hkl_t6, m_numMappings) == 4 ? 1 : -1];
typedef hkaSkeletonMapperData::SimpleMapping hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 64 ? 1 : -1];
typedef char hkl_off7_m_boneA[offsetof(hkl_t7, m_boneA) == 0 ? 1 : -1];
typedef char hkl_off7_m_boneB[offsetof(hkl_t7, m_boneB) == 2 ? 1 : -1];
typedef char hkl_off7_m_aFromBTransform[offsetof(hkl_t7, m_aFromBTransform) == 16 ? 1 : -1];
typedef hkaSkeletonMapperData::ChainMapping hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 112 ? 1 : -1];
typedef char hkl_off8_m_startBoneA[offsetof(hkl_t8, m_startBoneA) == 0 ? 1 : -1];
typedef char hkl_off8_m_endBoneA[offsetof(hkl_t8, m_endBoneA) == 2 ? 1 : -1];
typedef char hkl_off8_m_startBoneB[offsetof(hkl_t8, m_startBoneB) == 4 ? 1 : -1];
typedef char hkl_off8_m_endBoneB[offsetof(hkl_t8, m_endBoneB) == 6 ? 1 : -1];
typedef char hkl_off8_m_startAFromBTransform[offsetof(hkl_t8, m_startAFromBTransform) == 16 ? 1 : -1];
typedef char hkl_off8_m_endAFromBTransform[offsetof(hkl_t8, m_endAFromBTransform) == 64 ? 1 : -1];

void hkaSkeletonMapper::setMulWithScaling(hkaSkeletonMapperData::MappingType type, hkQsTransformf& dst, const hkQsTransformf& map, const hkQsTransformf& src)
{
	dst.m_translation.setAddMul(map.m_translation, src.m_translation, map.m_scale);
	dst.m_rotation.setMul(map.m_rotation, src.m_rotation);
	dst.m_scale = src.m_scale;
}

}   // namespace f4m_141876e40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
