// src/f4staging/f4blk_1427d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427db1b0
namespace f4m_1427db1b0 {
extern uint32_t DAT_14384fd30;
extern uint32_t DAT_14384fd34;
void FUN_1427db010(void* object, float x, float y);

// Runs FUN_1427db010 with the position scaled by the screen size at 0x14384fd30.
void FUN_1427db1b0(void* object, uint32_t x, uint32_t y)
{
    FUN_1427db010(object, static_cast<float>(x) / static_cast<float>(DAT_14384fd30), static_cast<float>(y) / static_cast<float>(DAT_14384fd34));
}
}   // namespace f4m_1427db1b0

// @f4 0x1427db4d0
namespace f4m_1427db4d0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct AllocationContext {
    explicit AllocationContext(int32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Leave() { DAT_146a8c9c0 = previous; }
    int32_t previous;
};
extern uint8_t DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(void *, int32_t *);
void *FUN_141b0efd0(void *, size_t, uint32_t, bool);
struct ImageSpaceEffect {
    void **dispatch;
};
struct ShaderState {
    uint8_t shaderData[0x118];
};
template <size_t Size> struct ScreenEffect : ImageSpaceEffect {
    uint8_t effectData[Size - sizeof(ImageSpaceEffect)];
};
template <size_t Size> struct ScreenShader : ShaderState, ImageSpaceEffect {
    uint8_t effectData[Size - sizeof(ShaderState) - sizeof(ImageSpaceEffect)];
};
template <class T> struct EffectArray {
    void *arrayVtable;
    T *effects;
    uint16_t capacity, size, used, growBy;
    void SetAt(unsigned index, const T &element) {
        if (index >= size) {
            size = static_cast<uint16_t>(index + 1);
            if (element != T(0))
                used++;
        } else {
            if (element != T(0)) {
                if (effects[index] == T(0))
                    used++;
            } else {
                if (effects[index] != T(0))
                    used--;
            }
        }
        effects[index] = element;
    }
};
struct ImageSpaceManager {
    void *managerState[2];
    EffectArray<ImageSpaceEffect *> effects;
    void Set(unsigned index, ImageSpaceEffect *effect) { effects.SetAt(index, effect); }
};
void FUN_14286d8a0();
void FUN_1427d9cf0(ImageSpaceManager *, unsigned, ImageSpaceEffect *);
template <class T> inline T *Create(T *(*construct)(void *)) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void *memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(T), 0, false);
    return memory ? construct(memory) : 0;
}
struct ImageSpaceEffectRefraction : ScreenEffect<0xd8> {};
ImageSpaceEffectRefraction *FUN_1428d0320(void *);
struct ImageSpaceEffectGetHit : ScreenEffect<0x108> {};
ImageSpaceEffectGetHit *FUN_142899600(void *);
struct BSImagespaceShaderGammaCorrectLUT : ScreenShader<0x240> {};
BSImagespaceShaderGammaCorrectLUT *FUN_1427ee840(void *);
struct BSImagespaceShaderFXAA : ScreenShader<0x2d0> {};
BSImagespaceShaderFXAA *FUN_1427ee2f0(void *);
struct ImageSpaceEffectHDR : ScreenEffect<0xb0> {};
ImageSpaceEffectHDR *FUN_1428689f0(void *);
struct ImageSpaceEffectHDRCS : ScreenEffect<0xb0> {};
ImageSpaceEffectHDRCS *FUN_1428d3790(void *);
struct ImageSpaceEffectDepthOfField : ScreenEffect<0x170> {};
ImageSpaceEffectDepthOfField *FUN_1428d0750(void *);
struct ImageSpaceEffectDepthOfFieldSplitScreen : ScreenEffect<0x1b8> {};
ImageSpaceEffectDepthOfFieldSplitScreen *FUN_1428d1680(void *);
struct ImageSpaceEffectBokehDepthOfField : ScreenEffect<0xc8> {};
ImageSpaceEffectBokehDepthOfField *FUN_142874c80(void *);
struct ImageSpaceEffectFullScreenBlur : ScreenEffect<0x128> {};
ImageSpaceEffectFullScreenBlur *FUN_142898310(void *);
struct ImageSpaceEffectRadialBlur : ScreenEffect<0xb0> {};
ImageSpaceEffectRadialBlur *FUN_142899dc0(void *);
struct ImageSpaceEffectMap : ScreenEffect<0xb0> {};
ImageSpaceEffectMap *FUN_1428d4e00(void *);
struct ImageSpaceEffectWaterDisplacement : ScreenEffect<0xd0> {};
ImageSpaceEffectWaterDisplacement *FUN_14288ed40(void *);
struct ImageSpaceEffectNoise : ScreenEffect<0x378> {};
ImageSpaceEffectNoise *FUN_1428d50c0(void *);
struct ImageSpaceEffectPipboyScreen : ScreenEffect<0xc0> {};
ImageSpaceEffectPipboyScreen *FUN_142895e70(void *);
struct ImageSpaceEffectHUDGlass : ScreenEffect<0x118> {};
ImageSpaceEffectHUDGlass *FUN_1428d65e0(void *);
struct ImageSpaceEffectVatsTarget : ScreenEffect<0xc0> {};
ImageSpaceEffectVatsTarget *FUN_142833a40(void *);
struct ImageSpaceEffectModMenu : ScreenEffect<0xc0> {};
ImageSpaceEffectModMenu *FUN_142890090(void *);
struct ImageSpaceEffectAmbientOcclusion : ScreenEffect<0xb0> {};
ImageSpaceEffectAmbientOcclusion *FUN_142869ef0(void *);
struct ImageSpaceEffectScalableAmbientObscurance : ScreenEffect<0xb8> {};
ImageSpaceEffectScalableAmbientObscurance *FUN_1428719a0(void *);
struct ImageSpaceEffectScalableAmbientObscuranceCS : ScreenEffect<0x128> {};
ImageSpaceEffectScalableAmbientObscuranceCS *FUN_14286b020(void *);
struct ImageSpaceEffectMotionBlur : ScreenEffect<0xb0> {};
ImageSpaceEffectMotionBlur *FUN_142871590(void *);
struct ImageSpaceEffectSunbeams : ScreenEffect<0xb0> {};
ImageSpaceEffectSunbeams *FUN_142870e60(void *);
struct ImageSpaceEffectFullScreenColor : ScreenEffect<0xb0> {};
ImageSpaceEffectFullScreenColor *FUN_1428a0de0(void *);
struct ImageSpaceEffectTemporalAA : ScreenEffect<0xc0> {};
ImageSpaceEffectTemporalAA *FUN_1428735d0(void *);
struct ImageSpaceEffectUpsampleDynamicResolution : ScreenEffect<0xb0> {};
ImageSpaceEffectUpsampleDynamicResolution *FUN_1428d8da0(void *);
struct ImageSpaceEffectRainSplash : ScreenEffect<0x100> {};
ImageSpaceEffectRainSplash *FUN_14287c730(void *);
struct ImageSpaceEffectVLSLight : ScreenEffect<0x1f0> {};
ImageSpaceEffectVLSLight *FUN_1428d79f0(void *);
struct ImageSpaceEffectVLS : ScreenEffect<0xb0> {};
ImageSpaceEffectVLS *FUN_1428d8880(void *);
struct ImageSpaceEffectBlur : ScreenEffect<0xb8> {
    void SetComputeMode(bool value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlur *, bool)>(dispatch[15])(this, value);
    }
    void SetScaleMode(bool value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlur *, bool)>(dispatch[14])(this, value);
    }
    void SetHorizontal(bool value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlur *, bool)>(dispatch[13])(this, value);
    }
    void SetRadius(unsigned value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlur *, unsigned)>(dispatch[12])(this, value);
    }
};
ImageSpaceEffectBlur *FUN_142897730(void *);
struct ImageSpaceEffectBlurCS : ScreenEffect<0xc0> {
    void SetHeight(unsigned value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlurCS *, unsigned)>(dispatch[16])(this, value);
    }
    void SetWidth(unsigned value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlurCS *, unsigned)>(dispatch[15])(this, value);
    }
    void SetHorizontal(bool value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlurCS *, bool)>(dispatch[13])(this, value);
    }
    void SetRadius(unsigned value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlurCS *, unsigned)>(dispatch[12])(this, value);
    }
};
ImageSpaceEffectBlurCS *FUN_1428d3130(void *);
struct BSImagespaceShaderCopy : ScreenShader<0x240> {};
BSImagespaceShaderCopy *FUN_1427ecb10(void *);
struct BSImagespaceShaderCopyScaleBias : ScreenShader<0x240> {};
BSImagespaceShaderCopyScaleBias *FUN_1427ecbf0(void *);
struct BSImagespaceShaderCopyVisAlpha : ScreenShader<0x240> {};
BSImagespaceShaderCopyVisAlpha *FUN_1427ecf80(void *);
struct BSImagespaceShaderRefraction : ScreenShader<0x240> {};
BSImagespaceShaderRefraction *FUN_1427f6750(void *);
struct BSImagespaceShaderDoubleVision : ScreenShader<0x240> {};
BSImagespaceShaderDoubleVision *FUN_1427ee030(void *);
struct BSImagespaceShaderTextureMask : ScreenShader<0x240> {};
BSImagespaceShaderTextureMask *FUN_1427f9460(void *);
struct BSImagespaceShaderDepthOfField : ScreenShader<0x240> {};
BSImagespaceShaderDepthOfField *FUN_1427ed190(void *);
struct BSImagespaceShaderBokehDepthOfFieldPass1 : ScreenShader<0x240> {};
BSImagespaceShaderBokehDepthOfFieldPass1 *FUN_1427e7bf0(void *);
struct BSImagespaceShaderBokehDepthOfFieldPass2 : ScreenShader<0x240> {};
BSImagespaceShaderBokehDepthOfFieldPass2 *FUN_1427e7f10(void *);
struct BSImagespaceShaderBokehDepthOfFieldPass3 : ScreenShader<0x240> {};
BSImagespaceShaderBokehDepthOfFieldPass3 *FUN_1427e8140(void *);
struct BSImagespaceShaderBokehDepthOfFieldPass4 : ScreenShader<0x240> {};
BSImagespaceShaderBokehDepthOfFieldPass4 *FUN_1427e8370(void *);
struct BSImagespaceShaderBokehDepthOfFieldPass4Fogged : ScreenShader<0x240> {};
BSImagespaceShaderBokehDepthOfFieldPass4Fogged *FUN_1427e8690(void *);
struct BSImagespaceShaderDistantBlur : ScreenShader<0x240> {};
BSImagespaceShaderDistantBlur *FUN_1427eda70(void *);
struct BSImagespaceShaderFullScreenColor : ScreenShader<0x240> {};
BSImagespaceShaderFullScreenColor *FUN_1427ee5a0(void *);
struct BSImagespaceShaderMap : ScreenShader<0x240> {};
BSImagespaceShaderMap *FUN_1427f3100(void *);
struct BSImagespaceShaderRadialBlur : ScreenShader<0x240> {};
BSImagespaceShaderRadialBlur *FUN_1427f5b50(void *);
struct BSImagespaceShaderRadialBlurMedium : ScreenShader<0x240> {};
BSImagespaceShaderRadialBlurMedium *FUN_1427f5ea0(void *);
struct BSImagespaceShaderRadialBlurHigh : ScreenShader<0x240> {};
BSImagespaceShaderRadialBlurHigh *FUN_1427f5cf0(void *);
struct BSImagespaceShaderGreyScale : ScreenShader<0x240> {};
BSImagespaceShaderGreyScale *FUN_1427eece0(void *);
struct BSImagespaceShaderDownsampleDepth : ScreenShader<0x240> {};
BSImagespaceShaderDownsampleDepth *FUN_1427ee210(void *);
struct BSImagespaceShaderCopyStencil : ScreenShader<0x240> {};
BSImagespaceShaderCopyStencil *FUN_1427ece50(void *);
struct BSImagespaceShaderCopyWaterMask : ScreenShader<0x240> {};
BSImagespaceShaderCopyWaterMask *FUN_1427ed060(void *);
struct BSImagespaceShaderCopyShadowMapToArray : ScreenShader<0x240> {};
BSImagespaceShaderCopyShadowMapToArray *FUN_1427ecd20(void *);
struct BSImagespaceShaderHDRTonemapBlendCinematic : ScreenShader<0x240> {};
BSImagespaceShaderHDRTonemapBlendCinematic *FUN_1427f1ee0(void *);
struct BSImagespaceShaderHDRTonemapBlendCinematicFade : ScreenShader<0x240> {};
BSImagespaceShaderHDRTonemapBlendCinematicFade *FUN_1427f2180(void *);
struct BSImagespaceShaderHDRDownSample16 : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample16 *FUN_1427ef350(void *);
struct BSImagespaceShaderHDRDownSample4 : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4 *FUN_1427f0df0(void *);
struct BSImagespaceShaderHDRDownSample16Lum : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample16Lum *FUN_1427efeb0(void *);
struct BSImagespaceShaderHDRDownSample4RGB2Lum : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4RGB2Lum *FUN_1427f1a50(void *);
struct BSImagespaceShaderHDRDownSample4LightAdapt : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4LightAdapt *FUN_1427f12a0(void *);
struct BSImagespaceShaderHDRDownSample4LumClamp : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4LumClamp *FUN_1427f17b0(void *);
struct BSImagespaceShaderHDRDownSample16LightAdapt : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample16LightAdapt *FUN_1427ef8c0(void *);
struct BSImagespaceShaderHDRDownSample16LumClamp : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample16LumClamp *FUN_1427f0610(void *);
struct BSImagespaceShaderHDRDownSample4CS : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4CS *FUN_1427f10a0(void *);
struct BSImagespaceShaderHDRDownSample64RGB2LumCS : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample64RGB2LumCS *FUN_1427f1cf0(void *);
struct BSImagespaceShaderHDRDownSample4LumCS : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4LumCS *FUN_1427f15c0(void *);
struct BSImagespaceShaderHDRDownSample16LumCS : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample16LumCS *FUN_1427f0420(void *);
struct BSImagespaceShaderHDRDownSample2LightAdaptCS : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample2LightAdaptCS *FUN_1427f0b80(void *);
struct BSImagespaceShaderBlur3 : ScreenShader<0x240> {};
BSImagespaceShaderBlur3 *FUN_1427e3ad0(void *);
struct BSImagespaceShaderBlur5 : ScreenShader<0x240> {};
BSImagespaceShaderBlur5 *FUN_1427e3d00(void *);
struct BSImagespaceShaderBlur7 : ScreenShader<0x240> {};
BSImagespaceShaderBlur7 *FUN_1427e3fa0(void *);
struct BSImagespaceShaderBlur9 : ScreenShader<0x240> {};
BSImagespaceShaderBlur9 *FUN_1427e42c0(void *);
struct BSImagespaceShaderBlur11 : ScreenShader<0x240> {};
BSImagespaceShaderBlur11 *FUN_1427e2d40(void *);
struct BSImagespaceShaderBlur13 : ScreenShader<0x240> {};
BSImagespaceShaderBlur13 *FUN_1427e3150(void *);
struct BSImagespaceShaderBlur15 : ScreenShader<0x240> {};
BSImagespaceShaderBlur15 *FUN_1427e35d0(void *);
struct BSImagespaceShaderHDRBlurX15_320CS : ScreenShader<0x240> {};
BSImagespaceShaderHDRBlurX15_320CS *FUN_1427eefd0(void *);
struct BSImagespaceShaderHDRBlurX15_480CS : ScreenShader<0x240> {};
BSImagespaceShaderHDRBlurX15_480CS *FUN_1427ef190(void *);
struct BSImagespaceShaderHDRBlurX15_1024CS : ScreenShader<0x240> {};
BSImagespaceShaderHDRBlurX15_1024CS *FUN_1427eee10(void *);
struct BSImagespaceShaderNonHDRBlur3 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur3 *FUN_1427f4d20(void *);
struct BSImagespaceShaderNonHDRBlur5 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur5 *FUN_1427f4f50(void *);
struct BSImagespaceShaderNonHDRBlur7 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur7 *FUN_1427f5200(void *);
struct BSImagespaceShaderNonHDRBlur9 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur9 *FUN_1427f5520(void *);
struct BSImagespaceShaderNonHDRBlur11 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur11 *FUN_1427f3f90(void *);
struct BSImagespaceShaderNonHDRBlur13 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur13 *FUN_1427f43a0(void *);
struct BSImagespaceShaderNonHDRBlur15 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur15 *FUN_1427f4820(void *);
struct BSImagespaceShaderBrightPassBlur3 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur3 *FUN_1427e9910(void *);
struct BSImagespaceShaderBrightPassBlur5 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur5 *FUN_1427e9bb0(void *);
struct BSImagespaceShaderBrightPassBlur7 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur7 *FUN_1427e9ed0(void *);
struct BSImagespaceShaderBrightPassBlur9 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur9 *FUN_1427ea260(void *);
struct BSImagespaceShaderBrightPassBlur11 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur11 *FUN_1427e8a20(void *);
struct BSImagespaceShaderBrightPassBlur13 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur13 *FUN_1427e8ea0(void *);
struct BSImagespaceShaderBrightPassBlur15 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur15 *FUN_1427e93a0(void *);
struct BSImagespaceShaderBrightPassHDRBlurY15_180CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassHDRBlurY15_180CS *FUN_1427ec6b0(void *);
struct BSImagespaceShaderBrightPassHDRBlurY15_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassHDRBlurY15_270CS *FUN_1427ec8e0(void *);
struct BSImagespaceShaderBrightPassHDRBlurY15_1024CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassHDRBlurY15_1024CS *FUN_1427ec480(void *);
struct BSImagespaceShaderWaterDisplacementClearSimulation : ScreenShader<0x240> {};
BSImagespaceShaderWaterDisplacementClearSimulation *FUN_1427fbc50(void *);
struct BSImagespaceShaderWaterDisplacementTexOffset : ScreenShader<0x240> {};
BSImagespaceShaderWaterDisplacementTexOffset *FUN_1427fbff0(void *);
struct BSImagespaceShaderWaterDisplacementWadingRipple : ScreenShader<0x240> {};
BSImagespaceShaderWaterDisplacementWadingRipple *FUN_1427fc290(void *);
struct BSImagespaceShaderWaterDisplacementRainRipple : ScreenShader<0x240> {};
BSImagespaceShaderWaterDisplacementRainRipple *FUN_1427fbf70(void *);
struct BSImagespaceShaderWaterWadingHeightmap : ScreenShader<0x240> {};
BSImagespaceShaderWaterWadingHeightmap *FUN_1427fc930(void *);
struct BSImagespaceShaderWaterRainHeightmap : ScreenShader<0x240> {};
BSImagespaceShaderWaterRainHeightmap *FUN_1427fc3f0(void *);
struct BSImagespaceShaderWaterBlendHeightmaps : ScreenShader<0x240> {};
BSImagespaceShaderWaterBlendHeightmaps *FUN_1427fb980(void *);
struct BSImagespaceShaderWaterSmoothHeightmap : ScreenShader<0x240> {};
BSImagespaceShaderWaterSmoothHeightmap *FUN_1427fc690(void *);
struct BSImagespaceShaderWaterDisplacementNormals : ScreenShader<0x240> {};
BSImagespaceShaderWaterDisplacementNormals *FUN_1427fbcd0(void *);
struct BSImagespaceShaderNoiseScrollAndBlend : ScreenShader<0x240> {};
BSImagespaceShaderNoiseScrollAndBlend *FUN_1427f3cf0(void *);
struct BSImagespaceShaderNoiseNormalmap : ScreenShader<0x240> {};
BSImagespaceShaderNoiseNormalmap *FUN_1427f3a50(void *);
struct BSImagespaceShaderLocalMap : ScreenShader<0x240> {};
BSImagespaceShaderLocalMap *FUN_1427f2d20(void *);
struct BSImagespaceShaderLocalMapCompanion : ScreenShader<0x240> {};
BSImagespaceShaderLocalMapCompanion *FUN_1427f2f10(void *);
struct BSImagespaceShaderAlphaBlend : ScreenShader<0x240> {};
BSImagespaceShaderAlphaBlend *FUN_1427e1ec0(void *);
struct BSImagespaceShaderPipboyScreen : ScreenShader<0x240> {};
BSImagespaceShaderPipboyScreen *FUN_1427f58b0(void *);
struct BSImagespaceShaderHUDGlass : ScreenShader<0x240> {};
BSImagespaceShaderHUDGlass *FUN_1427f2460(void *);
struct BSImagespaceShaderHUDGlassDropShadow : ScreenShader<0x240> {};
BSImagespaceShaderHUDGlassDropShadow *FUN_1427f2ac0(void *);
struct BSImagespaceShaderHUDGlassBlurY : ScreenShader<0x240> {};
BSImagespaceShaderHUDGlassBlurY *FUN_1427f27a0(void *);
struct BSImagespaceShaderHUDGlassBlurX : ScreenShader<0x240> {};
BSImagespaceShaderHUDGlassBlurX *FUN_1427f2640(void *);
struct BSImagespaceShaderHUDGlassMarkers : ScreenShader<0x260> {};
BSImagespaceShaderHUDGlassMarkers *FUN_1427f2ba0(void *);
struct BSImagespaceShaderHUDGlassClear : ScreenShader<0x240> {};
BSImagespaceShaderHUDGlassClear *FUN_1427f2900(void *);
struct BSImagespaceShaderHUDGlassCopy : ScreenShader<0x250> {};
BSImagespaceShaderHUDGlassCopy *FUN_1427f2980(void *);
struct BSImagespaceShaderVatsTargetDebug : ScreenShader<0x240> {};
BSImagespaceShaderVatsTargetDebug *FUN_1427fb6a0(void *);
struct BSImagespaceShaderVatsTarget : ScreenShader<0x240> {};
BSImagespaceShaderVatsTarget *FUN_1427fb400(void *);
struct BSImagespaceShaderModMenuEffect : ScreenShader<0x240> {};
BSImagespaceShaderModMenuEffect *FUN_1427f3260(void *);
struct BSImagespaceShaderModMenuGlowComposite : ScreenShader<0x240> {};
BSImagespaceShaderModMenuGlowComposite *FUN_1427f3540(void *);
struct BSImagespaceShaderAmbientOcclusion : ScreenShader<0x240> {};
BSImagespaceShaderAmbientOcclusion *FUN_1427e2740(void *);
struct BSImagespaceShaderAmbientOcclusionBlur : ScreenShader<0x240> {};
BSImagespaceShaderAmbientOcclusionBlur *FUN_1427e29b0(void *);
struct BSImagespaceShaderVLSSpotLight : ScreenShader<0x240> {};
BSImagespaceShaderVLSSpotLight *FUN_1427fae80(void *);
struct BSImagespaceShaderVLSApplication : ScreenShader<0x240> {};
BSImagespaceShaderVLSApplication *FUN_1427f9750(void *);
struct BSImagespaceShaderVLSComposite : ScreenShader<0x240> {};
BSImagespaceShaderVLSComposite *FUN_1427f99c0(void *);
struct BSImagespaceShaderVLSSliceCoord : ScreenShader<0x248> {};
BSImagespaceShaderVLSSliceCoord *FUN_1427fa160(void *);
struct BSImagespaceShaderVLSSliceInterp : ScreenShader<0x248> {};
BSImagespaceShaderVLSSliceInterp *FUN_1427fa360(void *);
struct BSImagespaceShaderVLSSliceStencil : ScreenShader<0x248> {};
BSImagespaceShaderVLSSliceStencil *FUN_1427facc0(void *);
struct BSImagespaceShaderVLSSliceScatterRay : ScreenShader<0x248> {};
BSImagespaceShaderVLSSliceScatterRay *FUN_1427fa6d0(void *);
struct BSImagespaceShaderVLSSliceScatterInterp : ScreenShader<0x240> {};
BSImagespaceShaderVLSSliceScatterInterp *FUN_1427fa560(void *);
struct BSImagespaceShaderVLSScatterAccum : ScreenShader<0x248> {};
BSImagespaceShaderVLSScatterAccum *FUN_1427f9b70(void *);
struct BSImagespaceShaderSAOCameraZ : ScreenShader<0x240> {};
BSImagespaceShaderSAOCameraZ *FUN_1427f7070(void *);
struct BSImagespaceShaderSAOMinify : ScreenShader<0x240> {};
BSImagespaceShaderSAOMinify *FUN_1427f7390(void *);
struct BSImagespaceShaderSAORawAO : ScreenShader<0x240> {};
BSImagespaceShaderSAORawAO *FUN_1427f7740(void *);
struct BSImagespaceShaderSAOBlurH : ScreenShader<0x240> {};
BSImagespaceShaderSAOBlurH *FUN_1427f6900(void *);
struct BSImagespaceShaderSAOBlurV : ScreenShader<0x240> {};
BSImagespaceShaderSAOBlurV *FUN_1427f6c00(void *);
struct BSImagespaceShaderSAORawAOEditor : ScreenShader<0x240> {};
BSImagespaceShaderSAORawAOEditor *FUN_1427f7cc0(void *);
struct BSImagespaceShaderSAOCameraZCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOCameraZCS *FUN_1427f7220(void *);
struct BSImagespaceShaderSAOMinifyCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOMinifyCS *FUN_1427f7500(void *);
struct BSImagespaceShaderSAOCameraAndMipsZCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOCameraAndMipsZCS *FUN_1427f6f00(void *);
struct BSImagespaceShaderSAOMipsZCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOMipsZCS *FUN_1427f7620(void *);
struct BSImagespaceShaderSAORawAOCS : ScreenShader<0x240> {};
BSImagespaceShaderSAORawAOCS *FUN_1427f7a20(void *);
struct BSImagespaceShaderSAOBlurHCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOBlurHCS *FUN_1427f6a80(void *);
struct BSImagespaceShaderSAOBlurVCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOBlurVCS *FUN_1427f6d80(void *);
struct BSImagespaceShaderMotionBlur : ScreenShader<0x240> {};
BSImagespaceShaderMotionBlur *FUN_1427f3860(void *);
struct BSImagespaceShaderTemporalAA : ScreenShader<0x240> {};
BSImagespaceShaderTemporalAA *FUN_1427f8990(void *);
struct BSImagespaceShaderTemporalAAPipboy : ScreenShader<0x240> {};
BSImagespaceShaderTemporalAAPipboy *FUN_1427f8d20(void *);
struct BSImagespaceShaderTemporalAAPowerArmorPipboy : ScreenShader<0x240> {};
BSImagespaceShaderTemporalAAPowerArmorPipboy *FUN_1427f90c0(void *);
struct BSImagespaceShaderGammaCorrect : ScreenShader<0x240> {};
BSImagespaceShaderGammaCorrect *FUN_1427ee710(void *);
struct BSImagespaceShaderGammaLinearize : ScreenShader<0x240> {};
BSImagespaceShaderGammaLinearize *FUN_1427eebb0(void *);
struct BSImagespaceShaderGammaCorrectResize : ScreenShader<0x240> {};
BSImagespaceShaderGammaCorrectResize *FUN_1427eea30(void *);
struct BSImagespaceShaderSunbeams : ScreenShader<0x240> {};
BSImagespaceShaderSunbeams *FUN_1427f8720(void *);
struct BSImagespaceShaderSSLRRaytracing : ScreenShader<0x240> {};
BSImagespaceShaderSSLRRaytracing *FUN_1427f8480(void *);
struct BSImagespaceShaderSSLRBlurH : ScreenShader<0x240> {};
BSImagespaceShaderSSLRBlurH *FUN_1427f7f30(void *);
struct BSImagespaceShaderSSLRBlurV : ScreenShader<0x240> {};
BSImagespaceShaderSSLRBlurV *FUN_1427f80e0(void *);
struct BSImagespaceShaderSSLRPrepass : ScreenShader<0x240> {};
BSImagespaceShaderSSLRPrepass *FUN_1427f8210(void *);
struct BSImagespaceShaderDepthOfFieldFogged : ScreenShader<0x240> {};
BSImagespaceShaderDepthOfFieldFogged *FUN_1427ed430(void *);
struct BSImagespaceShaderDepthOfFieldSplitScreen : ScreenShader<0x240> {};
BSImagespaceShaderDepthOfFieldSplitScreen *FUN_1427ed750(void *);
struct BSImagespaceShaderDistantBlurFogged : ScreenShader<0x240> {};
BSImagespaceShaderDistantBlurFogged *FUN_1427edd10(void *);
struct BSImagespaceShaderLensFlare : ScreenShader<0x350> {};
BSImagespaceShaderLensFlare *FUN_1428185f0(void *);
struct BSImagespaceShaderRainSplash : ScreenShader<0x240> {};
BSImagespaceShaderRainSplash *FUN_1427f6050(void *);
struct BSImagespaceShaderRainSplashUpdate : ScreenShader<0x240> {};
BSImagespaceShaderRainSplashUpdate *FUN_1427f65e0(void *);
struct BSImagespaceShaderRainSplashDraw : ScreenShader<0x240> {};
BSImagespaceShaderRainSplashDraw *FUN_1427f6360(void *);
struct BSImagespaceShaderLensFlareVisibility : ScreenShader<0x240> {};
BSImagespaceShaderLensFlareVisibility *FUN_14281a100(void *);
struct BSImagespaceShaderUpsampleDynamicResolution : ScreenShader<0x240> {};
BSImagespaceShaderUpsampleDynamicResolution *FUN_1427f9590(void *);
struct BSImagespaceShaderBlurY3_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY3_270CS *FUN_1427e6f70(void *);
struct BSImagespaceShaderBlurY5_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY5_270CS *FUN_1427e71e0(void *);
struct BSImagespaceShaderBlurY7_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY7_270CS *FUN_1427e74c0(void *);
struct BSImagespaceShaderBlurY9_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY9_270CS *FUN_1427e7820(void *);
struct BSImagespaceShaderBlurY11_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY11_270CS *FUN_1427e6120(void *);
struct BSImagespaceShaderBlurY13_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY13_270CS *FUN_1427e6570(void *);
struct BSImagespaceShaderBlurY15_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY15_270CS *FUN_1427e6a30(void *);
struct BSImagespaceShaderBlurX3_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX3_480CS *FUN_1427e54a0(void *);
struct BSImagespaceShaderBlurX5_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX5_480CS *FUN_1427e5710(void *);
struct BSImagespaceShaderBlurX7_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX7_480CS *FUN_1427e59f0(void *);
struct BSImagespaceShaderBlurX9_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX9_480CS *FUN_1427e5d50(void *);
struct BSImagespaceShaderBlurX11_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX11_480CS *FUN_1427e4650(void *);
struct BSImagespaceShaderBlurX13_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX13_480CS *FUN_1427e4aa0(void *);
struct BSImagespaceShaderBlurX15_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX15_480CS *FUN_1427e4f60(void *);
struct BSImagespaceShaderBrightPassBlurY3_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY3_270CS *FUN_1427eb620(void *);
struct BSImagespaceShaderBrightPassBlurY5_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY5_270CS *FUN_1427eb900(void *);
struct BSImagespaceShaderBrightPassBlurY7_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY7_270CS *FUN_1427ebc60(void *);
struct BSImagespaceShaderBrightPassBlurY9_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY9_270CS *FUN_1427ec030(void *);
struct BSImagespaceShaderBrightPassBlurY11_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY11_270CS *FUN_1427ea670(void *);
struct BSImagespaceShaderBrightPassBlurY13_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY13_270CS *FUN_1427eab30(void *);
struct BSImagespaceShaderBrightPassBlurY15_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY15_270CS *FUN_1427eb070(void *);

