// src/f4staging/f4blk_1427c0000_e_f5_mnipoint3math-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x1427ce4e0
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1427ce4e0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern void FUN_140021bd0(void* apPtr); // operator delete[]

class BSGeometry;
class BSLight;
class BSRenderPass;
class BSShaderProperty;
class ShadowSceneNode;

// The per-thread memory context of the allocator.
extern __declspec(thread) unsigned int DAT_146a8c9c0;

// Tags allocations made in its scope.
struct MemoryContextScope {
    unsigned int uiPrevious;
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

namespace BSGraphics {
class Renderer {
public:
    void CleanupCommandBuffer(char* apBuffer);
};
}

class BSShader {
};

class BSUtilityShader : public BSShader {
public:
    void* CreateCommandBuffer(BSRenderPass* apCurrentPass);
};

struct NiTransform {
    float m_Rotate[12];
    NiPoint3 m_Translate;
    float m_fScale;
};

struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiRefObject {
public:
    bool GetFlag(unsigned int auiBit) const { return ((m_uFlags >> auiBit) & 1) != 0; }

    unsigned char objectData[0x70 - 0x10];
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    unsigned char boundData[0x108 - 0xc0];
    unsigned __int64 m_uFlags;
};

class NiAlphaProperty {
public:
    bool GetAlphaBlending() const { return (m_uFlags & 1) != 0; }
    bool GetAlphaTesting() const { return ((m_uFlags >> 9) & 1) != 0; }
    unsigned int GetSrcBlendMode() const { return m_uFlags & 0x1e; }
    unsigned int GetDestBlendMode() const { return m_uFlags & 0x1e0; }

    unsigned char propertyData[0x28];
    unsigned short m_uFlags;
    unsigned char m_ucAlphaTestRef;
};

class BSShaderPropertyLightData {
public:
    unsigned int CreateActiveLightList(BSLight** const apLights, unsigned int auiLightArraySize, ShadowSceneNode* apSSN, bool abShadowDir);

    unsigned int uiLightListFence;
    unsigned int uiShadowAccumFlags;
    unsigned int uiLightListChanged;
};

class BSFadeNode : public NiAVObject {
public:
    unsigned char nodeData[0x11c - 0x110];
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
    unsigned char fadeData[0x140 - 0x120];
    BSShaderPropertyLightData kLightData;
    unsigned char lightList[0x1a0 - 0x14c];
    float fCurrentFade;
    float fCurrentDecalFade;
    float fBoundRadius;
    float fTimeSinceUpdate;
    int iFrameCounter;
    float fPreviousMaxA;
    float fCurrentShaderLODLevel;
    float fPreviousShaderLODLevel;
};

class BSLightingShaderMaterialBase {
public:
    unsigned char materialData[0x80];
    float fMaterialAlpha;
};

class BSEffectShaderData {
public:
    unsigned char effectData[0x20];
    void* spEnvironmentTexture;
    unsigned char colorData[0x74 - 0x28];
    unsigned int uiBlendMode;
    unsigned char clampData[0x7d - 0x78];
    bool bFalloff;
    bool bFalloffColor;
    bool bGrayscaleToPaletteAlpha;
    bool bSoft;
    bool bNoAlphaTest;
    bool bGrayscaleToPaletteColor;
};

class BSGeometry : public NiAVObject {
public:
    NiAlphaProperty* GetAlphaProperty() const { return spProperties[0]; }

    unsigned char geometryData[0x130 - 0x110];
    NiAlphaProperty* spProperties[2];
};

class NiCamera : public NiAVObject {
};

class BSRenderPass {
public:
    void SetLights(unsigned char aucNumLights, BSLight** appSceneLights);

    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    unsigned char passData[0x30 - 0x20];
    BSLight** ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint;
    unsigned char ucExtraParam;
    unsigned char ucLODMode;
    unsigned char ucPad;
    unsigned char ucNumLights;
};

class BSShaderAccumulator {
public:
    unsigned char accumulatorData[0x10];
    NiCamera* m_pkCamera;
    unsigned char sortData[0xb0 - 0x18];
    bool b1stPerson;
    unsigned char batchData[0x558 - 0xb1];
    ShadowSceneNode* pActiveShadowSceneNode;
};

class BSShaderProperty : public NiRefObject {
public:
    class RenderPassArray {
    public:
        void Clear();
        void ClearAfter(BSRenderPass* apStart);
        BSRenderPass* Replace(BSRenderPass* apPass, BSShader* apShader, BSShaderProperty* apShaderProperty, BSGeometry* apGeometry,
                              unsigned int auiPassEnum);

