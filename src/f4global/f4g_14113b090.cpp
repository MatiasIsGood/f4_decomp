#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_CTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

#include "MemoryManager.h"
#include "Actor.h"
#include "AITimer.h"

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  void Release(T *p) {
    if (p)
      p->DecRefCount();
  }
  ~NiPointer() { Release(ptr); }
  NiPointer &operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle() {
    handle.iBits = (ptr ? DAT_1438cce04 : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      FUN_140023870(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatBlackboard;
class CombatGroup;
class CombatThreatMap;
class BGSEncounterZone;
class Pathing;

struct RACE_DATA {
  char attributes[0x20];
  int iFlags;
};
class TESRace {
public:
  char components[0x180];
  RACE_DATA Data;
};
inline bool IsFlagSet(unsigned flags, unsigned bit) { return ((flags >> bit) & 1) != 0; }

class BGSWorldLocation {
public:
  NiPoint3 Point;
  TESForm *pSpace;
  BGSWorldLocation() {}
  explicit BGSWorldLocation(const NiPoint3 &point) : Point(point), pSpace(0) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class DoorTeleportData {
public:
  TESObjectCELL *pTransitionCell;
  RefHandle hLinkedDoor;
  RefHandle GetLinkedDoor() const { return hLinkedDoor; }
};
extern TESForm *FUN_14040f1d0(const TESObjectREFR *);
// GetWorldLocation receives its return buffer after the door pointer.
extern BGSWorldLocation &FUN_14040bcb0(const TESObjectREFR *, BGSWorldLocation &);
extern DoorTeleportData *FUN_14047fc20(TESObjectREFR const *self);
extern BGSEncounterZone *FUN_14047f420(TESObjectREFR const *self);
extern void FUN_1400e0160(DoorTeleportData *self, BGSWorldLocation &arOutTeleportWorld);

extern float FUN_141b12ec0();
extern float FUN_140d864d0(Actor const *self);
// The speed selector is passed as a 32-bit integer.
extern float FUN_1411dac00(Actor *apActor, int aeSpeed);
extern bool FUN_1410b7960(Actor *apActor, BGSEncounterZone *apDestinationZone);
extern bool FUN_140d719e0(Actor const *self);
extern Actor *FUN_141029c70(CombatGroup const *self, BGSWorldLocation const &arWorldLoc, float afRadius,
                            bool abDetectedOnly);
extern float FUN_1410b6a90(TESObjectREFR const *apRef1, TESObjectREFR const *apRef2);
// The handle copy travels by address in the second argument.
extern bool FUN_1410a90d0(CombatThreatMap const *self, const ActorHandle &ahActor, NiPoint3 const &arLocation,
                          float afRadius, float afStartTime);

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char groupState[0x10];
  CombatBlackboard *pCombatBlackboard;
  char blackboardState[8];
  ActorHandle hAttacker, hTarget;
  char behaviorState[0x108];
  NiPointer<Actor> spCachedAttacker;
  NiPointer<Actor> spCachedTarget;
};
extern bool FUN_1408a1120(CombatController const *self, BGSWorldLocation const &arWorldLoc, float afRadius);
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
extern void FUN_1410c7fd0(CombatBehaviorThread *self, bool abFailed);
extern void FUN_1410c7be0(CombatBehaviorThread *self);

inline CombatController *CurrentController() { return DAT_146a8c8f0->pController->pCombatController; }
struct DoorTimeTuple {
  TESObjectREFR *pRef;
  float fTime;
};
extern char DAT_145ad94e0;
// The blackboard fills the tuple through a hidden second argument.
extern DoorTimeTuple &FUN_141142560(CombatBlackboard const *self, DoorTimeTuple &out, const void *arKey);

struct BSTObjectArenaScrapAllocBase {
  void *pAllocator;
  void FUN_141b13830();
  BSTObjectArenaScrapAllocBase() { FUN_141b13830(); }
};
template <class T> struct DoorArena {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const { return entry != other.entry; }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  BSTObjectArenaScrapAllocBase allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  DoorArena() : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0), count(0) {}
  ~DoorArena() { FUN_1402394e0(); }
  void FUN_1402394e0();
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const { return read == write ? end() : Iterator(head ? read : 0, head); }
};
// DoorArena models the 32-entry chunks and the return queue passed as the fifth argument.
extern unsigned int FUN_14076b7b0(Pathing *self, TESForm *apSpace, NiPoint3 const &arLocation, float afRadius,
                                  DoorArena<TESObjectREFR *> &arRetDoors);
extern Pathing *DAT_1458cd038;

template <class T> class CombatFlagsT {
public:
  T flags;
  CombatFlagsT(const T &value) : flags(value) {}
};

struct PathState {
  char pathData[0xba];
  unsigned short pathFlags;
  char movementData[0x20];
  unsigned char movementFlags;
};
class CombatPath : public NiRefObject {
public:
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void Start();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual PathState *GetState();
};
extern CombatPath *FUN_1411f79d0(Actor *apActor, BGSWorldLocation const &arDestination, float afRadius,
                                 CombatFlagsT<__int64> aParameters);
extern void FUN_14113a900(CombatPath *apPath, float afCost);

struct CommandFlag {
  unsigned flags;
  explicit CommandFlag(unsigned value) : flags(value) {}
};
struct CommandOptions {
  unsigned flags;
  CommandOptions(const CommandFlag &flag) : flags(flag.flags) {}
};

class CombatDisableAimController : public NiRefObject {
public:
  enum PRIORITY { FleePriority = 5 };
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void Update();
  char command[0x24];
  unsigned Flags;
  AITimer UpdateTimer;
  bool IsClear(unsigned bit) const { return ((~(Flags >> bit)) & 1) != 0; }
  // The constructor takes the current controller as an opaque pointer.
  CombatDisableAimController(void *, unsigned, CommandOptions);
  // Allocation failure skips the constructor.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
extern float DAT_143722c88, DAT_143722d90, DAT_143722ca0, DAT_145ac7a08, DAT_143722cb8;
extern bool DAT_1437cbf98;
extern CombatThreatMap *DAT_1458d3478;
extern const float DAT_142c48d68, DAT_142d79a04;

inline bool RandomChance(float afChance) { return !(FUN_141b12ec0() > afChance); }

class CombatBehaviorFleeBase {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatDisableAimController> spAim;
};
class CombatBehaviorFleeThroughDoor : public CombatBehaviorFleeBase {
public:
  void Enter();
};

// src: PC_PDB_2019 0x14113b090
void CombatBehaviorFleeThroughDoor::Enter() {
  CombatController *state = CurrentController();
  ActorRef spattacker(ActorSource(state->spCachedAttacker.ptr, ActorHandle(state->hAttacker)));
  state = CurrentController();
  ActorRef sptarget(ActorSource(state->spCachedTarget.ptr, ActorHandle(state->hTarget)));
  if (!IsFlagSet(spattacker.actor->pRace->Data.iFlags, 20) && RandomChance(DAT_143722c88) &&
      FUN_14040f1d0(sptarget.actor) == FUN_14040f1d0(spattacker.actor)) {
    CombatController *pController = CurrentController();
    float fRadius = FUN_140d864d0(spattacker.actor);
    float fSpeed = FUN_1411dac00(spattacker.actor, 5);
    DoorTimeTuple lastFleeDoorData;
    FUN_141142560(pController->pCombatBlackboard, lastFleeDoorData, &DAT_145ad94e0);
    TESObjectREFR *pClosestDoor = 0;
    float fMaxDistance = DAT_143722ca0;
    float fClosestDistanceSq = fMaxDistance * fMaxDistance;
    TESObjectREFR *pLastDoor =
        DAT_143722d90 > DAT_145ac7a08 - lastFleeDoorData.fTime ? lastFleeDoorData.pRef : 0;
    BGSWorldLocation closestDoorTeleportWorldLoc(NiPoint3::ZERO);
    DoorArena<TESObjectREFR *> doorArray;
    Pathing *pPathing = DAT_1458cd038;
    FUN_14076b7b0(pPathing, FUN_14040f1d0(spattacker.actor), spattacker.actor->data.Location, fMaxDistance,
                  doorArray);
    for (TESObjectREFR *const &rpDoor : doorArray) {
      TESObjectREFR *pDoor = rpDoor;
      if (pDoor && !IsFlagSet(pDoor->iFormFlags, 11) && !IsFlagSet(pDoor->iFormFlags, 5) &&
          pDoor != pLastDoor) {
        DoorTeleportData *pTeleport = FUN_14047fc20(pDoor);
        NiPointer<TESObjectREFR> splinkedDoor;
        FUN_14000ac90(pTeleport->GetLinkedDoor(), splinkedDoor);
        TESObjectREFR *pLinked = splinkedDoor.ptr;
        if (!pLinked || pLinked == pLastDoor || IsFlagSet(pLinked->iFormFlags, 11) ||
            IsFlagSet(pLinked->iFormFlags, 5))
          continue;
        if (DAT_1437cbf98 && !FUN_1410b7960(spattacker.actor, FUN_14047f420(pLinked)))
          continue;
        BGSWorldLocation doorWorldLocation;
        FUN_14040bcb0(pDoor, doorWorldLocation);
        if (!FUN_1408a1120(pController, doorWorldLocation, 0.0f))
          continue;
        BGSWorldLocation teleportWorldLoc(NiPoint3::ZERO);
        FUN_1400e0160(pTeleport, teleportWorldLoc);
        if (!FUN_1408a1120(pController, teleportWorldLoc, 0.0f))
          continue;
        if (FUN_141029c70(pController->pCombatGroup, doorWorldLocation, DAT_143722cb8, false))
          continue;
        float fDistanceSq = FUN_1410b6a90(spattacker.actor, pDoor);
        if (FUN_1410a90d0(DAT_1458d3478, ActorHandle(CurrentController()->hAttacker), doorWorldLocation.Point,
                          fRadius, sqrtf(fDistanceSq) / fSpeed))
          continue;
        if (fDistanceSq < fClosestDistanceSq) {
          fClosestDistanceSq = fDistanceSq;
          pClosestDoor = pDoor;
          closestDoorTeleportWorldLoc = teleportWorldLoc;
        }
      }
    }
    if (pClosestDoor) {
      spPath = FUN_1411f79d0(spattacker.actor, closestDoorTeleportWorldLoc, DAT_142d79a04, 7);
      CombatPath *pPath = spPath.ptr;
      bool walk = FUN_140d719e0(spattacker.actor);
      PathState *movement = pPath->GetState();
      if (walk)
        movement->movementFlags |= 2;
      else
        movement->movementFlags &= ~2;
      FUN_14113a900(spPath.ptr, DAT_142c48d68);
      spPath.ptr->Start();
      spAim = new CombatDisableAimController(CurrentController(), CombatDisableAimController::FleePriority,
                                             CommandFlag(0));
      CombatDisableAimController *aim = spAim.ptr;
      if (DAT_145ac7a08 - aim->UpdateTimer.fStartTime >= aim->UpdateTimer.fTargetTime && aim->IsClear(1))
        aim->Update();
    }
  }
  if (!spPath.ptr) {
    CombatBehaviorThread *pThread = DAT_146a8c8f0;
    FUN_1410c7fd0(pThread, true);
    FUN_1410c7be0(pThread);
  }
}
