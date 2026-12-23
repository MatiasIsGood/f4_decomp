// src/f4staging/f4blk_1404a0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x1404a3100
namespace f4m_1404a3100 {
struct RefHandle {
  unsigned handle;
  RefHandle() : handle(0) {}
  RefHandle(const RefHandle &other) : handle(other.handle) {}
  ~RefHandle() { handle = 0; }
  static RefHandle get(TESObjectREFR *ref);
};
extern RefHandle DAT_1438cce04;
extern RefHandle FUN_14000a8a0(TESObjectREFR *);
inline RefHandle RefHandle::get(TESObjectREFR *ref) {
  if (ref && !(ref->m_uiRefCount & 0x3ff))
    return DAT_1438cce04;
  return FUN_14000a8a0(ref);
}
struct FixedString {
  const char *entry;
};
extern void FUN_141b41ed0(FixedString *, const FixedString *);
extern unsigned FUN_141b42170(const FixedString *);
struct NiRTTI {
  const char *name;
  const NiRTTI *parent;
};
extern NiRTTI DAT_145c0a0c8, DAT_145c0a8b0, DAT_145c0a8c8, DAT_145c0a8e0;
struct NiTransformData {
  char objectState[16];
  unsigned short m_usNumRotKeys;
};
class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  volatile long references;
  bool IsKindOf(const NiRTTI *type) const {
    for (const NiRTTI *it = GetRTTI(); it; it = it->parent)
      if (it == type)
        return true;
    return false;
  }
};
class NiTransformInterpolator : public NiObject {
public:
  char animationState[0x28];
  NiTransformData *m_spData;
  void GetRotData(unsigned &numKeys) const {
    if (m_spData)
      numKeys = m_spData->m_usNumRotKeys;
    else
      numKeys = 0;
  }
};
class NiNode : public NiObject {
public:
  char sceneData[0x118];
  NiObject **children;
  unsigned short capacity, count;
  NiObject *GetAt(unsigned i) const { return count > i ? children[i] : 0; }
};
struct LoadedModel {
  char state[0x20];
  NiNode *node;
};
struct ModelArgs {
  unsigned lodFadeMult, loadLevel;
  unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1,
      performProcess : 1, createFadeNode : 1, loadTextures : 1;
  ~ModelArgs() {}
  ModelArgs()
      : lodFadeMult(0), loadLevel(0), prepareAfterLoad(1), faceGenModel(0),
        useErrorMarker(1), performProcess(1), createFadeNode(0),
        loadTextures(1) {}
};
extern int FUN_141c8df60(const char *, LoadedModel **,
                         const ModelArgs &args = ModelArgs());
