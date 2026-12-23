// src/f4staging/f4blk_141720000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141726950
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141726950 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkaSkeleton;
class hkaPose {
public:
  enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2 };
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose, m_modelPose;
  mutable hkArray<unsigned> m_boneFlags;
  const hkQsTransformf &getBoneModelSpace(int bone) const {
    return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
  }
  hkQsTransformf &accessBoneLocalSpace(int boneIdx);

private:
  const hkQsTransformf &calculateBoneModelSpace(int bone) const;
};

struct hkbFootIkDriverInfo : public hkReferencedObject {
  struct Leg {
    char m_pad[0x3c];
    hkInt16 m_hipIndex;
    char m_pad2[0x50 - 0x3e];
  };
  hkArray<Leg> m_legs;
};

struct hkbCharacterData {
  char m_pad[0x40];
  hkVector4f m_modelUpMS;
  char m_pad2[0x98 - 0x50];
  hkbFootIkDriverInfo *m_footIkDriverInfo;
};

class hkbCharacterSetup {
public:
  char m_pad[0x40];
  hkbCharacterData *m_data;
};

struct hkbCharacter {
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbContext {
public:
  hkbCharacter *m_character;
};

struct hkbFootIkGains {
  float m_pad[9];
  float m_hipOrientationGain;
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
  hkQsTransformf &getWorldFromModel() {
    return *reinterpret_cast<hkQsTransformf *>((&m_tracks->m_trackHeaders[0].m_dataOffset)[0] + reinterpret_cast<char *>(m_tracks));
  }
};

class hkbFootIkDriver {
private:
  void adjustHipOrientation(const hkbContext &context, hkbGeneratorOutput &inOut, hkaPose &pose,
                            const hkVector4f &upVector, hkbFootIkGains &gains);
};

// src: PC_PDB_2019 0x141726950
void hkbFootIkDriver::adjustHipOrientation(const hkbContext &context, hkbGeneratorOutput &inOut, hkaPose &pose,
                                           const hkVector4f &upVector, hkbFootIkGains &gains) {
  hkbFootIkDriverInfo *info = context.m_character->m_setup->m_data->m_footIkDriverInfo;
  int numLegs = info->m_legs.getSize();
  if (gains.m_hipOrientationGain > 0.0f) {
    hkVector4f epsilon;
    epsilon.setAll(1e-3f);
    hkVector4f modelUp;
    modelUp.setRotatedDir(inOut.getWorldFromModel().m_rotation, context.m_character->m_setup->m_data->m_modelUpMS);
    modelUp.normalize<3>();
    hkVector4f diff;
    diff.setSub(modelUp, upVector);
    diff.setAbs(diff);
    
    if (!diff.lessEqual(epsilon).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
      hkQuaternionf rot;
      hkQuaternionUtilImpl<float>::_computeShortestRotation(modelUp, upVector, rot);
      for (int i = 0; i < numLegs; i++) {
        int hip = info->m_legs[i].m_hipIndex;
        const hkQsTransformf &hipModel = pose.getBoneModelSpace(hip);
        const hkQsTransformf &worldFromModel = inOut.getWorldFromModel();
        hkQuaternionf worldFromHip;
        worldFromHip.setMul(worldFromModel.m_rotation, hipModel.m_rotation);
        if (rot.hasValidAxis()) {
          hkVector4f axis;
          rot.getAxis(axis);
          hkVector4f localAxis;
          localAxis.setRotatedInverseDir(worldFromHip, axis);
          hkQuaternionf adjust;
          adjust.setAxisAngle(localAxis, rot.getAngleSr().getReal() * gains.m_hipOrientationGain);
          hkQsTransformf &local = pose.accessBoneLocalSpace(hip);
          local.m_rotation.setMul(local.m_rotation, adjust);
        }
      }
    }
  }
}
}   // namespace f4m_141726950
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141726ea0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141726ea0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0


class hkbContext;
class hkbFootIkDriver;

struct hkbFootIkDriverInfo {
  char m_pad[0x42];
  hkBool m_useNarrowQuadrupedNormal;
};

struct hkbCharacterData {
  char m_pad[0x40];
  hkVector4f m_modelUpMS;
};

class hkbCharacterSetup {
public:
  char m_pad[0x40];
  hkbCharacterData *m_data;
};

struct hkbCharacter {
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbContext {
public:
  hkbCharacter *m_character;
};

struct hkbFootIkGains {
  float m_pad[8];
  float m_alignWorldFromModelGain;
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
  enum StandardTracks { TRACK_WORLD_FROM_MODEL = 0 };
  __forceinline const hkQsTransformf *getTrackDataQsTransform(int trackId) const {
    const hkQsTransformf *p = reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
    return p;
  }
  __forceinline hkQsTransformf *accessTrackDataQsTransform(int trackId) {
    hkQsTransformf *p = reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
    return p;
  }
  __forceinline const hkQsTransformf &getWorldFromModel() const { return *(getTrackDataQsTransform(TRACK_WORLD_FROM_MODEL)); }
  __forceinline hkQsTransformf &accessWorldFromModel() { return *(accessTrackDataQsTransform(TRACK_WORLD_FROM_MODEL)); }
};

extern void FUN_1417272e0(hkbFootIkDriver *self, const hkbContext &context, const hkQsTransformf &worldFromModel,
                          const hkVector4f &raycastUp, hkVector4f &groundNormal) throw();

class hkbFootIkDriver {
public:
  void alignWorldFromModelUpWithGroundNormal(const hkbContext &context, const hkVector4f &raycastUp,
                                             hkbGeneratorOutput &inOut, hkbFootIkGains &gains);
  __forceinline void computeGroundNormal(const hkbContext &context, const hkQsTransformf &worldFromModel,
                                         const hkVector4f &raycastUp, hkVector4f &groundNormal) throw() {
    FUN_1417272e0(this, context, worldFromModel, raycastUp, groundNormal);
  }

  char m_pad[0x30];
  hkQuaternionf m_alignRotation;
};

// src: PC_PDB_2019 0x141726ea0
void hkbFootIkDriver::alignWorldFromModelUpWithGroundNormal(const hkbContext &context, const hkVector4f &raycastUp,
                                                            hkbGeneratorOutput &inOut, hkbFootIkGains &gains) {
  if (gains.m_alignWorldFromModelGain > 0.0f) {
    const hkQsTransformf &worldFromModel = inOut.getWorldFromModel();
    hkVector4f groundNormal = hkVector4f::getZero();
    computeGroundNormal(context, worldFromModel, raycastUp, groundNormal);
    hkVector4f modelUp;
    modelUp.setRotatedDir(worldFromModel.m_rotation, context.m_character->m_setup->m_data->m_modelUpMS);
    modelUp.normalize<3>();
    hkVector4f diff;
    diff.setSub(groundNormal, modelUp);
    diff.setAbs(diff);
    hkVector4f epsilon;
    epsilon.setAll(1e-3f);
    if (!diff.lessEqual(epsilon).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
      hkQuaternionf rot;
      hkQuaternionUtilImpl<float>::_computeShortestRotation(modelUp, groundNormal, rot);
      if (rot.getAngleSr().getReal() > 0.0f) {
        hkVector4f axis;
        rot.getAxis(axis);
        m_alignRotation.setAxisAngle(axis, rot.getAngleSr().getReal() * gains.m_alignWorldFromModelGain);
        {
          inOut.accessWorldFromModel().m_rotation.setMul(m_alignRotation, inOut.getWorldFromModel().m_rotation);
        }
      }
    }
  }
}
}   // namespace f4m_141726ea0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
