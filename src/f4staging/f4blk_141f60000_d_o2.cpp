// src/f4staging/f4blk_141f60000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f6d050
namespace f4m_141f6d050 {
class BSLookAtModifier;

// src: RTTI (slot 10 of BSLookAtModifier's vtable); the function's name is not known. Clears the modifier's state flags
// at +0x2D0, +0x2FE, +0x2EC and +0x2ED.
void FUN_141f6d050(BSLookAtModifier* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    bytes[0x2D0] = 0;
    bytes[0x2FE] = 0;
    bytes[0x2EC] = 0;
    bytes[0x2ED] = 0;
}
}   // namespace f4m_141f6d050

// @f4 0x141f6d070
namespace f4m_141f6d070 {
extern "C" const char DAT_142ea5850[];
extern "C" const char DAT_142ea58a0[];
extern "C" const char DAT_142ea58f0[];
extern "C" const char DAT_142ea5940[];
extern "C" const char DAT_142ea5990[];
extern "C" const char DAT_142ea59e0[];
extern "C" const char DAT_142ea5a40[];

class hkbCharacter;

struct BSLookAtModifierBoneData
{
    hkInt16 m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkUint8 m_otherBoneData[0x1e0];
};

class BSLookAtModifier
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

private:
    hkUint8 m_otherModifierData[0x268];
    hkArray<BSLookAtModifierBoneData> m_bones;
    hkArray<BSLookAtModifierBoneData> m_eyeBones;
    hkBool m_useIndividualLimitAngles;
};

static const hkFloat32 AXIS_EPSILON = 0.001f;

// src: PC_PDB_2019 0x141f6d070
bool BSLookAtModifier::isValid(const hkbCharacter*, hkStringPtr& errorString) const
{
    bool valid = true;
    if (m_bones.getSize() == 0)
    {
        errorString.printf(DAT_142ea5850);
        valid = false;
    }
    else
    {
        hkVector4f zero;
        zero.setZero();
        for (int index = 0; index < m_bones.getSize() && valid; ++index)
        {
            if (m_bones[index].m_index == -1)
            {
                errorString.printf(DAT_142ea58a0);
                valid = false;
            }
            else
            {
                if (!m_useIndividualLimitAngles && m_bones[index].m_fwdAxisLS.equals3(zero, AXIS_EPSILON))
                {
                    errorString.printf(DAT_142ea58f0);
                    valid = false;
                }
                if (!m_useIndividualLimitAngles && m_bones[index].m_upAxisLS.equals3(zero, AXIS_EPSILON))
                {
                    errorString.printf(DAT_142ea5940);
                    valid = false;
                }
            }
        }

        for (int index = 0; index < m_eyeBones.getSize() && valid; ++index)
        {
            if (m_eyeBones[index].m_index == -1)
            {
                errorString.printf(DAT_142ea5990);
                valid = false;
            }
            else
            {
                if (!m_useIndividualLimitAngles && m_eyeBones[index].m_fwdAxisLS.equals3(zero, AXIS_EPSILON))
                {
                    errorString.printf(DAT_142ea59e0);
                    valid = false;
                }
                if (!m_useIndividualLimitAngles && m_eyeBones[index].m_upAxisLS.equals3(zero, AXIS_EPSILON))
                {
                    errorString.printf(DAT_142ea5a40);
                    valid = false;
                }
            }
        }
    }
    return valid;
}
}   // namespace f4m_141f6d070

// @f4 0x141f6d280
namespace f4m_141f6d280 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f6ddd0(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f6d280(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x330);
    return mem ? FUN_141f6ddd0(mem, arg) : 0;
}
}   // namespace f4m_141f6d280

// @f4 0x141f6d2d0
namespace f4m_141f6d2d0 {
struct Object;

struct Object
{
	char pad00[0x2b4];
	int u2b4;
	char pad2b8[0x30];
	int u2e8;
};

extern char DAT_14382a4d0[];
void FUN_1416dca50(unsigned __int64, void*, unsigned __int64, unsigned int);

void FUN_141f6d2d0(Object* apThis, unsigned __int64 auiArg1)
{
	int v0 = apThis->u2b4;
	if ((int)((unsigned int)v0) >= 0)
	{
	FUN_1416dca50(auiArg1, DAT_14382a4d0, v0, 1);
	}
	int v1 = apThis->u2e8;
	if ((int)((unsigned int)v1) >= 0)
	{
	FUN_1416dca50(auiArg1, DAT_14382a4d0, v1, 1);
	}
}
}   // namespace f4m_141f6d2d0

