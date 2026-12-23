// src/f4staging/f4blk_141ee0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ee31d0
namespace f4m_141ee31d0 {
class hkLocalFrame {
public:
    void getTransformToRoot(hkTransformf &transform) const;
};

class hkaSkeleton;
class hkaPose {
public:
    const hkQsTransformf &getBoneModelSpace(int boneIdx) const {
        if ((m_boneFlags[boneIdx] & 2) == 0) {
            return m_modelPose[boneIdx];
        }
        return calculateBoneModelSpace(boneIdx);
    }

private:
    const hkQsTransformf &calculateBoneModelSpace(int boneIdx) const;

    const hkaSkeleton *m_skeleton;
    hkArray<hkQsTransformf> m_localPose;
    hkArray<hkQsTransformf> m_modelPose;
    hkArray<hkUint32> m_boneFlags;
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
        float m_cosineMaxHingeAngle;
        float m_cosineMinHingeAngle;
        float m_maxHingeAngleDifference;
        float m_firstJointIkGain;
        float m_secondJointIkGain;
        float m_endJointIkGain;
        hkVector4f m_endTargetMS;
        hkQuaternionf m_endTargetRotationMS;
        hkVector4f m_endBoneOffsetLS;
        hkQuaternionf m_endBoneRotationOffsetLS;
        hkBool m_enforceEndPosition;
        hkBool m_enforceEndRotation;

        Setup()
            : m_firstJointIdx(-1), m_secondJointIdx(-1), m_endBoneIdx(-1), m_firstJointTwistIdx(-1),
              m_secondJointTwistIdx(-1), m_hingeAxisLS(hkVector4f::getZero()), m_cosineMaxHingeAngle(-1.0f),
              m_cosineMinHingeAngle(1.0f), m_maxHingeAngleDifference(0.0f), m_firstJointIkGain(1.0f), m_secondJointIkGain(1.0f),
              m_endJointIkGain(1.0f), m_endTargetMS(hkVector4f::getZero()),
              m_endTargetRotationMS(hkQuaternionf::getIdentity()), m_endBoneOffsetLS(hkVector4f::getZero()),
              m_endBoneRotationOffsetLS(hkQuaternionf::getIdentity()), m_enforceEndPosition(true),
              m_enforceEndRotation(false) {}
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

    bool isValid() const { return (m_rigidBody.val() != 0) || (m_character != 0); }
};

class hkbHandIkModifier {
public:
    struct Hand {
        hkVector4f m_elbowAxisLS;
        hkVector4f m_backHandNormalLS;
        hkVector4f m_handOffsetLS;
        hkQuaternionf m_handOrientationOffsetLS;
        float m_maxElbowAngleDegrees;
        float m_minElbowAngleDegrees;
        hkInt16 m_shoulderIndex;
        hkInt16 m_shoulderSiblingIndex;
        hkInt16 m_elbowIndex;
        hkInt16 m_elbowSiblingIndex;
        hkInt16 m_wristIndex;
        hkBool m_enforceEndPosition;
        hkBool m_enforceEndRotation;
        const char *m_localFrameName;
    };

    struct InternalHandData {
        hkVector4f m_currentTargetMS;
        hkQuaternionf m_currentTargetRotationMS;
        hkVector4f m_currentTargetHandNormalMS;
        hkbHandle m_localFrameHandle;
        float m_currentPositionOnFraction;
        float m_targetPositionOnFraction;
        float m_currentNormalOnFraction;
        float m_targetNormalOnFraction;
        float m_fadeInDuration;
        float m_fadeOutDuration;
        float m_previousTrackOnFraction;
    };

private:
    void doArmIKModelSpace(int hand, float firstJointGain, float secondJointGain, float endJointGain,
                           const hkVector4f &targetInModelSpace, const hkQuaternionf &targetRotationInModelSpace,
                           hkaPose &poseInOut);

