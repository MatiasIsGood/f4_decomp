// src/f4staging/f4blk_140e50000_e_f5_mnipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>

// @f4 0x140e5e190
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140e5e190 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class TESObjectREFR;
class Actor;
namespace RE {
__forceinline void free(void *memory) {
  MemoryManager::Instance().Deallocate(memory, false);
}
} // namespace RE
class ExtraDataList;
class Crime;
class AIProcess;
class ProcessLists;
struct IMovementState {
  struct Methods {
    void *movementMethods[34];
    void (*SetWeaponState)(IMovementState *, unsigned);
  } *methods;
};
struct TESFaction {
  char factionData[0xd0];
  TESObjectREFR *pMerchantContainer;
};
template <unsigned, unsigned> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  explicit BSPointerHandle(unsigned v) { value = v; }
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &other) { value = other.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class BSHandleRefObject : public NiRefObject {
public:
  void ReleaseHandleRef() {
    unsigned count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct OBJ_REFR {
  NiPoint3A Angle, Location;
  TESBoundObject *pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  ObjectHandle GetHandle();
  char eventState[0xc0 - 0x30];
  OBJ_REFR data;
  char inventory[0x100 - 0xf0];
  ExtraDataList *spExtraList;
};
class Actor : public TESObjectREFR {
public:
  bool RequestRotate(NiPoint3, float);
  ActorHandle GetActorHandle();
  struct Methods {
    void *actorMethods[249];
    void (*GetUp)(Actor *);
  };
  char magicTarget[0x128 - 0x110];
  IMovementState movement;
  char movementData[0x2d0 - 0x130];
  unsigned m_uFlags;
  char actorProcesses[0x330 - 0x2d4];
  TESFaction *pVendorFaction;
  char dialogueData[0x37c - 0x338];
  unsigned hDialogueItemTarget;
  void GetUp() { (*reinterpret_cast<Methods **>(this))->GetUp(this); }
};
class TESPackage : public TESForm {
public:
  struct Methods {
    void *packageMethods[76];
    bool (*InLocation)(TESPackage *, Actor *, bool);
  };
  unsigned packageFlags;
  unsigned char type;
  bool InLocation(Actor *actor) {
    return (*reinterpret_cast<Methods **>(this))
        ->InLocation(this, actor, false);
  }
};
class Crime {
public:
  unsigned id, ecrime;
  char details[0x74 - 8];
  bool bProcessed;
  ~Crime();
  void AddtoActorKnowList(ActorHandle);
  static void operator delete(void *p) { RE::free(p); }
};
typedef BSSimpleList<Crime *> CrimeList;

extern void FUN_1400aa840(CrimeList *);
struct HighProcessData {
  char packages[0x2cc];
  float fTakeBackTimer;
  char movement[0x344 - 0x2d0];
  float fDistanceSqFromPlayer;
  char proximity[0x3dc - 0x348];
  float idleTimer;
  char idleData[0x578 - 0x3e0];
  bool dialogueIdle;
};
class AIProcess {
  void *pMiddleLow;
  void *pMiddleHigh;
  HighProcessData *pHigh;
  char targetData[0xbc - 0x18];
  ObjectHandle hTarget;

public:
  void SetTarget(Actor *, ObjectHandle);

private:
  void ProcessTakeBackItem_High(Actor *apActor);
};
template <class T> class NiPointer {
public:
  T *ptr;
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->ReleaseHandleRef();
    }
  }
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->ReleaseHandleRef();
  }
};
extern Actor *DAT_145aa4388;
extern unsigned DAT_145aa4390, DAT_1438cce04;
extern float DAT_145b5b6d0;
extern float DAT_14371ba80, DAT_14371b1b0;
extern ProcessLists *DAT_1458cee98;
extern TESPackage *FUN_140e2a710(AIProcess *);
extern bool FUN_140d79b00(Actor *, bool);

extern CrimeList *FUN_14008b7d0(ExtraDataList *);

extern bool FUN_140dfed60(Actor *, Actor *, Actor *);
extern void FUN_140e2ad80(AIProcess *, Actor *, bool, bool, int, bool);
extern bool FUN_140e2a210(const AIProcess *);
extern bool FUN_140d73430(const Actor *, TESObjectREFR *);

class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *);
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->m_uiRefCount) >> 11) !=
              index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};
extern bool FUN_140e358c0(AIProcess *, Actor &, bool, bool);
extern bool FUN_1424cbac0(const IMovementState *);
extern void FUN_140e2a1f0(AIProcess *, bool);
extern bool FUN_140e352d0(AIProcess *, Actor &, int, TESBoundObject *,
                          TESObjectREFR *);
extern void FUN_1403fa2b0(TESObjectREFR *, TESObjectREFR *);
extern void FUN_140f0abb0(ProcessLists *, Crime *);
extern TESPackage *FUN_14008b6a0(const ExtraDataList *);
extern void FUN_140e2a9e0(AIProcess *, Actor *, bool, int, bool);
extern void FUN_140e2a800(AIProcess *, Actor *, int);

