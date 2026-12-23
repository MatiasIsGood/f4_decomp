// src/f4staging/f4blk_142b90000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b92010
namespace f4m_142b92010 {
// src: PC_PDB_2019 0x142a144d0: iCombatStealthPointDetectionSoundThreshold. One definition, two functions: its dynamic initializer 0x142a144d0 and its atexit
// destructor 0x142b92010.
SettingT<GameSettingCollection> iCombatStealthPointDetectionSoundThreshold("iCombatStealthPointDetectionSoundThreshold", 30);
}   // namespace f4m_142b92010

// @f4 0x142b92050
namespace f4m_142b92050 {
// src: PC_PDB_2019 0x142a14530: iCombatStealthPointDetectionVisualThreshold. One definition, two functions: its dynamic initializer 0x142a14530 and its atexit
// destructor 0x142b92050.
SettingT<GameSettingCollection> iCombatStealthPointDetectionVisualThreshold("iCombatStealthPointDetectionVisualThreshold", 25);
}   // namespace f4m_142b92050

// @f4 0x142b92090
namespace f4m_142b92090 {
// src: PC_PDB_2019 0x142a14590: iCombatStealthPointSneakDetectionSoundThreshold. One definition, two functions: its dynamic initializer 0x142a14590 and its atexit
// destructor 0x142b92090.
SettingT<GameSettingCollection> iCombatStealthPointSneakDetectionSoundThreshold("iCombatStealthPointSneakDetectionSoundThreshold", 40);
}   // namespace f4m_142b92090

// @f4 0x142b920d0
namespace f4m_142b920d0 {
// src: PC_PDB_2019 0x142a145f0: iCombatStealthPointSneakDetectionVisualThreshold. One definition, two functions: its dynamic initializer 0x142a145f0 and its atexit
// destructor 0x142b920d0.
SettingT<GameSettingCollection> iCombatStealthPointSneakDetectionVisualThreshold("iCombatStealthPointSneakDetectionVisualThreshold", 70);
}   // namespace f4m_142b920d0

// @f4 0x142b92110
namespace f4m_142b92110 {
// src: PC_PDB_2019 0x142a14650: iCombatTargetLocationCount. One definition, two functions: its dynamic initializer 0x142a14650 and its atexit
// destructor 0x142b92110.
SettingT<GameSettingCollection> iCombatTargetLocationCount("iCombatTargetLocationCount", 24);
}   // namespace f4m_142b92110

// @f4 0x142b92150
namespace f4m_142b92150 {
// src: PC_PDB_2019 0x142a146b0: iCombatTargetSelectorFocusTargetMinLevel. One definition, two functions: its dynamic initializer 0x142a146b0 and its atexit
// destructor 0x142b92150.
SettingT<GameSettingCollection> iCombatTargetSelectorFocusTargetMinLevel("iCombatTargetSelectorFocusTargetMinLevel", 25);
}   // namespace f4m_142b92150

// @f4 0x142b92190
namespace f4m_142b92190 {
// src: PC_PDB_2019 0x142a14710: iCombatTargetSelectorTargetSharedPenaltyThreshold. One definition, two functions: its dynamic initializer 0x142a14710 and its atexit
// destructor 0x142b92190.
SettingT<GameSettingCollection> iCombatTargetSelectorTargetSharedPenaltyThreshold("iCombatTargetSelectorTargetSharedPenaltyThreshold", 2);
}   // namespace f4m_142b92190

// @f4 0x142b921d0
namespace f4m_142b921d0 {
// src: PC_PDB_2019 0x142a14770: iCombatUnloadedActorLastSeenTimeLimit. One definition, two functions: its dynamic initializer 0x142a14770 and its atexit
// destructor 0x142b921d0.
SettingT<GameSettingCollection> iCombatUnloadedActorLastSeenTimeLimit("iCombatUnloadedActorLastSeenTimeLimit", 6);
}   // namespace f4m_142b921d0

