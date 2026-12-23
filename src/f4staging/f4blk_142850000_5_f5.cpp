// src/f4staging/f4blk_142850000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x142855e60
namespace f4m_142855e60 {
class NiCamera;
class BSShaderProperty;
class BSGeometry;
class BSLight;
class ImageSpaceManager;

template <class T> class NiPointer {
public:
  NiPointer(const NiPointer &arOther) : m_pObject(arOther.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

class BSTriShape : public NiRefObject {};

class BSShader {
public:
  virtual ~BSShader();
  char cShaderState[0x110]; // not decoded here
};

// Offsets below are the ones this function reads; the names of the last two fields are inferred.
class BSDFCompositeShader : public BSShader {
public:
  char cTechniqueState[8];
  BSGeometry *pScreenGeometry; // 0x120
};

class BSRenderPass {
public:
  BSRenderPass(BSShader *apShader, BSShaderProperty *apProperty, BSGeometry *apGeometry, unsigned int auiPassEnum,
               unsigned char aucNumLights, BSLight **appLights);
  ~BSRenderPass();
  char cLinks[0x48];       // not decoded here
  unsigned int uiPassEnum; // 0x48
  unsigned char ucFlags;   // 0x4c (inferred)
  unsigned char ucNumLights;
  unsigned char ucLODMode; // 0x4e (inferred)
  char cTail[0x11];
};

class ImageSpaceEffectParam {
public:
  virtual ~ImageSpaceEffectParam() {}
};

class BSImagespaceShaderCopyParam : public ImageSpaceEffectParam {
public:
  BSImagespaceShaderCopyParam() : bPointSample(true) {}
  bool bPointSample; // 0x8 (name inferred)
};

class ImageSpaceEffect {
public:
  struct EffectDesc;
  virtual ~ImageSpaceEffect();
  virtual void Render(BSTriShape *apTriShape, ImageSpaceEffectParam *apParam);
  virtual void Dispatch(ImageSpaceEffectParam *apParam, bool abCompute, unsigned int auiIndex, EffectDesc *apDesc);
  virtual void Setup(ImageSpaceManager *apManager, ImageSpaceEffectParam *apParam);
  virtual void Shutdown();
  virtual void BorrowTextures(ImageSpaceEffectParam *apParam);
  virtual void ReturnTextures();
  virtual void UpdateComputeShaderParam(unsigned int auiIndex);
  virtual bool IsActive();
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {};

// The effect in slot 71 keeps an enable byte at 0x121 (class and field names inferred).
class ImageSpaceEffectOption : public ImageSpaceEffect {
public:
  char cEffectState[0x119];
  bool bEnabled; // 0x121
};

template <class T> struct NiTPrimitiveArray {
  void *vtable;
  T *m_pBase;
  unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
  T GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }
};

class ImageSpaceManager {
public:
  ImageSpaceEffect *GetEffect(int aiEffect) const { return pEffectList.GetAt(aiEffect); }
  BSImagespaceShader *GetShaderEffect(int aiEffect) const { return static_cast<BSImagespaceShader *>(GetEffect(aiEffect)); }
  NiPointer<BSTriShape> GetDynamicScreenTriShape() const { return spDynamicScreenTriShape; }
  void RenderEffect(int aiEffect, ImageSpaceEffectParam *apParam) {
    BSImagespaceShader *pShader = GetShaderEffect(aiEffect);
    pShader->Render(GetDynamicScreenTriShape(), apParam);
  }

  int ScissorRect[4];
  NiTPrimitiveArray<ImageSpaceEffect *> pEffectList;
  BSTriShape *spScreenTriShape, *spScreenTriShapeColors, *spDynamicScreenTriShape;
};

namespace BSGraphics {
class State;
class Renderer;
class RenderTargetManager;

// The part of the per-thread render state this function touches (field names inferred).
struct RendererShadowState {
  unsigned int uiStateUpdateFlags;
  char cShaderState[0x14];
  unsigned int uiPSTextureDirtyFlags; // 0x18
  char cRenderState[0xc8 - 0x1c];
  unsigned int uiAlphaBlendMode; // 0xc8
  unsigned int uiPad0cc;
  unsigned int uiDepthStencilDepthMode; // 0xd0
  char cTextureState[0x3a0 - 0xd4];
  unsigned int uiPSTextureFilterMode[16]; // 0x3a0
};
struct Context {
  char cDeviceData[0x1b70];
  RendererShadowState ShadowState;
};
} // namespace BSGraphics

extern BSGraphics::Context *DAT_1461ddc68;
extern __declspec(thread) BSGraphics::Context *DAT_146a8cb20;

static inline BSGraphics::RendererShadowState &CurrentShadowState() {
  return DAT_146a8cb20 ? DAT_146a8cb20->ShadowState : DAT_1461ddc68->ShadowState;
}
static inline unsigned int GetDepthStencilDepthMode() { return CurrentShadowState().uiDepthStencilDepthMode; }
static inline void SetDepthStencilDepthMode(unsigned int auiMode) {
  BSGraphics::RendererShadowState &rState = CurrentShadowState();
  if (rState.uiDepthStencilDepthMode != auiMode) {
    rState.uiStateUpdateFlags |= 0x10;
    rState.uiDepthStencilDepthMode = auiMode;
  }
}
static inline void SetAlphaBlendMode(unsigned int auiMode) {
  BSGraphics::RendererShadowState &rState = CurrentShadowState();
  if (rState.uiAlphaBlendMode != auiMode) {
    rState.uiStateUpdateFlags |= 0x10;
    rState.uiAlphaBlendMode = auiMode;
  }
}
static inline void SetTextureFilterMode(unsigned int auiStage, unsigned int auiMode) {
  BSGraphics::RendererShadowState &rState = CurrentShadowState();
  if (rState.uiPSTextureFilterMode[auiStage] != auiMode) {
    rState.uiPSTextureDirtyFlags |= 1 << auiStage;
    rState.uiPSTextureFilterMode[auiStage] = auiMode;
  }
}

struct BSBatchRendererState {
  char cPassState[0x1c];
  int iCount; // 0x1c (inferred)
};
class BSShaderAccumulator {
public:
  char cAccumulationState[0x478];
  BSBatchRendererState *pDecalState; // 0x478 (inferred)
};
class ShadowSceneNode {
public:
  char cSceneState[0x2f8];
  float fFogAmount; // 0x2f8 (inferred)
};

extern BSGraphics::State DAT_146541ef0;
extern BSGraphics::Renderer DAT_1461e0900;
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern unsigned int DAT_146723274;
extern NiCamera *DAT_146723238;
extern BSShaderAccumulator *DAT_146723350;
extern ShadowSceneNode *DAT_1467231b0;
extern ImageSpaceManager *DAT_1467220e8;
extern BSShader *DAT_146732948;
extern bool DAT_146721bd1, DAT_146721f56, DAT_146721bd2, DAT_14672327c, DAT_1438c938d, DAT_146732cf8, DAT_1438c9388;
extern float DAT_1438c937c, DAT_1467231bc;
extern int DAT_146732944;

extern void FUN_14289cb60();
extern void FUN_141b63170(unsigned int auiStage);
extern void FUN_141d215c0(BSGraphics::State *self, const NiCamera *apCamera, bool aAddJitter, float aDepthNear,
                          float aDepthFar);
extern bool FUN_14282f1e0(BSShaderAccumulator *self, int aiGroup);
extern void FUN_141d318b0(BSGraphics::RenderTargetManager *self, int aIndex, int aRenderTarget, int aMode);
extern void FUN_141d31940(BSGraphics::RenderTargetManager *self, int aDepthStencilTarget, int aMode, int aSlice,
                          bool abUseHTILE);
extern void FUN_141d31ac0(BSGraphics::RenderTargetManager *self);
extern BSShader *FUN_1427d4dd0(int aiShaderIndex);
extern bool FUN_14287f770(BSRenderPass *apRenderpass, unsigned int uicurrentPass, bool abAlphaPass);
extern void FUN_14287fbb0();
extern void FUN_14282f110(BSShaderAccumulator *self, unsigned int auiGeometryGroup, bool abAlphaPass);
extern void FUN_141d32ae0(BSGraphics::RenderTargetManager *self, int aDepthTarget);
extern void FUN_141d0b770(BSGraphics::Renderer *self, float r, float g, float b, float a);
extern void FUN_141d32b50(BSGraphics::RenderTargetManager *self, int aDepthTarget);
extern void FUN_141d329d0(BSGraphics::RenderTargetManager *self, int aRenderTarget);
extern void FUN_141d32a40(BSGraphics::RenderTargetManager *self, int aRenderTarget);
extern void FUN_141d0b800(BSGraphics::Renderer *self);
extern void FUN_141d31f00(BSGraphics::RenderTargetManager *self, unsigned int aStage, int aRenderTarget, int aMode,
                          bool aCopy);
// Departs from the PDB (SyncDepthTarget(int)): the call site passes a second argument, so the address is shared
// with a two-parameter function.
extern void FUN_141d32d60(BSGraphics::RenderTargetManager *self, int aDepthTarget, bool abSecond);
extern void FUN_142850100();

namespace DrawWorld {
// src: PC_PDB_2019 0x142855e60
void DeferredComposite() {
  FUN_14289cb60();
  FUN_141b63170(DAT_146723274);
  FUN_141d215c0(&DAT_146541ef0, DAT_146723238, true, 0.0f, 1.0f);
  bool bDecals = FUN_14282f1e0(DAT_146723350, 10);
  bool bSSR = DAT_146721bd1 && !DAT_146721f56;
  bool bWetness = DAT_146721bd2;
  bool bSplit = bSSR || bWetness;
  if (bSplit)
    FUN_141d318b0(&DAT_14384fd30, 0, 2, 3);
  else
    FUN_141d318b0(&DAT_14384fd30, 0, 1, 3);
  FUN_141d318b0(&DAT_14384fd30, 1, -1, 3);
  FUN_141d31940(&DAT_14384fd30, 1, 3, 0, false);
  FUN_141d31ac0(&DAT_14384fd30);
  unsigned int uiFlags = 8;
  if (!bSplit) {
    uiFlags |= 0x20;
    if (!bDecals)
      uiFlags |= 0x40;
    if (DAT_1467220e8->GetEffect(69)->IsActive() || DAT_1467220e8->GetEffect(70)->IsActive() ||
        static_cast<ImageSpaceEffectOption *>(DAT_1467220e8->GetEffect(71))->bEnabled)
      uiFlags |= 0x200;
  }
  if (DAT_1467231b0->fFogAmount > 0.0f)
    uiFlags |= 0x20000;
  if (DAT_14672327c)
    uiFlags |= 0x10000;
  if (bWetness)
    uiFlags |= 0x80;
  BSRenderPass temppass(DAT_146732948, 0, static_cast<BSDFCompositeShader *>(FUN_1427d4dd0(6))->pScreenGeometry,
                        uiFlags, 0, 0);
  temppass.ucLODMode = 0;
  FUN_14287f770(&temppass, temppass.uiPassEnum, false);
  FUN_14287fbb0();
  if (bDecals) {
    FUN_141d215c0(&DAT_146541ef0, DAT_146723238, true, DAT_1467231bc, DAT_1438c937c);
    unsigned int uiOldDepthMode = GetDepthStencilDepthMode();
    SetDepthStencilDepthMode(9);
    FUN_141d318b0(&DAT_14384fd30, 0, 30, 3);
    FUN_14282f110(DAT_146723350, 21, false);
    SetDepthStencilDepthMode(uiOldDepthMode);
    FUN_141d318b0(&DAT_14384fd30, 0, -1, 3);
    FUN_141d215c0(&DAT_146541ef0, DAT_146723238, true, 0.0f, 1.0f);
    if (DAT_146732944 == 0)
      DAT_146732944 = 2;
  } else {
    if (DAT_146732944 < 1 || DAT_146732944 > 4 || DAT_146732944 == 2)
      DAT_146732944 = 0;
  }
  if (bSSR) {
    FUN_141d32ae0(&DAT_14384fd30, 2);
    bool bHadDecals = DAT_1438c938d;
    DAT_1438c938d = DAT_146723350->pDecalState && DAT_146723350->pDecalState->iCount != 0;
    int iDepthMode = (bHadDecals || DAT_1438c938d) ? 0 : 3;
    FUN_141d0b770(&DAT_1461e0900, 0.0f, 0.0f, 0.0f, 0.0f);
    FUN_141d318b0(&DAT_14384fd30, 0, 4, 3);
    FUN_141d318b0(&DAT_14384fd30, 1, 8, 0);
    FUN_141d31940(&DAT_14384fd30, 2, iDepthMode, 0, false);
    if (DAT_1438c938d) {
      BSImagespaceShader *pCopy = DAT_1467220e8->GetShaderEffect(76);
      BSImagespaceShaderCopyParam copyParam;
      pCopy->Render(DAT_1467220e8->GetDynamicScreenTriShape(), &copyParam);
      FUN_14282f110(DAT_146723350, 11, false);
    }
    DAT_1467220e8->RenderEffect(195, 0);
    FUN_141d32b50(&DAT_14384fd30, 2);
    SetAlphaBlendMode(0);
    SetDepthStencilDepthMode(2);
    FUN_141d215c0(&DAT_146541ef0, DAT_146723238, true, 0.0f, 1.0f);
    DAT_1467220e8->RenderEffect(196, 0);
    FUN_141d329d0(&DAT_14384fd30, 6);
    DAT_1467220e8->RenderEffect(197, 0);
    DAT_1467220e8->RenderEffect(198, 0);
    FUN_141d32a40(&DAT_14384fd30, 6);
    FUN_141d318b0(&DAT_14384fd30, 0, 1, 3);
    FUN_141d318b0(&DAT_14384fd30, 1, -1, 3);
    FUN_141d31940(&DAT_14384fd30, 1, 3, 0, false);
    FUN_141d31ac0(&DAT_14384fd30);
    FUN_141d0b800(&DAT_1461e0900);
  } else {
    FUN_141d318b0(&DAT_14384fd30, 0, 1, 3);
    FUN_141d318b0(&DAT_14384fd30, 1, -1, 3);
    FUN_141d31940(&DAT_14384fd30, 1, 3, 0, false);
    FUN_141d31ac0(&DAT_14384fd30);
  }
  FUN_141d215c0(&DAT_146541ef0, DAT_146723238, false, DAT_1467231bc, DAT_1438c937c);
  if (bSplit) {
    unsigned int uiFogFlags = 0x20;
    if (!bDecals)
      uiFogFlags |= 0x40;
    if (bSSR)
      uiFogFlags |= 0x800;
    if (bWetness) {
      uiFogFlags |= 0x100;
      FUN_141d31f00(&DAT_14384fd30, 15, 40, 0, false);
      SetTextureFilterMode(15, 0);
    }
    if (DAT_14672327c)
      uiFogFlags |= 0x10000;
    if (DAT_1467220e8->GetEffect(69)->IsActive() || DAT_1467220e8->GetEffect(70)->IsActive() ||
        static_cast<ImageSpaceEffectOption *>(DAT_1467220e8->GetEffect(71))->bEnabled)
      uiFogFlags |= 0x200;
    if (uiFogFlags) {
      BSRenderPass temppassfog(DAT_146732948, 0,
                               static_cast<BSDFCompositeShader *>(FUN_1427d4dd0(6))->pScreenGeometry, uiFogFlags, 0,
                               0);
      temppassfog.ucLODMode = 0;
      FUN_14287f770(&temppassfog, temppassfog.uiPassEnum, false);
      FUN_14287fbb0();
    }
  }
  if (bDecals) {
    FUN_141d215c0(&DAT_146541ef0, DAT_146723238, true, DAT_1467231bc, DAT_1438c937c);
    BSRenderPass temppass(DAT_146732948, 0, static_cast<BSDFCompositeShader *>(FUN_1427d4dd0(6))->pScreenGeometry,
                          DAT_146732cf8 ? 0x8040 : 0x40, 0, 0);
    temppass.ucLODMode = 0;
    FUN_14287f770(&temppass, temppass.uiPassEnum, false);
    FUN_14287fbb0();
    FUN_141d318b0(&DAT_14384fd30, 0, 1, 3);
    FUN_14282f110(DAT_146723350, 10, false);
    FUN_141d32d60(&DAT_14384fd30, 2, false);
  }
  FUN_141d215c0(&DAT_146541ef0, DAT_146723238, true, DAT_1467231bc, DAT_1438c937c);
  if (DAT_1438c9388)
    FUN_142850100();
}
} // namespace DrawWorld
}   // namespace f4m_142855e60
