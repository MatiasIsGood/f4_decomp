#include <string.h>
#include "BSSimpleList.h"
#include "Actor.h"
#include "AIProcess.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *value) {
    if (m_pObject != value) {
      T *old = m_pObject;
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const Handle &aHandle, RefPointer &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<Actor *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

typedef NiPointer<Actor> ActorPointer;
class TESFaction : public TESForm {};
class TESBoundObject : public TESForm {};
class PackageTarget;
struct PACKAGE_DATA {
  unsigned iPackFlags;
  char cPackType;
};

class TESPackage : public TESForm {
public:
  virtual bool IsActorAtLocation(Actor *, bool, float, bool);
  PACKAGE_DATA PackData;
  char packageData[0x40 - 0x20 - sizeof(PACKAGE_DATA)];
  PackageTarget *pPackTarg;
  char scheduleAndEvents[0xc8 - 0x48];
};

class TESActorBaseData {
public:
  char GetFactionRank(const TESFaction *, bool) const;
};
class TESActorBase {
public:
  char boundObject[0x68];
  // GetFactionRank receives the actor base data subobject at offset 104.
  TESActorBaseData actorData;
};

class PlayerCharacter : public Actor {
public:
  char playerData[0xa30 - sizeof(Actor)];
  unsigned iJailSentence;
};

// The actor header omits the primary virtual methods. The sitting branch calls slot 249.
struct ActorMethods {
  void (*otherMethods[249])();
  void (*InitiateGetUpPackage)(Actor *);
};

static inline void InitiateGetUpPackage(Actor *actor) {
  const ActorMethods *methods;
  memcpy(&methods, actor, sizeof(methods));
  methods->InitiateGetUpPackage(actor);
}

namespace PackageNS {
enum CRIME_TYPE : int;
}
class Crime {
public:
  unsigned iRefCount;
  PackageNS::CRIME_TYPE ecrime;
  Handle hCrimetarget;
  ActorHandle hCriminal;
  char crimeData[0x40 - 0x10];
  TESForm *pOwnership;
  unsigned iCrimeNumber;
  bool bguardrespond;
  Handle GetRefHandle() const { return hCrimetarget; }
  ActorHandle GetActorHandle() const { return hCriminal; }
};
class AlarmPackage : public TESPackage {
public:
  BSSimpleList<Crime *> Crimes;
};
class MenuTopicManager {
public:
  char events[0x14];
  Handle hSpeaker;
  char timers[0x4c - 0x18];
  bool bMenuOpen;
  Handle GetSpeakerHandle() const { return hSpeaker; }
};
static inline bool HasFlag(Actor *apActor, unsigned bit) {
  unsigned flags;
  memcpy(&flags, apActor->m_uFlags, sizeof(flags));
  return ((flags >> bit) & 1) != 0;
}

static inline bool IsTrespassing(const Actor *actor) { return ((actor->uiFlags >> 12) & 1) != 0; }
class BSInputEnableManager {
public:
  bool UserEventEnabled(unsigned flags) const;
};
class TaskQueueInterface {
public:
  void QueueCallForHelp(Actor *, Crime *);
};
class TrespassPackage {
public:
  void ModWarning(int);
};
class ExtraDataList {
public:
  TrespassPackage *GetTrespassPackage();
  TESPackage *GetPackageExtra() const;
};

// GetTargReference writes its handle to a result slot and returns that address.
extern Handle *FUN_14072a210(const PackageTarget *, Handle *);
extern NiPointer<PlayerCharacter> pPlayer;
extern BSInputEnableManager *DAT_1458d0780;
extern MenuTopicManager *DAT_1458ceb30;
extern TaskQueueInterface *DAT_145ac64f0;
extern Handle DAT_145aa4390;
extern const float DAT_142c48d60;

// The actor and process calls below pass the receiver as the first argument.
extern void FUN_140eb5740(PlayerCharacter *self, bool abFlag, bool abEscaped);
extern bool FUN_140e2cc60(const AIProcess *self);
extern void FUN_140d73f20(Actor *self);
extern void FUN_140daeda0(Actor *self, float afDecelerationMult);
extern bool FUN_140d79b00(Actor *self, bool abIncludeMount);
extern void FUN_140e451f0(AIProcess *self, Actor *apForActor, TESObjectREFR *apRef);
extern TESActorBase *FUN_140d702a0(const Actor *self);
extern bool FUN_140d906e0(Actor *self, Actor *apActor, char acAttacked);
extern void FUN_140d892e0(Actor *self, bool bNotRunOnceDialogue);
extern void FUN_140d87870(Actor *self, bool abFlag);
extern bool FUN_140e3b430(AIProcess *self, Actor *apActor, Actor *apTarget, Actor *apAlly);
extern bool FUN_140d91210(Actor *self, TrespassPackage *apPack);
// SetTarget takes the address of a by-value handle copy.
extern void FUN_140e2a2a0(AIProcess *self, Actor *apActor, Handle *ahRef);
extern void FUN_140e2a9e0(AIProcess *self, Actor *apActor, bool abFlag, int aeMovemode, bool abPursuit);
extern void FUN_140e2a800(AIProcess *self, Actor *apActor, int ainumb);

// The process layout omits methods. Each call passes the receiver first.
// src: PC_PDB_2019 0x140e57da0
void ProcessAlarm_High(AIProcess *process, Actor *apActor) {
  TESPackage *current = process->CurrentPackage.pPackage;
  if (current && current->PackData.cPackType == 0x15) {
    AlarmPackage *package = static_cast<AlarmPackage *>(current);
    bool bFactionAlarm = false;
    Actor *speaker = 0;
    if (package->pPackTarg) {
      Handle handle;
      Handle *result = FUN_14072a210(package->pPackTarg, &handle);
      RefPointer sptarget;
      FUN_14000ac90(*result, sptarget);
      speaker = static_cast<Actor *>(sptarget.m_pObject);
    }
    if (speaker == pPlayer && pPlayer->iJailSentence > 0)
      FUN_140eb5740(pPlayer, true, false);
    if (speaker && speaker->pCurrentProcess) {
      if (FUN_140e2cc60(speaker->pCurrentProcess)) {
        FUN_140d73f20(apActor);
        return;
      }
    }
    if (speaker == pPlayer && !DAT_1458d0780->UserEventEnabled(0x40))
      FUN_140daeda0(apActor, DAT_142c48d60);
    bool bAttack = false;
    if (FUN_140d79b00(apActor, false)) {
      InitiateGetUpPackage(apActor);
      return;
    }
    RefPointer spspeaker;
    FUN_14000ac90(DAT_1458ceb30->GetSpeakerHandle(), spspeaker);
    Actor *speakerActor = 0;
    if (spspeaker.m_pObject) {
      if (spspeaker.m_pObject->cFormType == 0x41)
        speakerActor = static_cast<Actor *>(spspeaker.m_pObject);
      if (DAT_1458ceb30->bMenuOpen && speakerActor && HasFlag(speakerActor, 30)) {
        FUN_140e451f0(process, speakerActor, pPlayer);
        return;
      }
    }
    if (!HasFlag(apActor, 30)) {
      bool bAllowWarn = true;

      for (BSSimpleList<Crime *> *node = &package->Crimes; node;) {
        Crime *crime = node->m_item;
        if (!crime)
          break;
        RefPointer spcrimeRef;
        FUN_14000ac90(crime->GetRefHandle(), spcrimeRef);
        if (!crime->bguardrespond)
          DAT_145ac64f0->QueueCallForHelp(apActor, crime);
        if (crime->bguardrespond) {
          bAllowWarn = false;
        } else {
          ActorPointer spcrimeAct;
          FUN_140023870(crime->GetActorHandle(), spcrimeAct);
          int type = crime->ecrime;
          if (static_cast<unsigned>(type) <= 1 && spcrimeAct.m_pObject == pPlayer) {
            TESForm *form = crime->pOwnership;
            TESFaction *faction = 0;
            if (form && form->cFormType == 0xe)
              faction = static_cast<TESFaction *>(form);
            if (type == 1 || apActor->data.pObjectReference == form ||
                (faction && static_cast<float>(FUN_140d702a0(apActor)->actorData.GetFactionRank(
                                faction, apActor == pPlayer)) > -1.0f))
              bFactionAlarm = true;
          }
        }
        if (!bAttack) {
          if (crime->ecrime > 2) {
            if (spcrimeRef.m_pObject == apActor)
              bAttack = true;
          } else if (FUN_140d906e0(apActor, speaker, -1)) {
            bAttack = true;
          }
        }
        node = node->m_pkNext;
      }

      if (bAttack) {
        FUN_140d892e0(apActor, false);
        FUN_140e3b430(process, apActor, speaker, 0);
        return;
      } else if (bAllowWarn) {
        if (bFactionAlarm) {
          if (speaker && HasFlag(speaker, 15)) {
            FUN_140d892e0(apActor, false);
            FUN_140d87870(apActor, true);
            FUN_140e3b430(process, apActor, speaker, 0);
            return;
          } else {
            FUN_140e2a800(process, apActor, 3);
          }
        } else if (speaker && IsTrespassing(speaker)) {
          FUN_140d892e0(apActor, false);
          TrespassPackage *trespass = speaker->spExtraList.pPtr->GetTrespassPackage();
          if (trespass)
            trespass->ModWarning(0);
          FUN_140d91210(apActor, trespass);
        } else {
          FUN_140e2a800(process, apActor, 2);
        }
      } else {
        TESPackage *extra = apActor->spExtraList.pPtr->GetPackageExtra();
        if (speaker != pPlayer && !(extra && extra->PackData.cPackType == 4 &&
                                    extra->IsActorAtLocation(apActor, false, -1.0f, false))) {
          FUN_140e2a800(process, apActor, 4);
        } else if (speaker == pPlayer && IsTrespassing(speaker)) {
          Handle targetHandle = DAT_145aa4390;
          FUN_140e2a2a0(process, apActor, &targetHandle);
          FUN_140e2a9e0(process, apActor, false, -1, false);
        } else
          FUN_140e2a800(process, apActor, 4);
      }
    } else {
      FUN_140e2a800(process, apActor, 1);
    }
  }
}
