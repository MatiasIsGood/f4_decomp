// src/f4staging/f4blk_140880000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x14088f7e0
namespace f4m_14088f7e0 {
class TESObjectCELL;
class BGSEquipIndex {
public:
  unsigned uiIndex;
};

class BSFixedString;

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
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
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class ActorState {
public:
  virtual ~ActorState() throw();
  unsigned stateFlags1, stateFlags2;
  unsigned GetStance() const { return (stateFlags2 >> 11) & 7; }
  unsigned GetGunState() const { return (stateFlags2 >> 14) & 0xf; }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x128 - 0xc0];
  ActorState state;
  bool IsAttacking(BGSEquipIndex aEquipIndex) const throw();
  bool IsMovementAnimationDriven() const throw();
  float GetAmmoClipPercentage(BGSEquipIndex aEquipIndex) const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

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
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct AITimeStamp {
  float fTime;
};
extern float DAT_145ac7a08;
static inline float GetElapsedTime(AITimeStamp aStamp) {
  return DAT_145ac7a08 - aStamp.fTime;
}
class CombatState {
public:
  char unreachableData[0x20];
  bool bTargetDetected;
  bool bTargetLost;
  bool bTargetKnown;
  bool bTargetSuspected;
  bool bTargetInvestigated;
  bool bTargetConfirmed;
  bool bTargetLOS;
  bool bTarget360LOS;
  char losData[0x48 - 0x28];
  AITimeStamp fTargetLastSeenTimeStamp;
  AITimeStamp fTargetLastDetectedTimeStamp;
  AITimeStamp fTargetLastObstructedTimeStamp;
  float fTargetVisibility;
  AITimeStamp fLastAttackTimeStamp;
};
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  char state50[0x68 - 0x50];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stack[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *CurrentController() throw() {
  return DAT_146a8c8f0->pController->pCombatController;
}
namespace BSRandom {
float Float(float aMin, float aMax) throw();
}
extern SettingT<GameSettingCollection> fCombatRangedGunProjectileFiringArc;
extern SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleAttackThreshold;
extern SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleReactionTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleReactionTimeMin;

template <class T> class CombatFlagsT {
public:
  T iFlags;
  bool IsSet(unsigned auiBit) const { return (static_cast<unsigned>(iFlags) >> auiBit) & 1; }
};
class CombatProjectileAimController {
public:
  char aimData[0x34];
  CombatFlagsT<int> Flags;
  bool CheckRange() throw();
  bool CheckFiringArc(float afMaxAngle) throw();
};
class TESObjectWEAP {
public:
  class InstanceData {
  public:
    char data[0x110];
    unsigned flags;
    bool IsChargingReload() const { return (flags >> 3) & 1; }
  };
  char formData[0x198];
  InstanceData weaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  typename T::InstanceData *pInstanceData;
  bool IsChargingReload() const { return pInstanceData ? pInstanceData->IsChargingReload() : pObject->weaponData.IsChargingReload(); }
};
template <class T> class CombatBehaviorContext {
public:
  static T *GetContext() throw();
};
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun> {
public:
  float TargetUpdateTimer[2];
  float GunStateUpdateTimer[2];
  NiPointer<CombatProjectileAimController> spAimController, spSuppressionAimController;
  CombatProjectileAimController *pCurrentAimController;
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  BGSEquipIndex EquipIndex;
  bool CheckDetection() const;
  float CalcSuppressiveFireTime() const throw();
};

// src: PC_PDB_2019 0x14088f7e0
bool CombatBehaviorContextGun::CheckDetection() const {
  CombatController *pcontroller = CurrentController();
  CombatState *pcombatState = pcontroller->pCombatState;
  Actor *pattacker = ActorRef(pcontroller->Attacker()).actor;
  unsigned stance = pattacker->state.GetStance();
  float freactionTime =
      ((stance - 2 > 3 || pattacker->state.GetGunState() == 6 ||
        pattacker->state.GetGunState() == 8) &&
       GetElapsedTime(pcombatState->fLastAttackTimeStamp) >=
           fCombatRangedGunTargetVisibleAttackThreshold.uValue.f)
          ? BSRandom::Float(fCombatRangedGunTargetVisibleReactionTimeMin.uValue.f,
                            fCombatRangedGunTargetVisibleReactionTimeMax.uValue.f)
          : 0.0f;
  if (pCurrentAimController == spAimController.ptr) {
    if (pcombatState->bTargetKnown &&
        GetElapsedTime(pcombatState->fTargetLastObstructedTimeStamp) >= freactionTime)
      return true;
    return false;
  }
  if (!pcombatState->bTargetConfirmed)
    return false;
  if (pcombatState->bTarget360LOS) {
    if (GetElapsedTime(pcombatState->fTargetLastObstructedTimeStamp) < freactionTime)
      return false;
    if (!spAimController.ptr->CheckRange())
      return false;
    if (!spAimController.ptr->CheckFiringArc(fCombatRangedGunProjectileFiringArc.uValue.f))
      return false;
  }
  if (pCurrentAimController->Flags.IsSet(6) || CalcSuppressiveFireTime() > 0.0f)
    return true;
  return false;
}
}   // namespace f4m_14088f7e0

// @f4 0x14088fb00
namespace f4m_14088fb00 {
class TESObjectCELL;
class BGSEquipIndex {
public:
  unsigned uiIndex;
};

class BSFixedString;

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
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
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class ActorState {
public:
  virtual ~ActorState() throw();
  unsigned stateFlags1, stateFlags2;
  unsigned GetStance() const { return (stateFlags2 >> 11) & 7; }
  unsigned GetGunState() const { return (stateFlags2 >> 14) & 0xf; }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x128 - 0xc0];
  ActorState state;
  bool IsAttacking(BGSEquipIndex aEquipIndex) const throw();
  bool IsMovementAnimationDriven() const throw();
  float GetAmmoClipPercentage(BGSEquipIndex aEquipIndex) const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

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
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct AITimeStamp {
  float fTime;
};
class CombatState {
public:
  char stateData[0x48];
  AITimeStamp TargetLastSeenTime;
};
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  char state50[0x68 - 0x50];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stack[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *CurrentController() throw() {
  return DAT_146a8c8f0->pController->pCombatController;
}
extern float DAT_145ac7a08;
extern const BGSEquipIndex DAT_1436e000c;
extern SettingT<GameSettingCollection> fCombatRangedGunReloadChargingClipPercent;
extern SettingT<GameSettingCollection> fCombatRangedGunReloadClipPercent;
extern SettingT<GameSettingCollection> fCombatRangedGunReloadTargetLastSeenTime;

class TESObjectWEAP {
public:
  class InstanceData {
  public:
    char data[0x110];
    unsigned flags;
    bool IsChargingReload() const { return (flags >> 3) & 1; }
  };
  char formData[0x198];
  InstanceData weaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  typename T::InstanceData *pInstanceData;
  bool IsChargingReload() const { return pInstanceData ? pInstanceData->IsChargingReload() : pObject->weaponData.IsChargingReload(); }
};
template <class T> class CombatBehaviorContext {
public:
  static T *GetContext() throw();
};
class CombatProjectileAimController;
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun> {
public:
  float TargetUpdateTimer[2];
  float GunStateUpdateTimer[2];
  NiPointer<CombatProjectileAimController> *spAimController, *spSuppressionAimController;
  CombatProjectileAimController *pCurrentAimController;
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  BGSEquipIndex EquipIndex;
  bool CheckShouldReload() const;
};

// src: PC_PDB_2019 0x14088fb00
bool CombatBehaviorContextGun::CheckShouldReload() const {
  bool bshouldReload = false;
  ActorRef spattacker(CurrentController()->Attacker());
  Actor *attacker = spattacker.actor;
  if (!attacker->IsAttacking(DAT_1436e000c) && attacker->state.GetGunState() != 4 &&
      !attacker->IsMovementAnimationDriven()) {
    const BGSObjectInstanceT<TESObjectWEAP> &weapon = GetContext()->Weapon;
    float fclipPercent = attacker->GetAmmoClipPercentage(GetContext()->EquipIndex);
    if (fclipPercent <= 0.0f) {
      bshouldReload = true;
    } else {
      float fthreshold = weapon.IsChargingReload()
                             ? fCombatRangedGunReloadChargingClipPercent.uValue.f
                             : fCombatRangedGunReloadClipPercent.uValue.f;
      if (fclipPercent < fthreshold) {
        unsigned stance = attacker->state.GetStance();
        if (stance - 2 > 3) {
          AITimeStamp lastSeen = CurrentController()->pCombatState->TargetLastSeenTime;
          if (DAT_145ac7a08 - lastSeen.fTime > fCombatRangedGunReloadTargetLastSeenTime.uValue.f)
            bshouldReload = true;
        }
      }
    }
  }
  return bshouldReload;
}
}   // namespace f4m_14088fb00
