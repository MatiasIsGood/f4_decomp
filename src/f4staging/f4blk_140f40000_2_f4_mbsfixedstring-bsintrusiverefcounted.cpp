// src/f4staging/f4blk_140f40000_2_f4_mbsfixedstring-bsintrusiverefcounted.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include <type_traits>
#include "Actor.h"
#include "NiPointer.h"
#include "ActorValue.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"

// @f4 0x140f42fe0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace f4m_140f42fe0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

class ActionQueue;
class BGSAnimationSequencer;
class BGSAction;
class TESIdleForm;
class BGSSoundDescriptorForm;
class NiAVObject;
class TESAmmo;
class BGSAttackData;
class BGSDefaultObjectManager : public TESForm {
public:
  BGSAction *objects[394];
};
enum DEFAULT_OBJECT {
  LeftAttack = 33,
  RightAttack = 37,
  DualAttack = 41,
  Activate = 43,
  LeftPowerAttack = 58,
  RightPowerAttack,
  DualPowerAttack,
  RightSyncAttack = 62,
  Reload = 108,
  Melee = 112,
  FireSingle,
  FireCharge,
  FireChargeHold,
  FireAuto,
  FireEmpty,
  BeginLoopingActivate = 374,
  EndLoopingActivate
};
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float fData;
      int iData;
      unsigned uiData;
    };
    Data(float value) : fData(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *, Data);

