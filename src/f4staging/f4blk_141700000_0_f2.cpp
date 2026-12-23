// src/f4staging/f4blk_141700000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141700a30
#pragma push_macro("g_vectorfConstants")
namespace f4m_141700a30 {
#define g_vectorfConstants DAT_143828450

class hkbGeneratorOutput {
public:
  enum StandardTracks { TRACK_WORLD_FROM_MODEL = 0 };
  struct TrackHeader {
    hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    hkInt8 m_flags, m_type;
  };
  struct Tracks {
    hkInt32 m_numBytes, m_numTracks;
    hkInt8 m_unused[8];
    TrackHeader m_trackHeaders[1];
  };
  __forceinline const hkQsTransformf *getTrackDataQsTransform(int trackId) const {
    const hkQsTransformf *p = reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
    return p;
  }
  __forceinline const hkQsTransformf &getWorldFromModel() const { return *(getTrackDataQsTransform(TRACK_WORLD_FROM_MODEL)); }
  Tracks *m_tracks;
};

class hkbCharacter {
public:
  char m_pad[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  __forceinline const hkQsTransformf &worldFromModel() const { return m_generatorOutput->getWorldFromModel(); }
};

class hkbContext {
public:
  class hkbPhysicsInterface *getPhysicsInterface() const;
};

class hkbPhysicsInterface {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void getRigidBodyTransform(hkReferencedObject *rigidBody, hkQsTransformf &transformOut) const;
};

class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<char *> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
};

class hkbRagdollInterface : public hkReferencedObject {
public:
  virtual bool isInWorld() const;
  virtual void v5();
  virtual void v6();
  virtual hkReferencedObject *getRigidBodyOfBone(int index) const;
  virtual void v8();
  virtual void v9();
  virtual const hkaSkeleton *getSkeleton() const;
  virtual void v11();
  virtual void getPoseWorldSpace(hkQsTransformf *poseWorldSpaceOut) const;
  short getNumBones() const { return (short)getSkeleton()->m_bones.getSize(); }
};

class hkaSkeletonUtils {
public:
  static void getModelSpaceScale(const hkaSkeleton &skeleton, const hkQsTransformf *poseLocal, int boneId,
                                 hkVector4f &scaleOut);
  static void transformWorldPoseToLocalPose(int numTransforms, const short *parentIndices,
                                            const hkQsTransformf &worldFromModel,
                                            const hkQsTransformf *__restrict poseWorld,
                                            hkQsTransformf *__restrict poseLocalOut);
  static void transformLocalPoseToWorldPose(int numTransforms, const short *parentIndices,
                                            const hkQsTransformf &worldFromModel,
                                            const hkQsTransformf *__restrict poseLocal,
                                            hkQsTransformf *__restrict poseWorldOut);
};

class hkaSampleAndCombineUtils {
public:
  static void scaleTranslations(float scaleR, hkQsTransformf *poseInOut, int numTransforms);
};

class hkbRagdollUtils {
public:
  static void getApproxCurrentPoseWorldSpace(hkbPhysicsInterface *physicsInterface,
                                             hkbRagdollInterface *ragdollInterface,
                                             hkQsTransformf *poseWorldSpaceOut, int poseOutSize, float timeRemainder);
};

class hkbRagdollDriver : public hkReferencedObject {
public:
  static void scalePose(bool abToPhysics, int aiNumTransf, const hkQsTransformf *apUnscaledTransfAC,
                        hkQsTransformf *apScaleTransfA, float afCharacterScale);
  static void scaleTransf(bool abToPhysics, const hkQsTransformf &arUnscaledTransfC, hkQsTransformf &arScaledTransf);

protected:
  void updateRagdollPoseWS(const hkbContext &context, float timeRemainder);