        BSRenderPass* pPassList;
    };
    // src: modding community (the NIF shader flag names, by bit)
    enum EShaderPropertyFlag {
        BSSP_SPECULAR = 0,
        BSSP_SKINNED = 1,
        BSSP_TEMP_REFRACTION = 2,
        BSSP_GREYSCALE_TO_PALETTE_COLOR = 4,
        BSSP_ENVIRONMENT_MAPPING = 7,
        BSSP_FACE = 10,
        BSSP_MODEL_SPACE_NORMALS = 12,
        BSSP_LANDSCAPE = 14,
        BSSP_REFRACTION = 15,
        BSSP_EYE_ENVIRONMENT_MAPPING = 17,
        BSSP_HAIR = 18,
        BSSP_SCREENDOOR_ALPHA_FADE = 19,
        BSSP_LOCALMAP_HIDE_SECRET = 20,
        BSSP_SKIN_TINT = 21,
        BSSP_PROJECTED_UV = 23,
        BSSP_DECAL = 26,
        BSSP_DYNAMIC_DECAL = 27,
        BSSP_LOD_LANDSCAPE = 33,
        BSSP_LOD_OBJECTS = 34,
        BSSP_NO_FADE = 35,
        BSSP_VERTEX_COLORS = 37,
        BSSP_GLOW_MAP = 38,
        BSSP_NO_LOD_LAND_BLEND = 46,
        BSSP_WEAPON_BLOOD = 49,
        BSSP_ANISOTROPIC_LIGHTING = 53,
        BSSP_MENU_SCREEN = 55,
        BSSP_MULTI_LAYER_PARALLAX = 56,
        BSSP_PIPBOY_SCREEN = 60,
        BSSP_TREE_ANIM = 61
    };

    virtual void GetRTTI() const;
    virtual void IsNode() const;
    virtual void IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody() const;
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LinkObject();
    virtual void unresolved_vfunc_28();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void GetBlockAllocationSize() const;
    virtual void PostLinkObject();
    virtual void GetStreamableRTTI() const;
    virtual void SetGroup();
    virtual void GetGroup() const;
    virtual void IsNiControllerManager();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void Update();
    virtual void SetupGeometry();
    virtual RenderPassArray* GetRenderPasses(BSGeometry* apGeom, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator);
    virtual RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual RenderPassArray* GetRenderPasses_LocalMap(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry*);
    virtual unsigned short GetNumberofPasses(BSGeometry* apGeom);
    virtual BSRenderPass* GetRenderDepthPass(BSGeometry*);
    virtual bool CanMerge(const BSShaderProperty* apProp);
    virtual void SetMaterialAlpha(float);
    virtual float QMaterialAlpha() const;
    virtual void GetRootName() const;
    virtual int ForEachTexture();
    virtual int QShader() const;
    virtual void ClearUnusedMaterialValues();
    virtual BSShaderProperty* ClarifyShader(BSGeometry*, bool, bool);
    virtual void GetBaseTexture() const;
    virtual void unresolved_vfunc_58();
    virtual bool AcceptsEffectData() const;
    virtual void unresolved_vfunc_60();
    virtual unsigned int DetermineUtilityShaderDecl() const;

