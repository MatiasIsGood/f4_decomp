// src/f4staging/f4blk_142860000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14286c600
namespace f4m_14286c600 {
class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceTexture;
class ImageSpaceManager;

template <class T> struct NiTPrimitiveArray {
  virtual ~NiTPrimitiveArray();
  T &GetAt(unsigned index) const { return data[index]; }
  T *data;
  unsigned short capacity, end, count, growBy;
};
class ImageSpaceEffect {
public:
  struct EffectInput {
    int index, mode;
  };
  virtual ~ImageSpaceEffect();
  virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
  struct EffectDesc {
    unsigned startEffect, endEffect;
    ImageSpaceEffect *effect;
    void *inputs;
    void *outputs;
  };
  void AcquireRenderTargets();
  void ApplyEffectTextures(int);
  void ReleaseRenderTargets();
  virtual void Dispatch(ImageSpaceEffectParam *, bool, unsigned, EffectDesc *);
  virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
  virtual void Shutdown();
  virtual void BorrowTextures(ImageSpaceEffectParam *);
  virtual void ReturnTextures();
  virtual void UpdateComputeShaderParam(unsigned);
  virtual bool IsActive();
  virtual bool UpdateParams(ImageSpaceEffectParam *);
  virtual bool SetRenderStates(ImageSpaceEffectParam *);
  virtual bool RestoreRenderStates(ImageSpaceEffectParam *);

