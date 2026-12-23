// src/f4staging/f4blk_141870000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14187b600
namespace f4m_14187b600 {
// src: PC_PDB_2019 0x14187b600
class hkbHandIkDriver {
public:
    void reset();
};

void hkbHandIkDriver::reset()
{
    *reinterpret_cast<unsigned char*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x20) = 0;
}
}   // namespace f4m_14187b600

// @f4 0x14187b610
#pragma push_macro("s_alloc")
namespace f4m_14187b610 {
#define s_alloc DAT_14382a4d0

class hkLocalFrame;
class hkbCharacter;
class hkbContext;
class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;
  __forceinline hkbHandle() : m_rigidBody(0) {}
  __forceinline void clear() {
    m_frame = 0;
    m_rigidBody = 0;
    m_character = 0;
    m_animationBoneIndex = -1;
  }
};

extern bool FUN_14198bc80(const hkbContext &context, const char *localFrameName, hkbHandle &handleOut);

struct HandInfo {
  char m_pad[0x58];
  hkStringPtr m_localFrameName;
};
class hkbHandIkDriverInfo : public hkReferencedObject {
public:
  hkArray<HandInfo> m_hands;
};

class hkbHandIkDriver : public hkReferencedObject {
public:
  struct InternalHandData {
    hkbHandle m_localFrameHandle;
    hkbHandle m_targetHandle;
    char m_rest[0xf0 - 0x60];
    __forceinline InternalHandData() {}
    ~InternalHandData();
  };
  hkArray<InternalHandData> m_internalHandData;
  hkBool m_isSetUp;
  void resetInternal(const hkbContext &context, const hkbHandIkDriverInfo &info);
};

// src: PC_PDB_2019 0x14187b610
void hkbHandIkDriver::resetInternal(const hkbContext &context, const hkbHandIkDriverInfo &info) {
  const int numHands = info.m_hands.getSize();
  m_internalHandData.setSize(numHands);
  hkString::memSet4(m_internalHandData.begin(), 0, (int)(((unsigned long long)(long long)numHands * sizeof(InternalHandData)) >> 2));
  for (int i = 0; i < numHands; i++) {
    InternalHandData &handData = m_internalHandData[i];
    handData.m_localFrameHandle.clear();
    FUN_14198bc80(context, info.m_hands[i].m_localFrameName.cString(), m_internalHandData[i].m_localFrameHandle);
  }
  m_isSetUp = true;
}
}   // namespace f4m_14187b610
#pragma pop_macro("s_alloc")

// @f4 0x14187b800
namespace f4m_14187b800 {
class hkLocalFrame {
public:
  void getTransformToRoot(hkTransformf &transform) const;
};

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

private:
  const hkQsTransformf &calculateBoneModelSpace(int bone) const;
};

class hkaTwoJointsIkSolver {
public:
  struct Setup {
    hkInt16 m_firstJointIdx;
    hkInt16 m_secondJointIdx;
    hkInt16 m_endBoneIdx;
    hkInt16 m_firstJointTwistIdx;
    hkInt16 m_secondJointTwistIdx;
    hkVector4f m_hingeAxisLS;
    hkReal m_cosineMaxHingeAngle;
    hkReal m_cosineMinHingeAngle;
    hkReal m_twistGain;
    hkReal m_firstJointIkGain;
    hkReal m_secondJointIkGain;
    hkReal m_endJointIkGain;
    hkVector4f m_endTargetMS;
    hkQuaternionf m_endTargetRotationMS;
    hkVector4f m_endBoneOffsetLS;
    hkQuaternionf m_endBoneRotationOffsetLS;
    hkBool m_enforceEndPosition;
    hkBool m_enforceEndRotation;
    __forceinline Setup()
        : m_firstJointIdx(-1), m_secondJointIdx(-1), m_endBoneIdx(-1), m_firstJointTwistIdx(-1),
          m_secondJointTwistIdx(-1), m_cosineMaxHingeAngle(-1.0f), m_cosineMinHingeAngle(1.0f), m_twistGain(0.0f),
          m_firstJointIkGain(1.0f), m_secondJointIkGain(1.0f), m_endJointIkGain(1.0f), m_enforceEndPosition(true),
          m_enforceEndRotation(false) {
      m_hingeAxisLS = hkVector4f::getZero();
      m_endTargetMS = hkVector4f::getZero();
      m_endTargetRotationMS.setIdentity();
      m_endBoneOffsetLS = hkVector4f::getZero();
      m_endBoneRotationOffsetLS.setIdentity();
    }
  };
  static hkBool solve(const Setup &setup, hkaPose &poseInOut);
};

class hkbCharacter;

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  hkbCharacter *m_character;
  hkInt16 m_animationBoneIndex;
  __forceinline bool isValid() const { return m_rigidBody != 0 || m_character != 0; }
};

class hkbHandIkDriverInfo : public hkReferencedObject {
public:
  struct Hand {
    hkVector4f m_elbowAxisLS;
    hkVector4f m_backHandNormalLS;
    hkVector4f m_handOffsetLS;
    hkQuaternionf m_handOrienationOffsetLS;
    hkReal m_maxElbowAngleDegrees;
    hkReal m_minElbowAngleDegrees;
    hkInt16 m_shoulderIndex;
    hkInt16 m_shoulderSiblingIndex;
    hkInt16 m_elbowIndex;
    hkInt16 m_elbowSiblingIndex;
    hkInt16 m_wristIndex;
    hkBool m_enforceEndPosition;
    hkBool m_enforceEndRotation;
    hkStringPtr m_localFrameName;
  };
  hkArray<Hand> m_hands;
};

