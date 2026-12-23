// src/f4staging/f4blk_142810000_b_f5_mnipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiTransform.h"

// @f4 0x14281b3c0
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_14281b3c0 {
// Names and layouts: src: PC_PDB_2019
#define NIPOINT4_SPECIAL_MEMBERS

class NiCamera;
class NiCullingProcess;
class NiProperty;
class NiTexture;
class BSShaderAccumulator;
class ShadowSceneNode;
class BSLight;
class BSShadowLight;
class BSGeometry;
class BSTriShape;
class BSShader;
class BSShaderProperty;
class ImageSpaceEffectParam;
class ImageSpaceEffect;
class ImageSpaceEffectScalableAmbientObscuranceCS;
class BSCuller;
class BSCompoundFrustum;
class BSRenderPass;

namespace CullingJob
{
    struct SubGroup;
}

class __declspec(align(16)) NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiColor
{
public:
    float r;
    float g;
    float b;
};

class NiAVObject : public NiRefObject
{
public:
    unsigned char pad10[0x60];
    NiTransform m_kWorld;       // 0x70
    NiBound m_kWorldBound;      // 0xb0
    unsigned char padC0[0x48];
    unsigned __int64 m_uFlags;  // 0x108
    unsigned char pad110[0x10];
};

class NiNode : public NiAVObject
{
public:
    unsigned char pad120[0x20];
};

class NiLight : public NiAVObject
{
public:
    NiColor m_kAmb;   // 0x120
    NiColor m_kDiff;  // 0x12c
    NiColor m_kSpec;  // 0x138
};

class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;                  // 0x120
    NiPointer<NiProperty> spProperties[2]; // 0x130
    unsigned char pad140[0x20];
};

class BSTriShape : public BSGeometry
{
};

class NiProperty : public NiRefObject
{
public:
    unsigned char pad10[0x18];
};

class BSShaderProperty : public NiProperty
{
public:
    struct RenderPassArray
    {
        BSRenderPass* pPassList;
    };

    virtual void v2();  virtual void v3();  virtual void v4();  virtual void v5();
    virtual void v6();  virtual void v7();  virtual void v8();  virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42();
    virtual RenderPassArray* GetRenderPasses(BSGeometry* apGeometry, unsigned int auiPassEnum, BSShaderAccumulator* apAccumulator) = 0; // slot 43 (+0x158)
};

class BSLight : public NiRefObject
{
public:
    enum eShape
    {
        BSL_SHAPE_NONE = 0,
        BSL_SHAPE_SCREENQUAD = 1,
        BSL_SHAPE_SPHERE = 2,
        BSL_SHAPE_HEMISPHERE = 3,
        BSL_SHAPE_OVOID = 4,
        BSL_SHAPE_BOX = 5,
        BSL_SHAPE_CONE = 6
    };

    virtual void SetLight(NiLight* apLight); // slot 2 (+0x10)
    virtual bool GetIsShadowLight();         // slot 3 (+0x18)
    virtual void GetProjection(unsigned int auiIndex, void* arOut); // slot 4 (+0x20)

    unsigned int TestFrustumCull(NiCullingProcess& arCuller);

    NiPointer<BSGeometry> QRenderGeometry() const { return spGeometry; }

    float fLODDimmer;                   // 0x10
    float fLuminance;                   // 0x14
    unsigned int usFrustumCull;         // 0x18
    unsigned char pad1C[0x9C];
    NiPointer<NiLight> spLight;         // 0xb8
    unsigned char padC0[0x88];
    NiPointer<BSGeometry> spGeometry;   // 0x148
    NiPointer<NiCamera> spCamera;       // 0x150
    NiPointer<NiTexture> spGoboTexture; // 0x158
    unsigned char pad160[0x18];
    bool bSpecular;                     // 0x178
    bool bAttenuationOnly;              // 0x179
    bool bIgnoreRoughness;              // 0x17a
    bool bIgnoreRim;                    // 0x17b
    unsigned char pad17C[0x4];
    eShape kShape;                      // 0x180
    unsigned char pad184[0xC];
};

class BSCullingGroup;

class BSShadowLight : public BSLight
{
public:
    struct ShadowMapData
    {
        unsigned char pad00[0x50];
        int iShadowMap;          // 0x50
        unsigned char pad54[0x9C];
    };

    virtual bool GetIsFrustumLight();                        // slot 5 (+0x28)
    virtual bool GetIsDirectionalLight();                    // slot 6 (+0x30)
    virtual bool GetIsParabolicLight();                      // slot 7 (+0x38)
    virtual bool GetIsDualParabolicLight();                  // slot 8 (+0x40)
    virtual void Accumulate(BSCullingGroup* apGroup);        // slot 9 (+0x48)
    virtual void Render(unsigned int auiMask);               // slot 10 (+0x50)
    virtual void SetShadowMapCount(unsigned int auiCount);   // slot 11 (+0x58)
    virtual unsigned int GetPassExtraParam(unsigned int);    // slot 12 (+0x60)
    virtual bool GetNeedsClipPlanes();                       // slot 13 (+0x68)
    virtual bool UpdateCamerasI(const NiCamera* apCamera);   // slot 14 (+0x70)