class TESModel {
public:
  virtual ~TESModel();
  virtual void Load();
  virtual void Save();
  virtual void Copy();
  virtual void Clear();
  virtual void SetName();
  virtual void GetSize();
  virtual const char *GetModel() const;
  FixedString cModel;
  char resources[32];
};
struct CameraNodePtr {
  NiNode *ptr;
  void set(NiNode *next) {
    NiNode *old = ptr;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->references);
      ptr = next;
      if (old && !_InterlockedDecrement(&old->references))
        old->DeleteThis();
    }
  }
};
struct BGSCameraShotContext {
  char locationState[0x60];
  struct SpringState {
    float position[3], velocity[3], springConstant;
  } TargetOffscreenSpring;
  char otherSprings[0x74];
  RefHandle hAttackerRef, hTargetRef;
  CameraNodePtr spCameraNode;
  void *spImagespaceTarget;
  LoadedModel *hCameraHandle;
  FixedString PrevCameraModel;
  unsigned eCamUser;
  float fTargetOffscreenBorder, fCameraPosPitch, fCameraPosYaw;
  signed char cCameraHasRotation;
  bool bResetSprings, bReferenceRelative, bSynchronizedAnimActive;
};
extern BGSCameraShotContext *DAT_1436eb8d0;
struct NiUpdateData {
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  explicit NiUpdateData(float t)
      : time(t), camera(0), flags(1), renderObjects(0), fadeNodeDepth(0) {}
};
extern void FUN_1401cf7c0(NiNode *, float);
extern void ProcessForwardableRequest(void *, void *);
struct Controller;
struct ControllerMethods {
  void (*other[54])();
  NiObject *(*interpolator)(Controller *, unsigned);
};
struct Controller {
  ControllerMethods *methods;
};
extern Controller *FUN_141b97e00(NiNode *, const NiRTTI *);
extern NiObject *FUN_1401c8980(const NiRTTI *, NiObject *);
class BGSCameraShot {
  char form[32];
  TESModel model;
  char imageSpace[16];
  struct CAMERA_SHOT_DATA {
    unsigned modes[3], flags;
    char settings[48];
  } Data;

public:
  bool followsPlayback() const { return ((Data.flags >> 5) & 1) != 0; }
  enum CAM_USER { Default, Player, Synchronized };
  void InitCamera(TESObjectREFR *, TESObjectREFR *, float, CAM_USER, float,
                  float);
};
// src: PC_PDB_2019 0x1404a3100
void BGSCameraShot::InitCamera(TESObjectREFR *apAttackerRef,
                               TESObjectREFR *apTargetRef,
                               float afPlaybackTimer, CAM_USER aeCamUser,
                               float afTargetOffscreenBorder,
                               float afTargetOffscreenSpring) {
  if (aeCamUser == Synchronized) {
    BGSCameraShotContext *context = DAT_1436eb8d0;
    context->bSynchronizedAnimActive = false;
    context->fCameraPosPitch = context->fCameraPosYaw = 0;
  }
  DAT_1436eb8d0->eCamUser = aeCamUser;
  DAT_1436eb8d0->fTargetOffscreenBorder = afTargetOffscreenBorder;
  DAT_1436eb8d0->TargetOffscreenSpring.springConstant = afTargetOffscreenSpring;
  DAT_1436eb8d0->bReferenceRelative = aeCamUser == Synchronized;
  DAT_1436eb8d0->hAttackerRef = RefHandle::get(apAttackerRef);
  DAT_1436eb8d0->hTargetRef = RefHandle::get(apTargetRef);
  DAT_1436eb8d0->bResetSprings =
      DAT_1436eb8d0->PrevCameraModel.entry != model.cModel.entry ||
      followsPlayback();
  FUN_141b41ed0(&DAT_1436eb8d0->PrevCameraModel, &model.cModel);
  if (FUN_141b42170(&model.cModel) &&
      !FUN_141c8df60(model.GetModel(), &DAT_1436eb8d0->hCameraHandle))
    DAT_1436eb8d0->spCameraNode.set(DAT_1436eb8d0->hCameraHandle->node);
  NiNode *node = DAT_1436eb8d0->spCameraNode.ptr;
  NiObject *child = node ? node->GetAt(0) : 0;
  if (!(child ? (child->IsKindOf(&DAT_145c0a0c8) ? child : 0) : 0))
    DAT_1436eb8d0->spCameraNode.set(0);
  if (DAT_1436eb8d0->spCameraNode.ptr) {
    NiUpdateData UpdateData(afPlaybackTimer);
    if (followsPlayback())
      FUN_1401cf7c0(DAT_1436eb8d0->spCameraNode.ptr, -afPlaybackTimer);
    ProcessForwardableRequest(DAT_1436eb8d0->spCameraNode.ptr, &UpdateData);
    if (DAT_1436eb8d0->cCameraHasRotation == -1) {
      Controller *controller =
          FUN_141b97e00(DAT_1436eb8d0->spCameraNode.ptr, &DAT_145c0a8b0);
      if (controller) {
        NiObject *interp = controller->methods->interpolator(controller, 0);
        NiTransformInterpolator *transform =
            interp ? (interp->IsKindOf(&DAT_145c0a8c8)
                          ? static_cast<NiTransformInterpolator *>(interp)
                          : 0)
                   : 0;
        if (transform) {
          unsigned numKeys;
          transform->GetRotData(numKeys);
          if (numKeys)
            DAT_1436eb8d0->cCameraHasRotation = 1;
        } else if (FUN_1401c8980(&DAT_145c0a8e0, interp))
          DAT_1436eb8d0->cCameraHasRotation = 1;
        if (DAT_1436eb8d0->cCameraHasRotation == -1)
          DAT_1436eb8d0->cCameraHasRotation = 0;
      }
    }
  }
}
}   // namespace f4m_1404a3100

