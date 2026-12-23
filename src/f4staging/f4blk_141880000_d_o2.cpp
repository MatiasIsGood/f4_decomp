// src/f4staging/f4blk_141880000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14188d020
namespace f4m_14188d020 {
uint64_t FUN_14188d020(uint32_t count)
{
    uint64_t n = (uint64_t)(uint32_t)(count + 1);
    return (n * 4 + 0xf) & 0xfffffffffffffff0ull;
}
}   // namespace f4m_14188d020

// @f4 0x14188d040
namespace f4m_14188d040 {
int FUN_14188d040()
{
    return 0x30;
}
}   // namespace f4m_14188d040

// @f4 0x14188d050
namespace f4m_14188d050 {
class hkaBone;
class hkLocalFrame;
class hkbGeneratorPartitionInfo;

// src: PC_PDB_2019 0x14188d050
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;
        short m_boneIndex;
    };

    struct Partition
    {
        const char* m_name;
        short m_startBoneIndex;
        short m_numBones;
    };

    const char* m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

// src: PC_PDB_2019 0x14188d050
class hkbGeneratorOutput
{
public:
    enum TrackID
    {
        TRACK_POSE = 2 // src: reasoned name for the local pose track
    };

    enum TrackFlags
    {
        TRACK_FLAG_NO_PARTITION_INFO = 0x10 // src: reasoned name for the partition lookup exclusion
    };

    enum TrackTypes {};

    struct __declspec(align(16)) TrackHeader
    {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSizeBytes;
        float m_onFraction;
        hkFlags<TrackFlags, signed char> m_flags;
        hkEnum<TrackTypes, signed char> m_type;
    };

    struct __declspec(align(16)) TrackMasterHeader
    {
        int m_numBytes;
        int m_numTracks;
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };

    // src: reasoned layout for read-only access to a packed track
    class ConstTrack
    {
    public:
        const char* m_data;
        const TrackHeader* m_header;
    };

    // src: reasoned name for looking up a packed track by ID
    ConstTrack getTrack(TrackID trackId) const
    {
        const TrackHeader& header = m_tracks->m_trackHeaders[trackId];
        ConstTrack track = {reinterpret_cast<const char*>(m_tracks) + header.m_dataOffset, &header};
        return track;
    }

    // src: reasoned name for the usable local pose count
    int getNumPoseLocal() const
    {
        if (m_tracks->m_masterHeader.m_numTracks <= TRACK_POSE)
            return 0;

        const TrackHeader& poseTrack = m_tracks->m_trackHeaders[TRACK_POSE];
        if (poseTrack.m_flags.anyIsSet(TRACK_FLAG_NO_PARTITION_INFO))
            return 0;
        return poseTrack.m_numData;
    }

    // src: reasoned name for the partition data following the pose and weights
    const hkbGeneratorPartitionInfo& getPartitionInfo(int numPoseLocal) const
    {
        const ConstTrack poseTrack = getTrack(TRACK_POSE);
        const int weightsPerBlock = 16 / sizeof(float);
        const int weightCount = numPoseLocal + 1;
        const hkLong alignedWeightCount = static_cast<hkLong>(weightCount + weightsPerBlock - 1) &
                                          ~hkLong(weightsPerBlock - 1);
        const hkLong poseFloatCount = static_cast<hkLong>(poseTrack.m_header->m_numData) *
                                      static_cast<hkLong>(sizeof(hkQsTransformf) / sizeof(float));
        // Q14: Compute the byte offset separately from the payload address.
        const hkUlong partitionAddress = reinterpret_cast<hkUlong>(poseTrack.m_data) +
                                         (alignedWeightCount + poseFloatCount) * sizeof(float);
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(partitionAddress);
    }

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbGeneratorOutputUtils
{
public:
    static bool hasBoneIndex(const hkbGeneratorPartitionInfo& partitionInfo, int numPoseLocal, short boneIdx); // src: PC_PDB_2019 0x14188d170
    static bool isBoneWithinRange(const hkbGeneratorOutput& output, const hkaSkeleton& skeleton,
                                  short leafwardBoneIdx, short rootwardBoneIdx);
};

// src: PC_PDB_2019 0x14188d050
bool hkbGeneratorOutputUtils::isBoneWithinRange(const hkbGeneratorOutput& output, const hkaSkeleton& skeleton,
                                                short leafwardBoneIdx, short rootwardBoneIdx)
{
    int numPoseLocal;
    if (leafwardBoneIdx < 0 || rootwardBoneIdx < 0 || rootwardBoneIdx > leafwardBoneIdx ||
        (numPoseLocal = output.getNumPoseLocal()) == 0)
        return false;

    const hkbGeneratorPartitionInfo& partitionInfo = output.getPartitionInfo(numPoseLocal);
    if (!hasBoneIndex(partitionInfo, numPoseLocal, leafwardBoneIdx))
        return false;

    if (leafwardBoneIdx == rootwardBoneIdx)
        return true;

    short boneIdx = skeleton.m_parentIndices[leafwardBoneIdx];
    short lastBoneIdx = -1;
    while (boneIdx >= rootwardBoneIdx)
    {
        if (!hasBoneIndex(partitionInfo, numPoseLocal, boneIdx))
            return false;

        lastBoneIdx = boneIdx;
        boneIdx = skeleton.m_parentIndices[boneIdx];
    }
    return lastBoneIdx == rootwardBoneIdx;
}
}   // namespace f4m_14188d050

// @f4 0x14188d170
namespace f4m_14188d170 {
class hkbGeneratorPartitionInfo
{
    uint32_t bits[9];
    char pad[2];
    int16_t numPartitions;
public:
    bool FUN_14188d170(int32_t numPoseLocal, int16_t boneIdx) const;
};

bool hkbGeneratorPartitionInfo::FUN_14188d170(int32_t numPoseLocal, int16_t boneIdx) const
{
    if (numPartitions > 0)
    {
        const int64_t wide = boneIdx;
        const int shift = static_cast<int>(wide & 31);
        const int64_t index = wide >> 5;
        if (!((bits[index] >> shift) & 1))
            return false;
    }
    else if (boneIdx >= numPoseLocal)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_14188d170