    unsigned int uiShadowMapCount;              // 0x190
    unsigned int pad194;
    ShadowMapData* pShadowMapData;              // 0x198
    unsigned char pad1A0[0x18];
    void* pSceneAccumData;                      // 0x1b8
    unsigned int uiSceneAccumAlloc;             // 0x1c0
    unsigned int uiSceneAccumCap;               // 0x1c4
    unsigned int uiSceneAccumSize;              // 0x1c8
    unsigned char pad1CC[0x34];
};

class ShadowSceneNode : public NiNode
{
public:
    void UpdateQueuedLight(BSLight* apLight);

    unsigned char pad140[0x18];
    void* pLightListData;                // 0x158
    unsigned int uiLightListCap;         // 0x160
    unsigned int uiLightListAlloc;       // 0x164
    unsigned int uiLightListSize;        // 0x168
    unsigned int pad16C;
    void* pShadowLightListData;          // 0x170
    unsigned int uiShadowLightListCap;   // 0x178
    unsigned int uiShadowLightListAlloc; // 0x17c
    unsigned int uiShadowLightListSize;  // 0x180
    unsigned char pad184[0x174];
    float fWorldWetnessLevel;            // 0x2f8
    unsigned char pad2FC[0x34];

    unsigned short GetLightCount() const { return static_cast<unsigned short>(uiLightListSize); }
    unsigned short GetShadowLightCount() const { return static_cast<unsigned short>(uiShadowLightListSize); }
};

class BSRenderPass
{
public:
    BSRenderPass(BSShader* apShader, BSShaderProperty* apProperty, BSGeometry* apGeometry, unsigned int auiPassEnum, unsigned char aucNumLights, BSLight** appLights);
    ~BSRenderPass();

    char* pCommandBuffer;                // 0x00
    BSShader* pShader;                   // 0x08
    BSShaderProperty* pShaderProperty;   // 0x10
    BSGeometry* pGeometry;               // 0x18
    unsigned char pad20[0x28];
    unsigned int uiPassEnum;             // 0x48
    unsigned char eAccumulationHint;     // 0x4c
    unsigned char ucExtraParam;          // 0x4d
    unsigned char ucLODMode;             // 0x4e
    bool bFirstPerson;                   // 0x4f
    unsigned char ucNumLights;           // 0x50
    unsigned char pad51[0x7];
};

class BSBatchRenderer
{
public:
    class GeometryGroup
    {
    public:
        unsigned char pad00[0x1C];
        unsigned int uiCount; // 0x1c
        unsigned char pad20[0x8];
    };

    static bool RenderPassImmediately(BSRenderPass* apPass, unsigned int auiPassEnum, bool abSkipSetup);
    static void EndPass();

    unsigned char pad00[0x358];
    GeometryGroup* pGeometryGroupsA[23]; // 0x358
    unsigned char pad410[0x70];
};

class BSShaderAccumulator
{
public:
    static void FinishAccumulating_Standard_PostResolveDepth(BSShaderAccumulator* apAccum);
    void RenderOpaqueDecals();
    void RenderBlendedDecals();
    void RenderBatches(int aiStart, bool abClear, int aiEnd);
    void RenderBatchesInOrder(int aiGroup, bool abClear);
    void RenderGeometryGroup(unsigned int auiGroup, bool abClear);
    void SortAlphaPasses();
    bool QPassesWithinRange(int aiGroup, unsigned int auiMin, unsigned int auiMax);
    void RenderAlphaGeometry();

    unsigned char pad00[0xC8];
    BSBatchRenderer BatchRenderer; // 0xc8 -> pGeometryGroupsA[15] at 0xc8 + 0x358 + 15*8 = 0x498
};

class BSDistantObjectInstanceRenderer
{
public:
    static BSDistantObjectInstanceRenderer& QInstance();
    void Render();
};

class BSShader : public NiRefObject
{
public:
    unsigned char pad10[0x108];
};

class BSDFLightShader : public BSShader
{
public:
    unsigned int uiCurrentTechniqueID;       // 0x118
    unsigned int uiCurrentDecl;              // 0x11c
    NiPointer<BSGeometry> spScreenShape;     // 0x120
    NiPointer<BSGeometry> spSphereShape;     // 0x128
    NiPointer<BSGeometry> spHemisphereShape; // 0x130
    NiPointer<BSGeometry> spBoxShape;        // 0x138
};

class BSDFCompositeShader : public BSShader
{
public:
    unsigned int uiCurrentTechniqueID;       // 0x118
    unsigned int uiCurrentDecl;              // 0x11c
    NiPointer<BSTriShape> spScreenTriShape;  // 0x120
};

class BSShaderManager
{
public:
    static BSShader* GetShader(int aiType);
};

namespace BSDFLightShaderCommonFeatures
{
    unsigned int ConvertFilterSettingToFeature(unsigned int auiFilter);
}

namespace NVHBAO
{
    bool QEnabled();
}

class DrawWorld
{
public:
    static void NvidiaHBAO();
};

class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool IsActive(); // slot 8 (+0x40)

    unsigned char pad08[0xA8];
};