// @f4 0x1404a3530
namespace f4m_1404a3530 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int radiusBits;
  };
  NiBound() : radiusBits(0) {}
  NiBound &operator=(const NiBound &b) {
    center = b.center;
    radius = b.radius;
    return *this;
  }
};
extern const NiPoint3 DAT_145c08da0, DAT_1438487e0;
class BSFixedString {
public:
  BSFixedString(const char *);
  ~BSFixedString();
  const char *entry;
  const char *FUN_141b41fe0() const;
};
struct CameraTransform {
  char transformState[0xd0];
  NiPoint3 direction;
};
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long references;
  BSFixedString name;
  char sceneState[0xa0 - 0x18];
  NiPoint3 position;
  float scale;
  NiBound worldBound;
  CameraTransform *FUN_140408580();
  void FUN_141b97820(const BSFixedString &);
  NiAVObject *FUN_141b98920(unsigned);
  long release() {
    long left = _InterlockedDecrement(&references);
    if (!left)
      DeleteThis();
    return left;
  }
};
struct NiAVObjectRef {
  NiAVObject *node;
  void operator=(NiAVObject *incoming) {
    if (node != incoming) {
      NiAVObject *previous = node;
      if (incoming)
        _InterlockedIncrement(&incoming->references);
      node = incoming;
      if (previous)
        previous->release();
    }
  }
};
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, int *);
void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
int FormatTextBuffer(char *, size_t, const char *, ...);
struct ShotState {
  NiPoint3 position, velocity;
  float time;
  NiPoint3 startDirection, offset;
  char targetState[0xc0 - 0x34];
  NiPoint3 direction;
  NiAVObjectRef follow;
  NiAVObject *location;
  char viewSettings[0x129 - 0xe0];
  bool reset;
};
extern ShotState *DAT_1436eb8d0;
struct BGSCameraShot {
  char formAndModel[0x60];
  struct CameraShotData {
    unsigned modes[3];
    unsigned flags;
  } Data;
  bool KeepLocation() const { return ((Data.flags >> 6) & 1) != 0; }
  void SetCameraLocation(NiAVObject *apLocation);
};
// src: PC_PDB_2019 0x1404a3530
void BGSCameraShot::SetCameraLocation(NiAVObject *apLocation) {
  bool keep = KeepLocation() ||
              (DAT_1436eb8d0->location == apLocation && !DAT_1436eb8d0->reset);
  if (apLocation && (!DAT_1436eb8d0->location || !keep)) {
    DAT_1436eb8d0->position.x = apLocation->position.x;
    DAT_1436eb8d0->position.y = apLocation->position.y;
    DAT_1436eb8d0->position.z = apLocation->position.z;
    DAT_1436eb8d0->startDirection = DAT_1438487e0;
    DAT_1436eb8d0->offset = DAT_145c08da0;
    CameraTransform *transform = apLocation->FUN_140408580();
    DAT_1436eb8d0->direction = transform ? transform->direction : DAT_1438487e0;
  } else {
    DAT_1436eb8d0->direction = DAT_1438487e0;
  }
  DAT_1436eb8d0->velocity = DAT_145c08da0;
  DAT_1436eb8d0->location = apLocation;
  if (Data.flags & 1)
    DAT_1436eb8d0->follow = apLocation;
  else if (apLocation) {
    NiBound nodeBound;
    char nodeName[260];
    FormatTextBuffer(nodeName, sizeof(nodeName), "Don't follow location, '%s'",
                     apLocation->name.FUN_141b41fe0()
                         ? apLocation->name.FUN_141b41fe0()
                         : "NO NAME");
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    NiAVObject *node = static_cast<NiAVObject *>(
        FUN_141b0efd0(&DAT_1438cc980, 0x140, 16, true));
    DAT_1436eb8d0->follow = node ? node->FUN_141b98920(0) : 0;
    NiAVObject *namedNode = DAT_1436eb8d0->follow.node;
    namedNode->FUN_141b97820(BSFixedString(nodeName));
    NiAVObject *follow = DAT_1436eb8d0->follow.node;
    nodeBound.center = apLocation->position;
    follow->worldBound = nodeBound;
    follow->position = apLocation->position;
  }
}
}   // namespace f4m_1404a3530

// @f4 0x1404a3e50
namespace f4m_1404a3e50 {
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
  NiPoint4 &operator=(const NiPoint4 &p) {
    float fw = p.w, fz = p.z, fy = p.y, fx = p.x;
    x = fx;
    y = fy;
    z = fz;
    w = fw;
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 entry[3];
};
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int radiusBits;
  };
  NiBound() : radiusBits(0) {}
  NiBound &operator=(const NiBound &b) {
    center = b.center;
    radius = b.radius;
    return *this;
  }
};

class BSFixedString {
public:
  BSFixedString(const char *);
  ~BSFixedString();
  const char *pEntry;
};

class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  char pad0c[0x70 - 0x0c];
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  NiBound worldBound;
  void FUN_141b97820(BSFixedString &&amName);
};
class NiNode : public NiAVObject {
public:
  NiNode *FUN_141b98920(unsigned auiChildCount);
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *p) : m_pObject(p) {
    if (m_pObject)
      _InterlockedIncrement(&m_pObject->m_uiRefCount);
  }
  ~NiPointer() {
    if (m_pObject && !_InterlockedDecrement(&m_pObject->m_uiRefCount))
      m_pObject->DeleteThis();
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, unsigned *);
void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);

class TESObjectREFR {
public:
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
  virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
  virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
  virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
  virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
  virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
  virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
  virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
  virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
  virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
  virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
  virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
  virtual void v38(); virtual void v39();
  virtual const char *GetFormEditorID() const;
  char pad08[0xd0 - 0x08];
  NiPoint3 location;
  NiMatrix3 &GetOrientation(NiMatrix3 &arRot) const;
};

class BGSCameraShot {
public:
  char pad00[0xa8];
  void SetCameraTarget(NiAVObject *apTarget);
  void SetCameraTargetRef(TESObjectREFR *apRef);
};

// src: PC_PDB_2019 0x1404a3e50
void BGSCameraShot::SetCameraTargetRef(TESObjectREFR *apRef) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  NiNode *pNode =
      static_cast<NiNode *>(FUN_141b0efd0(&DAT_1438cc980, 0x140, 16, true));
  NiPointer<NiNode> spNode(pNode ? pNode->FUN_141b98920(0) : 0);
  NiBound nodeBound;
  NiPoint3 pos;
  pos = apRef->location;
  spNode->FUN_141b97820(BSFixedString(apRef->GetFormEditorID()));
  spNode->translate = pos;
  NiMatrix3 refRot;
  apRef->GetOrientation(refRot);
  spNode->rotate = refRot;
  nodeBound.center = pos;
  spNode->worldBound = nodeBound;
  SetCameraTarget(spNode);
}
}   // namespace f4m_1404a3e50
