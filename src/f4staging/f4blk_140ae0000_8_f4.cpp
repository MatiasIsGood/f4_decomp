// src/f4staging/f4blk_140ae0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x140ae8110
namespace f4m_140ae8110 {
class ImageSpaceEffectParam;
class UI;
class NiCamera;
class ShadowSceneNode;
class ImageSpaceManager;
struct ImageSpaceBaseData;
struct RenderTargetManager;
struct GraphicsRenderer;

class NiAVObject {
public:
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual NiAVObject *IsFadeNode();
};

struct NiColorA {
    float r, g, b, a;
};

template <class T>
class NiPointer {
public:
    operator T *() const { return pObject; }
    T *operator->() const { return pObject; }
    T *pObject;
};

namespace Interface3D {
class Renderer;
}

struct MenuEffect {
    char pad000[0xb0];
    bool bDrawingMenus;
    char pad0b1[0x108 - 0xb1];
    Interface3D::Renderer *pRenderer;
};
struct ImageEffects {
    char pad000[0x218];
    MenuEffect *pMenuEffect;
};
class ImageSpaceManager {
public:
    char pad00[0x18];
    ImageEffects *pEffects;
    char pad20[0x68 - 0x20];
    const ImageSpaceBaseData *pOverrideBaseData;
};

struct RenderState {
    unsigned uiDirty;
    char pad004[0xd0 - 4];
    int iAlphaBlendMode;