class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect
{
public:
    void ActivateFullResolution();

    unsigned char padB0[0x71];
    bool AOEnabled; // 0x121
    unsigned char pad122[0x6];
};

class ImageSpaceManager
{
public:
    enum ImageSpaceEffectEnum
    {
        EFFECT_AO = 69,
        EFFECT_SAO = 70,
        EFFECT_SAO_CS = 71,
        EFFECT_TOP_LEVEL_END = 72
    };

    void RenderEffect(ImageSpaceEffectEnum aeEffect, int aiSource, int aiTarget, ImageSpaceEffectParam* apParam);

    unsigned char pad00[0x18];
    ImageSpaceEffect** ppEffectList; // 0x18 (NiTPrimitiveArray::m_pBase at +0x10 + 0x08)
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page;

    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0)
    {
    }
    ~BSTObjectArena();

    Page* pHead;         // 0x00
    Page** ppTail;       // 0x08
    Page* pCurr;         // 0x10
    Page* pAvail;        // 0x18
    char* pCurrAddPos;   // 0x20
    char* pCurrHeadPos;  // 0x28
    unsigned int Size;   // 0x30
};

class __declspec(align(16)) BSCullingGroup
{
public:
    struct CullerArenaAlloc
    {
    };

    BSCullingGroup()
        : pCurN(0), pCurP1(0), pCurP2(0), pCompoundFrustum(0), pCamera(0),
          bUseExistingVis(false), bCallFadeNodeOnVisible(false), bIgnorePrecull(false)
    {
    }
    ~BSCullingGroup()
    {
        Cleanup(true, true);
    }

    void StartAdding(const NiCamera* apCamera);
    void Add(NiAVObject* apObject, const NiBound& arBound, unsigned int auiFlags);
    void Cleanup(bool abKeepCamera, bool abReset);

    NiPoint4 pCullingPlanes[6];                                                     // 0x000
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;        // 0x060
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;                      // 0x098
    BSCuller* pCurN;                                                                // 0x0d0
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;                    // 0x0d8
    BSCuller* pCurP1;                                                               // 0x110
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;                    // 0x118
    BSCuller* pCurP2;                                                               // 0x150
    BSCompoundFrustum* pCompoundFrustum;                                            // 0x158
    const NiCamera* pCamera;                                                        // 0x160
    bool bUseExistingVis;                                                           // 0x168
    bool bCallFadeNodeOnVisible;                                                    // 0x169
    bool bIgnorePrecull;                                                            // 0x16a
};

namespace BSGraphics
{
    enum SetRenderTargetMode
    {
        SRTM_CLEAR = 0,
        SRTM_CLEAR_DEPTH = 1,
        SRTM_CLEAR_STENCIL = 2,
        SRTM_NO_CLEAR = 3,
        SRTM_RESTORE = 3,
        SRTM_FORCE_COPY_RESTORE = 4,
        SRTM_INIT = 5
    };

    enum ClearDepthStencilTarget
    {
        CLEAR_DEPTH_STENCIL_TARGET_DEPTH = 1,
        CLEAR_DEPTH_STENCIL_TARGET_STENCIL = 2,
        CLEAR_DEPTH_STENCIL_TARGET_ALL = 3
    };

    enum DepthStencilDepthMode
    {
        DEPTH_STENCIL_DEPTH_MODE_DISABLED = 0,
        DEPTH_STENCIL_DEPTH_MODE_TEST = 1,
        DEPTH_STENCIL_DEPTH_MODE_WRITE = 2,
        DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE = 3,
        DEPTH_STENCIL_DEPTH_MODE_TESTEQUAL = 4,
        DEPTH_STENCIL_DEPTH_MODE_TESTGREATEREQUAL = 5
    };

    enum DepthStencilExtraMode
    {
        DEPTH_STENCIL_EX_DISABLED = 0,
        DEPTH_STENCIL_EX_DFLIGHT_STEP0 = 1,
        DEPTH_STENCIL_EX_DFLIGHT_STEP1 = 2
    };

    enum RasterStateFillMode
    {
        RASTER_STATE_FILL_MODE_SOLID = 0
    };

    enum RasterStateCullMode
    {
        RASTER_STATE_CULL_MODE_NONE = 0,
        RASTER_STATE_CULL_MODE_BACK = 1,
        RASTER_STATE_CULL_MODE_FRONT = 2
    };

    enum RasterStateDepthBiasMode
    {
        RASTER_STATE_DEPTHBIAS_MODE_NONE = 0
    };

    enum AlphaBlendMode
    {
        ALPHA_BLEND_MODE_DISABLED = 0,
        ALPHA_BLEND_MODE_ONE_ONE = 5
    };

    enum AlphaBlendWriteMode
    {
        ALPHA_BLEND_WRITE_MODE_DISABLED = 0,
        ALPHA_BLEND_WRITE_MODE_RGB = 1,
        ALPHA_BLEND_WRITE_MODE_RGBA = 2
    };

