// src/f4staging/f4blk_141880000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14188b200
namespace f4m_14188b200 {
void FUN_14188a020(void*, void*, unsigned char);

void FUN_14188b200(void* apArg1, void* apArg2)
{
    FUN_14188a020(apArg1, apArg2, 1);
}
}   // namespace f4m_14188b200

// @f4 0x14188b380
namespace f4m_14188b380 {
// src: PC_PDB_2019 0x14188b380 hkbGeneratorOutputUtils::initTrackInfos
struct hkBitField_x {
    unsigned int* words;
    int pad;
    int pad2;
    int numBits;
};

#pragma pack(push, 1)
struct TrackInfo {
    short m_capacity;
    short m_elementSizeBytes;
    signed char m_flags;
    signed char m_type;
};
#pragma pack(pop)

namespace hkString { void memCpy(void* dst, const void* value, int numBytes); }
extern char DAT_143831720[];   // src: reasoned

void FUN_14188b380(int numBones, int numRagdollBones, int numAttributes, int numHands, int numFloatSlots, int numTracks, TrackInfo* trackInfos, const hkBitField_x& enabledTracks)
{
    hkString::memCpy(trackInfos, (const void*)DAT_143831720, numTracks * 6);
    if (numTracks > 2) trackInfos[2].m_capacity = (short)numBones;
    if (numTracks > 5) trackInfos[5].m_capacity = (short)numFloatSlots;
    if (numTracks > 13) trackInfos[13].m_capacity = (short)numRagdollBones;
    if (numTracks > 15) trackInfos[15].m_capacity = (short)numRagdollBones;
    if (numTracks > 17) trackInfos[17].m_capacity = (short)numRagdollBones;
    if (numTracks > 18) trackInfos[18].m_capacity = (short)numRagdollBones;
    if (numTracks > 6) trackInfos[6].m_capacity = (short)numAttributes;
    if (numTracks > 3) trackInfos[3].m_capacity = (short)(numBones * 2);
    if (numTracks > 4) trackInfos[4].m_capacity = (short)numBones;
    if (enabledTracks.numBits != 0) {
        for (int i = 0; i < numTracks; ++i) {
            if (!((enabledTracks.words[(long long)i >> 5] >> (i & 0x1f)) & 1)) {
                trackInfos[i].m_flags |= 0x10;
                trackInfos[i].m_capacity = 0;
            }
        }
    }
}
}   // namespace f4m_14188b380

// @f4 0x14188b4a0
namespace f4m_14188b4a0 {
// hkbGeneratorOutputUtils::computeTrackBufferSizeBytes
// src: PC_PDB_2019 0x14188b4a0

class hkbGeneratorOutputUtils {
public:
    struct TrackInfo {
        hkInt16 m_capacity;          // 00
        hkInt16 m_elementSizeBytes;  // 02
        hkUint8 m_flags;             // 04
        hkUint8 m_type;              // 05
    };

    static int getSizeOfBoneWeightsBuffer(int numBones);
    static int getSizeOfPartitionInfoBuffer();
    static int computeTrackBufferSizeBytes(int numTracks, TrackInfo* trackInfo);
};

int hkbGeneratorOutputUtils::computeTrackBufferSizeBytes(int numTracks, TrackInfo* trackInfo)
{
    int sizeBytes = 0;
    for (int i = 0; i < numTracks; ++i) {
        const TrackInfo& info = trackInfo[i];
        sizeBytes += (info.m_elementSizeBytes * info.m_capacity + 15) & ~15;
        if (info.m_flags & 0xC) {
            sizeBytes += (info.m_capacity + 15) & ~15;
        }
    }
    if (numTracks > 2) {
        sizeBytes += getSizeOfBoneWeightsBuffer(trackInfo[2].m_capacity) + getSizeOfPartitionInfoBuffer();
    }
    return int(16 + numTracks * sizeof(hkUint64[2]) + sizeBytes);
}
}   // namespace f4m_14188b4a0

