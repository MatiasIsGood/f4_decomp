// src/f4staging/f4blk_142000000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14200b020
namespace f4m_14200b020 {
extern void* DAT_145b07bc8;
extern int DAT_145b07bd0;
extern const float DAT_142c52e94;

void FUN_1418e8660(void* manager, void* arg, float radius, int color, int flags, int extra);

void FUN_14200b020(void* arg)
{
    FUN_1418e8660(DAT_145b07bc8, arg, DAT_142c52e94, 0xff4982b8, 0, DAT_145b07bd0);
}
}   // namespace f4m_14200b020

// @f4 0x14200b060
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14200b060 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
    void displayArrow(const hkVector4f& from, const hkVector4f& dir, unsigned int color, int id, int tag);
};
extern hkDebugDisplay* DAT_145b07bc8;   // hkSingleton<hkDebugDisplay>::s_instance
extern int DAT_145b07bd0;               // debug display tag

class BSLookAtModifierUtils {
protected:
    static void DrawDebugBoneAxis(const hkQsTransformf &arCharacterWorldFromModelC, const hkQsTransformf &arBoneTransMSC, const hkVector4f &arBoneAxisLSC, int aiColor);
};

// src: PC_PDB_2019 0x14200b060
void BSLookAtModifierUtils::DrawDebugBoneAxis(const hkQsTransformf &arCharacterWorldFromModelC, const hkQsTransformf &arBoneTransMSC, const hkVector4f &arBoneAxisLSC, int aiColor) {
    hkVector4f bonePos;
    bonePos._setRotatedDir(arCharacterWorldFromModelC.m_rotation, arBoneTransMSC.m_translation);
    bonePos.add(arCharacterWorldFromModelC.m_translation);
    hkVector4f axis;
    axis.setRotatedDir(arBoneTransMSC.m_rotation, arBoneAxisLSC);
    axis.setRotatedDir(arCharacterWorldFromModelC.m_rotation, axis);
    hkVector4f end;
    end.setAddMul(bonePos, axis, hkSimdFloat32(100.0f));
    DAT_145b07bc8->displayLine(bonePos, end, aiColor, 0, DAT_145b07bd0);
    axis.mul(hkSimdFloat32(10.0f));
    DAT_145b07bc8->displayArrow(end, axis, aiColor, 0, DAT_145b07bd0);
}
}   // namespace f4m_14200b060
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14200b1a0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14200b1a0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkDebugDisplay {
public:
    void displayLine(const hkVector4f&, const hkVector4f&, unsigned, int, int);
};
extern hkDebugDisplay* DAT_145b07bc8;
extern int DAT_145b07bd0;
class BSLookAtModifierUtils {
protected:
    static void DrawDebugBoneLimitCone(const hkQsTransformf&, const hkQsTransformf&,
                                       const hkVector4f&, const hkVector4f&, float);
};

