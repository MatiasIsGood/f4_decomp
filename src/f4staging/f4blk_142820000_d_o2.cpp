// src/f4staging/f4blk_142820000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <stdint.h>

// @f4 0x14282d000
namespace f4m_14282d000 {
class NiRTTI;
class NiTransform;
class NiAlphaProperty;
class BSGeometry;
class BSGeometrySegmentData;
class BSMergeInstancedTriShape;
class BSMultiIndexTriShape;
class BSRenderPass;
class BSShaderAccumulator;

struct NiPoint2 {
    float x, y;
};

class NiColorA {
public:
    float r, g, b, a;
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
    NiColorA(float afR, float afG, float afB, float afA) : r(afR), g(afG), b(afB), a(afA) {}
};

namespace BSGraphics {
class Texture;
class TriShape;

class Renderer {
public:
    void RegisterForMergeInstancedZPrePass(const BSMergeInstancedTriShape* apMergeInstancedTriShape, unsigned int aNumIndices,
                                           unsigned short aCullMode, unsigned short aDepthBiasMode);
    void RegisterForZPrePass(bool abFirstPerson, const TriShape* apTriShape, unsigned int auiNumIndices, const NiTransform* apTransform,
                             unsigned short aCullMode, BSGeometrySegmentData* apSegmentData, unsigned short aDepthBiasMode);
    void RegisterForAlphaTestMergeInstancedZPrePass(const BSMergeInstancedTriShape* apMergeInstancedTriShape, unsigned int aNumIndices,
                                                    const Texture* apTexture, const NiAlphaProperty* apAlpha, unsigned short aCullMode,
                                                    unsigned int aClampMode, unsigned short aDepthBiasMode,
                                                    const NiColorA& arTexCoordTransform);
    void RegisterForAlphaTestZPrePass(bool abFirstPerson, const TriShape* apTriShape, unsigned int auiNumIndices,
                                      const NiTransform* apTransform, unsigned short aCullMode, BSGeometrySegmentData* apSegmentData,
                                      const Texture* apTexture, const NiAlphaProperty* apAlpha, unsigned int aClampMode,
                                      unsigned short aDepthBiasMode, const NiColorA& arTexCoordTransform);
};
}

extern BSGraphics::Renderer DAT_1461e0900;
extern unsigned int DAT_146721bb0;
extern unsigned int DAT_146721cc4;
extern NiRTTI DAT_1467230f8;
extern NiRTTI DAT_146733118;

class NiTexture : public NiRefObject {
public:
    BSGraphics::Texture* GetRendererTexture() const { return pRendererTexture; }

    unsigned char textureData[0x28];
    BSGraphics::Texture* pRendererTexture;
};

class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    unsigned int m_uiRefCount;
    NiPoint2 kTexCoordOffset[2];
    NiPoint2 kTexCoordScale[2];
    unsigned char materialData[0x70 - 0x2c];
    unsigned int eTextureClampMode;
};

class BSShaderPropertyLightData {
public:
    unsigned int uiLightListFence;
    unsigned int uiShadowAccumFlags;
    unsigned int uiLightListChanged;
};

class BSFadeNode {
public:
    unsigned char nodeData[0x140];
    BSShaderPropertyLightData kLightData;
};

class BSShaderProperty : public NiRefObject {
public:
    class RenderPassArray {
    public:
        BSRenderPass* pPassList;
    };
    enum EShaderPropertyFlag { BSSP_TWO_SIDED = 36 };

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
    virtual RenderPassArray* GetRenderPasses(BSGeometry* apGeometry, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator);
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
    virtual NiTexture* GetBaseTexture() const;

    bool GetFlag(EShaderPropertyFlag aeFlag) const { return (ulFlags & (1ui64 << aeFlag)) > 0; }
    BSShaderMaterial* GetMaterial() const { return pMaterial; }
    BSShaderPropertyLightData* GetLightData() { return pFadeNode ? &pFadeNode->kLightData : 0; }

    unsigned char propertyData[0x28 - 0x10];
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    void* pEffectData;
    BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
};

class BSGeometry : public NiRefObject {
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
    virtual BSGeometrySegmentData* GetSegmentData() const;
    virtual void SetSegmentData();
    virtual void GetRenderableTris();
    virtual void GetRenderableTrisForLOD();
    virtual BSMergeInstancedTriShape* IsBSMergeInstancedTriShape();
    virtual BSMultiIndexTriShape* IsMultiIndexTriShape();
    const NiTransform& GetWorldTransform() const { return *(const NiTransform*)m_kWorld; }
    NiAlphaProperty* GetAlphaProperty() const { return spProperties[0]; }
    BSGraphics::TriShape* GetRendererData() const { return pRendererData; }

    unsigned char objectData[0x70 - 0x10];
    unsigned char m_kWorld[0x40];
    unsigned char boundData[0x130 - 0xb0];
    NiAlphaProperty* spProperties[2];
    void* spSkinInstance;
    BSGraphics::TriShape* pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    bool Registered;
};

class BSMultiIndexTriShape : public BSGeometry {
public:
    unsigned char shapeData[0x1c0 - 0x160];
    BSShaderProperty* spAdditionalShaderProperty;
};

class BSInstanceGroup {
public:
    BSShaderProperty::RenderPassArray* GetRenderPasses(unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator);
};

