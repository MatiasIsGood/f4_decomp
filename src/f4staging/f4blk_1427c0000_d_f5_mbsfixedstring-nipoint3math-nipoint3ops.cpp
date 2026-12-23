// src/f4staging/f4blk_1427c0000_d_f5_mbsfixedstring-nipoint3math-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <new>

// @f4 0x1427cd790
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1427cd790 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern void FUN_140021bd0(void* apPtr); // operator delete[]

class BSGeometry;
class BSLight;
class BSRenderPass;
class BSShaderProperty;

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

class BSDFPrePassShader : public BSShader {
public:
    void* CreateCommandBuffer(BSRenderPass* apCurrentPass);
};

class NiExtraData;
class NiRTTI;
class NiParticles;
class BSMergeInstancedTriShape;
class NiObjectNET : public NiRefObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
};

struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET {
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

class BSFadeNode : public NiAVObject {
public:
    unsigned char nodeData[0x11c - 0x110];
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
    unsigned char fadeData[0x1a0 - 0x120];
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
    bool bAlphaBlend;
};

class BSGeometry : public NiAVObject {
public:
    virtual const NiRTTI* GetRTTI() const;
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
    virtual NiParticles* IsParticlesGeom();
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void unresolved_vfunc_44();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual void GetSegmentData() const;
    virtual void SetSegmentData();
    virtual void GetRenderableTris();
    virtual void GetRenderableTrisForLOD();
    virtual BSMergeInstancedTriShape* IsBSMergeInstancedTriShape();
    unsigned __int64 GetVertexDesc() const;
    NiAlphaProperty* GetAlphaProperty() const { return spProperties[0]; }

    unsigned char geometryData[0x130 - 0x110];
    NiAlphaProperty* spProperties[2];
    unsigned char vertexData[0x158 - 0x140];
    unsigned char ucType;
    unsigned char renderData[7];
    unsigned int uiNumTriangles;
};

class BSMergeInstancedTriShape : public BSGeometry {
public:
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;
};

class BSMeshLODTriShape : public BSGeometry {
public:
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;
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
    bool b1stPerson;
    unsigned char ucNumLights;
};

class BSShaderAccumulator {
public:
    unsigned char accumulatorData[0x10];
    NiCamera* m_pkCamera;
    unsigned char sortData[0xb0 - 0x18];
    bool b1stPerson;
    bool bDepthPrePass;
};

class BSShaderProperty : public NiRefObject {
public:
    class RenderPassArray {
    public:
        BSRenderPass* Add(BSShader*, BSShaderProperty*, BSGeometry*, unsigned int, unsigned char = 0,
                          BSLight* = 0, BSLight* = 0, BSLight* = 0, BSLight* = 0);
        void Clear();
        void ClearAfter(BSRenderPass* apStart);
        BSRenderPass* Replace(BSRenderPass* apPass, BSShader* apShader, BSShaderProperty* apShaderProperty, BSGeometry* apGeometry,
                              unsigned int auiPassEnum);

        BSRenderPass* pPassList;
    };
    enum EShaderPropertyFlag {
        BSSP_SPECULAR = 0,
        BSSP_SKINNED = 1,
        BSSP_TEMP_REFRACTION = 2,
        BSSP_GREYSCALE_TO_PALETTE_COLOR = 4,
        BSSP_ENVIRONMENT_MAPPING = 7,
        BSSP_FACE = 10,
        BSSP_MODEL_SPACE_NORMALS = 12,
        BSSP_NON_PROJECTIVE_SHADOWS = 13,
        BSSP_LANDSCAPE = 14,
        BSSP_REFRACTION = 15,
        BSSP_REFRACTION_FALLOFF = 16,
        BSSP_EYE_ENVIRONMENT_MAPPING = 17,
        BSSP_HAIR = 18,
        BSSP_SCREENDOOR_ALPHA_FADE = 19,
        BSSP_LOCALMAP_HIDE_SECRET = 20,
        BSSP_SKIN_TINT = 21,
        BSSP_PROJECTED_UV = 23,
        BSSP_EXTERNAL_EMITTANCE = 25,
        BSSP_DECAL = 26,
        BSSP_DYNAMIC_DECAL = 27,
        BSSP_PARALLAX_OCCLUSION = 28,
        BSSP_LOD_LANDSCAPE = 33,
        BSSP_LOD_OBJECTS = 34,
        BSSP_NO_FADE = 35,
        BSSP_VERTEX_COLORS = 37,
        BSSP_GLOW_MAP = 38,
        BSSP_ADDITIONAL_ALPHA_MASK = 40,
        BSSP_MULTI_INDEX_SNOW = 41,
        BSSP_NO_LOD_LAND_BLEND = 46,
        BSSP_WEAPON_BLOOD = 49,
        BSSP_ANISOTROPIC_LIGHTING = 53,
        BSSP_ENVMAP_LIGHT_FADE = 54,
        BSSP_MENU_SCREEN = 55,
        BSSP_MULTI_LAYER_PARALLAX = 56,
        BSSP_PIPBOY_SCREEN = 60,
        BSSP_TREE_ANIM = 61
    };

    virtual const NiRTTI* GetRTTI() const;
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
extern BSShader* DAT_146732ca8;
extern BSUtilityShader* DAT_1467331b0;
extern BSDFPrePassShader* DAT_146723b88;
extern BSFadeNode* DAT_146721a28;
extern bool DAT_146721bc5, DAT_1438c4e44, DAT_1438c50a7;
extern float DAT_1438c4c10, DAT_1438c4c14, DAT_1438c4cb8, DAT_1438c4cd0;
extern const NiRTTI DAT_146722d90, DAT_1467331c0, DAT_145c0a160, DAT_14609a010;
extern void* DAT_146721d28;
extern unsigned int DAT_146721938;
extern BSFixedString DAT_146721930;
extern void FUN_142c08530();

class BSLightingShaderProperty : public BSShaderProperty {
public:
    virtual RenderPassArray* GetRenderPasses(BSGeometry* apGeom, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator);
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

// src: shared symbol map 0x1427cd790
BSShaderProperty::RenderPassArray* BSLightingShaderProperty::GetRenderPasses(
    BSGeometry* apGeom, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator)
{
    MemoryContextScope kMemoryContext(0x1c);
    if (auiRenderMode == 0x15 || auiRenderMode == 0) {
        GetRenderPasses_Forward(apGeom, auiRenderMode, apAccumulator);
        return &kForwardPassList;
    }
    if (auiRenderMode == 0x18 || auiRenderMode == 0x12) {
        const unsigned __int64 flags = ulFlags;
        const unsigned __int64 decals = FlagMask(BSSP_DECAL) | FlagMask(BSSP_DYNAMIC_DECAL);
        const unsigned __int64 refraction = FlagMask(BSSP_REFRACTION) | FlagMask(BSSP_TEMP_REFRACTION);
        bool draw = !(TestFlag(flags, BSSP_LOCALMAP_HIDE_SECRET) && !DAT_146721bc5 && auiRenderMode != 0x12);
        if (((!pFadeNode->GetFlag(15) && DAT_1438c4e44 && pFadeNode->fCurrentFade <= 0.0f) ||
             QMaterialAlpha() == 0.0f || !draw || fLODFade == 0.0f) && !(flags & decals)) {
            kRenderPassList.Clear();
            return &kRenderPassList;
        }
        NiAlphaProperty* alpha = apGeom->GetAlphaProperty();
        if (alpha && alpha->GetAlphaBlending() && !(flags & decals)) {
            kRenderPassList.Clear();
            return &kRenderPassList;
        }
        RenderPassArray* passes = &kRenderPassList;
        if (!passes->pPassList)
            passes->Add(0, 0, 0, 0);
        BSRenderPass* pass = passes->pPassList;
        BSRenderPass* next = pass->pNext;
        if (TestFlag(flags, BSSP_LOCALMAP_HIDE_SECRET) && auiRenderMode == 0x12) {
            passes->Clear();
            pass = passes->Add(0, this, apGeom, apGeom->uiNumTriangles * 3);
            pass->eAccumulationHint = 25;
            return passes;
        }

        unsigned int lodChanged = 0;
        unsigned char lod = 3;
        float fade = 1.0f;
        if (!apAccumulator->b1stPerson) {
            if (!(flags & decals))
                fade = pFadeNode->fCurrentFade;
            else
                fade = pFadeNode->fCurrentDecalFade;
            if (apGeom->GetFlag(12) && !(flags & decals)) {
                lodChanged = pFadeNode->GetFlag(31);
                lod = pFadeNode->ucCurrentMeshLODLevel;
                if (pass->ucLODMode != lod)
                    lodChanged = 1;
            }
            float current = pFadeNode->fCurrentShaderLODLevel;
            float previous = pFadeNode->fPreviousShaderLODLevel;
            if ((flags & decals) && !(flags & FlagMask(BSSP_NO_FADE))) {
                if (pFadeNode == DAT_146721a28) {
                    float distance = (apGeom->m_kWorldBound.m_kCenter - apAccumulator->m_pkCamera->m_kWorld.m_Translate).Length()
                                     - apGeom->m_kWorldBound.m_fRadius;
                    distance *= 1.0f / 30000.0f;
                    if (distance > 1.0f)
                        distance = 1.0f;
                    else if (distance < 0.0f)
                        distance = 0.0f;
                    float decalFade = 1.0f;
                    if (!ProcessFadingLODFeature(distance, DAT_1438c4c10, DAT_1438c4c14, decalFade))
                        fade = 0.0f;
                    else
                        fade *= decalFade;
                } else {
                    float decalFade;
                    if (!ProcessFadingLODFeature(current, previous, DAT_1438c4c10, DAT_1438c4c14, decalFade, iLastRenderPassState))
                        fade = 0.0f;
                    else
                        fade *= decalFade;
                }
                if (fade == 0.0f) {
                    passes->Clear();
                    return passes;
                }
            }
            if ((flags & refraction) && !(flags & FlagMask(BSSP_NO_FADE))) {
                if (fade > 0.0f)
                    fade = 1.0f;
                if (!ProcessFadingLODFeature(current, previous, DAT_1438c4cb8, DAT_1438c4cd0, fEnvmapLODFade, iLastRenderPassState))
                    return 0;
            }
        }

        float materialAlpha = pMaterial->fMaterialAlpha;
        if (!apGeom->GetAlphaProperty() && materialAlpha >= 1.0f)
            materialAlpha = 1.0f;
        float newAlpha = materialAlpha * fade * fLODFade;
        bool transparent = newAlpha < 1.0f;
        iLastRenderPassState = (newAlpha != fAlpha || (transparent ^ (fAlpha < 1.0f))) ? 0x7fffffff : iLastRenderPassState;
        fAlpha = newAlpha;
        if (pass->pShader == DAT_146723b88 && !lodChanged && iLastRenderPassState != 0x7fffffff)
            return passes;

        iLastRenderPassState = MakePassState(0, auiRenderMode);
        bool useTreeTechnique = GetRTTI() == &DAT_146722d90 &&
                                (!(flags & FlagMask(BSSP_TREE_ANIM)) || !(flags & FlagMask(BSSP_PIPBOY_SCREEN)));
        bool useAlpha = transparent || (alpha && alpha->GetAlphaBlending());
        bool oneBlend = false;
        if (useAlpha && alpha)
            oneBlend = !alpha->GetSrcBlendMode() || !alpha->GetDestBlendMode();

        if (flags & refraction) {
            unsigned int technique = 2;
            if (!(flags & FlagMask(BSSP_MODEL_SPACE_NORMALS))) technique = 0x1a;
            if (flags & FlagMask(BSSP_VERTEX_COLORS)) technique |= 1;
            if (flags & FlagMask(BSSP_SKINNED)) technique |= 4;
            technique |= 0x200;
            if (flags & FlagMask(BSSP_REFRACTION_FALLOFF)) technique |= 0x400;
            if (flags & FlagMask(BSSP_NON_PROJECTIVE_SHADOWS)) technique |= 0x800;
            if (apGeom->IsBSMergeInstancedTriShape()) technique |= 0xa00000;
            pass = passes->Replace(pass, DAT_1467331b0, this, apGeom, technique);
            pass->SetLights(0, 0);
            pass->eAccumulationHint = 5;
            if (pass->pCommandBuffer) {
                DAT_1461e0900.CleanupCommandBuffer(pass->pCommandBuffer);
                FUN_140021bd0(pass->pCommandBuffer);
            }
            pass->pCommandBuffer = static_cast<char*>(DAT_1467331b0->CreateCommandBuffer(pass));
            next = pass->pNext;
        } else {
            if (apAccumulator->b1stPerson && !(flags & decals)) {
                unsigned int depth = 2;
                if (flags & FlagMask(BSSP_VERTEX_COLORS)) depth = 3;
                if (flags & FlagMask(BSSP_SKINNED)) depth |= 4;
                if (!(flags & FlagMask(BSSP_MODEL_SPACE_NORMALS))) depth |= 0x18;
                depth |= 0x1000;
                if (apGeom->IsBSMergeInstancedTriShape()) depth |= 0xa00000;
                pass->b1stPerson = true;
                pass = passes->Replace(pass, DAT_1467331b0, this, apGeom, depth);
                pass->SetLights(0, 0);
                next = pass->pNext;
                pass->eAccumulationHint = 6;
                pass->b1stPerson = true;
            } else if (apAccumulator->b1stPerson)
                pass->b1stPerson = true;

            unsigned int technique = 0x2002;
            if (!(flags & FlagMask(BSSP_MODEL_SPACE_NORMALS))) technique = 0x1a;
            if (flags & FlagMask(BSSP_SKINNED)) technique |= 4;
            if (flags & FlagMask(BSSP_VERTEX_COLORS)) technique |= 1;
            if (flags & FlagMask(BSSP_LANDSCAPE)) technique |= 0x20;
            if (flags & FlagMask(BSSP_NO_LOD_LAND_BLEND)) technique |= 0x2000000;
            if (flags & FlagMask(BSSP_LOD_LANDSCAPE)) technique |= 0x200;
            if (((flags & FlagMask(BSSP_LOD_OBJECTS)) || (flags & FlagMask(BSSP_LOD_LANDSCAPE))) && DAT_146721d28)
                technique |= 0x20000000;

            if (!(DAT_146721938 & 1)) {
                DAT_146721938 |= 1;
                new (&DAT_146721930) BSFixedString("BTED");
                atexit(FUN_142c08530);
            }
            if ((flags & FlagMask(BSSP_SKINNED)) && apGeom->GetExtraData(DAT_146721930)) technique |= 0x40000000;
            if (flags & FlagMask(BSSP_TREE_ANIM)) technique |= 0x400;
            if (apGeom->GetAlphaProperty() && apGeom->GetAlphaProperty()->GetAlphaTesting()) technique |= 0x100;
            if (flags & FlagMask(BSSP_GLOW_MAP)) technique |= 0x4000;
            if (flags & FlagMask(BSSP_MENU_SCREEN)) technique |= 0x10000;
            if (flags & FlagMask(BSSP_PIPBOY_SCREEN)) technique |= 0x800000;
            if (flags & FlagMask(BSSP_PARALLAX_OCCLUSION)) technique |= 0x1000;
            if ((flags & FlagMask(BSSP_FACE)) && (apGeom->GetVertexDesc() & 0x4010000000000000ui64)) technique |= 0x80000040;
            if (flags & FlagMask(BSSP_HAIR)) technique |= 0x20000;
            if (flags & FlagMask(BSSP_SKIN_TINT)) technique |= 0x40000;
            if (flags & FlagMask(BSSP_ENVMAP_LIGHT_FADE)) technique |= 0x10800;
            if ((flags & FlagMask(BSSP_EXTERNAL_EMITTANCE)) && (flags & (1ui64 << 47))) technique |= 0x280040;
            if (flags & FlagMask(BSSP_ADDITIONAL_ALPHA_MASK)) technique |= 0x400040;
            if (useTreeTechnique) technique |= 0x80;
            if ((flags & FlagMask(BSSP_GREYSCALE_TO_PALETTE_COLOR)) && !(flags & FlagMask(BSSP_FACE)) && !(flags & FlagMask(BSSP_SKIN_TINT)))
                technique |= 0x4000000;
            if (pEffectData && pEffectData->spEnvironmentTexture) technique |= 0x1000000;
            if (apGeom->ucType == 15)
                technique |= 0x10000140;
            else if (apGeom->IsBSMergeInstancedTriShape())
                technique |= 0x18000000;

            pass->pShader = DAT_146723b88;
            pass->pShaderProperty = this;
            pass->pGeometry = apGeom;
            pass->ucLODMode = lod;
            if ((flags & decals) && (!oneBlend || (flags & FlagMask(BSSP_WEAPON_BLOOD)))) {
                if (useAlpha || fAlpha < 1.0f) {
                    pass->eAccumulationHint = 3;
                    technique |= 0x8000;
                } else {
                    pass->eAccumulationHint = 2;
                }
            } else if (flags & FlagMask(BSSP_LOD_LANDSCAPE)) {
                pass->eAccumulationHint = 7;
            } else if (!(flags & FlagMask(BSSP_LOD_OBJECTS))) {
                pass->eAccumulationHint = 0;
            }
            if (fAlpha < 1.0f && pass->eAccumulationHint != 3)
                technique |= 0x1000000;
            pass->uiPassEnum = technique;
            if (!apAccumulator->b1stPerson) {
                if (pass->pCommandBuffer) {
                    DAT_1461e0900.CleanupCommandBuffer(pass->pCommandBuffer);
                    FUN_140021bd0(pass->pCommandBuffer);
                }
                pass->pCommandBuffer = static_cast<char*>(DAT_146723b88->CreateCommandBuffer(pass));
            }
            bool merged = (technique & 0x10000000) && (technique & 0x8000000);
            unsigned int excluded = 0x23480684 | (merged ? 0 : 0x10000000);
            if (pass->eAccumulationHint != 3 && !(technique & excluded) && apAccumulator->bDepthPrePass) {
                unsigned int triangles;
                BSMergeInstancedTriShape* shape = apGeom->IsBSMergeInstancedTriShape();
                if (shape)
                    triangles = shape->ucType == 5 ? shape->GetNumPrimitivesAtLodMode(lod) : shape->uiNumTriangles;
                else if (apGeom->GetRTTI() == &DAT_1467331c0)
                    triangles = static_cast<BSMeshLODTriShape*>(apGeom)->GetNumPrimitivesAtLodMode(lod);
                else if (apGeom->GetRTTI() == &DAT_145c0a160 || apGeom->GetRTTI() == &DAT_14609a010)
                    triangles = apGeom->uiNumTriangles;
                else
                    goto afterDepth; // Unsupported shapes skip the index count and depth pass.
                unsigned int indices = triangles * 3;
                if (indices) {
                    BSRenderPass* depth = passes->Replace(next, 0, this, apGeom, indices);
                    unsigned int hint = alpha && alpha->GetAlphaTesting() ? 26 : 25;
                    depth->eAccumulationHint = static_cast<unsigned char>(hint);
                    unsigned int extra = pass->eAccumulationHint == 2 && DAT_1438c50a7 ? 1 : 0;
                    depth->ucExtraParam = static_cast<unsigned char>(extra);
                    pass = depth;
                    next = pass->pNext;
                }
            }
        afterDepth:
            if (flags & FlagMask(BSSP_MULTI_INDEX_SNOW)) {
                pass = passes->Replace(next, DAT_1467331b0, this, apGeom, 0x400000);
                pass->eAccumulationHint = 0;
                pass->ucLODMode = lod;
                next = pass->pNext;
            }
        }

        BSEffectShaderData* effect = pEffectData;
        if (effect && !(flags & FlagMask(BSSP_EYE_ENVIRONMENT_MAPPING))) {
            unsigned int technique = 0x204;
            if (flags & FlagMask(BSSP_VERTEX_COLORS)) technique = 0x205;
            if (flags & FlagMask(BSSP_SKINNED)) technique |= 2;
            if (!(flags & FlagMask(BSSP_MODEL_SPACE_NORMALS))) technique |= 0x800000;
            if (effect->bFalloff) technique |= 0x2000;
            if (effect->bFalloffColor) technique |= 0x4000;
            if (effect->bGrayscaleToPaletteAlpha) technique |= 0x8000;
            if (effect->bSoft) technique |= 0x800;
            if (!effect->bNoAlphaTest && alpha && alpha->GetAlphaTesting()) technique |= 0x20000;
            if (effect->bGrayscaleToPaletteColor) technique |= 0x400;
            if (!effect->uiBlendMode) technique |= 0x20;
            pass = passes->Replace(next, DAT_146732ca8, this, apGeom, technique);
            pass->eAccumulationHint = fade < 1.0f || effect->bAlphaBlend ? 1 : 0;
            pass->ucLODMode = lod;
            pass->SetLights(0, 0);
            next = pass->pNext;
        }
        if (apGeom->GetFlag(12) && pFadeNode->cMeshLODFadingLevel != 2 && !(flags & decals)) {
            unsigned char meshLOD = pFadeNode->ucCurrentMeshLODLevel | 0x80;
            BSRenderPass* current = passes->pPassList;
            if (current) {
                pass = passes->Replace(next, current->pShader, this, current->pGeometry, current->uiPassEnum);
                pass->SetLights(current->ucNumLights, current->ppSceneLights);
                pass->ucExtraParam = current->ucExtraParam;
                pass->uiPassEnum |= 0x1000000;
                pass->ucLODMode = meshLOD;
            }
        }
        passes->ClearAfter(pass);
        return passes;
    }
    return &kRenderPassList;
}
}   // namespace f4m_1427cd790
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
