// src/f4staging/f4blk_142870000_a_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include "NiTransform.h"
#include <stdlib.h>

// @f4 0x14287a480
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14287a480 {
#define NIPOINT3_SPECIAL_MEMBERS

namespace DirectX {
typedef __m128 XMVECTOR;
struct XMMATRIX {
  XMVECTOR r[4];
  XMMATRIX() {}
  XMMATRIX(const XMMATRIX &M) {
    r[0] = M.r[0];
    r[1] = M.r[1];
    r[2] = M.r[2];
    r[3] = M.r[3];
  }
};
inline XMMATRIX XMMatrixMultiply(const XMMATRIX &m1, const XMMATRIX &m2) {
  XMMATRIX result;
  {
    XMVECTOR w = m1.r[0];
    XMVECTOR x = _mm_shuffle_ps(w, w, 0x00);
    XMVECTOR y = _mm_shuffle_ps(w, w, 0x55);
    XMVECTOR z = _mm_shuffle_ps(w, w, 0xaa);
    w = _mm_shuffle_ps(w, w, 0xff);
    x = _mm_mul_ps(x, m2.r[0]);
    y = _mm_mul_ps(y, m2.r[1]);
    z = _mm_mul_ps(z, m2.r[2]);
    w = _mm_mul_ps(w, m2.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    result.r[0] = _mm_add_ps(x, y);
  }
  {
    XMVECTOR w = m1.r[1];
    XMVECTOR x = _mm_shuffle_ps(w, w, 0x00);
    XMVECTOR y = _mm_shuffle_ps(w, w, 0x55);
    XMVECTOR z = _mm_shuffle_ps(w, w, 0xaa);
    w = _mm_shuffle_ps(w, w, 0xff);
    x = _mm_mul_ps(x, m2.r[0]);
    y = _mm_mul_ps(y, m2.r[1]);
    z = _mm_mul_ps(z, m2.r[2]);
    w = _mm_mul_ps(w, m2.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    result.r[1] = _mm_add_ps(x, y);
  }
  {
    XMVECTOR w = m1.r[2];
    XMVECTOR x = _mm_shuffle_ps(w, w, 0x00);
    XMVECTOR y = _mm_shuffle_ps(w, w, 0x55);
    XMVECTOR z = _mm_shuffle_ps(w, w, 0xaa);
    w = _mm_shuffle_ps(w, w, 0xff);
    x = _mm_mul_ps(x, m2.r[0]);
    y = _mm_mul_ps(y, m2.r[1]);
    z = _mm_mul_ps(z, m2.r[2]);
    w = _mm_mul_ps(w, m2.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    result.r[2] = _mm_add_ps(x, y);
  }
  {
    XMVECTOR w = m1.r[3];
    XMVECTOR x = _mm_shuffle_ps(w, w, 0x00);
    XMVECTOR y = _mm_shuffle_ps(w, w, 0x55);
    XMVECTOR z = _mm_shuffle_ps(w, w, 0xaa);
    w = _mm_shuffle_ps(w, w, 0xff);
    x = _mm_mul_ps(x, m2.r[0]);
    y = _mm_mul_ps(y, m2.r[1]);
    z = _mm_mul_ps(z, m2.r[2]);
    w = _mm_mul_ps(w, m2.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    result.r[3] = _mm_add_ps(x, y);
  }
  return result;
}
extern __declspec(align(16)) const float DAT_142c5aeb0[4], DAT_142c5aec0[4], DAT_142c5aed0[4];
inline XMMATRIX XMMatrixTranslation(float x, float y, float z) {
  XMMATRIX m;
  m.r[0] = _mm_load_ps(DAT_142c5aeb0);
  m.r[1] = _mm_load_ps(DAT_142c5aec0);
  m.r[2] = _mm_load_ps(DAT_142c5aed0);
  m.r[3] = _mm_set_ps(1.0f, z, y, x);
  return m;
}
struct XMFLOAT4X4 {
  float m[4][4];
};
inline void XMStoreFloat4x4(XMFLOAT4X4 *d, XMMATRIX m) {
  _mm_storeu_ps(&d->m[0][0], m.r[0]);
  _mm_storeu_ps(&d->m[1][0], m.r[1]);
  _mm_storeu_ps(&d->m[2][0], m.r[2]);
  _mm_storeu_ps(&d->m[3][0], m.r[3]);
}
} // namespace DirectX
using namespace DirectX;

class NiColor {
public:
  float r, g, b;
};
static inline NiPoint3 CameraAxis(const NiPoint4 &row) { return NiPoint3(row.v.x, row.v.y, row.v.z); }
class NiFrustum {
public:
  float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
  bool m_bOrtho;
};
class NiCamera {
public:
  char sceneObject[0x70];
  NiTransform m_kWorld;
  char boundsAndPreviousTransform[0x120 - 0xb0];
  float m_aafWorldToCam[4][4];
  NiFrustum m_kViewFrustum;
};
struct GFSDK_GodraysLib_Ctx;
struct ID3D11DeviceContext;
struct ID3D11RenderTargetView;
struct ID3D11ShaderResourceView;
enum GFSDK_GodraysLib_Status { GFSDK_GODRAYS_STATUS_OK = 0 };

struct ID3D11BlendState;
enum GFSDK_GodraysLib_UpsampleQuality { LowQuality };
struct GFSDK_GodraysLib_PostProcessDesc {
  NiColor fogLight;
  float blendFactor;
  bool applyFog, applySky;
  float fogLightScale, filterThreshold, filterScale;
  XMFLOAT4X4 viewProjection;
};
__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_ApplyLighting(
    GFSDK_GodraysLib_Ctx *, ID3D11DeviceContext *, ID3D11RenderTargetView *, ID3D11ShaderResourceView *,
    const GFSDK_GodraysLib_PostProcessDesc *, GFSDK_GodraysLib_UpsampleQuality, float, ID3D11BlendState *);

namespace BSGraphics {
struct RendererShadowState {
  char shaderState[0x18];
  unsigned uiPSTextureStateDirty;
  char beforeAddress[0x360 - 0x1c];
  unsigned ePSTextureAddressMode[16], ePSTextureFilterMode[16];
};
struct RendererContext {
  char contextData[0x1b70];
  RendererShadowState state;
};
struct ID3D11Texture2D;
struct ID3D11UnorderedAccessView;
struct ID3D11DepthStencilView;
struct RenderTarget {
  ID3D11Texture2D *pTexture, *pCopyTexture;
  ID3D11RenderTargetView *pRTView;
  ID3D11ShaderResourceView *pSRView, *pCopySRView;
  ID3D11UnorderedAccessView *pUAView;
};
struct DepthStencilTarget {
  ID3D11Texture2D *pTexture;
  ID3D11DepthStencilView *pDSView[4], *pDSViewReadOnlyDepth[4];
  ID3D11DepthStencilView *pDSViewReadOnlyStencil[4], *pDSViewReadOnlyDepthStencil[4];
  ID3D11ShaderResourceView *pSRViewDepth, *pSRViewStencil;
};
struct RendererData {
  char deviceAndWindows[0xa58];
  RenderTarget pRenderTargetsA[101];
  DepthStencilTarget pDepthStencilTargetsA[13];
};
struct Renderer {
  bool bSkipNextPresent;
  void (*ResetRenderTargets)();
  RendererData Data;
};
struct RenderTargetManager;
struct State;
} // namespace BSGraphics
using namespace BSGraphics;

struct Quality {
  unsigned bufferSize, sampleCount, technique;
  GFSDK_GodraysLib_UpsampleQuality upsample;
};
extern void FUN_141d216f0(const State *self, XMMATRIX &aViewMat, XMMATRIX &aProjMat, XMMATRIX &aViewProjMat,
                          const NiPoint3 &kWorldDir, const NiPoint3 &kWorldUp, const NiPoint3 &kWorldRight,
                          const NiFrustum &kFrustum);
extern unsigned FUN_141d33110(RenderTargetManager *self, int aTarget);
extern unsigned FUN_141d33130(RenderTargetManager *self, int aTarget);
extern void FUN_141d10400(Renderer *self, void *apVShader, void *apHShader, void *apDShader, void *apPShader);
extern void FUN_141d1ffd0(RendererShadowState *self);

extern __declspec(thread) ID3D11DeviceContext *DAT_146a8cb18;
extern __declspec(thread) RendererContext *DAT_146a8cb20;
extern RendererContext *DAT_1461ddc68;
extern Renderer DAT_1461e0900;
extern RenderTargetManager DAT_14384fd30;
extern State DAT_146541ef0;

extern const Quality *DAT_146732950;
extern GFSDK_GodraysLib_Ctx *DAT_146732978;
extern bool DAT_14673295a;
extern float DAT_146732970, DAT_1438c9ed4, DAT_1438c9ed8;
__forceinline RendererShadowState &CurrentState() {
  return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}
namespace NVGodrays {
struct PostprocessSettings {
  float fIntensity;
};
// src: PC_PDB_2019 0x14287a480
void ApplyLighting(NiCamera *apViewerCam, PostprocessSettings *apPost, NiColor *apFogLight) {
  ID3D11DeviceContext *context = DAT_146a8cb18;
  GFSDK_GodraysLib_PostProcessDesc postprocessDesc;
  postprocessDesc.blendFactor = apPost->fIntensity;
  if (apFogLight) {
    postprocessDesc.fogLight.r = apFogLight->r;
    postprocessDesc.fogLight.g = apFogLight->g;
    postprocessDesc.fogLight.b = apFogLight->b;
    postprocessDesc.applyFog = DAT_14673295a;
  } else
    postprocessDesc.applyFog = false;
  postprocessDesc.fogLightScale = DAT_146732970;
  postprocessDesc.filterThreshold = DAT_1438c9ed4;
  postprocessDesc.applySky = true;
  postprocessDesc.filterScale = DAT_1438c9ed8;
  XMMATRIX viewer_view, viewer_proj, viewer_viewproj;
  FUN_141d216f0(&DAT_146541ef0, viewer_view, viewer_proj, viewer_viewproj,
                CameraAxis(apViewerCam->m_kWorld.m_Rotate.m_pEntry[0]),
                CameraAxis(apViewerCam->m_kWorld.m_Rotate.m_pEntry[1]),
                CameraAxis(apViewerCam->m_kWorld.m_Rotate.m_pEntry[2]), apViewerCam->m_kViewFrustum);

  NiPoint3 viewer_origin = apViewerCam->m_kWorld.m_Translate;
  XMMATRIX view = XMMatrixMultiply(XMMatrixTranslation(-viewer_origin.x, -viewer_origin.y, -viewer_origin.z),
                                   viewer_view);
  XMStoreFloat4x4(&postprocessDesc.viewProjection, XMMatrixMultiply(view, viewer_proj));
  unsigned sceneTarget = FUN_141d33110(&DAT_14384fd30, 1);
  unsigned depthTarget = FUN_141d33130(&DAT_14384fd30, 1);
  GFSDK_GodraysLib_ApplyLighting(DAT_146732978, context,
                                 DAT_1461e0900.Data.pRenderTargetsA[sceneTarget].pRTView,
                                 DAT_1461e0900.Data.pDepthStencilTargetsA[depthTarget].pSRViewDepth,
                                 &postprocessDesc, DAT_146732950->upsample, 1.0f, 0);
  for (unsigned i = 0, mask = 1; i < 8; ++i, mask = _rotl(mask, 1)) {
    RendererShadowState &state = CurrentState();
    if (state.ePSTextureAddressMode[i] != 0) {
      state.ePSTextureAddressMode[i] = 0;
      state.uiPSTextureStateDirty |= mask;
    }
    if (state.ePSTextureFilterMode[i] != 3) {
      state.ePSTextureFilterMode[i] = 3;
      state.uiPSTextureStateDirty |= mask;
    }
  }
  FUN_141d10400(&DAT_1461e0900, 0, 0, 0, 0);
  FUN_141d1ffd0(&CurrentState());
}
} // namespace NVGodrays
}   // namespace f4m_14287a480
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