namespace NVFlex {
class DebrisInstanceGroup {
public:
    BSShaderProperty::RenderPassArray* GetRenderPasses(unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator);
};
}

class BSRenderPass {
public:
    unsigned char passHeader[0x10];
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    unsigned char passData[0x38 - 0x20];
    BSRenderPass* pNext;
    unsigned char passLights[0x48 - 0x40];
    unsigned int uiNumIndices;
    unsigned char ucAccumulationHint;
    unsigned char ucDepthBiasMode;
};

class BSBatchRenderer {
public:
    enum GEOMETRY_GROUP_ENUM { GROUP_NONE = -1 };
    void RegisterAlphaPass(BSRenderPass* apRenderPass);
    void RegisterPassGeometryGroup(BSRenderPass* apRenderPass, GEOMETRY_GROUP_ENUM aeGroup, bool abAddToFront);
    void* pVTable;
    unsigned char rendererData[0x478];
};

class BSShaderAccumulator {
public:
    static bool RegisterObject_Standard(BSShaderAccumulator* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp);

    bool GetFirstPerson() const { return b1stPerson; }

    unsigned char accumulatorData[0xb0];
    bool b1stPerson;
    bool bZPrePass;
    float kSilhouetteColor[4];
    bool bRenderDecals;
    BSBatchRenderer BatchRenderer;
    unsigned int uicurrentPass;
    unsigned int icurrentBucket;
    bool bcurrentActiveA;
    void* pActiveShadowSceneNode;
    unsigned int eRenderMode;
};

// src: PC_PDB_2019 0x14282d000
bool BSShaderAccumulator::RegisterObject_Standard(BSShaderAccumulator* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp)
{
    BSMultiIndexTriShape* pMultiIndexTriShape = apGeometry->IsMultiIndexTriShape();
    unsigned int uiLightListChanged = 0;
    if (pMultiIndexTriShape) {
        BSShaderPropertyLightData* pLightData = apShaderProp->GetLightData();
        if (pLightData)
            uiLightListChanged = pLightData->uiLightListChanged;
    }

    BSShaderProperty::RenderPassArray* pRenderPasses;
    if (apGeometry->GetRTTI() == &DAT_1467230f8)
        pRenderPasses = ((NVFlex::DebrisInstanceGroup*)apGeometry)->GetRenderPasses(apAccumulator->eRenderMode, apAccumulator);
    else if (apGeometry->GetRTTI() == &DAT_146733118)
        pRenderPasses = ((BSInstanceGroup*)apGeometry)->GetRenderPasses(apAccumulator->eRenderMode, apAccumulator);
    else
        pRenderPasses = apShaderProp->GetRenderPasses(apGeometry, apAccumulator->eRenderMode, apAccumulator);

    if (pRenderPasses && pRenderPasses->pPassList) {
        apShaderProp->uiLastAccumTime = DAT_146721bb0;
        for (BSRenderPass* pPass = pRenderPasses->pPassList; pPass; pPass = pPass->pNext) {
            if (pPass->uiNumIndices == 0xffffffff)
                continue;
            switch (pPass->ucAccumulationHint) {
            case 1:
                apAccumulator->BatchRenderer.RegisterAlphaPass(pPass);
                break;
            case 2:
                if (apAccumulator->bRenderDecals)
                    apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)3, true);
                break;
            case 3:
                if (apAccumulator->bRenderDecals)
                    apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)4, false);
                break;
            case 4:
                break;
            case 5:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)5, false);
                break;
            case 6:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)6, false);
                break;
            case 7:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)0, false);
                break;
            case 8:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)1, false);
                break;
            case 9:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)7, false);
                break;
            case 11:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)9, false);
                break;
            case 13:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)10, false);
                break;
            case 28:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)21, true);
                break;
            case 27:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)21, false);
                break;
            case 29:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)22, false);
                break;
            case 14:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)11, true);
                break;
            case 15:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)11, false);
                break;
            case 16:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)12, false);
                break;
            case 17:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)8, false);
                break;
            case 18:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)13, false);
                break;
            case 19:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)14, false);
                break;
            case 20:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)14, true);
                break;
            case 22:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)15, true);
                break;
            case 23:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)18, true);
                break;
            case 24:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)19, true);
                break;
            case 25: {
                BSMergeInstancedTriShape* pMergeInstanced = pPass->pGeometry->IsBSMergeInstancedTriShape();
                if (pMergeInstanced) {
                    DAT_1461e0900.RegisterForMergeInstancedZPrePass(
                        pMergeInstanced, pPass->uiNumIndices,
                        pPass->pShaderProperty->GetFlag(BSShaderProperty::BSSP_TWO_SIDED) ? 0 : 1, pPass->ucDepthBiasMode);
                } else {
                    DAT_1461e0900.RegisterForZPrePass(
                        apAccumulator->GetFirstPerson(), pPass->pGeometry->GetRendererData(), pPass->uiNumIndices,
                        &pPass->pGeometry->GetWorldTransform(),
                        pPass->pShaderProperty->GetFlag(BSShaderProperty::BSSP_TWO_SIDED) ? 0 : 1,
                        pPass->pGeometry->GetSegmentData(), pPass->ucDepthBiasMode);
                }
                break;
            }
            case 26: {
                BSMergeInstancedTriShape* pMergeInstanced = pPass->pGeometry->IsBSMergeInstancedTriShape();
                BSShaderProperty* pShaderProperty = pPass->pShaderProperty;
                NiColorA texCoordTransform;
                BSShaderMaterial* pMaterial = pShaderProperty->pMaterial;
                if (pMaterial) {
                    texCoordTransform.r = pMaterial->kTexCoordOffset[DAT_146721cc4].x;
                    texCoordTransform.g = pMaterial->kTexCoordOffset[DAT_146721cc4].y;
                    texCoordTransform.b = pMaterial->kTexCoordScale[DAT_146721cc4].x;
                    texCoordTransform.a = pMaterial->kTexCoordScale[DAT_146721cc4].y;
                } else {
                    texCoordTransform.r = 0.0f;
                    texCoordTransform.g = 0.0f;
                    texCoordTransform.b = 1.0f;
                    texCoordTransform.a = 1.0f;
                }
                if (pMergeInstanced) {
                    DAT_1461e0900.RegisterForAlphaTestMergeInstancedZPrePass(
                        pMergeInstanced, pPass->uiNumIndices, pShaderProperty->GetBaseTexture()->GetRendererTexture(),
                        pPass->pGeometry->GetAlphaProperty(),
                        pShaderProperty->GetFlag(BSShaderProperty::BSSP_TWO_SIDED) ? 0 : 1,
                        pShaderProperty->GetMaterial()->eTextureClampMode, pPass->ucDepthBiasMode, texCoordTransform);
                } else {
                    DAT_1461e0900.RegisterForAlphaTestZPrePass(
                        apAccumulator->GetFirstPerson(), pPass->pGeometry->GetRendererData(), pPass->uiNumIndices,
                        &pPass->pGeometry->GetWorldTransform(),
                        pShaderProperty->GetFlag(BSShaderProperty::BSSP_TWO_SIDED) ? 0 : 1,
                        pPass->pGeometry->GetSegmentData(), pShaderProperty->GetBaseTexture()->GetRendererTexture(),
                        pPass->pGeometry->GetAlphaProperty(), pShaderProperty->GetMaterial()->eTextureClampMode,
                        pPass->ucDepthBiasMode, texCoordTransform);
                }
                break;
            }
            default:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, BSBatchRenderer::GROUP_NONE, false);
                break;
            }
        }

        if (pMultiIndexTriShape) {
            BSShaderProperty* pAdditionalProperty = pMultiIndexTriShape->spAdditionalShaderProperty;
            if (pAdditionalProperty) {
                pAdditionalProperty->GetLightData()->uiLightListChanged = uiLightListChanged;
                BSShaderProperty::RenderPassArray* pAdditionalPasses =
                    pAdditionalProperty->GetRenderPasses(apGeometry, apAccumulator->eRenderMode, apAccumulator);
                if (pAdditionalPasses) {
                    for (BSRenderPass* pPass = pAdditionalPasses->pPassList; pPass; pPass = pPass->pNext) {
                        pPass->ucAccumulationHint = 12;
                        apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)2, true);
                    }
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_14282d000

// @f4 0x14282d670
namespace f4m_14282d670 {
uint64_t FUN_141bb7450(uint64_t);

uint8_t FUN_14282d670(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult251 = FUN_141bb7450((arg1 + 0x28));
    *reinterpret_cast<uint64_t*>(callResult251 + 0x10) = arg2;
    *reinterpret_cast<uint64_t*>(callResult251) = 0;
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    *reinterpret_cast<uint64_t*>(callResult251 + 0x8) = value411;
    const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value491 == 0)) {
        *reinterpret_cast<uint64_t*>(value491) = callResult251;
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult251;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x28) + 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = callResult251;
    return 1;
}
}   // namespace f4m_14282d670