// @f4 0x141f6d340
namespace f4m_141f6d340 {
struct FUN_141f6d340_Modifier {
    uint8_t base[0x2b4];
    uint32_t firstId;
    uint8_t reserved1[0x2e8 - 0x2b8];
    uint32_t secondId;
    uint8_t reserved2[0x2ff - 0x2ec];
    uint8_t firstFlag;
    uint32_t firstValue;
    uint8_t secondFlag;
};

struct FUN_141f6d340_Output {
    uint8_t base[0x40];
    uint8_t flags;
};

extern const uint8_t DAT_142dc26c1;

// Reacts to a matching event id: resets the first state and sets the output flag, or marks the second state.
void FUN_141f6d340(FUN_141f6d340_Modifier* modifier, FUN_141f6d340_Output* output, const uint32_t* eventId)
{
    if (modifier->firstId != 0xffffffff && modifier->firstId == *eventId) {
        modifier->firstFlag = 0;
        modifier->firstValue = 0;
        output->flags |= DAT_142dc26c1;
        return;
    }
    if (modifier->secondId != 0xffffffff && modifier->secondId == *eventId) {
        modifier->secondFlag = 1;
    }
}
}   // namespace f4m_141f6d340

// @f4 0x141f6d390
namespace f4m_141f6d390 {
class hkbContext;
struct BSLookAtModifierBoneData {
     __declspec(align(16)) char boneState[528];
    void Reset();
};
struct LookAtTargetProvider {
    virtual ~LookAtTargetProvider();
    virtual void GetTarget(const hkbContext&, hkBool&, hkVector4f&);
    virtual void UpdateTarget(const hkbContext&, hkVector4f&);
};
extern LookAtTargetProvider* DAT_145b067e0;
namespace BSCustomUtils { float CalcTimeDeltaAdjustedGain(float, float); }
class BSLookAtModifier {
public:
    char modifierState[80];
    hkBool m_additive, m_clampAdditive;
    signed char m_target;
    hkBool m_HeadTrackingOn1, m_HeadTrackingOn2;
    char m_characterType;
    BSLookAtModifierBoneData m_rootBone;
    hkArray<BSLookAtModifierBoneData> m_bones, m_eyeBones;
    char limitAndGainSettings[32];
    float m_refPoseBlendGain;
    int m_restoreDefaultRefPosEventId;
    hkVector4f m_targetLocation;
    hkBool m_targetOutsideLimits;
    char eventData[27];
    hkBool m_lookActive, m_modificationActive;
    float m_lookAtCameraX, m_lookAtCameraY, m_lookAtCameraZ;
    hkBool m_drawDebugInfo, m_prevLookAtTarget, m_targetOutsideLimitsPrev, m_buseCustomRefPose;
    float m_refPoseGain;
    hkBool m_snapToTarget;
    float m_timeStep;
    hkBool m_curLookAtTarget;
    hkVector4f m_curTargetLocation;
    virtual void update(const hkbContext&, float);
    void ResetGains();
    void BlendBoneRefPoseData(BSLookAtModifierBoneData&);
};
// src: PC_PDB_2019 0x141f6d390
void BSLookAtModifier::update(const hkbContext& context, float timestep) {
    m_timeStep = timestep;
    m_prevLookAtTarget = m_curLookAtTarget;
    m_targetOutsideLimitsPrev = m_targetOutsideLimits;
    switch (m_target) {
    case 0: m_curTargetLocation = m_targetLocation; m_curLookAtTarget = true; break;
    case 1:
        if (DAT_145b067e0) DAT_145b067e0->GetTarget(context, m_curLookAtTarget, m_curTargetLocation);
        break;
    case 2: m_curTargetLocation.set(m_lookAtCameraX, m_lookAtCameraY, m_lookAtCameraZ); m_curLookAtTarget = true; break;
    }
    m_curLookAtTarget = m_curLookAtTarget && m_HeadTrackingOn1 && m_HeadTrackingOn2;
    m_lookActive = m_curLookAtTarget;
    if (m_curLookAtTarget != m_prevLookAtTarget) ResetGains();
    if (m_curLookAtTarget) {
        if (DAT_145b067e0) DAT_145b067e0->UpdateTarget(context, m_curTargetLocation);
        if (!m_modificationActive) {
            m_modificationActive = true;
            for (int i=0; i<m_bones.getSize(); ++i) m_bones[i].Reset();
            for (int i=0; i<m_eyeBones.getSize(); ++i) m_eyeBones[i].Reset();
        }
    }
    if (m_additive && m_refPoseGain < 1.0f) {
        m_refPoseGain = hkMath::clamp(m_refPoseGain + BSCustomUtils::CalcTimeDeltaAdjustedGain(m_refPoseBlendGain,m_timeStep),0.0f,1.0f);
        BlendBoneRefPoseData(m_rootBone);
        for (int i=0; i<m_bones.getSize(); ++i) BlendBoneRefPoseData(m_bones[i]);
    }
}
}   // namespace f4m_141f6d390