  ImageSpaceTexture *GetOutputTexture(unsigned pass, unsigned slot) const {
    int *outputs = pEffectOutput.GetAt(pass);
    return pTextures.GetAt(outputs[slot]);
  }
  bool bIsActive, bParamsChanged;
  NiTPrimitiveArray<ImageSpaceEffect *> pEffectList;
  NiTPrimitiveArray<ImageSpaceEffectParam *> pEffectParamList;
  NiTPrimitiveArray<ImageSpaceTexture *> pTextures, pVSTextures;
  NiTPrimitiveArray<EffectInput *> pEffectInputs;
  NiTPrimitiveArray<int *> pEffectOutput;
  bool bIsComputeShader;
  unsigned iNbOutput;
  bool bUseDynamicResolution;
};
struct IUnknown {
  virtual long QueryInterface(const void *, void **) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct ID3D11Device : IUnknown {};
struct ID3D11DeviceChild : IUnknown {
  virtual void GetDevice(ID3D11Device **) = 0;
  virtual long GetPrivateData(const void *, unsigned *, void *) = 0;
  virtual long SetPrivateData(const void *, unsigned, const void *) = 0;
  virtual long SetPrivateDataInterface(const void *, const IUnknown *) = 0;
};
struct ID3D11Resource : ID3D11DeviceChild {
  void ReleaseReference() { Release(); }
};
struct ID3D11View : ID3D11DeviceChild {
  virtual void GetResource(ID3D11Resource **) = 0;
};
struct ID3D11ShaderResourceView : ID3D11View {};
struct NV_GET_CURRENT_SLI_STATE {
  unsigned version, maxNumAFRGroups, numAFRGroups, currentAFRIndex,
      nextFrameAFRIndex, previousFrameAFRIndex, bIsCurAFRGroupNew;
};
typedef struct NvResourceHandle__ *NvResourceHandle;
extern "C" int NvAPI_D3D_GetCurrentSLIState(IUnknown *,
                                            NV_GET_CURRENT_SLI_STATE *);
extern "C" int NvAPI_D3D_GetObjectHandleForResource(IUnknown *,
                                                    ID3D11Resource *,
                                                    NvResourceHandle *);
extern "C" int NvAPI_D3D_BeginResourceRendering(IUnknown *, NvResourceHandle,
                                                unsigned);
extern "C" int NvAPI_D3D_EndResourceRendering(IUnknown *, NvResourceHandle,
                                              unsigned);

class ImageSpaceTexture {};
extern int FUN_1428cda60(const ImageSpaceTexture *);
namespace BSShaderRenderTargets {
unsigned GetSAOZMipCount();
}
namespace BSGraphics {
class RenderTargetManager;
}
extern unsigned FUN_141d33110(BSGraphics::RenderTargetManager *, int);
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern bool DAT_1461e2ec8, DAT_146723be0;
extern ID3D11Device *DAT_1461e0958;
struct RenderTargetView {
  ID3D11View *view;
  void *remainingViews[5];
};
extern RenderTargetView DAT_1461e1390[];
extern float DAT_143850cb8, DAT_143850cbc;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScopedMemoryContext {
  unsigned previous;
  explicit ScopedMemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
};
class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect {
public:
  char RawAOData[64], CameraZAndMipsData[16], BlurData[16];
  int m_CurrentFrame;
  bool EditorMode;
  float previousDynamicWidthRatio, previousDynamicHeightRatio;
  bool DepthBufferRendering, AOEnabled;
  virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};

// src: PC_PDB_2019 0x14286c600
void ImageSpaceEffectScalableAmbientObscuranceCS::Render(
    BSTriShape *apGeometry, ImageSpaceEffectParam *apParam) {
  ScopedMemoryContext context(31);
  if (++m_CurrentFrame >= 2)
    m_CurrentFrame = 0;
  BorrowTextures(apParam);
  AcquireRenderTargets();
  EffectDesc effectDesc;
  effectDesc.inputs = 0;
  effectDesc.outputs = 0;
  effectDesc.startEffect = 0;
  effectDesc.endEffect = 9;
  effectDesc.effect = this;
  unsigned count = DepthBufferRendering && !AOEnabled ? 5 : pEffectList.end;
  for (unsigned i = 0; i < count; ++i) {
    if ((i == 6 || i == 8) && m_CurrentFrame == 0)
      continue;
    if ((i == 5 || i == 7) && m_CurrentFrame == 1)
      continue;
    if (i >= 1 && i <= 4 &&
        (i + 1) * 2 >= BSShaderRenderTargets::GetSAOZMipCount())
      continue;
    ApplyEffectTextures(i);
    UpdateParams(apParam);
    ImageSpaceEffectParam *pass = pEffectParamList.data[i];
    SetRenderStates(pass);
    ImageSpaceEffect *effect = pEffectList.data[i];
    if (!effect->bIsComputeShader)
      effect->Render(apGeometry, pass);
    else {
      NvResourceHandle nvHandle = 0;
      ID3D11Resource *pSAOTexture = 0;
      if ((i == 5 || i == 6) && DAT_1461e2ec8) {
        NV_GET_CURRENT_SLI_STATE sliState;
        sliState.version = sizeof(sliState) | 0x10000;
        NvAPI_D3D_GetCurrentSLIState(DAT_1461e0958, &sliState);
        if (sliState.numAFRGroups > 1) {
          int target = FUN_1428cda60(GetOutputTexture(i, 0));
          unsigned platformTarget = FUN_141d33110(&DAT_14384fd30, target);
          DAT_1461e1390[platformTarget].view->GetResource(&pSAOTexture);
          NvAPI_D3D_GetObjectHandleForResource(DAT_1461e0958, pSAOTexture,
                                               &nvHandle);
          NvAPI_D3D_BeginResourceRendering(DAT_1461e0958, nvHandle, 1);
        }
      }
      effect->Dispatch(pass, DAT_146723be0, i, &effectDesc);
      if (nvHandle) {
        NvAPI_D3D_EndResourceRendering(DAT_1461e0958, nvHandle, 0);
        pSAOTexture->Release();
      }
    }
    RestoreRenderStates(pass);
  }
  ReleaseRenderTargets();
  ReturnTextures();
  previousDynamicWidthRatio = DAT_143850cb8;
  previousDynamicHeightRatio = DAT_143850cbc;
}
}   // namespace f4m_14286c600
