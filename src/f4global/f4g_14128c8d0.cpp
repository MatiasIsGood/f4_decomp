#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "Setting.h"
#include "TESForm.h"
#include "NiPointer.h"

class Inventory3DManager;
class NiNode;
class NiCamera;

class NiColor {
public:
  NiColor(float aR, float aG, float aB) : r(aR), g(aG), b(aB) {}
  float r, g, b;
};

class NiBound {
public:
  NiPoint3 center;
  float radius;
};

class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

class NiAVObject : public NiRefObject {
public:
  virtual void Unknown02();
  virtual void Unknown03();
  virtual NiNode *IsNode();
  void Update(NiUpdateData &arData);
  char pad10[0x30 - 0x10];
  NiTransform m_kLocal;
};

class TESBoundObject : public TESForm {};
class BGSTransform;
class BGSPreviewTransform {
public:
  void *vptr;
  BGSTransform *pTransform;
};
class BGSTransform : public TESForm {
public:
  void ApplyTo3D(NiAVObject *ap3D);
  struct TransformData {
    NiPoint3 Position;
    NiPoint3 Rotation;
    float fScale;
    float MinZoom;
    float MaxZoom;
  } Data;
  const TransformData *GetData() const { return &Data; }
};

static inline bool IsTemporary(const TESForm *f) { return (f->iFormFlags >> 14) & 1; }

namespace Interface3D {
class Renderer {
public:
  static Renderer *GetByName(const BSFixedString &astrName);
  void Offscreen_Set3D(NiAVObject *ap3D);
  void Offscreen_AddLight(NiPoint3 aTranslation, NiColor aDiffuse, NiColor aSpecular,
                          float afDimmerVal);
  char pad00[0x1b0];
  NiCamera *camera;
};

}
using Interface3D::Renderer;

extern bool RemoveScabbard(NiNode *apNode);
// The motion call passes the preset as a 32-bit integer.
extern bool FUN_141d70e90(NiAVObject *apObject, int aeType, bool abRecurse, bool abForce,
                          bool abAllowActivate);
extern void FUN_140d69ea0(NiAVObject *apRoot, bool aUndo, bool aWait);
namespace nsInventory3DManager {
void CalcWorldBound(NiAVObject *apObject, NiBound &arBound);
}

struct LoadedInventoryModel {
  TESForm *pItemBase;
  TESBoundObject *pModelObj;
  NiPointer<NiAVObject> spModel;
  char pad18[0x90 - 0x18];
  unsigned __int64 hash;
  char pad98[0xa0 - 0x98];
};

// Both array calls take the address of the allocator at the start of the array.
extern void FUN_141295b30(void *self, unsigned int aiIndex, unsigned int aiHowMany);
// Add receives the address of a by-value NiPointer. The caller acquires the reference
// before the only pointer store, and Add releases the transferred reference.
extern unsigned int FUN_1412906b0(void *self, TESForm *itemBase, TESBoundObject *model,
                                  NiAVObject **object, float radius, unsigned __int64 hash,
                                  NiCamera *camera);
// The empty array path passes null to the transform update, so the model is a pointer here.
extern void FUN_14128cf00(Inventory3DManager *self, LoadedInventoryModel *apModel, float radius);

extern NiMatrix3 DAT_143848810;

extern Setting DAT_143807d78, DAT_143807d90, DAT_143807da8, DAT_143807dc0, DAT_143807dd8,
    DAT_143807df0, DAT_143807e08, DAT_143807e20;
extern Setting DAT_143807e38, DAT_143807e50, DAT_143807e68, DAT_143807e80, DAT_143807e98,
    DAT_143807eb0, DAT_143807ec8, DAT_143807ee0;
extern Setting DAT_143807ef8, DAT_143807f10, DAT_143807f28, DAT_143807f40, DAT_143807f58,
    DAT_143807f70, DAT_143807f88, DAT_143807fa0;

class Inventory3DManager {
protected:
  void UnloadModel(LoadedInventoryModel &aLoadedModel);
  void AddLoadedModel(TESForm *apItemBase, TESBoundObject *apModelObj,
                      NiPointer<NiAVObject> spItemModel, unsigned __int64 aHash);

public:
  void CenterOnBoundCenter();
  void RotateModel(const NiPoint2 &arXY);

  char pad00[0x10];
  bool bUseBoundForScale : 1;
  bool bStartedZoomThisFrame : 1;
  bool bUseStoredModelPosition : 1;
  bool bRotating : 1;
  bool bModelPositionInScreenCoords : 1;
  bool bCenterOnBoundCenter : 1;
  NiPoint3 ModelPosition;
  float ModelScale;
  char pad24[0x30 - 0x24];
  typedef BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> ModelArray;
  ModelArray LoadedModelsA;
  NiPoint3 InitialPosition;
  NiPoint3 StoredPostion;
  NiMatrix3 InitialRotation;
  NiMatrix3 StoredRotation;
  BSFixedString str3DRendererName;
  char padc8[0x120 - 0xc8];
  float fStoredXRotation;
  char pad124[0x12c - 0x124];
  float MinZoomModifier;
  float MaxZoomModifier;
  char pad134[0x13c - 0x134];
  bool AddedLightsToScene;
};

