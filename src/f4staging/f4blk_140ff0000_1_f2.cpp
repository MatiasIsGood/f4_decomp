// src/f4staging/f4blk_140ff0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <intrin.h>

// @f4 0x140ff1420
namespace f4m_140ff1420 {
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
  char formData[0x20];
  HandleBase handle;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x43c - sizeof(TESObjectREFR)];
  unsigned actorFlags;
};
extern bool FUN_140023870(const unsigned &, Actor *&);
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
  ActorSource() : direct(0), handle(0) {}
  ActorSource(const ActorSource &s) : direct(s.direct), handle(s.handle) {}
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

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) {
    this->x = x;
    this->z = z;
    this->y = y;
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class CombatTargetPtrProxy {
public:
  ActorSource attacker;
  TESObjectREFR *reference;
  unsigned referenceHandle;
};
class CombatTargetPtr {
public:
  TESObjectREFR *held, *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &);
  void release() {
    if (held)
      held->handle.release();
  }
};
struct CombatController {
  char controllerData[0x50];
  struct Inventory {
    char data[0x1bc];
    float reach;
  } *pInventory;
  char state[0x10];
  unsigned hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
struct CombatFlags {
  unsigned bits;
  bool test(unsigned bit) const { return ((bits >> bit) & 1) != 0; }
  void set(unsigned bit, bool value) {
    if (value)
      bits |= 1u << bit;
    else
      bits &= ~(1u << bit);
  }
};
extern float DAT_145ac7a08;
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  CombatFlags Flags;
  struct Timer {
    float startTime, targetTime;
    void Start(float time) {
      startTime = DAT_145ac7a08;
      targetTime = time;
    }
  } UpdateTimer;
  bool HasTargetLOS() const;
  CombatTargetPtrProxy GetTarget() const;
  ActorSource GetAttacker() const {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             ActorHandle(pCombatController->hAttacker))
               : ActorSource();
  }
};

extern float FUN_1410b6a90(TESObjectREFR const *, TESObjectREFR const *);
extern ActorHandle DAT_145aa4390;
extern float DAT_143722430, DAT_143722418, DAT_143722400, DAT_145ac7a08;
class CombatTrackTargetAimController : public CombatAimController {
public:
  virtual void Update();
  char trackingState[8];
};
class CombatMeleeAimController : public CombatTrackTargetAimController {
public:
  virtual void Update();
  float fMinDistance;
};
// src: PC_PDB_2019 0x140ff1420
void CombatMeleeAimController::Update() {
  Flags.set(0, false);
  eCurrentPriority = ePriority;
  if (HasTargetLOS()) {
    CombatTrackTargetAimController::Update();
    if (Flags.test(0) && !Flags.test(14)) {
      ActorRef spattacker(GetAttacker());
      Actor *attacker = spattacker.actor;
      Actor *held = spattacker.held;
      {
        CombatTargetPtr sptarget(GetTarget());
        float reach = pCombatController->pInventory->reach + fMinDistance;
        eCurrentPriority =
            (!((unsigned char)(attacker->actorFlags >> 20) & 1) &&
             FUN_1410b6a90(attacker, sptarget.ref) < reach * reach)
                ? 5
                : ePriority;
        if (sptarget.held) {
          sptarget.held->handle.release();
          held = spattacker.held;
        }
      }
      if (held)
        held->handle.release();
    }
  }
  float duration;
  if (eCurrentPriority == 5) {
    const ActorHandle target =
        hTarget ? ActorHandle(hTarget)
                : ActorHandle(pCombatController
                                  ? ActorHandle(pCombatController->hTarget)
                                  : ActorHandle(DAT_1438cce04));
    duration =
        target.value == DAT_145aa4390.value ? DAT_143722430 : DAT_143722418;
  } else
    duration = DAT_143722400;
  UpdateTimer.Start(duration);
}
}   // namespace f4m_140ff1420
