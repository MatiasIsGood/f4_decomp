// src/f4staging/f4blk_142000000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14200a250
namespace f4m_14200a250 {
class hkVector4f
{
public:
	float getComponent2() const { return m_quad.m128_f32[2]; }

	__m128 m_quad;
};

class hkQuaternionf
{
public:
	hkVector4f m_vec;
};

class hkQsTransformf
{
public:
	hkVector4f m_translation;
	hkQuaternionf m_rotation;
	hkVector4f m_scale;
};

struct BSLookAtModifierBoneData
{
	void GetFwdAxisMS(const hkQsTransformf& arBoneMS, hkVector4f& arAxisMS) const;
	void GetUpAxisMS(const hkQsTransformf& arBoneMS, hkVector4f& arAxisMS) const;
	void GetSideAxisMS(const hkQsTransformf& arBoneMS, hkVector4f& arAxisMS) const;
};

class BSLookAtModifierUtils
{
public:
	static float FUN_14200b560(const hkVector4f& arFwd, const hkVector4f& arUp, const hkVector4f& arSide, const hkVector4f& arAxis);
	static void GetBoneAngleOffsetFwd(const BSLookAtModifierBoneData& arBoneC, const hkQsTransformf& arBoneMSC,
	                                  const BSLookAtModifierBoneData& arParentBoneC, const hkQsTransformf& arParentBoneMSC,
	                                  float& arAngleOffsetFwd);
};

// src: PC_PDB_2019 0x14200a250
void BSLookAtModifierUtils::GetBoneAngleOffsetFwd(const BSLookAtModifierBoneData& arBoneC, const hkQsTransformf& arBoneMSC,
                                                  const BSLookAtModifierBoneData& arParentBoneC, const hkQsTransformf& arParentBoneMSC,
                                                  float& arAngleOffsetFwd)
{
	hkVector4f upAxisMS;
	hkVector4f fwdAxisMS;
	hkVector4f parentUpAxisMS;
	hkVector4f parentSideAxisMS;
	hkVector4f parentFwdAxisMS;
	arParentBoneC.GetFwdAxisMS(arParentBoneMSC, parentFwdAxisMS);
	arParentBoneC.GetUpAxisMS(arParentBoneMSC, parentUpAxisMS);
	arParentBoneC.GetSideAxisMS(arParentBoneMSC, parentSideAxisMS);
	arBoneC.GetFwdAxisMS(arBoneMSC, fwdAxisMS);
	arBoneC.GetUpAxisMS(arBoneMSC, upAxisMS);
	arAngleOffsetFwd = FUN_14200b560(parentFwdAxisMS, parentUpAxisMS, parentSideAxisMS, fwdAxisMS);
	if (upAxisMS.getComponent2() < 0.0f)
		arAngleOffsetFwd = -arAngleOffsetFwd;
}
}   // namespace f4m_14200a250

// @f4 0x14200a320
namespace f4m_14200a320 {
struct Node_14200a320;

struct WorkData_14200a320 {
    uint64_t unk00;      
    float value;         
    uint32_t unk0c;      
};

void FUN_141f77d80(Node_14200a320* obj, Node_14200a320* other, WorkData_14200a320* out);
void FUN_141f77e00(Node_14200a320* obj, Node_14200a320* other, WorkData_14200a320* out);
float FUN_14200b750(WorkData_14200a320* a, WorkData_14200a320* b);

void FUN_14200a320(Node_14200a320* obj1, Node_14200a320* obj2, Node_14200a320* obj3, Node_14200a320* obj4, float* out)
{
    WorkData_14200a320 a;
    WorkData_14200a320 b;
    WorkData_14200a320 c;
    WorkData_14200a320 d;

    FUN_141f77d80(obj3, obj4, &d);
    FUN_141f77e00(obj3, obj4, &b);
    FUN_141f77d80(obj1, obj2, &a);
    FUN_141f77e00(obj1, obj2, &c);

    float result = FUN_14200b750(&b, &a);
    *out = result;
    if (c.value < 0.0f)
        *out = -result;
}
}   // namespace f4m_14200a320

// @f4 0x14200a3e0
namespace f4m_14200a3e0 {
extern const unsigned int DAT_142def960;
extern const unsigned int DAT_142defa18;

struct BSLookAtModifierBoneData
{
	void GetFwdAxisMS(const hkQsTransformf& boneMS, hkVector4f& fwdMS) const;
	void GetUpAxisMS(const hkQsTransformf& boneMS, hkVector4f& upMS) const;
	void GetSideAxisMS(const hkQsTransformf& boneMS, hkVector4f& sideMS) const;

