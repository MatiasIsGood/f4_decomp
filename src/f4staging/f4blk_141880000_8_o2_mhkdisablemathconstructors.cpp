// src/f4staging/f4blk_141880000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141888f20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141888f20 {
// src: Havok 2014.1.0 (hkaSampleAndCombineUtils.h, hkaSkeleton.h/.inl, hkMonitorStream.h/.inl) and PC_PDB_2019 (0x141888f20)
// Layout header for hkaSampleAndCombineUtils::blendNormal (0x141888f20, 1052 bytes).

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkaBone;
class hkaSampleAndCombineUtils;
class hkaSkeleton;
// havok/source/animation/animation/rig/hkaskeleton.h:29  (size 0x88)
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    // havok/source/animation/animation/rig/hkaskeleton.h:57  (size 0x10)
    struct Partition
    {
        hkStringPtr m_name;   // 0x0
        short m_startBoneIndex;   // 0x8
        short m_numBones;   // 0xa
        __forceinline hkInt16 getEndBoneIndex() const { return m_startBoneIndex + m_numBones - 1; }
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
// Havok/animation/animation/playback/utilities/hkasampleandcombineutils.h:17  (size 0x1)
class hkaSampleAndCombineUtils
{
public:
    struct TransformBlendParameters;
    // Havok/animation/animation/playback/utilities/hkasampleandcombineutils.h:23  (size 0x38)
    struct TransformBlendParameters
    {
        const hkQsTransformf* m_animationTransformsIn;   // 0x0
        int m_maxTransformTrackIndex;   // 0x8
        int m_numBones;   // 0xc
        int m_numPartitionIndices;   // 0x10
        float m_masterWeight;   // 0x14
        const unsigned char* m_perBoneWeights;   // 0x18
        const short* m_trackToBoneMapping;   // 0x20
        const short* m_partitionIndices;   // 0x28
        const hkaSkeleton::Partition* m_skeletonPartitions;   // 0x30
    };
    static void blendNormal(hkaSampleAndCombineUtils::TransformBlendParameters & paramsIn, hkQsTransformf * accumulationPoseInOut, float * accumulatedPerBoneWeightsInOut);   // the target
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkaSampleAndCombineUtils hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkaSampleAndCombineUtils::TransformBlendParameters hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 56 ? 1 : -1];
typedef char hkl_off1_m_animationTransformsIn[offsetof(hkl_t1, m_animationTransformsIn) == 0 ? 1 : -1];
typedef char hkl_off1_m_maxTransformTrackIndex[offsetof(hkl_t1, m_maxTransformTrackIndex) == 8 ? 1 : -1];
typedef char hkl_off1_m_numBones[offsetof(hkl_t1, m_numBones) == 12 ? 1 : -1];
typedef char hkl_off1_m_numPartitionIndices[offsetof(hkl_t1, m_numPartitionIndices) == 16 ? 1 : -1];
typedef char hkl_off1_m_masterWeight[offsetof(hkl_t1, m_masterWeight) == 20 ? 1 : -1];
typedef char hkl_off1_m_perBoneWeights[offsetof(hkl_t1, m_perBoneWeights) == 24 ? 1 : -1];
typedef char hkl_off1_m_trackToBoneMapping[offsetof(hkl_t1, m_trackToBoneMapping) == 32 ? 1 : -1];
typedef char hkl_off1_m_partitionIndices[offsetof(hkl_t1, m_partitionIndices) == 40 ? 1 : -1];
typedef char hkl_off1_m_skeletonPartitions[offsetof(hkl_t1, m_skeletonPartitions) == 48 ? 1 : -1];
typedef hkaSkeleton::Partition hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 16 ? 1 : -1];
typedef char hkl_off2_m_name[offsetof(hkl_t2, m_name) == 0 ? 1 : -1];
typedef char hkl_off2_m_startBoneIndex[offsetof(hkl_t2, m_startBoneIndex) == 8 ? 1 : -1];
typedef char hkl_off2_m_numBones[offsetof(hkl_t2, m_numBones) == 10 ? 1 : -1];
typedef hkaSkeleton hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 136 ? 1 : -1];
typedef char hkl_off3_m_name[offsetof(hkl_t3, m_name) == 16 ? 1 : -1];
typedef char hkl_off3_m_parentIndices[offsetof(hkl_t3, m_parentIndices) == 24 ? 1 : -1];
typedef char hkl_off3_m_bones[offsetof(hkl_t3, m_bones) == 40 ? 1 : -1];
typedef char hkl_off3_m_referencePose[offsetof(hkl_t3, m_referencePose) == 56 ? 1 : -1];
typedef char hkl_off3_m_referenceFloats[offsetof(hkl_t3, m_referenceFloats) == 72 ? 1 : -1];
typedef char hkl_off3_m_floatSlots[offsetof(hkl_t3, m_floatSlots) == 88 ? 1 : -1];
typedef char hkl_off3_m_localFrames[offsetof(hkl_t3, m_localFrames) == 104 ? 1 : -1];
typedef char hkl_off3_m_partitions[offsetof(hkl_t3, m_partitions) == 120 ? 1 : -1];

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.h & hkMonitorStream.inl
class hkMonitorStream
{
public:
    static hkMonitorStream* getInstancePtr()
    {
        extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
        return hkMonitorStream__m_instance.getData();
    }
    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { if (getEnd() < getCapacityMinus16()) { return true; } return false; }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    struct Command
    {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };
};