// @f4 0x14188b530
namespace f4m_14188b530 {
int FUN_14188d020(int numBones);

namespace hkbGeneratorOutputUtils
{
	// src: PC_PDB_2019 0x14188b530
	int adjustTrackBufferSizeBytes(int trackBufferSizeBytesIn, int numBonesIn, int numBonesOut)
	{
		int delta = numBonesIn - numBonesOut;
		int result = trackBufferSizeBytesIn;
		if (delta != 0)
		{
			result -= (delta * 48 + 15) & ~15;
			result -= FUN_14188d020(numBonesIn);
			result += FUN_14188d020(numBonesOut);
		}
		return result;
	}
}
}   // namespace f4m_14188b530

// @f4 0x14188b5a0
namespace f4m_14188b5a0 {
class hkbGeneratorOutput
{
public:
    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkInt8 m_flags;
        hkInt8 m_type;
    };

    struct Tracks
    {
        hkInt32 m_numBytes;
        hkInt32 m_numTracks;
        hkInt8 m_unused[8];
        TrackHeader m_trackHeaders[1u];
    };
};

class hkbGeneratorOutputUtils
{
public:
    struct TrackInfo
    {
        hkInt16 m_capacity;
        hkInt16 m_elementSizeBytes;
        hkInt8 m_flags;
        hkInt8 m_type;
    };

    static void initOffsets(hkbGeneratorOutput::Tracks* tracks) throw();
    static void initTracks(uint32_t numBytes, int32_t numTracks, const TrackInfo* trackInfos, hkbGeneratorOutput::Tracks* __restrict tracks) throw();
};

// src: PC_PDB_2019 0x14188b5a0
void hkbGeneratorOutputUtils::initTracks(uint32_t numBytes, int32_t numTracks, const TrackInfo* trackInfos, hkbGeneratorOutput::Tracks* tracks)
{
    (&tracks->m_numBytes)[0] = numBytes;
    tracks->m_numTracks = numTracks;

    for (int32_t i = 0; i < numTracks; i += 1u)
    {
        hkbGeneratorOutput::TrackHeader& header = *((&tracks->m_trackHeaders)[0] + i);
        const TrackInfo& info = *(trackInfos + i);
        (&header.m_capacity)[0] = (&info.m_capacity)[0];
        (&header.m_elementSizeBytes)[0] = (&info.m_elementSizeBytes)[0];
        (&header.m_flags)[0] = (&info.m_flags)[0];
        (&header.m_type)[0] = (&info.m_type)[0];
        (&header.m_onFraction)[0] = 0.0f;
        if (12 & header.m_flags) {
            (&header.m_numData)[0] = 0;
        } else {
            header.m_numData = (&header.m_capacity)[0];
        }
    }

    initOffsets(tracks);
}
}   // namespace f4m_14188b5a0

// @f4 0x14188b750
#pragma push_macro("HK_NEXT_MULTIPLE_OF")
namespace f4m_14188b750 {
// src: PC_PDB_2019 0x14188b750
class hkbGeneratorOutput
{
public:
    enum StandardTracks { TRACK_WORLD_FROM_MODEL, TRACK_EXTRACTED_MOTION, TRACK_POSE };
    struct TrackHeader
    {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSizeBytes;
        float m_onFraction;
        unsigned char m_flags;
        unsigned char m_type;
        char pad0e[2];
    };
    struct TracksHeader
    {
        int m_capacity;
        int m_numTracks;
        char pad08[8];
    };
    struct Tracks
    {
        TracksHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };
};

#define HK_NEXT_MULTIPLE_OF(ALIGNMENT, VALUE) (((VALUE) + ((ALIGNMENT) - 1)) & (~((ALIGNMENT) - 1)))

class hkbGeneratorOutputUtils
{
public:
    static int getSizeOfBoneWeightsBuffer(int numBones);
    static int getSizeOfPartitionInfoBuffer();
    static void initOffsets(hkbGeneratorOutput::Tracks* tracks);
};

void hkbGeneratorOutputUtils::initOffsets(hkbGeneratorOutput::Tracks* tracks)
{
    int numTracks = tracks->m_masterHeader.m_numTracks;
    int offset = (numTracks + 1) * 16;
    for (__int64 i = 0; i < numTracks; i++)
    {
        hkbGeneratorOutput::TrackHeader& header = tracks->m_trackHeaders[i];
        header.m_dataOffset = (short)offset;
        offset += HK_NEXT_MULTIPLE_OF(16, header.m_capacity * header.m_elementSizeBytes);
        if (header.m_flags & 0xc)
            offset += HK_NEXT_MULTIPLE_OF(16, header.m_capacity);
        if (i == hkbGeneratorOutput::TRACK_POSE)
        {
            offset += getSizeOfPartitionInfoBuffer() + getSizeOfBoneWeightsBuffer(tracks->m_trackHeaders[hkbGeneratorOutput::TRACK_POSE].m_capacity);
        }
    }
}
}   // namespace f4m_14188b750
#pragma pop_macro("HK_NEXT_MULTIPLE_OF")

