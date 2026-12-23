// src/f4staging/f4blk_142000000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14200c1e0
namespace f4m_14200c1e0 {
class hkbNodeInfo;

// hkbBindable members are not known; neutral scalars keep hkbNode's fields at their real offsets.
class hkbBindable : public hkReferencedObject
{
public:
	uint64_t uiUnknown10;   // meaning unknown
	uint64_t uiUnknown18;   // meaning unknown
	uint64_t uiUnknown20;   // meaning unknown
	uint64_t uiUnknown28;   // meaning unknown
};

class hkbNode : public hkbBindable
{
public:
	hkUlong m_userData;          // +0x30
	hkStringPtr m_name;          // +0x38
	hkUint16 m_id;               // +0x40
	hkInt8 m_cloneState;         // +0x42 (hkEnum<CloneState, signed char>)
	hkUint8 m_type;              // +0x43 (hkEnum<hkbNodeType, unsigned char>)
	hkbNodeInfo* m_nodeInfo;     // +0x48
};

class hkbModifier : public hkbNode
{
public:
	hkBool m_enable;        // +0x50
};

// Member names and offsets from the class reflection data in the game.
struct BSLookAtModifierBoneData
{
	hkInt16 m_index;                         // +0x000
	hkVector4f m_fwdAxisLS;                  // +0x010
	hkVector4f m_upAxisLS;                   // +0x020
	hkBool m_specifyAxesByColor;             // +0x030
	hkInt8 m_forwardAxisColor;               // +0x031 (enum stored as int8)
	hkInt8 m_upAxisColor;                    // +0x032 (enum stored as int8)
	float m_limitAngleDegrees;               // +0x034
	float m_limitAngleDegreesLeft;           // +0x038
	float m_limitAngleDegreesRight;          // +0x03C
	float m_limitAngleDegreesUp;             // +0x040
	float m_limitAngleDegreesDown;           // +0x044
	float m_onGain;                          // +0x048
	float m_offGain;                         // +0x04C
	float m_onLeadIn;                        // +0x050
	float m_offLeadIn;                       // +0x054
	hkBool m_rotateAboutAxes;                // +0x058
	hkBool m_enabled;                        // +0x059
	hkBool m_drawDebugInfo;                  // +0x05A
	hkVector4f m_axisFwdLS;                  // +0x060
	hkVector4f m_axisUpLS;                   // +0x070
	hkVector4f m_axisSideLS;                 // +0x080
	hkVector4f m_currentFwdAxisLS;           // +0x090
	hkQuaternionf m_currentRotMS;            // +0x0A0
	float m_currentGain;                     // +0x0B0
	hkQsTransformf m_defaultRefTransformMS;  // +0x0C0
	hkQsTransformf m_defaultRefTransformLS;  // +0x0F0
	float m_defaultOffsetFwd;                // +0x120
	float m_defaultOffsetVert;               // +0x124
	hkQsTransformf m_customRefTransformMS;   // +0x130
	hkQsTransformf m_customRefTransformLS;   // +0x160
	float m_customOffsetFwd;                 // +0x190
	float m_customOffsetVert;                // +0x194
	hkQsTransformf m_currentRefTransformMS;  // +0x1A0
	hkQsTransformf m_currentRefTransformLS;  // +0x1D0
	float m_currentOffsetFwd;                // +0x200
	float m_currentOffsetVert;               // +0x204
};

// Fields after m_limitAngleThresholdDegrees are left out: this function does not use them.
class BSLookAtModifier : public hkbModifier
{
public:
	hkBool m_additive;                                                   // +0x058
	hkBool m_clampAdditive;                                              // +0x059
	hkInt8 m_target;                                                     // +0x05A (hkEnum<TARGET, signed char>)
	hkBool m_HeadTrackingOn1;                                            // +0x05B
	hkBool m_HeadTrackingOn2;                                            // +0x05C
	hkInt8 m_characterType;                                              // +0x05D (hkEnum<CHARACTER_TYPE, signed char>)
	BSLookAtModifierBoneData m_rootBone;                                 // +0x060
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_bones;    // +0x270
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_eyeBones; // +0x280
	hkBool m_useIndividualLimitAngles;                                   // +0x290
	float m_limitAngleThresholdDegrees;                                  // +0x294
};

namespace BSLookAtModifierUtils
{
	struct TargetAngles
	{
		float ForwardPlane;
		float VerticalPlane;
	};