    BSShaderPropertyLightData* GetLightData() { return pFadeNode ? &pFadeNode->kLightData : 0; }
    static int MakePassState(unsigned int auiShadowAccumFlags, unsigned int auiRenderMode) { return (auiRenderMode << 8) | auiShadowAccumFlags; }

protected:
    static bool ProcessFadingLODFeature(float afCurrentLod, float afPreviousLOD, float afFadeStart, float afFadeEnd, float& afFadeAmount,
                                        int& aiLastRenderPassState);
    static bool ProcessFadingLODFeature(float afCurrentLod, float afFadeStart, float afFadeEnd, float& afFadeAmount);

public:
    unsigned char propertyData[0x28 - 0x10];
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSLightingShaderMaterialBase* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    unsigned int ClearRenderPassesLock;
};

static inline bool TestFlag(unsigned __int64 aulFlags, BSShaderProperty::EShaderPropertyFlag aeFlag)
{
    return (aulFlags & (1ui64 << aeFlag)) != 0;
}

static inline unsigned __int64 FlagMask(BSShaderProperty::EShaderPropertyFlag aeFlag)
{
    return 1ui64 << aeFlag;
}

extern BSGraphics::Renderer DAT_1461e0900;
// The lighting, effect and utility shaders.
extern BSShader* DAT_146733100;
extern BSShader* DAT_146732ca8;
extern BSUtilityShader* DAT_1467331b0;
// The fade node of the land LOD.
extern BSFadeNode* DAT_146721a28;
extern bool DAT_146721bc4;
extern bool DAT_146721bc5;
extern bool DAT_1438caef0;
// Shader LOD levels where the specular and the decal fade start and end.
extern float DAT_1438c4c00;
extern float DAT_1438c4c04;
extern float DAT_1438c4c10;
extern float DAT_1438c4c14;

class BSLightingShaderProperty : public BSShaderProperty {
public:
    void GetRenderPasses_Forward(BSGeometry* apGeom, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator);