	short m_index;                     // 0x00
	hkVector4f m_fwdAxisLS;            // 0x10
	hkVector4f m_upAxisLS;             // 0x20
	hkBool m_specifyAxesByColor;       // 0x30
	signed char m_forwardAxisColor;    // 0x31
	signed char m_upAxisColor;         // 0x32
	float m_limitAngleDegrees;         // 0x34
	float m_limitAngleDegreesLeft;     // 0x38
	float m_limitAngleDegreesRight;    // 0x3c
	float m_limitAngleDegreesUp;       // 0x40
	float m_limitAngleDegreesDown;     // 0x44
	float m_onGain;                    // 0x48
	float m_offGain;                   // 0x4c
	float m_onLeadIn;                  // 0x50
	float m_offLeadIn;                 // 0x54
	hkBool m_rotateAboutAxes;          // 0x58
	hkBool m_enabled;                  // 0x59
	hkBool m_drawDebugInfo;            // 0x5a
	hkVector4f m_axisFwdLS;            // 0x60
	hkVector4f m_axisUpLS;             // 0x70
	hkVector4f m_axisSideLS;           // 0x80
	hkVector4f m_currentFwdAxisLS;     // 0x90
	hkQuaternionf m_currentRotMS;      // 0xa0
	float m_currentGain;               // 0xb0
	hkQsTransformf m_defaultRefTransformMS;  // 0xc0
	hkQsTransformf m_defaultRefTransformLS;  // 0xf0
	float m_defaultOffsetFwd;          // 0x120
	float m_defaultOffsetVert;         // 0x124
	hkQsTransformf m_customRefTransformMS;   // 0x130
	hkQsTransformf m_customRefTransformLS;   // 0x160
	float m_customOffsetFwd;           // 0x190
	float m_customOffsetVert;          // 0x194
	hkQsTransformf m_currentRefTransformMS;  // 0x1a0
	hkQsTransformf m_currentRefTransformLS;  // 0x1d0
	float m_currentOffsetFwd;          // 0x200
	float m_currentOffsetVert;         // 0x204
};

// stand-in for the behaviour modifier base: its fields are not read here
class hkbModifier
{
public:
	void* m_vtable;                    // 0x00
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	uint64_t unk50;
};

// stand-in for the event property: an event id and its payload
struct hkbEventProperty
{
	int m_id;                          // 0x00
	void* m_payload;                   // 0x08
};

class BSLookAtModifier : public hkbModifier
{
public:
	hkBool m_additive;                       // 0x58
	hkBool m_clampAdditive;                  // 0x59
	signed char m_target;                    // 0x5a
	hkBool m_HeadTrackingOn1;                // 0x5b
	hkBool m_HeadTrackingOn2;                // 0x5c
	signed char m_characterType;             // 0x5d
	BSLookAtModifierBoneData m_rootBone;     // 0x60
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_bones;     // 0x270
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_eyeBones;  // 0x280
	hkBool m_useIndividualLimitAngles;       // 0x290
	float m_limitAngleThresholdDegrees;      // 0x294
	hkBool m_continueLookOutsideOfLimit;     // 0x298
	float m_onGain;                          // 0x29c
	float m_offGain;                         // 0x2a0
	float m_onLeadIn;                        // 0x2a4
	float m_offLeadIn;                       // 0x2a8
	hkBool m_useBoneGains;                   // 0x2ac
	float m_refPoseBlendGain;                // 0x2b0
	int m_restoreDefaultRefPosEventId;       // 0x2b4
	hkVector4f m_targetLocation;             // 0x2c0
	hkBool m_targetOutsideLimits;            // 0x2d0
	hkbEventProperty m_targetOutOfLimitEvent;  // 0x2d8
	int m_snapToTargetEventId;               // 0x2e8
	hkBool m_lookActive;                     // 0x2ec
	hkBool m_modificationActive;             // 0x2ed
	float m_lookAtCameraX;                   // 0x2f0
	float m_lookAtCameraY;                   // 0x2f4
	float m_lookAtCameraZ;                   // 0x2f8
	hkBool m_drawDebugInfo;                  // 0x2fc
	hkBool m_prevLookAtTarget;               // 0x2fd
	hkBool m_targetOutsideLimitsPrev;        // 0x2fe
	hkBool m_buseCustomRefPose;              // 0x2ff
	float m_refPoseGain;                     // 0x300
	hkBool m_snapToTarget;                   // 0x304
	float m_timeStep;                        // 0x308
	hkBool m_curLookAtTarget;                // 0x30c
	hkVector4f m_curTargetLocation;          // 0x310
	hkBool m_ballBonesValid;                 // 0x320
};

class hkaPose
{
public:
	enum PropagateOrNot
	{
		DONT_PROPAGATE = 0,
		PROPAGATE = 1
	};