// @f4 0x14282d6e0
namespace f4m_14282d6e0 {
// Same code as 0x1418d1c10 (matched). Original name unknown.

bool FUN_14282d6e0()
{
    return true;
}
}   // namespace f4m_14282d6e0

// @f4 0x14282d6f0
namespace f4m_14282d6f0 {
extern uint32_t DAT_146721bb0;
void FUN_1428809b0(uint64_t, uint64_t, uint32_t, uint64_t);

bool FUN_14282d6f0(int64_t arg1,uint64_t arg2,int64_t *arg3)
{
  int64_t value1;
  int64_t *value2;
  
  value2 = (int64_t *)
           (*(uint64_t (**)(uint64_t,uint64_t,uint64_t,uint64_t))(*arg3 + 0x158))((uint64_t)(arg3), (uint64_t)(arg2), (uint64_t)(*(uint32_t *)(arg1 + 0x560)), (uint64_t)(arg1))
  ;
  if ((value2 != (int64_t *)0x0) && (*value2 != 0)) {
    *(uint32_t *)(arg3 + 0xc) = DAT_146721bb0;
    for (value1 = *value2; value1 != 0; value1 = *(int64_t *)(value1 + 0x38)) {
      if (*(int *)(value1 + 0x48) != -1) {
        FUN_1428809b0((uint64_t)(arg1 + 200), (uint64_t)(value1), (uint32_t)(0xffffffff), (uint64_t)(0));
      }
    }
  }
  return true;
}
}   // namespace f4m_14282d6f0

// @f4 0x14282d770
namespace f4m_14282d770 {
extern const float DAT_142c4b7a8;

struct Source_14282d770
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual int unk1b0();

    char data[0x28];            
    uint64_t flags;             
};

struct Target_14282d770
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50();

    char data[0x124];           
    float value;                
};

