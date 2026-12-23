// src/f4staging/f4blk_140fe0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>

// @f4 0x140fef740
namespace f4m_140fef740 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm() throw();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
};
class DetectionState;
enum DETECTION_PRIORITY { DETECTION_PRIORITY_LOW = 0, DETECTION_PRIORITY_HIGH = 3 };
class Actor : public TESObjectREFR {
public:
  DetectionState *RequestDetectionState(Actor *apTarget,
                                        DETECTION_PRIORITY aePriority) throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource() throw() : direct(0), handle(0) {}
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatTargetPtrProxy {
public:
  ActorSource attacker;
  TESObjectREFR *reference;
  unsigned referenceHandle;
};
class CombatTargetPtr {
public:
  NiPointer<TESObjectREFR> held;
  TESObjectREFR *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &) throw();
};
struct GameTime {
  float value;
  float get() const { return value; }
};
class DetectionState {
public:
  char stateData[0x10];
  NiPoint3 location;
  char moreData[0x24];
  GameTime fTime;
  char moreData2[0xc];
  unsigned flags;
  bool GetFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct TargetInfo {
  char infoData[0x27];
  bool bLOS;
  char infoData2[0x8];
  NiPoint3 lastSeenLocation;
  char moreData[0xc];
  GameTime fLastSeenTime;
};
extern float DAT_145ac7a08;
struct CombatController {
  char controllerData[0x48];
  TargetInfo *pTargetInfo;
  char moreData[0x18];
  ActorHandle hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const throw();
  ActorSource GetAttacker() const throw() {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             pCombatController->hAttacker)
               : ActorSource();
  }
  static bool IsRecent(GameTime t, float afTime) throw() { return !(DAT_145ac7a08 - t.get() > afTime); }
  bool HasTargetLOS(float afTime) const;
};
// src: PC_PDB_2019 0x140fef740
bool CombatAimController::HasTargetLOS(float afTime) const {
  bool good = false;
  if (hTarget && !(pCombatController && pCombatController->hTarget == hTarget)) {
    ActorRef spattacker(GetAttacker());
    CombatTargetPtr sptarget(GetTarget());
    if (spattacker.actor && sptarget.ref) {
      DetectionState *state =
          spattacker.actor->RequestDetectionState(sptarget.pActor, DETECTION_PRIORITY_HIGH);
      good = !sptarget.pActor || (state && (state->GetFlag(3) || IsRecent(state->fTime, afTime)));
    }
  } else {
    TargetInfo *info = pCombatController->pTargetInfo;
    good = info->bLOS || IsRecent(info->fLastSeenTime, afTime);
  }
  return good;
}
}   // namespace f4m_140fef740

// @f4 0x140fefe10
namespace f4m_140fefe10 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm() throw();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
};
class DetectionState;
enum DETECTION_PRIORITY { DETECTION_PRIORITY_LOW = 0, DETECTION_PRIORITY_HIGH = 3 };
class Actor : public TESObjectREFR {
public:
  DetectionState *RequestDetectionState(Actor *apTarget,
                                        DETECTION_PRIORITY aePriority) throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource() throw() : direct(0), handle(0) {}
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatTargetPtrProxy {
public:
  ActorSource attacker;
  TESObjectREFR *reference;
  unsigned referenceHandle;
};
class CombatTargetPtr {
public:
  NiPointer<TESObjectREFR> held;
  TESObjectREFR *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &) throw();
};
struct GameTime {
  float value;
  float get() const { return value; }
};
class DetectionState {
public:
  char stateData[0x10];
  NiPoint3 location;
  char moreData[0x24];
  GameTime fTime;
  char moreData2[0xc];
  unsigned flags;
};
struct TargetInfo {
  char infoData[0x27];
  bool bLOS;
  char infoData2[0x8];
  NiPoint3 lastSeenLocation;
  char moreData[0xc];
  GameTime fLastSeenTime;
};
extern float DAT_145ac7a08;
extern float DAT_143722388;
struct CombatController {
  char controllerData[0x48];
  TargetInfo *pTargetInfo;
  char moreData[0x18];
  ActorHandle hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const throw();
  ActorSource GetAttacker() const throw() {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             pCombatController->hAttacker)
               : ActorSource();
  }
  static bool IsRecent(GameTime t) throw() { return DAT_145ac7a08 - t.get() < DAT_143722388; }
  bool IsTargetSeen() const;
};
// src: PC_PDB_2019 0x140fefe10
bool CombatAimController::IsTargetSeen() const {
  bool seen;
  if (hTarget && !(pCombatController && pCombatController->hTarget == hTarget)) {
    ActorRef spattacker(GetAttacker());
    CombatTargetPtr sptarget(GetTarget());
    DetectionState *state = 0;
    if (spattacker.actor && sptarget.ref)
      state = spattacker.actor->RequestDetectionState(sptarget.pActor, DETECTION_PRIORITY_HIGH);
    seen = !sptarget.pActor || (state && IsRecent(state->fTime));
  } else {
    seen = IsRecent(pCombatController->pTargetInfo->fLastSeenTime);
  }
  return seen;
}
}   // namespace f4m_140fefe10