// @f4 0x142b92210
namespace f4m_142b92210 {
// src: PC_PDB_2019 0x142a147d0: uiCombatChargingRepathThresholdFail. One definition, two functions: its dynamic initializer 0x142a147d0 and its atexit
// destructor 0x142b92210.
SettingT<GameSettingCollection> uiCombatChargingRepathThresholdFail("uiCombatChargingRepathThresholdFail", 6u);
}   // namespace f4m_142b92210

// @f4 0x142b92250
namespace f4m_142b92250 {
// src: PC_PDB_2019 0x142a14830: uiCombatChargingRepathThresholdGoDirect. One definition, two functions: its dynamic initializer 0x142a14830 and its atexit
// destructor 0x142b92250.
SettingT<GameSettingCollection> uiCombatChargingRepathThresholdGoDirect("uiCombatChargingRepathThresholdGoDirect", 3u);
}   // namespace f4m_142b92250

// @f4 0x142b92530
namespace f4m_142b92530 {
// src: PC_PDB_2019 0x142a15160: bAutoAimBasedOnDistance. One definition, two functions: its dynamic initializer 0x142a15160 and its atexit
// destructor 0x142b92530.
SettingT<GameSettingCollection> bAutoAimBasedOnDistance("bAutoAimBasedOnDistance", false);
}   // namespace f4m_142b92530

// @f4 0x142b92570
namespace f4m_142b92570 {
// src: PC_PDB_2019 0x142a151c0: fAICombatFleeScoreThreshold. One definition, two functions: its dynamic initializer 0x142a151c0 and its atexit
// destructor 0x142b92570.
SettingT<GameSettingCollection> fAICombatFleeScoreThreshold("fAICombatFleeScoreThreshold", 10.0f);
}   // namespace f4m_142b92570

// @f4 0x142b925b0
namespace f4m_142b925b0 {
// src: PC_PDB_2019 0x142a15230: fAICombatNoAreaEffectAllyDistance. One definition, two functions: its dynamic initializer 0x142a15230 and its atexit
// destructor 0x142b925b0.
SettingT<GameSettingCollection> fAICombatNoAreaEffectAllyDistance("fAICombatNoAreaEffectAllyDistance", 350.0f);
}   // namespace f4m_142b925b0

// @f4 0x142b925f0
namespace f4m_142b925f0 {
// src: PC_PDB_2019 0x142a152a0: fAICombatNoTargetLOSPriorityMult. One definition, two functions: its dynamic initializer 0x142a152a0 and its atexit
// destructor 0x142b925f0.
SettingT<GameSettingCollection> fAICombatNoTargetLOSPriorityMult("fAICombatNoTargetLOSPriorityMult", 1.0f);
}   // namespace f4m_142b925f0

// @f4 0x142b92630
namespace f4m_142b92630 {
// src: PC_PDB_2019 0x142a15310: fAICombatSlopeDifference. One definition, two functions: its dynamic initializer 0x142a15310 and its atexit
// destructor 0x142b92630.
SettingT<GameSettingCollection> fAICombatSlopeDifference("fAICombatSlopeDifference", 48.0f);
}   // namespace f4m_142b92630

// @f4 0x142b92670
namespace f4m_142b92670 {
// src: PC_PDB_2019 0x142a15380: fAICombatTargetUnreachablePriorityMult. One definition, two functions: its dynamic initializer 0x142a15380 and its atexit
// destructor 0x142b92670.
SettingT<GameSettingCollection> fAICombatTargetUnreachablePriorityMult("fAICombatTargetUnreachablePriorityMult", 0.25f);
}   // namespace f4m_142b92670

// @f4 0x142b926b0
namespace f4m_142b926b0 {
// src: PC_PDB_2019 0x142a153f0: fAICombatUnreachableTargetPriorityMult. One definition, two functions: its dynamic initializer 0x142a153f0 and its atexit
// destructor 0x142b926b0.
SettingT<GameSettingCollection> fAICombatUnreachableTargetPriorityMult("fAICombatUnreachableTargetPriorityMult", 0.9f);
}   // namespace f4m_142b926b0

