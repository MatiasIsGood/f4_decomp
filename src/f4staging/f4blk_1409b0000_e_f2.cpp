// src/f4staging/f4blk_1409b0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "BSNonReentrantSpinLock.h"
#include <math.h>

// @f4 0x1409be030
namespace f4m_1409be030 {
extern "C" float FUN_142936c80(float x);

extern "C" float DAT_143757e54;
extern "C" float DAT_143757e40;
extern "C" float DAT_142c48d60;
extern "C" float DAT_143757e4c;

extern "C" void FUN_1409be030(void* self)
{
    float angle = DAT_143757e54 * *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 8);
    float s = FUN_142936c80(angle);
    DAT_143757e40 = s;
    if (s != 0.0f) {
        DAT_143757e4c = DAT_142c48d60 / s;
    } else {
        DAT_143757e4c = 0.0f;
    }
}
}   // namespace f4m_1409be030

// @f4 0x1409be090
namespace f4m_1409be090 {
extern "C" float FUN_142936c80(float x);

extern "C" float DAT_143757e54;
extern "C" float DAT_143757e44;
extern "C" float DAT_142c48d60;
extern "C" float DAT_143757e50;

extern "C" void FUN_1409be090(void* self)
{
    float angle = DAT_143757e54 * *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 8);
    float s = FUN_142936c80(angle);
    DAT_143757e44 = s;
    if (s != 0.0f) {
        DAT_143757e50 = DAT_142c48d60 / s;
    } else {
        DAT_143757e50 = 0.0f;
    }
}
}   // namespace f4m_1409be090

