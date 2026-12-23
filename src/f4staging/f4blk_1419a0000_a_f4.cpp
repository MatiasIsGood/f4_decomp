// src/f4staging/f4blk_1419a0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419aa010
namespace f4m_1419aa010 {
// Copying skeleton mapper build parameters: the skeletons, name comparison function, tolerances, detection switches,
// mapping type and motion extraction settings are copied directly; the user mapping and chain lists are assigned.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class hkaSkeleton;

class hkaSkeletonMapperData
{
public:
    enum MappingType
    {
        HK_RAGDOLL_MAPPING,
        HK_RETARGETING_MAPPING
    };
};

class hkaSkeletonMapperUtils
{
public:
    struct UserMapping
    {
        const char* m_boneIn;
        const char* m_boneOut;
    };

    struct UserChain
    {
        const char* m_start;
        const char* m_end;
    };

    struct ExtractedMotionParams
    {
        int m_value00;   // field names not known
        int m_value04;
        int m_value08;
        int m_value0C;
        int m_value10;
    };

    typedef int(__cdecl* CompareNamesFunction)(const char* str1, const char* str2);

    struct Params
    {
        Params(const Params& other);

        const hkaSkeleton* m_skeletonA;
        const hkaSkeleton* m_skeletonB;
        CompareNamesFunction m_compareNames;
        hkReal m_positionMatchTolerance;
        hkReal m_rotationMatchTolerance;
        hkArray<UserMapping, ContainerHeap> m_userPartitionMappingsAtoB;
        hkArray<UserChain, ContainerHeap> m_userChains;
        hkArray<UserMapping, ContainerHeap> m_userMappingsAtoB;
        hkArray<UserMapping, ContainerHeap> m_userMappingsBtoA;
        hkBool m_autodetectPartitionMap;
        hkBool m_autodetectSimple;
        hkBool m_autodetectChains;
        hkEnum<hkaSkeletonMapperData::MappingType, hkInt32> m_mappingType;
        ExtractedMotionParams m_motionParams;
    };
};

// src: PC_PDB_2019 0x1419aa010
hkaSkeletonMapperUtils::Params::Params(const Params& other)
    : m_skeletonA(other.m_skeletonA), m_skeletonB(other.m_skeletonB), m_compareNames(other.m_compareNames),
      m_positionMatchTolerance(other.m_positionMatchTolerance), m_rotationMatchTolerance(other.m_rotationMatchTolerance),
      m_autodetectPartitionMap(other.m_autodetectPartitionMap), m_autodetectSimple(other.m_autodetectSimple),
      m_autodetectChains(other.m_autodetectChains), m_mappingType(other.m_mappingType), m_motionParams(other.m_motionParams)
{
    m_userPartitionMappingsAtoB = other.m_userPartitionMappingsAtoB;
    m_userChains = other.m_userChains;
    m_userMappingsAtoB = other.m_userMappingsAtoB;
    m_userMappingsBtoA = other.m_userMappingsBtoA;
}
}   // namespace f4m_1419aa010