    struct RendererShadowState
    {
        int uiDirty;                                        // 0x00
        unsigned char pad04[0xA4];
        DepthStencilDepthMode eDepthStencilDepthMode;       // 0xa8
        int eDepthStencilStencilMode;                       // 0xac
        DepthStencilExtraMode eDepthStencilExMode;          // 0xb0
        unsigned int uiStencilRef;                          // 0xb4
        RasterStateFillMode eRasterStateFillMode;           // 0xb8
        RasterStateCullMode eRasterStateCullMode;           // 0xbc
        RasterStateDepthBiasMode eRasterStateDepthBiasMode; // 0xc0
        int eRasterStateScissorMode;                        // 0xc4
        AlphaBlendMode eAlphaBlendMode;                     // 0xc8
        int eAlphaBlendAlphaToCoverage;                     // 0xcc
        AlphaBlendWriteMode eAlphaBlendWriteMode;           // 0xd0
    };

    struct Context
    {
        unsigned char pad00[0x1B70];
        RendererShadowState ShadowState;
    };

    class State
    {
    public:
        void SetCameraData(const NiCamera* apCamera, bool abJitter, float afNear, float afFar);
        void CacheCameraData(const NiCamera* apCamera, bool abPrevious);
        void UpdateAllPreviousFrameCameraData();
    };

    class Renderer
    {
    public:
        void Flush();
        void SetClearColor(float afR, float afG, float afB, float afA);
        void SetClearStencil(unsigned int auiStencil);
        void ClearDepthStencil(ClearDepthStencilTarget aeTarget);
        void DoZPrePass(NiCamera* apCamera1, NiCamera* apCamera2, float af1, float af2, float af3, float af4);
    };

    class RenderTargetManager
    {
    public:
        void SetCurrentRenderTarget(int aiSlot, int aiTarget, SetRenderTargetMode aeMode);
        void SetCurrentDepthStencilTarget(int aiTarget, SetRenderTargetMode aeMode, int aiSlice, bool abReadOnly);
        void SetCurrentViewportDefault();
    };

    extern Renderer gRenderer;
}

extern "C"
{
    void FUN_141d32d60(BSGraphics::RenderTargetManager* apMgr, int aiTarget, unsigned int auiSlot);
    void FUN_141d32d70(BSGraphics::RenderTargetManager* apMgr, int aiTarget);
    BSLight* FUN_1428117e0(const ShadowSceneNode* apSSN, unsigned int auiIndex);
    BSShadowLight* FUN_142811800(const ShadowSceneNode* apSSN, unsigned int auiIndex);
}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;
extern BSGraphics::Context* DAT_1461ddc68;
extern BSGraphics::State DAT_146541ef0;
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern const NiMatrix3 DAT_143848810; // NiMatrix3::IDENTITY
extern bool DAT_1438c9930;            // ImageSpaceEffectScalableAmbientObscuranceCS::IsDownscaled
extern unsigned int DAT_1438caf9c;    // BSDFLightShader::uiNonOrthoFilter
extern const NiCamera* DAT_146721ae0;
extern ShadowSceneNode* DAT_146721b70;
extern bool DAT_146721bc6;
extern bool DAT_146721bc7;
extern unsigned int DAT_146721c1c;
extern unsigned int DAT_146721ccc;
extern NiColor DAT_146722010;
extern ImageSpaceManager* DAT_1467220e8;
extern BSDFCompositeShader* DAT_146732948;
extern BSDFLightShader* DAT_1467331f8;

static __forceinline BSGraphics::RendererShadowState& GetShadowState()
{
    BSGraphics::Context* pCtx = DAT_146a8cb20;
    return pCtx ? pCtx->ShadowState : DAT_1461ddc68->ShadowState;
}

static __forceinline void SetDepthStencilDepthMode(BSGraphics::DepthStencilDepthMode aeMode)
{
    BSGraphics::RendererShadowState& s = GetShadowState();
    if (s.eDepthStencilDepthMode != aeMode)
    {
        s.eDepthStencilDepthMode = aeMode;
        s.uiDirty |= 0x4;
    }
}

static __forceinline void SetDepthStencilExMode(BSGraphics::DepthStencilExtraMode aeMode)
{
    BSGraphics::RendererShadowState& s = GetShadowState();
    if (s.eDepthStencilExMode != aeMode)
    {
        s.eDepthStencilExMode = aeMode;
        s.uiDirty |= 0x4;
    }
}

static __forceinline void SetRasterStateFillMode(BSGraphics::RasterStateFillMode aeMode)
{
    BSGraphics::RendererShadowState& s = GetShadowState();
    if (s.eRasterStateFillMode != aeMode)
    {
        s.eRasterStateFillMode = aeMode;
        s.uiDirty |= 0x8;
    }
}

static __forceinline void SetRasterStateCullMode(BSGraphics::RasterStateCullMode aeMode)
{
    BSGraphics::RendererShadowState& s = GetShadowState();
    if (s.eRasterStateCullMode != aeMode)
    {
        s.eRasterStateCullMode = aeMode;
        s.uiDirty |= 0x8;
    }
}

static __forceinline void SetRasterStateDepthBiasMode(BSGraphics::RasterStateDepthBiasMode aeMode)
{
    BSGraphics::RendererShadowState& s = GetShadowState();
    if (s.eRasterStateDepthBiasMode != aeMode)
    {
        s.eRasterStateDepthBiasMode = aeMode;
        s.uiDirty |= 0x8;
    }
}