struct Context_14282d770;

bool FUN_14282d000(Context_14282d770* context, Target_14282d770* target, Source_14282d770* source);

bool FUN_14282d770(Context_14282d770* context, Target_14282d770* target, Source_14282d770* source)
{
    if (target->value < DAT_142c4b7a8)
        return true;

    if (source->unk1b0() == 0)
        return true;

    if (target->unk50() == 0)
        return true;

    if ((source->flags & 0x4000000000000ULL) > 0)
        return true;

    return FUN_14282d000(context, target, source);
}
}   // namespace f4m_14282d770

// @f4 0x14282d800
namespace f4m_14282d800 {
class NiRTTI;

// Scene-graph object; only the RTTI getter is used here.
class NiObject {
public:
    virtual ~NiObject();
    virtual void Unk01();
    virtual const NiRTTI* GetRTTI() const;
};

extern NiRTTI DAT_1467230f8;
extern NiRTTI DAT_146733118;
extern uint32_t DAT_146721bb0;

// One render pass in a shader property's pass list.
struct RenderPass {
    uint8_t unk00[0x38];
    RenderPass* next;  // 38
    uint8_t unk40[0xc];
    uint8_t technique;  // 4C
};

// Pass list returned when an object is registered.
struct RenderPassArray {
    RenderPass* head;
};

struct ShaderAccumulator;

// Shader property of a geometry; slot 44 builds its render passes.
class ShaderProperty {
public:
    virtual ~ShaderProperty();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual RenderPassArray* GetRenderPasses(NiObject* geometry, uint32_t renderMode, ShaderAccumulator* accumulator);

    uint8_t unk08[0x28];
    uint64_t flags;  // 30
    uint8_t unk38[0x28];
    uint32_t lastRenderPassState;  // 60
};

RenderPassArray* FUN_142835570(NiObject* geometry, uint32_t renderMode, ShaderAccumulator* accumulator);
RenderPassArray* FUN_1428a1dc0(NiObject* geometry, uint32_t renderMode, ShaderAccumulator* accumulator);

// Batch renderer the passes are queued on.
struct BatchRenderer {
    void FUN_1428809b0(RenderPass* pass, int32_t group, bool alphaTest);
};

struct ShaderAccumulator {
    uint8_t unk000[0xc8];
    BatchRenderer batchRenderer;  // C8
    uint8_t unk0c9[0x497];
    uint32_t renderMode;  // 560

    bool FUN_14282d800(NiObject* geometry, ShaderProperty* property);
};

// Collects the render passes of a geometry and queues each of them.
bool ShaderAccumulator::FUN_14282d800(NiObject* geometry, ShaderProperty* property)
{
    if ((property->flags & 0x4000000) > 0)
        return true;
    RenderPassArray* passes;
    if (geometry && geometry->GetRTTI() == &DAT_1467230f8)
        passes = FUN_142835570(geometry, renderMode, this);
    else if (geometry && geometry->GetRTTI() == &DAT_146733118)
        passes = FUN_1428a1dc0(geometry, renderMode, this);
    else
        passes = property->GetRenderPasses(geometry, renderMode, this);
    if (passes && passes->head) {
        property->lastRenderPassState = DAT_146721bb0;
        for (RenderPass* pass = passes->head; pass; pass = pass->next) {
            if (pass->technique == 0xb)
                batchRenderer.FUN_1428809b0(pass, 9, false);
            else
                batchRenderer.FUN_1428809b0(pass, -1, false);
        }
    }
    return true;
}
}   // namespace f4m_14282d800

// @f4 0x14282d900
namespace f4m_14282d900 {
// BSShaderAccumulator::RegisterObject_LODOnly
// src: PC_PDB_2019 0x14282d900

class BSGeometry;
class BSShaderProperty;

class BSRenderPass
{
public:
	uint8_t       pad00[0x38];
	BSRenderPass* nextPass;			// 0x38
	uint8_t       pad40[0x08];		// 0x40
	int32_t       passIndex;		// 0x48
	uint8_t       geometryGroup;	// 0x4C
	uint8_t       pad4D[0x03];		// 0x4D
};

class BSBatchRenderer
{
public:
	enum GEOMETRY_GROUP_ENUM
	{
		GEOMETRY_GROUP_OPAQUE = 0,
		GEOMETRY_GROUP_ALPHA  = 1,
	};

	void RegisterPassGeometryGroup(BSRenderPass* apPass, GEOMETRY_GROUP_ENUM aeGroup, bool abAttrGroup);
};

class BSShaderAccumulator
{
public:
	uint8_t         pad000[0xC8];
	BSBatchRenderer batchRenderer;	// 0xC8
	uint8_t         pad0C9[0x497];	// 0xC9..0x55F
	uint32_t        currentGroup;	// 0x560
	uint8_t         pad564[0x04];	// 0x564

	static bool RegisterObject_LODOnly(BSShaderAccumulator* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp);
};

class BSShaderProperty
{
public:
	struct RenderPassArray
	{
		BSRenderPass* head;	// 0x00
	};