// @f4 0x142b926f0
namespace f4m_142b926f0 {
// src: PC_PDB_2019 0x142a15460: fAIDodgeDecisionBase. One definition, two functions: its dynamic initializer 0x142a15460 and its atexit
// destructor 0x142b926f0.
SettingT<GameSettingCollection> fAIDodgeDecisionBase("fAIDodgeDecisionBase", 10.0f);
}   // namespace f4m_142b926f0

// @f4 0x142b92730
namespace f4m_142b92730 {
// src: PC_PDB_2019 0x142a154d0: fAIDodgeFavorLeftRightMult. One definition, two functions: its dynamic initializer 0x142a154d0 and its atexit
// destructor 0x142b92730.
SettingT<GameSettingCollection> fAIDodgeFavorLeftRightMult("fAIDodgeFavorLeftRightMult", 2.0f);
}   // namespace f4m_142b92730

// @f4 0x142b92770
namespace f4m_142b92770 {
// src: PC_PDB_2019 0x142a15540: fAIDodgeVerticalRangedAttackMult. One definition, two functions: its dynamic initializer 0x142a15540 and its atexit
// destructor 0x142b92770.
SettingT<GameSettingCollection> fAIDodgeVerticalRangedAttackMult("fAIDodgeVerticalRangedAttackMult", 0.1f);
}   // namespace f4m_142b92770

// @f4 0x142b927b0
namespace f4m_142b927b0 {
// src: PC_PDB_2019 0x142a155b0: fAIDodgeWalkChance. One definition, two functions: its dynamic initializer 0x142a155b0 and its atexit
// destructor 0x142b927b0.
SettingT<GameSettingCollection> fAIDodgeWalkChance("fAIDodgeWalkChance", 75.0f);
}   // namespace f4m_142b927b0

// @f4 0x142b927f0
namespace f4m_142b927f0 {
// src: PC_PDB_2019 0x142a15620: fAIExplosiveWeaponDamageMult. One definition, two functions: its dynamic initializer 0x142a15620 and its atexit
// destructor 0x142b927f0.
SettingT<GameSettingCollection> fAIExplosiveWeaponDamageMult("fAIExplosiveWeaponDamageMult", 1.0f);
}   // namespace f4m_142b927f0

// @f4 0x142b92830
namespace f4m_142b92830 {
// src: PC_PDB_2019 0x142a15690: fAIExplosiveWeaponRangeMult. One definition, two functions: its dynamic initializer 0x142a15690 and its atexit
// destructor 0x142b92830.
SettingT<GameSettingCollection> fAIExplosiveWeaponRangeMult("fAIExplosiveWeaponRangeMult", 1.0f);
}   // namespace f4m_142b92830

// @f4 0x142b92870
namespace f4m_142b92870 {
// src: PC_PDB_2019 0x142a15700: fAIFaceTargetAnimationAngle. One definition, two functions: its dynamic initializer 0x142a15700 and its atexit
// destructor 0x142b92870.
SettingT<GameSettingCollection> fAIFaceTargetAnimationAngle("fAIFaceTargetAnimationAngle", 35.0f);
}   // namespace f4m_142b92870

// @f4 0x142b928b0
namespace f4m_142b928b0 {
// src: PC_PDB_2019 0x142a15770: fAIFleeConfBase. One definition, two functions: its dynamic initializer 0x142a15770 and its atexit
// destructor 0x142b928b0.
SettingT<GameSettingCollection> fAIFleeConfBase("fAIFleeConfBase", 40.0f);
}   // namespace f4m_142b928b0

// @f4 0x142b928f0
namespace f4m_142b928f0 {
// src: PC_PDB_2019 0x142a157e0: fAIFleeConfMult. One definition, two functions: its dynamic initializer 0x142a157e0 and its atexit
// destructor 0x142b928f0.
SettingT<GameSettingCollection> fAIFleeConfMult("fAIFleeConfMult", -0.5f);
}   // namespace f4m_142b928f0