class hkTimeFunctionHelper
{
public:
    __forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
    __forceinline ~hkTimeFunctionHelper()
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkMonitorStream* m_streamPtr;
};

void hkaSampleAndCombineUtils::blendNormal(hkaSampleAndCombineUtils::TransformBlendParameters& paramsIn, hkQsTransformf* accumulationPoseInOut, float* accumulatedPerBoneWeightsInOut)
{
    hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
    if (_timerStreamPtr->memoryAvailable())
    {
        hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(_timerStreamPtr->getEnd());
        h->m_commandAndMonitor = "TtBlendNormal";
        h->setTime();
        _timerStreamPtr->setEnd(reinterpret_cast<char*>(h + 1));
    }
    hkTimeFunctionHelper _timerHelper(_timerStreamPtr);

    if (paramsIn.m_partitionIndices)
    {
        int p;
        int i = 0;
        for (p = 0; p < paramsIn.m_numPartitionIndices; p++)
        {
            const hkaSkeleton::Partition& part = paramsIn.m_skeletonPartitions[paramsIn.m_partitionIndices[p]];
            for (int b = part.m_startBoneIndex; b <= part.getEndBoneIndex(); i++, b++)
            {
                hkSimdFloat32 weight; weight.load<1>(&paramsIn.m_masterWeight);
                weight.mul(paramsIn.m_perBoneWeights ? (hkSimdFloat32::fromUint8(paramsIn.m_perBoneWeights[i]) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>()) : hkSimdFloat32::getConstant<HK_QUADREAL_1>());
                accumulationPoseInOut[b].blendAddMul(paramsIn.m_animationTransformsIn[i], weight);
                hkSimdFloat32 aw; aw.load<1>(&accumulatedPerBoneWeightsInOut[b]);
                aw.add(weight);
                aw.store<1>(&accumulatedPerBoneWeightsInOut[b]);
            }
        }
    }
    else
    {
        const __int64 n = paramsIn.m_maxTransformTrackIndex;
        if (paramsIn.m_trackToBoneMapping)
        {
            for (__int64 i = 0; i <= n; i++)
            {
                hkInt16 bone = paramsIn.m_trackToBoneMapping[i];
                if (bone >= 0 && (hkUint16)bone < paramsIn.m_numBones)
                {
                    hkSimdFloat32 weight; weight.load<1>(&paramsIn.m_masterWeight);
                    weight.mul(paramsIn.m_perBoneWeights ? (hkSimdFloat32::fromUint8(paramsIn.m_perBoneWeights[i]) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>()) : hkSimdFloat32::getConstant<HK_QUADREAL_1>());
                    accumulationPoseInOut[bone].blendAddMul(paramsIn.m_animationTransformsIn[i], weight);
                    hkSimdFloat32 aw; aw.load<1>(&accumulatedPerBoneWeightsInOut[bone]);
                    aw.add(weight);
                    aw.store<1>(&accumulatedPerBoneWeightsInOut[bone]);
                }
            }
        }
        else
        {
            int ib = 0;
            for (__int64 i = 0; i <= n; ib++, i++)
            {
                hkSimdFloat32 weight; weight.load<1>(&paramsIn.m_masterWeight);
                weight.mul(paramsIn.m_perBoneWeights ? (hkSimdFloat32::fromUint8(paramsIn.m_perBoneWeights[i]) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>()) : hkSimdFloat32::getConstant<HK_QUADREAL_1>());
                accumulationPoseInOut[i].blendAddMul(paramsIn.m_animationTransformsIn[i], weight);
                if (accumulatedPerBoneWeightsInOut)
                {
                    hkSimdFloat32 aw; aw.load<1>(&accumulatedPerBoneWeightsInOut[ib]);
                    aw.add(weight);
                    aw.store<1>(&accumulatedPerBoneWeightsInOut[ib]);
                }
            }
        }
    }
}

}   // namespace f4m_141888f20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
