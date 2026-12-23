// src/f4staging/f4blk_141880000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14188c3f0
namespace f4m_14188c3f0 {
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
template <class Words>
struct hkBitFieldStorage {
    Words m_words;
    int m_numBits;
    hkBitFieldStorage(unsigned* data, int count)
        : m_words(data, (count + 31) / 32, (count + 31) / 32), m_numBits(count) {}
};

template <class Storage>
class hkBitFieldBase {
    Storage m_storage;
public:
    hkBitFieldBase(unsigned* data, int count) : m_storage(data, count) {}
    unsigned get(int bit) const { return (m_storage.m_words[bit >> 5] >> (bit & 31)) & 1; }
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned, hkContainerHeapAllocator> > > {
public:
    hkBitField(unsigned* data, int count) : hkBitFieldBase(data, count) {}
};

class hkbGeneratorPartitionInfo {
public:
    unsigned m_boneMask[8], m_partitionMask[1];
    short m_numBones, m_numMaxPartitions;
    bool hasPartitions() const { return m_numMaxPartitions > 0; }
    bool hasPartitionIndex(short index) const {
        const hkBitField bits(const_cast<unsigned*>(m_partitionMask), 32);
        return !hasPartitions() || bits.get(index);
    }
};
class hkaAdditiveAnimationUtility {
public:
    static void computeDefaultAdditiveTransform(const hkQsTransformf& origTransform, const hkQsTransformf& baseTransform,
                          hkQsTransformf& resultOut);
};

class hkbGeneratorOutputUtils {
public:
    static void subtractPose(const hkaSkeleton* skeleton, const hkQsTransformf* childPose,
                             const float* childBoneWeights, const hkbGeneratorPartitionInfo& childPartitionInfo,
                             int childNumPoseLocal, float weight, hkQsTransformf* poseOut,
                             const hkbGeneratorPartitionInfo& partitionInfoOut);
};

// src: PC_PDB_2019 0x14188c3f0
void hkbGeneratorOutputUtils::subtractPose(const hkaSkeleton* skeleton, const hkQsTransformf* childPose,
                                           const float* childBoneWeights,
                                           const hkbGeneratorPartitionInfo& childPartitionInfo,
                                           int childNumPoseLocal, float weight, hkQsTransformf* poseOut,
                                           const hkbGeneratorPartitionInfo& partitionInfoOut) {
    if (childPartitionInfo.hasPartitions()) {
        int outputStart = 0, childStart = 0;
        const int boneLimit = partitionInfoOut.m_numBones;
        for (short p = 0; p < partitionInfoOut.m_numMaxPartitions; ++p) {
            if (!partitionInfoOut.hasPartitionIndex(p))
                continue;
            const hkaSkeleton::Partition& partition = skeleton->m_partitions[p];
            if (childPartitionInfo.hasPartitionIndex(p)) {
                for (int b = 0; b < partition.m_numBones; ++b) {
                    const int child = childStart + b, output = outputStart + b;
                    const hkSimdFloat32 t =
                        hkSimdFloat32::convert(_mm_set1_ps(weight * childBoneWeights[child]));
                    hkQsTransformf temp;
                    temp.setInterpolate4(poseOut[output], childPose[child], t);
                    hkaAdditiveAnimationUtility::computeDefaultAdditiveTransform(poseOut[output], temp, poseOut[output]);
                    if (output >= boneLimit)
                        return;
                }
                childStart += partition.m_numBones;
            }
            outputStart += partition.m_numBones;
        }
    } else {
        for (int output = 0, b = 0; b < childNumPoseLocal; ++b, ++output) {
            const hkSimdFloat32 t = hkSimdFloat32::convert(_mm_set1_ps(weight * childBoneWeights[b]));
            hkQsTransformf temp;
            temp.setInterpolate4(poseOut[output], childPose[b], t);
            hkaAdditiveAnimationUtility::computeDefaultAdditiveTransform(poseOut[output], temp, poseOut[output]);
        }
    }
}
}   // namespace f4m_14188c3f0

// @f4 0x14188cfa0
namespace f4m_14188cfa0 {
// The pose and property tracks a behavior generator writes (layout from the 2019 PC symbols and the Havok SDK).
class hkbGeneratorOutput
{
public:
    // Per-track flags: bit 2 and bit 3 mark the sparse track kinds, bit 4 a track that is not valid.
    enum TrackFlags
    {
        TRACK_FLAG_SPARSE_A = 0x4,
        TRACK_FLAG_SPARSE_B = 0x8,
        TRACK_FLAG_INVALID  = 0x10
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;                         // 0x0
        hkInt16 m_numData;                          // 0x2
        hkInt16 m_dataOffset;                       // 0x4
        hkInt16 m_elementSizeBytes;                 // 0x6
        hkReal  m_onFraction;                       // 0x8
        hkFlags<TrackFlags, hkInt8> m_flags;        // 0xC
        hkInt8  m_type;                             // 0xD
    };

    struct TrackMasterHeader
    {
        hkInt32 m_numBytes;                         // 0x0
        hkInt32 m_numTracks;                        // 0x4
        hkInt8  m_unused[8];                        // 0x8
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;           // 0x00
        TrackHeader       m_trackHeaders[1];        // 0x10
    };

    // A read-only view of one track: its header and its data (the SDK hands tracks out this way). Building it is
    // what makes the compiler read the flags again after isValid.
    class ConstTrack
    {
    public:
        ConstTrack(const TrackHeader* header, const hkReal* data) : m_header(header), m_data(data) {}

        __forceinline bool hasSparseFlagA() const { return m_header->m_flags.anyIsSet(TRACK_FLAG_SPARSE_A) != 0; }
        __forceinline bool hasSparseFlagB() const { return m_header->m_flags.anyIsSet(TRACK_FLAG_SPARSE_B) != 0; }
        __forceinline int getCapacity() const { return m_header->m_capacity; }

        const TrackHeader* m_header;
        const hkReal* m_data;
    };

    __forceinline ConstTrack getTrack(int trackIndex) const
    {
        const TrackHeader* header = &m_tracks->m_trackHeaders[trackIndex];
        const hkReal* data = reinterpret_cast<const hkReal*>(hkAddByteOffsetConst(m_tracks, header->m_dataOffset));
        return ConstTrack(header, data);
    }

    __forceinline bool isValid(int trackIndex) const
    {
        return m_tracks->m_masterHeader.m_numTracks > trackIndex
            && m_tracks->m_trackHeaders[trackIndex].m_flags.noneIsSet(TRACK_FLAG_INVALID);
    }

    Tracks* m_tracks;                               // 0x0
    bool    m_deleteTracks;                         // 0x8
};

class hkbGeneratorOutputUtils
{
public:
    static int computeNumSparseTrackWeights(const hkbGeneratorOutput& output);
};

// src: PC_PDB_2019 0x14188cfa0
int hkbGeneratorOutputUtils::computeNumSparseTrackWeights(const hkbGeneratorOutput& output)
{
    int numWeights = 0;
    const int numTracks = output.m_tracks->m_masterHeader.m_numTracks;
    for (int i = 0; i < numTracks; i++)
    {
        if (output.isValid(i))
        {
            hkbGeneratorOutput::ConstTrack track = output.getTrack(i);
            if (track.hasSparseFlagA() || track.hasSparseFlagB())
                numWeights += track.getCapacity();
        }
    }
    return numWeights;
}
}   // namespace f4m_14188cfa0
