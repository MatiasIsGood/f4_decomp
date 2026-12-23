#include "Actor.h"
#include "BSFixedString.h"
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  ~NiPointer() {
    T *held = m_pObject;
    if (held)
      held->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

struct HandleEntry {
  unsigned int iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) {
    if (aHandle.iBits) {
      unsigned int uiIndex = aHandle.iBits & 0x1fffff;
      unsigned int uiAge = aHandle.iBits & 0x3e00000;
      HandleEntry &rEntry = DAT_1438cd030[uiIndex];
      spSmartPointerOut = static_cast<T *>(rEntry.pObject);
      if (!(rEntry.iHandleEntryBits & 0x4000000) ||
          (rEntry.iHandleEntryBits & 0x3e00000) != uiAge ||
          (spSmartPointerOut->BSHandleRefObject::GetRefCount() >> 11) !=
              uiIndex) {
        spSmartPointerOut = 0;
      }
    } else
      spSmartPointerOut = 0;
    return spSmartPointerOut.m_pObject != 0;
  }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class NiAVObject : public NiRefObject {};
class NiCamera : public NiAVObject {};
struct HighProcessData {
  char processState[0x26c];
  unsigned uiEyeTrackHandle;
};
class AIProcess {
public:
  void *pMiddleLow;
  void *pMiddleHigh;
  HighProcessData *pHigh;
};
class BGSHeadPart {
public:
  char headPartData[0x170];
  BSFixedString partName;
};
class PlayerCameraData {
public:
  char cameraState[0x140];
  NiCamera *camera;
};
extern PlayerCameraData *DAT_145aa4358;
extern Actor *DAT_145aa4388;
extern const unsigned DAT_142d1076c;
struct ReferenceMethods {
  void *beforeGet3D[139];
  NiAVObject *(*get3D)(const Actor *, bool);
  static NiAVObject *Get3D(Actor *actor, bool firstPerson) {
    return (*reinterpret_cast<const ReferenceMethods *const *>(actor))
        ->get3D(actor, firstPerson);
  }
};
class BSFaceGenAnimationData;
class NiPoint2;
class TESNPC;
extern void FUN_1409c01e0(unsigned &, NiPoint2 *) throw();
extern BSFaceGenAnimationData *FUN_140e703c0(AIProcess *, Actor &) throw();
extern void FUN_140e62960(HighProcessData &, const Actor *, NiAVObject *,
                          BSFaceGenAnimationData *) throw();
extern TESNPC *FUN_140da4320(const Actor *) throw();
extern BGSHeadPart *FUN_1405b5730(TESNPC *, int) throw();
extern NiAVObject *FUN_141c93980(NiAVObject *, const BSFixedString &, bool,
                                 bool) throw();
extern void FUN_1409bfbf0(const NiPointer<NiAVObject> &,
                          const NiPointer<NiAVObject> &) throw();
extern void FUN_140e627d0(const Actor *, NiPointer<NiAVObject> &) throw();
extern void FUN_1409bfff0(unsigned, const NiPointer<NiAVObject> &) throw();
inline void ResetEyes(AIProcess *process, Actor *actor) {
  if (process->pHigh) {
    if (process->pHigh->uiEyeTrackHandle != DAT_142d1076c)
      FUN_1409c01e0(process->pHigh->uiEyeTrackHandle, 0);
    FUN_140e62960(*process->pHigh, actor, 0, FUN_140e703c0(process, *actor));
  }
}
namespace FirstThirdPersonSwitch {
struct Event {
  unsigned perspective;
};
} // namespace FirstThirdPersonSwitch
enum BSEventNotifyControl { kContinue };
namespace {
class HandlePlayerPerspectiveSwitchForEyeTracking {
public:
  virtual BSEventNotifyControl
  ProcessEvent(const FirstThirdPersonSwitch::Event &,
               BSTEventSource<FirstThirdPersonSwitch::Event> *) throw();
};
// src: PC_PDB_2019 0x140e6d030
BSEventNotifyControl HandlePlayerPerspectiveSwitchForEyeTracking::ProcessEvent(
    const FirstThirdPersonSwitch::Event &arEvent,
    BSTEventSource<FirstThirdPersonSwitch::Event> *) throw() {
  if (DAT_145aa4388) {
    AIProcess *process = DAT_145aa4388->pCurrentProcess;
    ResetEyes(process, DAT_145aa4388);
    NiPointer<NiAVObject> spCamera(DAT_145aa4358->camera);
    NiPointer<NiAVObject> sp3rdPersonEye;
    BGSHeadPart *eyes = FUN_1405b5730(FUN_140da4320(DAT_145aa4388), 2);
    if (eyes)
      sp3rdPersonEye =
          FUN_141c93980(ReferenceMethods::Get3D(DAT_145aa4388, false),
                        eyes->partName, true, true);
    if (!arEvent.perspective) {
      FUN_1409bfbf0(spCamera, sp3rdPersonEye);
      ObjectRefHandle handle = DAT_145aa4388->hDialogueItemTarget;
      NiPointer<TESObjectREFR> spdialogueTarget;
      BSPointerHandleManagerInterface<
          TESObjectREFR, HandleManager>::GetSmartPointer(handle,
                                                         spdialogueTarget);
      if (spdialogueTarget) {
        Actor *dialogueActor =
            spdialogueTarget->cFormType == 0x41
                ? static_cast<Actor *>(spdialogueTarget.m_pObject)
                : 0;
        NiPointer<NiAVObject> speyeTarget;
        FUN_140e627d0(dialogueActor, speyeTarget);
        if (speyeTarget)
          FUN_1409bfff0(process->pHigh ? process->pHigh->uiEyeTrackHandle
                                       : DAT_142d1076c,
                        speyeTarget);
      }
    } else
      FUN_1409bfbf0(sp3rdPersonEye, spCamera);
  }
  return kContinue;
}
} // namespace
