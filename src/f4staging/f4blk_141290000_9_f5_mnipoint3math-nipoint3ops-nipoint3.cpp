// src/f4staging/f4blk_141290000_9_f5_mnipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <math.h>

// @f4 0x1412993a0
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1412993a0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class BSFixedString;
class BGSMaterialSwap;
class NiAVObject;
class NiMatrix3;

namespace BSTextureDB {
class QueuedHandles;
}
namespace Interface3D {
class Renderer;
}

class NiPoint4 {
public:
  float x, y, z, w;
  void SetPoint(float afX, float afY, float afZ, float afW) {
    x = afX;
    y = afY;
    z = afZ;
    w = afW;
  }
  NiPoint4 &operator=(const NiPoint4 &arRhs) {
    SetPoint(arRhs.x, arRhs.y, arRhs.z, arRhs.w);
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
  NiMatrix3() {}
  void FromEulerAnglesXYZ(float afX, float afY, float afZ);
};
struct NiTransform {
  NiMatrix3 Rotate;
  NiPoint3 Translate;
  float fScale;
};
struct NiBound {
  NiPoint3 Center;
  float fRadius;
};

class NiAVObject : public NiRefObject {
public:
  virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
  virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d();
  virtual void v0e(); virtual void v0f(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
  virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v1a(); virtual void v1b(); virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
  virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
  virtual void v2c(); virtual void v2d();
  virtual NiAVObject *GetObjectByName(const BSFixedString &arName);
  unsigned char pad10[0x20];
  NiTransform Local;
  NiTransform World;
  NiBound WorldBound;
};
class NiNode : public NiAVObject {};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &arRhs) {
    T *pObject = arRhs.m_pObject;
    if (pObject)
      pObject->IncRefCount();
    m_pObject = pObject;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &arRhs) {
    T *pNew = arRhs.m_pObject;
    T *pOld = m_pObject;
    if (pOld != pNew) {
      if (pNew)
        pNew->IncRefCount();
      m_pObject = pNew;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

struct ModelEntry {
  unsigned char pad00[0xc];
  unsigned int uiFlags;
  unsigned char pad10[0x10];
  NiPointer<NiNode> data;
};
struct ModelHandle {
  ModelEntry *pEntry;
  enum STATE { STATE_LOADED = 0x30000000, STATE_PROCESSED = 0x40000000 };
  STATE QState() const { return static_cast<STATE>(pEntry->uiFlags & 0x70000000); }
  bool IsLoaded() const {
    if (!pEntry)
      return false;
    STATE eState = QState();
    return eState == STATE_LOADED || eState == STATE_PROCESSED;
  }
};

struct BGSModelMaterialSwap {
  unsigned char pad00[0x30];
  BGSMaterialSwap *pSwap;
  float fColorRemappingIndex;
  static void Apply(NiAVObject *apObject, const BGSMaterialSwap *apSwap, float afColorIndex, float afDefault,
                    BSTextureDB::QueuedHandles *apHandles);
};
class ProcessObjectsCheck {
public:
  unsigned char pad00[8];
  bool bStarted;
  unsigned char pad09[7];
  bool CheckFinished();
};
class Main {
public:
  static bool UpgradeTexturesAndCheck(ProcessObjectsCheck &arCheck);
};
class BackgroundScreenModel {
public:
  void SetAttachedArtObject(NiAVObject *apObject);
  Interface3D::Renderer *GetRenderer();
};
class bhkNPCollisionObject {
public:
  static void ResetSim(NiAVObject *apObject, bool abRecurse);
};

class LoadingMenu {
public:
  unsigned char pad000[0xf0];
  ProcessObjectsCheck Upgrader;
  unsigned char pad100[0x18];
  ModelHandle hForegroundModel;
  NiAVObject *pZoomTarget;
  unsigned char pad128[0x8c];
  float MaxZoom;
  float HorizontalBound;
  float VerticalBound;
  float VerticalBoundOffset;
  unsigned char pad1c4[0xc];
  NiMatrix3 InitialRotation;
  float CalcedPanMaximaX;
  float CalcedPanMaximaY;
  float CalcedPanMinimaX;
  float CalcedPanMinimaY;
  unsigned char pad210[0x38];
  const BGSModelMaterialSwap *pModelMaterialSwap;
  NiPoint3 ModelInitialRotation;
  NiPoint3 ModelTranslationOffset;
  float ModelScale;
  unsigned char pad26c[0x11];
  bool ModelRequested;

protected:
  void InitModel();
};

inline float NiMax(float afA, float afB) { return afA > afB ? afA : afB; }
inline float NiMin(float afA, float afB) { return afA < afB ? afA : afB; }
struct GeometryBounds {
  float &HorizontalBoundX;
  float &HorizontalBoundY;
  float &minZ;
  float &maxZ;
};
struct ScreenEdgeTest {
  NiPoint3 &testPt;
  LoadingMenu *pThis;
  Interface3D::Renderer *&plmr;
  ScreenEdgeTest(NiPoint3 &arPt, LoadingMenu *apThis, Interface3D::Renderer *&arpRenderer)
      : testPt(arPt), pThis(apThis), plmr(arpRenderer) {}
};

extern void FUN_14129b520(NiAVObject *apObject, GeometryBounds &arFunc);
extern float FUN_14129ad90(float afMin, float afMax, float afTolerance, const ScreenEdgeTest &arTest);
extern float FUN_14129b060(float afMin, float afMax, float afTolerance, const ScreenEdgeTest &arTest);
extern float FUN_14129aef0(float afMin, float afMax, float afTolerance, const ScreenEdgeTest &arTest);
extern float FUN_14129ac20(float afMin, float afMax, float afTolerance, const ScreenEdgeTest &arTest);
extern void FUN_140d69940(ProcessObjectsCheck *self, void *apObject);
extern void FUN_141298030(LoadingMenu *self);

extern NiPointer<NiNode> DAT_145adbe38;
extern BackgroundScreenModel *DAT_145a5f890;
extern BSFixedString DAT_145adbe40;

// src: PC_PDB_2019 0x1412993a0
void LoadingMenu::InitModel() {
  DAT_145adbe38 = hForegroundModel.IsLoaded() ? hForegroundModel.pEntry->data : NiPointer<NiNode>();
  if (ModelRequested && DAT_145adbe38) {
    if (!Upgrader.bStarted) {
      if (pModelMaterialSwap)
        BGSModelMaterialSwap::Apply(DAT_145adbe38, pModelMaterialSwap->pSwap, pModelMaterialSwap->fColorRemappingIndex,
                                    FLT_MAX, 0);
      FUN_140d69940(&Upgrader, DAT_145adbe38);
      Main::UpgradeTexturesAndCheck(Upgrader);
    }
    if (Upgrader.CheckFinished()) {
      NiMatrix3 mrot;
      mrot.FromEulerAnglesXYZ(ModelInitialRotation.x, ModelInitialRotation.y, ModelInitialRotation.z);
      InitialRotation = mrot;
      DAT_145adbe38->Local.Rotate = mrot;
      DAT_145adbe38->Local.fScale = fabsf(ModelScale);
      VerticalBound = 0.0f;
      VerticalBoundOffset = 0.0f;
      float HorizontalBoundX = 0.0f;
      float HorizontalBoundY = 0.0f;
      float minZ = FLT_MAX;
      float maxZ = -FLT_MAX;
      GeometryBounds bounds = {HorizontalBoundX, HorizontalBoundY, minZ, maxZ};
      FUN_14129b520(DAT_145adbe38, bounds);
      HorizontalBound = HorizontalBoundX < HorizontalBoundY ? HorizontalBoundX : HorizontalBoundY;
      hForegroundModel.pEntry->data->Local.Translate = ModelTranslationOffset;
      DAT_145a5f890->SetAttachedArtObject(DAT_145adbe38);
      bhkNPCollisionObject::ResetSim(DAT_145adbe38, true);
      HorizontalBound = sqrtf(HorizontalBound);
      VerticalBound = (maxZ - minZ) * 0.5f;
      VerticalBoundOffset = (maxZ + minZ) * 0.5f;
      pZoomTarget = hForegroundModel.pEntry->data->GetObjectByName(DAT_145adbe40);
      NiPoint3 direction(0.0f, 1.0f, 0.0f);
      if (pZoomTarget) {
        direction = pZoomTarget->World.Translate;
        direction.Unitize();
      }
      NiPoint3 testPt = DAT_145adbe38->Local.Translate - direction * (DAT_145adbe38->WorldBound.fRadius * MaxZoom);
      Interface3D::Renderer *plmr = DAT_145a5f890->GetRenderer();
      CalcedPanMaximaX = testPt.x + FUN_14129ad90(0.0f, 2048.0f, 1.0f, ScreenEdgeTest(testPt, this, plmr));
      CalcedPanMinimaX = testPt.x + FUN_14129b060(-2048.0f, 0.0f, 1.0f, ScreenEdgeTest(testPt, this, plmr));
      CalcedPanMaximaY = testPt.z + FUN_14129aef0(0.0f, 2048.0f, 1.0f, ScreenEdgeTest(testPt, this, plmr));
      CalcedPanMinimaY = testPt.z + FUN_14129ac20(-2048.0f, 0.0f, 1.0f, ScreenEdgeTest(testPt, this, plmr));
      CalcedPanMaximaX = NiMax(CalcedPanMaximaX, DAT_145adbe38->Local.Translate.x);
      CalcedPanMinimaX = NiMin(CalcedPanMinimaX, DAT_145adbe38->Local.Translate.x);
      FUN_141298030(this);
      ModelRequested = false;
    }
  }
}
}   // namespace f4m_1412993a0
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
