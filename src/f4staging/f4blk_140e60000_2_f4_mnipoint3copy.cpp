// src/f4staging/f4blk_140e60000_2_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140e62b60
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140e62b60 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class Actor;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  unsigned short formInfo;
  unsigned char formType;
  char formState[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  const NiPoint3 &GetLookingAtLocation(NiPoint3 &result) const {
    struct ReferenceVtable {
      void *beforeGetLookingAtLocation[123];
      NiPoint3 *(*getLookingAtLocation)(const TESObjectREFR *, NiPoint3 *);
    };
    const ReferenceVtable *methods =
        *reinterpret_cast<const ReferenceVtable *const *>(this);
    return *methods->getLookingAtLocation(this, &result);
  }
  char referenceState[160];
  NiPoint3 location;
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { value = 0; }
  explicit BSPointerHandle(unsigned v) { value = v; }

  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long refCount;
  unsigned Release() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!remaining)
      DeleteThis();
    return remaining;
  }
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x130 - 0xe0];
  unsigned stateFlags;
  bool TestFlag(unsigned bit) const { return ((stateFlags >> bit) & 1) != 0; }
  bool IsThirdPerson() {
    typedef bool (*Query)(Actor *);
    return (*reinterpret_cast<Query **>(this))[142](this);
  }
  NiAVObject *Get3D() {
    typedef NiAVObject *(*Query)(Actor *);
    return (*reinterpret_cast<Query **>(this))[140](this);
  }
  NiAVObject *GetPlayer3D() {
    typedef NiAVObject *(*Query)(Actor *);
    return (*reinterpret_cast<Query **>(this))[178](this);
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *p = 0) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  void Set(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old)
        old->Release();
    }
  }
  NiPointer(const NiPointer &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class BSFixedString {
  const char *data;
};
class BGSHeadPart {
public:
  char headPartData[0x170];
  BSFixedString partName;
};
class NiCamera : public NiAVObject {};
class TESNPC;
class BSFaceGenAnimationData;
struct MiddleHighProcessData;
struct HighProcessData {
  char processData[0x234];
  RefHandle HeadTrackingTargets[6];
  bool HeadTrackingTargetFlags[6];
  float fHeadTrackTargetTimer;
  NiPoint3 HeadTrackTargetOffset;
  float fHeadTrackHoldOffsetHoldTimer, fHeadTrackTargetOffsetTimer;
  unsigned uiEyeTrackHandle;
  RefHandle hLastTarget;
  char movementData[0x589 - 0x274];
  bool bForceRotate;
};
class AIProcess {
public:
  void *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  void ClearAllHeadTrackTargets(Actor *apForActor);
};
extern float DAT_14371b2d0;
extern RefHandle DAT_1438cce04;
extern Actor *DAT_1459d6fd0, *DAT_145aa4388;
struct CameraTarget {
  char camera[0x14];
  RefHandle target;
};
extern CameraTarget *DAT_1458ceb30;
extern unsigned DAT_142d1076c;
extern NiPoint3 DAT_145c08da0;
extern class BSFaceGenAnimationData *FUN_140e703c0(AIProcess *self,
                                                   class Actor &arActor);
extern class NiCamera *FUN_140d3c6b0();
extern class TESNPC *FUN_140da4320(Actor const *self);
extern class BGSHeadPart *FUN_1405b5730(TESNPC *self, int aeType);
extern class NiAVObject *FUN_141c93980(class NiAVObject *apScene,
                                       class BSFixedString const &aName,
                                       bool bTestScenegraph, bool abDefer);
extern void FUN_140e62960(struct HighProcessData &arData,
                          class Actor const *apActor,
                          class NiAVObject *apTarget,
                          class BSFaceGenAnimationData *apFaceAnimData);
extern void FUN_1409bfff0(unsigned int auiHandle, void *aspTarget);
extern void FUN_140e61600(float afTime, class Actor *apActor,
                          struct MiddleHighProcessData *apData,
                          class NiPoint3 const &arTargetLocation);

inline void UpdateEyeTrackingTarget(HighProcessData &data, Actor *actor,
                                    NiAVObject *node,
                                    BSFaceGenAnimationData *face) {
  if (data.uiEyeTrackHandle == DAT_142d1076c)
    FUN_140e62960(data, actor, node, face);
  else {
    NiPointer<NiAVObject> target(node);
    FUN_1409bfff0(data.uiEyeTrackHandle, &target);
  }
}

inline void FindActorEyeObject(Actor *actor, NiPointer<NiAVObject> &eye) {
  NiAVObject *object = 0;
  if (actor) {
    BGSHeadPart *part = FUN_1405b5730(FUN_140da4320(actor), 2);
    if (part) {
      NiAVObject *root = actor == DAT_145aa4388 ? DAT_145aa4388->GetPlayer3D()
                                                : actor->Get3D();
      object = FUN_141c93980(root, part->partName, true, true);
    }
  }
  eye.Set(object);
}

namespace {
// src: PC_PDB_2019 0x140e62b60
void OnNewHeadTrackTarget(HighProcessData &data,
                                 MiddleHighProcessData &middle,
                                 Actor *apForActor,
                                 BSFaceGenAnimationData *face) {
  RefHandle target = DAT_1438cce04;
  for (int i = 5; i >= 0 && target.value == DAT_1438cce04.value; --i) {
    if (data.HeadTrackingTargetFlags[i])
      target = data.HeadTrackingTargets[i];
  }
  if (apForActor == DAT_1459d6fd0 && !DAT_145aa4388->IsThirdPerson() &&
      target.value != DAT_1458ceb30->target.value)
    target = DAT_1438cce04;
  if (data.hLastTarget.value == target.value)
    return;
  data.bForceRotate = false;
  data.hLastTarget = target;
  NiPointer<TESObjectREFR> reference;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(target,
                                                                  reference);
  NiPointer<NiAVObject> eye;
  if (reference.ptr) {
    NiPoint3 position;
    data.HeadTrackTargetOffset = reference.ptr->GetLookingAtLocation(position);
    Actor *actor =
        reference.ptr->formType == 65 ? static_cast<Actor *>(reference.ptr) : 0;
    if (actor == DAT_145aa4388 && !DAT_145aa4388->IsThirdPerson())
      eye.Set(FUN_140d3c6b0());
    else
      FindActorEyeObject(actor, eye);
  }
  data.fHeadTrackTargetOffsetTimer = 0;
  data.fHeadTrackHoldOffsetHoldTimer = DAT_14371b2d0;
  if (apForActor->TestFlag(31))
    UpdateEyeTrackingTarget(data, apForActor, eye.ptr, face);
  else
    UpdateEyeTrackingTarget(data, apForActor, 0, face);
  FUN_140e61600(0.4f, apForActor, &middle, DAT_145c08da0);
}
}
}   // namespace f4m_140e62b60
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
