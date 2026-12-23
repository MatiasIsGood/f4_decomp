// src/f4staging/f4blk_141880000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14188b1d0
namespace f4m_14188b1d0 {
extern const float DAT_142c48d60;   // 1.0f
class hkbGeneratorOutput;
class hkbGeneratorOutputUtils {
public:
    static void scaleTracksOnFraction(float scale, hkbGeneratorOutput& output);
    static void normalizeTracksOnFraction(float weightSum, hkbGeneratorOutput& output);
};

// src: PC_PDB_2019 0x14188b1d0
void hkbGeneratorOutputUtils::normalizeTracksOnFraction(float weightSum, hkbGeneratorOutput& output) {
    if (weightSum != 0.0f)
        scaleTracksOnFraction(DAT_142c48d60 / weightSum, output);
}
}   // namespace f4m_14188b1d0

// @f4 0x14188b800
namespace f4m_14188b800 {
bool FUN_14188b800(float* output, int count)
{
    for (int index = 0; index < count; ++index)
    {
        if (output[index] == 0.0f)
            return false;
    }
    return true;
}
}   // namespace f4m_14188b800

// @f4 0x14188b830
#pragma push_macro("g_vectorfConstants")
namespace f4m_14188b830 {
#define g_vectorfConstants DAT_143828450

class hkbGeneratorOutputUtils {
public:
  static void fillInMissingBones(int numPoseLocal, hkQsTransformf *poseLocal,
                                 const float *boneWeights, const hkQsTransformf *referencePose);
};

// src: PC_PDB_2019 0x14188b830
void hkbGeneratorOutputUtils::fillInMissingBones(int numPoseLocal, hkQsTransformf *poseLocal,
                                                 const float *boneWeights,
                                                 const hkQsTransformf *referencePose) {
  if (boneWeights[numPoseLocal] != 0.0f)
    return;
  if (!referencePose) {
    for (long long i = 0; i < numPoseLocal; ++i) {
      if (boneWeights[i] == 0.0f)
        poseLocal[i].setIdentity();
    }
  } else {
    for (long long i = 0; i < numPoseLocal; ++i) {
      if (boneWeights[i] == 0.0f)
        poseLocal[i] = referencePose[i];
    }
  }
}
}   // namespace f4m_14188b830
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14188bad0
namespace f4m_14188bad0 {
class hkbGeneratorOutput
{
public:
    struct TrackMasterHeader
    {
        int m_numBytes;
        int m_numTracks;
        int m_unused0;
        int m_unused1;
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        float m_onFraction;
        hkUint8 m_flags;
        hkUint8 m_type;
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbGeneratorOutputUtils
{
public:
    static void fillInMissingBones(int numPoseLocal, hkQsTransformf* poseLocal, const float* boneWeights, const hkQsTransformf* referencePose);
    static void forceDensePose(hkbGeneratorOutput& inOut, const hkQsTransformf* referencePose);
};

// src: PC_PDB_2019 0x14188bad0
void hkbGeneratorOutputUtils::forceDensePose(hkbGeneratorOutput& inOut, const hkQsTransformf* referencePose)
{
    hkbGeneratorOutput::Tracks* tracks = inOut.m_tracks;
    if (tracks->m_masterHeader.m_numTracks > 2 && !(tracks->m_trackHeaders[2].m_flags & 0x10))
    {
        int numData = tracks->m_trackHeaders[2].m_numData;
        hkQsTransformf* pose = (hkQsTransformf*)((char*)tracks + tracks->m_trackHeaders[2].m_dataOffset);
        float* weights = (float*)((char*)tracks + (tracks->m_trackHeaders[2].m_numData * sizeof(hkQsTransformf) + tracks->m_trackHeaders[2].m_dataOffset));

        fillInMissingBones(numData, pose, weights, referencePose);

        hkbGeneratorOutput::Tracks* t2 = inOut.m_tracks;
        int numWeights = (t2->m_masterHeader.m_numTracks > 2 && !(t2->m_trackHeaders[2].m_flags & 0x10)) ? t2->m_trackHeaders[2].m_numData + 1 : 0;

        if (weights[numData] == 0.0f)
        {
            for (int i = 0; i < numWeights; ++i) weights[i] = 1.0f;
        }
    }
}
}   // namespace f4m_14188bad0

// @f4 0x14188bb80
#pragma push_macro("g_vectorfConstants")
namespace f4m_14188bb80 {
#define g_vectorfConstants DAT_143828450

class hkaSkeleton;
class hkbGeneratorPartitionInfo;
class hkbGeneratorOutputUtils {
public:
  static void blendPose(const hkaSkeleton *, const hkQsTransformf *, const float *,
                        const hkbGeneratorPartitionInfo &, int, float, hkQsTransformf *, float *,
                        const hkbGeneratorPartitionInfo &);
  static void blendPoses(const hkaSkeleton *skeleton, const hkQsTransformf *poseA,
                         const float *boneWeightsA, const hkbGeneratorPartitionInfo &partitionInfoA,
                         const int numPoseLocalA, const hkQsTransformf *poseB,
                         const float *boneWeightsB, const hkbGeneratorPartitionInfo &partitionInfoB,
                         const int numPoseLocalB, float weightB, hkQsTransformf *poseOut,
                         float *boneWeights, const hkbGeneratorPartitionInfo &outputPartitionInfo,
                         const int numPoseLocal);
};

// src: PC_PDB_2019 0x14188bb80
void hkbGeneratorOutputUtils::blendPoses(
    const hkaSkeleton *skeleton, const hkQsTransformf *poseA, const float *boneWeightsA,
    const hkbGeneratorPartitionInfo &partitionInfoA, const int numPoseLocalA,
    const hkQsTransformf *poseB, const float *boneWeightsB,
    const hkbGeneratorPartitionInfo &partitionInfoB, const int numPoseLocalB, float weightB,
    hkQsTransformf *poseOut, float *boneWeights,
    const hkbGeneratorPartitionInfo &outputPartitionInfo, const int numPoseLocal) {
  if (numPoseLocal <= 0)
    return;
  hkString::memSet16(poseOut, &hkVector4f::getConstant<HK_QUADREAL_0>(), (numPoseLocal * sizeof(hkQsTransformf)) / 16);
  hkString::memSet4(boneWeights, 0, (numPoseLocal * sizeof(float) + 1) / 4);
  blendPose(skeleton, poseA, boneWeightsA, partitionInfoA, numPoseLocalA, 1.0f - weightB, poseOut,
            boneWeights, outputPartitionInfo);
  blendPose(skeleton, poseB, boneWeightsB, partitionInfoB, numPoseLocalB, weightB, poseOut,
            boneWeights, outputPartitionInfo);
  bool dense = true;
  for (long long i = 0; i < numPoseLocal; ++i) {
    if (boneWeights[i] == 0.0f) {
      dense = false;
      break;
    }
  }
  boneWeights[numPoseLocal] = static_cast<float>(dense);
}
}   // namespace f4m_14188bb80
#pragma pop_macro("g_vectorfConstants")
