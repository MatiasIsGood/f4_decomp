// src/f4staging/f4blk_1410a0000_e_f5_mbsintrusiverefcounted.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x1410ae6b0
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace f4m_1410ae6b0 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

class TESObjectWEAP;
class BGSAttackData;
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  ~BGSObjectInstance() {
    TBO_InstanceData *data = pInstanceData;
    if (data && !data->DecRef())
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
};

class BGSWorldLocation {
public:
  float GetDistanceSquared(const BGSWorldLocation &arWorldLocation) const;
  NiPoint3 Point;
  TESForm *pSpace;
};

// Both member calls return a class through caller storage in the second argument.
extern BGSWorldLocation *FUN_14040bcb0(const TESObjectREFR *self, BGSWorldLocation *result);
extern BGSObjectInstanceT<TESObjectWEAP> *FUN_140dffd20(const Actor *self, BGSObjectInstanceT<TESObjectWEAP> *result);
extern const NiPointer<BGSAttackData> &FUN_140e00290(const Actor *self);

extern bool FUN_140e00c30(const Actor *self);
extern float FUN_140d86660(const Actor *self);
extern float DAT_14371d030;
extern float DAT_14371d048;
extern float DAT_14371cc10;

class CombatUtilities {
public:
  static bool IsTargetWithinStrikeAngle(Actor *apAttacker, TESObjectREFR *apTarget, BGSAttackData *apAttackData,
                                        float afAngleMult, float *afDelta, bool abStriking);
  static float GetWeaponReach(Actor *apAttacker, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
  static float CalculateAnticipatedDistanceSquared(TESObjectREFR *apRef1, TESObjectREFR *apRef2, float afTime);
  static bool CalculateAnticipatedMeleeAttackResult(Actor *apAttacker, Actor *apTarget);
};

// src: PC_PDB_2019 0x1410ae6b0
bool CombatUtilities::CalculateAnticipatedMeleeAttackResult(Actor *apAttacker, Actor *apTarget)
{
  if (FUN_140e00c30(apAttacker)) {
    float fAngleMult = DAT_14371d030;
    if (IsTargetWithinStrikeAngle(apAttacker, apTarget, FUN_140e00290(apAttacker), fAngleMult, 0, false)) {
      float fReachMult = DAT_14371d048;
      float fReach;
      {
        BGSObjectInstanceT<TESObjectWEAP> weapon;
        fReach = GetWeaponReach(apAttacker, *FUN_140dffd20(apAttacker, &weapon)) * fReachMult;
      }
      const float fTargetLength = apTarget ? FUN_140d86660(apTarget) : 0.0f;
      const float fAttackerLength = FUN_140d86660(apAttacker);
      const float fBodyLength = fAttackerLength + fTargetLength;
      const float currentRange = fBodyLength + fReach;

      BGSWorldLocation attackerLocation;
      FUN_14040bcb0(apAttacker, &attackerLocation);
      BGSWorldLocation targetLocation;
      FUN_14040bcb0(apTarget, &targetLocation);
      const float fDistanceSquared = attackerLocation.GetDistanceSquared(targetLocation);
      if (fDistanceSquared < currentRange * currentRange)
        return true;

      const float anticipatedRange = fBodyLength + fReach;
      if (CalculateAnticipatedDistanceSquared(apAttacker, apTarget, DAT_14371cc10) < anticipatedRange * anticipatedRange)
        return true;
      return false;
    }
    return false;
  }
  return false;
}
}   // namespace f4m_1410ae6b0
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
