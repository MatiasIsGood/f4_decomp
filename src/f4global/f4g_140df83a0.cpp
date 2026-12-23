#include "Actor.h"
#include "ActorValue.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "NiPointer.h"

class BGSBodyPart;
class BGSBodyPartData;
class BGSObjectInstanceExtra;
class BaseExtraList;
class IFormFactory;
class NiAVObject;
class TBO_InstanceData;

extern void FUN_140df9e20(class Actor *apActor, bool abCrippleStatusChanged,
                          float afNewValue);
extern void FUN_140df9f30(class Actor &arActor, bool abCrippleStatusChanged,
                          float afNewValue);
extern void FUN_140df9ae0(class Actor *apActor,
                          class ActorValueInfo const &arInfo,
                          bool abCrippleStatusChanged);
extern void FUN_140df9920(class Actor *apActor,
                          class ActorValueInfo const &arInfo,
                          bool abCrippleStatusChanged);
extern void FUN_140e35e70(AIProcess *self,
                          class ActorValueInfo const *apActorValue);
// The greeting takes a pair of 32-bit dialogue identifiers.
extern bool FUN_140e3a4d0(AIProcess *self, class Actor *apActor, int aeType,
                          int aeSubtype, class TESObjectREFR *apTarget,
                          class BGSDialogueBranch *apBranch, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);
typedef BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>
    MovementPtr;
extern const MovementPtr &FUN_140dadbf0(Actor const *self);
extern void FUN_140f28690(MovementControllerNPC *self, bool abCrippled);
extern class BGSBodyPartData *FUN_140d6fdc0(Actor const *self);
// The limb index advances as a signed integer through 26 slots.
extern class BGSBodyPart *FUN_14055f600(BGSBodyPartData const *self, int aType);
extern void FUN_14055d0a0(unsigned int auIndex, class NiAVObject *apObj);
extern void FUN_14055d170(BGSBodyPart *self, class Actor *apActor);
extern class BSExtraData *FUN_140080680(BaseExtraList const *self,
                                        unsigned char acType);
extern bool FUN_14003d120(BGSObjectInstanceExtra *self, class Actor &arActor,
                          class ActorValueInfo const &arActorValue,
                          float aOriginalCondition, float aNewCondition);
extern class IFormFactory *FUN_140151b70(unsigned char aucType);
// The removed-mod array is always null here.
extern bool FUN_14003ce90(BGSObjectInstanceExtra *self, class Actor &arActor,
                          class ActorValueInfo const &arActorValue,
                          unsigned int &arModsRemaining, void *apModsRemoved);
extern bool FUN_1400804c0(BaseExtraList *self, unsigned char acType);
extern class TBO_InstanceData *FUN_14008a260(ExtraDataList *self,
                                             class TESBoundObject *apObject,
                                             bool abGenerateName);
extern void FUN_140db7dd0(Actor *self);

template <class T> struct ReadPolicy {
  static void Lock(T &l) { l.LockForRead(); }
  static void Unlock(T &l) { l.UnlockRead(); }
};
template <class T> struct WritePolicy {
  static void Lock(T &l) { l.LockForWrite(); }
  static void Unlock(T &l) { l.UnlockWrite(); }
};

class BaseExtraList {
public:
  BSExtraData *pHead;
  BSExtraData **ppTail;
  unsigned char *pFlags;
};
class ExtraDataList : public BSIntrusiveRefCounted {
public:
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  BSExtraData *Get(unsigned char t) {
    BSAutoLock<BSReadWriteLock, ReadPolicy> read(ExtraRWLock);
    return FUN_140080680(&ExtraData, t);
  }
  void Remove(unsigned char t) {
    BSAutoLock<BSReadWriteLock, WritePolicy> write(ExtraRWLock);
    FUN_1400804c0(&ExtraData, t);
  }
};

class TESRace {
public:
  char formAndModels[0x180];
  struct {
    char parameters[0x58];
    unsigned uiFlags2;
  } Data;
  bool subsegments() const { return (Data.uiFlags2 >> 12) & 1; }
};

struct ActorVTable {
  void *before3D[0x8c];
  NiAVObject *(*Get3D)(const Actor *);
  void *beforeRace[4];
  TESRace *(*GetVisualsRace)(const Actor *);
  void *beforeDead[0xc0 - 0x92];
  bool (*IsDead)(const Actor *, bool);
};
class TESBoundObject : public TESForm {};
static inline const ActorVTable &ActorMethods(const Actor *actor) {
  return **reinterpret_cast<const ActorVTable *const *>(actor);
}
static inline float GetValue(const Actor *actor, const ActorValueInfo &info) {
  return actor->GetActorValue(info);
}
// The final notification passes the actor and the unchanged value descriptor.
extern void FUN_140df8a30(Actor *, const ActorValueInfo &);
class BGSBodyPart {
public:
  char data[0x100];
  ActorValueInfo *actorValue;
  char geometry[0x18];
  unsigned char hideIndex;
};
class IFormFactory {
public:
  struct Methods {
    void *prefix[7];
    void *(*GetModTemplate)(IFormFactory *);
  } *vtable;
};

extern unsigned DAT_143729180;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
// The handle result occupies a caller-owned slot passed after the reference.
extern RefHandle *FUN_140411410(TESObjectREFR *, RefHandle *);
// The resolver fills a single pointer slot. The caller adopts the reference
// and copies it for the event before releasing its own reference.
extern bool FUN_14000ac90(const RefHandle &handle, TESObjectREFR *&resolved);

