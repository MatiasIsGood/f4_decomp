// src/f4staging/f4blk_141230000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"

// @f4 0x14123f570
namespace f4m_14123f570 {
// Tuning constants and bounds used by the ranged offensive multiplier.
extern const float DAT_142c48d60;
extern const float DAT_142c48d68;
extern float DAT_14371d8a0;
extern float DAT_14371d8b8;
extern float DAT_14371d8d0;

extern "C" float FUN_14123b7b0(void* actor);
extern "C" float FUN_14123ba50(float value, float min, float max, float weight, float base);
extern "C" float FUN_14123bb50(float from, float to, float t);

struct CombatInventory
{
    char pad0[0x1c4];
    float fEffectiveDistanceMin;
};

struct CombatController
{
    char pad0[0x50];
    CombatInventory* pCombatInventory;
};

struct Actor
{
    char pad0[0x328];
    CombatController* pCombatController;
};

// CombatAIFormulas::CalcRangedModifiedOffensiveMult  // src: PDB 1.10.155
float FUN_14123f570(Actor* arActor)
{
    float result = FUN_14123b7b0(arActor);
    if (result < DAT_14371d8a0)
    {
        float effectiveMin;
        if (arActor->pCombatController != nullptr)
            effectiveMin = arActor->pCombatController->pCombatInventory->fEffectiveDistanceMin;
        else
            effectiveMin = DAT_142c48d68;

        float closeFactor = FUN_14123ba50(effectiveMin, DAT_14371d8b8, DAT_14371d8d0, DAT_142c48d60, 0.0f);
        return FUN_14123bb50(result, DAT_14371d8a0, closeFactor);
    }
    return result;
}
}   // namespace f4m_14123f570

// @f4 0x14123f6b0
namespace f4m_14123f6b0 {
class CombatUtilities {
public:
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*);
    static float CalculateDistanceSquared(const TESObjectREFR*, const TESObjectREFR*);
};

class CombatAIFormulas {
public:
    static float CalcRangedModifiedOffensiveMult(Actor&);
    static float CalcRangedBowAttackHoldTime(Actor* apActor, Actor* apTarget);
};

namespace BSRandom {
    float Float(float, float);
}

float LerpByFactor(float, float, float);

extern float DAT_14371e338;
extern float DAT_142c48d60;
extern float DAT_14371e2f0;
extern float DAT_14371e308;
extern float DAT_14371e320;

// src: PC_PDB_2019 0x14123f6b0
float CombatAIFormulas::CalcRangedBowAttackHoldTime(Actor* apActor, Actor* apTarget)
{
    float modifiedMult = CombatAIFormulas::CalcRangedModifiedOffensiveMult(*apActor);
    float constVal = DAT_14371e338;
    float extents = CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    float distSq = CombatUtilities::CalculateDistanceSquared(apActor, apTarget);
    float threshold = extents + constVal + (distSq - distSq);
    threshold = threshold * threshold;
    float val = modifiedMult;
    if (distSq < threshold) {
        val = DAT_142c48d60;
    }
    float lerped = LerpByFactor(val, DAT_14371e308, DAT_14371e2f0);
    return BSRandom::Float(DAT_14371e320, lerped);
}
}   // namespace f4m_14123f6b0