  float m_ragdollBlendOutTime;
  char m_worldFromModelModeData[8];
  hkBool m_autoAddRemoveRagdollToWorld;
  hkBool m_useAsynchronousStepping;
  hkBool m_wroteTransformToCharacter;
  hkQsTransformf m_lastWorldFromModel;
  char m_worldFromModelModeDataInternal[6];
  signed char m_worldFromModelMode;
  char m_pad;
  char m_attachedRigidBodyToIndexMap[16];
  hkbCharacter *m_character;
  hkbRagdollInterface *m_ragdollInterface;
  hkQsTransformf *m_ragdollPoseWS;
};

// src: PC_PDB_2019 0x141700a30
void hkbRagdollDriver::updateRagdollPoseWS(const hkbContext &context, float timeRemainder) {
  if (m_ragdollPoseWS == 0) {
    int numBones = m_ragdollInterface->getSkeleton()->m_bones.getSize();
    m_ragdollPoseWS = static_cast<hkQsTransformf *>(
        hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(), (short)numBones * (int)sizeof(hkQsTransformf)));
  }
  const int numBones = m_ragdollInterface->getNumBones();
  hkQsTransformf *poseWS = hkAllocateStack<hkQsTransformf>(numBones);
  if (m_useAsynchronousStepping && m_ragdollInterface->isInWorld()) {
    hkbPhysicsInterface *physicsInterface = context.getPhysicsInterface();
    if (physicsInterface) {
      hkbRagdollUtils::getApproxCurrentPoseWorldSpace(physicsInterface, m_ragdollInterface, poseWS,
                                                      m_ragdollInterface->getNumBones(), timeRemainder);
    }
  } else {
    m_ragdollInterface->getPoseWorldSpace(poseWS);
  }
  const float oneF = 1.0f;
  const float characterScale = m_character->worldFromModel().m_scale(0) > 0.0f
                                   ? m_character->worldFromModel().m_scale(0)
                                   : oneF;
  scalePose(false, numBones, poseWS, m_ragdollPoseWS, 1.0f);
  hkQsTransformf worldFromModel = m_character->worldFromModel();
  if (m_worldFromModelMode == 4) {
    hkQsTransformf ragdollWorldFromModel;
    ragdollWorldFromModel.setIdentity();
    hkReferencedObject *rigidBody = m_ragdollInterface->getRigidBodyOfBone(0);
    if (rigidBody) {
      hkbPhysicsInterface *physicsInterface = context.getPhysicsInterface();
      if (physicsInterface) {
        physicsInterface->getRigidBodyTransform(rigidBody, ragdollWorldFromModel);
        hkaSkeletonUtils::getModelSpaceScale(*m_ragdollInterface->getSkeleton(),
                                             m_ragdollInterface->getSkeleton()->m_referencePose.begin(), 0,
                                             ragdollWorldFromModel.m_scale);
      }
    }
    scaleTransf(false, ragdollWorldFromModel, worldFromModel);
  }
  hkVector4f ones, zero;
  ones.setAll(1.0f);
  zero.setZero();
  worldFromModel.m_scale.setXYZ_W(ones, zero);
  hkQsTransformf *poseLocal = hkAllocateStack<hkQsTransformf>(numBones);
  hkaSkeletonUtils::transformWorldPoseToLocalPose(numBones, m_ragdollInterface->getSkeleton()->m_parentIndices.begin(),
                                                  worldFromModel, m_ragdollPoseWS, poseLocal);
  hkaSampleAndCombineUtils::scaleTranslations(1.0f / characterScale, poseLocal, numBones);
  hkaSkeletonUtils::transformLocalPoseToWorldPose(numBones, m_ragdollInterface->getSkeleton()->m_parentIndices.begin(),
                                                  worldFromModel, poseLocal, m_ragdollPoseWS);
  hkDeallocateStack(poseLocal, numBones);
  hkDeallocateStack(poseWS, numBones);
}
}   // namespace f4m_141700a30
#pragma pop_macro("g_vectorfConstants")