	struct LimitAngles
	{
		float Total;
		float FwdNeg;
		float FwdPos;
		float VertNeg;
		float VertPos;
	};
}

namespace
{
// src: PC_PDB_2019 0x14200c1e0
void GetTargetInLimits(const BSLookAtModifier& arModifierC, const BSLookAtModifierUtils::TargetAngles& arTargetAnglesTotalC, const BSLookAtModifierUtils::LimitAngles& arLimitAnglesTotalC, hkBool& arbTargetInLimits, hkBool& arbTargetOutsideLimitsAndThreshold)
{
	if (arModifierC.m_useIndividualLimitAngles)
	{
		float fForward = arTargetAnglesTotalC.ForwardPlane;
		float fVertical = arTargetAnglesTotalC.VerticalPlane;

		arbTargetInLimits = fForward > 0.0f ? fForward <= arLimitAnglesTotalC.FwdPos : hkMath::fabs(fForward) <= arLimitAnglesTotalC.FwdNeg;
		arbTargetInLimits = arbTargetInLimits && (fVertical > 0.0f ? fVertical <= arLimitAnglesTotalC.VertPos : hkMath::fabs(fVertical) <= arLimitAnglesTotalC.VertNeg);

		float fThreshold = arModifierC.m_limitAngleThresholdDegrees * 0.017453292f;

		arbTargetOutsideLimitsAndThreshold = fForward > 0.0f ? fForward > fThreshold + arLimitAnglesTotalC.FwdPos : hkMath::fabs(fForward) > fThreshold + arLimitAnglesTotalC.FwdNeg;
		arbTargetOutsideLimitsAndThreshold = arbTargetOutsideLimitsAndThreshold || (fVertical > 0.0f ? fVertical > fThreshold + arLimitAnglesTotalC.VertPos : hkMath::fabs(fVertical) > fThreshold + arLimitAnglesTotalC.VertNeg);
	}
	else
	{
		arbTargetInLimits = arTargetAnglesTotalC.ForwardPlane <= arLimitAnglesTotalC.Total;
		arbTargetOutsideLimitsAndThreshold = arTargetAnglesTotalC.ForwardPlane > arModifierC.m_limitAngleThresholdDegrees * 0.017453292f + arLimitAnglesTotalC.Total;
	}
}
}
}   // namespace f4m_14200c1e0

