// src/f4staging/f4blk_1428d0000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428d3e70
namespace f4m_1428d3e70 {
class BSTriShape;
class ImageSpaceEffectParam {};

class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    void SetBlurClearMode();
    void SetPixelConstant(int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
    char unk00[0x80];
    int iDispatchX;   // 0x80: compute thread-group counts; names are guesses
    int iDispatchY;   // 0x84
};

namespace BSGraphics {
enum TextureFilterMode { TEXTURE_FILTER_NEAREST, TEXTURE_FILTER_BILERP };

class RenderTargetManager {
public:
    void SetCurrentViewportForceToRenderTargetDimensions();
    void SetCurrentViewportDefault();
    void AcquireRenderTarget(int aRenderTarget);
    void ReleaseRenderTarget(int aRenderTarget);
    void ReleaseDepthStencil(int aDepthTarget);
    void SetTextureRenderTarget(unsigned int aStage, int aRenderTarget, bool aCopy);
};

// A texture as the renderer sees it.
struct Texture {
    void* pResourceView;
    char unk08[0x34];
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
    char unk1c[0x220 - 0x1c];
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
    char unk0000[0x1b70];
    RendererShadowState kShadowState;
};
}

extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern bool FUN_141d32d00(BSGraphics::RenderTargetManager* self, int aDepthStencilTarget);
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
    virtual void Dispatch(ImageSpaceEffectParam* apParam, bool abA, unsigned int auiB, void* apC);   // slot 2: name and parameter types are guesses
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
    char unk58[0x48];
    bool bIsComputeShader;        // 0xa0: name is a guess
    char unka1[7];
    bool bUseDynamicResolution;   // 0xa8
};

class ImageSpaceEffectHDRCS : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// The image-space manager.
struct ImageSpaceManager {
    char unk00[0x10];
    NiTPrimitiveArray<ImageSpaceEffect*> kEffects;
    BSTriShape* pScreenTriShape;
    char unk30[0x58];
    float fBloomScale0;
    float fBloomScale1;
    char unk90[0x48];
    float fBlurRadius;
};

struct NiSourceTexture {
    char unk00[0x38];
    BSGraphics::Texture* pRendererTexture;
};

extern ImageSpaceManager* DAT_1467220e8;
extern bool DAT_146733430;
extern ImageSpaceTexture DAT_1438cb8f8;
extern float DAT_143850cb8, DAT_143850cbc;
extern int DAT_146733434;
extern float DAT_14673342c;
extern float DAT_1438cb894, DAT_1438cb898;
extern bool DAT_1438cb8d4;
extern NiSourceTexture* DAT_146541fa8;

