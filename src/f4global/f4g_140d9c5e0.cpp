#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "Setting.h"
extern "C" {
extern __declspec(align(16)) const int DAT_142d3f0a0[64];
}
#define HK_MASKTOCMP_F DAT_142d3f0a0
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <math.h>

#include "NiPoint3A.h"
#include "Actor.h"

// The movement interface returns a float through its sixth virtual slot.
struct MovementQueries {
  void *otherQueries[5];
  float (*DoGetMovementSpeed)(const IMovementState *);
};

class TESRace {
public:
  char raceData[0x1a0];
  unsigned flags;
  char raceStats[8];
  int size;
  bool test(unsigned bit) const {
    return static_cast<unsigned char>(flags >> bit) & 1;
  }
};
class bhkCharacterController;
// The size enum travels as a 32-bit integer.
extern float FUN_14065cf60(int aeSize);
extern bool FUN_140e23070(ActorState const *self, unsigned short asBits);
extern bool FUN_140d72930(Actor *self);
extern bool FUN_140d729f0(Actor *self);
namespace PowerArmor {
bool QActorInPowerArmor(const Actor &arActor);
}
extern void FUN_1424cb200(IMovementState const *self,
                          class NiPoint3 &arRetVector, bool abHeadingOnly);
extern float FUN_1424cb760(IMovementState const *self);
extern class bhkCharacterController *FUN_140e72d50(AIProcess *self);
extern void FUN_141d9a6c0(bhkCharacterController *self,
                          class NiPoint3A const &arVelocity, float afTime);
extern SettingT<GameSettingCollection> fWaterKnockdownVelocity;
extern "C" const float DAT_143792610;

// Actor::ApplyCurrent uses the actor as the receiver and takes delta time
// second. The shared Actor declaration lacks the method, so pass the receiver explicitly.
// src: PC_PDB_2019 0x140d9c5e0
bool ApplyCurrent(Actor &actor, float afDeltaTime, const hkVector4f &arLinVel,
                  const hkVector4f &) {
  float multiplier = FUN_14065cf60(actor.pRace ? actor.pRace->size : 1);
  float threshold = fWaterKnockdownVelocity.uValue.f;
  threshold *= multiplier;
  if (FUN_140e23070(&actor, 0x400) || FUN_140d72930(&actor) ||
      FUN_140d729f0(&actor) ||
      arLinVel.lengthSquared<3>().getReal() > threshold * threshold) {
    if ((actor.pRace->test(8) || !actor.pRace->test(6) || actor.pRace->test(7)) &&
        !PowerArmor::QActorInPowerArmor(actor)) {
      NiPoint3A velocity;
      NiPoint3 water;
      float &currentX = water.x;
      currentX = arLinVel.getComponent(0).getReal() * DAT_143792610;
      water.y = arLinVel.getComponent(1).getReal() * DAT_143792610;
      water.z = arLinVel.getComponent(2).getReal() * DAT_143792610;
      if (arLinVel.lengthSquared<3>().getReal() <= threshold * threshold) {
        NiPoint3 &curVelocityVector = velocity;
        FUN_1424cb200(&actor, curVelocityVector, true);
        const IMovementState *state = &actor;
        const MovementQueries *queries =
            *reinterpret_cast<const MovementQueries *const *>(state);
        float speed = queries->DoGetMovementSpeed(state);
        curVelocityVector *= speed;
        NiPoint3 total;
        total.x = currentX + curVelocityVector.x;
        total.y = water.y + curVelocityVector.y;
        total.z = water.z + curVelocityVector.z;
        float length = total.Length();
        if (length > 0) {
          float maxSpeed = FUN_1424cb760(&actor);
          if (length > maxSpeed) {
            float scale = maxSpeed / length;
            total.x *= scale;
            total.y *= scale;
            currentX = total.x - curVelocityVector.x;
            water.y = total.y - curVelocityVector.y;
          }
        }
      }
      velocity.x = currentX;
      velocity.y = water.y;
      velocity.z = water.z;
      FUN_141d9a6c0(actor.pCurrentProcess ? FUN_140e72d50(actor.pCurrentProcess) : 0,
                    velocity, afDeltaTime);
      return true;
    }
  }
  return false;
}