	hkQsTransformf& accessBoneModelSpace(int boneIndex, PropagateOrNot propagateOrNot);
};

namespace BSCustomUtils
{
	float CalcTimeDeltaAdjustedGain(float gain, float timeStep);
	void DrawDebugTripod(const hkQsTransformf& transform, float size);
	void DrawDebugVector(const hkVector4f& vector, const hkVector4f& origin, float length, int color);
	void Slerp(const hkQuaternionf& from, const hkQuaternionf& to, float t, hkQuaternionf& result);
}

class BSLookAtModifierUtils
{
public:
	struct TargetAngles
	{
		float ForwardPlane;
		float VerticalPlane;
	};

protected:
	static void ApplyLookToBone(BSLookAtModifier& arLookAtModifier, const hkQsTransformf& arCharacterWorldFromModelC, BSLookAtModifierBoneData& arBone, hkQsTransformf& arBoneMS, hkaPose& arPose, hkBool wantLookAt, const hkVector4f& targetLocationMS, TargetAngles& arBoneTargetAngles, hkBool& arBoneAtTargetAngle);
	static void DrawDebugBoneAxis(const hkQsTransformf& characterWorldFromModel, const hkQsTransformf& boneMS, const hkVector4f& axis, int color);
	static void DrawDebugBoneLimitCone(const hkQsTransformf& characterWorldFromModel, const hkQsTransformf& boneMS, const hkVector4f& boneFwdMS, const hkVector4f& cross, float angle);
};

namespace
{
	void DrawDebugBoneLimitsCone(const BSLookAtModifierBoneData& bone, const hkQsTransformf& characterWorldFromModel, const hkQsTransformf& boneMS);
	// @f4-second-body 0x14200c6b0
	void ValidateBoneTargetRotationAngle(float limitAngle, float& angle)
	{
		angle = hkMath::clamp(angle, hkMath::min2(limitAngle, 0.0f), hkMath::max2(limitAngle, 0.0f));
	}

	// @f4-second-body 0x14200b560
	float GetFwdPlaneAngleToTarget(const hkVector4f& fwdMS, const hkVector4f& upMS, const hkVector4f& sideMS, const hkVector4f& vecToTargetMS)
	{
		hkVector4f inPlane;
		inPlane.setSubMul(vecToTargetMS, upMS, vecToTargetMS.dot3(upMS));
		inPlane.normalize3();
		float angle = hkMath::acos(fwdMS.dot3(inPlane).getReal());
		if (sideMS.dot3(inPlane).getReal() > 0.0f)
			angle = -angle;
		return angle;
	}

	// @f4-second-body 0x14200b750
	float GetVerticalPlaneAngleToTarget(const hkVector4f& upMS, const hkVector4f& vecToTargetMS)
	{
		return 1.57079637f - hkMath::acos(upMS.dot3(vecToTargetMS).getReal());
	}