namespace TESObjectREFR_Events {
void SendLimbCrippleEvent(const ActorValueInfo &, bool,
                          NiPointer<TESObjectREFR>, bool);
}

class ResolvedReference : public NiPointer<TESObjectREFR> {
public:
  explicit ResolvedReference(RefHandle *handle) {
    TESObjectREFR *resolved = 0;
    FUN_14000ac90(*handle, resolved);
    m_pObject = resolved;
  }
};
static __forceinline void SendEvent(Actor *actor, const ActorValueInfo &info,
                                    bool crippled, bool subsegment) {
  RefHandle handle;
  ResolvedReference target(FUN_140411410(actor, &handle));
  TESObjectREFR_Events::SendLimbCrippleEvent(info, crippled, target,
                                             subsegment);
}

// Actor lacks this declaration. Its static callback takes the actor first.
// src: PC_PDB_2019 0x140df83a0
void ConditionModifiedCallback(Actor *apActor, const ActorValueInfo &arInfo,
                               float afOriginalValue, float afDelta,
                               Actor *apActorSource) {
  const bool changed =
      (afOriginalValue <= 0 && afOriginalValue + afDelta > 0) ||
      (afOriginalValue > 0 && afOriginalValue + afDelta <= 0);
  if (GetValue(apActor, *ActorValue::QInstance().pIGNORE_CRIPPLED_LIMBS) == 0) {
    if (&arInfo == ActorValue::QInstance().pLEFT_ATTACK_CONDITION ||
        &arInfo == ActorValue::QInstance().pRIGHT_ATTACK_CONDITION ||
        &arInfo == ActorValue::QInstance().pATTACK_CONDITION_ALT1 ||
        &arInfo == ActorValue::QInstance().pATTACK_CONDITION_ALT2)
      FUN_140df9920(apActor, arInfo, changed);
    else if (&arInfo == ActorValue::QInstance().pLEFT_MOBILITY_CONDITION ||
             &arInfo == ActorValue::QInstance().pRIGHT_MOBILITY_CONDITION)
      FUN_140df9ae0(apActor, arInfo, changed);
    else if (&arInfo == ActorValue::QInstance().pPERCEPTION_CONDITION)
      FUN_140df9e20(apActor, changed, afOriginalValue + afDelta);
    else if (&arInfo == ActorValue::QInstance().pBRAIN_CONDITION)
      FUN_140df9f30(*apActor, changed, afOriginalValue + afDelta);
    else
      ActorValue::QInstance();
    if (changed) {
      bool crippled = afOriginalValue + afDelta <= 0;
      SendEvent(apActor, arInfo, crippled, false);
      if (crippled && !ActorMethods(apActor).IsDead(apActor, false) &&
          apActor->pCurrentProcess) {
        FUN_140e35e70(apActor->pCurrentProcess, &arInfo);
        FUN_140e3a4d0(apActor->pCurrentProcess, apActor, 3, 44, apActorSource,
                      0, false, false, false, false);
      }
      bool impaired =
          GetValue(apActor,
                   *ActorValue::QInstance().pLEFT_MOBILITY_CONDITION) <= 0 ||
          GetValue(apActor,
                   *ActorValue::QInstance().pRIGHT_MOBILITY_CONDITION) <= 0;
      FUN_140f28690(FUN_140dadbf0(apActor).pPtr, impaired);
      if (!crippled) {
        BGSBodyPartData *parts = FUN_140d6fdc0(apActor);
        if (parts)
          for (int i = 0; i < 26; ++i) {
            BGSBodyPart *part = FUN_14055f600(parts, i);
            if (part && part->actorValue == &arInfo) {
              unsigned index = part->hideIndex;
              FUN_14055d0a0(index, ActorMethods(apActor).Get3D(apActor));
              FUN_14055d170(part, apActor);
            }
          }
      }
    }
    TESRace *race = ActorMethods(apActor).GetVisualsRace(apActor);
    if (race && race->subsegments()) {
      bool wasDamaged = afOriginalValue <= DAT_143729180;
      bool damaged = afOriginalValue + afDelta <= DAT_143729180;
      if (wasDamaged != damaged)
        SendEvent(apActor, arInfo, damaged, true);
    }
  }
  BGSObjectInstanceExtra *extra = reinterpret_cast<BGSObjectInstanceExtra *>(
      apActor->spExtraList.pPtr->Get(0x35));
  if (extra) {
    bool update = false;
    if (ActorMethods(apActor).GetVisualsRace(apActor)->subsegments())
      update = FUN_14003d120(extra, *apActor, arInfo, afOriginalValue,
                             afOriginalValue + afDelta);
    else if (afOriginalValue > 0 && afOriginalValue + afDelta <= 0) {
      IFormFactory *factory =
          FUN_140151b70(apActor->data.pObjectReference->cFormType);
      if (factory && factory->vtable->GetModTemplate(factory)) {
        unsigned uimodsRemaining = 0x7fffffff;
        update = FUN_14003ce90(extra, *apActor, arInfo, uimodsRemaining, 0);
      }
    }
    if (update) {
      apActor->spExtraList.pPtr->Remove(0xba);
      FUN_14008a260(apActor->spExtraList.pPtr, apActor->data.pObjectReference,
                    false);
    }
  }
  if (&arInfo == ActorValue::QInstance().pROTATION_SPEED_CONDITION)
    FUN_140db7dd0(apActor);
  FUN_140df8a30(apActor, arInfo);
}