    void SetMode(int aiMode) {
        if (iAlphaBlendMode != aiMode) {
            uiDirty |= 0x10;
            iAlphaBlendMode = aiMode;
        }
    }
};
struct RenderContext {
    char pad0000[0x1b70];
    RenderState state;
};

extern bool FUN_1420438b0(UI *self, const BSFixedString &arCustomRenderName);
extern void FUN_141d329d0(RenderTargetManager *self, int aRenderTarget);
extern void FUN_141d32ae0(RenderTargetManager *self, int aDepthTarget);
extern void FUN_141d0b770(GraphicsRenderer *self, float r, float g, float b, float a);
extern void FUN_141d318b0(RenderTargetManager *self, int aIndex, int aRenderTarget, int aMode);
extern void FUN_141d31ac0(RenderTargetManager *self);
extern void FUN_141d0b760(GraphicsRenderer *self);
extern void FUN_1401e9080(NiCamera *apCamera);
extern bool FUN_142043870(UI *self, const BSFixedString &arCustomRenderName);
extern void FUN_141b10930(BSReadWriteLock *self);
extern void FUN_141d31940(RenderTargetManager *self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern void FUN_1427da130(ImageSpaceManager *self, int aiEffect, int aiDestTarget, ImageSpaceEffectParam *apParam);
extern void FUN_141b10bf0(BSReadWriteLock *self);
extern void FUN_1427dac60(ImageSpaceManager *self);
extern void FUN_1427daa80(ImageSpaceManager *self, const ImageSpaceBaseData *apBaseData);
extern void FUN_1427dabe0(ImageSpaceManager *self);
extern void FUN_141d0b970(GraphicsRenderer *self, int aeClearFlags);
extern void FUN_1427dac90(ImageSpaceManager *self);
extern void FUN_1427da930(int auiSrc, int auiDst, bool abResizeToFullResolution);
extern bool FUN_1420438f0(UI *self, const BSFixedString &arCustomRenderName, bool abRenderMenu);
extern void FUN_1427da0d0(ImageSpaceManager *self, int aiEffect, int aiSourceTarget, int aiDestTarget, ImageSpaceEffectParam *apParam);
extern void FUN_141d32a40(RenderTargetManager *self, int aRenderTarget);
extern void FUN_141d32b50(RenderTargetManager *self, int aDepthTarget);

struct TraverseClosure {
    Interface3D::Renderer *pThis;
};
extern unsigned FUN_140aeb440(NiAVObject *apRoot, TraverseClosure &arVisitor);

extern UI *DAT_1458d0898;
extern RenderTargetManager DAT_14384fd30;
extern GraphicsRenderer DAT_1461e0900;
extern bool DAT_1458df4c2;
extern int DAT_146721bd4;
extern ImageSpaceManager *DAT_1467220e8;
extern ImageSpaceBaseData DAT_1467220f0;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern __declspec(thread) RenderContext *DAT_146a8cb20;
extern RenderContext *DAT_1461ddc68;

inline RenderState &CurrentRenderState() {
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { FUN_141b10930(pLock); }
    ~BSAutoReadLock() {
        if (pLock)
            FUN_141b10bf0(pLock);
    }
    BSReadWriteLock *pLock;
};

namespace Interface3D {
class Renderer {
public:
    char ColorFXInfosA[24];
    char BackgroundFXInfosA[24];
    BSReadWriteLock CachedQuadsLock;
    NiColorA ClearColor;
    float OpacityAlpha;
    bool bEnabled;
    bool _Offscreen3DEnabled;
    bool bHideScreenWhenDisabled;
    bool bUsePremultAlpha;
    bool bClearRenderTarget;
    bool bClearDepthStencilMainScreen;
    bool bClearDepthStencilOffscreen;
    bool bPostAA;
    bool bUseFullPremultAlpha;
    bool AlwaysRenderWhenEnabled;
    bool bDefRenderMainScreen;
    bool EnableAO;
    bool UseLongRangeCamera;
    bool NeedsLightSetup;
    bool NeedsLightSetupOffscreen;
    int bgmode;
    int postfx;
    int highlightfx;
    int omsize;
    int screenmode;
    int eMenuBlend;
    int eDepth;
    NiPointer<NiAVObject> spWorldAttachedElementRoot;
    NiPointer<NiAVObject> spScreenAttachedElementRoot;
    NiPointer<NiAVObject> spOffscreenElement;
    char spDisplayGeometryA[24];
    NiAVObject *pElementRequiringFullVieport;
    NiAVObject *pHighlightedElement;
    bool bHighlightOffscreen;
    char pipfx[112];
    char vatsfx[112];
    NiPointer<NiAVObject> spAccum;
    NiPointer<NiCamera> spCamera_PipboyAspect;
    NiPointer<NiCamera> spCamera_NativeAspect;
    NiPointer<NiCamera> spCamera_NativeAspect_LongRange;
    int iCustomRenderTarget;
    int iCustomSwapTarget;
    char MainLightsA[24];
    char OffscreenLightsA[24];
    float fMenuDiffuseIntensity;
    float fMenuEmitIntensity;
    float fMenuDiffuseIntensityWA;
    float fMenuEmitIntensityWA;
    BSFixedString strName;
    BSFixedString strScreenGeomName;
    BSFixedString strScreenMaterialName;
    BSFixedString strMaskedGeomName;
    BSFixedString strMaskedMaterialName;
    void *pDirectionalLight;
    NiPointer<ShadowSceneNode> spScreenSSN;
    NiPointer<ShadowSceneNode> spOffscreenSSN;

private:
    unsigned InitialOffscreenTarget();
    void DisableDisplays();
    void DrawModel(NiAVObject *apRoot, ShadowSceneNode *apSSN, NiCamera *apCamera, unsigned auiTarget, bool abUseForwardRenderer, bool bClearDepthStencil, bool aCameraJitter);
    void DrawPostFX();
    void RenderPrepassesAndMenus();
public:

    int GetDestTarget() const {
        int dest = iCustomRenderTarget;
        if (dest == -1) {
            switch (postfx) {
            case 2:
            case 3:
                dest = 63;
                break;
            default:
                switch (omsize) {
                case 0:
                    dest = 60;
                    break;
                case 1:
                    dest = 63;
                    break;
                case 2:
                    dest = 64;
                    break;
                }
                break;
            }
        }
        return dest;
    }

    NiCamera *GetCamera(unsigned auiTarget) const {
        if (auiTarget == 60 || auiTarget == 61)
            return spCamera_PipboyAspect;
        return UseLongRangeCamera ? spCamera_NativeAspect_LongRange : spCamera_NativeAspect;
    }

    bool IsPostFXDeferredStyle() const {
        switch (postfx) {
        case 4:
        case 5:
        case 6:
            return true;
        default:
            return false;
        }
    }
    static void SetClear(const NiColorA &c) {
        FUN_141d0b770(&DAT_1461e0900, c.r, c.g, c.b, c.a);
    }
    bool UsesDeferredRenderer() const {
        if (IsPostFXDeferredStyle() || postfx == 3)
            return true;
        return false;
    }
};
}

// src: PC_PDB_2019 0x140ae8110
void Interface3D::Renderer::RenderPrepassesAndMenus() {
    ScopedMemoryContext context(0x42);
    FUN_1420438b0(DAT_1458d0898, strName);
    unsigned target = InitialOffscreenTarget();
    int dest = GetDestTarget();
    FUN_141d329d0(&DAT_14384fd30, target);
    if (target != dest)
        FUN_141d329d0(&DAT_14384fd30, dest);
    if (omsize == 0)
        FUN_141d32ae0(&DAT_14384fd30, 3);

    bool bOffscreen;
    if (_Offscreen3DEnabled && (spOffscreenElement || (pHighlightedElement && bHighlightOffscreen)))
        bOffscreen = true;
    else
        bOffscreen = false;
    int menuTarget = omsize == 0 ? 60 : 52;
    int depth = omsize == 0 ? 3 : 1;

    if ((highlightfx == 1 && bHighlightOffscreen) || postfx == 4) {
        DAT_1458df4c2 = true;
        FUN_141d0b770(&DAT_1461e0900, 0.0f, 0.0f, 0.0f, 0.0f);
        FUN_141d318b0(&DAT_14384fd30, 0, 62, 0);
        FUN_141d31ac0(&DAT_14384fd30);
        FUN_141d0b760(&DAT_1461e0900);
        FUN_1401e9080(GetCamera(target));
        DAT_1458df4c2 = false;
    }

    if (screenmode != 0) {
        NiAVObject *pRoot;
        if (screenmode == 1)
            pRoot = spWorldAttachedElementRoot;
        else
            pRoot = spScreenAttachedElementRoot;
        DAT_146721bd4 = dest;
        if (bOffscreen || FUN_142043870(DAT_1458d0898, strName)) {
            TraverseClosure visitor = { this };
            FUN_140aeb440(pRoot, visitor);
        } else {
            DisableDisplays();
        }
    }

    switch (postfx) {
    case 2:
    case 3:
        if (spScreenAttachedElementRoot->IsFadeNode()) {
            MenuEffect *pEffect = DAT_1467220e8->pEffects->pMenuEffect;
            BSAutoReadLock lock(CachedQuadsLock);
            pEffect->pRenderer = this;
            FUN_141d31940(&DAT_14384fd30, depth, 3, 0, false);
            int renderTarget = bOffscreen ? menuTarget : target;
            FUN_141d318b0(&DAT_14384fd30, 0, renderTarget, 3);
            pEffect->bDrawingMenus = true;
            FUN_1427da130(DAT_1467220e8, 67, renderTarget, 0);
            pEffect->bDrawingMenus = false;
        } else {
            SetClear(ClearColor);
            FUN_141d318b0(&DAT_14384fd30, 0, bOffscreen ? menuTarget : target, bClearRenderTarget ? 0 : 3);
            FUN_141d31940(&DAT_14384fd30, depth, 3, 0, false);
        }
        break;
    default:
        SetClear(ClearColor);
        FUN_141d318b0(&DAT_14384fd30, 0, bOffscreen ? menuTarget : target, bClearRenderTarget ? 0 : 3);
        if (omsize == 2) {
            FUN_141d31940(&DAT_14384fd30, 0, 3, 0, false);
        } else {
            FUN_141d31940(&DAT_14384fd30, depth, bClearDepthStencilOffscreen ? 0 : 3, 0, false);
            if (bClearDepthStencilOffscreen)
                FUN_141d0b970(&DAT_1461e0900, 3);
        }
        break;
    }
    FUN_141d31ac0(&DAT_14384fd30);
    FUN_141d0b760(&DAT_1461e0900);

    if (bOffscreen) {
        ImageSpaceManager *pManager = DAT_1467220e8;
        FUN_1427dac60(pManager);
        const ImageSpaceBaseData *pOldData = pManager->pOverrideBaseData;
        FUN_1427daa80(pManager, &DAT_1467220f0);
        FUN_1427dabe0(pManager);
        CurrentRenderState().SetMode(2);
        DrawModel(spOffscreenElement, spOffscreenSSN, GetCamera(target), menuTarget, !UsesDeferredRenderer(), true, !bPostAA);
        CurrentRenderState().SetMode(1);
        FUN_1427daa80(pManager, pOldData);
        FUN_1427dabe0(pManager);
        FUN_1427dac90(pManager);
        if (postfx != 3 && postfx != 4)
            FUN_1427da930(menuTarget, target, false);
        else
            FUN_1427da930(menuTarget, 37, false);
    }

    bool bRendered = DAT_1458d0898 && FUN_1420438f0(DAT_1458d0898, strName, true);
    if ((bOffscreen || bRendered) && postfx != 0)
        DrawPostFX();
    if (highlightfx == 1)
        FUN_1427da0d0(DAT_1467220e8, 12, target, dest, 0);
    FUN_141d32a40(&DAT_14384fd30, target);
    if (target != dest)
        FUN_141d32a40(&DAT_14384fd30, dest);
    if (omsize == 0)
        FUN_141d32b50(&DAT_14384fd30, 3);
}
}   // namespace f4m_140ae8110

// @f4 0x140ae8c10
namespace f4m_140ae8c10 {
struct BSReadWriteLock {
  unsigned owner, count;
};
extern void FUN_141b10930(BSReadWriteLock *);
extern void FUN_141b10bf0(BSReadWriteLock *);
class OldScreenEffectControl {
public:
  float uvOffsetX, uvOffsetY, burstAmount, brightness, vScanState, vScanRate;
  float pulseIntensity, pulseRate, flickerMinDelay, flickerMaxDelay,
      flickerMinDuration, flickerMaxDuration;
  float flickerFrequency, flickerBrightness, vScanDelayMin, vScanDelayMax;
  void SetPulse(float first, float second) {
    pulseIntensity = first;
    pulseRate = second;
  }
  void SetFlicker(float first, float second) {
    flickerFrequency = first;
    flickerBrightness = second;
  }
  void SetFlickerDelay(float first, float second) {
    flickerMinDelay = first;
    flickerMaxDelay = second;
  }
  void SetFlickerDuration(float first, float second) {
    flickerMinDuration = first;
    flickerMaxDuration = second;
  }
  void SetVerticalScanDelay(float first, float second) {
    vScanDelayMin = first;
    vScanDelayMax = second;
  }
  bool doScanlines;
};
extern void FUN_1401e2570(OldScreenEffectControl *);
namespace Interface3D {
class Renderer;
}
struct MenuEffect {
  char parameters[0x108];
  Interface3D::Renderer *renderer;
};
struct ImageEffects {
  char effectSlots[0x218];
  MenuEffect *menuEffect;
};
class ImageSpaceManager {
public:
  char state[0x18];
  ImageEffects *effects;
};
class ImageSpaceEffectParam;
extern ImageSpaceManager *DAT_1467220e8;
extern void FUN_1427da0d0(ImageSpaceManager *, int, int, int,
                          ImageSpaceEffectParam *);
struct RenderTargetManager;
struct GraphicsRenderer;
extern RenderTargetManager DAT_14384fd30;
extern GraphicsRenderer DAT_1461e0900;
extern void FUN_141d31940(RenderTargetManager *, int, int, int, bool);
extern void FUN_141d318b0(RenderTargetManager *, int, int, int);
extern void FUN_141d0b770(GraphicsRenderer *, float, float, float, float);
extern void FUN_141d0b8b0(GraphicsRenderer *);
extern void FUN_141d0b760(GraphicsRenderer *);
extern float DAT_1438ca430, DAT_146732e38, DAT_1438ca428, DAT_146732e3c,
    DAT_146721bec, DAT_146721be8, DAT_1438ca42c;
extern float DAT_146732e00, DAT_145b5b6d4;
extern bool DAT_146732e04, DAT_1438ca2a1, DAT_1438ca2a0;
extern unsigned DAT_1458df4d8;
extern SettingT<INISettingCollection> bPipboyDisableFX;
extern SettingT<INISettingCollection> fPipboyFlickerBrightness;
extern SettingT<INISettingCollection> fPipboyFlickerDelayMax;
extern SettingT<INISettingCollection> fPipboyFlickerDelayMin;
extern SettingT<INISettingCollection> fPipboyFlickerDurationMax;
extern SettingT<INISettingCollection> fPipboyFlickerDurationMin;
extern SettingT<INISettingCollection> fPipboyFlickerFrequency;
extern SettingT<INISettingCollection> fPipboyPulseIntensity;
extern SettingT<INISettingCollection> fPipboyPulseRate;
extern SettingT<INISettingCollection> fPipboyScanlineFrequency;
extern SettingT<INISettingCollection> fPipboyVerticalScanDelayMax;
extern SettingT<INISettingCollection> fPipboyVerticalScanDelayMin;
extern SettingT<INISettingCollection> fPipboyVerticalScanRate;
struct ReadGuard {
  BSReadWriteLock *lock;
  explicit ReadGuard(BSReadWriteLock &value) : lock(&value) {
    FUN_141b10930(lock);
  }
  ~ReadGuard() {
    if (lock)
      FUN_141b10bf0(lock);
  }
};
namespace Interface3D {
class Renderer {
public:
  char shaderArrays[48];
  BSReadWriteLock CachedQuadsLock;
  char displayOptions[0x28];
  unsigned postfx, highlightfx, omsize;
  char geometry[0xb0 - 0x6c];
  void *pHighlightedElement;
  bool bHighlightOffscreen;
  char highlightState[3];
  OldScreenEffectControl pipfx;
  char otherEffects[0x1c0 - 0xbc - sizeof(OldScreenEffectControl)];
  int iCustomRenderTarget, iCustomSwapTarget;
  char lighting[0x200 - 0x1c8];
  float fMenuDiffuseIntensityWA, fMenuEmitIntensityWA;
  void DrawPostFX();
};
// src: PC_PDB_2019 0x140ae8c10
void Renderer::DrawPostFX() {
  if (postfx == 1) {
    pipfx.SetPulse(fPipboyPulseIntensity.uValue.f, fPipboyPulseRate.uValue.f);
    pipfx.SetFlicker(fPipboyFlickerFrequency.uValue.f,
                     fPipboyFlickerBrightness.uValue.f);
    pipfx.SetFlickerDelay(fPipboyFlickerDelayMin.uValue.f,
                          fPipboyFlickerDelayMax.uValue.f);
    pipfx.SetFlickerDuration(fPipboyFlickerDurationMin.uValue.f,
                             fPipboyFlickerDurationMax.uValue.f);
    pipfx.SetVerticalScanDelay(fPipboyVerticalScanDelayMin.uValue.f,
                               fPipboyVerticalScanDelayMax.uValue.f);
    pipfx.vScanRate = fPipboyVerticalScanRate.uValue.f;
    FUN_1401e2570(&pipfx);
    DAT_1438ca430 =
        pipfx.doScanlines ? fPipboyScanlineFrequency.uValue.f : 0.0f;
    DAT_146732e38 = pipfx.burstAmount;
    DAT_1438ca428 = pipfx.vScanState;
    DAT_146732e3c = pipfx.uvOffsetY;
    DAT_146721bec = fMenuDiffuseIntensityWA;
    DAT_146721be8 = fMenuEmitIntensityWA;
    DAT_1438ca42c = pipfx.brightness;
    int input, dest;
    dest = iCustomRenderTarget;
    if (dest == -1) {
      switch (postfx) {
      case 2:
      case 3:
        dest = 63;
        break;
      default: {
        switch (omsize) {
        case 0:
          dest = 60;
          break;
        case 1:
          dest = 63;
          break;
        case 2:
          dest = 64;
          break;
        }
      } break;
      }
    }
    int swap = iCustomSwapTarget;
    if (!postfx || (pHighlightedElement && bHighlightOffscreen)) {
      input = iCustomRenderTarget;
      if (input == -1) {
        switch (postfx) {
        case 2:
        case 3:
          input = 63;
          break;
        default: {
          switch (omsize) {
          case 0:
            input = 60;
            break;
          case 1:
            input = 63;
            break;
          case 2:
            input = 64;
            break;
          }
        } break;
        }
      }
    } else {
      input = swap;
      if (input == -1) {
        switch (postfx) {
        case 2:
        case 3:
          input = 63;
          break;
        default: {
          switch (omsize) {
          case 0:
            input = 61;
            break;
          case 1:
            input = 63;
            break;
          case 2:
            input = 64;
            break;
          }
        } break;
        }
      }
    }
    FUN_1427da0d0(DAT_1467220e8, bPipboyDisableFX.uValue.b ? 72 : 66, input,
                  dest, 0);
  } else if (postfx - 2u <= 1u) {
    int menuTarget = omsize == 0 ? 60 : 52;
    MenuEffect *effect = DAT_1467220e8->effects->menuEffect;
    ReadGuard guard(CachedQuadsLock);
    effect->renderer = this;
    FUN_141d31940(&DAT_14384fd30, 0, 3, 0, false);
    FUN_1427da0d0(DAT_1467220e8, 67, 63, postfx == 3 ? menuTarget : 62, 0);
    if (postfx == 3)
      FUN_1427da0d0(DAT_1467220e8, 68, 37,
                    iCustomRenderTarget == -1 ? 63 : iCustomRenderTarget, 0);
  } else if (postfx >= 4 && postfx <= 6) {
    DAT_146732e00 += DAT_145b5b6d4;
    unsigned mode = postfx;
    DAT_146732e04 = mode == 5 || mode == 6;
    if (DAT_1458df4d8 <= 0u) {
      FUN_141d0b770(&DAT_1461e0900, 0, 0, 0, 0);
      FUN_141d318b0(&DAT_14384fd30, 0, 15, 0);
      FUN_141d0b8b0(&DAT_1461e0900);
      FUN_141d0b760(&DAT_1461e0900);
    }
    if (postfx == 6) {
      DAT_1438ca2a1 = false;
      DAT_1438ca2a0 = false;
    } else {
      DAT_1438ca2a1 = true;
      DAT_1438ca2a0 = true;
    }
    int target;
    target = iCustomRenderTarget;
    if (target == -1) {
      switch (postfx) {
      case 2:
      case 3:
        target = 63;
        break;
      default: {
        switch (omsize) {
        case 0:
          target = 60;
          break;
        case 1:
          target = 63;
          break;
        case 2:
          target = 64;
          break;
        }
      } break;
      }
    }
    FUN_1427da0d0(DAT_1467220e8, 68, 26, target, 0);
  }
}
} // namespace Interface3D
}   // namespace f4m_140ae8c10