	virtual void vfunc00();
	virtual void vfunc01();
	virtual void vfunc02();
	virtual void vfunc03();
	virtual void vfunc04();
	virtual void vfunc05();
	virtual void vfunc06();
	virtual void vfunc07();
	virtual void vfunc08();
	virtual void vfunc09();
	virtual void vfunc0A();
	virtual void vfunc0B();
	virtual void vfunc0C();
	virtual void vfunc0D();
	virtual void vfunc0E();
	virtual void vfunc0F();
	virtual void vfunc10();
	virtual void vfunc11();
	virtual void vfunc12();
	virtual void vfunc13();
	virtual void vfunc14();
	virtual void vfunc15();
	virtual void vfunc16();
	virtual void vfunc17();
	virtual void vfunc18();
	virtual void vfunc19();
	virtual void vfunc1A();
	virtual void vfunc1B();
	virtual void vfunc1C();
	virtual void vfunc1D();
	virtual void vfunc1E();
	virtual void vfunc1F();
	virtual void vfunc20();
	virtual void vfunc21();
	virtual void vfunc22();
	virtual void vfunc23();
	virtual void vfunc24();
	virtual void vfunc25();
	virtual void vfunc26();
	virtual void vfunc27();
	virtual void vfunc28();
	virtual void vfunc29();
	virtual void vfunc2A();
	virtual RenderPassArray* GetRenderPassArray(BSGeometry* apGeometry, uint32_t auiGroup, BSShaderAccumulator* apAccumulator);
};

bool BSShaderAccumulator::RegisterObject_LODOnly(BSShaderAccumulator* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp)
{
	uint32_t uiGroup = apAccumulator->currentGroup;
	BSShaderProperty::RenderPassArray* pPasses = apShaderProp->GetRenderPassArray(apGeometry, uiGroup, apAccumulator);
	BSRenderPass* pPass = pPasses != 0 ? pPasses->head : 0;
	if (pPass == 0) return true;
	while (pPass != 0)
	{
		if (pPass->passIndex != -1)
		{
			BSBatchRenderer::GEOMETRY_GROUP_ENUM eGroup;
			switch (pPass->geometryGroup)
			{
			case 7:
				eGroup = BSBatchRenderer::GEOMETRY_GROUP_OPAQUE;
				break;
			case 8:
				eGroup = BSBatchRenderer::GEOMETRY_GROUP_ALPHA;
				break;
			default:
				goto next;
			}
			apAccumulator->batchRenderer.RegisterPassGeometryGroup(pPass, eGroup, false);
		}
	next:
		pPass = pPass->nextPass;
	}
	return true;
}
}   // namespace f4m_14282d900

// @f4 0x14282d980
namespace f4m_14282d980 {
// src: PC_PDB_2019 0x14282d980
class BSGeometry;
class BSShaderProperty;
class BSRenderPass { public: char pad0[0x48]; int field48; };
class BSShaderAccumulator
{
public:
    static bool RegisterObject_VatsMask(BSShaderAccumulator*, BSGeometry*, BSShaderProperty*);
};
namespace BSBatchRenderer { class GeometryGroup { public: void RegisterPass(BSRenderPass*, bool, bool); }; }
struct Accum { char pad0[0x4a0]; void* vatsGroup; void* normalGroup; char pad1[0xb0]; int eRenderMode; };
struct Prop { char pad0[0x30]; unsigned __int64 ulFlags; };
extern "C" char DAT_146721f54;

bool BSShaderAccumulator::RegisterObject_VatsMask(BSShaderAccumulator* acc, BSGeometry* geo, BSShaderProperty* prop)
{
    bool vats = ((Accum*)acc)->eRenderMode == 0x23;
    bool hasProp = geo ? (((void* (*)(void*))(*(void***)geo)[0x1d8/8])(geo) != 0) : false;
    bool bitSet = (((Prop*)prop)->ulFlags & 0x0800000000000000ull) > 0;
    if (!DAT_146721f54 && ((int (*)(void*))(*(void***)prop)[0x1b0/8])(prop) == 0) return true;
    if (!hasProp && !bitSet) return true;
    BSRenderPass* pass = ((BSRenderPass* (*)(void*, void*))(*(void***)prop)[0x170/8])(prop, geo);
    if (!pass || pass->field48 == -1) return true;
    __int64 idx = vats ? -1 : 0;
    void** groups = &((Accum*)acc)->normalGroup;
    void* group = groups[idx];
    ((BSBatchRenderer::GeometryGroup*)group)->RegisterPass(pass, false, false);
    return true;

}
}   // namespace f4m_14282d980

// @f4 0x14282da60
namespace f4m_14282da60 {
struct BSGeometry;
struct BSShaderProperty;
struct BSRenderPass;

struct BSGeometryVTable
{
    void* pad0[0x1d8 / 8];
    BSRenderPass* (*GetRenderPass)(BSGeometry*);
};

struct BSGeometry
{
    BSGeometryVTable* vptr;
};

struct BSShaderPropertyVTable
{
    void* pad0[0x170 / 8];
    BSRenderPass* (*GetRenderPass)(BSShaderProperty*, BSGeometry*);
};

struct BSShaderProperty
{
    BSShaderPropertyVTable* vptr;
    uint8_t pad08[0x28];
    uint64_t ulFlags;
};

struct BSRenderPass
{
    uint8_t pad0[0x48];
    int32_t iPass;
};

struct BSBatchRendererGeometryGroup;

extern "C" void FUN_1428805c0(void* group, BSRenderPass* pass, bool first, bool second);

struct BSShaderAccumulator
{
    uint8_t pad0[0x4a0];
    BSBatchRendererGeometryGroup* pGeometryGroup;