// src: PC_PDB_2019 0x14200b1a0
void BSLookAtModifierUtils::DrawDebugBoneLimitCone(const hkQsTransformf& arCharacterWorldFromModelC,
    const hkQsTransformf& arBoneTransMSC, const hkVector4f& arBoneAxisMSC,
    const hkVector4f& arLimitVectorC, float aLimitAngle)
{
    hkVector4f bonePosWS, boneAxisWS;
    bonePosWS._setRotatedDir(arCharacterWorldFromModelC.m_rotation, arBoneTransMSC.m_translation);
    bonePosWS.add(arCharacterWorldFromModelC.m_translation);
    boneAxisWS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, arBoneAxisMSC);
    hkQuaternionf q;
    hkVector4f limitAxis1MS, limitAxisEndPos1WS;
    q.setAxisAngle(arLimitVectorC, aLimitAngle);
    limitAxis1MS.setRotatedDir(q, boneAxisWS);
    limitAxis1MS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxis1MS);
    hkSimdFloat32 length; length.m_real = _mm_set1_ps(50.0f);
    limitAxisEndPos1WS.setAddMul(bonePosWS, limitAxis1MS, length);
    hkVector4f limitAxis2MS, limitAxisEndPos2WS;
    q.setAxisAngle(arLimitVectorC, -aLimitAngle);
    limitAxis2MS.setRotatedDir(q, boneAxisWS);
    limitAxis2MS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxis2MS);
    limitAxisEndPos2WS.setAddMul(bonePosWS, limitAxis2MS, length);
    hkVector4f cross;
    cross = arLimitVectorC;
    cross.setCross(boneAxisWS, cross);
    cross.normalize<3>();
    hkVector4f limitAxis3MS, limitAxisEndPos3WS;
    q.setAxisAngle(cross, aLimitAngle);
    limitAxis3MS.setRotatedDir(q, boneAxisWS);
    limitAxis3MS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxis3MS);
    limitAxisEndPos3WS.setAddMul(bonePosWS, limitAxis3MS, length);
    hkVector4f limitAxis4MS, limitAxisEndPos4WS;
    q.setAxisAngle(cross, -aLimitAngle);
    limitAxis4MS.setRotatedDir(q, boneAxisWS);
    limitAxis4MS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxis4MS);
    limitAxisEndPos4WS.setAddMul(bonePosWS, limitAxis4MS, length);
    DAT_145b07bc8->displayLine(bonePosWS, limitAxisEndPos1WS, 0xff7f7f7f, 0, DAT_145b07bd0);
    DAT_145b07bc8->displayLine(bonePosWS, limitAxisEndPos2WS, 0xff7f7f7f, 0, DAT_145b07bd0);
    DAT_145b07bc8->displayLine(bonePosWS, limitAxisEndPos3WS, 0xff7f7f7f, 0, DAT_145b07bd0);
    DAT_145b07bc8->displayLine(bonePosWS, limitAxisEndPos4WS, 0xff7f7f7f, 0, DAT_145b07bd0);
    DAT_145b07bc8->displayLine(limitAxisEndPos1WS, limitAxisEndPos3WS, 0xff7f7f7f, 0, DAT_145b07bd0);
    DAT_145b07bc8->displayLine(limitAxisEndPos3WS, limitAxisEndPos2WS, 0xff7f7f7f, 0, DAT_145b07bd0);
    DAT_145b07bc8->displayLine(limitAxisEndPos2WS, limitAxisEndPos4WS, 0xff7f7f7f, 0, DAT_145b07bd0);
    DAT_145b07bc8->displayLine(limitAxisEndPos4WS, limitAxisEndPos1WS, 0xff7f7f7f, 0, DAT_145b07bd0);
}
}   // namespace f4m_14200b1a0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14200b750
namespace f4m_14200b750 {
extern const __m128 DAT_142db9e00; // sign mask, 0x80000000 in every lane
extern const __m128 DAT_142db9e30; // half pi in every lane
extern const __m128 DAT_142db9e80; // 1.0f in every lane
extern const __m128 DAT_142db9eb0; // 0.5f in every lane
extern const __m128 DAT_142eac5c0; // linear-range limit, 1e-4f
extern const __m128 DAT_142eac5d0; // arc-sine polynomial coefficient 4
extern const __m128 DAT_142eac5e0; // arc-sine polynomial coefficient 3
extern const __m128 DAT_142eac5f0; // arc-sine polynomial coefficient 2
extern const __m128 DAT_142eac600; // arc-sine polynomial coefficient 1
extern const __m128 DAT_142eac610; // arc-sine polynomial coefficient 0
extern const float DAT_142c5b750;  // half pi, scalar

namespace {

// Arc sine of a packed vector, Havok's half-angle form: below 1e-4 the
// argument passes through, below 0.5 a polynomial in x^2 refines x, and
// above 0.5 asin(x) is pi/2 - 2*asin(sqrt((1-x)/2)). The sign of the
// argument is kept aside and restored at the end.
__forceinline __m128 QuadAsin(const __m128& xx)
{
	__m128 a = _mm_andnot_ps(DAT_142db9e00, xx);
	a = _mm_min_ps(DAT_142db9e80, a);
	__m128 sign = _mm_and_ps(DAT_142db9e00, xx);

	__m128 lessLimit = _mm_cmplt_ps(a, DAT_142eac5c0);

	__m128 zGT = _mm_mul_ps(DAT_142db9eb0, _mm_sub_ps(DAT_142db9e80, a));
	__m128 xGT = _mm_sqrt_ps(zGT);

	__m128 xLE = a;
	__m128 zLE = _mm_mul_ps(xLE, xLE);

	__m128 rangeMask = _mm_cmpgt_ps(a, DAT_142db9eb0);

	__m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
	__m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

	__m128 zz = _mm_mul_ps(DAT_142eac5d0, z);
	zz = _mm_add_ps(DAT_142eac5e0, zz);
	zz = _mm_mul_ps(zz, z);
	zz = _mm_add_ps(DAT_142eac5f0, zz);
	zz = _mm_mul_ps(zz, z);
	zz = _mm_add_ps(DAT_142eac600, zz);
	zz = _mm_mul_ps(zz, z);
	zz = _mm_add_ps(DAT_142eac610, zz);
	zz = _mm_mul_ps(zz, z);
	zz = _mm_mul_ps(zz, x);
	zz = _mm_add_ps(zz, x);

	__m128 zzGT = _mm_add_ps(zz, zz);
	zzGT = _mm_sub_ps(DAT_142db9e30, zzGT);

	zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));

	zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));

	zz = _mm_xor_ps(zz, sign);

	return zz;
}

// Arc cosine of a scalar: pi/2 - asin(r).
__forceinline float AcosScalar(float r)
{
	__m128 rr = _mm_load_ss(&r);
	__m128 s = QuadAsin(rr);
	__m128 acosx = _mm_sub_ps(DAT_142db9e30, s);
	return _mm_cvtss_f32(acosx);
}

// Signed vertical angle (radians) between the bone up vector and the vector
// to the target: half pi minus the arc cosine of their dot product.
// src: PC_PDB_2019 0x14200b750
float GetVerticalPlaneAngleToTarget(const hkVector4f& arBoneUpMSC, const hkVector4f& arVecToTargetMSC)
{
	hkSimdFloat32 fDot = arBoneUpMSC.dot3(arVecToTargetMSC);
	return DAT_142c5b750 - AcosScalar(fDot);
}

} // namespace
}   // namespace f4m_14200b750

// @f4 0x14200b890
namespace f4m_14200b890 {
int64_t FUN_14200b890(int64_t argument1,short *argument2)
{
  int value1;
  int value2;
  int64_t value3;

  value1 = -1;
  value2 = 0;
  if (0 < *(int *)(argument1 + 0x278)) {
    value3 = 0;
    do {
      if (value1 != -1) break;
      if (*(short *)(value3 + *(int64_t *)(argument1 + 0x270)) == *argument2) {
        value1 = value2;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x210;
    } while (value2 < *(int *)(argument1 + 0x278));
    if (value1 == 0) {
      return argument1 + 0x60;
    }
  }
  return (int64_t)(value1 + -1) * 0x210 + *(int64_t *)(argument1 + 0x270);
}
}   // namespace f4m_14200b890

// @f4 0x14200be10
namespace f4m_14200be10 {
// src: PC_PDB_2019 0x14200be10

class hkaPose;

struct __declspec(align(16)) hkVector4f
{
	float m_quad[4];
};

struct BSLookAtModifierBoneData
{
	short m_index;                       // 00
	hkVector4f m_fwdAxisLS;               // 10
	hkVector4f m_upAxisLS;                // 20
	bool m_specifyAxesByColor;           // 30
	signed char m_forwardAxisColor;      // 31
	signed char m_upAxisColor;           // 32
	float m_limitAngleDegrees;           // 34
	float m_limitAngleDegreesLeft;       // 38
	float m_limitAngleDegreesRight;      // 3C
	float m_limitAngleDegreesUp;         // 40
	float m_limitAngleDegreesDown;       // 44
};

class BSLookAtModifier
{
public:
	unsigned char pad000[0x290];
	bool m_useIndividualLimitAngles;     // 290
};

struct LimitAngles
{
	float Total;
	float FwdNeg;
	float FwdPos;
	float VertNeg;
	float VertPos;
};

void FUN_14200b910(const BSLookAtModifier& arModifier, const hkaPose& arPose, int aiBoneCount, const BSLookAtModifierBoneData& arBone, float& arPositive, float& arNegative);
void FUN_14200bb90(const BSLookAtModifier& arModifier, const hkaPose& arPose, int aiBoneCount, const BSLookAtModifierBoneData& arBone, float& arPositive, float& arNegative);

void FUN_14200be10(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, int aiBoneCountC, const BSLookAtModifierBoneData& arBoneC, LimitAngles& arBoneLimits)
{
	if (arModifierC.m_useIndividualLimitAngles)
	{
		FUN_14200b910(arModifierC, arPoseC, aiBoneCountC, arBoneC, arBoneLimits.FwdPos, arBoneLimits.FwdNeg);
		FUN_14200bb90(arModifierC, arPoseC, aiBoneCountC, arBoneC, arBoneLimits.VertPos, arBoneLimits.VertNeg);
	}
	else
	{
		arBoneLimits.Total = arBoneC.m_limitAngleDegrees * 0.017453292f;
	}
}
}   // namespace f4m_14200be10

// @f4 0x14200bec0
namespace f4m_14200bec0 {
// src: PC_PDB_2019 0x14200bec0

struct hkaPose;
class hkbVariableBindingSet;
class hkbNodeInfo;

namespace BSLookAtModifierUtils {
struct LimitAngles {
	float Total;
	float FwdNeg;
	float FwdPos;
	float VertNeg;
	float VertPos;
};
}

// hkbBindable, hkbNode and hkbModifier are not published by the kit; these carry their real members
// (hkStringPtr is a single tagged pointer, held here as one).
struct hkbBindableStandIn : public hkReferencedObject {
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindableStandIn*, hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};

struct hkbNodeStandIn : public hkbBindableStandIn {
	unsigned __int64 m_userData;
	const char* m_name;
	unsigned short m_id;
	hkEnum<int, signed char> m_cloneState;
	hkEnum<int, unsigned char> m_type;
	hkbNodeInfo* m_nodeInfo;
};

struct hkbModifierStandIn : public hkbNodeStandIn {
	hkBool m_enable;
};

struct BSLookAtModifierBoneData {
	short m_index;
	hkVector4f m_fwdAxisLS;
	hkVector4f m_upAxisLS;
	hkBool m_specifyAxesByColor;
	hkEnum<int, signed char> m_forwardAxisColor;
	hkEnum<int, signed char> m_upAxisColor;
	float m_limitAngleDegrees;
	float m_limitAngleDegreesLeft;
	float m_limitAngleDegreesRight;
	float m_limitAngleDegreesUp;
	float m_limitAngleDegreesDown;
	float m_onGain;
	float m_offGain;
	float m_onLeadIn;
	float m_offLeadIn;
	hkBool m_rotateAboutAxes;
	hkBool m_enabled;
	hkBool m_drawDebugInfo;
	hkVector4f m_axisFwdLS;
	hkVector4f m_axisUpLS;
	hkVector4f m_axisSideLS;
	hkVector4f m_currentFwdAxisLS;
	hkQuaternionf m_currentRotMS;
	float m_currentGain;
	hkQsTransformf m_defaultRefTransformMS;
	hkQsTransformf m_defaultRefTransformLS;
	float m_defaultOffsetFwd;
	float m_defaultOffsetVert;
	hkQsTransformf m_customRefTransformMS;
	hkQsTransformf m_customRefTransformLS;
	float m_customOffsetFwd;
	float m_customOffsetVert;
	hkQsTransformf m_currentRefTransformMS;
	hkQsTransformf m_currentRefTransformLS;
	float m_currentOffsetFwd;
	float m_currentOffsetVert;
};

struct BSLookAtModifier : public hkbModifierStandIn {
	hkBool m_additive;
	hkBool m_clampAdditive;
	hkEnum<int, signed char> m_target;
	hkBool m_HeadTrackingOn1;
	hkBool m_HeadTrackingOn2;
	hkEnum<int, signed char> m_characterType;
	BSLookAtModifierBoneData m_rootBone;
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_bones;
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_eyeBones;
	hkBool m_useIndividualLimitAngles;
};

void FUN_14200be10(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, int aiBoneCountC,
                   const BSLookAtModifierBoneData& arBoneData, BSLookAtModifierUtils::LimitAngles& arBoneLimits);

void FUN_14200bec0(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, int aiBoneCountC,
                   BSLookAtModifierUtils::LimitAngles& arBoneLimits, int aiBoneStartIndex)
{
	arBoneLimits.Total = 0.0f;
	arBoneLimits.FwdNeg = 0.0f;
	arBoneLimits.FwdPos = 0.0f;
	arBoneLimits.VertNeg = 0.0f;
	arBoneLimits.VertPos = 0.0f;
	for (int i = aiBoneStartIndex; i < arModifierC.m_bones.getSize(); ++i) {
		const BSLookAtModifierBoneData& bone = arModifierC.m_bones[i];
		if (bone.m_enabled) {
			BSLookAtModifierUtils::LimitAngles boneLimits = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
			FUN_14200be10(arModifierC, arPoseC, aiBoneCountC, bone, boneLimits);
			if (arModifierC.m_useIndividualLimitAngles) {
				arBoneLimits.FwdPos += boneLimits.FwdPos;
				arBoneLimits.FwdNeg += boneLimits.FwdNeg;
				arBoneLimits.VertPos += boneLimits.VertPos;
				arBoneLimits.VertNeg += boneLimits.VertNeg;
			} else {
				arBoneLimits.Total += boneLimits.Total;
			}
		}
	}
}
}   // namespace f4m_14200bec0

// @f4 0x14200bff0
namespace f4m_14200bff0 {
struct Object
{
    uint8_t pad0[0x290];
    unsigned char m290; // +0x290
};

struct Object2
{
    __m128 m0; // +0x0
};

struct TargetAngles
{
    float m0; // +0x0
    float m4; // +0x4
};

extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e30;
extern __m128 DAT_142db9e80;
extern __m128 DAT_142db9eb0;
extern __m128 DAT_142eac5c0;
extern __m128 DAT_142eac5d0;
extern __m128 DAT_142eac5e0;
extern __m128 DAT_142eac5f0;
extern __m128 DAT_142eac600;
extern __m128 DAT_142eac610;

void FUN_141f77d80(void*, void*, void*);
void FUN_141f77e00(void*, void*, void*);
void FUN_141f77e80(void*, void*, void*);
float FUN_14200b560(void*, void*, void*, void*);
float FUN_14200b750(void*, void*);

static __forceinline float acosApprox(float r)
{
    __m128 rr = _mm_load_ss(&r);
    __m128 a = _mm_andnot_ps(DAT_142db9e00, rr);
    a = _mm_min_ps(DAT_142db9e80, a);
    __m128 sign = _mm_and_ps(DAT_142db9e00, rr);
    __m128 lessLimit = _mm_cmplt_ps(a, DAT_142eac5c0);
    __m128 zGT = _mm_mul_ps(DAT_142db9eb0, _mm_sub_ps(DAT_142db9e80, a));
    __m128 xGT = _mm_sqrt_ps(zGT);
    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);
    __m128 rangeMask = _mm_cmpgt_ps(a, DAT_142db9eb0);
    __m128 xv = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 zv = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));
    __m128 zz = _mm_mul_ps(DAT_142eac5d0, zv);
    zz = _mm_add_ps(DAT_142eac5e0, zz);
    zz = _mm_mul_ps(zz, zv);
    zz = _mm_add_ps(DAT_142eac5f0, zz);
    zz = _mm_mul_ps(zz, zv);
    zz = _mm_add_ps(DAT_142eac600, zz);
    zz = _mm_mul_ps(zz, zv);
    zz = _mm_add_ps(DAT_142eac610, zz);
    zz = _mm_mul_ps(zz, zv);
    zz = _mm_mul_ps(zz, xv);
    zz = _mm_add_ps(zz, xv);
    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(DAT_142db9e30, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));
    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));
    zz = _mm_xor_ps(zz, sign);
    return _mm_cvtss_f32(_mm_sub_ps(DAT_142db9e30, zz));
}

