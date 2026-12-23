// src/f4staging/f4blk_142870000_8_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include "NiTransform.h"
#include <math.h>

// @f4 0x1428785d0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1428785d0 {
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
inline XMVECTOR XMMatrixRow(XMVECTOR w, const XMMATRIX &m) {
  XMVECTOR x = _mm_shuffle_ps(w, w, 0x00);
  XMVECTOR y = _mm_shuffle_ps(w, w, 0x55);
  XMVECTOR z = _mm_shuffle_ps(w, w, 0xaa);
  w = _mm_shuffle_ps(w, w, 0xff);
  x = _mm_mul_ps(x, m.r[0]);
  y = _mm_mul_ps(y, m.r[1]);
  z = _mm_mul_ps(z, m.r[2]);
  w = _mm_mul_ps(w, m.r[3]);
  x = _mm_add_ps(x, z);
  y = _mm_add_ps(y, w);
  return _mm_add_ps(x, y);
}
inline XMMATRIX XMMatrixMultiply(const XMMATRIX &m1, const XMMATRIX &m2) {
  XMMATRIX result;
  result.r[0] = XMMatrixRow(m1.r[0], m2);
  result.r[1] = XMMatrixRow(m1.r[1], m2);
  result.r[2] = XMMatrixRow(m1.r[2], m2);
  result.r[3] = XMMatrixRow(m1.r[3], m2);
  return result;
}
extern const XMVECTOR DAT_142c5aeb0, DAT_142c5aec0, DAT_142c5aed0;
inline XMMATRIX XMMatrixTranslation(float x, float y, float z) {
  XMMATRIX m;
  m.r[0] = DAT_142c5aeb0;
  m.r[1] = DAT_142c5aec0;
  m.r[2] = DAT_142c5aed0;
  m.r[3] = _mm_set_ps(1.0f, z, y, x);
  return m;
}
struct XMFLOAT4X4 {
  float m[4][4];
};
inline void XMStoreFloat4x4(XMFLOAT4X4 *d, const XMMATRIX &m) {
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
  NiColor operator*(float s) const {
    NiColor c = *this;
    c.r *= s;
    c.g *= s;
    c.b *= s;
    return c;
  }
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
namespace NVGodrays {
struct MediumSettings {
  NiColor vScatterAir, vScatterFwd, vScatterBack;
  float fScatterFwdPhase, fScatterBackPhase;
};
} // namespace NVGodrays

struct GFSDK_GodraysLib_Ctx;
struct ID3D11DeviceContext;
struct ID3D11RenderTargetView;
struct ID3D11ShaderResourceView;
enum GFSDK_GodraysLib_Status { GFSDK_GODRAYS_STATUS_OK = 0 };
enum GFSDK_GodraysLib_Technique { GFSDK_GODRAYS_TECHNIQUE_PHASE = 0 };
enum GFSDK_GodraysLib_BufferSize { GFSDK_GODRAYS_BUFFER_SIZE_FULL = 0 };
struct GFSDK_GodraysLib_ViewerDesc {
  XMFLOAT4X4 mProj;
  XMFLOAT4X4 mViewProj;
  NiPoint3 vEyePosition;
  unsigned uViewportWidth;
  unsigned uViewportHeight;
};
struct GFSDK_GodraysLib_MediumDesc {
  NiColor vAir;
  NiColor vFwd;
  NiColor vBack;
  float fPhaseFwd;
  float fPhaseBack;
  NiColor vExtra;
};
__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_BeginAccumulation(
    GFSDK_GodraysLib_Ctx *, ID3D11DeviceContext *, const GFSDK_GodraysLib_ViewerDesc *,
    ID3D11RenderTargetView *, ID3D11ShaderResourceView *, const GFSDK_GodraysLib_MediumDesc *, float,
    GFSDK_GodraysLib_Technique, GFSDK_GodraysLib_BufferSize, bool, unsigned);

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
struct RenderTargetProperties {
  unsigned uiWidth, uiHeight;
  char textureSettings[24];
};
struct RenderTargetManager {
  RenderTargetProperties pRenderTargetDataA[100];
};
struct State {
  unsigned iCurrentFrame;
  float fOffsetX, fOffsetY;
};
} // namespace BSGraphics
using namespace BSGraphics;