inline ActorHandle GetDialogueHandle(Actor *player) {
  if (player && !(player->m_uiRefCount & 0x3ff))
    return ActorHandle(DAT_1438cce04);
  return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(
      player);
}
// src: PC_PDB_2019 0x140e5e190
void AIProcess::ProcessTakeBackItem_High(Actor *apActor) {
  TESPackage *package = FUN_140e2a710(this);
  if (FUN_140d79b00(apActor, true))
    apActor->GetUp();
  NiPointer<TESObjectREFR> sptarget;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(hTarget,
                                                                  sptarget);
  Actor *target = 0;
  if (sptarget.ptr) {
    target = sptarget.ptr->cFormType == 0x41
                 ? static_cast<Actor *>(sptarget.ptr)
                 : 0;
  } else {
    SetTarget(apActor, ObjectHandle(DAT_145aa4390));
    BSPointerHandleManagerInterface<TESObjectREFR,
                                    HandleManager>::GetSmartPointer(hTarget,
                                                                    sptarget);
  }
  if (!target)
    target = DAT_145aa4388;
  if (pHigh->fTakeBackTimer == -1.0f)
    pHigh->fTakeBackTimer = DAT_14371ba80;
  else
    pHigh->fTakeBackTimer -= DAT_145b5b6d0;
  if (pHigh->fTakeBackTimer <= 0) {
    for (CrimeList *list = FUN_14008b7d0(apActor->spExtraList);
         list && list->m_item; list = list->m_pkNext) {
      Crime *crime = list->m_item;
      if (crime->ecrime <= 1) {
        crime->AddtoActorKnowList(apActor->GetActorHandle());
        crime->bProcessed = true;
        FUN_140dfed60(apActor, target, 0);
        break;
      }
    }
  } else if (package && !package->InLocation(apActor)) {
    if (pHigh->fDistanceSqFromPlayer > 250000.0f)
      FUN_140e2ad80(this, apActor, false, false, 0x81, false);
    else
      FUN_140e2ad80(this, apActor, false, false, 0x41, false);
  } else if (!FUN_140e2a210(this) && !FUN_140d73430(apActor, DAT_145aa4388)) {
    apActor->RequestRotate(DAT_145aa4388->data.Location, FLT_MIN);
  } else if (!FUN_140e2a210(this)) {
    apActor->movement.methods->SetWeaponState(&apActor->movement, 4);
    Actor *player = DAT_145aa4388;
    ActorHandle handle = GetDialogueHandle(player);
    apActor->hDialogueItemTarget = handle.value;
    pHigh->dialogueIdle = true;
    FUN_140e358c0(this, *apActor, false, true);
    if (!FUN_1424cbac0(&apActor->movement)) {
      FUN_140e2a1f0(this, true);
      FUN_140e352d0(this, *apActor, 43, DAT_145aa4388->data.pObjectReference,
                    DAT_145aa4388);
      CrimeList *list = FUN_14008b7d0(apActor->spExtraList);
      while (list && list->m_item) {
        Crime *crime = list->m_item;
        if (crime->ecrime <= 1) {
          TESObjectREFR *container =
              apActor->pVendorFaction
                  ? apActor->pVendorFaction->pMerchantContainer
                  : apActor;
          if (!container)
            container = apActor;
          FUN_1403fa2b0(target, container);
          if (pHigh)
            pHigh->idleTimer = DAT_14371b1b0;
          if (list->m_pkNext || list->m_item) {
            CrimeList *current = list;
            CrimeList *previous = current;
            while (current) {
              if (current->m_item == crime) {
                if (current == list) {
                  if (list->m_pkNext) {
                    CrimeList *next = list->m_pkNext;
                    list->m_pkNext = next->m_pkNext;
                    list->m_item = next->m_item;

                    next->m_pkNext = 0;
                    FUN_1400aa840(next);
                    RE::free(next);

                  } else
                    list->m_item = 0;
                } else {
                  previous->m_pkNext = current->m_pkNext;

                  current->m_pkNext = 0;
                  FUN_1400aa840(current);
                  RE::free(current);
                }
                break;
              }
              previous = current;
              current = current->m_pkNext;
            }
          }
          FUN_140f0abb0(DAT_1458cee98, crime);
          delete crime;
          list = FUN_14008b7d0(apActor->spExtraList);
        } else
          list = list->m_pkNext;
      }
      apActor->m_uFlags &= ~0x8000u;
    }
  } else {
    TESPackage *extra = FUN_14008b6a0(apActor->spExtraList);
    if (extra && extra->type == 4) {
      SetTarget(apActor, target->GetHandle());
      FUN_140e2a9e0(this, apActor, false, -1, false);
    } else
      FUN_140e2a800(this, apActor, 1);
  }
}
}   // namespace f4m_140e5e190
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
