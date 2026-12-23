// src/f4staging/f4blk_142860000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142869130
namespace f4m_142869130 {
class BSTriShape;
class ImageSpaceEffectParam {};

class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    void SetBlurClearMode();
    void SetPixelConstant(int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
};

namespace BSGraphics {
enum TextureFilterMode { TEXTURE_FILTER_NEAREST, TEXTURE_FILTER_BILERP };

class RenderTargetManager {
public:
    void SetCurrentViewportForceToRenderTargetDimensions();
    void AcquireRenderTarget(int aRenderTarget);
    void ReleaseRenderTarget(int aRenderTarget);
    void ReleaseDepthStencil(int aDepthTarget);
    void SetTextureRenderTarget(unsigned int aStage, int aRenderTarget, bool aCopy);
};

// A texture as the renderer sees it.
struct Texture {
    void* pResourceView;
    char resourceState[0x34];
    unsigned char ucMinLOD;
};

// The texture bindings of one shader stage.
struct TextureStageState {
    unsigned uiAddressMode[16];
    unsigned uiFilterMode[16];
    void* pResourceViews[16];
    unsigned uiMinLOD[16];
};

// The renderer state a thread sets before it draws.
struct RendererShadowState {
    unsigned uiStateUpdateFlags[3];
    unsigned uiPSResourceModifiedBits, uiPSSamplerModifiedBits;
    unsigned uiResourceModifiedBits, uiSamplerModifiedBits;
    char pipelineState[0x220 - 0x1c];
    TextureStageState kPSTextures;
    TextureStageState kTextures;

    void SetTextureFilterMode(unsigned auiStage, unsigned auiMode)
    {
        if (kTextures.uiFilterMode[auiStage] != auiMode) {
            uiSamplerModifiedBits |= 1 << auiStage;
            kTextures.uiFilterMode[auiStage] = auiMode;
        }
    }
    void SetTexture(unsigned auiStage, const Texture* apTexture, void* apView)
    {
        if (kTextures.pResourceViews[auiStage] != apView) {
            uiResourceModifiedBits |= 1 << auiStage;
            kTextures.pResourceViews[auiStage] = apView;
            if (apTexture && kTextures.uiMinLOD[auiStage] != apTexture->ucMinLOD) {
                kTextures.uiMinLOD[auiStage] = apTexture->ucMinLOD;
                uiSamplerModifiedBits |= 1 << auiStage;
            }
        }
    }
};

struct Context {
    char threadState[0x1b70];
    RendererShadowState kShadowState;
};
}

extern BSGraphics::RenderTargetManager DAT_14384fd30;
// The acquisition query receives the manager first and the target number second.
extern bool FUN_141d32d00(const BSGraphics::RenderTargetManager* self, int aDepthStencilTarget);
extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;
extern BSGraphics::Context* DAT_1461ddc68;

inline BSGraphics::RendererShadowState& GetRendererShadowState()
{
    return DAT_146a8cb20 ? DAT_146a8cb20->kShadowState : DAT_1461ddc68->kShadowState;
}

// A render target, depth buffer or texture bound to an image-space pass.
class ImageSpaceTexture {
public:
    bool bForceAniso;
    void* pTexture;
    int iRenderTarget, iDepthBuffer, iStencilBuffer;
    unsigned iFilterMode, iClampMode;
    bool bAcquiredTarget;

    ImageSpaceTexture() : bForceAniso(false), pTexture(0), iRenderTarget(-1), iDepthBuffer(-1), iStencilBuffer(-1), iFilterMode(0), iClampMode(0), bAcquiredTarget(false) {}
    ~ImageSpaceTexture();
    ImageSpaceTexture& operator=(ImageSpaceTexture& aTex);
    void ClearTexture();
    void AcquireTarget();
    void GetDimensions(int& auiWidth_out, int& auiHeight_out) const;
    void ReleaseTarget()
    {
        if (bAcquiredTarget) {
            if (iRenderTarget >= 0)
                DAT_14384fd30.ReleaseRenderTarget(iRenderTarget);
            else if (iDepthBuffer >= 0)
                DAT_14384fd30.ReleaseDepthStencil(iDepthBuffer);
            else if (iStencilBuffer >= 0)
                DAT_14384fd30.ReleaseDepthStencil(iStencilBuffer);
        }
        bAcquiredTarget = false;
    }
};

extern void FUN_1428cd920(ImageSpaceTexture* self, int aiRenderTarget);
extern int FUN_1428cda60(const ImageSpaceTexture* self);

// Gamebryo's pointer array.
template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);

    void SetTexture(int aiIndex, ImageSpaceTexture* apTex, BSGraphics::TextureFilterMode aiFilterMode);

    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
    char effectState[0x50];
    bool bUseDynamicResolution;
};