struct Quality {
  GFSDK_GodraysLib_BufferSize bufferSize;
  unsigned sampleCount;
  unsigned pad[2];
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

extern Quality DAT_143099000[4];
extern const Quality *DAT_146732950;
extern GFSDK_GodraysLib_Ctx *DAT_146732978;
extern float DAT_146732964;
extern NiColor DAT_146732980;

extern int DAT_1438c9f08;
extern unsigned DAT_1438c9ee0;

extern float DAT_143850cb8, DAT_143850cbc;

static inline RendererShadowState &CurrentState() {
  return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}
namespace NVGodrays {
// src: PC_PDB_2019 0x1428785d0
void BeginAccumulation(NiCamera *apViewerCam, unsigned aiViewerSceneIdx, unsigned aiViewerDepthIdx,
                       MediumSettings *apMedium) {
  ID3D11DeviceContext *context = DAT_146a8cb18;
  int quality = DAT_1438c9f08 > 3 ? 3 : (DAT_1438c9f08 < 0 ? 0 : DAT_1438c9f08);
  DAT_146732950 = &DAT_143099000[quality];

  GFSDK_GodraysLib_MediumDesc mediumDesc;
  GFSDK_GodraysLib_ViewerDesc viewerDesc;
  viewerDesc.uViewportWidth =
      (unsigned)((float)DAT_14384fd30.pRenderTargetDataA[(int)aiViewerDepthIdx].uiWidth * DAT_143850cb8);
  viewerDesc.uViewportHeight =
      (unsigned)((float)DAT_14384fd30.pRenderTargetDataA[(int)aiViewerDepthIdx].uiHeight * DAT_143850cbc);

  XMMATRIX viewer_view, viewer_proj, viewer_viewproj;
  FUN_141d216f0(&DAT_146541ef0, viewer_view, viewer_proj, viewer_viewproj,
                CameraAxis(apViewerCam->m_kWorld.m_Rotate.m_pEntry[0]),
                CameraAxis(apViewerCam->m_kWorld.m_Rotate.m_pEntry[1]),
                CameraAxis(apViewerCam->m_kWorld.m_Rotate.m_pEntry[2]), apViewerCam->m_kViewFrustum);

  XMMATRIX proj = XMMatrixMultiply(viewer_proj,
                                   XMMatrixTranslation(DAT_146541ef0.fOffsetX, DAT_146541ef0.fOffsetY, 0.0f));
  NiPoint3 viewer_origin(apViewerCam->m_kWorld.m_Translate.x, apViewerCam->m_kWorld.m_Translate.y,
                         apViewerCam->m_kWorld.m_Translate.z);
  XMMATRIX view = XMMatrixMultiply(XMMatrixTranslation(-viewer_origin.x, -viewer_origin.y, -viewer_origin.z),
                                   viewer_view);
  XMMATRIX viewproj = XMMatrixMultiply(view, proj);
  XMStoreFloat4x4(&viewerDesc.mViewProj, viewproj);
  XMStoreFloat4x4(&viewerDesc.mProj, proj);
  viewerDesc.vEyePosition = viewer_origin;
  NiFrustum frustum = apViewerCam->m_kViewFrustum;
  float tiles = floorf(2.6f / ((frustum.m_fRight - frustum.m_fLeft) + (frustum.m_fTop - frustum.m_fBottom)));
  unsigned n = (unsigned)tiles;
  n = n < 1 ? 1 : n;
  n = n < 8 ? n : 8;
  DAT_1438c9ee0 = n;

  const float scale = 0.0001f;
  NiColor air_scatter_value = apMedium->vScatterAir * scale;
  mediumDesc.vAir = air_scatter_value;
  mediumDesc.vFwd = apMedium->vScatterFwd * scale;
  NiColor back_scatter_value = apMedium->vScatterBack * scale;
  mediumDesc.vBack = back_scatter_value;
  mediumDesc.fPhaseFwd = apMedium->fScatterFwdPhase;
  mediumDesc.fPhaseBack = apMedium->fScatterBackPhase;
  NiColor vExtra = DAT_146732980 * scale;
  mediumDesc.vExtra.r = vExtra.r;
  mediumDesc.vExtra.g = vExtra.g;
  mediumDesc.vExtra.b = vExtra.b;

  unsigned sceneTarget = FUN_141d33110(&DAT_14384fd30, aiViewerSceneIdx);
  unsigned depthTarget = FUN_141d33130(&DAT_14384fd30, aiViewerDepthIdx);
  const Quality *q = DAT_146732950;
  GFSDK_GodraysLib_BeginAccumulation(
      DAT_146732978, context, &viewerDesc, DAT_1461e0900.Data.pRenderTargetsA[sceneTarget].pRTView,
      DAT_1461e0900.Data.pDepthStencilTargetsA[depthTarget].pSRViewDepth, &mediumDesc, DAT_146732964,
      GFSDK_GODRAYS_TECHNIQUE_PHASE, q->bufferSize, true, q->sampleCount);
  FUN_141d10400(&DAT_1461e0900, 0, 0, 0, 0);
  FUN_141d1ffd0(&CurrentState());
}
} // namespace NVGodrays
}   // namespace f4m_1428785d0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
