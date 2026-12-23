// src/f4staging/f4blk_141230000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "Setting.h"

// @f4 0x14123d8f0
namespace f4m_14123d8f0 {
class CombatUtilities {
public:
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*);
    static float CalculateDistanceSquared(const TESObjectREFR*, const TESObjectREFR*);
};

class CombatAIFormulas {
public:
    static float CalcModifiedOffensiveMult(Actor*);
    static float CalcCastOffensiveImmediateMagicHoldTime(Actor* apActor, Actor* apTarget);
};

namespace BSRandom {
    float Float(float, float);
}

float LerpByFactor(float, float, float);

extern float DAT_143721e90;
extern float DAT_142c48d60;
extern float DAT_143721e60;
extern float DAT_143721e48;
extern float DAT_143721e78;

// src: PC_PDB_2019 0x14123d8f0
float CombatAIFormulas::CalcCastOffensiveImmediateMagicHoldTime(Actor* apActor, Actor* apTarget)
{
    float modifiedMult = CombatAIFormulas::CalcModifiedOffensiveMult(apActor);
    float constVal = DAT_143721e90;
    float extents = CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    float distSq = CombatUtilities::CalculateDistanceSquared(apActor, apTarget);
    float threshold = extents + constVal + (distSq - distSq);
    threshold = threshold * threshold;
    float val = modifiedMult;
    if (!(distSq >= threshold)) {
        val = DAT_142c48d60;
    }
    float lerped = LerpByFactor(val, DAT_143721e60, DAT_143721e48);
    return BSRandom::Float(DAT_143721e78, lerped);
}
}   // namespace f4m_14123d8f0

// @f4 0x14123dfc0
namespace f4m_14123dfc0 {
extern float DAT_145ac7a08;
extern const float DAT_142c48d60;

class AITimeStamp {
public:
  float fTime;
  float GetAge() const { return DAT_145ac7a08 - fTime; }
};
class CombatState {
public:
  char stateData[0x58];
  AITimeStamp LastAttackTimeStamp;
  char moreState[0x64 - 0x5c];
  AITimeStamp TargetIncapacitatedTimeStamp;
};
class CombatController {
public:
  char controllerState[0x48];
  CombatState *pCombatState;
};
class TESRace {
public:
  char raceComponents[0x1d8];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class TESCombatStyle {
public:
  char formData[0x50];
  float fMeleeAttackIncapacitatedMult;
  float fMeleeAttackIncapacitatedMultMin;
  char moreData[0x74 - 0x58];
  float fMeleeAttackRecentlyIncapacitatedMult;
};
class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char refrState[0x130];
  unsigned actorStateFlags;
  char actorState[0x328 - 0x134];
  CombatController *pCombatController;
  char moreState[0x418 - 0x330];
  TESRace *pRace;
  unsigned GetMeleeAttackState() const { return (actorStateFlags >> 25) & 7; }
  TESCombatStyle *GetCombatStyle() const;
  bool GetBlocking() const;
};

extern SettingT<GameSettingCollection> fCombatAttackChanceMin;
extern SettingT<GameSettingCollection> fCombatAttackChanceMax;
extern SettingT<GameSettingCollection> fCombatAttackChanceBlockingSwingMult;
extern SettingT<GameSettingCollection> fCombatAttackChanceBlockingMultMin;
extern SettingT<GameSettingCollection> fCombatAttackChanceBlockingMultMax;
extern SettingT<GameSettingCollection> fCombatAttackWhenIncapacitatedTimeLimit;
extern SettingT<GameSettingCollection> fCombatAttackChanceCrippledMultipleMult;
extern SettingT<GameSettingCollection> fCombatAttackChanceCrippledSingleMult;
extern SettingT<GameSettingCollection> fCombatAttackChanceLastAttackBonusTime;
extern SettingT<GameSettingCollection> fCombatAttackChanceLastAttackBonus;

extern float FUN_14123b7b0(Actor *apActor);
extern float FUN_14123ba30(float afValue, float afOutputRangeMin, float afOutputRangeMax);
extern bool FUN_1410b74a0(Actor *apTarget);
extern bool FUN_1410b1ef0(Actor *apActor);
extern float FUN_14123b710(Actor *apActor);
extern unsigned int FUN_140661790(const Actor &arActor);
extern float FUN_14123ba50(float afValue, float afInputRangeMin, float afInputRangeMax, float afOutputRangeMin, float afOutputRangeMax);

static inline float Max(float a, float b) { return a > b ? a : b; }

static inline float GetCrippledMult(Actor *apActor) {
  if (apActor->pRace->HasFlag(19)) {
    unsigned uiCrippled = FUN_140661790(*apActor);
    if (uiCrippled > 1)
      return fCombatAttackChanceCrippledMultipleMult.uValue.f;
    if (uiCrippled)
      return fCombatAttackChanceCrippledSingleMult.uValue.f;
  }
  return DAT_142c48d60;
}

class CombatAIFormulas {
public:
  static float CalcMeleeAttackChance(Actor *apActor, Actor *apTarget);
};

// src: PC_PDB_2019 0x14123dfc0
float CombatAIFormulas::CalcMeleeAttackChance(Actor *apActor, Actor *apTarget) {
  float fChance = FUN_14123ba30(FUN_14123b7b0(apActor), fCombatAttackChanceMin.uValue.f,
                                fCombatAttackChanceMax.uValue.f);
  if (FUN_1410b74a0(apTarget)) {
    TESCombatStyle *pStyle = apActor->GetCombatStyle();
    fChance *= Max(pStyle->fMeleeAttackIncapacitatedMult, pStyle->fMeleeAttackIncapacitatedMultMin);
  } else if (apActor->GetBlocking()) {
    unsigned eState = apTarget->GetMeleeAttackState();
    if (eState - 1 <= 1)
      fChance *= fCombatAttackChanceBlockingSwingMult.uValue.f;
    else if (!FUN_1410b1ef0(apTarget))
      fChance *= FUN_14123ba30(FUN_14123b710(apActor), fCombatAttackChanceBlockingMultMax.uValue.f,
                               fCombatAttackChanceBlockingMultMin.uValue.f);
  }
  if (apActor->pCombatController) {
    AITimeStamp incapacitated = apActor->pCombatController->pCombatState->TargetIncapacitatedTimeStamp;
    if (incapacitated.GetAge() < fCombatAttackWhenIncapacitatedTimeLimit.uValue.f)
      fChance *= apActor->GetCombatStyle()->fMeleeAttackRecentlyIncapacitatedMult;
  }
  fChance *= GetCrippledMult(apActor);
  if (apActor->pCombatController) {
    AITimeStamp lastAttack = apActor->pCombatController->pCombatState->LastAttackTimeStamp;
    float fAge = lastAttack.GetAge();
    float fBonusTime = fCombatAttackChanceLastAttackBonusTime.uValue.f;
    fAge = fAge < fBonusTime ? fAge : fBonusTime;
    fChance *= FUN_14123ba50(fAge, 0.0f, fBonusTime, DAT_142c48d60, fCombatAttackChanceLastAttackBonus.uValue.f);
  }
  return fChance;
}
}   // namespace f4m_14123dfc0