class ImageSpaceEffectHDR : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// The image-space manager.
struct ImageSpaceManager {
    char managerState[0x10];
    NiTPrimitiveArray<ImageSpaceEffect*> kEffects;
    BSTriShape* pScreenTriShape;
    char screenState[0x58];
    float fBloomScale0;
    float fBloomScale1;
    char imageSettings[0x48];
    float fBlurRadius;
};

struct NiSourceTexture {
    char sourceState[0x38];
    BSGraphics::Texture* pRendererTexture;
};

extern ImageSpaceManager* DAT_1467220e8;
extern bool DAT_146723bae;
extern ImageSpaceTexture DAT_1438c9838;
extern float DAT_143850cb8, DAT_143850cbc;
extern int DAT_146723bb0;
extern bool DAT_146732e57;
extern float DAT_146732e50;
extern float DAT_1438ca588, DAT_1438ca58c;
extern bool DAT_1438c9814;
extern NiSourceTexture* DAT_146541fa8;

struct BlurRange {
    enum {
        FirstPixel = 0x25, LastPixel = 0x2b,
        FirstCompute = 0x36, LastCompute = 0x3c
    };
    int pixel, compute;
};

inline int GetFirstBlurEffect()
{
    return DAT_146732e57 ? BlurRange::FirstCompute : BlurRange::FirstPixel;
}

inline bool IsBlurEffect(int aiEffect)
{
    int index = aiEffect - BlurRange::FirstCompute;
    if (!DAT_146732e57) {
        index = aiEffect - BlurRange::FirstPixel;
    } else {
        return index >= 0 && index <= BlurRange::LastCompute - BlurRange::FirstCompute;
    }
    bool bBlur = false;
    if (index >= 0 && index <= BlurRange::LastPixel - BlurRange::FirstPixel)
        bBlur = true;
    return bBlur;
}