void FUN_1427db4d0(ImageSpaceManager *manager) {
    AllocationContext context(31);
    manager->Set(5, Create(FUN_1428d0320));
    manager->Set(11, Create(FUN_142899600));
    manager->Set(15, Create(FUN_1427ee840));
    manager->Set(17, Create(FUN_1427ee2f0));
    manager->Set(3, Create(FUN_1428689f0));
    manager->Set(4, Create(FUN_1428d3790));
    manager->Set(6, Create(FUN_1428d0750));
    manager->Set(7, Create(FUN_1428d1680));
    manager->Set(20, Create(FUN_142874c80));
    manager->Set(9, Create(FUN_142898310));
    manager->Set(8, Create(FUN_142899dc0));
    manager->Set(22, Create(FUN_1428d4e00));
    manager->Set(61, Create(FUN_14288ed40));
    manager->Set(62, Create(FUN_1428d50c0));
    manager->Set(66, Create(FUN_142895e70));
    manager->Set(67, Create(FUN_1428d65e0));
    manager->Set(12, Create(FUN_142833a40));
    manager->Set(68, Create(FUN_142890090));
    manager->Set(69, Create(FUN_142869ef0));
    manager->Set(70, Create(FUN_1428719a0));
    manager->Set(71, Create(FUN_14286b020));
    FUN_14286d8a0();
    manager->Set(10, Create(FUN_142871590));
    manager->Set(2, Create(FUN_142870e60));
    manager->Set(13, Create(FUN_1428a0de0));
    manager->Set(18, Create(FUN_1428735d0));
    manager->Set(21, Create(FUN_1428d8da0));
    manager->Set(63, Create(FUN_14287c730));
    manager->Set(64, Create(FUN_1428d79f0));
    manager->Set(65, Create(FUN_1428d8880));
    for (int i = 0; i < 7; ++i) {
        ImageSpaceEffectBlur *blur = Create(FUN_142897730);
        blur->SetRadius(i + 1);
        blur->SetHorizontal(false);
        manager->Set(23 + i, blur);
        blur = Create(FUN_142897730);
        blur->SetRadius(i + 1);
        blur->SetHorizontal(true);
        manager->Set(37 + i, blur);
        blur = Create(FUN_142897730);
        blur->SetRadius(i + 1);
        blur->SetHorizontal(false);
        blur->SetScaleMode(false);
        manager->Set(30 + i, blur);
    }
    for (int i = 0; i < 7; ++i) {
        ImageSpaceEffectBlur *blur = Create(FUN_142897730);
        blur->SetRadius(i + 1);
        blur->SetHorizontal(false);
        blur->SetComputeMode(true);
        manager->Set(47 + i, blur);
        blur = Create(FUN_142897730);
        blur->SetRadius(i + 1);
        blur->SetHorizontal(true);
        blur->SetComputeMode(true);
        manager->Set(54 + i, blur);
    }
    {
        ImageSpaceEffectBlurCS *blur = Create(FUN_1428d3130);
        blur->SetRadius(7);
        blur->SetHorizontal(true);
        blur->SetWidth(320);
        blur->SetHeight(180);
        manager->Set(44, blur);
    }
    {
        ImageSpaceEffectBlurCS *blur = Create(FUN_1428d3130);
        blur->SetRadius(7);
        blur->SetHorizontal(true);
        blur->SetWidth(480);
        blur->SetHeight(270);
        manager->Set(45, blur);
    }
    {
        ImageSpaceEffectBlurCS *blur = Create(FUN_1428d3130);
        blur->SetRadius(7);
        blur->SetHorizontal(true);
        blur->SetWidth(1024);
        blur->SetHeight(1024);
        manager->Set(46, blur);
    }
    manager->Set(72, Create(FUN_1427ecb10));
    manager->Set(73, Create(FUN_1427ecbf0));
    manager->Set(74, Create(FUN_1427ecf80));
    manager->Set(80, Create(FUN_1427f6750));
    manager->Set(81, Create(FUN_1427ee030));
    manager->Set(82, Create(FUN_1427f9460));
    manager->Set(86, Create(FUN_1427ed190));
    manager->Set(89, Create(FUN_1427e7bf0));
    manager->Set(90, Create(FUN_1427e7f10));
    manager->Set(91, Create(FUN_1427e8140));
    manager->Set(92, Create(FUN_1427e8370));
    manager->Set(93, Create(FUN_1427e8690));
    manager->Set(94, Create(FUN_1427eda70));
    manager->Set(205, Create(FUN_1427ee5a0));
    manager->Set(83, Create(FUN_1427f3100));
    manager->Set(96, Create(FUN_1427f5b50));
    manager->Set(97, Create(FUN_1427f5ea0));
    manager->Set(98, Create(FUN_1427f5cf0));
    manager->Set(75, Create(FUN_1427eece0));
    manager->Set(76, Create(FUN_1427ee210));
    manager->Set(77, Create(FUN_1427ece50));
    manager->Set(78, Create(FUN_1427ed060));
    manager->Set(79, Create(FUN_1427ecd20));
    manager->Set(99, Create(FUN_1427f1ee0));
    manager->Set(100, Create(FUN_1427f2180));
    manager->Set(101, Create(FUN_1427ef350));
    manager->Set(102, Create(FUN_1427f0df0));
    manager->Set(103, Create(FUN_1427efeb0));
    manager->Set(104, Create(FUN_1427f1a50));
    manager->Set(106, Create(FUN_1427f12a0));
    manager->Set(105, Create(FUN_1427f17b0));
    manager->Set(108, Create(FUN_1427ef8c0));
    manager->Set(107, Create(FUN_1427f0610));
    manager->Set(109, Create(FUN_1427f10a0));
    manager->Set(110, Create(FUN_1427f1cf0));
    manager->Set(111, Create(FUN_1427f15c0));
    manager->Set(112, Create(FUN_1427f0420));
    manager->Set(113, Create(FUN_1427f0b80));
    manager->Set(114, Create(FUN_1427e3ad0));
    manager->Set(115, Create(FUN_1427e3d00));
    manager->Set(116, Create(FUN_1427e3fa0));
    manager->Set(117, Create(FUN_1427e42c0));
    manager->Set(118, Create(FUN_1427e2d40));
    manager->Set(119, Create(FUN_1427e3150));
    manager->Set(120, Create(FUN_1427e35d0));
    FUN_1427d9cf0(manager, 121, Create(FUN_1427eefd0));
    FUN_1427d9cf0(manager, 122, Create(FUN_1427ef190));
    FUN_1427d9cf0(manager, 123, Create(FUN_1427eee10));
    FUN_1427d9cf0(manager, 124, Create(FUN_1427f4d20));
    FUN_1427d9cf0(manager, 125, Create(FUN_1427f4f50));
    FUN_1427d9cf0(manager, 126, Create(FUN_1427f5200));
    FUN_1427d9cf0(manager, 127, Create(FUN_1427f5520));
    FUN_1427d9cf0(manager, 128, Create(FUN_1427f3f90));
    FUN_1427d9cf0(manager, 129, Create(FUN_1427f43a0));
    FUN_1427d9cf0(manager, 130, Create(FUN_1427f4820));
    FUN_1427d9cf0(manager, 131, Create(FUN_1427e9910));
    FUN_1427d9cf0(manager, 132, Create(FUN_1427e9bb0));
    FUN_1427d9cf0(manager, 133, Create(FUN_1427e9ed0));
    FUN_1427d9cf0(manager, 134, Create(FUN_1427ea260));
    FUN_1427d9cf0(manager, 135, Create(FUN_1427e8a20));
    FUN_1427d9cf0(manager, 136, Create(FUN_1427e8ea0));
    FUN_1427d9cf0(manager, 137, Create(FUN_1427e93a0));
    FUN_1427d9cf0(manager, 138, Create(FUN_1427ec6b0));
    FUN_1427d9cf0(manager, 139, Create(FUN_1427ec8e0));
    FUN_1427d9cf0(manager, 140, Create(FUN_1427ec480));
    FUN_1427d9cf0(manager, 141, Create(FUN_1427fbc50));
    FUN_1427d9cf0(manager, 142, Create(FUN_1427fbff0));
    FUN_1427d9cf0(manager, 143, Create(FUN_1427fc290));
    FUN_1427d9cf0(manager, 144, Create(FUN_1427fbf70));
    FUN_1427d9cf0(manager, 145, Create(FUN_1427fc930));
    FUN_1427d9cf0(manager, 146, Create(FUN_1427fc3f0));
    FUN_1427d9cf0(manager, 147, Create(FUN_1427fb980));
    FUN_1427d9cf0(manager, 148, Create(FUN_1427fc690));
    FUN_1427d9cf0(manager, 149, Create(FUN_1427fbcd0));
    FUN_1427d9cf0(manager, 150, Create(FUN_1427f3cf0));
    FUN_1427d9cf0(manager, 151, Create(FUN_1427f3a50));
    FUN_1427d9cf0(manager, 152, Create(FUN_1427f2d20));
    FUN_1427d9cf0(manager, 153, Create(FUN_1427f2f10));
    FUN_1427d9cf0(manager, 154, Create(FUN_1427e1ec0));
    FUN_1427d9cf0(manager, 155, Create(FUN_1427f58b0));
    FUN_1427d9cf0(manager, 156, Create(FUN_1427f2460));
    FUN_1427d9cf0(manager, 157, Create(FUN_1427f2ac0));
    FUN_1427d9cf0(manager, 158, Create(FUN_1427f27a0));
    FUN_1427d9cf0(manager, 159, Create(FUN_1427f2640));
    FUN_1427d9cf0(manager, 160, Create(FUN_1427f2ba0));
    FUN_1427d9cf0(manager, 206, Create(FUN_1427f2900));
    FUN_1427d9cf0(manager, 207, Create(FUN_1427f2980));
    FUN_1427d9cf0(manager, 161, Create(FUN_1427fb6a0));
    FUN_1427d9cf0(manager, 162, Create(FUN_1427fb400));
    FUN_1427d9cf0(manager, 163, Create(FUN_1427f3260));
    FUN_1427d9cf0(manager, 164, Create(FUN_1427f3540));
    FUN_1427d9cf0(manager, 165, Create(FUN_1427e2740));
    FUN_1427d9cf0(manager, 166, Create(FUN_1427e29b0));
    FUN_1427d9cf0(manager, 167, Create(FUN_1427fae80));
    FUN_1427d9cf0(manager, 168, Create(FUN_1427f9750));
    FUN_1427d9cf0(manager, 169, Create(FUN_1427f99c0));
    FUN_1427d9cf0(manager, 170, Create(FUN_1427fa160));
    FUN_1427d9cf0(manager, 171, Create(FUN_1427fa360));
    FUN_1427d9cf0(manager, 172, Create(FUN_1427facc0));
    FUN_1427d9cf0(manager, 173, Create(FUN_1427fa6d0));
    FUN_1427d9cf0(manager, 174, Create(FUN_1427fa560));
    FUN_1427d9cf0(manager, 175, Create(FUN_1427f9b70));
    FUN_1427d9cf0(manager, 176, Create(FUN_1427f7070));
    FUN_1427d9cf0(manager, 177, Create(FUN_1427f7390));
    FUN_1427d9cf0(manager, 178, Create(FUN_1427f7740));
    FUN_1427d9cf0(manager, 179, Create(FUN_1427f6900));
    FUN_1427d9cf0(manager, 180, Create(FUN_1427f6c00));
    FUN_1427d9cf0(manager, 181, Create(FUN_1427f7cc0));
    FUN_1427d9cf0(manager, 182, Create(FUN_1427f7220));
    FUN_1427d9cf0(manager, 183, Create(FUN_1427f7500));
    FUN_1427d9cf0(manager, 184, Create(FUN_1427f6f00));
    FUN_1427d9cf0(manager, 185, Create(FUN_1427f7620));
    FUN_1427d9cf0(manager, 186, Create(FUN_1427f7a20));
    FUN_1427d9cf0(manager, 187, Create(FUN_1427f6a80));
    FUN_1427d9cf0(manager, 188, Create(FUN_1427f6d80));
    FUN_1427d9cf0(manager, 189, Create(FUN_1427f3860));
    FUN_1427d9cf0(manager, 190, Create(FUN_1427f8990));
    FUN_1427d9cf0(manager, 191, Create(FUN_1427f8d20));
    FUN_1427d9cf0(manager, 192, Create(FUN_1427f90c0));
    FUN_1427d9cf0(manager, 14, Create(FUN_1427ee710));
    FUN_1427d9cf0(manager, 193, Create(FUN_1427eebb0));
    FUN_1427d9cf0(manager, 16, Create(FUN_1427eea30));
    FUN_1427d9cf0(manager, 194, Create(FUN_1427f8720));
    FUN_1427d9cf0(manager, 196, Create(FUN_1427f8480));
    FUN_1427d9cf0(manager, 197, Create(FUN_1427f7f30));
    FUN_1427d9cf0(manager, 198, Create(FUN_1427f80e0));
    FUN_1427d9cf0(manager, 195, Create(FUN_1427f8210));
    FUN_1427d9cf0(manager, 87, Create(FUN_1427ed430));
    FUN_1427d9cf0(manager, 88, Create(FUN_1427ed750));
    FUN_1427d9cf0(manager, 95, Create(FUN_1427edd10));
    FUN_1427d9cf0(manager, 199, Create(FUN_1428185f0));
    FUN_1427d9cf0(manager, 200, Create(FUN_1427f6050));
    FUN_1427d9cf0(manager, 201, Create(FUN_1427f65e0));
    FUN_1427d9cf0(manager, 202, Create(FUN_1427f6360));
    FUN_1427d9cf0(manager, 203, Create(FUN_14281a100));
    FUN_1427d9cf0(manager, 204, Create(FUN_1427f9590));
    FUN_1427d9cf0(manager, 208, Create(FUN_1427e6f70));
    FUN_1427d9cf0(manager, 209, Create(FUN_1427e71e0));
    FUN_1427d9cf0(manager, 210, Create(FUN_1427e74c0));
    FUN_1427d9cf0(manager, 211, Create(FUN_1427e7820));
    FUN_1427d9cf0(manager, 212, Create(FUN_1427e6120));
    FUN_1427d9cf0(manager, 213, Create(FUN_1427e6570));
    FUN_1427d9cf0(manager, 214, Create(FUN_1427e6a30));
    FUN_1427d9cf0(manager, 216, Create(FUN_1427e54a0));
    FUN_1427d9cf0(manager, 217, Create(FUN_1427e5710));
    FUN_1427d9cf0(manager, 218, Create(FUN_1427e59f0));
    FUN_1427d9cf0(manager, 219, Create(FUN_1427e5d50));
    FUN_1427d9cf0(manager, 220, Create(FUN_1427e4650));
    FUN_1427d9cf0(manager, 221, Create(FUN_1427e4aa0));
    FUN_1427d9cf0(manager, 222, Create(FUN_1427e4f60));
    FUN_1427d9cf0(manager, 224, Create(FUN_1427eb620));
    FUN_1427d9cf0(manager, 225, Create(FUN_1427eb900));
    FUN_1427d9cf0(manager, 226, Create(FUN_1427ebc60));
    FUN_1427d9cf0(manager, 227, Create(FUN_1427ec030));
    FUN_1427d9cf0(manager, 228, Create(FUN_1427ea670));
    FUN_1427d9cf0(manager, 229, Create(FUN_1427eab30));
    FUN_1427d9cf0(manager, 230, Create(FUN_1427eb070));
    context.Leave();
}
}   // namespace f4m_1427db4d0