// @f4 0x142b92930
namespace f4m_142b92930 {
// src: PC_PDB_2019 0x142a15850: fAIFleeHealthMult. One definition, two functions: its dynamic initializer 0x142a15850 and its atexit
// destructor 0x142b92930.
SettingT<GameSettingCollection> fAIFleeHealthMult("fAIFleeHealthMult", 20.0f);
}   // namespace f4m_142b92930

// @f4 0x142b92970
namespace f4m_142b92970 {
// src: PC_PDB_2019 0x142a158c0: fAIFleeSuccessTimeout. One definition, two functions: its dynamic initializer 0x142a158c0 and its atexit
// destructor 0x142b92970.
SettingT<GameSettingCollection> fAIFleeSuccessTimeout("fAIFleeSuccessTimeout", 120.0f);
}   // namespace f4m_142b92970

// @f4 0x142b929b0
namespace f4m_142b929b0 {
// src: PC_PDB_2019 0x142a15930: fAIMagicSpellMult. One definition, two functions: its dynamic initializer 0x142a15930 and its atexit
// destructor 0x142b929b0.
SettingT<GameSettingCollection> fAIMagicSpellMult("fAIMagicSpellMult", 3.0f);
}   // namespace f4m_142b929b0

// @f4 0x142b929f0
namespace f4m_142b929f0 {
// src: PC_PDB_2019 0x142a159a0: fAIMagicTimer. One definition, two functions: its dynamic initializer 0x142a159a0 and its atexit
// destructor 0x142b929f0.
SettingT<GameSettingCollection> fAIMagicTimer("fAIMagicTimer", 3.0f);
}   // namespace f4m_142b929f0

// @f4 0x142b92a30
namespace f4m_142b92a30 {
// src: PC_PDB_2019 0x142a15a10: fAIMeleeArmorMult. One definition, two functions: its dynamic initializer 0x142a15a10 and its atexit
// destructor 0x142b92a30.
SettingT<GameSettingCollection> fAIMeleeArmorMult("fAIMeleeArmorMult", 1.0f);
}   // namespace f4m_142b92a30

// @f4 0x142b92a70
namespace f4m_142b92a70 {
// src: PC_PDB_2019 0x142a15a80: fAIMeleeHandMult. One definition, two functions: its dynamic initializer 0x142a15a80 and its atexit
// destructor 0x142b92a70.
SettingT<GameSettingCollection> fAIMeleeHandMult("fAIMeleeHandMult", 1.3f);
}   // namespace f4m_142b92a70

// @f4 0x142b92ab0
namespace f4m_142b92ab0 {
// src: PC_PDB_2019 0x142a15af0: fAIMeleeWeaponMult. One definition, two functions: its dynamic initializer 0x142a15af0 and its atexit
// destructor 0x142b92ab0.
SettingT<GameSettingCollection> fAIMeleeWeaponMult("fAIMeleeWeaponMult", 2.0f);
}   // namespace f4m_142b92ab0

// @f4 0x142b92af0
namespace f4m_142b92af0 {
// src: PC_PDB_2019 0x142a15b60: fAIPowerAttackCreatureChance. One definition, two functions: its dynamic initializer 0x142a15b60 and its atexit
// destructor 0x142b92af0.
SettingT<GameSettingCollection> fAIPowerAttackCreatureChance("fAIPowerAttackCreatureChance", 75.0f);
}   // namespace f4m_142b92af0

// @f4 0x142b92b30
namespace f4m_142b92b30 {
// src: PC_PDB_2019 0x142a15bd0: fAIPowerAttackKnockdownBonus. One definition, two functions: its dynamic initializer 0x142a15bd0 and its atexit
// destructor 0x142b92b30.
SettingT<GameSettingCollection> fAIPowerAttackKnockdownBonus("fAIPowerAttackKnockdownBonus", 15.0f);
}   // namespace f4m_142b92b30

// @f4 0x142b92b70
namespace f4m_142b92b70 {
// src: PC_PDB_2019 0x142a15c40: fAIPowerAttackNPCChance. One definition, two functions: its dynamic initializer 0x142a15c40 and its atexit
// destructor 0x142b92b70.
SettingT<GameSettingCollection> fAIPowerAttackNPCChance("fAIPowerAttackNPCChance", 20.0f);
}   // namespace f4m_142b92b70

