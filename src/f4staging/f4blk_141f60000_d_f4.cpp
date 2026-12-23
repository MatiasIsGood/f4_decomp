// src/f4staging/f4blk_141f60000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f6d5c0
namespace f4m_141f6d5c0 {
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
  hkArray<float> m_referenceFloats;
  hkArray<hkStringPtr> m_floatSlots;
};

class hkaPose {
public:
  const hkaSkeleton *m_skeleton;
  hkArray<hkQsTransformf> m_localPose, m_modelPose;
  hkArray<unsigned> m_boneFlags;
  hkBool m_modelInSync, m_localInSync;
  hkArray<float> m_floatSlotValues;

  __forceinline hkaPose(const hkaSkeleton *skel, char *storage)
      : m_skeleton(skel),
        m_localPose(reinterpret_cast<hkQsTransformf *>(storage),
                    skel->m_bones.getSize(), skel->m_bones.getSize()),
        m_modelPose(reinterpret_cast<hkQsTransformf *>(storage) +
                        skel->m_bones.getSize(),
                    skel->m_bones.getSize(), skel->m_bones.getSize()),
        m_boneFlags(reinterpret_cast<unsigned *>(m_modelPose.begin() +
                                                 skel->m_bones.getSize()),
                    skel->m_bones.getSize(), skel->m_bones.getSize()),
        m_modelInSync(false), m_localInSync(false),
        m_floatSlotValues(reinterpret_cast<float *>(m_boneFlags.begin() +
                                                    skel->m_bones.getSize()),
                          skel->m_floatSlots.getSize(),
                          (skel->m_floatSlots.getSize() + 3) & ~3) {}
  ~hkaPose();
};

extern hkArray<hkQsTransformf> &FUN_1418bd7b0(hkaPose *self);
class hkbGeneratorPartitionInfo;
class hkbGeneratorOutput {
public:
  enum StandardTracks {
    TRACK_WORLD_FROM_MODEL,
    TRACK_EXTRACTED_MOTION,
    TRACK_POSE
  };

  struct TrackHeader {
    hkInt16 m_capacity;
    hkInt16 m_numData;
    hkInt16 m_dataOffset;
    hkInt16 m_elementSizeBytes;
    hkFloat32 m_onFraction;
    hkInt8 m_flags;
    hkInt8 m_type;
  };
  struct Tracks {
    int m_numBytes;
    int m_numTracks;
    char m_masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  };

  __forceinline const hkQsTransformf *
  getTrackDataQsTransform(int trackId) const {
    return reinterpret_cast<const hkQsTransformf *>(
        reinterpret_cast<char *>(m_tracks) +
        m_tracks->m_trackHeaders[trackId].m_dataOffset);
  }
  bool hasTrack(int track) const {
    return track < m_tracks->m_numTracks &&
           !(m_tracks->m_trackHeaders[track].m_flags & 16);
  }
  struct ConstTrack {
    const TrackHeader *header;
    const hkQsTransformf *data;
    ConstTrack(const TrackHeader &h, const hkQsTransformf *p)
        : header(&h), data(p) {}
    const hkQsTransformf *transforms() const { return data; }
    int count() const { return header->m_numData; }
  };
  ConstTrack getTrack(int id) const {
    return ConstTrack(m_tracks->m_trackHeaders[id],
                      getTrackDataQsTransform(id));
  }
  const float *getBoneWeights() const {
    ConstTrack track = getTrack(TRACK_POSE);
    return reinterpret_cast<const float *>(track.transforms() + track.count());
  }
  int getNumBoneWeights() const {
    if (hasTrack(TRACK_POSE))
      return getTrack(TRACK_POSE).count() + 1;
    return 0;
  }
  __forceinline const hkbGeneratorPartitionInfo &getPartitionInfo() const {
    return *reinterpret_cast<const hkbGeneratorPartitionInfo *>(
        getBoneWeights() +
        (static_cast<hkLong>(getNumBoneWeights() + 3) & ~hkLong(3)));
  }
  __forceinline int getNumPoseLocal() const {
    return hasTrack(TRACK_POSE) ? m_tracks->m_trackHeaders[TRACK_POSE].m_numData
                                : 0;
  }
  __forceinline hkBool isValid(int id) const {
    if (hasTrack(id))
      return !(m_tracks->m_trackHeaders[id].m_onFraction <= 0.0f);
    return false;
  }
  Tracks *m_tracks;
};

struct hkbCharacterSetup {
  char m_setupData[0x20];
  const hkaSkeleton *m_animationSkeleton;
};
struct hkbCharacter {
  char m_characterState[0x78];
  hkbCharacterSetup *m_setup;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  const hkaSkeleton *skeleton() const {
    return m_character->m_setup->m_animationSkeleton;
  }
};