static __forceinline void SetAlphaBlendMode(BSGraphics::AlphaBlendMode aeMode)
{
    BSGraphics::RendererShadowState& s = GetShadowState();
    if (s.eAlphaBlendMode != aeMode)
    {
        s.eAlphaBlendMode = aeMode;
        s.uiDirty |= 0x10;
    }
}

static __forceinline void SetAlphaBlendWriteMode(BSGraphics::AlphaBlendWriteMode aeMode)
{
    BSGraphics::RendererShadowState& s = GetShadowState();
    if (s.eAlphaBlendWriteMode != aeMode)
    {
        s.eAlphaBlendWriteMode = aeMode;
        s.uiDirty |= 0x10;
    }
}

class BSShaderUtil
{
public:
    static void RenderSceneDeferred(
        NiCamera* apCamera,
        BSShaderAccumulator* apAccumulator,
        NiCullingProcess& aCuller,
        ShadowSceneNode* apSSN,
        int auiOutputTarget,
        int auiDepthBuffer,
        bool aRenderAlphaMask,
        bool aCameraJitter);
};

// src: PC_PDB_2019 0x14281b3c0
void BSShaderUtil::RenderSceneDeferred(
    NiCamera* apCamera,
    BSShaderAccumulator* apAccumulator,
    NiCullingProcess& aCuller,
    ShadowSceneNode* apSSN,
    int auiOutputTarget,
    int auiDepthBuffer,
    bool aRenderAlphaMask,
    bool aCameraJitter)
{
    ShadowSceneNode* pActiveSSN = apSSN;
    if (!pActiveSSN)
        pActiveSSN = DAT_146721b70;

    SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_DISABLED);

    DAT_146541ef0.CacheCameraData(apCamera, true);
    DAT_146541ef0.CacheCameraData(apCamera, false);
    DAT_146541ef0.UpdateAllPreviousFrameCameraData();
    DAT_146541ef0.SetCameraData(apCamera, aCameraJitter, 0.0f, 1.0f);

    BSGraphics::gRenderer.DoZPrePass(0, 0, 0.0f, 1.0f, 0.0f, 1.0f);

    apAccumulator->RenderOpaqueDecals();
    apAccumulator->RenderBatches(4, false, -1);
    apAccumulator->RenderGeometryGroup(0, false);
    BSDistantObjectInstanceRenderer::QInstance().Render();
    apAccumulator->RenderGeometryGroup(1, false);
    apAccumulator->RenderBlendedDecals();

    FUN_141d32d60(&DAT_14384fd30, 26, 0);
    FUN_141d32d60(&DAT_14384fd30, 27, 1);
    FUN_141d32d60(&DAT_14384fd30, 29, 2);
    FUN_141d32d60(&DAT_14384fd30, 30, 3);
    if (DAT_146721bc6)
    {
        FUN_141d32d60(&DAT_14384fd30, 31, 4);
    }
    FUN_141d32d60(&DAT_14384fd30, 32, 5);
    FUN_141d32d70(&DAT_14384fd30, 1);

    if (DAT_1467220e8->ppEffectList[ImageSpaceManager::EFFECT_SAO]->IsActive())
    {
        DAT_14384fd30.SetCurrentRenderTarget(0, -1, BSGraphics::SRTM_NO_CLEAR);
        DAT_14384fd30.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_NO_CLEAR);
        DAT_14384fd30.SetCurrentRenderTarget(2, -1, BSGraphics::SRTM_NO_CLEAR);
        DAT_14384fd30.SetCurrentRenderTarget(3, -1, BSGraphics::SRTM_NO_CLEAR);
        DAT_14384fd30.SetCurrentRenderTarget(4, -1, BSGraphics::SRTM_NO_CLEAR);
        DAT_14384fd30.SetCurrentRenderTarget(5, -1, BSGraphics::SRTM_NO_CLEAR);
        DAT_14384fd30.SetCurrentDepthStencilTarget(0, BSGraphics::SRTM_NO_CLEAR, 0, false);
        DAT_14384fd30.SetCurrentViewportDefault();
        DAT_1467220e8->RenderEffect(ImageSpaceManager::EFFECT_SAO, 0, 37, 0);
    }

    if (DAT_1467220e8->ppEffectList[ImageSpaceManager::EFFECT_SAO_CS]->IsActive())
    {
        DAT_14384fd30.SetCurrentRenderTarget(0, -1, BSGraphics::SRTM_NO_CLEAR);
        DAT_14384fd30.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_NO_CLEAR);
        DAT_14384fd30.SetCurrentRenderTarget(2, -1, BSGraphics::SRTM_NO_CLEAR);
        DAT_14384fd30.SetCurrentRenderTarget(3, -1, BSGraphics::SRTM_NO_CLEAR);
        DAT_14384fd30.SetCurrentRenderTarget(4, -1, BSGraphics::SRTM_NO_CLEAR);
        DAT_14384fd30.SetCurrentRenderTarget(5, -1, BSGraphics::SRTM_NO_CLEAR);
        DAT_14384fd30.SetCurrentDepthStencilTarget(0, BSGraphics::SRTM_NO_CLEAR, 0, false);
        DAT_14384fd30.SetCurrentViewportDefault();
        DAT_1467220e8->RenderEffect(ImageSpaceManager::EFFECT_SAO_CS, 0, 37, 0);
    }

    if (NVHBAO::QEnabled())
    {
        DAT_1438c9930 = false;
        static_cast<ImageSpaceEffectScalableAmbientObscuranceCS*>(
            DAT_1467220e8->ppEffectList[ImageSpaceManager::EFFECT_SAO_CS])->ActivateFullResolution();
        DrawWorld::NvidiaHBAO();
    }

    SetRasterStateFillMode(BSGraphics::RASTER_STATE_FILL_MODE_SOLID);
    SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB);
    SetRasterStateDepthBiasMode(BSGraphics::RASTER_STATE_DEPTHBIAS_MODE_NONE);

    BSGraphics::gRenderer.SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_RGBA);

    DAT_14384fd30.SetCurrentRenderTarget(0, 33, BSGraphics::SRTM_CLEAR);
    if (DAT_146721bc7)
    {
        DAT_14384fd30.SetCurrentRenderTarget(1, 34, BSGraphics::SRTM_CLEAR);
    }
    else
    {
        DAT_14384fd30.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_NO_CLEAR);
    }
    DAT_14384fd30.SetCurrentRenderTarget(2, -1, BSGraphics::SRTM_NO_CLEAR);
    DAT_14384fd30.SetCurrentDepthStencilTarget(1, BSGraphics::SRTM_FORCE_COPY_RESTORE, 0, false);
    DAT_14384fd30.SetCurrentViewportDefault();

    DAT_146541ef0.SetCameraData(apCamera, aCameraJitter, 0.0f, 1.0f);
    BSGraphics::gRenderer.SetClearStencil(0);
    BSGraphics::gRenderer.Flush();
    BSGraphics::gRenderer.ClearDepthStencil(BSGraphics::CLEAR_DEPTH_STENCIL_TARGET_STENCIL);
    BSGraphics::gRenderer.SetClearColor(DAT_146722010.r, DAT_146722010.g, DAT_146722010.b, 1.0f);
    SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB);

    DAT_14384fd30.SetCurrentRenderTarget(0, 33, BSGraphics::SRTM_NO_CLEAR);
    if (DAT_146721bc7)
    {
        DAT_14384fd30.SetCurrentRenderTarget(1, 34, BSGraphics::SRTM_NO_CLEAR);
    }
    DAT_14384fd30.SetCurrentDepthStencilTarget(1, BSGraphics::SRTM_NO_CLEAR, 0, false);
    DAT_14384fd30.SetCurrentViewportDefault();

    for (unsigned int i = 0; i < apSSN->GetLightCount(); ++i)
    {
        BSLight* plight = FUN_1428117e0(apSSN, i);
        plight->TestFrustumCull(aCuller);
        if (plight->usFrustumCull != 0xFF)
        {
            unsigned int uiPass = (plight->kShape == BSLight::BSL_SHAPE_CONE) ? 0x400 : 0x4;
            if (plight->bAttenuationOnly)
            {
                uiPass |= 0x800;
            }
            else if (plight->bSpecular)
            {
                uiPass |= 0x200;
            }
            if (plight->bIgnoreRoughness)
            {
                uiPass |= 0x4000;
            }
            if (plight->bIgnoreRim)
            {
                uiPass |= 0x8000;
            }
            if (plight->spGoboTexture != 0)
            {
                uiPass |= 0x1000;
            }

            BSRenderPass temppass(DAT_1467331f8, 0, plight->QRenderGeometry(), uiPass, 1, &plight);
            temppass.ucLODMode = 0;
            temppass.uiPassEnum |= 0x100;

            SetDepthStencilExMode(BSGraphics::DEPTH_STENCIL_EX_DFLIGHT_STEP0);
            SetRasterStateCullMode(BSGraphics::RASTER_STATE_CULL_MODE_NONE);
            SetAlphaBlendMode(BSGraphics::ALPHA_BLEND_MODE_DISABLED);
            SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_DISABLED);
            BSGraphics::gRenderer.Flush();
            BSBatchRenderer::RenderPassImmediately(&temppass, temppass.uiPassEnum, false);

            temppass.uiPassEnum &= ~0x100u;
            SetDepthStencilExMode(BSGraphics::DEPTH_STENCIL_EX_DFLIGHT_STEP1);
            SetRasterStateCullMode(BSGraphics::RASTER_STATE_CULL_MODE_FRONT);
            SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB);
            SetAlphaBlendMode(BSGraphics::ALPHA_BLEND_MODE_ONE_ONE);
            BSGraphics::gRenderer.Flush();
            BSBatchRenderer::RenderPassImmediately(&temppass, temppass.uiPassEnum, false);
            BSBatchRenderer::EndPass();

            if (DAT_146721c1c == 32)
            {
                BSGeometry* pSphere = static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->spSphereShape;
                pSphere->m_kWorld.m_Translate = plight->spLight->m_kWorld.m_Translate;
                pSphere->m_kWorld.m_fScale = plight->spLight->m_kSpec.r;
                pSphere->m_kWorld.m_Rotate = DAT_143848810;
                SetAlphaBlendMode(BSGraphics::ALPHA_BLEND_MODE_ONE_ONE);
                BSShaderProperty::RenderPassArray* pPasses =
                    static_cast<BSShaderProperty*>(pSphere->spProperties[1].operator NiProperty*())->GetRenderPasses(pSphere, 0xFF, apAccumulator);
                BSBatchRenderer::RenderPassImmediately(pPasses->pPassList, pPasses->pPassList->uiPassEnum, false);
            }
        }

        BSBatchRenderer::EndPass();
        SetRasterStateCullMode(BSGraphics::RASTER_STATE_CULL_MODE_BACK);
        SetDepthStencilDepthMode(BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE);
        SetDepthStencilExMode(BSGraphics::DEPTH_STENCIL_EX_DISABLED);
        SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB);
        SetAlphaBlendMode(BSGraphics::ALPHA_BLEND_MODE_DISABLED);
    }

    for (unsigned int i = 0; i < apSSN->GetShadowLightCount(); ++i)
    {
        BSLight* plight = FUN_142811800(apSSN, i);
        BSShadowLight* pShadowLight = static_cast<BSShadowLight*>(plight);
        if (!(plight->spLight->m_uFlags & 1) && pShadowLight->UpdateCamerasI(apCamera))
        {
        apSSN->UpdateQueuedLight(pShadowLight);
        if (plight->usFrustumCull != 0xFF && !(plight->spLight->m_uFlags & 1))
        {

        SetAlphaBlendMode(BSGraphics::ALPHA_BLEND_MODE_DISABLED);
        BSCullingGroup kgroup;
        kgroup.StartAdding(apCamera);
        if (pShadowLight->uiSceneAccumSize == 0)
        {
            kgroup.Add(apSSN, apSSN->m_kWorldBound, 0);
        }
        pShadowLight->Accumulate(&kgroup);
        DAT_14384fd30.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_NO_CLEAR);
        pShadowLight->Render(7);
        kgroup.Cleanup(true, true);

        DAT_146541ef0.SetCameraData(apCamera, false, 0.0f, 1.0f);
        DAT_146721ae0 = apCamera;

        if (pShadowLight->pShadowMapData[0].iShadowMap != -1)
        {
        unsigned int uiPass;
        BSGeometry* pGeom;
        if (pShadowLight->GetIsDualParabolicLight())
        {
            uiPass = 0x8;
            pGeom = static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->spSphereShape;
        }
        else if (pShadowLight->GetIsParabolicLight())
        {
            uiPass = 0x10;
            pGeom = static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->spSphereShape;
        }
        else
        {
            uiPass = 0x20;
            pGeom = plight->QRenderGeometry();
        }

        if (plight->bAttenuationOnly)
        {
            uiPass |= 0x800;
        }
        else if (plight->bSpecular)
        {
            uiPass |= 0x200;
        }
        if (plight->bIgnoreRoughness)
        {
            uiPass |= 0x4000;
        }
        if (plight->bIgnoreRim)
        {
            uiPass |= 0x8000;
        }
        if (plight->spGoboTexture != 0)
        {
            uiPass |= 0x1000;
        }
        uiPass |= BSDFLightShaderCommonFeatures::ConvertFilterSettingToFeature(DAT_1438caf9c);

        SetDepthStencilDepthMode(BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TESTGREATEREQUAL);
        DAT_14384fd30.SetCurrentRenderTarget(0, 33, BSGraphics::SRTM_NO_CLEAR);
        if (DAT_146721bc7)
        {
            DAT_14384fd30.SetCurrentRenderTarget(1, 34, BSGraphics::SRTM_NO_CLEAR);
        }
        DAT_14384fd30.SetCurrentDepthStencilTarget(1, BSGraphics::SRTM_NO_CLEAR, 0, false);
        DAT_14384fd30.SetCurrentViewportDefault();
        BSGraphics::gRenderer.Flush();

        BSRenderPass temppass(DAT_1467331f8, 0, pGeom, uiPass, 1, &plight);
        temppass.ucLODMode = 0;
        temppass.uiPassEnum |= 0x100;

        SetDepthStencilExMode(BSGraphics::DEPTH_STENCIL_EX_DFLIGHT_STEP0);
        SetRasterStateCullMode(BSGraphics::RASTER_STATE_CULL_MODE_NONE);
        SetAlphaBlendMode(BSGraphics::ALPHA_BLEND_MODE_DISABLED);
        SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_DISABLED);
        BSGraphics::gRenderer.Flush();
        BSBatchRenderer::RenderPassImmediately(&temppass, temppass.uiPassEnum, false);

        temppass.uiPassEnum &= ~0x100u;
        SetDepthStencilExMode(BSGraphics::DEPTH_STENCIL_EX_DFLIGHT_STEP1);
        SetRasterStateCullMode(BSGraphics::RASTER_STATE_CULL_MODE_FRONT);
        SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB);
        BSGraphics::gRenderer.Flush();
        SetRasterStateCullMode(BSGraphics::RASTER_STATE_CULL_MODE_FRONT);
        SetAlphaBlendMode(BSGraphics::ALPHA_BLEND_MODE_ONE_ONE);
        BSBatchRenderer::RenderPassImmediately(&temppass, temppass.uiPassEnum, false);
        BSBatchRenderer::EndPass();
        SetDepthStencilExMode(BSGraphics::DEPTH_STENCIL_EX_DISABLED);

        if (DAT_146721c1c == 32)
        {
            pGeom->m_kWorld.m_Translate = plight->spLight->m_kWorld.m_Translate;
            if (pShadowLight->GetIsFrustumLight())
            {
                pGeom->m_kWorld.m_fScale = 1.0f;
                pGeom->m_kWorld.m_Rotate = plight->spLight->m_kWorld.m_Rotate;
            }
            else
            {
                pGeom->m_kWorld.m_fScale = plight->spLight->m_kSpec.r;
                pGeom->m_kWorld.m_Rotate = DAT_143848810;
            }
            BSShaderProperty::RenderPassArray* pPasses =
                static_cast<BSShaderProperty*>(pGeom->spProperties[1].operator NiProperty*())->GetRenderPasses(pGeom, 0xFF, apAccumulator);
            BSBatchRenderer::RenderPassImmediately(pPasses->pPassList, pPasses->pPassList->uiPassEnum, false);
        }
        }
    }
        }
        }

    DAT_14384fd30.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_NO_CLEAR);
    DAT_14384fd30.SetCurrentRenderTarget(0, auiOutputTarget, BSGraphics::SRTM_NO_CLEAR);
    DAT_14384fd30.SetCurrentDepthStencilTarget(auiDepthBuffer, BSGraphics::SRTM_NO_CLEAR, 0, false);
    DAT_14384fd30.SetCurrentViewportDefault();

    unsigned int uiCompositePass = 0x28;
    if (!apAccumulator->QPassesWithinRange(6, 0, 0xFFFFFFFF))
    {
        uiCompositePass = 0x68;
    }
    if (DAT_1467220e8->ppEffectList[ImageSpaceManager::EFFECT_AO]->IsActive() ||
        DAT_1467220e8->ppEffectList[ImageSpaceManager::EFFECT_SAO]->IsActive() ||
        static_cast<ImageSpaceEffectScalableAmbientObscuranceCS*>(
            DAT_1467220e8->ppEffectList[ImageSpaceManager::EFFECT_SAO_CS])->AOEnabled)
    {
        uiCompositePass |= 0x200;
    }
    if (pActiveSSN->fWorldWetnessLevel > 0.0f)
    {
        uiCompositePass |= 0x20000;
    }
    if (aRenderAlphaMask)
    {
        uiCompositePass |= 0x100000;
    }

    BSRenderPass temppass(
        DAT_146732948,
        0,
        static_cast<BSDFCompositeShader*>(BSShaderManager::GetShader(6))->spScreenTriShape,
        uiCompositePass,
        0,
        0);
    temppass.ucLODMode = 0;
    BSBatchRenderer::RenderPassImmediately(&temppass, temppass.uiPassEnum, false);
    BSBatchRenderer::EndPass();

    apAccumulator->RenderBatches(6, false, -1);

    if ((uiCompositePass & 0x40) == 0)
    {
        BSRenderPass temppass2(
            DAT_146732948,
            0,
            static_cast<BSDFCompositeShader*>(BSShaderManager::GetShader(6))->spScreenTriShape,
            0x40,
            0,
            0);
        temppass2.ucLODMode = 0;
        BSBatchRenderer::RenderPassImmediately(&temppass2, temppass2.uiPassEnum, false);
        BSBatchRenderer::EndPass();
    }

    SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB);
    apAccumulator->RenderBatches(0, false, -1);
    DAT_14384fd30.SetCurrentRenderTarget(1, 32, BSGraphics::SRTM_NO_CLEAR);
    apAccumulator->RenderBatchesInOrder(7, true);
    apAccumulator->RenderGeometryGroup(14, false);
    DAT_14384fd30.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_NO_CLEAR);
    apAccumulator->SortAlphaPasses();
    if (DAT_146721ccc == 3)
    {
        apAccumulator->RenderAlphaGeometry();
    }
    apAccumulator->RenderGeometryGroup(8, false);
    BSShaderAccumulator::FinishAccumulating_Standard_PostResolveDepth(apAccumulator);

    if (static_cast<int>(apAccumulator->BatchRenderer.pGeometryGroupsA[15]->uiCount) > 0)
    {
        DAT_1467220e8->RenderEffect(ImageSpaceManager::EFFECT_TOP_LEVEL_END, 1, 2, 0);
        DAT_14384fd30.SetCurrentRenderTarget(0, 1, BSGraphics::SRTM_NO_CLEAR);
        DAT_14384fd30.SetCurrentDepthStencilTarget(1, BSGraphics::SRTM_NO_CLEAR, 0, false);
        apAccumulator->RenderGeometryGroup(15, false);
    }

    apAccumulator->RenderGeometryGroup(18, false);
}
}   // namespace f4m_14281b3c0
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