// The PDB names the five textures and iwidth, iheight, iBlurWidth, iBlurHeight, iw, ih. Every other local here
// (itarget, bfirst, idownsample, the float sizes, the rounded-size temporaries, the effect and parameter pointers)
// is register or stack state the listing shows without a PDB name; those names are mine.
// src: PC_PDB_2019 0x1428d3e70
void ImageSpaceEffectHDRCS::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    ImageSpaceTexture pdst;
    ImageSpaceTexture pblursrc;
    ImageSpaceTexture blurswap;
    ImageSpaceTexture psrc;
    ImageSpaceTexture bloom;

    if (bParamsChanged)
        bParamsChanged = UpdateParams(apParam);
    if (DAT_146733430) {
        if (DAT_1438cb8f8.iRenderTarget >= 0)
            DAT_1438cb8f8.ClearTexture();
        DAT_146733430 = false;
    }
    FUN_1428cd920(&bloom, 0x45);
    bloom.AcquireTarget();
    int itarget = 0x46;
    FUN_1428cd920(&pblursrc, itarget);
    FUN_1428cd920(&pdst, FUN_1428cda60(pTextures.GetAt(1)));
    DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
    DAT_14384fd30.SetCurrentViewportDefault();

    int iwidth, iheight;
    pdst.GetDimensions(iwidth, iheight);
    int iBlurWidth = iwidth / 2;
    int iBlurHeight = iheight / 2;
    float fwidth = static_cast<float>(iwidth);
    float fheight = static_cast<float>(iheight);
    pblursrc.GetDimensions(iwidth, iheight);

    BSTriShape* pgeometry = DAT_1467220e8->pScreenTriShape;
    ImageSpaceEffect* peffect = pEffectList.GetAt(4);
    ImageSpaceShaderParam* pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(4));
    pparam->SetBlurClearMode();
    peffect->SetTexture(0, &pblursrc, BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(1, &pdst, BSGraphics::TEXTURE_FILTER_BILERP);
    if (!peffect->bIsComputeShader) {
        pparam->SetPixelConstant(1, 1.0f / fwidth, 1.0f / fheight, 0.0f, 0.0f);
        pparam->SetPixelConstant(0, DAT_143850cb8, DAT_143850cbc, 1.0f / DAT_143850cb8, 1.0f / DAT_143850cbc);
        peffect->Render(pgeometry, pparam);
    } else {
        pparam->SetPixelConstant(2, 1.0f / fwidth, 1.0f / fheight, 0.0f, 0.0f);
        pparam->SetPixelConstant(1, DAT_143850cb8, DAT_143850cbc, 1.0f / DAT_143850cb8, 1.0f / DAT_143850cbc);
        pparam->SetPixelConstant(0, static_cast<float>(iBlurWidth), static_cast<float>(iBlurHeight), 1.0f / static_cast<float>(iBlurWidth),
                                 1.0f / static_cast<float>(iBlurHeight));
        pparam->iDispatchX = (iBlurWidth - 1) / 2 + 1;
        pparam->iDispatchY = (iBlurHeight - 1) / 2 + 1;
        peffect->Dispatch(pparam, false, 0, 0);
    }
    blurswap = pdst = pblursrc;

    bool bfirst = true;
    while (iwidth > 1 || iheight > 1) {
        iBlurWidth = (iwidth % 2 == 0) ? iwidth / 2 : iwidth / 2 + 1;
        iBlurHeight = (iheight % 2 == 0) ? iheight / 2 : iheight / 2 + 1;
        int idownsample;
        if (iwidth / 64 > 1 && iheight / 64 > 1) {
            idownsample = 3;
            // The rounded-up sizes go through their own locals (here and in the quarter step): written straight
            // into iwidth and iheight the code is the same but the target counter and the effect pointer swap
            // rsi and rdi.
            int ipw = (iwidth % 64) ? iwidth / 64 + 1 : iwidth / 64;
            iwidth = ipw;
            int iph = (iheight % 64) ? iheight / 64 + 1 : iheight / 64;
            iheight = iph;
            itarget += 3;
        } else {
            idownsample = 1;
            int iqw = (iwidth % 4) ? iwidth / 4 + 1 : iwidth / 4;
            if (iqw < 1)
                iqw = 1;
            iwidth = iqw;
            int iqh = (iheight % 4) ? iheight / 4 + 1 : iheight / 4;
            if (iqh < 1)
                iqh = 1;
            iheight = iqh;
            itarget++;
        }
        if (iheight == 1 && iwidth == 1) {
            DAT_146733434 = 1 - DAT_146733434;
            itarget += DAT_146733434;
        }
        FUN_1428cd920(&pblursrc, itarget);
        DAT_14384fd30.AcquireRenderTarget(itarget);
        DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
        if (DAT_1438cb8f8.iRenderTarget < 0 || iheight > 1 || iwidth > 1) {
            if (bfirst) {
                peffect = pEffectList.GetAt(5);
                pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(5));
                pparam->SetPixelConstant(0, static_cast<float>(iBlurWidth), static_cast<float>(iBlurHeight), 1.0f / static_cast<float>(iBlurWidth),
                                         1.0f / static_cast<float>(iBlurHeight));
                pparam->SetBlurClearMode();
                peffect->SetTexture(1, &pdst, BSGraphics::TEXTURE_FILTER_BILERP);
            } else {
                peffect = pEffectList.GetAt(6);
                pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(6));
                pparam->SetPixelConstant(0, static_cast<float>(iBlurWidth), static_cast<float>(iBlurHeight), 1.0f / static_cast<float>(iBlurWidth),
                                         1.0f / static_cast<float>(iBlurHeight));
                pparam->SetBlurClearMode();
                peffect->SetTexture(1, &pdst, BSGraphics::TEXTURE_FILTER_NEAREST);
            }
            int iw, ih;
            pdst.GetDimensions(iw, ih);
            float fw = static_cast<float>(iw);
            float fh = static_cast<float>(ih);
            peffect->SetTexture(0, &pblursrc, BSGraphics::TEXTURE_FILTER_NEAREST);
            DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
            pparam->SetPixelConstant(2, 1.0f / fw, 1.0f / fh, 0.0f, 0.0f);
            pparam->SetPixelConstant(1, 1.0f, 1.0f, 1.0f, 1.0f);
            if (idownsample == 3) {
                pparam->iDispatchX = (iBlurWidth - 1) / 32 + 1;
                pparam->iDispatchY = (iBlurHeight - 1) / 32 + 1;
            } else {
                pparam->iDispatchX = (iBlurWidth - 1) / 2 + 1;
                pparam->iDispatchY = (iBlurHeight - 1) / 2 + 1;
            }
            peffect->Dispatch(pparam, false, 0, 0);
            pdst = pblursrc;
        }
        bfirst = false;
    }

    if (DAT_1438cb8f8.iRenderTarget < 0) {
        DAT_1438cb8f8 = pdst;
    } else {
        int iw, ih;
        pdst.GetDimensions(iw, ih);
        float fw = static_cast<float>(iw);
        float fh = static_cast<float>(ih);
        iBlurWidth = (iw % 2 == 0) ? iw / 2 : iw / 2 + 1;
        iBlurHeight = (ih % 2 == 0) ? ih / 2 : ih / 2 + 1;
        peffect = pEffectList.GetAt(8);
        pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.GetAt(8));
        pparam->SetBlurClearMode();
        peffect->SetTexture(0, &pblursrc, BSGraphics::TEXTURE_FILTER_NEAREST);
        peffect->SetTexture(1, &pdst, BSGraphics::TEXTURE_FILTER_BILERP);
        peffect->SetTexture(2, &DAT_1438cb8f8, BSGraphics::TEXTURE_FILTER_NEAREST);
        DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
        pparam->SetPixelConstant(2, fw, fh, 1.0f / fw, 1.0f / fh);
        if (!peffect->bIsComputeShader) {
            peffect->Render(pgeometry, pparam);
        } else {
            pparam->iDispatchX = (iBlurWidth - 1) / 2 + 1;
            pparam->iDispatchY = (iBlurHeight - 1) / 2 + 1;
            peffect->Dispatch(pparam, false, 0, 0);
        }
        DAT_1438cb8f8 = pblursrc;
    }

    FUN_1428cd920(&psrc, 0x44);
    DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
    ImageSpaceManager* pmanager = DAT_1467220e8;
    DAT_1438cb894 = pmanager->fBloomScale0;
    DAT_1438cb898 = pmanager->fBloomScale1;
    DAT_14673342c = 6.0f;
    int ibw, ibh;
    blurswap.GetDimensions(ibw, ibh);
    int ieffect;
    if (ibw <= 320 && ibh <= 180)
        ieffect = 0x2c;
    else if (ibw <= 480 && ibh <= 270)
        ieffect = 0x2d;
    else
        ieffect = 0x2e;
    peffect = DAT_1467220e8->kEffects.GetAt(ieffect);
    peffect->SetTexture(0, &bloom, BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(1, &blurswap, BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(2, &psrc, BSGraphics::TEXTURE_FILTER_NEAREST);
    peffect->SetTexture(3, &DAT_1438cb8f8, BSGraphics::TEXTURE_FILTER_NEAREST);
    for (unsigned int i = 0; i < peffect->pEffectList.GetSize(); i++)
        peffect->pEffectList.GetAt(i)->bUseDynamicResolution = false;
    DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
    bloom.GetDimensions(iwidth, iheight);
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
    peffect->SetTexture(3, &DAT_1438cb8f8, BSGraphics::TEXTURE_FILTER_NEAREST);
    GetRendererShadowState().SetTextureFilterMode(3, 0);
    if (DAT_1438cb8d4) {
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
}   // namespace f4m_1428d3e70
