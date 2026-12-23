// src/f4staging/f4blk_1427d0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427d0ba0
namespace f4m_1427d0ba0 {
class NiCullingProcess;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  void Set(float a, float b, float c) {
    x = a;
    y = b;
    z = c;
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    Set(p.x, p.y, p.z);
    return *this;
  }
};
class NiPlane {
public:
  NiPoint3 normal;
  float constant;
};
class NiBound {
public:
  int WhichSide(const NiPlane &plane) const;
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
};
extern bool FUN_142809e30();
struct NiFrustumPlanes {
  NiPlane m_akCullingPlanes[6];
  unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
  __forceinline bool Cull(const NiBound &bound) const {
    unsigned plane = 0;
    unsigned mask = 1;
    const unsigned active = m_uiActivePlanes;
    for (; plane < 6; ++plane, mask = (mask << 1) | (mask >> 31))
      if ((mask & active) && bound.WhichSide(m_akCullingPlanes[plane]) == 2)
        break;
    return plane != 6;
  }
};
class NiCamera;
struct NiRTTI {
  const char *name;
  const NiRTTI *base;
};
extern NiRTTI DAT_146723040;
struct Accumulator;
struct AccumulatorMethods {
  void *referenceMethods[2];
  const NiRTTI *(*GetRTTI)(Accumulator *);
  void *accumulationMethods[41];
  void (*FinishFade)(Accumulator *);
};
struct Accumulator {
  AccumulatorMethods *methods;
};
class NiCullingProcess {
public:
  char visibleSet[0x18];
  const NiCamera *m_pkCamera;
  char m_kFrustum[0x1c];
  NiFrustumPlanes m_kPlanes;
  NiFrustumPlanes kCustomCullPlanes;
  bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag;
  char roomAndPortalData[0x190 - 0x11e];
  Accumulator *spAccumulator;
  char accumulationState[0x225 - 0x198];
  bool fadeActive;
};
class NiAVObject;
struct SceneMethods {
  void *objectMethods[57];
  void (*OnVisible)(NiAVObject *, NiCullingProcess &);
};
struct __declspec(align(16)) NiMatrix3 {
  float rows[3][4];
};
struct NiTransform {
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiAVObject {
public:
  virtual ~NiAVObject();
  SceneMethods *Methods() const {
    return *reinterpret_cast<SceneMethods *const *>(this);
  }
  char sceneState[0x30 - 8];
  NiTransform m_kLocal, m_kWorld;
  NiBound m_kWorldBound;
  char previousWorldAndCollision[0x108 - 0xc0];
  struct Flags {
    unsigned __int64 bits;
    void Set(unsigned bit) { bits |= (1ull << bit); }
    void Clear(unsigned bit) { bits &= ~(1ull << bit); }
    bool Has(unsigned bit) const { return ((bits >> bit) & 1) != 0; }
  } m_uFlags;
  void *uiUserData;
  float fFadeAmount;
  unsigned char eMultType;
  char meshLodLevels[3];
};
class NiCamera : public NiAVObject {
public:
  char projection[0x194 - 0x120];
  float m_fLODAdjust;
  const NiPoint3 &GetWorldLocation() const { return m_kWorld.m_Translate; }
  float GetLODAdjust() const { return m_fLODAdjust; }
};
class NiNode : public NiAVObject {
public:
  char childState[0x20];
  virtual void OnVisible(NiCullingProcess &);
};

extern bool DAT_1438c4e45, DAT_1438c4e44;
extern float DAT_146721974, DAT_146721b9c, DAT_1438c4e48, DAT_1438c4e68;
extern int DAT_1438c4e6c;
class BSFadeNode : public NiNode {
public:
  struct FlattenedGeometryData {
    NiBound bound;
    NiAVObject *geometry;
    struct GeometryFlags {
      unsigned bits;
      bool Has(unsigned bit) const { return ((bits >> bit) & 1) != 0; }
    } flags;
  };
  struct FadeUpdateData {
    FadeUpdateData(const NiPoint3 &pos, float lod)
        : Pos(pos), fFadeAdjust(lod) {}
    NiPoint3 Pos;
    float fFadeAdjust;
  };
  char kLightData[40];
  struct GeometryArray : BSTArrayHeapAllocator, BSTArrayBase {
    FlattenedGeometryData *Get(unsigned i) {
      return static_cast<FlattenedGeometryData *>(data) + i;
    }
  } kGeomArray;
  char MergedGeomBounds[24];
  float fNearDistSqr, fFarDistSqr, fCurrentFade, fCurrentDecalFade,
      fBoundRadius, fTimeSinceUpdate;
  int iFrameCounter;
  float fPreviousMaxA;

protected:
  float ComputeFadeAmount(const FadeUpdateData &, float &);

public:
  void DetermineMeshLODLevel(float);
  bool UpdateFadeAmount(float, const FadeUpdateData &);
  virtual void OnVisible(NiCullingProcess &arCuller);
};
// src: PC_PDB_2019 0x1427d0ba0
void BSFadeNode::OnVisible(NiCullingProcess &arCuller) {
  if (!DAT_1438c4e45 ||
      (m_uFlags.Has(15) && fFadeAmount == 1.0f && fCurrentFade == 1.0f)) {
    NiNode::OnVisible(arCuller);
    return;
  }
  float maxAlpha = fFadeAmount;
  bool updated = false;
  if (!arCuller.m_bCameraRelatedUpdates) {
    if (m_uFlags.Has(37) && maxAlpha > 0 && maxAlpha != 1)
      updated = true;
  } else if (eMultType == 6 && DAT_146721974 == -1.0f) {
    const NiCamera &cam = *arCuller.m_pkCamera;
    float fadjusteddist;
    ComputeFadeAmount(
        FadeUpdateData(cam.GetWorldLocation(), cam.GetLODAdjust()),
        fadjusteddist);
    if (m_uFlags.Has(12))
      DetermineMeshLODLevel(fadjusteddist);
    if (!DAT_1438c4e44) {
      fPreviousMaxA = 1;
      fCurrentDecalFade = 1;
      fCurrentFade = 1;
      m_uFlags.Set(37);
    }
    if (!m_uFlags.Has(37)) {
      float step = DAT_146721b9c / DAT_1438c4e48;
      float fade = fCurrentFade + (step < DAT_1438c4e68 ? step : DAT_1438c4e68);
      if (fade > 1)
        fade = 1;
      fCurrentFade = fade;
      if (fCurrentFade >= 1)
        m_uFlags.Set(37);
    }
    NiNode::OnVisible(arCuller);
    iFrameCounter = DAT_1438c4e6c;
    return;
  } else {
    const NiCamera &cam = *arCuller.m_pkCamera;
    updated = UpdateFadeAmount(
        maxAlpha, FadeUpdateData(cam.GetWorldLocation(), cam.GetLODAdjust()));
    iFrameCounter = DAT_1438c4e6c;
  }
  if (fCurrentFade <= 0 || maxAlpha == 0)
    return;
  if (m_kWorldBound.m_iRadiusAsInt || m_uFlags.Has(11)) {
    const NiFrustumPlanes &planes = arCuller.m_kPlanes;
    unsigned count = kGeomArray.size;
    for (unsigned i = 0; i < count; ++i) {
      FlattenedGeometryData *geom = kGeomArray.Get(i);
      if (!geom || !geom->geometry || geom->flags.Has(0))
        continue;
      if (!geom->flags.Has(1) && !FUN_142809e30() && planes.Cull(geom->bound)) {
        if (arCuller.bUpdateAccumulateFlag)
          geom->geometry->m_uFlags.Clear(42);
      } else {
        geom->geometry->Methods()->OnVisible(geom->geometry, arCuller);
        if (arCuller.bUpdateAccumulateFlag)
          geom->geometry->m_uFlags.Set(42);
      }
    }
  }
  if (updated) {
    Accumulator *acc = arCuller.spAccumulator;
    const NiRTTI *type = acc ? acc->methods->GetRTTI(acc) : 0;
    for (; type; type = type->base) {
      if (type == &DAT_146723040) {
        acc = arCuller.spAccumulator;
        acc->methods->FinishFade(acc);
        return;
      }
    }
    arCuller.fadeActive = false;
  }
}
}   // namespace f4m_1427d0ba0
