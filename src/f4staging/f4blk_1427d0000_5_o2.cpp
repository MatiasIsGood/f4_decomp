// src/f4staging/f4blk_1427d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>

// @f4 0x1427d5c60
namespace f4m_1427d5c60 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct ImageSpaceManager1427d5c60;

extern bool DAT_146721abc;
extern ImageSpaceManager1427d5c60* DAT_1467220e8;

void FUN_1427d4f90();
void FUN_14287fae0();
void FUN_1427d9a10(ImageSpaceManager1427d5c60* manager);
ImageSpaceManager1427d5c60* FUN_1427d9950(void* memory);

// Rebuilds the global manager, or takes the other path when the feature is off.
void FUN_1427d5c60()
{
    if (!DAT_146721abc) {
        FUN_1427d4f90();
        return;
    }
    FUN_14287fae0();
    ImageSpaceManager1427d5c60* old = DAT_1467220e8;
    if (old) {
        FUN_1427d9a10(old);
        FUN_141b0f2e0(GetMemoryManager(), old, false);
        DAT_1467220e8 = nullptr;
    }
    void* memory = FUN_141b0efd0(GetMemoryManager(), 0x1b8, 0, false);
    DAT_1467220e8 = memory ? FUN_1427d9950(memory) : nullptr;
}
}   // namespace f4m_1427d5c60

// @f4 0x1427d5d40
namespace f4m_1427d5d40 {
// Reference: FO3 stream loader registration; target strings and factory addresses checked in private image.
struct Object;
typedef Object* (*Loader)();
int FUN_141bba390(const char*,Loader);
void FUN_1427d2a50();
Object* FUN_1427cc300();
Object* FUN_1428324f0();
Object* FUN_1427ca9e0();
Object* FUN_14287c680();
Object* FUN_142825610();
Object* FUN_1427bd4d0();
Object* FUN_1427d4750();
Object* FUN_1428c4ce0();
Object* FUN_1428c52b0();
Object* FUN_1428c5920();
Object* FUN_1428c6030();
Object* FUN_1428c6600();
Object* FUN_1428c6a20();
Object* FUN_1428c7960();
Object* FUN_1428c8090();
Object* FUN_1428bede0();
Object* FUN_1427d3be0();
Object* FUN_1428bd3d0();
Object* FUN_1428473d0();
Object* FUN_1428a2ac0();
Object* FUN_1428476c0();
void FUN_1427d5d40(){
    FUN_141bba390("BSLightingShaderProperty",FUN_1427cc300);
    FUN_141bba390("BSWaterShaderProperty",FUN_1428324f0);
    FUN_141bba390("BSEffectShaderProperty",FUN_1427ca9e0);
    FUN_141bba390("BSSkyShaderProperty",FUN_14287c680);
    FUN_141bba390("BSGrassShaderProperty",FUN_142825610);
    FUN_141bba390("BSShaderTextureSet",FUN_1427bd4d0);
    FUN_1427d2a50();
    FUN_141bba390("BSTreeNode",FUN_1427d4750);
    FUN_141bba390("BSLightingShaderPropertyFloatController",FUN_1428c4ce0);
    FUN_141bba390("BSLightingShaderPropertyUShortController",FUN_1428c52b0);
    FUN_141bba390("BSLightingShaderPropertyColorController",FUN_1428c5920);
    FUN_141bba390("BSEffectShaderPropertyFloatController",FUN_1428c6030);
    FUN_141bba390("BSEffectShaderPropertyColorController",FUN_1428c6600);
    FUN_141bba390("BSNiAlphaPropertyTestRefController",FUN_1428c6a20);
    FUN_141bba390("BSPSysSimpleColorModifier",FUN_1428c7960);
    FUN_141bba390("BSPSysLODModifier",FUN_1428c8090);
    FUN_141bba390("BSOrderedNode",FUN_1428bede0);
    FUN_141bba390("BSLeafAnimNode",FUN_1427d3be0);
    FUN_141bba390("BSMeshLODTriShape",FUN_1428bd3d0);
    FUN_141bba390("BSPackedCombinedGeomDataExtra",FUN_1428473d0);
    FUN_141bba390("BSEyeCenterExtraData",FUN_1428a2ac0);
    FUN_141bba390("BSPackedCombinedSharedGeomDataExtra",FUN_1428476c0);
}
}   // namespace f4m_1427d5d40