struct BSLookAtModifierBoneData {
  short m_index;
  char axesAndGains[190];
  hkQsTransformf m_defaultRefTransformMS, m_defaultRefTransformLS;
  float m_defaultOffsetFwd, m_defaultOffsetVert;
  hkQsTransformf m_customRefTransformMS, m_customRefTransformLS;
  float m_customOffsetFwd, m_customOffsetVert;
  hkQsTransformf m_currentRefTransformMS, m_currentRefTransformLS;
  float m_currentOffsetFwd, m_currentOffsetVert;
};
class BSLookAtModifier {
public:
  virtual void modify(const hkbContext &, hkbGeneratorOutput &);
  char modifierState[0x50];
  hkBool m_additive, m_clampAdditive;
  signed char m_target;
  hkBool m_HeadTrackingOn1, m_HeadTrackingOn2;
  signed char m_characterType;
  BSLookAtModifierBoneData m_rootBone;
  hkArray<BSLookAtModifierBoneData> m_bones, m_eyeBones;
  char limitAndTargetSettings[111];
  hkBool m_buseCustomRefPose;
  float m_refPoseGain;
  hkBool m_snapToTarget;
  float m_timeStep;
  hkBool m_curLookAtTarget;
  hkVector4f m_curTargetLocation;
  hkBool m_ballBonesValid;
};
class hkbLodUtils {
public:
  static void initPoseFromPartialPoseLocal(const hkbGeneratorOutput &,
                                           const hkaSkeleton *,
                                           const hkbGeneratorPartitionInfo &,
                                           hkQsTransformf *, int);
};
class BSLookAtModifierUtils {
public:
  static void GetBoneAngleOffsetFwd(const BSLookAtModifierBoneData &,
                                    const hkQsTransformf &,
                                    const BSLookAtModifierBoneData &,
                                    const hkQsTransformf &, float &);
  static void GetBoneAngleOffsetVert(const BSLookAtModifierBoneData &,
                                     const hkQsTransformf &,
                                     const BSLookAtModifierBoneData &,
                                     const hkQsTransformf &, float &);
  static void modifyInternal(BSLookAtModifier &, hkaPose &,
                             hkbGeneratorOutput &, const hkbContext *);
};
// src: PC_PDB_2019 0x141f6d5c0
void BSLookAtModifier::modify(const hkbContext &context,
                              hkbGeneratorOutput &inOut) {
  if (!context.m_character || !context.m_character->m_setup ||
      !context.skeleton() || !m_ballBonesValid || m_bones.getSize() <= 0 ||
      inOut.getNumPoseLocal() <= 0)
    return;
  const hkaSkeleton *skeleton = context.skeleton();
  int paddedBones = (skeleton->m_bones.getSize() + 3) & ~3;
  int paddedSlots = (skeleton->m_floatSlots.getSize() + 3) & ~3;
  int bytes = ((paddedBones * 25 + paddedSlots) * 4 + 15) & ~15;
  char *storage = hkAllocateStack<char>(bytes);
  {
    hkaPose pose(context.skeleton(), storage);
    hkbLodUtils::initPoseFromPartialPoseLocal(
        inOut, context.skeleton(), inOut.getPartitionInfo(),
        FUN_1418bd7b0(&pose).begin(), context.skeleton()->m_bones.getSize());
    if (inOut.isValid(3)) {
      // The custom reference track stores local transforms before model
      // transforms.
      const hkQsTransformf *local = inOut.getTrackDataQsTransform(3);
      const hkQsTransformf *model =
          local + inOut.m_tracks->m_trackHeaders[3].m_capacity / 2;
      if (m_rootBone.m_index >= 0 &&
          m_rootBone.m_index < inOut.getNumPoseLocal()) {
        m_rootBone.m_customRefTransformMS = model[m_rootBone.m_index];
        m_rootBone.m_customRefTransformLS = local[m_rootBone.m_index];
      }
      for (int i = 0; i < m_bones.getSize(); ++i) {
        BSLookAtModifierBoneData &bone = m_bones[i];
        if (bone.m_index < inOut.getNumPoseLocal()) {
          bone.m_customRefTransformMS = model[bone.m_index];
          bone.m_customRefTransformLS = local[bone.m_index];
          const BSLookAtModifierBoneData &parent =
              i == 0 ? m_rootBone : m_bones[i - 1];
          if (parent.m_index >= 0 && parent.m_index < inOut.getNumPoseLocal()) {
            BSLookAtModifierUtils::GetBoneAngleOffsetFwd(
                bone, bone.m_customRefTransformMS, parent,
                parent.m_customRefTransformMS, bone.m_customOffsetFwd);
            BSLookAtModifierUtils::GetBoneAngleOffsetVert(
                bone, bone.m_customRefTransformMS, parent,
                parent.m_customRefTransformMS, bone.m_customOffsetVert);
          }
        }
      }
      m_buseCustomRefPose = true;
      m_refPoseGain = 0.0f;
    }
    BSLookAtModifierUtils::modifyInternal(*this, pose, inOut, &context);
  }
  hkDeallocateStack(storage, bytes);
}
}   // namespace f4m_141f6d5c0
