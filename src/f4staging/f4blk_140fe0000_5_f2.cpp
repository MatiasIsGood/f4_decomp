// src/f4staging/f4blk_140fe0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x140fe5930
#pragma push_macro("GetActorValues")
#pragma push_macro("HandleEntryPoint")
#pragma push_macro("PlayMenuSound")
#pragma push_macro("RandomFloat0To1")
#pragma push_macro("ReleaseVATSCommand")
namespace f4m_140fe5930 {
#define GetActorValues FUN_14006b1f0
#define ReleaseVATSCommand FUN_1402bfcd0
#define PlayMenuSound FUN_1412be320
#define RandomFloat0To1 FUN_141b12ec0
#define HandleEntryPoint FUN_140560d00

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refs;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *p = spInstanceData;
    if (p && !_InterlockedDecrement(&p->refs))
      delete p;
  }
  BGSObjectInstance &operator=(const BGSObjectInstance &) throw();
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  ~BGSObjectInstanceT() throw() {}
};
class BGSEquipIndex {
public:
  unsigned uiIndex;
};
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const throw();
  virtual float GetPermanentActorValue(const ActorValueInfo &) const throw();
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
  virtual void SetBaseActorValue(const ActorValueInfo &, float);
  virtual void ModBaseActorValue(const ActorValueInfo &, float);
  virtual void ModActorValue(unsigned, const ActorValueInfo &, float);
  virtual float GetModifier(unsigned, const ActorValueInfo &) const;
  virtual void RestoreActorValue(const ActorValueInfo &, float) throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char eventAndGraphInterfaces[0x28];
  ActorValueOwner values;
};
class Actor : public TESObjectREFR {
public:
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const
      throw();
  BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const throw();
};
class ActorValue {
public:
  ActorValueInfo *health, *actionPoints;
};
extern ActorValue &GetActorValues() throw();
extern Actor *DAT_145aa4388;
extern Actor *DAT_1459d6fd0;
extern BGSEquipIndex DAT_1458e2998;
extern bool HandleEntryPoint(int, Actor *, ...) throw();
extern float RandomFloat0To1() throw();
extern void FUN_140fe7690(float, bool) throw();

extern void PlayMenuSound(const char *) throw();
extern void FUN_140fe7990() throw();
extern void FUN_140fe77b0() throw();
extern const unsigned DAT_1438cce04;
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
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
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

class VATSCommand {
public:
  long uiRefCount;
  unsigned eAction;
  ObjectRefHandle hTarget;
  char limbAndHitData[0x121 - 12];
  bool bStranger : 1, bParalyzingPalm : 1, bLeftHandCast : 1,
      bExecuteAction : 1, bActionExecuteSuccess : 1,
      bNextShotCausesCritical : 1, bSpendCriticalCharge : 1,
      bAttackChanceHit : 1;
  bool bShotFired : 1, bCriticalAttack : 1, bSyncedAnim : 1, bAttemptChain : 1,
      bAllowWarp : 1, bMeleeSneakAttack : 1;
};
extern void ReleaseVATSCommand(VATSCommand *) throw();
struct CommandPtr {
  VATSCommand *ptr;
  CommandPtr() throw() : ptr(0) {}
  ~CommandPtr() throw() { ReleaseVATSCommand(ptr); }
  void Set(VATSCommand *next) throw() {
    VATSCommand *old = ptr;
    if (old != next) {
      ptr = next;
      if (next)
        _InterlockedIncrement(&next->uiRefCount);
      ReleaseVATSCommand(old);
    }
  }
  VATSCommand *operator->() const { return ptr; }
};
struct TESDeathEvent {
  TESObjectREFR *actorDying;
  Actor *actorKiller;
  bool dead;
};
enum BSEventNotifyControl { Continue };
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESHitEvent;
class VATS : public BSTEventSink<WeaponFiredEvent>,
             public BSTEventSink<ProjectileBeginUpdateEvent>,
             public BSTEventSink<TESHitEvent>,
             public BSTEventSink<TESDeathEvent> {
public:
  void *singletonStorage;
  struct CommandArray : BSTArrayHeapAllocator, BSTArrayBase {
  } CommandsA;
  char cameraAndTarget[0x98 - 0x40];
  Actor *spVATSAttacker;
  char otherCommands[0xcb - 0xa0];
  bool bFirstAttackFired;
  char shutdownState[4];
  BSSpinLock kSpinLock;
  virtual BSEventNotifyControl
  ProcessEvent(const TESDeathEvent &, BSTEventSource<TESDeathEvent> *) throw();
};
// src: PC_PDB_2019 0x140fe5930
BSEventNotifyControl
VATS::ProcessEvent(const TESDeathEvent &arEvent,
                   BSTEventSource<TESDeathEvent> *) throw() {
  CommandPtr command;
  if (!arEvent.dead) {
    bool current;
    {
      BSAutoLock<BSSpinLock> lock(kSpinLock);
      if (CommandsA.size) {
        VATSCommand *first = *static_cast<VATSCommand **>(CommandsA.data);
        command.Set(first);
      }
      current = command.ptr != 0;
    }

    if (current) {
      NiPointer<TESObjectREFR> sptarget;
      RefrHandles::GetSmartPointer(command->hTarget, sptarget);
      if (sptarget && sptarget == arEvent.actorDying &&
          arEvent.actorKiller == spVATSAttacker) {
        if (command->bStranger)
          PlayMenuSound("MUSMysteriousStrangerB");
        if (spVATSAttacker == DAT_1459d6fd0 && command->bSyncedAnim &&
            !command->bShotFired) {
          if (command->bCriticalAttack && command->bSpendCriticalCharge)
            FUN_140fe7990();
          else if (!command->bCriticalAttack && command->bAttackChanceHit &&
                   command->bActionExecuteSuccess)
            FUN_140fe77b0();
          command->bShotFired = true;
          bFirstAttackFired = true;
        }
        float fawardAPChance = 0;
        Actor *player = DAT_145aa4388;
        BGSObjectInstanceT<TESObjectWEAP> weapon =
            player->GetCurrentWeapon(DAT_1458e2998);
        if (!weapon.pObject)
          static_cast<BGSObjectInstance &>(weapon) = player->GetUnarmedWeapon();
        HandleEntryPoint(107, DAT_145aa4388, &weapon, &DAT_145aa4388,
                         &fawardAPChance);
        const float chance = fawardAPChance;
        if (chance > 0 && RandomFloat0To1() <= chance) {
          ActorValueOwner &owner = DAT_145aa4388->values;
          ActorValueInfo *current = GetActorValues().actionPoints;
          ActorValueInfo *permanent = GetActorValues().actionPoints;
          ActorValueInfo *restore = GetActorValues().actionPoints;
          owner.RestoreActorValue(*restore,
                                  owner.GetPermanentActorValue(*permanent) -
                                      owner.GetActorValue(*current));

          float ffillCriticalCharge = 0;
          HandleEntryPoint(139, DAT_145aa4388, &ffillCriticalCharge);
          if (ffillCriticalCharge > 0)
            FUN_140fe7690(0, true);
        }
      }
    }
  }

  return Continue;
}
}   // namespace f4m_140fe5930
#pragma pop_macro("GetActorValues")
#pragma pop_macro("HandleEntryPoint")
#pragma pop_macro("PlayMenuSound")
#pragma pop_macro("RandomFloat0To1")
#pragma pop_macro("ReleaseVATSCommand")