public:
  virtual ~ActionInput();
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  NiPointer<TESObjectREFR> spRef, spTargetRef;
  BGSAction *pAction;
  ACTIONPRIORITY ePriority;
  Data ActionData;
  void SetTargetRef(TESObjectREFR *);
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  int iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
  void ClearAnimEvent();
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *actor, BGSAction *action,
                TESObjectREFR *target, Data data)
      : ActionInput(priority, actor, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *actor, BGSAction *action,
                TESObjectREFR *target, Data data)
      : BGSActionData(priority, actor, action, target, data) {}
};
class BGSEquipIndex {
public:
  unsigned uiIndex;
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : TBO_InstanceData {
    char attackSounds[0x18];
    BGSSoundDescriptorForm *pAttackFailSound;
    char weaponStats[0xe0];
    unsigned uiFlags;
    bool isAutomatic() const { return ((uiFlags >> 3) & 1) != 0; }
    char attackProperties[0x23];
    unsigned char eType;
  };
  struct Data : public InstanceData {};
  char formComponents[0x198 - sizeof(TESForm)];
  Data WeaponData;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstance() {
    TBO_InstanceData *instance = spInstanceData;
    if (instance && !instance->DecRef())
      delete instance;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  T *object() const { return static_cast<T *>(pObject); }
  typename T::InstanceData *instanceData() const {
    return static_cast<typename T::InstanceData *>(spInstanceData);
  }
  BGSObjectInstanceT(TESForm *form, TBO_InstanceData *data) : BGSObjectInstance(form, data) {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
class ViewCasterBase {
public:
  ReferenceHandle QActivatePickRef() const;
};
class PlayerCharacter : public Actor {
public:
  void OnPlayerAction(DEFAULT_OBJECT, TESActionData *);
};
extern PlayerCharacter *DAT_145aa4388;
extern ActorHandle DAT_145aa4390;
extern BGSEquipIndex DAT_1458e2998;
extern ViewCasterBase *DAT_1458e2b30;
extern char const DAT_142c4bb83[];
inline const BSFixedString &BSShaderDataEmptyPath() {
  static BSFixedString empty(DAT_142c4bb83);
  return empty;
}
extern BGSDefaultObjectManager &FUN_14006b2a0();
extern void FUN_140ae20c0();
extern float FUN_140dfcc00(const Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
extern Actor *FUN_1410ae1c0(Actor *, float, BGSAttackData *);
extern bool FUN_14000ac90(const ReferenceHandle &, NiPointer<TESObjectREFR> &);
class PickReference : public NiPointer<TESObjectREFR> {
public:
  explicit PickReference(const ReferenceHandle &handle) { FUN_14000ac90(handle, *this); }
};
template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry DAT_1438cd030[];

// The static lookup takes the handle and result by reference.
// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

extern bool FUN_140e38f20(const AIProcess *); // AIProcess::CurrentlyLoadingWeaponSet
extern bool FUN_140e0f810(Actor *, NiPointer<Actor> &);
// The small result class uses a caller-supplied return slot between the actor
// and the weapon.
extern BGSEquipIndex *FUN_140dffdd0(const Actor *, BGSEquipIndex *,
                                    const BGSObjectInstanceT<TESObjectWEAP> &);
// The weapon instance is constructed in the second argument, before the
// equipment index.
extern BGSObjectInstanceT<TESObjectWEAP> *
FUN_140dffd00(const Actor *, BGSObjectInstanceT<TESObjectWEAP> *, BGSEquipIndex);
// GetCurrentWeapon constructs the nontrivial result in caller-owned storage.
class EquippedWeapon {
  typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
  std::aligned_storage<sizeof(Weapon), __alignof(Weapon)>::type storage;
  Weapon *slot() { return reinterpret_cast<Weapon *>(&storage); }

public:
  EquippedWeapon(const Actor *actor, BGSEquipIndex index) { FUN_140dffd00(actor, slot(), index); }
  ~EquippedWeapon() { slot()->~Weapon(); }
  const BGSObjectInstanceT<TESObjectWEAP> &get() const {
    return *reinterpret_cast<const Weapon *>(&storage);
  }
};
extern TESAmmo *FUN_140db4ea0(const Actor *, BGSEquipIndex);
extern unsigned FUN_140d8ea40(const Actor *, BGSEquipIndex);
extern void FUN_14082f530(const BGSSoundDescriptorForm *, unsigned, const NiPoint3 *, NiAVObject *);
extern ActorValue &FUN_14006b1f0();
enum DIALOGUE_SUBTYPE : int;
extern void FUN_140d94090(Actor *, DIALOGUE_SUBTYPE, bool);

class PlayerControls {
public:
  char handlers[0x1c0];
  BSTArray<ActorHandle, BSTArrayHeapAllocator> ActionInterestedActorA;
  BSSpinLock ActorArraySpinLock;
  bool DoAction(DEFAULT_OBJECT, ActionInput::ACTIONPRIORITY);
};

// src: PC_PDB_2019 0x140f42fe0
bool PlayerControls::DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority) {
  BGSAction *form = FUN_14006b2a0().objects[aeAction];
  TESObjectREFR *target = 0;
  bool needsWeapon = false, firing = false;
  switch (aeAction) {
  case Reload:
    FUN_140ae20c0();
    break;
  case FireSingle:
  case FireCharge:
  case FireChargeHold:
  case FireAuto:
    firing = true;
    // Firing also needs the equipped weapon and facing target.
  case LeftAttack:
  case RightAttack:
  case DualAttack:
  case LeftPowerAttack:
  case RightPowerAttack:
  case DualPowerAttack:
  case RightSyncAttack:
  case Melee: {
    needsWeapon = true;
    EquippedWeapon equipped(DAT_145aa4388, DAT_1458e2998);
    const auto &weapon = equipped.get();
    Actor *player = DAT_145aa4388;
    target = FUN_1410ae1c0(player, FUN_140dfcc00(player, weapon), 0);
    break;
  }
  case Activate:
  case BeginLoopingActivate:
  case EndLoopingActivate: {
    const PickReference sppickRef(DAT_1458e2b30->QActivatePickRef());
    target = sppickRef;
    break;
  }
  }
  bool result = false;
  BSAutoLock<BSSpinLock> guard(ActorArraySpinLock);
  for (unsigned i = 0; i < ActionInterestedActorA.size; ++i) {
    NiPointer<Actor> spactor;
    FUN_140023740(static_cast<ActorHandle *>(ActionInterestedActorA.data)[i], spactor);
    const bool ready =
        !spactor || !spactor->pCurrentProcess || !FUN_140e38f20(spactor->pCurrentProcess);
    TESActionData actionData(aePriority, spactor, form, target, 0.0f);
    bool acted = (!needsWeapon || ready) && actionData.DoIt();
    if (!acted && target && ready) {
      actionData.ClearAnimEvent();
      actionData.uiFlags &= ~3u;
      actionData.SetTargetRef(0);
      actionData.TargetAnimEvent = BSShaderDataEmptyPath();
      acted = actionData.DoIt();
    }
    if (acted && static_cast<ActorHandle *>(ActionInterestedActorA.data)[i] == DAT_145aa4390) {
      DAT_145aa4388->OnPlayerAction(aeAction, &actionData);
      result = true;
    } else if (!acted) {
      NiPointer<Actor> spControllingActor;
      if (FUN_140e0f810(DAT_145aa4388, spControllingActor)) {
        BGSEquipIndex weaponEquipIndex;
        FUN_140dffdd0(spControllingActor, &weaponEquipIndex,
                      BGSObjectInstanceT<TESObjectWEAP>(0, 0));
        EquippedWeapon equipped(spControllingActor, weaponEquipIndex);
        const auto &weapon = equipped.get();
        if (firing && ready && weapon.object() && weapon.object()->WeaponData.eType == 9 &&
            !(weapon.instanceData() ? weapon.instanceData()->isAutomatic()
                                    : weapon.object()->WeaponData.isAutomatic())) {
          TESAmmo *ammo = FUN_140db4ea0(spControllingActor, weaponEquipIndex);
          unsigned count = FUN_140d8ea40(spControllingActor, weaponEquipIndex);
          if (ammo) {
            if (!count)
              DoAction(Reload, ActionInput::Normal);
          } else {
            DoAction(FireEmpty, ActionInput::Normal);
            FUN_14082f530(weapon.instanceData() ? weapon.instanceData()->pAttackFailSound
                                                : weapon.object()->WeaponData.pAttackFailSound,
                          0, 0, 0);
          }
        } else {
          Actor *rider = spControllingActor;
          const ActorValueInfo &points = *FUN_14006b1f0().pACTION_POINTS;
          if (!(rider->GetActorValue(points) > 0.0f))
            FUN_140d94090(spControllingActor, static_cast<DIALOGUE_SUBTYPE>(110), false);
        }
      }
    }
  }
  return result;
}
}   // namespace f4m_140f42fe0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
