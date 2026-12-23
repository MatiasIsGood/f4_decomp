// src/f4staging/f4blk_141870000_3_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418733e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418733e0 {
// src: Havok 2014.1.0 SDK Animation/Animation/Mapper/hkaSkeletonMapper.h:60-64 (mapPose signature);
// layouts and offsets from PC_PDB_2019 via donors/141876e40.cpp (same TU, hkaSkeletonMapper.obj);
// body structure from the fnv twin at /tmp/fnvfull/src/fallout/ai/actor_o2_nood_variant.cpp:3386-3529,
// verified against the 1.10.163 listing at 0x1418733e0.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkLocalFrame;
class hkaBone;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkaSkeletonMapperData;
// src: Havok 2014.1.0 SDK Animation/Animation/Mapper/hkaSkeletonMapperData.h (member order; offsets from the listing)
class hkaSkeletonMapperData
{
public:
    struct ChainMapping;
    struct PartitionMappingRange;
    struct SimpleMapping;
    enum MappingType
    {
        HK_RAGDOLL_MAPPING = 0,
        HK_RETARGETING_MAPPING = 1
    };
    // src: Havok 2014.1.0 SDK Animation/Animation/Mapper/hkaSkeletonMapperData.h
    struct PartitionMappingRange
    {
        int m_startMappingIndex;   // 0x0
        int m_numMappings;   // 0x4
    };
    // src: Havok 2014.1.0 SDK Animation/Animation/Mapper/hkaSkeletonMapperData.h
    struct SimpleMapping
    {
        short m_boneA;   // 0x0
        short m_boneB;   // 0x2
        hkQsTransformf m_aFromBTransform;   // 0x10
    };
    // src: Havok 2014.1.0 SDK Animation/Animation/Mapper/hkaSkeletonMapperData.h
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
// src: Havok 2014.1.0 SDK Animation/Animation/Mapper/hkaSkeletonMapper.h:23-45,226
class hkaSkeletonMapper : public hkReferencedObject
{
public:
    enum ConstraintSource
    {
        NO_CONSTRAINTS = 0,
        REFERENCE_POSE = 1,
        CURRENT_POSE = 2
    };
    void mapPose(const hkQsTransformf* poseAModelSpace, const hkQsTransformf* originalPoseBLocalSpace, hkQsTransformf* poseBModelSpace, ConstraintSource source) const;   // the target 0x1418733e0
    hkaSkeletonMapperData m_mapping;   // 0x10
};
// src: Havok 2014.1.0 SDK Animation/Animation/Rig/hkaSkeleton.h (member order; verified offsets from donors/141876e40.cpp)
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;   // 0x0
        short m_boneIndex;   // 0x8
    };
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
// src: Havok 2014.1.0 SDK Animation/Animation/Rig/hkaBone.h
class hkaBone
{
public:
    hkStringPtr m_name;   // 0x0
    hkBool m_lockTranslation;   // 0x8
};

// src: Havok 2014.1.0 SDK Animation/Animation/Utils/hkaSkeletonUtils.h (callee signatures; addresses in the shared map)
class hkaSkeletonUtils
{
public:
    static hkBool getBoneChain(const hkaSkeleton& skeleton, short startBoneIndex, short endBoneIndex, hkArray<short,hkContainerHeapAllocator>& chainBones);   // callee 0x141886730
    static void enforceSkeletonConstraintsModelSpace(const hkaSkeleton& skeleton, hkQsTransformf* poseBModelSpace);   // callee 0x1418863a0
    static void enforcePoseConstraintsModelSpace(const hkaSkeleton& skeleton, const hkQsTransformf* originalPoseBLocalSpace, hkQsTransformf* poseBModelSpace);   // callee 0x141886510
};

// src: PC_PDB_2019 _normalize3TwoAtOnce (static, params A and B) at 0x141876ef0 in this TU (next to
// setMulWithScaling at 0x141876e40); it has no entry in the shared map, so it is carried here by address
// and defined with its body, as the listing shows: both squared lengths packed into one vector, one
// reciprocal square root with midpoint refinement, then both vectors scaled in place.
static void FUN_141876ef0(hkVector4f& A, hkVector4f& B)
{
    hkVector4f lenSq;
    lenSq.setAll(A.lengthSquared<3>());
    lenSq.setXYZ_W(lenSq, B.lengthSquared<3>());
    const hkSimdFloat32 invLenSq = hkSimdFloat32::convert(lenSq.m_quad).sqrtInverse<HK_ACC_MID,HK_SQRT_SET_ZERO>();
    hkVector4f invLenSqVec;
    invLenSqVec.m_quad = invLenSq.m_real;
    A.mul(invLenSqVec.getComponent<0>());
    B.mul(invLenSqVec.getComponent<3>());
}