// @f4 0x140feffe0
namespace f4m_140feffe0 {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  HandleBase handle;
};
class NiPoint3;
class DetectionState;
enum DETECTION_PRIORITY { DETECTION_PRIORITY_LOW = 0, DETECTION_PRIORITY_HIGH = 3 };
class Actor : public TESObjectREFR {
public:
  DetectionState *RequestDetectionState(Actor *apTarget,
                                        DETECTION_PRIORITY aePriority);
};
extern bool FUN_140023870(const unsigned &, Actor *&);
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource() : direct(0), handle(0) {}
  ActorSource(const ActorSource &s) : direct(s.direct), handle(s.handle) {}
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? DAT_1438cce04 : h) {}
};

struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      FUN_140023870(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) {
    this->x = x;
    this->z = z;
    this->y = y;
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class CombatTargetPtrProxy {
public:
  ActorSource attacker;
  TESObjectREFR *reference;
  unsigned referenceHandle;
};
class CombatTargetPtr {
public:
  TESObjectREFR *held, *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &);
};
struct GameTime {
  float value;
  float get() const { return value; }
};
class DetectionState {
public:
  char stateData[0x10];
  NiPoint3 location;
  char moreData[0x24];
  GameTime fTime;
};
struct TargetInfo {
  char infoData[0x30];
  NiPoint3 lastSeenLocation;
  char moreData[0xc];
  GameTime fLastSeenTime;
};
struct CombatController {
  char controllerData[0x48];
  TargetInfo *pTargetInfo;
  char moreData[0x18];
  unsigned hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
extern float DAT_145ac7a08;
extern const float DAT_143722388;
class CombatAimController {
public:
  static bool IsRecent(GameTime t) { return DAT_145ac7a08 - t.get() < DAT_143722388; }
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const;
  ActorSource GetAttacker() const {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             ActorHandle(pCombatController->hAttacker))
               : ActorSource();
  }
  bool GetTargetLastSeenLocation(NiPoint3 &arLocation) const;
};
// src: PC_PDB_2019 0x140feffe0
bool CombatAimController::GetTargetLastSeenLocation(NiPoint3 &arLocation) const {
  bool good = false;
  if (!hTarget || (pCombatController && pCombatController->hTarget == hTarget)) {
    TargetInfo *info = pCombatController->pTargetInfo;
    if (IsRecent(info->fLastSeenTime)) {
      arLocation = info->lastSeenLocation;
      good = true;
    }
  } else {
    ActorRef spattacker(GetAttacker());
    Actor *held = spattacker.held;
    Actor *attacker = spattacker.actor;
    {
    CombatTargetPtr sptarget(GetTarget());
    if (attacker && sptarget.ref) {
      DetectionState *state =
          attacker->RequestDetectionState(sptarget.pActor, DETECTION_PRIORITY_HIGH);
      if (!sptarget.pActor || (state && IsRecent(state->fTime))) {
        const NiPoint3 &loc = state ? state->location
                                    : *(NiPoint3 *)((char *)sptarget.ref + 0xd0);
        arLocation = loc;
        good = true;
      }
    }
    if (sptarget.held) {
      sptarget.held->handle.release();
      held = spattacker.held;
    }
    }
    if (held)
      held->handle.release();
  }
  return good;
}
}   // namespace f4m_140feffe0