// @f4 0x142b92bb0
namespace f4m_142b92bb0 {
// src: PC_PDB_2019 0x142a15cb0: fAIPowerAttackRecoilBonus. One definition, two functions: its dynamic initializer 0x142a15cb0 and its atexit
// destructor 0x142b92bb0.
SettingT<GameSettingCollection> fAIPowerAttackRecoilBonus("fAIPowerAttackRecoilBonus", 10.0f);
}   // namespace f4m_142b92bb0

// @f4 0x142b92bf0
namespace f4m_142b92bf0 {
// src: PC_PDB_2019 0x142a15d20: fAIRangMagicSpellMult. One definition, two functions: its dynamic initializer 0x142a15d20 and its atexit
// destructor 0x142b92bf0.
SettingT<GameSettingCollection> fAIRangMagicSpellMult("fAIRangMagicSpellMult", 5.0f);
}   // namespace f4m_142b92bf0

// @f4 0x142b92c30
namespace f4m_142b92c30 {
// src: PC_PDB_2019 0x142a15d90: fAIRangedWeaponMult. One definition, two functions: its dynamic initializer 0x142a15d90 and its atexit
// destructor 0x142b92c30.
SettingT<GameSettingCollection> fAIRangedWeaponMult("fAIRangedWeaponMult", 5.0f);
}   // namespace f4m_142b92c30

// @f4 0x142b92c70
namespace f4m_142b92c70 {
// src: PC_PDB_2019 0x142a15e00: fAIUpdateMovementRestrictionsDistance. One definition, two functions: its dynamic initializer 0x142a15e00 and its atexit
// destructor 0x142b92c70.
SettingT<GameSettingCollection> fAIUpdateMovementRestrictionsDistance("fAIUpdateMovementRestrictionsDistance", 48.0f);
}   // namespace f4m_142b92c70

// @f4 0x142b92cb0
namespace f4m_142b92cb0 {
// src: PC_PDB_2019 0x142a15e70: fActionPointsAttackWeaponBase. One definition, two functions: its dynamic initializer 0x142a15e70 and its atexit
// destructor 0x142b92cb0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponBase("fActionPointsAttackWeaponBase", 7.0f);
}   // namespace f4m_142b92cb0

// @f4 0x142b92cf0
namespace f4m_142b92cf0 {
// src: PC_PDB_2019 0x142a15ee0: fActionPointsAttackWeaponMult. One definition, two functions: its dynamic initializer 0x142a15ee0 and its atexit
// destructor 0x142b92cf0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponMult("fActionPointsAttackWeaponMult", 0.1f);
}   // namespace f4m_142b92cf0

// @f4 0x142b92d30
namespace f4m_142b92d30 {
// src: PC_PDB_2019 0x142a15f50: fActionPointsBashBase. One definition, two functions: its dynamic initializer 0x142a15f50 and its atexit
// destructor 0x142b92d30.
SettingT<GameSettingCollection> fActionPointsBashBase("fActionPointsBashBase", 5.0f);
}   // namespace f4m_142b92d30

// @f4 0x142b92d70
namespace f4m_142b92d70 {
// src: PC_PDB_2019 0x142a15fc0: fActionPointsBlockBase. One definition, two functions: its dynamic initializer 0x142a15fc0 and its atexit
// destructor 0x142b92d70.
SettingT<GameSettingCollection> fActionPointsBlockBase("fActionPointsBlockBase", 10.0f);
}   // namespace f4m_142b92d70

// @f4 0x142b92db0
namespace f4m_142b92db0 {
// src: PC_PDB_2019 0x142a16030: fActionPointsBlockDmgMult. One definition, two functions: its dynamic initializer 0x142a16030 and its atexit
// destructor 0x142b92db0.
SettingT<GameSettingCollection> fActionPointsBlockDmgMult("fActionPointsBlockDmgMult", 0.25f);
}   // namespace f4m_142b92db0