// @f4 0x14200c340
namespace f4m_14200c340 {
class hkaPose;
struct BSLookAtModifierBoneData {
  char m_axes[0x34];
  float m_limitAngleDegrees;
  char m_gains[0x21];
  bool m_enabled;
  char m_transforms[0x1b6];
};
class BSLookAtModifier {
public:
  char m_modifierState[0x270];
  hkArray<BSLookAtModifierBoneData> m_bones;
  hkArray<BSLookAtModifierBoneData> m_eyeBones;
  bool m_useIndividualLimitAngles;
};
namespace BSLookAtModifierUtils {
struct TargetAngles {
  float ForwardPlane, VerticalPlane;
};
struct LimitAngles {
  float Total, FwdNeg, FwdPos, VertNeg, VertPos;
};
} // namespace BSLookAtModifierUtils
using namespace BSLookAtModifierUtils;
extern void FUN_14200b910(const BSLookAtModifier &, const hkaPose &, int,
                          const BSLookAtModifierBoneData &, float &, float &);
extern void FUN_14200bb90(const BSLookAtModifier &, const hkaPose &, int,
                          const BSLookAtModifierBoneData &, float &, float &);

// src: PC_PDB_2019 0x14200c340
void GetBoneTargetAngles(const BSLookAtModifier &arModifierC,
                         const hkaPose &arPoseC, int aiBoneCountC,
                         TargetAngles arTargetAnglesTotalC,
                         const LimitAngles &arLimitAnglesTotalC,
                         TargetAngles *arTargetAnglesA, int aiBoneStartIndex) {
  for (int i = aiBoneStartIndex; i < arModifierC.m_bones.getSize(); ++i) {
    const BSLookAtModifierBoneData &bone = arModifierC.m_bones[i];
    if (!bone.m_enabled)
      continue;
    if (arModifierC.m_useIndividualLimitAngles) {
      float forward = arTargetAnglesTotalC.ForwardPlane;
      float vertical = arTargetAnglesTotalC.VerticalPlane;
      float limit = forward > 0.0f ? arLimitAnglesTotalC.FwdPos
                                   : arLimitAnglesTotalC.FwdNeg;
      if (limit != 0.0f) {
        float fwdPlaneLimitPos, fwdPlaneLimitNeg;
        FUN_14200b910(arModifierC, arPoseC, aiBoneCountC, bone,
                      fwdPlaneLimitPos, fwdPlaneLimitNeg);
        float scale =
            (forward > 0.0f ? fwdPlaneLimitPos : fwdPlaneLimitNeg) / limit;
        arTargetAnglesA[i].ForwardPlane =
            hkMath::clamp(forward * scale, -fwdPlaneLimitNeg, fwdPlaneLimitPos);
      }
      limit = vertical > 0.0f ? arLimitAnglesTotalC.VertPos
                              : arLimitAnglesTotalC.VertNeg;
      if (limit != 0.0f) {
        float vertPlaneLimitPos, vertPlaneLimitNeg;
        FUN_14200bb90(arModifierC, arPoseC, aiBoneCountC, bone,
                      vertPlaneLimitPos, vertPlaneLimitNeg);
        float scale =
            (vertical > 0.0f ? vertPlaneLimitPos : vertPlaneLimitNeg) / limit;
        arTargetAnglesA[i].VerticalPlane = hkMath::clamp(
            vertical * scale, -vertPlaneLimitNeg, vertPlaneLimitPos);
      }
    } else if (arLimitAnglesTotalC.Total != 0.0f) {
      float limit = bone.m_limitAngleDegrees * 0.01745329252f;
      arTargetAnglesA[i].ForwardPlane =
          hkMath::clamp((limit / arLimitAnglesTotalC.Total) *
                            arTargetAnglesTotalC.ForwardPlane,
                        0.0f, limit);
    }
  }
}
}   // namespace f4m_14200c340

// @f4 0x14200c710
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14200c710 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450
struct BSLookAtModifierBoneData {
public:
  char m_axes[56];
  float m_limitLeft, m_limitRight, m_limitUp, m_limitDown;
  char otherLimits[16];
  hkBool m_rotateAboutAxes;
  void GetFwdAxisMS(const hkQsTransformf &, hkVector4f &) const;
  void GetUpAxisMS(const hkQsTransformf &, hkVector4f &) const;
  void GetSideAxisMS(const hkQsTransformf &, hkVector4f &) const;
};
extern float FUN_14200b560(class hkVector4f const &arBoneFwdMSC,
                           class hkVector4f const &arBoneUpMSC,
                           class hkVector4f const &arBoneSideMSC,
                           class hkVector4f const &arVecToTargetMSC);
extern void FUN_14200c6b0(float aTargetAngle, float &arActualAngle);
extern float FUN_14200b750(class hkVector4f const &arBoneUpMSC,
                           class hkVector4f const &arVecToTargetMSC);