// src: PC_PDB_2019 0x14128c8d0
void Inventory3DManager::AddLoadedModel(TESForm *apItemBase, TESBoundObject *apModelObj,
                                        NiPointer<NiAVObject> spItemModel, unsigned __int64 aHash) {
  if (!spItemModel)
    return;
  if (apItemBase->cFormType == 0x2b)
    RemoveScabbard(spItemModel->IsNode());

  NiUpdateData updateData;
  spItemModel->Update(updateData);
  BGSPreviewTransform *pPreview = apModelObj->GetPreviewTransform();
  BGSTransform *pTransform = pPreview ? pPreview->pTransform : 0;
  LoadedInventoryModel *pLast = 0;
  // Both zoom limits check the transform and its data address independently.
  MinZoomModifier = (pTransform && pTransform->GetData()) ? pTransform->Data.MinZoom : -1.0f;
  MaxZoomModifier = (pTransform && pTransform->GetData()) ? pTransform->Data.MaxZoom : 1.0f;
  if (pTransform && !bUseStoredModelPosition) {
    pTransform->ApplyTo3D(spItemModel);
    float s = ModelScale;
    spItemModel->m_kLocal.m_fScale = s < 0.0f ? -s : s;
    spItemModel->Update(updateData);
    const NiTransform &local = spItemModel->m_kLocal;
    InitialPosition = local.m_Translate;
    InitialRotation = local.m_Rotate;
  } else {
    spItemModel->Update(updateData);
    spItemModel->m_kLocal.m_Rotate = DAT_143848810;
  }
  FUN_141d70e90(spItemModel, 2, true, false, true);
  if (LoadedModelsA.size == 7) {
    UnloadModel(*static_cast<LoadedInventoryModel *>(LoadedModelsA.data));
    FUN_141295b30(&LoadedModelsA, 0, 1);
  }

  ModelArray &models = LoadedModelsA;
  const unsigned notFound = ~0u;
  unsigned index = notFound;
  for (unsigned i = 0; i < models.size && index == notFound; ++i) {
    LoadedInventoryModel &model = static_cast<LoadedInventoryModel *>(models.data)[i];
    bool bMatch;
    // Special previews use the item hash to distinguish instances of the same model.
    if (apModelObj->cFormType != 0x2b && apModelObj->cFormType != 0x1d &&
        (apModelObj->cFormType != 0x24 || !IsTemporary(apModelObj)) &&
        apModelObj->cFormType != 0x2c)
      bMatch = model.pModelObj == apModelObj;
    else
      bMatch = model.hash == aHash;
    if (bMatch)
      index = i;
  }

  NiBound bound;
  bound.center = NiPoint3::ZERO;
  bound.radius = 0.0f;
  nsInventory3DManager::CalcWorldBound(spItemModel, bound);
  Renderer *pRenderer = Renderer::GetByName(str3DRendererName);
  NiCamera *pCamera = pRenderer->camera;
  float fRadius;

  if (index == notFound) {
    NiAVObject *pModel = spItemModel;
    if (pModel)
      pModel->IncRefCount();
    NiAVObject *retained = pModel;
    fRadius = bound.radius;
    FUN_1412906b0(&models, apItemBase, apModelObj, &retained, fRadius, aHash, pCamera);
  } else {
    fRadius = bound.radius;
  }

  CenterOnBoundCenter();
  if (fStoredXRotation != 0.0f) {
    NiPoint2 kRot(fStoredXRotation, 0.0f);
    RotateModel(kRot);
  }
  fStoredXRotation = 0.0f;
  if (models.size)
    pLast = &static_cast<LoadedInventoryModel *>(models.data)[models.size - 1];
  FUN_14128cf00(this, pLast, fRadius);
  FUN_140d69ea0(spItemModel, false, false);
  pRenderer->Offscreen_Set3D(spItemModel);

  if (!AddedLightsToScene) {
    // The red component of each specular color carries the light radius.
    {
      const NiPoint3 position =
          NiPoint3(DAT_143807d78.Float(), DAT_143807d90.Float(), DAT_143807da8.Float());
      pRenderer->Offscreen_AddLight(
          position, NiColor(DAT_143807dc0.Float(), DAT_143807dd8.Float(), DAT_143807df0.Float()),
          NiColor(DAT_143807e08.Float(), 0.0f, 0.0f), DAT_143807e20.Float());
    }
    {
      const NiPoint3 position =
          NiPoint3(DAT_143807e38.Float(), DAT_143807e50.Float(), DAT_143807e68.Float());
      pRenderer->Offscreen_AddLight(
          position, NiColor(DAT_143807e80.Float(), DAT_143807e98.Float(), DAT_143807eb0.Float()),
          NiColor(DAT_143807ec8.Float(), 0.0f, 0.0f), DAT_143807ee0.Float());
    }
    {
      const NiPoint3 position =
          NiPoint3(DAT_143807ef8.Float(), DAT_143807f10.Float(), DAT_143807f28.Float());
      pRenderer->Offscreen_AddLight(
          position, NiColor(DAT_143807f40.Float(), DAT_143807f58.Float(), DAT_143807f70.Float()),
          NiColor(DAT_143807f88.Float(), 0.0f, 0.0f), DAT_143807fa0.Float());
    }
    AddedLightsToScene = true;
  }
}
