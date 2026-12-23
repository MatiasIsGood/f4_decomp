#include <string.h>
#include "BSSimpleList.h"
#include "Actor.h"
#include "AIProcess.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  operator T *() const { return m_pObject; }
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &other) {
    if (m_pObject != other.m_pObject) {
      T *old = m_pObject;
      if (other.m_pObject)
        other.m_pObject->IncRefCount();
      m_pObject = other.m_pObject;
      if (old)
        old->DecRefCount();
    }
    return *this;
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
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(Handle &aHandle, RefPointer &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

extern bool FUN_14000ac90(const Handle &aHandle, RefPointer &spSmartPointerOut);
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

class TESPackage : public TESForm {
public:
  char packageState[0xc8 - sizeof(TESForm)];
};
namespace PackageNS {
enum CRIME_TYPE : int;
}

class Crime {
public:
  unsigned iRefCount;
  PackageNS::CRIME_TYPE ecrime;
  Handle hCrimetarget;
  ActorHandle hCriminal;
};
class AlarmPackage : public TESPackage {
public:
  BSSimpleList<Crime *> Crimes;
};

static inline bool HasFlag(Actor *apActor, unsigned bit) {
  unsigned flags;
  memcpy(&flags, apActor->m_uFlags, sizeof(flags));
  return ((flags >> bit) & 1) != 0;
}

// Actor and reference calls pass the receiver first.
extern void FUN_140d73f20(Actor *);
extern bool FUN_140d906e0(Actor *, Actor *, char);
// These process methods receive the process in the first argument.
extern void FUN_140e2ee10(AIProcess *, Actor *);
extern bool FUN_140e3b430(AIProcess *, Actor *, Actor *, Actor *);
extern void FUN_140e2a800(AIProcess *, Actor *, int);
// The pursuit call passes a zero movement mode in the third argument.
extern void FUN_140e2f020(AIProcess *, Actor *, int);
extern float FUN_14040f6f0(const TESObjectREFR *, const TESObjectREFR *, bool, bool, bool);
class TESWorldSpace;
extern TESWorldSpace *FUN_14040f290(const TESObjectREFR *);
extern void FUN_140d892e0(Actor *, bool);
class PlayerCharacter : public Actor {};
extern NiPointer<PlayerCharacter> pPlayer;

// The package lookup and the alarm flag use the process as the receiver.
// src: PC_PDB_2019 0x140e302e0
void ProcessAlarm_Low(AIProcess *process, Actor *apActor) {
  AlarmPackage *alarm = dynamic_cast<AlarmPackage *>(process->CurrentPackage.pPackage);
  if (alarm) {
    NiPointer<TESObjectREFR> sptarget;
    FUN_14000ab60(process->hTarget, sptarget);
    Actor *target = 0;
    if (sptarget.m_pObject) {
      target = sptarget.m_pObject->cFormType == 65 ? static_cast<Actor *>(sptarget.m_pObject) : 0;
    }
    if (target && target->pCurrentProcess->bEndAlarmOnActor) {
      FUN_140d73f20(apActor);
    } else {
      NiPointer<Actor> spactor;
      if (!HasFlag(apActor, 30)) {
        bool attack = false;
        BSSimpleList<Crime *> *entry = &alarm->Crimes;
        while (entry && entry->m_item && !attack) {
          Crime *pcrimeRef = entry->m_item;
          const Handle targetHandle = pcrimeRef->hCrimetarget;
          NiPointer<TESObjectREFR> victim;
          FUN_14000ac90(targetHandle, victim);
          const ActorHandle actorHandle = pcrimeRef->hCriminal;
          NiPointer<Actor> criminal;
          FUN_140023870(actorHandle, criminal);
          // The two crime paths each call GetShouldAttackActor.
          if (pcrimeRef->ecrime > 2) {
            if (criminal.m_pObject && FUN_140d906e0(apActor, criminal.m_pObject, -1))
              attack = true;
          } else if (criminal.m_pObject && FUN_140d906e0(apActor, criminal.m_pObject, -1))
            attack = true;
          spactor = criminal;
          entry = entry->m_pkNext;
        }
        if (attack) {
          FUN_140e2ee10(process, apActor);
          FUN_140e3b430(process, apActor, spactor.m_pObject, 0);
          return;
        }
        FUN_140e2a800(process, apActor, 3);
      } else {
        FUN_140e2a800(process, apActor, 1);
        FUN_140e2f020(process, apActor, 0);
        if (FUN_14040f6f0(apActor, pPlayer, false, false, true) > 12250000.0f && FUN_14040f290(pPlayer)) {
          TESWorldSpace *world = FUN_14040f290(pPlayer);
          if (world == FUN_14040f290(apActor))
            FUN_140d892e0(apActor, false);
        }
      }
    }
  }
}