// @f4 0x1427d5ef0
namespace f4m_1427d5ef0 {
// Game types used by this constructor (src: PDB 1.10.155).
struct NiColorA {
    float r, g, b, a;
};

struct NiPoint2 {
    float x, y;
};

struct __declspec(align(16)) NiTransform {
    unsigned char pad[0x3c];
    float m_fScale;
};

// BSShaderManager::State (src: PDB 1.10.155)
struct ShaderState {
    void* pShadowSceneNode[5];                      // 0x00
    float fTimerValues[6];                          // 0x28
    unsigned int uiFrameCount;                      // 0x40
    NiColorA LoadedRange;                           // 0x44
    bool bInterior;                                 // 0x54
    bool bLiteBrite;                                // 0x55
    bool bDeferredRGBEmit;                          // 0x56
    bool bDeferredRGBSpec;                          // 0x57
    bool bMenuScreenPremultAlpha;                   // 0x58
    bool bMenuScreenPostAA;                         // 0x59
    unsigned char pad5a[2];
    float fMenuScreenAlpha;                         // 0x5c
    bool CharacterLightEnabled;                     // 0x60
    bool ScreenSpaceReflectionsEnabled;             // 0x61
    bool ScreenSpaceSubsurfaceScatteringEnabled;    // 0x62
    unsigned char pad63;
    unsigned int uiPipboyScreenTarget;              // 0x64
    void* spPipboyFXTexture;                        // 0x68
    float fPipboyScreenEmitIntensity;               // 0x70
    float fPipboyScreenDiffuseIntensity;            // 0x74
    float fPipboyScreenEmitIntensityWA;             // 0x78
    float fPipboyScreenDiffuseIntensityWA;          // 0x7c
    float fSpecularLODStartFadeSquared;             // 0x80
    float fSpecularLODEndSquared;                   // 0x84
    float fLandLOFadeSeconds;                       // 0x88
    float fLeafAnimDampenDistStartSPU;              // 0x8c
    float fLeafAnimDampenDistEndSPU;                // 0x90
    NiPoint2 kOldGridArrayCenter;                   // 0x94
    NiPoint2 kGridArrayCenter;                      // 0x9c
    float kfGriddArrayLerpStart;                    // 0xa4
    bool bLODFadeInProgress;                        // 0xa8
    unsigned char cSceneGraph;                      // 0xa9
    unsigned char padAA[2];
    unsigned int usDebugMode;                       // 0xac
    unsigned int uiDebugColorWrite;                 // 0xb0
    unsigned char padB4[0x0c];
    NiTransform DirectionalAmbientTransform;        // 0xc0
    NiTransform LocalDirectionalAmbientTransform;   // 0x100
    NiColorA AmbientSpecular;                       // 0x140
    bool bAmbientSpecularEnabled;                   // 0x150
    unsigned char pad151[3];
    unsigned int uiTextureTransformCurrentBuffer;   // 0x154
    unsigned int uiTextureTransformFlipMode;        // 0x158
    unsigned int uiCameraInWaterState;              // 0x15c
    float fCameraNear;                              // 0x160
    float fCameraFar;                               // 0x164
    float fWaterIntersect;                          // 0x168
    NiColorA MenuScreenBlendParams;                 // 0x16c
    NiColorA DebugTintColor;                        // 0x17c
    float fBoneTintingTiming;                       // 0x18c
    unsigned char pad190[0x24];                     // ForwardLightOffset, ClipVolume
    void* spClipVolumeGeom;                         // 0x1b8
    NiColorA MaskRectParams;                        // 0x1c0
    NiColorA pUIMaskRectsA[16];                     // 0x1d0
    NiColorA pUIMaskRectColorsA[16];                // 0x2d0
    NiColorA CharacterLightParams;                  // 0x3d0
    unsigned int uiForceDisableFrame;               // 0x3e0
    bool bEffectShaderVATSHighlight;                // 0x3e4
    bool ForceEffectShaderPremultAlpha;             // 0x3e5
    bool ForceDisableSSR;                           // 0x3e6
    bool ForceDisableGodrays;                       // 0x3e7
    bool ForceDisableDirLights;                     // 0x3e8
    bool PendingForceDisableSSR;                    // 0x3e9
    bool PendingForceDisableGodrays;                // 0x3ea
    bool PendingForceDisableDirLights;              // 0x3eb
};

extern "C" {
extern unsigned DAT_143848cb0;  // NiColorA::BLACK.r  (src: PDB 1.10.155)
extern unsigned DAT_143848cb4;  // NiColorA::BLACK.g  (src: PDB 1.10.155)
extern unsigned DAT_143848cb8;  // NiColorA::BLACK.b  (src: PDB 1.10.155)
extern unsigned DAT_143848cbc;  // NiColorA::BLACK.a  (src: PDB 1.10.155)
extern unsigned __int64 DAT_145c08fd8;  // NiPoint2::ZERO  (src: PDB 1.10.155)
}

// BSShaderManager::State::State  (src: PDB 1.10.155)
ShaderState* FUN_1427d5ef0(ShaderState* pState)
{
    ShaderState* st = pState;
    int colorCount = 15;
    int maskCount = 15;

    st->uiFrameCount = 0;
    *reinterpret_cast<unsigned*>(&st->LoadedRange.r) = DAT_143848cb0;
    *reinterpret_cast<unsigned*>(&st->LoadedRange.g) = DAT_143848cb4;
    *reinterpret_cast<unsigned*>(&st->LoadedRange.b) = DAT_143848cb8;
    *reinterpret_cast<unsigned*>(&st->LoadedRange.a) = DAT_143848cbc;
    st->bInterior = 0;
    st->bLiteBrite = 0;
    st->bDeferredRGBEmit = 1;
    st->bDeferredRGBSpec = 1;
    std::atomic_signal_fence(std::memory_order_release);

    st->bMenuScreenPremultAlpha = 0;
    st->bMenuScreenPostAA = 0;
    st->fMenuScreenAlpha = 0.0f;
    st->CharacterLightEnabled = 1;
    st->ScreenSpaceReflectionsEnabled = 0;
    st->ScreenSpaceSubsurfaceScatteringEnabled = 0;

    st->uiPipboyScreenTarget = 0;
    st->spPipboyFXTexture = nullptr;
    st->fPipboyScreenEmitIntensity = 0.0f;
    st->fPipboyScreenDiffuseIntensity = 0.0f;
    st->fPipboyScreenEmitIntensityWA = 0.0f;
    st->fPipboyScreenDiffuseIntensityWA = 0.0f;
    st->fSpecularLODStartFadeSquared = 0.0f;
    st->fSpecularLODEndSquared = 0.0f;
    st->fLandLOFadeSeconds = 1.0f;
    st->fLeafAnimDampenDistStartSPU = 0.0f;

    st->fLeafAnimDampenDistEndSPU = 0.0f;
    st->kOldGridArrayCenter = *reinterpret_cast<NiPoint2*>(&DAT_145c08fd8);
    NiPoint2 zeroPoint = *reinterpret_cast<NiPoint2*>(&DAT_145c08fd8);
    st->kfGriddArrayLerpStart = 0.0f;
    st->kGridArrayCenter = zeroPoint;
    std::atomic_signal_fence(std::memory_order_release);

    st->bLODFadeInProgress = 0;
    st->cSceneGraph = 0;
    st->usDebugMode = 0;
    st->uiDebugColorWrite = 5;

    st->DirectionalAmbientTransform.m_fScale = 1.0f;
    st->LocalDirectionalAmbientTransform.m_fScale = 1.0f;
    st->AmbientSpecular.r = 0.0f;
    st->AmbientSpecular.g = 0.0f;
    st->AmbientSpecular.b = 0.0f;
    st->AmbientSpecular.a = 0.0f;
    st->bAmbientSpecularEnabled = 0;
    st->uiTextureTransformCurrentBuffer = 0;
    st->uiTextureTransformFlipMode = 1;
    st->uiCameraInWaterState = 0;

    st->fCameraNear = 0.0f;
    st->fCameraFar = 0.0f;
    st->fWaterIntersect = 0.0f;
    st->MenuScreenBlendParams.r = 0.0f;
    st->MenuScreenBlendParams.g = 0.0f;
    st->MenuScreenBlendParams.b = 0.0f;
    st->MenuScreenBlendParams.a = 0.0f;
    st->DebugTintColor.r = 0.0f;
    st->DebugTintColor.g = 0.0f;
    st->DebugTintColor.b = 0.0f;
    st->DebugTintColor.a = 0.0f;
    st->fBoneTintingTiming = 0.0f;
    st->spClipVolumeGeom = nullptr;

    st->MaskRectParams.r = 0.0f;
    st->MaskRectParams.g = 0.0f;
    st->MaskRectParams.b = 0.0f;
    st->MaskRectParams.a = 0.0f;

    std::atomic_signal_fence(std::memory_order_acquire);
    float* pMask = &st->pUIMaskRectsA[0].b;
    do {
        --maskCount;
        *(reinterpret_cast<unsigned __int64*>(pMask) - 1) = 0;
        *reinterpret_cast<unsigned __int64*>(pMask) = 0;
        pMask += 4;
    } while (maskCount >= 0);

    float* pColor = &st->pUIMaskRectColorsA[0].b;
    do {
        --colorCount;
        *(reinterpret_cast<unsigned __int64*>(pColor) - 1) = 0;
        *reinterpret_cast<unsigned __int64*>(pColor) = 0;
        pColor += 4;
    } while (colorCount >= 0);

    st->CharacterLightParams.r = 0.02f;
    st->CharacterLightParams.g = 0.0f;
    st->CharacterLightParams.b = 0.0f;
    st->CharacterLightParams.a = 0.0f;

    std::atomic_signal_fence(std::memory_order_acquire);
    st->uiForceDisableFrame = 0;
    st->bEffectShaderVATSHighlight = 1;
    st->ForceEffectShaderPremultAlpha = 0;
    st->ForceDisableSSR = 0;
    st->ForceDisableGodrays = 0;
    st->ForceDisableDirLights = 0;
    st->PendingForceDisableSSR = 0;
    st->PendingForceDisableGodrays = 0;
    st->PendingForceDisableDirLights = 0;

    memset(st->pShadowSceneNode, 0, sizeof(st->pShadowSceneNode));
    st->fTimerValues[5] = 0.0f;

    return st;
}
}   // namespace f4m_1427d5ef0