// @f4 0x141f6dae0
namespace f4m_141f6dae0 {
struct Entry_141f6dae0 {
    uint8_t unk00[0xb0];
    uint32_t value;
    uint8_t unkB4[0x210 - 0xb4];
};

struct Container_141f6dae0 {
    uint8_t unk000[0x270];
    Entry_141f6dae0* firstList;
    int firstCount;
    uint8_t unk27c[0x4];
    Entry_141f6dae0* secondList;
    int secondCount;
};

void FUN_141f6dae0(Container_141f6dae0* container)
{
    for (int i = 0; i < container->firstCount; ++i)
        container->firstList[i].value = 0;

    for (int i = 0; i < container->secondCount; ++i)
        container->secondList[i].value = 0;
}
}   // namespace f4m_141f6dae0

// @f4 0x141f6db60
namespace f4m_141f6db60 {
class hkbVariableBindingSet;
class hkbNodeInternalStateInfo;

// Havok behavior base classes (layouts only; hkbModifier is 0x58 bytes in the PDB).
class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkInt8 m_type;
    hkbNodeInternalStateInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
public:
    hkBool m_enable;
};

// src: PC_PDB_2019 (BSLookAtModifierBoneData, 0x210 bytes)
struct BSLookAtModifierBoneData
{
    short m_index;
    hkVector4f m_fwdAxisLS;                       // 0x10
    hkVector4f m_upAxisLS;                        // 0x20
    hkBool m_specifyAxesByColor;                  // 0x30
    hkInt8 m_forwardAxisColor;                    // 0x31
    hkInt8 m_upAxisColor;                         // 0x32
    float m_limitAngleDegrees;                    // 0x34
    float m_limitAngleDegreesLeft;                // 0x38
    float m_limitAngleDegreesRight;               // 0x3c
    float m_limitAngleDegreesUp;                  // 0x40
    float m_limitAngleDegreesDown;                // 0x44
    float m_onGain;                               // 0x48
    float m_offGain;                              // 0x4c
    float m_onLeadIn;                             // 0x50
    float m_offLeadIn;                            // 0x54
    hkBool m_rotateAboutAxes;                     // 0x58
    hkBool m_enabled;                             // 0x59
    hkBool m_drawDebugInfo;                       // 0x5a
    hkVector4f m_axisFwdLS;                       // 0x60
    hkVector4f m_axisUpLS;                        // 0x70
    hkVector4f m_axisSideLS;                      // 0x80
    hkVector4f m_currentFwdAxisLS;                // 0x90
    hkQuaternionf m_currentRotMS;                 // 0xa0
    float m_currentGain;                          // 0xb0
    hkQsTransformf m_defaultRefTransformMS;       // 0xc0
    hkQsTransformf m_defaultRefTransformLS;       // 0xf0
    float m_defaultOffsetFwd;                     // 0x120
    float m_defaultOffsetVert;                    // 0x124
    hkQsTransformf m_customRefTransformMS;        // 0x130
    hkQsTransformf m_customRefTransformLS;        // 0x160
    float m_customOffsetFwd;                      // 0x190
    float m_customOffsetVert;                     // 0x194
    hkQsTransformf m_currentRefTransformMS;       // 0x1a0
    hkQsTransformf m_currentRefTransformLS;       // 0x1d0
    float m_currentOffsetFwd;                     // 0x200
    float m_currentOffsetVert;                    // 0x204
};

struct hkbEventProperty
{
    hkInt32 m_id;
    void* m_payload;
};

