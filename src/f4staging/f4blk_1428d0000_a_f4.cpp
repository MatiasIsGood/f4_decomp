// src/f4staging/f4blk_1428d0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1428da760
namespace f4m_1428da760 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern unsigned int FUN_141d31770(void *self);
namespace BSGraphics { class RenderTargetManager; }
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern unsigned DAT_1467333d0;
extern float DAT_142c48d60;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class NiMemObject {
public:
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
  }
};

class NiRefObject : public NiMemObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *rhs) {
    if (ptr != rhs) {
      T *old = ptr;
      if (rhs)
        _InterlockedIncrement(&rhs->refCount);
      ptr = rhs;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};

class NiFrustum {
public:
  float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
  bool m_bOrtho;
  NiFrustum(bool abOrtho = false);
};

class NiCamera : public NiRefObject {
public:
  NiCamera();
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 16, true);
  }
  void SetViewFrustum(const NiFrustum &kFrustum);
  char pad[0x184 - 0x10];
  struct Rect { float left, right, top, bottom; Rect(float l, float r, float t, float b) : left(l), right(r), top(t), bottom(b) {} } kPort;
  char tail[0x1a0 - 0x194];
};

enum BATCHRENDERER_CREATION_MODE { BCM_DEFAULT = 0x63 };
class BSShaderAccumulator : public NiRefObject {
public:
  BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeMode);
  char pad[0x560 - 0x10];
  unsigned field560;
  char pad2[0x580 - 0x564];
  unsigned field580;
  char tail[0x590 - 0x584];
};

class NiVisibleArray;
class BSPortalGraphEntry : public NiMemObject {
public:
  BSPortalGraphEntry();
  char pad[0x148];
};

class BSParabolicCullingProcess : public NiMemObject {
public:
  BSParabolicCullingProcess(NiVisibleArray *apVisibleSet = 0);
  char pad0[0x18];
  NiCamera *pCamera;
  char pad1[0x11e - 0x20];
  bool bFlag;
  char pad2[0x150 - 0x11f];
  BSPortalGraphEntry *pPortalGraphEntry;
  char tail[0x1e0 - 0x158];
};

struct NiRect {
  unsigned left, right, top, bottom;
};

struct ShadowMapData {
  float kProjection[4][4];
  NiPointer<NiCamera> spCamera;
  NiPointer<BSShaderAccumulator> spAccumulator;
  int iShadowMap, iShadowMapIndex;
  char kClipPlanes[0x70];
  float fUnitsPerTexel;
  int iUnitsPerTexel;
  NiRect kShadowMapRect;
  BSParabolicCullingProcess *pCullingProcess;
  bool bVisible, bClearRenderTarget, bResolveRenderTarget;
};

class BSShadowLight {
public:
  BSShadowLight();
  virtual void SetShadowMapCount(unsigned auiMapCount);
  char pad[0x140 - 8];
  BSParabolicCullingProcess *pCullingProcess;
  char pad1[0x190 - 0x148];
  unsigned uiShadowMapCount;
  ShadowMapData *pShadowMapData;
  ShadowMapData &Map(unsigned i) { return pShadowMapData[i]; }
};

class BSShadowParabolicLight : public BSShadowLight {
public:
  BSShadowParabolicLight(bool abOmni);
};

// src: PC_PDB_2019 0x1428da760
BSShadowParabolicLight::BSShadowParabolicLight(bool abOmni) {
  MemoryContext context(0x1b);
  SetShadowMapCount(abOmni ? 2 : 1);
  Map(0).spCamera = new NiCamera;
  Map(0).spAccumulator = new BSShaderAccumulator(BCM_DEFAULT);
  Map(0).spAccumulator->field560 = 0x11;
  unsigned size = DAT_1467333d0;
  Map(0).kShadowMapRect.left = 0;
  Map(0).kShadowMapRect.right = size;
  Map(0).kShadowMapRect.bottom = 0;
  Map(0).kShadowMapRect.top = size;
  if (abOmni) {
    Map(0).bResolveRenderTarget = false;
    Map(1).kShadowMapRect.left = 0;
    Map(1).kShadowMapRect.right = size;
    Map(1).kShadowMapRect.bottom = 0;
    Map(1).kShadowMapRect.top = size;
    Map(0).iShadowMap = FUN_141d31770(&DAT_14384fd30);
    Map(0).iShadowMapIndex = 0;
    Map(1).iShadowMap = FUN_141d31770(&DAT_14384fd30);
    Map(1).iShadowMapIndex = 1;
    Map(1).spCamera = new NiCamera;
    Map(1).spAccumulator = new BSShaderAccumulator(BCM_DEFAULT);
    Map(1).spAccumulator->field560 = 0x11;
    Map(1).spAccumulator->field580 = 1;
    Map(1).bClearRenderTarget = false;
  } else {
    Map(0).iShadowMap = FUN_141d31770(&DAT_14384fd30);
    Map(0).iShadowMapIndex = 0;
  }
  for (unsigned i = 0; i < uiShadowMapCount; ++i) {
    float scale = 1.0f / (float)size;
    const NiRect &r = Map(i).kShadowMapRect;
    NiCamera::Rect port(0.0f, 0.0f, 0.0f, 0.0f);
    port.right = r.right * scale;
    port.bottom = r.bottom * scale;
    port.top = r.top * scale;
    Map(i).spCamera->kPort = port;
  }
  NiFrustum kfrustum(false);
  kfrustum.m_bOrtho = true;
  kfrustum.m_fLeft = -1.0f;
  kfrustum.m_fRight = 1.0f;
  kfrustum.m_fBottom = -1.0f;
  kfrustum.m_fTop = 1.0f;
  kfrustum.m_fNear = 0.0f;
  kfrustum.m_fFar = 1.0f;
  Map(0).spCamera->SetViewFrustum(kfrustum);
  BSPortalGraphEntry *pPortal = new BSPortalGraphEntry;
  BSParabolicCullingProcess *pProcess = new BSParabolicCullingProcess(0);
  Map(0).pCullingProcess = pProcess;
  Map(0).pCullingProcess->bFlag = true;
  Map(0).pCullingProcess->pCamera = Map(0).spCamera.ptr;
  Map(0).pCullingProcess->pPortalGraphEntry = pPortal;
  Map(0).pCullingProcess->bFlag = true;
  pCullingProcess = Map(0).pCullingProcess;
  if (abOmni) {
    Map(1).spCamera->SetViewFrustum(kfrustum);
    Map(1).pCullingProcess = Map(0).pCullingProcess;
  }
}
}   // namespace f4m_1428da760