// @f4 0x142b92df0
namespace f4m_142b92df0 {
// src: PC_PDB_2019 0x142a160a0: fActionPointsBlockStaggerMult. One definition, two functions: its dynamic initializer 0x142a160a0 and its atexit
// destructor 0x142b92df0.
SettingT<GameSettingCollection> fActionPointsBlockStaggerMult("fActionPointsBlockStaggerMult", 5.0f);
}   // namespace f4m_142b92df0

// @f4 0x142b92e30
namespace f4m_142b92e30 {
// src: PC_PDB_2019 0x142a16110: fActionPointsPowerBashBase. One definition, two functions: its dynamic initializer 0x142a16110 and its atexit
// destructor 0x142b92e30.
SettingT<GameSettingCollection> fActionPointsPowerBashBase("fActionPointsPowerBashBase", 10.0f);
}   // namespace f4m_142b92e30

// @f4 0x142b92e70
namespace f4m_142b92e70 {
// src: PC_PDB_2019 0x142a16180: fAimCrippleWobbleHipMult. One definition, two functions: its dynamic initializer 0x142a16180 and its atexit
// destructor 0x142b92e70.
SettingT<GameSettingCollection> fAimCrippleWobbleHipMult("fAimCrippleWobbleHipMult", 1.0f);
}   // namespace f4m_142b92e70

// @f4 0x142b92eb0
namespace f4m_142b92eb0 {
// src: PC_PDB_2019 0x142a161f0: fAimCrippleWobbleIronSightMult. One definition, two functions: its dynamic initializer 0x142a161f0 and its atexit
// destructor 0x142b92eb0.
SettingT<GameSettingCollection> fAimCrippleWobbleIronSightMult("fAimCrippleWobbleIronSightMult", 1.0f);
}   // namespace f4m_142b92eb0

// @f4 0x142b92ef0
namespace f4m_142b92ef0 {
// src: PC_PDB_2019 0x142a16260: fAimCrippleWobbleMultipleLimbs. One definition, two functions: its dynamic initializer 0x142a16260 and its atexit
// destructor 0x142b92ef0.
SettingT<GameSettingCollection> fAimCrippleWobbleMultipleLimbs("fAimCrippleWobbleMultipleLimbs", 1.0f);
}   // namespace f4m_142b92ef0

// @f4 0x142b92f30
namespace f4m_142b92f30 {
// src: PC_PDB_2019 0x142a162d0: fAimCrippleWobbleScopeMult. One definition, two functions: its dynamic initializer 0x142a162d0 and its atexit
// destructor 0x142b92f30.
SettingT<GameSettingCollection> fAimCrippleWobbleScopeMult("fAimCrippleWobbleScopeMult", 1.0f);
}   // namespace f4m_142b92f30

// @f4 0x142b92f70
namespace f4m_142b92f70 {
// src: PC_PDB_2019 0x142a16340: fAimCrippleWobbleSingleLimb. One definition, two functions: its dynamic initializer 0x142a16340 and its atexit
// destructor 0x142b92f70.
SettingT<GameSettingCollection> fAimCrippleWobbleSingleLimb("fAimCrippleWobbleSingleLimb", 0.5f);
}   // namespace f4m_142b92f70

// @f4 0x142b92fb0
namespace f4m_142b92fb0 {
// src: PC_PDB_2019 0x142a163b0: fAimModelConeIronSightsSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a163b0 and its atexit
// destructor 0x142b92fb0.
SettingT<GameSettingCollection> fAimModelConeIronSightsSingleCrippledLimbMult("fAimModelConeIronSightsSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142b92fb0

// @f4 0x142b92ff0
namespace f4m_142b92ff0 {
// src: PC_PDB_2019 0x142a16420: fAimModelConeIronsightsMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16420 and its atexit
// destructor 0x142b92ff0.
SettingT<GameSettingCollection> fAimModelConeIronsightsMultipleCrippledLimbMult("fAimModelConeIronsightsMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142b92ff0