    static bool RegisterObject_VatsQuery(BSShaderAccumulator* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp);
};

// src: PC_PDB_2019 0x14282da60
bool BSShaderAccumulator::RegisterObject_VatsQuery(BSShaderAccumulator* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp)
{
    if (apGeometry != nullptr)
    {
        if (apGeometry->vptr->GetRenderPass(apGeometry) != nullptr)
        {
            goto registerPass;
        }
    }
    if ((apShaderProp->ulFlags & 0x0800000000000000ull) <= 0)
    {
        return true;
    }

registerPass:
    BSRenderPass* pRenderPass = apShaderProp->vptr->GetRenderPass(apShaderProp, apGeometry);
    if (pRenderPass == nullptr || pRenderPass->iPass == -1)
    {
        return true;
    }
    FUN_1428805c0(apAccumulator->pGeometryGroup, pRenderPass, false, false);
    return true;
}
}   // namespace f4m_14282da60

// @f4 0x14282daf0
namespace f4m_14282daf0 {
// src: PC_PDB_2019 0x14282daf0
// Stand-ins for engine types that the shared headers do not define.
struct BSShaderAccumulator;
struct BSGeometry;
struct BSShaderProperty;
struct RenderPass;

struct RenderPassArray {
    RenderPass* first;
};

struct RenderPass {
    char pad0[0x38];
    RenderPass* next;
    char pad1[0x4c - 0x40];
    unsigned char group;
};

enum GEOMETRY_GROUP_ENUM {
    GROUP_INVALID = -1,
    GROUP_9 = 9
};

struct BSBatchRenderer {
    void RegisterPassGeometryGroup(RenderPass* pass, GEOMETRY_GROUP_ENUM group, bool b);
};

struct BSShaderAccumulator {
    char pad0[0xc8];
    BSBatchRenderer BatchRenderer;
    char pad1[0x560 - 0xc8 - 1];
    uint32_t uicurrentPass;

    static bool RegisterObject_OcclusionMap(BSShaderAccumulator* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp);
};

struct BSGeometry {
    virtual void vf0();
    virtual void vf1();
    virtual const unsigned char* GetType();
};

struct BSShaderProperty {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual RenderPassArray* GetRenderPasses(BSGeometry* geometry, uint32_t pass, BSShaderAccumulator* accumulator);
    char pad0[0x30 - 8];
    uint64_t ulFlags;
    char pad1[0x60 - 0x38];
    uint32_t uiLastAccumTime;
};

extern const unsigned char DAT_1467230f8;
extern const unsigned char DAT_146733118;
extern uint32_t DAT_146721bb0;

RenderPassArray* FUN_142835570(void* self, uint32_t pass, BSShaderAccumulator* accumulator);
RenderPassArray* FUN_1428a1dc0(void* self, uint32_t pass, BSShaderAccumulator* accumulator);
void FUN_1428809b0(void* self, RenderPass* pass, GEOMETRY_GROUP_ENUM group, bool b);

// src: PC_PDB_2019 0x14282daf0
bool BSShaderAccumulator::RegisterObject_OcclusionMap(
    BSShaderAccumulator* apAccumulator,
    BSGeometry* apGeometry,
    BSShaderProperty* apShaderProp)
{
    const uint64_t flags = apShaderProp->ulFlags;
    if ((flags & 0x4000000ull) > 0)
        return true;
    if ((flags & 0x2ull) > 0)
        return true;
    if ((flags & 0x200000000ull) > 0)
        return true;

    RenderPassArray* passes;
    if (apGeometry && apGeometry->GetType() == &DAT_1467230f8) {
        passes = FUN_142835570(apGeometry, apAccumulator->uicurrentPass, apAccumulator);
    } else if (apGeometry && apGeometry->GetType() == &DAT_146733118) {
        passes = FUN_1428a1dc0(apGeometry, apAccumulator->uicurrentPass, apAccumulator);
    } else {
        passes = apShaderProp->GetRenderPasses(apGeometry, apAccumulator->uicurrentPass, apAccumulator);
    }

    if (!passes || !passes->first)
        return true;

    apShaderProp->uiLastAccumTime = DAT_146721bb0;

    for (RenderPass* pass = passes->first; pass; pass = pass->next) {
        if (pass->group == 0xb)
            FUN_1428809b0(&apAccumulator->BatchRenderer, pass, GROUP_9, false);
        else
            FUN_1428809b0(&apAccumulator->BatchRenderer, pass, GROUP_INVALID, false);
    }

    return true;
}
}   // namespace f4m_14282daf0

// @f4 0x14282dc20
namespace f4m_14282dc20 {
void FUN_14282dd00(void*);
void FUN_14282de60(void*);

void FUN_14282dc20(void* apArg1)
{
    FUN_14282dd00(apArg1);
    FUN_14282de60(apArg1);
}
}   // namespace f4m_14282dc20

// @f4 0x14282dc50
namespace f4m_14282dc50 {
struct BSShaderAccumulator {
    char base[0x560];
    int renderMode;
};

typedef void (*RenderPass)(BSShaderAccumulator*);
extern RenderPass DAT_146722ef0[];

void FUN_1427d63c0(int mode);
void FUN_14282dd00(BSShaderAccumulator* accumulator);

void FUN_14282dc50(BSShaderAccumulator* accumulator) {
    FUN_1427d63c0(accumulator->renderMode);
    const int mode = accumulator->renderMode;
    if (mode == 0) {
        FUN_14282dd00(accumulator);
        return;
    }
    const RenderPass pass = DAT_146722ef0[mode];
    if (pass) {
        pass(accumulator);
        return;
    }
    DAT_146722ef0[0](accumulator);
}
}   // namespace f4m_14282dc50

