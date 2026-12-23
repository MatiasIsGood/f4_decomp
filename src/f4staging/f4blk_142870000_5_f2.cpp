// src/f4staging/f4blk_142870000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142875340
namespace f4m_142875340 {
class BSTriShape;
class ImageSpaceEffectParam {};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    char unk00[0xc];
    bool unk0c;
};

// A render target, depth buffer or texture bound to an image-space pass.
class ImageSpaceTexture {
public:
    bool bForceAniso;
    void* pTexture;
    int iRenderTarget, iDepthBuffer, iStencilBuffer;
    unsigned iFilterMode, iClampMode;
    bool bAcquiredTarget;
    ImageSpaceTexture() : bForceAniso(false), pTexture(0), iRenderTarget(-1), iDepthBuffer(-1), iStencilBuffer(-1), iFilterMode(0), iClampMode(0), bAcquiredTarget(false) {}
};

// Gamebryo's pointer array: the element count is kept beside the highest used index.
template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;

    void SetAt(unsigned short usIndex, const T& element)
    {
        if (usIndex >= m_usSize) {
            m_usSize = usIndex + 1;
            if (element != T(0))
                m_usESize++;
        } else {
            if (element != T(0)) {
                if (m_pBase[usIndex] == T(0))
                    m_usESize++;
            } else {
                if (m_pBase[usIndex] != T(0))
                    m_usESize--;
            }
        }
        m_pBase[usIndex] = element;
    }
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
};

class ImageSpaceEffectBokehDepthOfField : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

namespace BSGraphics {
class RenderTargetManager;
}

