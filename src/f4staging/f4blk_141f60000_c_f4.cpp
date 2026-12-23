// src/f4staging/f4blk_141f60000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f6cae0
namespace f4m_141f6cae0 {
class hkbVariableBindingSet : public hkReferencedObject {};
class hkbBindable : public hkReferencedObject {
public:
 hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
 hkArray<hkbBindable*> m_cachedBindables;
 hkBool m_areBindablesCached,m_hasEnableChanged;
};
enum hkbNodeType { NODE_BS_LOOK_AT_MODIFIER=116 };
class hkbNodeInfo;
class hkbNode : public hkbBindable {
public:
 enum CloneState { CLONE_DEFAULT=0 };
 hkbNode(hkbNodeType);
 hkUlong m_userData;
 hkStringPtr m_name;
 hkUint16 m_id;
 hkEnum<CloneState,signed char> m_cloneState;
 hkEnum<hkbNodeType,unsigned char> m_type;
 hkbNodeInfo* m_nodeInfo;
};
class hkbModifier : public hkbNode {
public:
 hkbModifier(hkbNodeType type):hkbNode(type),m_enable(true) {}
 hkBool m_enable,m_padModifier[3];
};
struct BSLookAtModifierBoneData {
 enum AXIS_COLOR { AXIS_RED=0 };
 short m_index;
 hkVector4f m_fwdAxisLS,m_upAxisLS;
 hkBool m_specifyAxesByColor;
 hkEnum<AXIS_COLOR,signed char> m_forwardAxisColor,m_upAxisColor;
 float m_limitAngleDegrees,m_limitAngleDegreesLeft,m_limitAngleDegreesRight,m_limitAngleDegreesUp,m_limitAngleDegreesDown;
 float m_onGain,m_offGain,m_onLeadIn,m_offLeadIn;
 hkBool m_rotateAboutAxes,m_enabled,m_drawDebugInfo;
 hkVector4f m_axisFwdLS,m_axisUpLS,m_axisSideLS,m_currentFwdAxisLS;
 hkQuaternionf m_currentRotMS;
 float m_currentGain;
 hkQsTransformf m_defaultRefTransformMS,m_defaultRefTransformLS;
 float m_defaultOffsetFwd,m_defaultOffsetVert;
 hkQsTransformf m_customRefTransformMS,m_customRefTransformLS;
 float m_customOffsetFwd,m_customOffsetVert;
 hkQsTransformf m_currentRefTransformMS,m_currentRefTransformLS;
 float m_currentOffsetFwd,m_currentOffsetVert;
 BSLookAtModifierBoneData();
};
class hkbEventPayload;
class hkbEventBase {
public:
 int m_id;
 hkbEventPayload* m_payload;
 hkbEventBase():m_id(-1),m_payload(0) {}
};
class hkbEventProperty : public hkbEventBase {};
class BSLookAtModifier : public hkbModifier {
public:
 enum TARGET { TARGET_DEFAULT=0 };
 enum CHARACTER_TYPE { CHARACTER_DEFAULT=0 };
 BSLookAtModifier();
 virtual ~BSLookAtModifier();
 hkBool m_additive,m_clampAdditive;
 hkEnum<TARGET,signed char> m_target;
 hkBool m_HeadTrackingOn1,m_HeadTrackingOn2;
 hkEnum<CHARACTER_TYPE,signed char> m_characterType;
 BSLookAtModifierBoneData m_rootBone;
 hkArray<BSLookAtModifierBoneData> m_bones,m_eyeBones;
 hkBool m_useIndividualLimitAngles;
 float m_limitAngleThresholdDegrees;
 hkBool m_continueLookOutsideOfLimit;
 float m_onGain,m_offGain,m_onLeadIn,m_offLeadIn;
 hkBool m_useBoneGains;
 float m_refPoseBlendGain;
 int m_restoreDefaultRefPosEventId;
 hkVector4f m_targetLocation;
 hkBool m_targetOutsideLimits;
 hkbEventProperty m_targetOutOfLimitEvent;
 int m_snapToTargetEventId;
 hkBool m_lookActive,m_modificationActive;
 float m_lookAtCameraX,m_lookAtCameraY,m_lookAtCameraZ;
 hkBool m_drawDebugInfo,m_prevLookAtTarget,m_targetOutsideLimitsPrev,m_buseCustomRefPose;
 float m_refPoseGain;
 hkBool m_snapToTarget;
 float m_timeStep;
 hkBool m_curLookAtTarget;
 hkVector4f m_curTargetLocation;
 hkBool m_ballBonesValid;
};
static_assert(sizeof(BSLookAtModifierBoneData)==528,"bone layout");
static_assert(sizeof(BSLookAtModifier)==816,"modifier layout");
// src: PC_PDB_2019 0x141f6cae0
BSLookAtModifier::BSLookAtModifier():hkbModifier(NODE_BS_LOOK_AT_MODIFIER),
 m_additive(false),m_clampAdditive(false),m_target(TARGET_DEFAULT),
 m_HeadTrackingOn1(true),m_HeadTrackingOn2(true),m_characterType(CHARACTER_DEFAULT),
 m_useIndividualLimitAngles(false),m_limitAngleThresholdDegrees(0),m_continueLookOutsideOfLimit(false),
 m_onGain(0.05f),m_offGain(0.05f),m_onLeadIn(1),m_offLeadIn(1),m_useBoneGains(false),
 m_refPoseBlendGain(0.05f),m_restoreDefaultRefPosEventId(-1),m_targetLocation(hkVector4f(0.0f,0.0f,0.0f,0.0f)),m_targetOutsideLimits(false),
 m_snapToTargetEventId(-1),m_lookActive(false),m_modificationActive(false),
 m_lookAtCameraX(0),m_lookAtCameraY(0),m_lookAtCameraZ(0),m_drawDebugInfo(false),
 m_prevLookAtTarget(false),m_targetOutsideLimitsPrev(false),m_buseCustomRefPose(false),
 m_refPoseGain(1),m_snapToTarget(false),m_timeStep(0),m_curLookAtTarget(false),m_curTargetLocation(hkVector4f(0.0f,0.0f,0.0f,0.0f)),m_ballBonesValid(false)
{


 m_userData=0;
}



}   // namespace f4m_141f6cae0