class hkbHandIkDriver : public hkReferencedObject {
public:
  struct InternalHandData {
    hkbHandle m_localFrameHandle;
    hkbHandle m_targetHandle;
    unsigned char m_transformAndBlendState[0x90];
  };
  hkArray<InternalHandData> m_internalHandData;
  hkBool m_isSetUp;

private:
  void doArmIKModelSpace(int handIndex, hkReal firstJointGain, hkReal secondJointGain, hkReal endJointGain,
                         const hkVector4f &targetInModelSpace, const hkQuaternionf &targetRotationInModelSpace,
                         const hkbHandIkDriverInfo &info, hkaPose &poseInOut);
};

// src: PC_PDB_2019 0x14187b800
void hkbHandIkDriver::doArmIKModelSpace(int handIndex, hkReal firstJointGain, hkReal secondJointGain,
                                        hkReal endJointGain, const hkVector4f &targetInModelSpace,
                                        const hkQuaternionf &targetRotationInModelSpace,
                                        const hkbHandIkDriverInfo &info, hkaPose &poseInOut) {
  const hkbHandIkDriverInfo::Hand &hand = info.m_hands[handIndex];

  hkaTwoJointsIkSolver::Setup setup;
  setup.m_firstJointIdx = hand.m_shoulderIndex;
  setup.m_secondJointIdx = hand.m_elbowIndex;
  setup.m_endBoneIdx = hand.m_wristIndex;
  setup.m_hingeAxisLS = hand.m_elbowAxisLS;
  setup.m_firstJointIkGain = firstJointGain;
  setup.m_secondJointIkGain = secondJointGain;
  setup.m_endJointIkGain = endJointGain;
  setup.m_endTargetMS = targetInModelSpace;
  setup.m_endTargetRotationMS = targetRotationInModelSpace;
  setup.m_cosineMaxHingeAngle = hkMath::cos(hand.m_maxElbowAngleDegrees * 0.017453292f);
  setup.m_cosineMinHingeAngle = hkMath::cos(hand.m_minElbowAngleDegrees * 0.017453292f);
  setup.m_endBoneOffsetLS = hand.m_handOffsetLS;
  setup.m_endBoneRotationOffsetLS = hand.m_handOrienationOffsetLS;
  setup.m_enforceEndPosition = hand.m_enforceEndPosition;
  setup.m_enforceEndRotation = hand.m_enforceEndRotation;
  setup.m_endBoneRotationOffsetLS.normalize();
  setup.m_endTargetRotationMS.normalize();

  const hkbHandle &localFrameHandle = m_internalHandData[handIndex].m_localFrameHandle;
  if (localFrameHandle.isValid() && localFrameHandle.m_character != 0 && localFrameHandle.m_animationBoneIndex >= 0) {
    const hkQsTransformf wristMS = poseInOut.getBoneModelSpace(setup.m_endBoneIdx);
    hkTransformf frameTransform;
    localFrameHandle.m_frame->getTransformToRoot(frameTransform);
    hkQsTransformf boneFromFrame;
    boneFromFrame.setFromTransformNoScale(frameTransform);
    const hkQsTransformf boneMS = poseInOut.getBoneModelSpace(localFrameHandle.m_animationBoneIndex);
    hkQsTransformf modelFromFrame;
    modelFromFrame.setMul(boneMS, boneFromFrame);
    hkQsTransformf wristFromFrame;
    wristFromFrame.setMulInverseMul(wristMS, modelFromFrame);
    const hkQuaternionf &rotation = setup.m_endBoneRotationOffsetLS;
    const hkVector4f &translation = setup.m_endBoneOffsetLS;
    const hkQsTransformf offset(translation, rotation);
    hkQsTransformf result;
    result.setMul(wristFromFrame, offset);
    setup.m_endBoneOffsetLS = result.getTranslation();
    setup.m_endBoneRotationOffsetLS = result.getRotation();
  }
  hkaTwoJointsIkSolver::solve(setup, poseInOut);
}
}   // namespace f4m_14187b800

// @f4 0x14187bfd0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14187bfd0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

class hkbHandIkDriverInfo;
class hkaPose;
class hkbHandIkDriver {
    void doArmIKModelSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &,
                           const hkbHandIkDriverInfo &, hkaPose &);
    void doArmIKWorldSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &,
                           const hkQsTransformf &, const hkbHandIkDriverInfo &, hkaPose &);
};

// src: PC_PDB_2019 0x14187bfd0
void hkbHandIkDriver::doArmIKWorldSpace(int handIndex, float firstJointGain, float secondJointGain,
                                        float endJointGain, const hkVector4f &targetInWorldSpace,
                                        const hkQuaternionf &targetRotationInWorldSpace,
                                        const hkQsTransformf &worldFromModel, const hkbHandIkDriverInfo &info,
                                        hkaPose &poseInOut) {
    hkQsTransformf modelFromTarget;
    hkQsTransformf inverse;
    hkQsTransformf worldFromTarget;
    worldFromTarget.m_translation = targetInWorldSpace;
    worldFromTarget.m_rotation.m_vec = targetRotationInWorldSpace.m_vec;
    worldFromTarget.m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();
    modelFromTarget.m_translation.setRotatedInverseDir(worldFromModel.m_rotation, worldFromModel.m_translation);
    inverse.m_translation.setNeg<4>(modelFromTarget.m_translation);
    inverse.m_rotation.setInverse(worldFromModel.m_rotation);
    inverse.m_scale.setReciprocal(worldFromModel.m_scale);
    inverse.m_scale.zeroComponent<3>();
    modelFromTarget.setMul(inverse, worldFromTarget);
    doArmIKModelSpace(handIndex, firstJointGain, secondJointGain, endJointGain, modelFromTarget.m_translation,
                      modelFromTarget.m_rotation, info, poseInOut);
}
}   // namespace f4m_14187bfd0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