namespace BSLookAtModifierUtils {
struct TargetAngles {
  float ForwardPlane, VerticalPlane;
};
} // namespace BSLookAtModifierUtils
namespace {
// src: PC_PDB_2019 0x14200c710
void GetBoneTargetRotation(
    const BSLookAtModifierBoneData &arBoneC, const hkQsTransformf &arBoneMSC,
    BSLookAtModifierUtils::TargetAngles &arBoneTargetAngles,
    const hkVector4f &arVecToTargetMSC, hkQuaternionf &arTargetRotMS) {
  hkVector4f boneFwdMS, boneUpMS, boneSideMS;
  arBoneC.GetFwdAxisMS(arBoneMSC, boneFwdMS);
  arBoneC.GetUpAxisMS(arBoneMSC, boneUpMS);
  arBoneC.GetSideAxisMS(arBoneMSC, boneSideMS);
  float angleFwdPlane =
      FUN_14200b560(boneFwdMS, boneUpMS, boneSideMS, arVecToTargetMSC);
  FUN_14200c6b0(arBoneTargetAngles.ForwardPlane, angleFwdPlane);
  arBoneTargetAngles.ForwardPlane = angleFwdPlane;
  hkVector4f upMSC = arBoneC.m_rotateAboutAxes
                         ? boneUpMS
                         : hkVector4f(0, 0, boneUpMS(2) < 0 ? -1.0f : 1.0f);
  arTargetRotMS.setAxisAngle(upMSC, angleFwdPlane);
  boneFwdMS.setRotatedDir(arTargetRotMS, boneFwdMS);
  boneFwdMS.normalize<3>();
  boneSideMS.setRotatedDir(arTargetRotMS, boneSideMS);
  boneSideMS.normalize<3>();
  if (!arBoneC.m_rotateAboutAxes) {
    boneUpMS.setRotatedDir(arTargetRotMS, boneUpMS);
    boneUpMS.normalize<3>();
  }
  {
    float angleVertPlane = FUN_14200b750(boneUpMS, arVecToTargetMSC);
    FUN_14200c6b0(arBoneTargetAngles.VerticalPlane, angleVertPlane);
    arBoneTargetAngles.VerticalPlane = angleVertPlane;
  }
  hkQuaternionf q;
  q.setAxisAngle(boneSideMS, arBoneTargetAngles.VerticalPlane);
  arTargetRotMS.setMul(q, arTargetRotMS);
}

} // namespace
}   // namespace f4m_14200c710
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14200c9f0
namespace f4m_14200c9f0 {
class hkDebugDisplay
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
};

struct BSLookAtModifierBoneData
{
    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkBool m_specifyAxesByColor;
    signed char m_forwardAxisColor;
    signed char m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;

    void GetFwdAxisMS(const hkQsTransformf& arBoneTransMSC, hkVector4f& arAxisMS) const;
    void GetUpAxisMS(const hkQsTransformf& arBoneTransMSC, hkVector4f& arAxisMS) const;
    void GetSideAxisMS(const hkQsTransformf& arBoneTransMSC, hkVector4f& arAxisMS) const;
};

extern hkDebugDisplay* DAT_145b07bc8;
extern int DAT_145b07bd0;