// @f4 0x14282dcb0
namespace f4m_14282dcb0 {
struct Object_14282dcb0 {
    char pad00[0xc8];
    char member[0x498];  // C8
    int32_t mode;        // 560
};
void FUN_14282de60(Object_14282dcb0* object);
void FUN_142881340(void* member);
void FUN_141bda650(Object_14282dcb0* object);

// Runs FUN_14282de60 in mode 0, else FUN_142881340 on +0xc8; then FUN_141bda650.
void FUN_14282dcb0(Object_14282dcb0* object)
{
    if (object->mode == 0) {
        FUN_14282de60(object);
    } else {
        FUN_142881340(object->member);
    }
    FUN_141bda650(object);
}
}   // namespace f4m_14282dcb0

// @f4 0x14282dd00
namespace f4m_14282dd00 {
// The per-pass renderer owned by an accumulator.  Only the field the pass
// selection consults is needed here.
struct BSBatchRenderer
{
    uint8_t          pad000[0x318];
    uint32_t         kActivePassIndexListA;  // 0x318: 0xffff when the pass is empty
};

// src: PDB 1.10.155
struct BSShaderAccumulator
{
    uint8_t          pad000[0x10];
    void*            m_pkCamera;              // 0x10
    uint8_t          pad018[0x39];
    bool             m_bSortByClosestPoint;   // 0x51
    uint8_t          pad052[0x76];
    BSBatchRenderer  BatchRenderer;           // 0xc8

    static void FinishAccumulating_Standard_PreResolveDepth(BSShaderAccumulator* apAccumulator);
};

// src: PDB 1.10.155
struct RendererShadowState
{
    uint32_t         uiDirty;                 // 0x00
    uint8_t          pad004[0xc4];
    uint32_t         eAlphaBlendMode;         // 0xc8
};

extern unsigned __int64 DAT_1461ddc68;
extern __declspec(thread) unsigned __int64 DAT_146a8cb20;
extern uint32_t DAT_146721ccc;

extern void FUN_1427d7000(BSShaderAccumulator*);
extern void FUN_14282e190(BSShaderAccumulator*);
extern void FUN_14282e300(BSShaderAccumulator*);
extern void FUN_14282eef0(BSShaderAccumulator*);
extern void FUN_14282f110(BSShaderAccumulator*, int, bool);
extern void FUN_14282f2e0(BSShaderAccumulator*);
extern void FUN_14287f380(BSBatchRenderer*, int, bool, unsigned int);
extern void FUN_14287fbb0();
extern void FUN_1428813d0(BSBatchRenderer*, void*, bool);

// Finishes the standard pass when the depth buffer has already been resolved.
void BSShaderAccumulator::FinishAccumulating_Standard_PreResolveDepth(BSShaderAccumulator* apAccumulator) // src: PC_PDB_2019 0x14282dd00
{
    if (apAccumulator->m_pkCamera == nullptr)
        return;

    FUN_14282e190(apAccumulator);
    FUN_14282eef0(apAccumulator);
    FUN_14282f110(apAccumulator, 9, false);
    FUN_14282f110(apAccumulator, 8, false);
    FUN_14282f110(apAccumulator, 0, false);
    FUN_14282f110(apAccumulator, 1, false);
    FUN_1427d7000(apAccumulator);

    BSBatchRenderer* renderer = &apAccumulator->BatchRenderer;
    if (renderer != nullptr && renderer->kActivePassIndexListA != 0xffff)
        FUN_14287f380(renderer, 7, false, 0xffffffffu);
    FUN_14287fbb0();
    FUN_14282f110(apAccumulator, 14, false);
    FUN_14282e300(apAccumulator);

    RendererShadowState* shadow;
    if (DAT_146a8cb20 != 0)
        shadow = (RendererShadowState*)(DAT_146a8cb20 + 0x1b70);
    else
        shadow = (RendererShadowState*)(DAT_1461ddc68 + 0x1b70);
    if (shadow->eAlphaBlendMode != 0)
    {
        shadow->uiDirty |= 0x10u;
        shadow->eAlphaBlendMode = 0;
    }

    FUN_1428813d0(renderer, apAccumulator->m_pkCamera, apAccumulator->m_bSortByClosestPoint);
    if (DAT_146721ccc == 3)
        FUN_14282f2e0(apAccumulator);

    if (DAT_146a8cb20 != 0)
        shadow = (RendererShadowState*)(DAT_146a8cb20 + 0x1b70);
    else
        shadow = (RendererShadowState*)(DAT_1461ddc68 + 0x1b70);
    if (shadow->eAlphaBlendMode != 0)
    {
        shadow->uiDirty |= 0x10u;
        shadow->eAlphaBlendMode = 0;
    }
}
}   // namespace f4m_14282dd00