void FUN_14200bff0(Object* apArg1, void* apArg2, void* apArg3, Object2* apArg4, TargetAngles* apArg5)
{
    __m128 sourceBoneFwdMS;
    __m128 sourceBoneUpMS;
    __m128 sourceBoneSideMS;

    FUN_141f77d80(apArg2, apArg3, &sourceBoneFwdMS);
    if (apArg1->m290 != 0)
    {
        FUN_141f77e00(apArg2, apArg3, &sourceBoneUpMS);
        FUN_141f77e80(apArg2, apArg3, &sourceBoneSideMS);
        float first = FUN_14200b560(&sourceBoneFwdMS, &sourceBoneUpMS, &sourceBoneSideMS, apArg4);
        apArg5->m0 = first;
        apArg5->m4 = FUN_14200b750(&sourceBoneUpMS, apArg4);
    }
    else
    {
        __m128 vec = _mm_load_ps((const float*)apArg4);
        __m128 prod = _mm_mul_ps(vec, sourceBoneFwdMS);
        __m128 x = _mm_shuffle_ps(prod, prod, 0x00);
        __m128 y = _mm_shuffle_ps(prod, prod, 0x55);
        __m128 z = _mm_shuffle_ps(prod, prod, 0xaa);
        __m128 sum = _mm_add_ps(_mm_add_ps(y, x), z);
        apArg5->m0 = acosApprox(_mm_cvtss_f32(sum));
    }
}
}   // namespace f4m_14200bff0