// @f4 0x1409be130
namespace f4m_1409be130 {
extern SettingT<GameSettingCollection> fEyeMaxTimeOnTargetBeforeSaccade;
extern float DAT_145a5d220[32];    // times on the target before a saccade, from shortest to longest

// src: reasoned name (the handler installed for the setting fEyeMinTimeOnTargetBeforeSaccade, as UpdateEyeDownMaximumAngleConstants is for its own)
void UpdateEyeMinTimeOnTargetBeforeSaccadeConstants(const Setting& setting)
{
    const float first = setting.uValue.f;
    const float step = (fEyeMaxTimeOnTargetBeforeSaccade.uValue.f - first) / 31.0f;
    float value = first;
    float* entry = DAT_145a5d220;
    for (uint32_t index = 0; index < 32; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace f4m_1409be130

// @f4 0x1409be180
namespace f4m_1409be180 {
extern SettingT<GameSettingCollection> fEyeMinTimeOnTargetBeforeSaccade;
extern float DAT_145a5d220[32];    // times on the target before a saccade, from shortest to longest

// src: reasoned name (the handler installed for the setting fEyeMaxTimeOnTargetBeforeSaccade, as UpdateEyeDownMaximumAngleConstants is for its own)
void UpdateEyeMaxTimeOnTargetBeforeSaccadeConstants(const Setting& setting)
{
    const float first = fEyeMinTimeOnTargetBeforeSaccade.uValue.f;
    const float step = (setting.uValue.f - first) / 31.0f;
    float value = first;
    float* entry = DAT_145a5d220;
    for (uint32_t index = 0; index < 32; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace f4m_1409be180

// @f4 0x1409be1d0
namespace f4m_1409be1d0 {
extern SettingT<GameSettingCollection> fEyeMaxTimeOnSaccadeBeforeTransition;
extern float DAT_145a5d2a0[32];    // times on a saccade before the transition, from shortest to longest

// src: reasoned name (the handler installed for the setting fEyeMinTimeOnSaccadeBeforeTransition, as UpdateEyeDownMaximumAngleConstants is for its own)
void UpdateEyeMinTimeOnSaccadeBeforeTransitionConstants(const Setting& setting)
{
    const float first = setting.uValue.f;
    const float step = (fEyeMaxTimeOnSaccadeBeforeTransition.uValue.f - first) / 31.0f;
    float value = first;
    float* entry = DAT_145a5d2a0;
    for (uint32_t index = 0; index < 32; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace f4m_1409be1d0

// @f4 0x1409be220
namespace f4m_1409be220 {
extern SettingT<GameSettingCollection> fEyeMinTimeOnSaccadeBeforeTransition;
extern float DAT_145a5d2a0[32];    // times on a saccade before the transition, from shortest to longest

// src: reasoned name (the handler installed for the setting fEyeMaxTimeOnSaccadeBeforeTransition, as UpdateEyeDownMaximumAngleConstants is for its own)
void UpdateEyeMaxTimeOnSaccadeBeforeTransitionConstants(const Setting& setting)
{
    const float first = fEyeMinTimeOnSaccadeBeforeTransition.uValue.f;
    const float step = (setting.uValue.f - first) / 31.0f;
    float value = first;
    float* entry = DAT_145a5d2a0;
    for (uint32_t index = 0; index < 32; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace f4m_1409be220

// @f4 0x1409be270
namespace f4m_1409be270 {
extern float DAT_145a5d360[16];    // sideways offsets of a saccade, from smallest to largest

// src: reasoned name (the handler installed for the setting fEyeLeftRightMaximumSaccadeCoordOffset, as UpdateEyeDownMaximumAngleConstants is for its own)
void UpdateEyeLeftRightMaximumSaccadeCoordOffsetConstants(const Setting& setting)
{
    const float first = setting.uValue.f / 15.0f;
    const float step = (setting.uValue.f - first) / 15.0f;
    float value = first;
    float* entry = DAT_145a5d360;
    for (uint32_t index = 0; index < 16; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace f4m_1409be270

// @f4 0x1409be2c0
namespace f4m_1409be2c0 {
extern SettingT<GameSettingCollection> fEyeUpMaximumSaccadeCoordOffset;
extern SettingT<GameSettingCollection> fEyeDownMaximumSaccadeCoordOffset;
extern float DAT_145a5d320[16];    // vertical offsets of a saccade, from lowest to highest

// src: reasoned name (the handler installed for both fEyeUpMaximumSaccadeCoordOffset and fEyeDownMaximumSaccadeCoordOffset)
void UpdateEyeUpDownMaximumSaccadeCoordOffsetConstants(const Setting&)
{
    const float step = (fEyeUpMaximumSaccadeCoordOffset.uValue.f - fEyeDownMaximumSaccadeCoordOffset.uValue.f) / 15.0f;
    float value = fEyeDownMaximumSaccadeCoordOffset.uValue.f;
    float* entry = DAT_145a5d320;
    for (uint32_t index = 0; index < 16; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace f4m_1409be2c0

// @f4 0x1409becb0
namespace f4m_1409becb0 {
// src: PC_PDB_2019 0x1409becb0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)
// src: PDB 1.10.155 (the global)
extern SettingT<GameSettingCollection> fEyeUpDownOffsetAtNeutralTexCoords;

extern unsigned int DAT_146721cc4;   // BSShaderManager::St.uiTextureTransformCurrentBuffer (src: PDB 1.10.155)
extern float DAT_145c08fd8;   // NiPoint2::ZERO.x (src: PDB 1.10.155)
extern float DAT_145c08fdc;   // NiPoint2::ZERO.y (src: PDB 1.10.155)
class BSShaderProperty;

// src: PDB 1.10.155 (the constructors, parameter names, members at their offsets, static members, the size, 0x8)
class NiPoint2
{
public:
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2() {}


    static const NiPoint2 ZERO;
    static const NiPoint2 UNIT_X;
    static const NiPoint2 UNIT_Y;

    float x;
    float y;
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, members at their offsets, the size, 0x4)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted(const BSIntrusiveRefCounted&);
    BSIntrusiveRefCounted();
    ~BSIntrusiveRefCounted();
    BSIntrusiveRefCounted& operator=(const BSIntrusiveRefCounted&);

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 1 to 8 (overload groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x38)
class BSShaderMaterial : public BSIntrusiveRefCounted
{
public:
    BSShaderMaterial();

    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create() const;
    virtual void CopyMembers(const BSShaderMaterial* apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool) const;
    virtual BSShaderMaterial* GetDefault() const;
    virtual unsigned int GetFeature() const;
    virtual unsigned int GetType() const;
    virtual void ReceiveValuesFromRootMaterial(BSShaderProperty* apProp);
    virtual bool DoIsCopy(const BSShaderMaterial*) const;

    static BSShaderMaterial* pDefault;

    NiPoint2 kTexCoordOffset[2];
    NiPoint2 kTexCoordScale[2];
    unsigned int uiHashKey;
    unsigned int uiUniqueCode;
};

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)
class BSDynamicTriShape;
class BSEffectShaderData;
class BSFadeNode;
class BSFixedString;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSRenderPass;
class BSSegmentedTriShape;
class BSShaderAccumulator;
class BSShaderMaterial;
class BSShaderProperty;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiObjectNET;
class NiParticleSystem;
class NiParticles;
class NiProperty;
class NiRTTI;
class NiShadeProperty;
class NiStream;
class NiSwitchNode;
class NiTexture;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNPCollisionObject;
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known
template <class T0> class NiPointer;

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 2 to 39 (overload groups in descending slot order), static members, the size, 0x10)
class NiObject : public NiRefObject
{
protected:
    NiObject(const NiObject&);
    NiObject();
public:
    NiObject& operator=(const NiObject&);

    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject* pObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, static members, the size, 0x28, gaps named by their offset)
class NiObjectNET : public NiObject
{
public:
    enum CopyType;

protected:
    NiObjectNET();

public:
    virtual ~NiObjectNET();

    static const NiRTTI ms_RTTI;
    static NiObjectNET::CopyType ms_eCopyType;
    static char ms_cAppendCharacter;

    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (base, the constructor, virtual slots 40 to 41 (overload groups in descending slot order), static members, the size, 0x28)
class NiProperty : public NiObjectNET
{
public:
    NiProperty();

    virtual int Type() const = 0;
    virtual void Update(NiUpdateData& UpdateData);

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (base, the constructor, virtual slot 42, the overrides declared, static members, the size, 0x28)
class NiShadeProperty : public NiProperty
{
public:
    NiShadeProperty();

    virtual bool SetupGeometry(BSGeometry*);
    virtual int Type() const;

    static const NiRTTI ms_RTTI;
    static NiPointer<NiShadeProperty> ms_spDefault;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 43 to 63 (overload groups in descending slot order), methods RenderPassArray, parameter names, members at their offsets, static members, the size, 0x70)
class BSShaderProperty : public NiShadeProperty
{
public:
    class ForEachVisitor;

    // src: PDB 1.10.155 (the destructor, the constructor, members at their offsets, the size, 0x8)
    class RenderPassArray
    {
    public:
        RenderPassArray();
        ~RenderPassArray();

        BSRenderPass* pPassList;
    };

    BSShaderProperty();
    void SetTexCoordOffset(const NiPoint2& aOffset);

    virtual ~BSShaderProperty();
    virtual BSShaderProperty::RenderPassArray* GetRenderPasses(BSGeometry*, unsigned int, BSShaderAccumulator*) = 0;
    virtual BSShaderProperty::RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual BSShaderProperty::RenderPassArray* GetRenderPasses_LocalMap(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry*);
    virtual unsigned short GetNumberofPasses(BSGeometry* apGeom);
    virtual BSRenderPass* GetRenderDepthPass(BSGeometry*);
    virtual bool CanMerge(const BSShaderProperty* apProp) const;
    virtual void SetMaterialAlpha(float);
    virtual float QMaterialAlpha() const;
    virtual const BSFixedString& GetRootName() const;
    virtual int ForEachTexture(BSShaderProperty::ForEachVisitor&);
    virtual int QShader() const;
    virtual void ClearUnusedMaterialValues();
    virtual BSShaderProperty* ClarifyShader(BSGeometry*, bool, bool);
    virtual NiTexture* GetBaseTexture() const;
    virtual BSShaderProperty::RenderPassArray* GetWaterFogPassList(BSGeometry*);
    virtual bool AcceptsEffectData() const;
    virtual void PrecacheTextures();
    virtual unsigned int DetermineUtilityShaderDecl() const;
    virtual unsigned int GetMaterialType() const;
    virtual void DoClearRenderPasses();

    static const NiRTTI ms_RTTI;
    static BSFadeNode* pIsolateFadeNode;
    static float fDepthBiasUnit;
    static const int CLEAR_RENDER_PASS_STATE;

    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    BSShaderProperty::RenderPassArray kRenderPassList;
    BSShaderProperty::RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    BSNonReentrantSpinLock ClearRenderPassesLock;
};

// src: PC_PDB_2019 0x1409c0fd0 (method and parameter name)
inline void BSShaderProperty::SetTexCoordOffset(const NiPoint2& aOffset)
{
    if (DAT_145c08fd8 == pMaterial->kTexCoordOffset[0].x &&
        DAT_145c08fdc == pMaterial->kTexCoordOffset[0].y &&
        DAT_145c08fd8 == pMaterial->kTexCoordOffset[1].x &&
        DAT_145c08fdc == pMaterial->kTexCoordOffset[1].y &&
        (aOffset.x != DAT_145c08fd8 || aOffset.y != DAT_145c08fdc))
    {
        iLastRenderPassState = 0x7fffffff;
    }
    pMaterial->kTexCoordOffset[0] = aOffset;
    pMaterial->kTexCoordOffset[1] = aOffset;
}

namespace
{
    void UpdateCurrentToAllowed(BSShaderProperty** apShaderPropertiesA, float* apYCoordsA, NiPoint2* apMaxDistancesA, const NiPoint2* apTargetTexCoordsA, bool* apHitTargetA, unsigned int auiNumToUpdate)
    {
        for (unsigned int uiIndex = 0; uiIndex < auiNumToUpdate; ++uiIndex)
        {
            NiPoint2 val = apShaderPropertiesA[uiIndex]->pMaterial->kTexCoordOffset[DAT_146721cc4];
            float fDeltaX = apTargetTexCoordsA[uiIndex].x - val.x;  // Q14: float delta x, kept for the bytes (the PDB lists no such local)
            float fDeltaY = fEyeUpDownOffsetAtNeutralTexCoords.uValue.f + apTargetTexCoordsA[uiIndex].y - val.y;  // Q14: float delta y, kept for the bytes (the PDB lists no such local)
            float fAbsDeltaX = fabsf(fDeltaX);
            float fAbsDeltaY = fabsf(fDeltaY);  // Q14: float fabs(delta y), kept for the bytes (the PDB lists no such local)
            if (fAbsDeltaX <= apMaxDistancesA[uiIndex].x && fAbsDeltaY <= apMaxDistancesA[uiIndex].y)
            {
                NiPoint2 offsetPoint(apTargetTexCoordsA[uiIndex].x, fEyeUpDownOffsetAtNeutralTexCoords.uValue.f + apTargetTexCoordsA[uiIndex].y);  // Q14: the inside point passed to SetTexCoordOffset, kept for the bytes (the PDB lists no such local)
                apShaderPropertiesA[uiIndex]->SetTexCoordOffset(offsetPoint);
                apYCoordsA[uiIndex] = offsetPoint.y;
                apHitTargetA[uiIndex] = true;
            }
            else
            {
                float fScaleX = apMaxDistancesA[uiIndex].x / fAbsDeltaX;
                float fScaleY = apMaxDistancesA[uiIndex].y / fAbsDeltaY;
                float fScale = fScaleX < fScaleY ? fScaleX : fScaleY;  // Q14: float clamp scale, kept for the bytes (the PDB lists no such local)
                NiPoint2 clamped;  // Q14: the clamped point, kept for the bytes (the PDB lists no such local)
                clamped.y = val.y + fScale * fDeltaY;
                clamped.x = val.x + fScale * fDeltaX;
                apShaderPropertiesA[uiIndex]->SetTexCoordOffset(clamped);
                apYCoordsA[uiIndex] = clamped.y;
                apHitTargetA[uiIndex] = false;
            }
        }
    }
}
}   // namespace f4m_1409becb0

// @f4 0x1409beee0
namespace f4m_1409beee0 {
extern uint32_t FUN_141b12cf0();
extern float DAT_145a5d360[16];
extern float DAT_145a5d320[16];
extern float DAT_1437331e8;
extern float DAT_1437331d0;
extern float DAT_1437331b8;

struct NiPoint2 {
    float x;
    float y;
};

// src: reasoned (computes next eye saccade coordinate using fEyeLeftRightMaximumSaccadeCoordOffset,
// fEyeDownMaximumSaccadeCoordOffset, and fEyeUpMaximumSaccadeCoordOffset)
void ComputeEyeSaccadeCoord(const NiPoint2& currentCoord, NiPoint2& outCoord) {
    NiPoint2 result;
    result.x = DAT_145a5d360[FUN_141b12cf0() % 16];
    result.y = DAT_145a5d320[FUN_141b12cf0() % 16];

    if (fabsf(currentCoord.x) > DAT_1437331e8) {
        if (currentCoord.x > 0.0f) {
            result.x = currentCoord.x - result.x;
        } else {
            result.x += currentCoord.x;
        }
    } else {
        if (FUN_141b12cf0() >= 0x7FFFFFFFu) {
            result.x = -result.x;
        }
        result.x += currentCoord.x;
    }

    if (currentCoord.y < DAT_1437331d0) {
        if (result.y > 0.0f) {
            result.y += currentCoord.y;
        } else {
            result.y = currentCoord.y - result.y;
        }
    } else if (currentCoord.y > DAT_1437331b8) {
        if (result.y > 0.0f) {
            result.y = currentCoord.y - result.y;
        } else {
            result.y += currentCoord.y;
        }
    } else {
        result.y += currentCoord.y;
    }

    outCoord = result;
}
}   // namespace f4m_1409beee0

// @f4 0x1409beff0
namespace f4m_1409beff0 {
// Eye texture coordinate limits and the timers of the discomfort state.  src: PDB 1.10.155
extern float DAT_143733080;   // fEyeLeftRightMaximumTexCoordOffset
extern float DAT_143733068;   // fEyeDownMaximumTexCoordOffset
extern float DAT_143733050;   // fEyeUpMaximumTexCoordOffset
extern float DAT_1437330c8;   // fEyeUpDownOffsetAtNeutralTexCoords
extern float DAT_143733248;   // fEyeTrackTimeToDiscomfort
extern float DAT_143733260;   // fEyeTrackTimeToRestAfterDiscomfort

// Target texture coordinate pair in eye space.  src: PDB 1.10.155
struct NiPoint2
{
    float x;
    float y;
};

namespace
{
// Grows the time-at-extents timer of every tracked eye that reached the target
// extents, sets the discomfort bit once the eye stayed at the left/right/down/up
// limit for the discomfort time, and clears it again after the eye rested in the
// neutral position for the rest time.  src: PDB 1.10.155
void UpdateExtentsDiscomfort(const NiPoint2* apTargetTexCoordsA, const bool* apReachedTargetA, float afTime,
                             unsigned short* apEyeTrackingStateA, float* apTimeAtExtentsA,
                             unsigned int auicurrentNumberTracking)
{
    if (auicurrentNumberTracking == 0)
        return;

    float* pTimeAtExtents = apTimeAtExtentsA;
    const float* pEyeCoordY = &apTargetTexCoordsA->y;
    unsigned __int64 remaining = auicurrentNumberTracking;
    do
    {
        if (*apReachedTargetA)
        {
            if ((*apEyeTrackingStateA & 0x200) == 0)
            {
                if (fabsf(*(pEyeCoordY - 1)) == DAT_143733080 || *pEyeCoordY == DAT_143733068
                    || *pEyeCoordY == DAT_143733050)
                {
                    float timeAtExtents = afTime + *pTimeAtExtents;
                    if (timeAtExtents >= DAT_143733248)
                    {
                        *apEyeTrackingStateA |= 0x200;
                        *pTimeAtExtents = 0.0f;
                    }
                    else
                    {
                        *pTimeAtExtents = timeAtExtents;
                    }
                }
                else
                {
                    *pTimeAtExtents = 0.0f;
                }
            }
            else if (*(pEyeCoordY - 1) == 0.0f && DAT_1437330c8 == *pEyeCoordY)
            {
                float timeAtExtents = afTime + *pTimeAtExtents;
                if (timeAtExtents >= DAT_143733260)
                {
                    *pTimeAtExtents = 0.0f;
                    *apEyeTrackingStateA &= ~0x200;
                }
                else
                {
                    *pTimeAtExtents = timeAtExtents;
                }
            }
        }
        else
        {
            *pTimeAtExtents = 0.0f;
        }

        ++apReachedTargetA;
        pEyeCoordY += 2;
        ++apEyeTrackingStateA;
        ++pTimeAtExtents;
    } while (--remaining != 0);
}
} // namespace
}   // namespace f4m_1409beff0