// src: PC_PDB_2019 0x142869130
void ImageSpaceEffectHDR::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    ImageSpaceTexture pdst;
    ImageSpaceTexture pblursrc;
    ImageSpaceTexture blurswap;
    ImageSpaceTexture psrc;
    ImageSpaceTexture bloom;

    if (bParamsChanged)
        bParamsChanged = UpdateParams(apParam);
    if (DAT_146723bae) {
        if (DAT_1438c9838.iRenderTarget >= 0)
            DAT_1438c9838.ClearTexture();
        DAT_146723bae = false;
    }
    FUN_1428cd920(&bloom, 0x45);
    bloom.AcquireTarget();
    FUN_1428cd920(&pblursrc, 0x46);
    FUN_1428cd920(&pdst, FUN_1428cda60(pTextures.GetAt(1)));
    DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();

    int iwidth, iheight;
    pdst.GetDimensions(iwidth, iheight);
    float fwidth = static_cast<float>(iwidth);
    float fheight = static_cast<float>(iheight);
    pblursrc.GetDimensions(iwidth, iheight);

    BSTriShape* pgeometry = DAT_1467220e8->pScreenTriShape;
    ImageSpaceEffect* peffect = pEffectList.GetAt(4);
    ImageSpaceShaderParam* pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(4));
    pparam->SetBlurClearMode();
    peffect->SetTexture(0, &pblursrc, BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(1, &pdst, BSGraphics::TEXTURE_FILTER_BILERP);
    pparam->SetPixelConstant(1, 1.0f / fwidth, 1.0f / fheight, 0.0f, 0.0f);
    pparam->SetPixelConstant(0, DAT_143850cb8, DAT_143850cbc, 2.0f / (static_cast<float>(iwidth) * DAT_143850cb8),
                             2.0f / (static_cast<float>(iheight) * DAT_143850cbc));
    peffect->Render(pgeometry, pparam);
    blurswap = pdst = pblursrc;

    int itarget = 0x47;
    bool bfirst = true;
    while (iwidth > 1 || iheight > 1) {
        int iquarter = iwidth / 4;
        if (iwidth % 4)
            iquarter++;
        iwidth = iquarter;
        if (iwidth < 1)
            iwidth = 1;
        iquarter = iheight / 4;
        if (iheight % 4)
            iquarter++;
        iheight = iquarter;
        if (iheight < 1)
            iheight = 1;
        if (iheight == 1 && iwidth == 1) {
            DAT_146723bb0 = 1 - DAT_146723bb0;
            itarget += DAT_146723bb0;
        }
        FUN_1428cd920(&pblursrc, itarget);
        DAT_14384fd30.AcquireRenderTarget(itarget);
        DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
        itarget++;
        if (DAT_1438c9838.iRenderTarget < 0 || iheight > 1 || iwidth > 1) {
            if (bfirst) {
                peffect = pEffectList.GetAt(5);
                pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(5));
                pparam->SetBlurClearMode();
                peffect->SetTexture(1, &pdst, BSGraphics::TEXTURE_FILTER_BILERP);
            } else {
                peffect = pEffectList.GetAt(6);
                pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(6));
                pparam->SetBlurClearMode();
                peffect->SetTexture(1, &pdst, BSGraphics::TEXTURE_FILTER_NEAREST);
            }
            int iw, ih;
            pdst.GetDimensions(iw, ih);
            float fw = static_cast<float>(iw);
            float fh = static_cast<float>(ih);
            peffect->SetTexture(0, &pblursrc, BSGraphics::TEXTURE_FILTER_NEAREST);
            DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
            pparam->SetPixelConstant(1, 1.0f / fw, 1.0f / fh, 0.0f, 0.0f);
            pparam->SetPixelConstant(0, 1.0f, 1.0f, 1.0f, 1.0f);
            peffect->Render(pgeometry, pparam);
            pdst = pblursrc;
        }
        bfirst = false;
    }

    if (DAT_1438c9838.iRenderTarget < 0) {
        DAT_1438c9838 = pdst;
    } else {
        int iw, ih;
        pdst.GetDimensions(iw, ih);
        float fw = static_cast<float>(iw);
        float fh = static_cast<float>(ih);
        peffect = pEffectList.GetAt(8);
        pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(8));
        pparam->SetBlurClearMode();
        peffect->SetTexture(0, &pblursrc, BSGraphics::TEXTURE_FILTER_NEAREST);
        peffect->SetTexture(1, &pdst, BSGraphics::TEXTURE_FILTER_BILERP);
        peffect->SetTexture(2, &DAT_1438c9838, BSGraphics::TEXTURE_FILTER_NEAREST);
        DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
        pparam->SetPixelConstant(2, 1.0f / fw, 1.0f / fh, 0.0f, 0.0f);
        peffect->Render(pgeometry, pparam);
        DAT_1438c9838 = pblursrc;
    }

    FUN_1428cd920(&psrc, 0x44);
    DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
    ImageSpaceManager* pmanager = DAT_1467220e8;
    DAT_1438ca588 = pmanager->fBloomScale0;
    DAT_1438ca58c = pmanager->fBloomScale1;
    const BlurRange blur = {
        BlurRange::LastPixel - BlurRange::FirstPixel,
        BlurRange::LastCompute - BlurRange::FirstCompute
    };
    int itype = DAT_146732e57 ? blur.compute : blur.pixel;
    DAT_146732e50 = static_cast<float>(itype + 1);
    int ieffect = GetFirstBlurEffect() + itype;
    peffect = pmanager->kEffects.GetAt(ieffect);
    peffect->SetTexture(0, &bloom, BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(1, &blurswap, BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(2, &psrc, BSGraphics::TEXTURE_FILTER_NEAREST);
    if (IsBlurEffect(ieffect))
        peffect->SetTexture(3, &DAT_1438c9838, BSGraphics::TEXTURE_FILTER_NEAREST);
    for (unsigned int i = 0; i < peffect->pEffectList.GetSize(); i++)
        peffect->pEffectList.GetAt(i)->bUseDynamicResolution = false;
    DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
    peffect->Render(pgeometry, pparam);
    for (unsigned int i = 0; i < peffect->pEffectList.GetSize(); i++)
        peffect->pEffectList.GetAt(i)->bUseDynamicResolution = true;

    if (DAT_1467220e8->fBlurRadius > 0.0f) {
        peffect = pEffectList.GetAt(3);
        pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(3));
    } else {
        peffect = pEffectList.GetAt(2);
        pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(2));
    }
    peffect->SetTexture(0, pTextures.GetAt(0), BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(1, &bloom, BSGraphics::TEXTURE_FILTER_BILERP);
    peffect->SetTexture(2, pTextures.GetAt(1), BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(3, &DAT_1438c9838, BSGraphics::TEXTURE_FILTER_NEAREST);
    GetRendererShadowState().SetTextureFilterMode(3, 0);
    if (DAT_1438c9814) {
        DAT_14384fd30.SetTextureRenderTarget(3, 0x1e, false);
    } else {
        const BSGraphics::Texture* ptexture = DAT_146541fa8->pRendererTexture;
        GetRendererShadowState().SetTexture(3, ptexture, ptexture ? ptexture->pResourceView : 0);
    }
    peffect->bUseDynamicResolution = true;
    peffect->Render(apGeometry, pparam);

    bloom.ReleaseTarget();
    for (int i = 0x47; i < itarget; i++) {
        if (FUN_141d32d00(&DAT_14384fd30, i))
            DAT_14384fd30.ReleaseRenderTarget(i);
    }
}
}   // namespace f4m_142869130
