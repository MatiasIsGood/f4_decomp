// src/f4staging/f4blk_141160000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1411656b0
namespace f4m_1411656b0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
  NiPoint3 operator+(const NiPoint3 &o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
  NiPoint3 operator-(const NiPoint3 &o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
  NiPoint3 &operator+=(const NiPoint3 &o) {
    x += o.x;
    y += o.y;
    z += o.z;
    return *this;
  }
  float SqrLength() const { return x * x + y * y + z * z; }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};
extern const NiPoint3 DAT_145c08da0;

__declspec(align(16)) class NiMatrix3 {
public:
  float entry[3][4];
  NiPoint3 operator*(const NiPoint3 &p) const {
    return NiPoint3(p.x * entry[0][0] + p.y * entry[1][0] + p.z * entry[2][0],
                    p.x * entry[0][1] + p.y * entry[1][1] + p.z * entry[2][1],
                    p.x * entry[0][2] + p.y * entry[1][2] + p.z * entry[2][2]);
  }
};

class TESForm;
class BGSWorldLocation {
public:
  BGSWorldLocation(const NiPoint3 &p, TESForm *s) : pos(p), pSpace(s) {}
  NiPoint3 pos;
  TESForm *pSpace;
};

class ActorState {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual float GetSpeed();
  unsigned flags;
  unsigned GetKnockState() const { return flags & 0xe000000; }
};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  NiMatrix3 &GetOrientation(NiMatrix3 &arRot) const;
  TESForm *GetSpace() const;
  char refData[0xc8];
  NiPoint3 location;
  char refData2[0x4c];
};
class Actor : public TESObjectREFR {
public:
  ActorState state;
  float GetHeading() { return (*(float (**)(Actor *))(*(void ***)this + 199))(this); }
};

class BGSAttackData {
public:
  char data[0x28];
  unsigned flags;
  float fStrikeAngle;
};

struct CombatAttackData {
  BGSAttackData *pAttackData;
  NiPoint3 attackVector;
  NiPoint3 attackTranslation;
  float fAttackLength;
  float fAttackTime;
};

