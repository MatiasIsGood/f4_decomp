// src/f4staging/f4blk_141100000_8_f5_mbsscraparray-bstarray-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiPointer.h"
#include "AITimer.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <math.h>

// @f4 0x141108f80
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141108f80 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<Actor*>(entry.pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class BGSWorldLocation {
public:
  NiPoint3 Point;
  TESForm *pSpace;
};
struct CombatPathFlag {
  __int64 iFlags;
  CombatPathFlag(__int64 f) : iFlags(f) {}
};
template <class T> class CombatFlagsT {
public:
  T Flags;
  template <class F> CombatFlagsT(const F &f) : Flags(f.iFlags) {}
};
// The location result follows the reference in the second argument register.
extern BGSWorldLocation* FUN_14040bcb0(const TESObjectREFR*, BGSWorldLocation*);

class CombatActor {
public:
  ActorHandle hActor;
  float fWeightedDPS;
  float fCombatStrength;
  CombatFlagsT<int> Flags;
};
class CombatCluster;
class CombatMember : public CombatActor {
public:
  NiPointer<CombatCluster> spCluster;
};
class CombatGroup {
public:
  char groupData[0x20];
  BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
  const CombatMember& GetMember(unsigned index) const {
    return static_cast<const CombatMember*>(MemberArray.data)[index];
  }
};
struct CombatState {
  char state[0x27];
  bool bTarget360LOS;
};
struct CombatInventory {
  char combatRanges[0x1b0];
  float fMaxRange;
  char styleData[0x28];
  float fDetectionRange;
};
class CombatController {
public:
  char controllerData[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char controllerComponents[0x10];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  NiPointer<Actor> spCachedAttacker, spCachedTarget;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *cached, const ActorHandle &fallback) : direct(cached) {
    handle.iBits = (cached ? DAT_1438cce04 : fallback).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      FUN_140023870(source.handle, held);
      actor = held;
    } else {
      actor = source.direct;
    }
  }
  explicit ActorRef(ActorHandle handle) {
    FUN_140023740(handle, held);
    actor = held;
  }
};

class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(class BGSSaveGameBuffer *) const;
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
};


template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  ~BSScrapArray() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
};
typedef BSScrapArray<BSTTuple<BGSWorldLocation, float> > AllyLocations;

extern float FUN_140d864d0(const Actor *);
// The speed selector is a 32-bit argument.
extern float FUN_1411dac00(Actor *, int);
extern bool FUN_1408a1120(const CombatController *, const BGSWorldLocation &,
                          float);
extern float FUN_140390da0(const BGSWorldLocation *, const BGSWorldLocation &);
extern float FUN_1410b6b00(const BGSWorldLocation &, const BGSWorldLocation &);
// The priority selector is passed as a 32-bit integer.
extern bool FUN_140daa4c0(Actor *, Actor *, int);
class CombatThreatMap;
extern CombatThreatMap *DAT_1458d3478;
// The by-value handle is passed through a temporary address.
extern bool FUN_1410a90d0(const CombatThreatMap *, const ActorHandle&,
                          const NiPoint3 &, float, float);
extern unsigned FUN_14110a530(AllyLocations *, BGSWorldLocation, float);
extern CombatPath *FUN_1411f7bd0(Actor *, const AllyLocations &,
                                 CombatFlagsT<__int64>);
extern void FUN_1410c7fd0(CombatBehaviorThread *, bool);
extern void FUN_1410c7be0(CombatBehaviorThread *);
extern float DAT_1437228c8, DAT_1437228e0, DAT_1437228f8, DAT_143722910,
    DAT_145ac7a08;
class CombatBehaviorFindAllyAttackLocation {
public:
  NiPointer<CombatPath> spPath;
  AITimer CheckLOSTimer;
  void Enter();
};
static inline CombatController *GetController() {
  return DAT_146a8c8f0->pController->pCombatController;
}

// src: PC_PDB_2019 0x141108f80
void CombatBehaviorFindAllyAttackLocation::Enter() {
  CombatController *controller = GetController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandle(controller->hAttacker)));
  controller = GetController();
  ActorRef sptarget(ActorSource(controller->spCachedTarget, ActorHandle(controller->hTarget)));
  AllyLocations allyLocationArray;
  controller = GetController();
  CombatGroup *group = controller->pCombatGroup;
  if (!controller->pCombatState->bTarget360LOS &&
      group->MemberArray.size > 1) {
    float detectionRange = controller->pCombatInventory->fDetectionRange;
    float maxRange = controller->pCombatInventory->fMaxRange;
    if (maxRange >= detectionRange)
      maxRange = detectionRange;
    float radius = FUN_140d864d0(spattacker.actor);
    float speed = FUN_1411dac00(spattacker.actor, 5);
    BGSWorldLocation attackerWorldLoc;
    FUN_14040bcb0(spattacker.actor, &attackerWorldLoc);
    BGSWorldLocation targetWorldLoc;
    FUN_14040bcb0(sptarget.actor, &targetWorldLoc);
    if (FUN_1408a1120(controller, targetWorldLoc, maxRange)) {
      for (unsigned i = 0; i < group->MemberArray.size; ++i) {
        ActorRef spmember(group->GetMember(i).hActor);
        Actor *member = spmember.actor;
        if (!member)
          continue;
        BGSWorldLocation memberWorldLoc;
        FUN_14040bcb0(member, &memberWorldLoc);
        float dist = FUN_140390da0(&attackerWorldLoc, memberWorldLoc);
        if (dist < DAT_1437228c8 * DAT_1437228c8 ||
            dist > DAT_1437228e0 * DAT_1437228e0 ||
            FUN_1410b6b00(memberWorldLoc, targetWorldLoc) > maxRange * maxRange)
          continue;
        if (!(member->pCombatController &&
              controller->pCombatState->bTarget360LOS) &&
            !FUN_140daa4c0(member, sptarget.actor, 1))
          continue;
        if (!FUN_1408a1120(GetController(), memberWorldLoc, 0))
          continue;
        if (FUN_1410a90d0(DAT_1458d3478,
                          ActorHandle(GetController()->hAttacker),
                          memberWorldLoc.Point, radius, sqrtf(dist) / speed))
          continue;
        float extraRadius = DAT_1437228f8;
        FUN_14110a530(&allyLocationArray, memberWorldLoc,
                      radius + FUN_140d864d0(member) + extraRadius);
      }
    }
  }
  if (allyLocationArray.size) {
    spPath =
        FUN_1411f7bd0(spattacker.actor, allyLocationArray, CombatPathFlag(5));
    spPath->Start();
    float interval = DAT_143722910;
    CheckLOSTimer.fStartTime = DAT_145ac7a08;
    CheckLOSTimer.fTargetTime = interval;
  } else {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    FUN_1410c7fd0(thread, true);
    FUN_1410c7be0(thread);
  }
}
}   // namespace f4m_141108f80
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