	// @f4-second-body 0x14200c710
	void GetBoneTargetRotation(const BSLookAtModifierBoneData& bone, const hkQsTransformf& boneMS, BSLookAtModifierUtils::TargetAngles& boneTargetAngles, const hkVector4f& vecToTargetMS, hkQuaternionf& targetRotMS)
	{
		hkVector4f fwdMS;
		hkVector4f upMS;
		hkVector4f sideMS;
		bone.GetFwdAxisMS(boneMS, fwdMS);
		bone.GetUpAxisMS(boneMS, upMS);
		bone.GetSideAxisMS(boneMS, sideMS);
		float fwdAngle = GetFwdPlaneAngleToTarget(fwdMS, upMS, sideMS, vecToTargetMS);
		ValidateBoneTargetRotationAngle(boneTargetAngles.ForwardPlane, fwdAngle);
		boneTargetAngles.ForwardPlane = fwdAngle;
		hkVector4f axis = bone.m_rotateAboutAxes ? upMS : hkVector4f(0.0f, 0.0f, upMS(2) < 0.0f ? -1.0f : 1.0f);
		targetRotMS.setAxisAngle(axis, fwdAngle);
		fwdMS.setRotatedDir(targetRotMS, fwdMS);
		fwdMS.normalize3();
		sideMS.setRotatedDir(targetRotMS, sideMS);
		sideMS.normalize3();
		if (!bone.m_rotateAboutAxes)
		{
			upMS.setRotatedDir(targetRotMS, upMS);
			upMS.normalize3();
		}
		float verticalAngle = GetVerticalPlaneAngleToTarget(upMS, vecToTargetMS);
		ValidateBoneTargetRotationAngle(boneTargetAngles.VerticalPlane, verticalAngle);
		boneTargetAngles.VerticalPlane = verticalAngle;
		hkQuaternionf verticalRot;
		verticalRot.setAxisAngle(sideMS, verticalAngle);
		targetRotMS.setMul(verticalRot, targetRotMS);
	}
}

// Q14: cross operands passed by value; chosen for the bytes (the two register copies come out in the original order only through by-value operands)
static inline void CrossOf(hkVector4f a, hkVector4f b, hkVector4f& out)
{
	out.setCross(a, b);
}

// src: PC_PDB_2019 0x14200a3e0
void BSLookAtModifierUtils::ApplyLookToBone(BSLookAtModifier& arLookAtModifier, const hkQsTransformf& arCharacterWorldFromModelC, BSLookAtModifierBoneData& arBone, hkQsTransformf& arBoneMS, hkaPose& arPose, hkBool wantLookAt, const hkVector4f& targetLocationMS, TargetAngles& arBoneTargetAngles, hkBool& arBoneAtTargetAngle)
{
	arBoneAtTargetAngle = false;
	if (arBone.m_index == -1)
		return;
	if (arBone.m_drawDebugInfo)
	{
		if (arLookAtModifier.m_useIndividualLimitAngles)
			BSCustomUtils::DrawDebugTripod(arBoneMS, 15.0f);
		else
			DrawDebugBoneAxis(arCharacterWorldFromModelC, arBoneMS, arBone.m_axisFwdLS, 0xff000000);
	}

	hkVector4f boneFwdMS;
	arBone.GetFwdAxisMS(arBoneMS, boneFwdMS);
	hkQuaternionf rotationToApply;
	hkQuaternionf targetRotMS;
	hkVector4f boneTargetFwdMS;
	boneTargetFwdMS = boneFwdMS;
	targetRotMS = hkQuaternionf::getIdentity();

	if (arBone.m_enabled)
	{
		if (wantLookAt)
		{
			hkVector4f vecToTargetMS;
			vecToTargetMS.setSub(targetLocationMS, arBoneMS.m_translation);
			vecToTargetMS.normalize3();
			if (arLookAtModifier.m_useIndividualLimitAngles)
			{
				if (arBone.m_drawDebugInfo)
					DrawDebugBoneLimitsCone(arBone, arCharacterWorldFromModelC, arBoneMS);
				GetBoneTargetRotation(arBone, arBoneMS, arBoneTargetAngles, vecToTargetMS, targetRotMS);
			}
			else
			{
				hkVector4f cross;
				CrossOf(boneFwdMS, vecToTargetMS, cross);
				cross.normalize3();
				if (arBone.m_drawDebugInfo)
					DrawDebugBoneLimitCone(arCharacterWorldFromModelC, arBoneMS, boneFwdMS, cross, arBone.m_limitAngleDegrees * 0.017453292f);
				if (hkMath::fabs(cross.length3().getReal() - 1.0f) < 0.01f)
				{
					hkQuaternionf q;
					float angle = hkMath::acos(boneFwdMS.dot3(vecToTargetMS).getReal());
					angle = hkMath::clamp(angle, 0.0f, arBoneTargetAngles.ForwardPlane);
					q.setAxisAngle(cross, angle);
					hkVector4f targetFwdMS; // Q14: rotated into its own local, then copied, so the target direction stays in a register
					targetFwdMS.setRotatedDir(q, boneFwdMS);
					targetFwdMS.normalize3();
					boneTargetFwdMS = targetFwdMS;
				}
			}
		}
	}

	float adjustedGain;
	if (wantLookAt)
	{
		if (arLookAtModifier.m_useBoneGains)
			adjustedGain = arBone.m_onGain;
		else
			adjustedGain = arLookAtModifier.m_onGain;
	}
	else
	{
		if (arLookAtModifier.m_useBoneGains)
			adjustedGain = arBone.m_offGain;
		else
			adjustedGain = arLookAtModifier.m_offGain;
	}
	adjustedGain = BSCustomUtils::CalcTimeDeltaAdjustedGain(adjustedGain, arLookAtModifier.m_timeStep);
	float adjustedLeadIn;
	if (wantLookAt)
	{
		if (arLookAtModifier.m_useBoneGains)
			adjustedLeadIn = arBone.m_onLeadIn;
		else
			adjustedLeadIn = arLookAtModifier.m_onLeadIn;
	}
	else
	{
		if (arLookAtModifier.m_useBoneGains)
			adjustedLeadIn = arBone.m_offLeadIn;
		else
			adjustedLeadIn = arLookAtModifier.m_offLeadIn;
	}
	adjustedLeadIn = BSCustomUtils::CalcTimeDeltaAdjustedGain(adjustedLeadIn, arLookAtModifier.m_timeStep);
	adjustedGain = arBone.m_currentGain + (adjustedGain - arBone.m_currentGain) * adjustedLeadIn;
	arBone.m_currentGain = adjustedGain;
	if (arLookAtModifier.m_snapToTarget)
		adjustedGain = 1.0f;

	hkBool haveRotationToApply = false; // Q14: whether a rotation was computed to apply (no such local in the debug info)
	if (arLookAtModifier.m_useIndividualLimitAngles)
	{
		BSCustomUtils::Slerp(arBone.m_currentRotMS, targetRotMS, adjustedGain, arBone.m_currentRotMS);
		hkVector4f currentFwdMS;
		currentFwdMS.setRotatedDir(arBone.m_currentRotMS, boneFwdMS);
		hkVector4f targetFwdMS;
		targetFwdMS.setRotatedDir(targetRotMS, boneFwdMS);
		float angle = hkMath::acos(currentFwdMS.dot3(targetFwdMS).getReal());
		arBoneAtTargetAngle = angle < 0.004363323f;
		if (arBone.m_drawDebugInfo)
			BSCustomUtils::DrawDebugVector(currentFwdMS, arBoneMS.m_translation, 10.0f, arBoneAtTargetAngle ? DAT_142def960 : DAT_142defa18);
		haveRotationToApply = true; // Q14: flag set before the rotation is stored
		rotationToApply = arBone.m_currentRotMS;
	}
	else
	{
		hkVector4f currentFwdMS;
		currentFwdMS.setRotatedDir(arBoneMS.m_rotation, arBone.m_currentFwdAxisLS);
		currentFwdMS.normalize3();
		currentFwdMS.setInterpolate(currentFwdMS, boneTargetFwdMS, adjustedGain);
		currentFwdMS.normalize3();
		hkQuaternionf boneMSInv;
		boneMSInv.setInverse(arBoneMS.m_rotation);
		arBone.m_currentFwdAxisLS.setRotatedDir(boneMSInv, currentFwdMS);
		arBone.m_currentFwdAxisLS.normalize3();
		float angle = hkMath::acos(currentFwdMS.dot3(boneFwdMS).getReal());
		arBoneAtTargetAngle = angle < 0.004363323f;
		if (arBone.m_drawDebugInfo)
			DrawDebugBoneAxis(arCharacterWorldFromModelC, arBoneMS, arBone.m_currentFwdAxisLS, arBoneAtTargetAngle ? 0xff49b84b : 0xffb84949);
		if (!arBoneAtTargetAngle)
		{
			hkVector4f cross;
			cross.setCross(boneFwdMS, currentFwdMS);
			cross.normalize3();
			if (hkMath::fabs(cross.length3().getReal() - 1.0f) < 0.01f)
			{
				haveRotationToApply = true; // Q14: flag set before the rotation is built
				rotationToApply.setAxisAngle(cross, angle);
			}
		}
	}

	if (arBoneAtTargetAngle)
		arBone.m_currentGain = 0.0f;
	if (haveRotationToApply)
	{
		if (arLookAtModifier.m_additive)
			arBoneMS.m_rotation.setMul(rotationToApply, arBoneMS.m_rotation);
		hkQsTransformf& boneTransformMS = arPose.accessBoneModelSpace(arBone.m_index, hkaPose::PROPAGATE);
		boneTransformMS.m_rotation.setMul(rotationToApply, boneTransformMS.m_rotation);
	}
}
}   // namespace f4m_14200a3e0