// @f4 0x14282de60
namespace f4m_14282de60 {
namespace BSGraphics {
struct RendererShadowState {
  unsigned int uiDirty;
  unsigned char renderBindings[0xa4];
  unsigned int eDepthStencilDepthMode;
  unsigned int eDepthStencilStencilMode;
  unsigned int eDepthStencilExMode;
  unsigned int uiStencilRef;
  unsigned int eRasterStateFillMode;
  unsigned int eRasterStateCullMode;
  unsigned int eRasterStateDepthBiasMode;
  unsigned int eRasterStateScissorMode;
  unsigned int eAlphaBlendMode;
  unsigned int eAlphaBlendAlphaToCoverage;
  unsigned int eAlphaBlendWriteMode;
};

struct Context {
  unsigned char contextData[0x1b70];
  RendererShadowState shadowState;
};

} // namespace BSGraphics
using BSGraphics::Context;
using BSGraphics::RendererShadowState;
extern __declspec(thread) Context *DAT_146a8cb20;
extern Context *DAT_1461ddc68;

inline RendererShadowState &CurrentPassState() {
  return DAT_146a8cb20 ? DAT_146a8cb20->shadowState
                       : DAT_1461ddc68->shadowState;
}

namespace BSGraphics {
enum SetRenderTargetMode { Preserve = 3 };
enum DepthStencilDepthMode { DepthRead = 1, DepthDefault = 3 };
class RenderTargetManager {
public:
  void AcquireRenderTarget(int);
  void ReleaseRenderTarget(int);
  int QCurrentRenderTarget() const;
  void SetCurrentRenderTarget(int, int, SetRenderTargetMode);
  void SetCurrentDepthStencilTarget(int, SetRenderTargetMode, int, bool);
  void SetCurrentViewportDefault();
};
} // namespace BSGraphics
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern int DAT_146721ccc;
class ImageSpaceManager {
public:
  static void Copy(int, int);
};
class BSDFPrePassShader {
public:
  static void SetDefaultZMode(BSGraphics::DepthStencilDepthMode);
};
class BSBatchRenderer {
public:
  char batches[0x2e0];
  unsigned kActivePassIndexListA[13][2];
  bool QPassesWithinRange(int, unsigned, unsigned) const;
  void RenderBatches(int, bool, unsigned);
  static void EndPass();
};
class BSShaderAccumulator {
public:
  char accumulatorState[0xc8];
  BSBatchRenderer BatchRenderer;
  void RenderStencilAboveWater();
  void RenderAlphaGeometry();
  void RenderGeometryGroup(unsigned, bool);
  static void
  FinishAccumulating_Standard_PostResolveDepth(BSShaderAccumulator *);
};
extern void FUN_1427d7000(BSShaderAccumulator *);
static inline void SetWriteMode(unsigned mode) {
  RendererShadowState &shadowState = CurrentPassState();
  if (shadowState.eAlphaBlendWriteMode != mode) {
    shadowState.uiDirty |= 16;
    shadowState.eAlphaBlendWriteMode = mode;
  }
}
static inline void SetBlendMode(unsigned mode) {
  RendererShadowState &shadowState = CurrentPassState();
  if (shadowState.eAlphaBlendMode != mode) {
    shadowState.uiDirty |= 16;
    shadowState.eAlphaBlendMode = mode;
  }
}
static inline void SetDepthMode(unsigned mode) {
  RendererShadowState &shadowState = CurrentPassState();
  if (shadowState.eDepthStencilDepthMode != mode) {
    shadowState.uiDirty |= 4;
    shadowState.eDepthStencilDepthMode = mode;
  }
}

// src: PC_PDB_2019 0x14282de60
void BSShaderAccumulator::FinishAccumulating_Standard_PostResolveDepth(
    BSShaderAccumulator *apAccumulator) {
  bool hasPasses = apAccumulator->BatchRenderer.QPassesWithinRange(10, 0, ~0u);
  if (hasPasses) {
    DAT_14384fd30.AcquireRenderTarget(13);
    if (DAT_14384fd30.QCurrentRenderTarget() == 1) {
      ImageSpaceManager::Copy(1, 13);
      DAT_14384fd30.SetCurrentRenderTarget(0, 1, BSGraphics::Preserve);
      DAT_14384fd30.SetCurrentDepthStencilTarget(1, BSGraphics::Preserve, 0,
                                                 false);
      DAT_14384fd30.SetCurrentViewportDefault();
    }
    FUN_1427d7000(apAccumulator);
    BSBatchRenderer *batch = &apAccumulator->BatchRenderer;
    if (batch && batch->kActivePassIndexListA[10][0] != 0xffff)
      batch->RenderBatches(10, false, ~0u);
    BSBatchRenderer::EndPass();
    DAT_14384fd30.ReleaseRenderTarget(13);
  }
  SetWriteMode(0);
  apAccumulator->RenderGeometryGroup(12, false);
  SetWriteMode(1);
  apAccumulator->RenderGeometryGroup(13, false);
  SetBlendMode(1);
  SetDepthMode(1);
  BSDFPrePassShader::SetDefaultZMode(BSGraphics::DepthRead);
  apAccumulator->RenderGeometryGroup(7, false);
  BSDFPrePassShader::SetDefaultZMode(BSGraphics::DepthDefault);
  SetDepthMode(3);
  SetBlendMode(0);
  if (DAT_146721ccc != 3) {
    if (hasPasses)
      apAccumulator->RenderStencilAboveWater();
    apAccumulator->RenderAlphaGeometry();
  }
  SetBlendMode(0);
  apAccumulator->RenderGeometryGroup(18, true);
}
}   // namespace f4m_14282de60
