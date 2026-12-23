// src/f4staging/f4blk_141010000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141011200
namespace f4m_141011200 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  float dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
};
struct CombatRange {
  float fMinRange, fMaxRange;
};
struct CombatCoverEdge {
  char hEdgeAndVertices[0x30];
  NiPoint3 Normal, EdgeVector;
  float fLength;
  unsigned uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};
struct CombatFlags {
  unsigned flags;
  bool Test(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct CombatCoverLocation {
  char refData[16];
  CombatCoverEdge CoverEdge;
  char CoverEdgeSegment[0x80 - 16 - sizeof(CombatCoverEdge)];
  NiPoint3 CoverLocation, AttackLocation, ThreatLocation;
  unsigned hActor, eActorStance;
  CombatFlags Flags;
  const NiPoint3 &position() const {
    return eActorStance >= 2 && eActorStance <= 5 ? AttackLocation
                                                  : CoverLocation;
  }
};
struct HandleBase {
  virtual ~HandleBase();
  virtual void DeleteThis();
  long count;
  void Release() {
    long remaining = _InterlockedDecrement(&count);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class Actor;
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned a) : value(a) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
};
extern const ActorHandle DAT_1438cce04;
struct CombatState {
  char targetState[0x22];
  bool bTargetKnown, bTargetSuspected;
};
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  char targets[0x1c];
  ActorHandle hTarget;
  char cache[0x110];
  Actor *spCachedTarget;
};
struct MovementState {
  struct Methods {
    void *entries[16];
    float (*GetEyeHeight)(MovementState *);
  } *methods;
};
class TESObjectREFR {
public:
  char form[0x20];
  HandleBase handle;
};
class Actor : public TESObjectREFR {
public:
  char refState[0x128 - sizeof(TESObjectREFR)];
  MovementState movement;
  char actorState[0x328 - 0x130];
  CombatController *pCombatController;
};
extern bool FUN_14100cc40(const CombatCoverEdge &);
extern bool FUN_140023870(const ActorHandle &, Actor *&);
extern void FUN_1410b2710(TESObjectREFR *, float, NiPoint3 &);
extern const NiPoint3 &FUN_14108d7a0(const CombatState *);
extern bool FUN_140dab700(const Actor *, const NiPoint3 &, float);
extern bool FUN_1410114e0(const Actor *, const CombatCoverLocation *,
                          const NiPoint3 &);
extern float DAT_145ad7494;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(const ActorHandle &h, Actor *a)
      : direct(a), handle(a ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  Actor *held, *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle.value) {
      FUN_140023870(source.handle, held);
      actor = held;
    } else
      actor = source.direct;
  }
};
namespace CombatCoverActorUtilities {
// src: PC_PDB_2019 0x141011200
bool CheckCoverLocation(const Actor *apActor,
                        const CombatCoverLocation *apCoverLocation,
                        const CombatRange &arCoverRange) {
  bool valid = true;
  if (!apCoverLocation->Flags.Test(12) || apCoverLocation->Flags.Test(15) ||
      (apCoverLocation->Flags.Test(9) &&
       !FUN_14100cc40(apCoverLocation->CoverEdge)))
    valid = false;
  else {

    CombatController *controller = apActor->pCombatController;
    if (controller && controller->pCombatState->bTargetSuspected) {
      ActorRef sptarget(ActorSource(ActorHandle(controller->hTarget),
                                    controller->spCachedTarget));
      Actor *owned = sptarget.held;
      Actor *target = sptarget.actor;
      if (target) {
        NiPoint3 targetAnticipatedLocation;
        if (apActor->pCombatController->pCombatState->bTargetKnown)
          FUN_1410b2710(target, 0.5f, targetAnticipatedLocation);
        else
          targetAnticipatedLocation =
              FUN_14108d7a0(apActor->pCombatController->pCombatState);
        NiPoint3 delta =
            targetAnticipatedLocation - apCoverLocation->position();
        float distance = delta.dot(delta);
        if (!(distance >= arCoverRange.fMinRange * arCoverRange.fMinRange &&
              distance <= arCoverRange.fMaxRange * arCoverRange.fMaxRange))
          valid = false;
        if (valid && (targetAnticipatedLocation - apCoverLocation->position())
                             .dot(apCoverLocation->CoverEdge.Normal) > 0.0f)
          valid = false;
        if (valid && (!apCoverLocation->Flags.Test(13) ||
                      FUN_140dab700(target, apCoverLocation->position(),
                                    DAT_145ad7494))) {
          float height =
              target->movement.methods->GetEyeHeight(&target->movement);
          if (!FUN_1410114e0(apActor, apCoverLocation,
                             targetAnticipatedLocation +
                                 NiPoint3(0, 0, height)))
            valid = false;
        }
      }
      if (owned)
        owned->handle.Release();
    }
  }
  return valid;
}
} // namespace CombatCoverActorUtilities
}   // namespace f4m_141011200