// src: Havok 2014.1.0 SDK Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// src: Havok 2014.1.0 hkMonitorStream / hkTimerEntry layout; the record helpers below are the game's inlined
// HK_TIMER_BEGIN_LIST / HK_TIMER_SPLIT_LIST / HK_TIMER_END_LIST expansions (label store, __rdtsc tick store,
// cursor advance), as in donors/141efe840.cpp. TimerBeginListCommand is 0x18 bytes, TimerCommand 0x10.
struct hkTimerEntry { const char* m_label; unsigned int m_ticks; unsigned int m_ticks1; };
struct hkTimerBeginListEntry { const char* m_label; unsigned int m_ticks; unsigned int m_ticks1; const char* m_nameOfFirstSplit; };
struct hkMonitorStreamHolder { unsigned __int64 m_start; hkTimerEntry* m_cursor; unsigned __int64 m_pad; hkTimerEntry* m_end; };
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
// src: the thread-local hkMonitorStream instance slot read at every timer site in the listing (DAT_145b02f18).
extern unsigned long DAT_145b02f18;
// src: the HK_TIMER_END_LIST label "lt" (command "l" + type "t" + empty name) at 0x142dba830 in the listing.
extern const char DAT_142dba830[];


// src: Havok 2014.1.0 SDK Animation/Animation/Mapper/hkaSkeletonMapper.cpp, mapPose (model-space mapping)
void hkaSkeletonMapper::mapPose(const hkQsTransformf* poseAModelSpace, const hkQsTransformf* originalPoseBLocalSpace, hkQsTransformf* poseBModelSpace, ConstraintSource source) const
{
    {
        hkMonitorStreamHolder& mStream = *(hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18);
        if (mStream.m_cursor < mStream.m_end)
        {
            hkTimerBeginListEntry* h = reinterpret_cast<hkTimerBeginListEntry*>(mStream.m_cursor);
            h->m_label = "LtMapPoseModelSpace";
            h->m_nameOfFirstSplit = "Stinit";
            h->m_ticks = (unsigned int)__rdtsc();
            mStream.m_cursor = reinterpret_cast<hkTimerEntry*>(h + 1);
        }
    }

    {
        {
        hkMonitorStreamHolder& mStream = *(hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18);
        if (mStream.m_cursor < mStream.m_end)
        {
            hkTimerEntry* h = reinterpret_cast<hkTimerEntry*>(mStream.m_cursor);
            h->m_label = "StsimpleMappings";
            h->m_ticks = (unsigned int)__rdtsc();
            mStream.m_cursor = h + 1;
        }
    }

        const int numSimpleMappings = m_mapping.m_simpleMappings.getSize();
        for (int i = 0; i < numSimpleMappings; i++)
        {
            hkMath::prefetch128((const char*)&m_mapping.m_simpleMappings[i] + 128);
            const hkaSkeletonMapperData::SimpleMapping& simpleMapping = m_mapping.m_simpleMappings[i];
            poseBModelSpace[simpleMapping.m_boneB].setMul(poseAModelSpace[simpleMapping.m_boneA], simpleMapping.m_aFromBTransform);
            hkMath::prefetch128((const char*)&poseAModelSpace[simpleMapping.m_boneA] + 128);
            hkMath::prefetch128((const char*)&poseBModelSpace[simpleMapping.m_boneB] + 128);
        }
    }

    {
        {
        hkMonitorStreamHolder& mStream = *(hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18);
        if (mStream.m_cursor < mStream.m_end)
        {
            hkTimerEntry* h = reinterpret_cast<hkTimerEntry*>(mStream.m_cursor);
            h->m_label = "StchainMappings";
            h->m_ticks = (unsigned int)__rdtsc();
            mStream.m_cursor = h + 1;
        }
    }

        const int numChainMappings = m_mapping.m_chainMappings.getSize();
        for (int i = 0; i < numChainMappings; i++)
        {
            const hkaSkeletonMapperData::ChainMapping& chainMapping = m_mapping.m_chainMappings[i];
            const short startBoneA = chainMapping.m_startBoneA;
            const short endBoneA = chainMapping.m_endBoneA;
            const short startBoneB = chainMapping.m_startBoneB;
            const short endBoneB = chainMapping.m_endBoneB;

            poseBModelSpace[startBoneB].setMul(poseAModelSpace[startBoneA], chainMapping.m_startAFromBTransform);

            hkLocalArray<short> chainBones(endBoneB - startBoneB + 1);
            hkaSkeletonUtils::getBoneChain(*m_mapping.m_skeletonB.val(), startBoneB, endBoneB, chainBones);

            hkVector4f currentEndModelSpacePos;
            currentEndModelSpacePos = originalPoseBLocalSpace[endBoneB].m_translation;
            for (int b = chainBones.getSize() - 2; b >= 1; b--)
            {
                const short bone = chainBones[b];
                currentEndModelSpacePos._setTransformedPos(originalPoseBLocalSpace[bone], currentEndModelSpacePos);
            }
            currentEndModelSpacePos._setTransformedPos(poseBModelSpace[startBoneB], currentEndModelSpacePos);

            {
                const hkVector4f& startModelSpacePos = poseBModelSpace[startBoneB].m_translation;
                hkQsTransformf desiredEndModelSpace;
                desiredEndModelSpace.setMul(poseAModelSpace[endBoneA], chainMapping.m_endAFromBTransform);
                const hkVector4f& desiredEndModelSpacePos = desiredEndModelSpace.m_translation;

                hkVector4f currentDirection;
                currentDirection.setSub(currentEndModelSpacePos, startModelSpacePos);
                hkVector4f desiredDirection;
                desiredDirection.setSub(desiredEndModelSpacePos, startModelSpacePos);

                hkQuaternionf rotationQuaternion;
                if (currentDirection.allExactlyEqualZero<3>() | desiredDirection.allExactlyEqualZero<3>())
                {
                    rotationQuaternion.setIdentity();
                }
                else
                {
                    FUN_141876ef0(currentDirection, desiredDirection);
                    hkQuaternionUtil::_computeShortestRotation(currentDirection, desiredDirection, rotationQuaternion);
                }
                hkQuaternionf currentRot = poseBModelSpace[startBoneB].m_rotation;
                hkQuaternionf temp;
                temp.setMul(rotationQuaternion, currentRot);
                poseBModelSpace[startBoneB].m_rotation = temp;
            }

            for (int b = 1; b < chainBones.getSize() - 1; b++)
            {
                const short childIdx = chainBones[b];
                const short parentIdx = chainBones[b - 1];
                const hkQsTransformf& parentFromChild = originalPoseBLocalSpace[childIdx];
                const hkQsTransformf& modelFromParent = poseBModelSpace[parentIdx];
                poseBModelSpace[childIdx].setMul(modelFromParent, parentFromChild);
            }
        }
    }

    {
        {
        hkMonitorStreamHolder& mStream = *(hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18);
        if (mStream.m_cursor < mStream.m_end)
        {
            hkTimerEntry* h = reinterpret_cast<hkTimerEntry*>(mStream.m_cursor);
            h->m_label = "StunmappedBones";
            h->m_ticks = (unsigned int)__rdtsc();
            mStream.m_cursor = h + 1;
        }
    }

        const int numUnmappedBones = m_mapping.m_unmappedBones.getSize();
        if (m_mapping.m_keepUnmappedLocal)
        {
            for (int i = 0; i < numUnmappedBones; i++)
            {
                const short boneIdx = m_mapping.m_unmappedBones[i];
                const short parentIdx = m_mapping.m_skeletonB.val()->m_parentIndices[boneIdx];
                if (parentIdx != -1)
                {
                    const hkQsTransformf& parentFromChild = originalPoseBLocalSpace[boneIdx];
                    const hkQsTransformf& modelFromParent = poseBModelSpace[parentIdx];
                    poseBModelSpace[boneIdx].setMul(modelFromParent, parentFromChild);
                }
                else
                {
                    poseBModelSpace[boneIdx] = originalPoseBLocalSpace[boneIdx];
                }
            }
        }
    }

    {
        {
        hkMonitorStreamHolder& mStream = *(hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18);
        if (mStream.m_cursor < mStream.m_end)
        {
            hkTimerEntry* h = reinterpret_cast<hkTimerEntry*>(mStream.m_cursor);
            h->m_label = "StenforceConstraints";
            h->m_ticks = (unsigned int)__rdtsc();
            mStream.m_cursor = h + 1;
        }
    }

        switch (source)
        {
        case REFERENCE_POSE:
            hkaSkeletonUtils::enforceSkeletonConstraintsModelSpace(*m_mapping.m_skeletonB.val(), poseBModelSpace);
            break;
        case CURRENT_POSE:
            hkaSkeletonUtils::enforcePoseConstraintsModelSpace(*m_mapping.m_skeletonB.val(), originalPoseBLocalSpace, poseBModelSpace);
            break;
        }
    }

    {
        hkMonitorStreamHolder& mStream = *(hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18);
        if (mStream.m_cursor < mStream.m_end)
        {
            hkTimerEntry* h = reinterpret_cast<hkTimerEntry*>(mStream.m_cursor);
            h->m_label = DAT_142dba830;
            h->m_ticks = (unsigned int)__rdtsc();
            mStream.m_cursor = h + 1;
        }
    }
}
}   // namespace f4m_1418733e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
