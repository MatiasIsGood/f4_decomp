// src/f4staging/f4blk_140bb0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <math.h>

// @f4 0x140bb6df0
namespace f4m_140bb6df0 {
class UIMessage;
class ImageSpaceModifierInstance;
namespace ScopeMenuUtil {
class FadeCallback;
}
namespace Scaleform {
namespace GFx {
class Value {
  char valueState[32];
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;
class SWFToCodeFunctionHandler {
  unsigned refCount;

public:
  virtual ~SWFToCodeFunctionHandler();
};
class BSInputEventUser {
  bool enabled;

public:
  virtual ~BSInputEventUser();
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
  Value menuObj;

public:
  void SetMenuCanBeVisible(bool);

protected:
  void *uiMovie;
  BSFixedString CustomRendererName;
  BSFixedString MenuName;
  unsigned uiMenuFlags;
  unsigned inputState, platform;
  unsigned char ucDepthPriority;
  int eInputContext;
};
class BSGFxShaderFXTarget {
public:
  virtual ~BSGFxShaderFXTarget();
};
struct ShaderTargets : public BSTArrayHeapAllocator, public BSTArrayBase {
  void Append(BSGFxShaderFXTarget *target) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    unsigned index = AddUninitialized(allocator, capacity, sizeof(target));
    BSGFxShaderFXTarget **slot =
        static_cast<BSGFxShaderFXTarget **>(data) + index;
    if (slot)
      *slot = target;
  }
};
class GameMenuBase : public IMenu {
protected:
  GameMenuBase();
  ShaderTargets ShaderFXObjectsA;
  BSGFxShaderFXTarget *pFilterHolder;
  char effects[80];
};

class BSInputEnableLayer {
public:
  unsigned layerID;
};
template <class T> struct MenuPointer {
  T *ptr;
  MenuPointer() : ptr(0) {}
  T *operator->() const { return ptr; }
};
class ScopeMenu : public GameMenuBase {
public:
  ScopeMenu(const UIMessage &) throw();
  virtual ~ScopeMenu();
  MenuPointer<ScopeMenuUtil::FadeCallback> spFadeCallback;
  MenuPointer<BSInputEnableLayer> spInputLayer;
  MenuPointer<ImageSpaceModifierInstance> spImageSpaceMod;
  bool bWasIn3rdPerson;
};
class NiUpdateData {
public:
  float time;
  void *camera, *updateObjects;
  unsigned flags;
  NiUpdateData() : time(0), camera(0), updateObjects(0), flags(0) {}
};
class NiNode;
class NiRTTI;
class NiAVObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  void Update(NiUpdateData &);
  char netAndTransform[0x50];
  NiPoint3 translation;
};
class NiNode : public NiAVObject {};
class BSScaleformManager;
class BSInputEnableManager {
public:
  bool FUN_141b20a70(BSInputEnableLayer *&, const char *);
  void FUN_141b21ea0(unsigned, unsigned, bool, int);
  void FUN_141b21fc0(unsigned, unsigned, bool, int);
};
namespace Interface3D {
enum BackgroundMode { kDefaultBackground };
enum ScreenMode { kScopeScreen = 2 };
class Renderer {
public:
  char renderState[0x53];
  bool bEnabledOnMainScreen;
  void MainScreen_SetScreenAttached3D(NiAVObject *);
  void MainScreen_SetBackgroundMode(BackgroundMode);
  void Offscreen_SetDisplayMode(ScreenMode, const char *, const char *);
  void Enable(bool);
};
} // namespace Interface3D
struct ModelEntry {
  char resourceState[32];
  NiAVObject *object;
};
struct ModelQueue {
  unsigned lock;
  ModelEntry *head, **tail;
};
extern void FUN_14000e6f0(void *, void *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    FUN_14000e6f0(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *DAT_1458cd0a0;
struct ModelArgs {
  int lod;
  unsigned loadLevel;
  unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1,
      performProcess : 1, createFadeNode : 1, loadTextures : 1;
  ModelArgs()
      : lod(0), loadLevel(0), prepareAfterLoad(1), faceGenModel(0),
        useErrorMarker(1), performProcess(1), createFadeNode(1),
        loadTextures(1) {}
};
extern BSScaleformManager *DAT_1458de410;
extern BSInputEnableManager *DAT_1458d0780;
extern unsigned DAT_146541f6c, DAT_146541f68;
extern SettingT<INISettingCollection> sFlatModelNif16x10, sFlatModelNif,
    sFlatModelMaterial, fUIFlatModel_TranslateX, fUIFlatModel_TranslateY,
    fUIFlatModel_TranslateZ;
namespace InterfaceStrings {
const BSFixedString &QScopeMenu();
}
extern class BSFixedString &FUN_141b41ed0(BSFixedString *self,
                                          class BSFixedString const &aRhs);
extern char const *FUN_141b41fe0(BSFixedString const *self);
extern bool FUN_142110ad0(BSScaleformManager *self, class IMenu &arMenu,
                          void *aspMovie, char const *apMenuName,
                          char const *apMenuObjPath, int aeScaleMode,
                          float afBackgroundAlpha);

extern void FUN_140b06da0(void *arPointer, void *arParam1);
extern void FUN_140b326d0(GameMenuBase *self,
                          class BSGFxShaderFXTarget &arParentObject,
                          char const *apButtonBarPath, int aeColorType);
extern void *FUN_140ae59b0(class BSFixedString const &astrName, int aeDepth,
                           float aFOV, bool aAlwaysRenderWhenEnabled);
class NiTexture {
public:
  static void SetAllowDegrade(bool);
};
extern int FUN_141c8df60(char const *apNameText, void *arResult, void *arArgs);

extern bool FUN_141b6e100(void *apEntry);

// src: PC_PDB_2019 0x140bb6df0
ScopeMenu::ScopeMenu(const UIMessage &) throw() : bWasIn3rdPerson(false) {
  FUN_141b41ed0(&CustomRendererName, InterfaceStrings::QScopeMenu());
  uiMenuFlags |= 0x208000;
  ucDepthPriority = 3;
  eInputContext = 17;
  const char *name = FUN_141b41fe0(&InterfaceStrings::QScopeMenu());
  FUN_142110ad0(DAT_1458de410, *this, &uiMovie, name, "_root.ScopeMenuInstance",
                3, 0.0f);
  SetMenuCanBeVisible(false);
  FUN_140b06da0(&pFilterHolder, &menuObj);
  ShaderFXObjectsA.Append(pFilterHolder);
  FUN_140b326d0(this, *pFilterHolder, "ButtonHintInstance", 2);
  DAT_1458d0780->FUN_141b20a70(spInputLayer.ptr, "Scope Menu Input Layer");
  DAT_1458d0780->FUN_141b21ea0(spInputLayer->layerID, 0x120, false, 2);
  DAT_1458d0780->FUN_141b21fc0(spInputLayer->layerID, 0x20, false, 2);
  Interface3D::Renderer *renderer = static_cast<Interface3D::Renderer *>(
      FUN_140ae59b0(CustomRendererName, 3, 0.0f, false));
  if (renderer) {
    NiTexture::SetAllowDegrade(false);
    ModelEntry *hModel = 0;
    ModelArgs argstype;
    float aspect = float(DAT_146541f68) / float(DAT_146541f6c);
    if (fabsf(1.6f - aspect) <= 0.0001f)
      FUN_141c8df60(sFlatModelNif16x10.uValue.str, &hModel, &argstype);
    else
      FUN_141c8df60(sFlatModelNif.uValue.str, &hModel, &argstype);
    NiAVObject *model = hModel->object->IsNode();
    if (model)
      model->IncRefCount();
    float x = fUIFlatModel_TranslateX.uValue.f;
    float y = fUIFlatModel_TranslateY.uValue.f;
    float z = fUIFlatModel_TranslateZ.uValue.f;
    model->translation.x = x;
    model->translation.y = y;
    model->translation.z = z;
    NiUpdateData data;
    model->Update(data);
    renderer->MainScreen_SetScreenAttached3D(model);
    renderer->bEnabledOnMainScreen = true;
    renderer->MainScreen_SetBackgroundMode(Interface3D::kDefaultBackground);
    renderer->Offscreen_SetDisplayMode(Interface3D::kScopeScreen, 0,
                                       sFlatModelMaterial.uValue.str);
    renderer->Enable(false);
    NiTexture::SetAllowDegrade(true);
    model->DecRefCount();
    ModelEntry *entry = hModel;
    if (entry) {
      ModelDatabase *db = DAT_1458cd0a0;
      if (FUN_141b6e100(entry))
        db->queue.Push(entry, 511);
    }
  }
}
}   // namespace f4m_140bb6df0