namespace
{
// src: PC_PDB_2019 0x14200c9f0
void DrawDebugBoneLimitsCone(BSLookAtModifierBoneData const& arBoneDataC, hkQsTransformf const& arCharacterWorldFromModelC, hkQsTransformf const& arBoneTransMSC)
{
    hkVector4f bonePosWS;
    bonePosWS._setRotatedDir(arCharacterWorldFromModelC.m_rotation, arBoneTransMSC.m_translation);
    bonePosWS.add(arCharacterWorldFromModelC.m_translation);

    hkVector4f boneFwdAxisMS;
    hkVector4f boneUpAxisMS;
    hkVector4f boneSideAxisMS;
    arBoneDataC.GetFwdAxisMS(arBoneTransMSC, boneFwdAxisMS);
    arBoneDataC.GetUpAxisMS(arBoneTransMSC, boneUpAxisMS);
    arBoneDataC.GetSideAxisMS(arBoneTransMSC, boneSideAxisMS);

    hkVector4f boneFwdAxisWS;
    hkVector4f boneUpAxisWS;
    hkVector4f boneSideAxisWS;
    boneFwdAxisWS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, boneFwdAxisMS);
    boneUpAxisWS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, boneUpAxisMS);
    boneSideAxisWS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, boneSideAxisMS);

    const bool flip = boneUpAxisMS(2) < 0.0f;
    hkQuaternionf q;

    hkVector4f limitAxisUpMS;
    q.setAxisAngle(boneUpAxisWS, (flip ? -arBoneDataC.m_limitAngleDegreesLeft : arBoneDataC.m_limitAngleDegreesLeft) * 0.017453292f);
    limitAxisUpMS.setRotatedDir(q, boneFwdAxisWS);
    limitAxisUpMS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxisUpMS);
    hkVector4f limitAxisEndPosUpWS;
    limitAxisEndPosUpWS.setAddMul(bonePosWS, limitAxisUpMS, hkSimdFloat32(50.0f));

    hkVector4f limitAxisDownMS;
    q.setAxisAngle(boneUpAxisWS, (flip ? arBoneDataC.m_limitAngleDegreesRight : -arBoneDataC.m_limitAngleDegreesRight) * 0.017453292f);
    limitAxisDownMS.setRotatedDir(q, boneFwdAxisWS);
    limitAxisDownMS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxisDownMS);
    hkVector4f limitAxisEndPosDownWS;
    limitAxisEndPosDownWS.setAddMul(bonePosWS, limitAxisDownMS, hkSimdFloat32(50.0f));

    hkVector4f limitAxisLeftMS;
    q.setAxisAngle(boneSideAxisWS, (flip ? -arBoneDataC.m_limitAngleDegreesUp : arBoneDataC.m_limitAngleDegreesUp) * 0.017453292f);
    limitAxisLeftMS.setRotatedDir(q, boneFwdAxisWS);
    limitAxisLeftMS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxisLeftMS);
    hkVector4f limitAxisEndPosLeftWS;
    limitAxisEndPosLeftWS.setAddMul(bonePosWS, limitAxisLeftMS, hkSimdFloat32(50.0f));

    hkVector4f limitAxisRightMS;
    q.setAxisAngle(boneSideAxisWS, (flip ? arBoneDataC.m_limitAngleDegreesDown : -arBoneDataC.m_limitAngleDegreesDown) * 0.017453292f);
    limitAxisRightMS.setRotatedDir(q, boneFwdAxisWS);
    limitAxisRightMS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxisRightMS);
    hkVector4f limitAxisEndPosRightWS;
    limitAxisEndPosRightWS.setAddMul(bonePosWS, limitAxisRightMS, hkSimdFloat32(50.0f));

    DAT_145b07bc8->displayLine(bonePosWS, limitAxisEndPosUpWS, 0xff7f7f7f, 0, DAT_145b07bd0);
    DAT_145b07bc8->displayLine(bonePosWS, limitAxisEndPosDownWS, 0xff7f7f7f, 0, DAT_145b07bd0);
    DAT_145b07bc8->displayLine(bonePosWS, limitAxisEndPosLeftWS, 0xff7f7f7f, 0, DAT_145b07bd0);
    DAT_145b07bc8->displayLine(bonePosWS, limitAxisEndPosRightWS, 0xff7f7f7f, 0, DAT_145b07bd0);
    DAT_145b07bc8->displayLine(limitAxisEndPosUpWS, limitAxisEndPosLeftWS, 0xff7f7f7f, 0, DAT_145b07bd0);
    DAT_145b07bc8->displayLine(limitAxisEndPosLeftWS, limitAxisEndPosDownWS, 0xff7f7f7f, 0, DAT_145b07bd0);
    DAT_145b07bc8->displayLine(limitAxisEndPosDownWS, limitAxisEndPosRightWS, 0xff7f7f7f, 0, DAT_145b07bd0);
    DAT_145b07bc8->displayLine(limitAxisEndPosRightWS, limitAxisEndPosUpWS, 0xff7f7f7f, 0, DAT_145b07bd0);
}
}
}   // namespace f4m_14200c9f0