// src: PC_PDB_2019 (BSLookAtModifier, 0x330 bytes)
class BSLookAtModifier : public hkbModifier
{
public:
    void BlendBoneRefPoseData(BSLookAtModifierBoneData& arBone);

    hkBool m_additive;                                        // 0x58
    hkBool m_clampAdditive;                                   // 0x59
    hkInt8 m_target;                                          // 0x5a
    hkBool m_HeadTrackingOn1;                                 // 0x5b
    hkBool m_HeadTrackingOn2;                                 // 0x5c
    hkInt8 m_characterType;                                   // 0x5d
    BSLookAtModifierBoneData m_rootBone;                      // 0x60
    hkArray<BSLookAtModifierBoneData> m_bones;                // 0x270
    hkArray<BSLookAtModifierBoneData> m_eyeBones;             // 0x280
    hkBool m_useIndividualLimitAngles;                        // 0x290
    float m_limitAngleThresholdDegrees;                       // 0x294
    hkBool m_continueLookOutsideOfLimit;                      // 0x298
    float m_onGain;                                           // 0x29c
    float m_offGain;                                          // 0x2a0
    float m_onLeadIn;                                         // 0x2a4
    float m_offLeadIn;                                        // 0x2a8
    hkBool m_useBoneGains;                                    // 0x2ac
    float m_refPoseBlendGain;                                 // 0x2b0
    int m_restoreDefaultRefPosEventId;                        // 0x2b4
    hkVector4f m_targetLocation;                              // 0x2c0
    hkBool m_targetOutsideLimits;                             // 0x2d0
    hkbEventProperty m_targetOutOfLimitEvent;                 // 0x2d8
    int m_snapToTargetEventId;                                // 0x2e8
    hkBool m_lookActive;                                      // 0x2ec
    hkBool m_modificationActive;                              // 0x2ed
    float m_lookAtCameraX;                                    // 0x2f0
    float m_lookAtCameraY;                                    // 0x2f4
    float m_lookAtCameraZ;                                    // 0x2f8
    hkBool m_drawDebugInfo;                                   // 0x2fc
    hkBool m_prevLookAtTarget;                                // 0x2fd
    hkBool m_targetOutsideLimitsPrev;                         // 0x2fe
    hkBool m_buseCustomRefPose;                               // 0x2ff
    float m_refPoseGain;                                      // 0x300
    hkBool m_snapToTarget;                                    // 0x304
    float m_timeStep;                                         // 0x308
    hkBool m_curLookAtTarget;                                 // 0x30c
    hkVector4f m_curTargetLocation;                           // 0x310
    hkBool m_ballBonesValid;                                  // 0x320
};

// src: PC_PDB_2019 0x141f6db60
void BSLookAtModifier::BlendBoneRefPoseData(BSLookAtModifierBoneData& arBone)
{
    const hkQsTransformf& refTransformLS = m_buseCustomRefPose ? arBone.m_customRefTransformLS : arBone.m_defaultRefTransformLS;
    const hkQsTransformf& refTransformMS = m_buseCustomRefPose ? arBone.m_customRefTransformMS : arBone.m_defaultRefTransformMS;
    const float offsetFwd = m_buseCustomRefPose ? arBone.m_customOffsetFwd : arBone.m_defaultOffsetFwd;
    const float offsetVert = m_buseCustomRefPose ? arBone.m_customOffsetVert : arBone.m_defaultOffsetVert;

    // Q14: the current transforms are named through references; spelled as arBone.m_current... in the calls, the
    // first blend's polarity dot product takes its operands the other way round.
    hkQsTransformf& currentLS = arBone.m_currentRefTransformLS;
    currentLS.setInterpolate4(currentLS, refTransformLS, hkSimdFloat32::fromFloat(m_refPoseGain));
    hkQsTransformf& currentMS = arBone.m_currentRefTransformMS;
    currentMS.setInterpolate4(currentMS, refTransformMS, hkSimdFloat32::fromFloat(m_refPoseGain));
    arBone.m_currentOffsetFwd = (offsetFwd - arBone.m_currentOffsetFwd) * m_refPoseGain + arBone.m_currentOffsetFwd;
    arBone.m_currentOffsetVert = (offsetVert - arBone.m_currentOffsetVert) * m_refPoseGain + arBone.m_currentOffsetVert;
}
}   // namespace f4m_141f6db60
