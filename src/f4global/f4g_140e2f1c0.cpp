#include "AIProcess.h"
#include "Actor.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
class Calendar;
class PackageSchedule;
class TESDataHandler;
class TESObjectCELL;
class TESPackage;
extern float FUN_140d1dae0(Calendar const *self);
extern bool FUN_140d828a0(Actor *self);
extern class TESPackage *FUN_140e3b050(AIProcess const *self);
enum PROCEDURE { kProcedure55 = 55 };
extern PROCEDURE FUN_140e2a970(AIProcess const *self);
extern bool FUN_140717c90(TESPackage *self);
extern bool FUN_140e2d660(AIProcess *self, class Actor *apActor);
extern void FUN_140e70310(AIProcess *self);
extern void FUN_1401125e0(TESDataHandler *self,
                          class TESObjectCELL *apPoint1Cell,
                          NiPoint3 const &aPoint1, float afRadius1,
                          NiPoint3 const &aPoint2, float afRadius2,
                          bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
extern bool FUN_140717c60(TESPackage *self);
extern bool FUN_14071d690(TESPackage *self, class Actor *apActor);
extern class TESObjectREFR *FUN_14071d020(TESPackage *self,
                                          class Actor *apActor,
                                          bool abSkipExistingFollowers);
extern int FUN_140e2a740(AIProcess const *self);
extern bool FUN_140717da0(TESPackage *self);
extern bool FUN_140717cf0(TESPackage const *self);
extern void FUN_140d892e0(Actor *self, bool bNotRunOnceDialogue);
extern void FUN_140e77520(AIProcess *self, class Actor *apActor);
extern void FUN_140e217d0(ActorPackage *self, class Actor &arActor);
extern bool FUN_14071c7d0(TESPackage *self);
extern void FUN_140e3d0c0(AIProcess *self, bool abContinuing);
extern void FUN_140e2a5f0(AIProcess *self, class TESPackage *apNewPackage,
                          class Actor *apMob);
extern float FUN_140728f00(PackageSchedule *self);
extern bool FUN_140717cc0(TESPackage *self);
// The day is read from al and passed as a byte.
extern char FUN_140d1dac0(Calendar const *self);
extern void FUN_140da6e10(Actor *self, class TESPackage *apPack,
                          char acDay);
extern bool FUN_140153cc0(TESForm const *self);
extern bool FUN_140db86e0(Actor const *self);
extern void FUN_140d7f8b0(Actor *self);
extern void FUN_140daa230(Actor *self);
extern class TESPackage *FUN_140e72bb0(AIProcess *self);
extern void FUN_140e72c50(AIProcess *self, class Actor &arActor);
extern void FUN_140daa180(Actor *self);
extern void FUN_140e438f0(AIProcess *self, class Actor *apActor,
                          class TESPackage *apPack);

struct PackageMethods {
  void *methods[74];
  bool (*IsActorAtLocation)(TESPackage *, Actor *, bool, float, bool);
};
class PackageSchedule {
public:
  signed char month, weekday, day, hour, minute;
  int duration;
};
class TESPackage : public TESForm {
public:
  unsigned packageFlags;
  unsigned char type;
  char data[0x50 - 0x25];
  PackageSchedule schedule;
  char otherData[0xc0 - 0x5c];
  int procedureType;
  bool testFlag(unsigned bit) const { return ((packageFlags >> bit) & 1) != 0; }
  bool atLocation(Actor *actor) {
    return (*reinterpret_cast<PackageMethods **>(this))->IsActorAtLocation(
        this, actor, false, -1.0f, false);
  }
};
struct ActorMethods {
  void *methods[92];
  void *(*GetCurrentScene)(Actor *);
};
extern unsigned DAT_1438cce04;
extern Actor *DAT_145aa4388;
extern Calendar *DAT_1458d0ac0;
extern const int *DAT_143797790[];
extern TESDataHandler *DAT_1458cf080;
namespace AIProcessUtils {
bool UnLockDoorsatLocation(TESObjectREFR *, __int64);
}
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
// GetCurrentTarget returns the handle through the second argument.
extern ObjectRefHandle *FUN_140d7f650(Actor *, ObjectRefHandle *);
// CreateHandle receives the result buffer first and the reference second.
extern ObjectRefHandle *FUN_14000a8a0(ObjectRefHandle *, TESObjectREFR *);
// SetTarget receives a pointer to a copy of the handle in r8.
extern void FUN_140e701e0(AIProcess *, Actor *, const ObjectRefHandle &);
struct AcquireRecord {
  long refs;
};
extern void FUN_140080790(AcquireRecord *);
struct ObjectstoAcquire {
  ObjectRefHandle handle;
  char acquisition[20];
  AcquireRecord *records;
  ~ObjectstoAcquire() {
    AcquireRecord *old = records;
    if (old) {
      unsigned remaining = _InterlockedDecrement(&old->refs);
      if (!remaining) {
        FUN_140080790(old);
        MemoryManager::Instance().Deallocate(old, false);
      }
    }
  }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
typedef BSSimpleList<ObjectstoAcquire *> ObjectListNode;
static inline void clearTarget(AIProcess *process) {
  if (process->pMiddleHigh)
    FUN_140e70310(process);
  else
    process->hTarget.iBits = DAT_1438cce04;
}
static inline int procedure(AIProcess *process, const TESPackage *pack) {
  int type = pack->procedureType;
  return DAT_143797790[type][FUN_140e2a740(process)];
}
static __forceinline void unlockDoors(Actor *actor) {
  FUN_1401125e0(
      DAT_1458cf080, actor->pParentCell, actor->data.Location, 5000.0f,
      actor->data.Location, 5000.0f,
      &AIProcessUtils::UnLockDoorsatLocation,
      reinterpret_cast<__int64>(actor));
}
static __forceinline void rememberRunOnce(Actor *actor, TESPackage *pack) {
  if (FUN_140717cc0(pack))
    FUN_140da6e10(actor, pack, FUN_140d1dac0(DAT_1458d0ac0));
}
static __forceinline void releaseNode(ObjectListNode *node) {
  node->m_pkNext = 0;
  node->RemoveAll(0, 0);
  MemoryManager::Instance().Deallocate(node, false);
}
static __forceinline void removeItem(ObjectListNode *head,
                                     ObjectstoAcquire *item) {
  ObjectListNode *next = head->m_pkNext;
  if (!next && !head->m_item)
    return;
  ObjectListNode *node = head;
  ObjectListNode *previous = node;
  for (; node; node = node->m_pkNext) {
    if (node->m_item == item) {
      if (node == head) {
        if (next) {
          head->m_pkNext = next->m_pkNext;
          head->m_item = next->m_item;
          releaseNode(next);
        } else
          head->m_item = 0;
      } else {
        previous->m_pkNext = node->m_pkNext;
        releaseNode(node);
      }
      return;
    }
    previous = node;
  }
}

// The process arrives in rcx. Its shared declaration omits this private method.
// src: PC_PDB_2019 0x140e2f1c0
bool CheckforNewPackage_Priv(AIProcess *process, Actor *apActor, bool abFlag) {
  float hour = FUN_140d1dae0(DAT_1458d0ac0);
  TESPackage *old = process->CurrentPackage.pPackage;
  if (!abFlag && FUN_140d828a0(apActor))
    return false;
  bool changed = true;
  ActorPackage *running = process->CurrentPackage.pPackage ? &process->CurrentPackage : 0;
  bool continuing =
      running ? (static_cast<unsigned char>(running->iModifiedPackageFlag >> 9) & 1) != 0
              : false;
  if ((apActor->uiFlags & 1) &&
      ((*reinterpret_cast<ActorMethods **>(apActor))->GetCurrentScene(apActor) || (old && old->type == 28)))
    changed = false;
  else if (FUN_140e3b050(process) && old == FUN_140e3b050(process) &&
           !(process->ucLowProcessFlags & 2) && FUN_140e2a970(process) != kProcedure55)
    changed = false;
  else {
    if (process->CurrentPackage.pPackage)
      FUN_140717c90(process->CurrentPackage.pPackage);
    if (!old) {
      changed = true;
      FUN_140e2d660(process, apActor);
      old = process->CurrentPackage.pPackage;
      if (!old)
        changed = false;
      clearTarget(process);
      process->ucLowProcessFlags &= ~1;
    } else {
      if (old->schedule.duration && old->testFlag(2)) {
        changed = false;
        bool timedType = false;
        bool canAdvance = (apActor->pCurrentProcess->ucLowProcessFlags & 2) ||
                          procedure(process, old) == kProcedure55;
        if (!canAdvance) {
          switch (old->type) {
          case 3:
          case 4:
          case 5:
          case 12:
            timedType = true;
            canAdvance = true;
            break;
          }
        }
        if (canAdvance && !abFlag) {
          float end;
          if (old->schedule.hour == -1)
            end = process->CurrentPackage.fPackageStartTime +
                  old->schedule.duration * (1.0f / 60.0f);
          else {
            int duration = old->schedule.duration;
            end = FUN_140728f00(&old->schedule) + duration * (1.0f / 60.0f);
          }
          if (end > 23.0f)
            end -= 23.0f;
          else if (FUN_140728f00(&old->schedule) > hour)
            changed = true;
          if (hour >= end)
            changed = true;
          if (timedType)
            rememberRunOnce(apActor, old);
        }
      } else if (old->testFlag(2) &&
                 (!FUN_140153cc0(old) || FUN_140db86e0(apActor))) {
        if ((apActor->pCurrentProcess->ucLowProcessFlags & 2) ||
            procedure(process, old) == kProcedure55) {
          rememberRunOnce(apActor, old);
          changed = true;
        } else {
          changed = false;
          // A blocked procedure skips rescheduling even on a forced check.
          goto finish;
        }
      } else if (old->testFlag(1) && !(apActor->m_uFlags[2] & 1)) {
        if (old->atLocation(apActor) || procedure(process, old) == kProcedure55) {
          if (procedure(process, old) == kProcedure55)
            rememberRunOnce(apActor, old);
          changed = true;
        }
      } else
        changed = true;
      if (changed || (abFlag && !FUN_140717da0(old))) {
        if (FUN_140717cf0(old)) {
          FUN_140d892e0(apActor, false);
          if (process->CurrentPackage.pPackage && old == process->CurrentPackage.pPackage) {
            FUN_140e77520(process, apActor);
            FUN_140e217d0(&process->CurrentPackage, *apActor);
          }
          old = process->CurrentPackage.pPackage;
        }
        if (!FUN_140e2d660(process, apActor))
          return false;
        if (old == process->CurrentPackage.pPackage ||
            (process->CurrentPackage.pPackage && FUN_14071c7d0(process->CurrentPackage.pPackage)))
          changed = false;
        else if (continuing &&
                 DAT_145aa4388->pParentCell == apActor->pParentCell) {
          if (FUN_140e2a740(process))
            FUN_140e3d0c0(process, true);
          FUN_140e2a5f0(process, old, apActor);
          return false;
        }
      }
    }
  }
  if (changed) {
    if (old && process->CurrentPackage.pPackage != old && FUN_140717c90(old))
      unlockDoors(apActor);
    if (process->CurrentPackage.pPackage && process->CurrentPackage.pPackage != old &&
        FUN_140717c60(process->CurrentPackage.pPackage))
      unlockDoors(apActor);
    ObjectRefHandle currentTarget;
    if (process->CurrentPackage.pPackage &&
        (old != process->CurrentPackage.pPackage ||
         !FUN_140d7f650(apActor, &currentTarget)->iBits) &&
        FUN_14071d690(process->CurrentPackage.pPackage, apActor) &&
        process->CurrentPackage.pPackage->type != 0) {
      TESObjectREFR *ref =
          FUN_14071d020(process->CurrentPackage.pPackage, apActor, false);
      ObjectRefHandle htarg;
      if (ref && !(ref->m_uiRefCount & 1023))
        htarg.iBits = DAT_1438cce04;
      else
        FUN_14000a8a0(&htarg, ref);
      if (process->pMiddleHigh) {
        ObjectRefHandle target = htarg;
        FUN_140e701e0(process, apActor, target);
      } else
        process->hTarget = htarg;
    }
    FUN_140d7f8b0(apActor);
    process->ucLowProcessFlags &= ~128;
    FUN_140daa230(apActor);
    FUN_140e3d0c0(process, false);
    clearTarget(process);
    TESPackage *runOnce = FUN_140e72bb0(process);
    if (runOnce && runOnce->type != 26 && runOnce->type != 39)
      FUN_140e72c50(process, *apActor);
    process->ucLowProcessFlags &= ~67;
    FUN_140e77520(process, apActor);
    ObjectListNode &list = process->ObjectList;
    while (list.m_pkNext || list.m_item) {
      ObjectstoAcquire *item = list.m_item;
      if (item) {
        // Release the acquisition records before unlinking the list node.
        item->~ObjectstoAcquire();
        ObjectstoAcquire::operator delete(item);
        removeItem(&process->ObjectList, item);
      }
    }
    FUN_140daa180(apActor);
    FUN_140e438f0(process, apActor, process->CurrentPackage.pPackage);
    process->ucLowProcessFlags &= ~32;
  }
finish:
  return changed;
}
