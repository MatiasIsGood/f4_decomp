// src/f4staging/f4blk_1410e0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1410e15f0
namespace f4m_1410e15f0 {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class TESObjectREFR {
public:
  char objectData[0x20];
  HandleBase handle;
};
class Actor : public TESObjectREFR {
public:
  bool IsMovementAnimationDriven() const;
};

extern bool FUN_140023870(const unsigned &, Actor *&);

struct CombatController {
  char behaviorState[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      FUN_140023870(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

extern void FUN_142488da0(void *);
extern void FUN_1424891c0(void *);
class BSPathingLocation {
public:
  NiPoint3 Location;
  const void *pNavMesh;
  const void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation() { FUN_142488da0(this); }
  ~BSPathingLocation() { FUN_1424891c0(this); }
};

class CombatUtilities {
public:
  static bool IsTargetIncapacitated(Actor *apTarget);
  static float CalculateDistanceSquared(const TESObjectREFR *apRef, const NiPoint3 &arLocation);
};

struct CombatPath {
  virtual ~CombatPath();
  virtual void DeleteThis();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Update();
  virtual void Start();
  virtual void Resume();
  virtual void Slot8();
  virtual bool GetEndLocation(BSPathingLocation &arLocation);
  long refCount;
  unsigned handleFlags, hActor, eState, eLastState;
  bool Running() const { return eState >= 1 && eState <= 4; }
};
class CombatAimController;

extern float DAT_143723258;

class CombatBehaviorAvoidThreatBase {
public:
  CombatPath *spPath;
  CombatPath *spInterruptedPath;
protected:
  void RestartInterruptedPath(const NiPoint3 &arStartLocation);
};
class CombatBehaviorEvadeThreat : public CombatBehaviorAvoidThreatBase {
public:
  CombatAimController *spAimController;
  void Update();
};

// src: PC_PDB_2019 0x1410e15f0
void CombatBehaviorEvadeThreat::Update() {
  CombatController *pController = DAT_146a8c8f0->pController->pCombatController;
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  Actor *retained = spattacker.held;
  Actor *pAttacker = spattacker.actor;
  if (CombatUtilities::IsTargetIncapacitated(pAttacker)) {
    CombatBehaviorThread *pThread = DAT_146a8c8f0;
    pThread->SetFailed(true);
    pThread->Ascend();
  } else {
    spPath->Update();
    BSPathingLocation destination;
    if (spPath->eState == 6) {
      CombatBehaviorThread *pThread = DAT_146a8c8f0;
      pThread->SetFailed(true);
      pThread->Ascend();
    } else if (spPath->Running()) {
      if (!pAttacker->IsMovementAnimationDriven() && spPath->GetEndLocation(destination)) {
        float fDistance = DAT_143723258;
        if (!(CombatUtilities::CalculateDistanceSquared(pAttacker, destination.Location) >= fDistance * fDistance)) {
          RestartInterruptedPath(destination.Location);
          DAT_146a8c8f0->Ascend();
        }
      }
    } else {
      DAT_146a8c8f0->Ascend();
    }
  }
  if (retained)
    retained->handle.release();
}
}   // namespace f4m_1410e15f0