extern void FUN_1428cd940(ImageSpaceTexture* self, int aiDepthBuffer);
extern void FUN_141d329d0(BSGraphics::RenderTargetManager* self, int aRenderTarget);
extern void FUN_14282c460(ImageSpaceShaderParam* self, int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
extern void FUN_14282c3e0(ImageSpaceShaderParam* self, int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
extern int FUN_1428cda60(const ImageSpaceTexture* self);
extern void FUN_1428cd920(ImageSpaceTexture* self, int aiRenderTarget);
extern void FUN_1428cf2d0(ImageSpaceEffect* self, int aiIndex, ImageSpaceTexture* apTex, int aiFilterMode);
extern void FUN_1428cda90(ImageSpaceTexture* self);
extern void FUN_1428cd910(ImageSpaceTexture* self);   // ImageSpaceTexture::~ImageSpaceTexture

// Depth of field values an image-space modifier instance supplies.
struct DepthOfFieldOverride {
    char unk00[0x40];
    float fStrength;
    float fDistance;
    float fRange;
    float fMode;
};

// The image-space manager's current base data.
struct ImageSpaceState {
    char unk000[0x70];
    DepthOfFieldOverride* pOverride;
    char unk078[0x94];
    float fStrength;
    float fDistance;
    float fRange;
    float fVignetteRadius;
    float fVignetteStrength;
    float fMode;
};

struct CameraState {
    char unk000[0x170];
    float fNear;
    float fFar;
};

extern ImageSpaceState* DAT_1467220e8;
extern int DAT_146721ccc;
extern unsigned DAT_146541f68, DAT_146541f6c;
extern CameraState* DAT_146721ae0;
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern bool DAT_143850cd8;
struct NiColor {
    float r, g, b;
};
struct NiColorA {
    float r, g, b, a;
    NiColorA() {}
    NiColorA(float R, float G, float B, float A) : r(R), g(G), b(B), a(A) {}
    NiColorA operator*(const NiColorA& o) const { return NiColorA(r * o.r, g * o.g, b * o.b, a * o.a); }
};
extern NiColorA DAT_146732d40;
extern NiColorA DAT_146723070;
extern NiColor DAT_146732d50;

// src: PC_PDB_2019 0x142875340
void ImageSpaceEffectBokehDepthOfField::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    ImageSpaceState* pstate = DAT_1467220e8;
    DepthOfFieldOverride* poverride = pstate->pOverride;
    unsigned uiMode;
    bool bHasOverride;
    bool bOverride;
    if (poverride && DAT_146721ccc == 3) {
        uiMode = static_cast<unsigned>(poverride->fMode);
        bHasOverride = true;
        bOverride = bHasOverride;
    } else {
        uiMode = static_cast<unsigned>(pstate->fMode);
        bHasOverride = false;
        bOverride = false;
    }
    float fVignetteStrength = pstate->fVignetteStrength;
    bool bVignette = fVignetteStrength > 0.0f;
    unsigned uiType = uiMode & 3;
    if (uiType == 3 && !bVignette)
        return;

    float fWidth = static_cast<float>(DAT_146541f68);
    float fHeight = static_cast<float>(DAT_146541f6c);
    float fHalfWidth = fWidth * 0.5f;
    float fNear = DAT_146721ae0->fNear;
    float fFar = DAT_146721ae0->fFar;
    float fHalfHeight = fHeight * 0.5f;
    float fStrength, fDistance, fRange;
    if (bHasOverride) {
        fStrength = poverride->fStrength;
        fDistance = poverride->fDistance;
        fRange = poverride->fRange;
    } else {
        fStrength = pstate->fStrength;
        fDistance = pstate->fDistance;
        fRange = pstate->fRange;
    }
    if (fStrength == 0.0f && !bVignette)
        return;

    fRange = fRange > 1.0f ? fRange : 1.0f;
    float fBlurFar = (uiMode & 4) > 0 ? 1.0f : 0.0f;
    float fHalfRange = fRange * 0.05f;
    float fNearEdge = fDistance - fHalfRange;
    float fFarEdge = fHalfRange + fDistance;
    if (uiType == 1)
        fFarEdge = fFar;
    else if (uiType == 2)
        fNearEdge = 0.0f;
    float fVignetteRadius = pstate->fVignetteRadius * 0.01f;
    unsigned uiSamples = uiMode >> 3;
    if (uiSamples == 0)
        uiSamples = 3;
    float fPixelX = 1.0f / fHalfWidth;
    float fPixelY = 1.0f / fHalfHeight;
    fPixelY *= 0.81915206f;
    float fSamples = static_cast<float>(uiSamples);
    float fDepthScale = fNear * 2.0f * fFar;
    float fDepthSum = fFar + fNear;
    float fDepthRange = fFar - fNear;
    float fPixelXSkew = fPixelX * 0.57357645f;

    ImageSpaceTexture pdst;
    ImageSpaceTexture psrc;
    ImageSpaceTexture psrc2;
    ImageSpaceTexture depthtex;
    auto &textures = pTextures;
    FUN_1428cd940(&depthtex, 1);
    textures.SetAt(3, &depthtex);
    FUN_141d329d0(&DAT_14384fd30, 0x54);
    FUN_141d329d0(&DAT_14384fd30, 0x55);

    ImageSpaceShaderParam* pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.m_pBase[0]);
    FUN_14282c460(pparam, 0, fNearEdge, fFarEdge, fRange, fRange);
    FUN_14282c460(pparam, 1, fPixelX, fPixelXSkew, fPixelY, fSamples);
    FUN_14282c460(pparam, 2, fVignetteRadius, fVignetteStrength, fStrength, fBlurFar);
    FUN_14282c460(pparam, 3, fDepthScale, fDepthSum, fDepthRange, fFar);
    FUN_14282c3e0(pparam, 0, fWidth, fHeight, fHalfWidth, fHalfHeight);
    if (DAT_143850cd8)
        pparam->unk0c = true;
    FUN_1428cd920(&pdst, FUN_1428cda60(textures.m_pBase[1]));
    FUN_1428cd920(&psrc2, 0x54);
    ImageSpaceEffect* peffect = pEffectList.m_pBase[0];
    FUN_1428cf2d0(peffect, 0, &psrc2, 0);
    FUN_1428cf2d0(peffect, 1, &pdst, 0);
    FUN_1428cf2d0(peffect, 3, &depthtex, 0);
    peffect->Render(apGeometry, pparam);

    pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.m_pBase[1]);
    FUN_14282c460(pparam, 1, fPixelX, fPixelXSkew, fPixelY, fSamples);
    FUN_1428cd920(&pdst, 0x54);
    FUN_1428cd920(&psrc2, 0x55);
    peffect = pEffectList.m_pBase[1];
    FUN_1428cf2d0(peffect, 0, &psrc2, 0);
    FUN_1428cf2d0(peffect, 1, &pdst, 0);
    peffect->Render(apGeometry, pparam);

    pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.m_pBase[2]);
    FUN_14282c460(pparam, 1, fPixelX, fPixelXSkew, fPixelY, fSamples);
    FUN_1428cd920(&pdst, 0x55);
    FUN_1428cd920(&psrc2, 0x54);
    peffect = pEffectList.m_pBase[2];
    FUN_1428cf2d0(peffect, 0, &psrc2, 0);
    FUN_1428cf2d0(peffect, 1, &pdst, 0);
    peffect->Render(apGeometry, pparam);

    pparam = static_cast<ImageSpaceShaderParam*>(bOverride ? pEffectParamList.m_pBase[4] : pEffectParamList.m_pBase[3]);
    FUN_14282c460(pparam, 0, fNearEdge, fFarEdge, fRange, fRange);
    FUN_14282c460(pparam, 1, fPixelX, fPixelXSkew, fPixelY, fSamples);
    FUN_14282c460(pparam, 2, fVignetteRadius, fVignetteStrength, fStrength, fBlurFar);
    FUN_14282c460(pparam, 3, fDepthScale, fDepthSum, fDepthRange, fFar);
    if (bOverride) {
        NiColorA tint = DAT_146732d40 * DAT_146723070;
        FUN_14282c460(pparam, 4, tint.r, tint.g, tint.b, tint.a);
        FUN_14282c460(pparam, 5, DAT_146732d50.r, DAT_146732d50.g, DAT_146732d50.b, 0.0f);
    }
    FUN_14282c3e0(pparam, 0, fWidth, fHeight, fHalfWidth, fHalfHeight);
    FUN_1428cd920(&pdst, FUN_1428cda60(textures.m_pBase[1]));
    FUN_1428cd920(&psrc, 0x54);
    FUN_1428cd920(&psrc2, FUN_1428cda60(textures.m_pBase[0]));
    peffect = bOverride ? pEffectList.m_pBase[4] : pEffectList.m_pBase[3];
    FUN_1428cf2d0(peffect, 0, &psrc2, 0);
    FUN_1428cf2d0(peffect, 1, &pdst, 0);
    FUN_1428cf2d0(peffect, 2, &psrc, 0);
    FUN_1428cf2d0(peffect, 3, &depthtex, 0);
    peffect->Render(apGeometry, pparam);
    FUN_1428cda90(&depthtex);
    textures.SetAt(3, 0);

    FUN_1428cd910(&depthtex);
    FUN_1428cd910(&psrc2);
    FUN_1428cd910(&psrc);
    FUN_1428cd910(&pdst);
}
}   // namespace f4m_142875340