    float kProjectedUVParams[4];
    float kProjectedUVColor[4];
    RenderPassArray kDepthMapRenderPassListA[3];
    BSRenderPass* pDepthRenderPass;
    RenderPassArray kForwardPassList;
    void* pEmitColor;
    void* rootName;
    float fEmitColorScale;
    float fForcedDarkness;
    float fSpecularLODFade;
    float fEnvmapLODFade;
    unsigned int uiBaseTechniqueID;
    unsigned int ClearCommandBufferCount;
    unsigned short usDebugTintIndex;
    unsigned short uiStencilRef;
};

// src: PC_PDB_2019 0x1427ce4e0
void BSLightingShaderProperty::GetRenderPasses_Forward(BSGeometry* apGeom, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator)
{
    MemoryContextScope kMemoryContext(0x1c);
    if (auiRenderMode == 0x17)
        return;
    unsigned __int64 ulLocalFlags = ulFlags;
    if ((ulLocalFlags & (FlagMask(BSSP_TEMP_REFRACTION) | FlagMask(BSSP_REFRACTION))))
        return;

    unsigned int uiLODChanged = 0;
    unsigned char ucLODMode = 3;
    float fFade = 1.0f;
    if (!apAccumulator->b1stPerson) {
        fFade = pFadeNode->fCurrentFade;
        if (apGeom->GetFlag(12)) {
            uiLODChanged = pFadeNode->GetFlag(31);
            ucLODMode = pFadeNode->ucCurrentMeshLODLevel;
        }
        float fCurrentLOD = pFadeNode->fCurrentShaderLODLevel;
        float fPreviousLOD = pFadeNode->fPreviousShaderLODLevel;
        if ((ulLocalFlags & FlagMask(BSSP_SPECULAR)) &&
            !ProcessFadingLODFeature(fCurrentLOD, fPreviousLOD, DAT_1438c4c00, DAT_1438c4c04, fSpecularLODFade, iLastRenderPassState))
            ulLocalFlags &= ~FlagMask(BSSP_SPECULAR);
        if (((ulLocalFlags & (FlagMask(BSSP_DECAL) | FlagMask(BSSP_DYNAMIC_DECAL)))) && !(ulLocalFlags & FlagMask(BSSP_NO_FADE))) {
            if (pFadeNode == DAT_146721a28) {
                float fDistance = (apGeom->m_kWorldBound.m_kCenter - apAccumulator->m_pkCamera->m_kWorld.m_Translate).Length() -
                                  apGeom->m_kWorldBound.m_fRadius;
                fDistance *= 1.0f / 30000.0f;
                if (fDistance > 1.0f)
                    fDistance = 1.0f;
                else if (fDistance < 0.0f)
                    fDistance = 0.0f;
                float fdecalFade = 1.0f;
                if (!ProcessFadingLODFeature(fDistance, DAT_1438c4c10, DAT_1438c4c14, fdecalFade))
                    fFade = 0.0f;
                else
                    fFade *= fdecalFade;
            } else {
                float fdecalFade;
                if (!ProcessFadingLODFeature(fCurrentLOD, fPreviousLOD, DAT_1438c4c10, DAT_1438c4c14, fdecalFade, iLastRenderPassState))
                    fFade = 0.0f;
                else
                    fFade *= fdecalFade;
            }
        }
    }

    float fNewAlpha = fFade * pMaterial->fMaterialAlpha;
    bool bNewTransparent = fNewAlpha < 1.0f;
    iLastRenderPassState = (bNewTransparent ^ (fAlpha < 1.0f)) ? 0x7fffffff : iLastRenderPassState;
    fAlpha = fNewAlpha;

    unsigned int uiShadowAccumFlags = GetLightData() ? GetLightData()->uiShadowAccumFlags : 0;
    unsigned int uiPassFlags = GetLightData() ? GetLightData()->uiShadowAccumFlags : 0;
    int iPassState = MakePassState(uiPassFlags, auiRenderMode);
    unsigned int uiLightListChanged = GetLightData() ? GetLightData()->uiLightListChanged >= uiLastAccumTime : 0;
    if ((iLastRenderPassState ^ iPassState) | uiLightListChanged | uiShadowAccumFlags | uiLODChanged) {
        RenderPassArray* pForwardPasses = &kForwardPassList;
        bool bDraw = !(TestFlag(ulLocalFlags, BSSP_LOCALMAP_HIDE_SECRET) && !DAT_146721bc5);
        if (fNewAlpha == 0.0f || !bDraw) {
            pForwardPasses->Clear();
            return;
        }

        NiAlphaProperty* pAlpha = apGeom->GetAlphaProperty();
        bool bOneBlend = pAlpha && (pAlpha->GetSrcBlendMode() == 0 || pAlpha->GetDestBlendMode() == 0);
        if (((ulLocalFlags & (FlagMask(BSSP_DECAL) | FlagMask(BSSP_DYNAMIC_DECAL)))) &&
            (!bOneBlend || (ulLocalFlags & FlagMask(BSSP_WEAPON_BLOOD))) && ((pAlpha && pAlpha->GetAlphaBlending()) || fNewAlpha < 1.0f)) {
            pForwardPasses->Clear();
            return;
        }

        bool bAlpha = bNewTransparent || (pAlpha && pAlpha->GetAlphaBlending());
        bool bShadowDir = !DAT_146721bc4 && auiRenderMode == 0x18;
        bool bDepthPass = false;

        BSRenderPass* pPass = pForwardPasses->Replace(pForwardPasses->pPassList, DAT_146733100, this, apGeom, 0);
        BSRenderPass* pNext = pPass->pNext;
        pPass->ucLODMode = ucLODMode;

        BSLight* pplights[16];
        unsigned int uiNumLights = 0;
        if (GetLightData())
            uiNumLights = GetLightData()->CreateActiveLightList(pplights, 16, apAccumulator->pActiveShadowSceneNode, bShadowDir);
        pPass->SetLights(static_cast<unsigned char>(uiNumLights), pplights);

        if (bAlpha) {
            pPass->eAccumulationHint = 1;
            if (fFade < 1.0f) {
                if ((ulLocalFlags & FlagMask(BSSP_SCREENDOOR_ALPHA_FADE))) {
                    pPass->eAccumulationHint = 10;
                } else {
                    pPass->eAccumulationHint = 9;
                    bDepthPass = !(pAlpha && pAlpha->GetAlphaBlending());
                }
            }
        } else if ((ulLocalFlags & (FlagMask(BSSP_LOD_LANDSCAPE) | FlagMask(BSSP_LOD_OBJECTS)))) {
            pPass->eAccumulationHint = (ulLocalFlags & FlagMask(BSSP_LOD_LANDSCAPE)) ? 7 : 8;
        } else {
            pPass->eAccumulationHint = (ulLocalFlags & FlagMask(BSSP_TREE_ANIM)) ? 11 : 17;
        }

        unsigned int uiTechnique = 0;
        if ((ulLocalFlags & FlagMask(BSSP_VERTEX_COLORS)))
            uiTechnique = 1;
        if ((ulLocalFlags & FlagMask(BSSP_SKINNED)))
            uiTechnique |= 2;
        if ((ulLocalFlags & FlagMask(BSSP_MODEL_SPACE_NORMALS)))
            uiTechnique |= 4;
        if ((ulLocalFlags & FlagMask(BSSP_PROJECTED_UV)))
            uiTechnique |= 8;
        if ((ulLocalFlags & FlagMask(BSSP_ANISOTROPIC_LIGHTING)))
            uiTechnique |= 0x10;
        if ((ulLocalFlags & FlagMask(BSSP_PIPBOY_SCREEN)))
            uiTechnique |= 0x20;
        if ((ulLocalFlags & FlagMask(BSSP_MENU_SCREEN)))
            uiTechnique |= 0x80;
        if ((ulLocalFlags & FlagMask(BSSP_GREYSCALE_TO_PALETTE_COLOR)) && !(ulLocalFlags & FlagMask(BSSP_FACE)) &&
            !(ulLocalFlags & FlagMask(BSSP_SKIN_TINT)))
            uiTechnique |= 0x40;
        unsigned int uiLightingType = 0;
        if (!DAT_1438caef0) {
            if ((ulLocalFlags & FlagMask(BSSP_ENVIRONMENT_MAPPING)))
                uiLightingType = 1;
            if ((ulLocalFlags & FlagMask(BSSP_GLOW_MAP)))
                uiLightingType = 2;
            if ((ulLocalFlags & FlagMask(BSSP_FACE)))
                uiLightingType = 4;
            if ((ulLocalFlags & FlagMask(BSSP_SKIN_TINT)))
                uiLightingType = 5;
            if ((ulLocalFlags & FlagMask(BSSP_HAIR)))
                uiLightingType = 6;
            if ((ulLocalFlags & FlagMask(BSSP_LANDSCAPE)))
                uiLightingType = 8;
            if ((ulLocalFlags & FlagMask(BSSP_NO_LOD_LAND_BLEND)))
                uiLightingType = 19;
            if ((ulLocalFlags & FlagMask(BSSP_LOD_LANDSCAPE)))
                uiLightingType = 18;
            if ((ulLocalFlags & FlagMask(BSSP_LOD_OBJECTS)))
                uiLightingType = 13;
            if ((ulLocalFlags & FlagMask(BSSP_MULTI_LAYER_PARALLAX)))
                uiLightingType = 11;
            if ((ulLocalFlags & FlagMask(BSSP_TREE_ANIM)))
                uiLightingType = 12;
            if ((ulLocalFlags & FlagMask(BSSP_PROJECTED_UV)))
                uiLightingType = 14;
            if ((ulLocalFlags & FlagMask(BSSP_EYE_ENVIRONMENT_MAPPING)))
                uiLightingType = 16;
        }
        pPass->ucExtraParam = 0;
        pPass->uiPassEnum = (uiLightingType << 8) | uiTechnique;

        if (apGeom->GetFlag(12) && pFadeNode->cMeshLODFadingLevel != 2) {
            unsigned char ucFadeLODMode = pFadeNode->ucCurrentMeshLODLevel | 0x80;
            for (BSRenderPass* pCurrent = pForwardPasses->pPassList; pCurrent; pCurrent = pCurrent->pNext) {
                if (pCurrent->eAccumulationHint == 10 || pCurrent->pShader != DAT_146733100)
                    break;
                pPass = pForwardPasses->Replace(pNext, DAT_146733100, this, pCurrent->pGeometry, pCurrent->uiPassEnum);
                pNext = pPass->pNext;
                pPass->SetLights(pCurrent->ucNumLights, pCurrent->ppSceneLights);
                pPass->ucExtraParam = pCurrent->ucExtraParam;
                pPass->eAccumulationHint = 10;
                pPass->ucLODMode = ucFadeLODMode;
            }
        }

        if (bDepthPass) {
            unsigned int uiDepthTechnique = DetermineUtilityShaderDecl() | 0x2000;
            if (pAlpha && pAlpha->GetAlphaTesting())
                uiDepthTechnique |= 0x80;
            pPass = pForwardPasses->Replace(pNext, DAT_1467331b0, this, apGeom, uiDepthTechnique);
            pPass->SetLights(0, 0);
            pPass->eAccumulationHint = 5;
            if (pPass->pCommandBuffer) {
                DAT_1461e0900.CleanupCommandBuffer(pPass->pCommandBuffer);
                FUN_140021bd0(pPass->pCommandBuffer);
            }
            pPass->pCommandBuffer = static_cast<char*>(DAT_1467331b0->CreateCommandBuffer(pPass));
            pPass->eAccumulationHint = 16;
            pNext = pPass->pNext;
        }

        BSEffectShaderData* pEffect = pEffectData;
        // Q14: the trim of the list is written in both arms of the effect-data test. The two calls merge after
        // register allocation, but the extra use of the pass list gives it the original's register (r15) with its
        // address formed before the draw test; with one shared call the registers rotate or the lea sinks.
        if (pEffect) {
            if (!(ulLocalFlags & FlagMask(BSSP_EYE_ENVIRONMENT_MAPPING))) {
                unsigned int uiEffectTechnique = 0x204;
                if (ulLocalFlags & FlagMask(BSSP_VERTEX_COLORS))
                    uiEffectTechnique = 0x205;
                if ((ulLocalFlags & FlagMask(BSSP_SKINNED)))
                    uiEffectTechnique |= 2;
                if (!(ulLocalFlags & FlagMask(BSSP_MODEL_SPACE_NORMALS)))
                    uiEffectTechnique |= 0x800000;
                if (pEffect->bFalloff)
                    uiEffectTechnique |= 0x2000;
                if (pEffect->bFalloffColor)
                    uiEffectTechnique |= 0x4000;
                if (pEffect->bGrayscaleToPaletteAlpha)
                    uiEffectTechnique |= 0x8000;
                if (pEffect->bSoft)
                    uiEffectTechnique |= 0x800;
                if (!pEffect->bNoAlphaTest && pAlpha && pAlpha->GetAlphaTesting())
                    uiEffectTechnique |= 0x20000;
                if (pEffect->bGrayscaleToPaletteColor)
                    uiEffectTechnique |= 0x400;
                if (pEffect->uiBlendMode == 0)
                    uiEffectTechnique |= 0x20;
                pPass = pForwardPasses->Replace(pNext, DAT_146732ca8, this, apGeom, uiEffectTechnique);
                pNext = pPass->pNext;
                pPass->eAccumulationHint = fFade < 1.0f ? 1 : 3;
                pPass->SetLights(0, 0);
                if (pEffect->spEnvironmentTexture) {
                    for (BSRenderPass* pCurrent = pForwardPasses->pPassList; pCurrent; pCurrent = pCurrent->pNext) {
                        switch (pCurrent->eAccumulationHint) {
                        case 0:
                        case 3:
                        case 17:
                            pCurrent->eAccumulationHint = 18;
                            break;
                        }
                    }
                    unsigned int uiMaskTechnique = 0x102082;
                    if (ulLocalFlags & FlagMask(BSSP_VERTEX_COLORS))
                        uiMaskTechnique = 0x102083;
                    if ((ulLocalFlags & FlagMask(BSSP_SKINNED)))
                        uiMaskTechnique |= 4;
                    if (!(ulLocalFlags & FlagMask(BSSP_MODEL_SPACE_NORMALS)))
                        uiMaskTechnique |= 0x18;
                    pPass = pForwardPasses->Replace(pNext, DAT_1467331b0, this, apGeom, uiMaskTechnique);
                    pPass->eAccumulationHint = 16;
                    pPass->SetLights(0, 0);
                    if (pPass->pCommandBuffer) {
                        DAT_1461e0900.CleanupCommandBuffer(pPass->pCommandBuffer);
                        FUN_140021bd0(pPass->pCommandBuffer);
                    }
                    pPass->pCommandBuffer = static_cast<char*>(DAT_1467331b0->CreateCommandBuffer(pPass));
                }
            }
            pForwardPasses->ClearAfter(pPass);
        } else {
            pForwardPasses->ClearAfter(pPass);
        }
        iLastRenderPassState = MakePassState(GetLightData() ? GetLightData()->uiShadowAccumFlags : 0, auiRenderMode);
    }
}
}   // namespace f4m_1427ce4e0
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