// @f4 0x14188bcf0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14188bcf0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    struct Partition {
        hkStringPtr m_name;
        short m_startBoneIndex, m_numBones;
    };
    struct LocalFrameOnBone;
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};
class hkbGeneratorPartitionInfo {
public:
    unsigned m_boneMask[8], m_partitionMask[1];
    short m_numBones, m_numMaxPartitions;
    hkBool32 hasPartition(short p) const {
        const int i = p;
        return ((m_partitionMask[i >> 5] >> (i & 31)) & 1) != 0;
    }
};
class hkbGeneratorOutputUtils {
public:
    static void blendPose(const hkaSkeleton*, const hkQsTransformf*, const float*,
        const hkbGeneratorPartitionInfo&, int, float, hkQsTransformf*, float*, const hkbGeneratorPartitionInfo&);
};

static __forceinline void accumulate(hkQsTransformf& pose, const hkQsTransformf& child, float t, float& boneWeight) {
    boneWeight += t;
    hkSimdFloat32 s;
    s.m_real = _mm_set1_ps(t);
    pose.m_translation.addMul(s, child.m_translation);
    pose.m_scale.addMul(s, child.m_scale);
    const hkVector4fComparison lessZero = child.m_rotation.m_vec.dot<4>(pose.m_rotation.m_vec).lessZero();
    hkVector4f signedChild;
    signedChild.setFlipSign(child.m_rotation.m_vec, lessZero);
    pose.m_rotation.m_vec.addMul(s, signedChild);
}

// src: PC_PDB_2019 0x14188bcf0
void hkbGeneratorOutputUtils::blendPose(const hkaSkeleton *skeleton, const hkQsTransformf *childPose,
    const float *childBoneWeights, const hkbGeneratorPartitionInfo& childPartitionInfo,
    int childNumPoseLocal, float weight, hkQsTransformf *poseOut, float *boneWeights,
    const hkbGeneratorPartitionInfo& partitionInfoOut)
{
    if (childPartitionInfo.m_numMaxPartitions > 0) {
        int outputStart = 0, childStart = 0;
        const int outputBones = partitionInfoOut.m_numBones;
        for (short p = 0; p < partitionInfoOut.m_numMaxPartitions; ++p) {
            if (partitionInfoOut.m_numMaxPartitions > 0 && !partitionInfoOut.hasPartition(p))
                continue;
            const hkaSkeleton::Partition& partition = skeleton->m_partitions[p];
            if (childPartitionInfo.m_numMaxPartitions <= 0 || childPartitionInfo.hasPartition(p)) {
                for (int bone = 0; bone < partition.m_numBones; ++bone) {
                    const int out = outputStart + bone, child = childStart + bone;
                    accumulate(poseOut[out], childPose[child], weight * childBoneWeights[child], boneWeights[out]);
                    if (out >= outputBones)
                        return;
                }
                childStart += partition.m_numBones;
            }
            outputStart += partition.m_numBones;
        }
    } else {
        for (int i = 0; i < childNumPoseLocal; ++i)
            accumulate(poseOut[i], childPose[i], weight * childBoneWeights[i], boneWeights[i]);
    }
}
}   // namespace f4m_14188bcf0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14188bfe0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14188bfe0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    struct Partition {
        hkStringPtr m_name;
        short m_startBoneIndex, m_numBones;
    };
    struct LocalFrameOnBone;
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};
class hkbGeneratorPartitionInfo {
public:
    unsigned m_boneMask[8], m_partitionMask[1];
    short m_numBones, m_numMaxPartitions;
    hkBool32 hasPartition(short p) const {
        const int i = p;
        return ((m_partitionMask[i >> 5] >> (i & 31)) & 1) != 0;
    }
};
class hkbGeneratorOutputUtils {
public:
    static void blendAdditivePose(const hkaSkeleton*, const hkQsTransformf*, const float*,
        const hkbGeneratorPartitionInfo&, int, float, signed char, hkQsTransformf*, const hkbGeneratorPartitionInfo&);
};
extern void FUN_14198a850(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform,
                          int blendHint, hkQsTransformf& resultOut);