// @f4 0x142875c10
namespace f4m_142875c10 {
struct DOFTarget_142875c10
{
    char pad00[0x40];
    float fStrength;
};

struct ImageSpaceState_142875c10
{
    char pad00[0x70];
    DOFTarget_142875c10* pTarget;
    char pad78[0x10c - 0x78];
    float fBlurRadius;
    char pad110[0x11c - 0x110];
    float fNearBlur;
    char pad120[0x1b0 - 0x120];
    int iMode;
    char pad1b4[2];
    bool bEnabled;
};

extern int DAT_146721ccc;
extern ImageSpaceState_142875c10* DAT_1467220e8;
extern bool DAT_1438c9c90;
extern bool DAT_1438c9814;

// src: PC_PDB_2019 0x142875c10
bool DOFIsActive()
{
    const bool bSpecialMode = (unsigned int)(DAT_146721ccc - 1) <= 1;
    ImageSpaceState_142875c10* pState = DAT_1467220e8;
    const bool bBlur = pState->fBlurRadius > 0.0f;
    const bool bTarget = pState->pTarget ? pState->pTarget->fStrength > 0.0f : false;
    if (!(pState->fNearBlur > 0.0f) && !((bBlur || bTarget) && !bSpecialMode))
        return false;
    return DAT_1438c9c90 && pState->bEnabled && pState->iMode == 0 && DAT_1438c9814;
}
}   // namespace f4m_142875c10