// @f4 0x141f6ccb0
namespace f4m_141f6ccb0 {
// src: PC_PDB_2019 0x141f6ccb0
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class HavokReference{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void DeleteThis();PackedReferenceCount count;void Add(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void Drop(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);PackedReferenceCount result;result.bits=after;if(result.fields.references==0)DeleteThis();}}};
class hkaSkeleton:public HavokReference{public:void*f10;void*f18;void*f20;void*f28;int boneCount;int boneCapacity;void*referencePose;};
template<class T>class hkRefPtr{public:T*p;hkRefPtr(T*value=0):p(value){if(p)p->Add();}hkRefPtr(const hkRefPtr&other){if(other.p)other.p->Add();p=other.p;}~hkRefPtr(){if(p)p->Drop();}};
class hkbCharacterSetup{public:void*f0;void*f8;void*f10;void*f18;hkRefPtr<hkaSkeleton>m_skeleton;};class hkbCharacter{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;int boneCount;int boneCapacity;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70; hkbCharacterSetup*m_setup;};

class hkbContext{public:hkbCharacter*m_character;};
struct BSLookAtModifierBoneData {
 short bone; unsigned char unknown02[0xc0-2]; float transform[24];
 float forwardAngle,verticalAngle; unsigned char unknown128[0x200-0x128];
 float currentForward,currentVertical; unsigned char unknown208[8];
 void FUN_141f77aa0(hkaSkeleton*);
};
void FUN_14200a250(BSLookAtModifierBoneData*,float*,BSLookAtModifierBoneData*,float*,float*);
void FUN_14200a320(BSLookAtModifierBoneData*,float*,BSLookAtModifierBoneData*,float*,float*);
struct hkBool{char value;hkBool& operator=(bool v){value=v;return *this;}operator bool()const{return value!=0;}};
struct BoneArray{BSLookAtModifierBoneData*data;int size,capacity;};
class BSLookAtModifier {public:
 virtual void activate(const hkbContext&);
 unsigned char unknown08[0x60-8]; BSLookAtModifierBoneData m_rootBone;
 BoneArray m_bones,m_eyeBones; unsigned char unknown290[0x2d0-0x290];
 bool m_targetOutsideLimits; unsigned char unknown2d1[0x2fe-0x2d1];
 bool m_targetOutsideLimitsPrev; unsigned char unknown2ff[0x308-0x2ff];
 float m_timeStep; unsigned char unknown30c[0x320-0x30c]; hkBool m_ballBonesValid;
};
void BSLookAtModifier::activate(const hkbContext&context){
 m_timeStep=0; m_targetOutsideLimits=false;m_targetOutsideLimitsPrev=false;
 hkaSkeleton*skeleton=(context.m_character->m_setup?context.m_character->m_setup->m_skeleton:hkRefPtr<hkaSkeleton>()).p;
 int count=skeleton?skeleton->boneCount:0;
 m_ballBonesValid=true;
 for(int i=0;i<m_bones.size;++i){if(!m_ballBonesValid)break;m_ballBonesValid=m_bones.data[i].bone<count;}
 for(int i=0;i<m_eyeBones.size;++i){if(!m_ballBonesValid)break;m_ballBonesValid=m_eyeBones.data[i].bone<count;}
 if(skeleton){
 if(m_rootBone.bone>=0&&m_rootBone.bone<count)m_rootBone.FUN_141f77aa0(skeleton);
 for(int i=0;i<m_bones.size;++i){
 BSLookAtModifierBoneData&bone=m_bones.data[i];bone.FUN_141f77aa0(skeleton);
 BSLookAtModifierBoneData&previous=i==0?m_rootBone:m_bones.data[i-1];
 if(previous.bone>=0&&previous.bone<count){
 FUN_14200a250(&bone,bone.transform,&previous,previous.transform,&bone.forwardAngle);
 FUN_14200a320(&bone,bone.transform,&previous,previous.transform,&bone.verticalAngle);
 bone.currentForward=bone.forwardAngle;bone.currentVertical=bone.verticalAngle;
 }
 }
 for(int i=0;i<m_eyeBones.size;++i)m_eyeBones.data[i].FUN_141f77aa0(skeleton);
 }
}
}   // namespace f4m_141f6ccb0
