// src/f4staging/f4blk_140710000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140711700
namespace f4m_140711700 {
extern void FUN_141b41ca0(BSFixedString *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
  ActionEventName() throw() { FUN_141b41ca0(this); }
  ~ActionEventName() throw() { FUN_141b41e60(this); }
};
class TESIdleForm;
class BGSAction;
class TESObjectREFR;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
    Data(unsigned index) : u(index) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *, Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetActorState() const;
  virtual void *GetActionQueue() const;
  virtual void *GetAnimationSequencer() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  ActionEventName AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetActorState() const;
  virtual void *GetActionQueue() const;
  virtual void *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
extern BGSDefaultObjectManager &FUN_14006b2a0() throw();

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template <class T, class Storage = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Storage {};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;
class ExtraDataList {
public:
  void SetForcedTarget(ObjectHandle);
};
extern ObjectHandle DAT_1438cce04;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x100 - 0x30];
  ExtraDataList *spExtraList;
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer &operator=(T *obj) {
    if (pObject != obj) {
      T *old = pObject;
      if (obj)
        obj->IncRefCount();
      pObject = obj;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  NiPointer() : pObject(0) {}
  void reset() {
    if (pObject) {
      NiPointer<T> previous;
      previous.pObject = pObject;
      pObject = 0;
    }
  }
  ~NiPointer() {
    if (pObject)
      pObject->DecRef();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long uiRefCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *p = spInstanceData;
    if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
      delete p;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
  T *GetObject() const { return static_cast<T *>(pObject); }
};
class TESObjectWEAP : public TESForm {
public:
  char components[0x198 - sizeof(TESForm)];
  struct Data {
    char attributes[0x137];
    unsigned char eType;
  } WeaponData;
};
class BGSEquipIndex {
public:
  unsigned uiIndex;
};
class Actor;
class AIProcess {
public:
  void ClearProcedureHeadTrackTarget(Actor *, bool);
  void SetAlwaysHit(bool);
  void SetPreventCombat(bool);
  void SetDoNoDamage(bool);
};
extern void FUN_140e378f0(AIProcess *, bool);
extern void FUN_140e37910(AIProcess *, bool);
enum ATTACK_STATE_ENUM : int;
class Actor : public TESObjectREFR {
public:
  char referenceInterfaces[0x130 - sizeof(TESObjectREFR)];
  struct {
    unsigned movementFlags : 30;
    unsigned bHeadTracking : 1;
    unsigned bReanimating : 1;
    unsigned stanceFlags : 14;
    unsigned nGunState : 4;
    unsigned interactionFlags : 14;
  } state;
  char processes[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  void ClearLookAtTarget();
  void SetLooking(float);
  BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP> &) const;
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex) const;
};
class BGSProcedureCleanUpContext {
public:
  Actor &rActor;
};
class BGSProcedureUseWeaponExecState {
public:
  virtual void CleanUp(BGSProcedureCleanUpContext &);
  void *eventSink;
  const void *pLocation, *pTargetLocation;
  void *pTravelExecState;
  TESBoundObject *pWeaponObject;
  unsigned uiWeaponType;
  ObjectHandle hAttacker, hAttackTarget;
};
// src: PC_PDB_2019 0x140711700
void BGSProcedureUseWeaponExecState::CleanUp(BGSProcedureCleanUpContext &arContext) {
  Actor &actor = arContext.rActor;
  actor.ClearLookAtTarget();
  actor.SetLooking(0.0f);
  actor.state.bHeadTracking = false;
  actor.spExtraList->SetForcedTarget(DAT_1438cce04);
  BGSEquipIndex weaponEquipIndex = actor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>());
  BGSObjectInstanceT<TESObjectWEAP> weapon = actor.GetCurrentWeapon(weaponEquipIndex);
  if (weapon.GetObject() &&
      (weapon.GetObject()->WeaponData.eType == 7 || weapon.GetObject()->WeaponData.eType == 9)) {
    NiPointer<TESObjectREFR> spattackTarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hAttackTarget,
                                                                                   spattackTarget);
    BGSDefaultObjectManager &defaults = FUN_14006b2a0();
    TESActionData attackAction(ActionInput::Normal, &actor, defaults.objects[39],
                               spattackTarget.pObject, ActionInput::Data(weaponEquipIndex.uiIndex));
    attackAction.DoIt();
  }
  AIProcess *process = actor.pCurrentProcess;
  if (process) {
    process->ClearProcedureHeadTrackTarget(&actor, true);
    process->SetAlwaysHit(false);
    FUN_140e378f0(process, false);
    FUN_140e37910(process, false);
    process->SetPreventCombat(false);
    if (!actor.GetAttackState(actor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>())))
      process->SetDoNoDamage(false);
    const unsigned gunState = actor.state.nGunState;
    // Both gun states 6 and 8 use the same cleanup action.
    if (((gunState - 6) & ~2u) == 0) {
      ActionInput::Data zero(0.0f);
      BGSDefaultObjectManager &defaults = FUN_14006b2a0();
      TESActionData actionData(ActionInput::Normal, &actor, defaults.objects[111], 0, zero);
      actionData.DoIt();
    }
  }
}
}   // namespace f4m_140711700
