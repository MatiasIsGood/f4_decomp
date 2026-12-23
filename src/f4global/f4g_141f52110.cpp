#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatTwo DAT_142db9e90
#define hkQsTransformf_identityStorage DAT_1438314c0
#include "hkPlanarPrelude.h"
#include "havok_base.h"

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  bool memoryAvailable() const { return m_end < m_capacityMinus16; }
  TimerCommand *getEnd() { return m_end; }
  void setEnd(TimerCommand *e) { m_end = e; }
  void timer(const char *name) {
    if (memoryAvailable()) {
      TimerCommand *h = getEnd();
      h->name = name;
      h->ticks = static_cast<unsigned>(__rdtsc());
      setEnd(h + 1);
    }
  }
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
};

class hkaSkeleton {
public:
  char m_pad[0x18];
  hkArray<hkInt16> m_parentIndices;
};

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  hkQsTransformf *transforms(int id) const {
    return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) +
                                              m_tracks->m_trackHeaders[id].m_dataOffset);
  }
  int getNumPoseLocal() const { return hasTrack(2) ? m_tracks->m_trackHeaders[2].m_numData : 0; }
};

class hkbGeneratorOutputUtils {
public:
  static void copyGeneratorOutput(const hkbGeneratorOutput &from, hkbGeneratorOutput &to);
  static bool isBoneWithinRange(const hkbGeneratorOutput &output, const hkaSkeleton &skeleton, short leafwardBoneIdx,
                                short rootwardBoneIdx);
};

class hkbLodUtils {
public:
  static void transformLocalBoneToModelBone(int boneIndexIn, const hkbGeneratorOutput &output,
                                            const hkaSkeleton *skeleton, hkQsTransformf &boneModelOut);
};

struct hkbCharacterSetup {
  char m_pad[0x20];
  const hkaSkeleton *m_animationSkeleton;
};

struct hkbCharacter {
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbContext {
public:
  hkbCharacter *m_character;
};

class hkbBoneIndexArray {
public:
  char m_pad[0x30];
  hkArray<hkInt16> m_boneIndices;
};

class hkbGenerator;

class hkbPinBonesGenerator {
public:
  virtual void generate(const hkbContext &context, const hkbGeneratorOutput **activeChildrenOutput,
                        hkbGeneratorOutput &output, float timeOffset) const;

  char m_pad[0x80];
  hkbGenerator *m_referenceFrameGenerator;
  hkbGenerator *m_pinnedGenerator;
  hkbBoneIndexArray *m_boneIndices;
  float m_fraction;
};

// src: PC_PDB_2019 0x141f52110
void hkbPinBonesGenerator::generate(const hkbContext &context, const hkbGeneratorOutput **activeChildrenOutput,
                                    hkbGeneratorOutput &output, float timeOffset) const
{
  hkMonitorStream &stream = hkMonitorStream::getInstance();
  stream.timer("TthkbPinBonesGenerator::generate");

  if (activeChildrenOutput[0]->getNumPoseLocal() != 0 && activeChildrenOutput[0]->hasTrack(2) &&
      activeChildrenOutput[1]->hasTrack(2)) {
    hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);

    const hkaSkeleton *skeleton = context.m_character->m_setup->m_animationSkeleton;
    const hkInt16 *parentIndices = skeleton->m_parentIndices.begin();
    hkQsTransformf *poseLocal = output.transforms(2);
    int numBoneIndices = 0;
    if (m_boneIndices) {
      numBoneIndices = m_boneIndices->m_boneIndices.getSize();
    }
    const hkQsTransformf &worldFromModel = *output.transforms(0);
    const hkQsTransformf &refWorldFromModel = *activeChildrenOutput[1]->transforms(0);

    for (int i = 0; i < numBoneIndices; i++) {
      const hkInt16 boneIndex = m_boneIndices->m_boneIndices[i];
      if (hkbGeneratorOutputUtils::isBoneWithinRange(output, *skeleton, boneIndex, 0)) {
        const hkInt16 parentIndex = parentIndices[boneIndex];
        hkQsTransformf parentModel;
        hkQsTransformf parentWorld;
        if (parentIndex != -1) {
          hkQsTransformf modelFromParent;
          hkbLodUtils::transformLocalBoneToModelBone(parentIndex, output, skeleton, modelFromParent);
          parentModel = modelFromParent;
          parentWorld.setMul(worldFromModel, modelFromParent);
        } else {
          parentWorld = worldFromModel;
          parentModel = hkQsTransformf::getIdentity();
        }

        hkQsTransformf boneModel;
        const hkVector4f &boneTranslation = poseLocal[boneIndex].m_translation;
        hkVector4f extraTrans;
        extraTrans._setRotatedDir(parentModel.m_rotation, boneTranslation);
        boneModel.m_translation.setAdd(parentModel.m_translation, extraTrans);
        boneModel.m_rotation.setMul(parentModel.m_rotation, poseLocal[boneIndex].m_rotation);
        boneModel.m_scale.setMul(parentModel.m_scale, poseLocal[boneIndex].m_scale);
        hkQsTransformf boneWorld;
        boneWorld.setMul(worldFromModel, boneModel);

        hkQsTransformf refBoneWorld;
        {
          hkQsTransformf refBoneModel;
          hkbLodUtils::transformLocalBoneToModelBone(boneIndex, *activeChildrenOutput[1], skeleton, refBoneModel);
          refBoneWorld.setMul(refWorldFromModel, refBoneModel);
        }

        hkQsTransformf blended;
        blended.setInterpolate4(boneWorld, refBoneWorld, hkSimdFloat32(m_fraction));

        poseLocal[boneIndex].setMulInverseMul(parentWorld, blended);
      }
    }
  }

  stream.timer(DAT_142c630d0);
}
