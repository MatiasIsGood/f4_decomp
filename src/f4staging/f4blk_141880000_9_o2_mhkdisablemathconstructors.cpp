// src/f4staging/f4blk_141880000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141889350
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141889350 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;

        __forceinline void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = hkUint32(ticks);
        }
    };

    static __forceinline hkMonitorStream& getInstance() { return *hkMonitorStream__m_instance.getData(); }
    __forceinline hkBool memoryAvailable() { return m_end < m_capacityMinusReserve; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusReserve;
    hkBool m_isBufferAllocatedOnTheHeap;
};

class hkaSkeleton
{
public:
    struct Partition
    {
        hkStringPtr m_name;
        hkInt16 m_startBoneIndex;
        hkUint16 m_numBones;

        __forceinline hkInt16 getEndBoneIndex() const { return hkInt16(m_startBoneIndex + m_numBones - 1); }
    };
};

class hkaAnimationBinding
{
public:
    enum BlendHint
    {
        NORMAL = 0,
        ADDITIVE_DEPRECATED = 1,
        ADDITIVE = 2,
    };
};

class hkaAdditiveAnimationUtility
{
public:
    static void __cdecl applyAdditiveTransform(const hkQsTransformf& reference, const hkQsTransformf& additive, hkaAnimationBinding::BlendHint blendHint, hkQsTransformf& result);
};

class hkaSampleAndCombineUtils
{
public:
    struct TransformBlendParameters
    {
        const hkQsTransformf* m_animationTransformsIn;
        int m_maxTransformTrackIndex;
        int m_numBones;
        int m_numPartitionIndices;
        float m_masterWeight;
        const hkUint8* m_perBoneWeights;
        const hkInt16* m_trackToBoneMapping;
        const hkInt16* m_partitionIndices;
        const hkaSkeleton::Partition* m_skeletonPartitions;
    };

    static void __cdecl blendAdditive(TransformBlendParameters& paramsIn, hkQsTransformf* accumulationPoseInOut, hkaAnimationBinding::BlendHint blendHint);
};

static __forceinline hkSimdFloat32 boneWeight(const hkaSampleAndCombineUtils::TransformBlendParameters& params, int trackIdx)
{
    // Q14: in-place mul of the master weight keeps the product in the master weight's register
    hkSimdFloat32 weight = hkSimdFloat32::fromFloat(params.m_masterWeight);
    weight.mul(params.m_perBoneWeights
        ? hkSimdFloat32::fromUint8(params.m_perBoneWeights[trackIdx]) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>()
        : hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    return weight;
}

// src: PC_PDB_2019 0x141889350
void hkaSampleAndCombineUtils::blendAdditive(TransformBlendParameters& paramsIn, hkQsTransformf* accumulationPoseInOut, hkaAnimationBinding::BlendHint blendHint)
{
    hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
    if (monitorStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
        command->m_commandAndMonitor = "TtBlendAdditive";
        command->setTime();
        monitorStream.setEnd(reinterpret_cast<char*>(command + 1));
    }

    const int maxTrackIdx = paramsIn.m_maxTransformTrackIndex;

    // Q14: the partition branch is chosen by the partition index list, not by the partition array
    if (paramsIn.m_partitionIndices)
    {
        int trackIdx = 0;
        for (int p = 0; p < paramsIn.m_numPartitionIndices; ++p)
        {
            const hkaSkeleton::Partition& partition = paramsIn.m_skeletonPartitions[paramsIn.m_partitionIndices[p]];
            for (int boneIdx = partition.m_startBoneIndex; boneIdx <= partition.getEndBoneIndex(); ++boneIdx, ++trackIdx)
            {
                hkQsTransformf additiveResult;
                const hkSimdFloat32 weight = boneWeight(paramsIn, trackIdx);
                hkaAdditiveAnimationUtility::applyAdditiveTransform(accumulationPoseInOut[boneIdx], paramsIn.m_animationTransformsIn[trackIdx], blendHint, additiveResult);
                accumulationPoseInOut[boneIdx].setInterpolate4(accumulationPoseInOut[boneIdx], additiveResult, weight);
            }
        }
    }
    else if (paramsIn.m_trackToBoneMapping)
    {
        for (int t = 0; t <= maxTrackIdx; ++t)
        {
            // Q14: declared per track, before the bone test, for the load order after the call
            hkQsTransformf additiveResult;
            const hkInt16 boneIdx = paramsIn.m_trackToBoneMapping[t];
            if (boneIdx >= 0 && hkUint16(boneIdx) < paramsIn.m_numBones)
            {
                const hkSimdFloat32 weight = boneWeight(paramsIn, t);
                hkaAdditiveAnimationUtility::applyAdditiveTransform(accumulationPoseInOut[boneIdx], paramsIn.m_animationTransformsIn[t], blendHint, additiveResult);
                accumulationPoseInOut[boneIdx].setInterpolate4(accumulationPoseInOut[boneIdx], additiveResult, weight);
            }
        }
    }
    else
    {
        for (int t = 0; t <= maxTrackIdx; ++t)
        {
            if (t >= 0 && hkUint16(t) < paramsIn.m_numBones)
            {
                hkQsTransformf additiveResult;
                const hkSimdFloat32 weight = boneWeight(paramsIn, t);
                hkaAdditiveAnimationUtility::applyAdditiveTransform(accumulationPoseInOut[t], paramsIn.m_animationTransformsIn[t], blendHint, additiveResult);
                accumulationPoseInOut[t].setInterpolate4(accumulationPoseInOut[t], additiveResult, weight);
            }
        }
    }

    if (monitorStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
        command->m_commandAndMonitor = "Et";
        command->setTime();
        monitorStream.setEnd(reinterpret_cast<char*>(command + 1));
    }
}
}   // namespace f4m_141889350
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