struct CombatInventory {
  char data[0x1bc];
  float fReach;
};
struct CombatController {
  char data[0x50];
  CombatInventory *pInventory;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern bool FUN_1408a1120(const CombatController *self, const BGSWorldLocation &arWorldLoc, float afRadius);
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

extern Actor *DAT_1459d6fd0;
extern float DAT_14371d438, DAT_14371d408, DAT_14371d510, DAT_14371d390, DAT_14371d450, DAT_14371d3d8, DAT_14371d3f0;

extern float FUN_1410b6b70(const Actor *apAttacker, const Actor *apTarget);
extern float FUN_1410b27a0(Actor *apActor, float afTime, NiPoint3 &arLocation);
extern float FUN_14123ba50(float afValue, float afInputRangeMin, float afInputRangeMax, float afOutputRangeMin, float afOutputRangeMax);
extern bool FUN_1410b4950(TESObjectREFR *apRef, const NiPoint3 &arStartLocation, NiPoint3 &arEndLocation, float afSpeed, float afMinDistance);
extern bool FUN_1410b72a0(Actor *apActor, Actor *apTarget);
extern void FUN_1410b2710(TESObjectREFR *apRef, float afTime, NiPoint3 &arLocation);
extern float FUN_1410b6b90(const Actor *apAttacker, const NiPoint3 &arAttackerLocation, const Actor *apTarget, const NiPoint3 &arTargetLocation);
extern NiPoint3 FUN_1410aed20(TESObjectREFR *apTarget, int aeLOSLocation);
extern bool FUN_1410b16f0(Actor &arActor, const TESObjectREFR &arTargetRef, const NiPoint3 &arStartLocation, const NiPoint3 &arEndLocation, NiPoint3 *apHitLocation, TESObjectREFR **apRefHit, float *apDistanceFraction);
extern bool FUN_1410b0570(Actor *apAttacker, TESObjectREFR *apTarget, const NiPoint3 &arAttackerLocation, const NiPoint3 &arAttackerRotation, const NiPoint3 &arTargetLocation, BGSAttackData *apAttackData, float afAngleMult, float *afDelta, bool abStriking);

class CombatBehaviorContextMelee {
public:
  bool CheckAttack(Actor &arAttacker, Actor &arTarget, const CombatAttackData &arAttackData);
  char arrays[0x30];
  int eType;
  float fReach;
  float fMinAttackDistance;
  float fMaxAttackDistance;
  float fSpeedMult;
};

// src: PC_PDB_2019 0x1411656b0
bool CombatBehaviorContextMelee::CheckAttack(Actor &arAttacker, Actor &arTarget, const CombatAttackData &arAttackData) {
  int result = 15;
  float attackTime = fSpeedMult * arAttackData.fAttackTime;
  float attackLength = arAttackData.fAttackLength;
  if (attackLength < 0.0f)
    attackLength = arAttacker.state.GetSpeed() * attackTime;
  float weaponReach = DAT_146a8c8f0->pController->pCombatController->pInventory->fReach;
  float targetMove = arTarget.state.GetSpeed() * attackTime;
  bool charge = ((arAttackData.pAttackData->flags >> 3) & 1) != 0;
  bool knocked = charge && arAttacker.state.GetKnockState() == 0x2000000;
  NiPoint3 anticipatedAttackerLocation(DAT_145c08da0);
  NiPoint3 anticipatedAttackerRotation(DAT_145c08da0);
  NiPoint3 anticipatedTargetLocation(DAT_145c08da0);
  float maxDistance = attackLength + fReach + weaponReach + targetMove;
  if (FUN_1410b6b70(&arAttacker, &arTarget) > maxDistance * maxDistance) {
    result = 8;
  } else {
    NiMatrix3 attackerOrientation;
    const NiPoint3 &attackerLocation = arAttacker.location;
    if (!FUN_1408a1120(
            DAT_146a8c8f0->pController->pCombatController,
            BGSWorldLocation(arAttacker.GetOrientation(attackerOrientation) * arAttackData.attackTranslation + attackerLocation,
                             arAttacker.GetSpace()),
            0.0f)) {
      result = 9;
    } else {
      anticipatedAttackerLocation = arAttacker.location;
      if (arAttackData.fAttackLength < 0.0f) {
        anticipatedAttackerRotation.z = FUN_1410b27a0(&arAttacker, attackTime, anticipatedAttackerLocation);
      } else {
        anticipatedAttackerRotation.z = arAttacker.GetHeading();
        if (attackLength > DAT_14371d438) {
          const NiPoint3 &attackVector = arAttackData.attackVector;
          anticipatedAttackerLocation += attackerOrientation * attackVector;
          if (attackLength > DAT_14371d408) {
            float time = attackLength / attackTime;
            float minDistance = attackLength - fMinAttackDistance;
            if (!(minDistance > 0.0f))
              minDistance = 0.0f;
            if (knocked)
              minDistance = 0.0f;
            else if (charge)
              minDistance = DAT_14371d510 + weaponReach;
            else if (minDistance > DAT_14371d390 * 2.0f)
              minDistance -= DAT_14371d390;
            else
              minDistance = FUN_14123ba50(minDistance, DAT_14371d408, DAT_14371d390 * 2.0f, 0.0f, DAT_14371d390);
            if (!FUN_1410b4950(&arAttacker, arAttacker.location, anticipatedAttackerLocation, time, minDistance)) {
              result = 10;
              goto done;
            }
          }
        }
      }
      float targetTime;
      if (charge && attackLength > 0.0f)
        targetTime = (anticipatedAttackerLocation - arAttacker.location).Length() * attackTime / attackLength;
      else
        targetTime = attackTime;
      if (&arTarget == DAT_1459d6fd0 && !FUN_1410b72a0(&arTarget, &arAttacker))
        targetTime *= DAT_14371d450;
      FUN_1410b2710(&arTarget, targetTime, anticipatedTargetLocation);
      float distanceSq = FUN_1410b6b90(&arAttacker, anticipatedAttackerLocation, &arTarget, anticipatedTargetLocation);
      bool moved = (anticipatedAttackerLocation - arAttacker.location).SqrLength() > DAT_14371d408 * DAT_14371d408;
      float reach = (moved ? 0.9f : 1.0f) * fReach + weaponReach;
      if (distanceSq > reach * reach) {
        result = 11;
      } else {
        bool hasAngle = arAttackData.pAttackData->fStrikeAngle != 0.0f;
        if ((moved || hasAngle) &&
            !FUN_1410b0570(&arAttacker, &arTarget, anticipatedAttackerLocation, anticipatedAttackerRotation, anticipatedTargetLocation,
                           arAttackData.pAttackData, hasAngle ? DAT_14371d3d8 : DAT_14371d3f0, 0, false)) {
          result = 12;
        } else {
          NiPoint3 attackerLOSLocation(anticipatedAttackerLocation + FUN_1410aed20(&arAttacker, 3));
          NiPoint3 targetLOSLocation(anticipatedTargetLocation + FUN_1410aed20(&arTarget, 3));
          if (!FUN_1410b16f0(arAttacker, arTarget, attackerLOSLocation, targetLOSLocation, 0, 0, 0))
            result = 13;
        }
      }
    }
  }
done:
  return result == 15;
}
}   // namespace f4m_1411656b0
