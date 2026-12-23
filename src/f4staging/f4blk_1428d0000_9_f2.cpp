// src/f4staging/f4blk_1428d0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1428d9e40
namespace f4m_1428d9e40 {
extern "C" float powf(float, float);

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &v) {
    Set(v.x, v.y, v.z, v.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 m_pEntry[3];
};
class NiVisibleArray;
class NiCamera;
class BSFadeNode;

extern unsigned DAT_1467333d0;
extern float DAT_1467333d8;
extern float DAT_1438cbc88;
class ShadowSceneNode;
extern ShadowSceneNode *DAT_146721b70;

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer,
                          unsigned int *apuiInitFence) throw();
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment,
                           bool abAlignmentRequired) throw();
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  ~MemoryContext() throw() { DAT_146a8c9c0 = previous; }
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
  virtual void DeleteThis() throw();
  volatile long refCount;
  void DecRefCount() throw() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *rhs) throw() {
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
};
class NiCamera;
class BSFadeNode;
class NiUpdateData {
public:
  float time;
  NiCamera *camera;
  unsigned long long flags;
  unsigned updateFlags;
  NiUpdateData(float t, NiCamera *c, unsigned long long f)
      : time(t), camera(c), flags(f), updateFlags(0) {}
};
struct NiPoint3A;
struct NiTransform {
  NiPoint3A operator*(const NiPoint3 &p) const;
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
class NiCamera {
public:
  char pad0[0x30];
  NiTransform kLocal;
  NiTransform kWorld;
  char pad1[0x160 - 0xb0];
  NiFrustum m_kViewFrustum;
  char pad2[0x184 - 0x17c];
  struct Rect {
    float left, right, top, bottom;
    Rect(float l, float r, float t, float b)
        : left(l), right(r), top(t), bottom(b) {}
  } kPort;
  float fLODAdjust;
};
class NiNode {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual BSFadeNode *AsFadeNode();
  char pad[0x108 - 8];
  unsigned long long flags;
  bool IsFadeNode() const { return (flags >> 14) & 1; }
};
class NiLight {
public:
  char pad0[0x28];
  NiNode *parent;
  char pad1[0x70 - 0x30];
  NiTransform kWorld;
  NiPoint3 kBoundCenter;
  float fBoundRadius;
  char pad3[0x108 - 0xc0];
  unsigned flags;
  char pad4[0x138 - 0x10c];
  float fRadius;
};
struct NiBound {
  NiPoint3 center;
  union {
    float fRadius;
    int iRadius;
  };
};
struct FadeUpdateData {
  NiPoint3 kPos;
  float fLODAdjust;
};
class BSFadeNode {
public:
  char pad[0x118];
  float fMaxAlpha;
  char pad1[0x1a0 - 0x11c];
  float fCurrentFade;
};
extern void FUN_1427d12f0(BSFadeNode *self) throw();
extern bool FUN_1427d1370(BSFadeNode *self, float afMaxAlpha,
                          const FadeUpdateData &arData);
extern void FUN_141ba3be0(NiCamera *, NiUpdateData &) throw();
extern void FUN_141bac520(NiCamera *, const NiFrustum &) throw();
enum BATCHRENDERER_CREATION_MODE { BCM_DEFAULT = 0x63 };
class BSShaderAccumulator : public NiRefObject {
public:
  BSShaderAccumulator(BATCHRENDERER_CREATION_MODE) throw();
  char renderState[0x558 - 0x10];
  ShadowSceneNode *pActiveShadowSceneNode;
  unsigned eRenderMode;
  char tail[0x590 - 0x564];
};
struct NiRect {
  unsigned left, right, top, bottom;
};
struct ShadowMapData {
  float kProjection[4][4];
  NiCamera *spCamera;
  NiPointer<BSShaderAccumulator> spAccumulator;
  int iShadowMap, iShadowMapIndex;
  char kClipPlanes[0x70];
  float fUnitsPerTexel;
  int iUnitsPerTexel;
  NiRect kShadowMapRect;
  void *pCullingProcess;
  bool bVisible, bClearRenderTarget, bResolveRenderTarget;
};

struct BSGeometry {
  char geometryData[0x120];
  NiBound kModelBound;
};
class ShadowSceneNode {
public:
  char sceneState[0x300];
  NiPoint3 kEyePosition;
};
class BSShadowLight {
public:
  virtual void v0();
  virtual bool UpdateCamerasI(const NiCamera *apViewCamera) throw();
  char pad00[8];
  float fLODDimmer;
  char pad01[4];
  unsigned usFrustumCull;
  char pad0[0xb8 - 0x1c];
  NiLight *spLight;
  char pad1[0x148 - 0xc0];
  BSGeometry *spGeometry;
  char shadowState[0x172 - 0x150];
  bool bDynamicLight;
  char pad2[0x177 - 0x173];
  bool bLODFade;
  char pad3[0x190 - 0x178];
  unsigned uiShadowMapCount;
  ShadowMapData *lShadowMapData;
  char lightState[0x200 - 0x1a0];
  ShadowMapData &Map(unsigned i) { return lShadowMapData[i]; }
};

class BSShadowFrustumLight : public BSShadowLight {
protected:
  virtual bool UpdateCamerasI(const NiCamera *) throw();
  float fNearClip, fFarClip;
  BSFadeNode *pFocusObject;
};
extern bool FUN_14285da50(BSShadowLight *, const NiCamera *,
                          NiCamera *) throw();
struct __declspec(align(16)) NiPoint3A {
  float x, y, z;
  NiPoint3A() {}
  NiPoint3A(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3A operator*(float scale) const {
    NiPoint3A r;
    _mm_store_ps(&r.x, _mm_mul_ps(_mm_load_ps(&x), _mm_set1_ps(scale)));
    return r;
  }
  NiPoint3A operator+(const NiPoint3A &p) const {
    NiPoint3A r;
    _mm_store_ps(&r.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&p.x)));
    return r;
  }
};
static inline NiPoint3A Rotate(const NiMatrix3 &rot, const NiPoint3 &p) {
  NiPoint3A r;
  r.x = p.x * rot.m_pEntry[0].x + p.y * rot.m_pEntry[1].x +
        p.z * rot.m_pEntry[2].x;
  r.y = p.x * rot.m_pEntry[0].y + p.y * rot.m_pEntry[1].y +
        p.z * rot.m_pEntry[2].y;
  r.z = p.x * rot.m_pEntry[0].z + p.y * rot.m_pEntry[1].z +
        p.z * rot.m_pEntry[2].z;
  return r;
}
inline NiPoint3A NiTransform::operator*(const NiPoint3 &p) const {
  return Rotate(rotate, p) * scale + NiPoint3A(translate);
}
// src: PC_PDB_2019 0x1428d9e40
bool BSShadowFrustumLight::UpdateCamerasI(
    const NiCamera *apViewCamera) throw() {
  usFrustumCull = 0xff;
  if (!(spLight->flags & 1)) {
    NiCamera *camera = Map(0).spCamera;
    if (bDynamicLight) {
      camera->kLocal.translate = spLight->kWorld.translate;
      camera->kLocal.rotate = spLight->kWorld.rotate;
      NiFrustum kfrustum = camera->m_kViewFrustum;
      kfrustum.m_fFar = fFarClip > 0 ? fFarClip : spLight->fRadius;
      kfrustum.m_fNear = fNearClip;
      FUN_141bac520(camera, kfrustum);
    }
    if (!Map(0).spAccumulator.ptr) {
      MemoryContext context(0x1b);
      Map(0).spAccumulator = new BSShaderAccumulator(BCM_DEFAULT);
      Map(0).spAccumulator->eRenderMode = 15;
    }
    Map(0).spAccumulator->pActiveShadowSceneNode = DAT_146721b70;
    unsigned uiMax = DAT_1467333d0;
    NiBound lightbound;
    lightbound = spGeometry->kModelBound;
    NiTransform &transform = spLight->kWorld;
    NiPoint3A center = transform * lightbound.center;
    NiPoint3 eye = DAT_146721b70->kEyePosition;
    float dx = center.x - eye.x - apViewCamera->kWorld.translate.x;
    float dy = center.y - eye.y - apViewCamera->kWorld.translate.y;
    float dz = center.z - eye.z - apViewCamera->kWorld.translate.z;
    float dist = (sqrtf(dx * dx + dy * dy + dz * dz) - lightbound.fRadius) /
                 DAT_1438cbc88;
    if (dist < 0)
      dist = 0;
    unsigned uiSize = (unsigned)((float)uiMax / powf(2.0f, dist));
    if (uiMax < uiSize)
      uiSize = uiMax;
    if (uiSize < 128)
      uiSize = 128;
    Map(0).kShadowMapRect.bottom = 0;
    Map(0).kShadowMapRect.right = uiSize;
    Map(0).kShadowMapRect.top = 0;
    Map(0).kShadowMapRect.top = uiSize;
    float ratio = (float)uiSize / (float)uiMax;
    float scale = ratio > 1.0f ? 1.0f : ratio;
    camera->kPort = NiCamera::Rect(0, scale, scale, 0);
    NiUpdateData kupdata(0, 0, 0);
    FUN_141ba3be0(camera, kupdata);
    usFrustumCull = FUN_14285da50(this, apViewCamera, camera) ? 0 : 0xff;
    float fade = fLODDimmer;
    if (usFrustumCull != 0xff) {
      float x = center.x - apViewCamera->kWorld.translate.x;
      float y = center.y - apViewCamera->kWorld.translate.y;
      float z = center.z - apViewCamera->kWorld.translate.z;
      if (!bLODFade ||
          (x * x + y * y + z * z - lightbound.fRadius * lightbound.fRadius) *
                  apViewCamera->fLODAdjust >=
              DAT_1467333d8) {
        fade = 0;
        usFrustumCull = 0xff;
      } else {
        NiNode *parent = spLight->parent;
        if (parent && parent->IsFadeNode()) {
          BSFadeNode *node = parent->AsFadeNode();
          if (node) {
            if (usFrustumCull != 0xff)
              FUN_1427d12f0(node);
            FadeUpdateData udData;
            udData.kPos.x = apViewCamera->kWorld.translate.x;
            udData.kPos.y = apViewCamera->kWorld.translate.y;
            udData.kPos.z = apViewCamera->kWorld.translate.z;
            udData.fLODAdjust = apViewCamera->fLODAdjust;
            FUN_1427d1370(node, node->fMaxAlpha, udData);
            fade = node->fCurrentFade;
          }
        }
      }
    }
    fLODDimmer = fade;
  }
  return usFrustumCull != 0xff;
}
}   // namespace f4m_1428d9e40