    char m_modifier[0x58];
    hkArray<Hand> m_hands;
    hkInt8 m_fadeInOutCurve;
    hkArray<InternalHandData> m_internalHandData;
};

// src: PC_PDB_2019 0x141ee31d0
void hkbHandIkModifier::doArmIKModelSpace(int hand, float firstJointGain, float secondJointGain,
                                          float endJointGain, const hkVector4f &targetInModelSpace,
                                          const hkQuaternionf &targetRotationInModelSpace, hkaPose &poseInOut) {
    InternalHandData *handData = m_internalHandData.begin();
    hkaTwoJointsIkSolver::Setup setup;
    setup.m_firstJointIdx = m_hands[hand].m_shoulderIndex;
    setup.m_secondJointIdx = m_hands[hand].m_elbowIndex;
    setup.m_endBoneIdx = m_hands[hand].m_wristIndex;
    setup.m_hingeAxisLS = m_hands[hand].m_elbowAxisLS;
    setup.m_firstJointIkGain = firstJointGain;
    setup.m_secondJointIkGain = secondJointGain;
    setup.m_endJointIkGain = endJointGain;
    setup.m_endTargetMS = targetInModelSpace;
    setup.m_endTargetRotationMS = targetRotationInModelSpace;
    setup.m_cosineMaxHingeAngle = hkMath::cos(m_hands[hand].m_maxElbowAngleDegrees * 0.017453292f);
    setup.m_cosineMinHingeAngle = hkMath::cos(m_hands[hand].m_minElbowAngleDegrees * 0.017453292f);
    setup.m_endBoneOffsetLS = m_hands[hand].m_handOffsetLS;
    setup.m_endBoneRotationOffsetLS = m_hands[hand].m_handOrientationOffsetLS;
    setup.m_enforceEndPosition = m_hands[hand].m_enforceEndPosition;
    setup.m_enforceEndRotation = m_hands[hand].m_enforceEndRotation;

    const hkbHandle &localFrame = handData[hand].m_localFrameHandle;
    setup.m_endBoneRotationOffsetLS.normalize();
    setup.m_endTargetRotationMS.normalize();

    if (localFrame.isValid() && localFrame.m_character &&
        localFrame.m_animationBoneIndex >= 0) {
        hkQsTransformf modelFromEndBone = poseInOut.getBoneModelSpace(setup.m_endBoneIdx);
        hkTransformf parentBoneFromLocalFrameT;
        localFrame.m_frame->getTransformToRoot(parentBoneFromLocalFrameT);
        hkQsTransformf parentBoneFromLocalFrame;
        parentBoneFromLocalFrame.setFromTransformNoScale(parentBoneFromLocalFrameT);

        const hkQsTransformf bone = poseInOut.getBoneModelSpace(localFrame.m_animationBoneIndex);
        hkQsTransformf frameMS;
        frameMS.setMul(bone, parentBoneFromLocalFrame);
        hkQsTransformf wristFromFrame;
        wristFromFrame.setMulInverseMul(modelFromEndBone, frameMS);

        hkQsTransformf offset;
        offset.m_translation = setup.m_endBoneOffsetLS;
        offset.m_rotation = setup.m_endBoneRotationOffsetLS;
        offset.m_scale.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        offset.setMul(wristFromFrame, offset);
        setup.m_endBoneOffsetLS = offset.m_translation;
        setup.m_endBoneRotationOffsetLS = offset.m_rotation;
    }

    hkaTwoJointsIkSolver::solve(setup, poseInOut);
}
}   // namespace f4m_141ee31d0

// @f4 0x141ee39b0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141ee39b0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

class hkaPose;
class hkbHandIkModifier {
    void doArmIKModelSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &, hkaPose &);
    void doArmIKWorldSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &,
                           const hkQsTransformf &, hkaPose &);
};

// src: PC_PDB_2019 0x141ee39b0
void hkbHandIkModifier::doArmIKWorldSpace(int hand, float firstJointGain, float secondJointGain,
                                          float endJointGain, const hkVector4f &targetInWorldSpace,
                                          const hkQuaternionf &targetRotationInWorldSpace,
                                          const hkQsTransformf &worldFromModel, hkaPose &poseInOut) {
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
    doArmIKModelSpace(hand, firstJointGain, secondJointGain, endJointGain, modelFromTarget.m_translation,
                      modelFromTarget.m_rotation, poseInOut);
}
}   // namespace f4m_141ee39b0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