// src: PC_PDB_2019 0x14188bfe0
void hkbGeneratorOutputUtils::blendAdditivePose(const hkaSkeleton *skeleton, const hkQsTransformf *childPose,
    const float *childBoneWeights, const hkbGeneratorPartitionInfo& childPartitionInfo,
    int childNumPoseLocal, float weight, signed char additiveFlag, hkQsTransformf *poseOut,
    const hkbGeneratorPartitionInfo& partitionInfoOut)
{
    const int hint = (additiveFlag & 1) ? 2 : 1;
    if (childPartitionInfo.m_numMaxPartitions > 0) {
        int outputStart = 0, childStart = 0;
        const int outputBones = partitionInfoOut.m_numBones;
        for (short p = 0; p < partitionInfoOut.m_numMaxPartitions; ++p) {
            if (partitionInfoOut.m_numMaxPartitions > 0 && !partitionInfoOut.hasPartition(p))
                continue;
            const hkaSkeleton::Partition& partition = skeleton->m_partitions[p];
            if (childPartitionInfo.m_numMaxPartitions <= 0 || childPartitionInfo.hasPartition(p)) {
                for (int bone = 0; bone < partition.m_numBones; ++bone) {
                    const int out = outputStart + bone, child = childStart + bone;
                    hkQsTransformf additiveResult;
                    FUN_14198a850(poseOut[out], childPose[child], hint, additiveResult);
                    hkSimdFloat32 t;
                    t.m_real = _mm_set1_ps(weight * childBoneWeights[child]);
                    hkQsTransformf& pose = poseOut[out];
                    const hkVector4f rotation = additiveResult.m_rotation.m_vec;
                    pose.m_scale.setInterpolate(pose.m_scale, additiveResult.m_scale, t);
                    pose.m_translation.setInterpolate(pose.m_translation, additiveResult.m_translation, t);
                    const hkSimdFloat32 oneMinusT = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - t;
                    const hkVector4fComparison lessZero = rotation.dot<4>(pose.m_rotation.m_vec).lessZero();
                    hkSimdFloat32 signedT;
                    signedT.setFlipSign(t, lessZero);
                    hkQuaternionf rot;
                    rot.m_vec.setMul(signedT, rotation);
                    rot.m_vec.addMul(oneMinusT, pose.m_rotation.m_vec);
                    rot.normalize();
                    pose.m_rotation = rot;
                    if (out >= outputBones)
                        return;
                }
                childStart += partition.m_numBones;
            }
            outputStart += partition.m_numBones;
        }
    } else {
        for (int i = 0; i < childNumPoseLocal; ++i) {
            hkQsTransformf additiveResult;
            FUN_14198a850(poseOut[i], childPose[i], hint, additiveResult);
            hkSimdFloat32 t;
            t.m_real = _mm_set1_ps(weight * childBoneWeights[i]);
            poseOut[i].setInterpolate4(poseOut[i], additiveResult, t);
        }
    }
}
}   // namespace f4m_14188bfe0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