// @f4 0x14200ce40
namespace f4m_14200ce40 {
// src: reasoned partial layout of the generator base.
class hkbGenerator
{
public:
    virtual ~hkbGenerator();
private:
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    uint64_t uiUnknown78;
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
};

// src: PC_PDB_2019, offset generator fields.
class BSOffsetAnimationGenerator : public hkbGenerator
{
public:
    hkbGenerator* m_pDefaultGenerator;
    uint64_t uiUnknown98;
    hkbGenerator* m_pOffsetClipGenerator;
    float m_fOffsetVariable;
    float m_fOffsetRangeStart;
    float m_fOffsetRangeEnd;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_BoneOffsetA;
    hkArray<short, hkContainerHeapAllocator> m_BoneIndexA;
    float m_fCurrentPercentage;
    unsigned int m_iCurrentFrame;
    hkBool m_bZeroOffset;
    hkBool m_bOffsetValid;
};

// src: PC_PDB_2019, generator output fields and track types.
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL,
        TRACK_EXTRACTED_MOTION,
        TRACK_POSE,
    };

    enum TrackFlags
    {
        TRACK_FLAG_INVALID = 0x10,   // src: reasoned from pose availability check
    };

    // src: reasoned track layout from the pose header and payload.
    struct TrackMasterHeader
    {
        hkInt32 m_numBytes;
        hkInt32 m_numTracks;
        hkInt64 m_reserved;
    };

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
        TrackMasterHeader m_masterHeader;
        TrackHeader m_worldFromModel;
        TrackHeader m_extractedMotion;
        TrackHeader m_pose;
    };

    bool hasPose() const
    {
        return m_tracks->m_masterHeader.m_numTracks > TRACK_POSE
            && (m_tracks->m_pose.m_flags & TRACK_FLAG_INVALID) == 0;
    }

    int getNumPoses() const
    {
        return m_tracks->m_pose.m_numData;
    }

    hkQsTransformf* accessPoseLocal() const
    {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_pose.m_dataOffset);
    }

    hkReal* accessBoneWeights() const
    {
        return reinterpret_cast<hkReal*>(accessPoseLocal() + m_tracks->m_pose.m_numData);
    }

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class BSOffsetAnimationGeneratorUtils
{
public:
    static void generateInternal(
        const BSOffsetAnimationGenerator& arOffsetGenerator,
        const hkArray<hkQsTransformf, hkContainerHeapAllocator>& arBoneOffsetArray,
        const hkArray<short, hkContainerHeapAllocator>& arBoneIndexArray,
        const hkbGeneratorOutput**,
        hkbGeneratorOutput& arOutput);
};

// src: PC_PDB_2019 0x14200ce40
void BSOffsetAnimationGeneratorUtils::generateInternal(
    const BSOffsetAnimationGenerator& arOffsetGenerator,
    const hkArray<hkQsTransformf, hkContainerHeapAllocator>& arBoneOffsetArray,
    const hkArray<short, hkContainerHeapAllocator>& arBoneIndexArray,
    const hkbGeneratorOutput**,
    hkbGeneratorOutput& arOutput)
{
    const int iNumPoses = arOutput.hasPose() ? arOutput.getNumPoses() : 0;
    if (!arOffsetGenerator.m_bZeroOffset && arOffsetGenerator.m_bOffsetValid && iNumPoses > 0)
    {
        hkQsTransformf* pPoseLocal = arOutput.accessPoseLocal();
        const hkReal* pBoneWeights = arOutput.accessBoneWeights();
        for (int i = 0; pPoseLocal && i < arBoneIndexArray.getSize(); ++i)
        {
            const int iBone = arBoneIndexArray[i];
            if (iBone >= 0 && iBone < iNumPoses && 0.0f != pBoneWeights[iBone])
            {
                const hkQsTransformf& pose = pPoseLocal[iBone];
                const hkQsTransformf& offset = arBoneOffsetArray[i];
                hkQsTransformf composedPose;
                hkVector4f offsetTranslation;
                offsetTranslation._setRotatedDir(pose.m_rotation, offset.m_translation);
                composedPose.m_translation.setAdd(pose.m_translation, offsetTranslation);

                // Q14: Keep the quaternion product terms explicit.
                const hkVector4f poseImaginary = pose.m_rotation.getImag();
                const hkVector4f offsetImaginary = offset.m_rotation.getImag();
                const hkSimdFloat32 poseReal = pose.m_rotation.getRealPart();
                const hkSimdFloat32 offsetReal = offset.m_rotation.getRealPart();
                hkVector4f imaginary;
                imaginary.setCross(poseImaginary, offsetImaginary);
                imaginary.addMul(poseReal, offsetImaginary);
                imaginary.addMul(offsetReal, poseImaginary);
                const hkSimdFloat32 real = (offsetReal * poseReal) - poseImaginary.dot<3>(offsetImaginary);
                composedPose.m_rotation.m_vec.setXYZ_W(imaginary, real);
                composedPose.m_scale.setMul(pose.m_scale, offset.m_scale);
                pPoseLocal[iBone].m_translation = composedPose.m_translation;
                pPoseLocal[iBone].m_rotation = composedPose.m_rotation;
                pPoseLocal[iBone].m_scale = composedPose.m_scale;
            }
        }
    }
}
}   // namespace f4m_14200ce40
