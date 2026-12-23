// src/f4staging/f4blk_142b90000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b94030
namespace f4m_142b94030 {
// src: PC_PDB_2019 0x142a180b0: fBloodSplatterFadeStart. One definition, two functions: its dynamic initializer 0x142a180b0 and its atexit
// destructor 0x142b94030.
SettingT<GameSettingCollection> fBloodSplatterFadeStart("fBloodSplatterFadeStart", 0.8f);
}   // namespace f4m_142b94030

// @f4 0x142b94070
namespace f4m_142b94070 {
// src: PC_PDB_2019 0x142a18120: fBloodSplatterFlareMult. One definition, two functions: its dynamic initializer 0x142a18120 and its atexit
// destructor 0x142b94070.
SettingT<GameSettingCollection> fBloodSplatterFlareMult("fBloodSplatterFlareMult", 1.0f);
}   // namespace f4m_142b94070

// @f4 0x142b940b0
namespace f4m_142b940b0 {
// src: PC_PDB_2019 0x142a18190: fBloodSplatterFlareOffsetScale. One definition, two functions: its dynamic initializer 0x142a18190 and its atexit
// destructor 0x142b940b0.
SettingT<GameSettingCollection> fBloodSplatterFlareOffsetScale("fBloodSplatterFlareOffsetScale", 0.43f);
}   // namespace f4m_142b940b0

// @f4 0x142b940f0
namespace f4m_142b940f0 {
// src: PC_PDB_2019 0x142a18200: fBloodSplatterFlareSize. One definition, two functions: its dynamic initializer 0x142a18200 and its atexit
// destructor 0x142b940f0.
SettingT<GameSettingCollection> fBloodSplatterFlareSize("fBloodSplatterFlareSize", 0.065f);
}   // namespace f4m_142b940f0

// @f4 0x142b94130
namespace f4m_142b94130 {
// src: PC_PDB_2019 0x142a18270: fBloodSplatterMaxOpacity2. One definition, two functions: its dynamic initializer 0x142a18270 and its atexit
// destructor 0x142b94130.
SettingT<GameSettingCollection> fBloodSplatterMaxOpacity2("fBloodSplatterMaxOpacity2", 1.0f);
}   // namespace f4m_142b94130

// @f4 0x142b94170
namespace f4m_142b94170 {
// src: PC_PDB_2019 0x142a182e0: fBloodSplatterMaxOpacity. One definition, two functions: its dynamic initializer 0x142a182e0 and its atexit
// destructor 0x142b94170.
SettingT<GameSettingCollection> fBloodSplatterMaxOpacity("fBloodSplatterMaxOpacity", 1.0f);
}   // namespace f4m_142b94170

// @f4 0x142b941b0
namespace f4m_142b941b0 {
// src: PC_PDB_2019 0x142a18350: fBloodSplatterMaxSize. One definition, two functions: its dynamic initializer 0x142a18350 and its atexit
// destructor 0x142b941b0.
SettingT<GameSettingCollection> fBloodSplatterMaxSize("fBloodSplatterMaxSize", 0.125f);
}   // namespace f4m_142b941b0

// @f4 0x142b941f0
namespace f4m_142b941f0 {
// src: PC_PDB_2019 0x142a183c0: fBloodSplatterMinOpacity2. One definition, two functions: its dynamic initializer 0x142a183c0 and its atexit
// destructor 0x142b941f0.
SettingT<GameSettingCollection> fBloodSplatterMinOpacity2("fBloodSplatterMinOpacity2", 0.1f);
}   // namespace f4m_142b941f0

// @f4 0x142b94230
namespace f4m_142b94230 {
// src: PC_PDB_2019 0x142a18430: fBloodSplatterMinOpacity. One definition, two functions: its dynamic initializer 0x142a18430 and its atexit
// destructor 0x142b94230.
SettingT<GameSettingCollection> fBloodSplatterMinOpacity("fBloodSplatterMinOpacity", 0.1f);
}   // namespace f4m_142b94230

// @f4 0x142b94270
namespace f4m_142b94270 {
// src: PC_PDB_2019 0x142a184a0: fBloodSplatterMinSize. One definition, two functions: its dynamic initializer 0x142a184a0 and its atexit
// destructor 0x142b94270.
SettingT<GameSettingCollection> fBloodSplatterMinSize("fBloodSplatterMinSize", 0.025f);
}   // namespace f4m_142b94270

// @f4 0x142b942b0
namespace f4m_142b942b0 {
// src: PC_PDB_2019 0x142a18510: fBloodSplatterOpacityChance. One definition, two functions: its dynamic initializer 0x142a18510 and its atexit
// destructor 0x142b942b0.
SettingT<GameSettingCollection> fBloodSplatterOpacityChance("fBloodSplatterOpacityChance", 0.8f);
}   // namespace f4m_142b942b0

// @f4 0x142b942f0
namespace f4m_142b942f0 {
// src: PC_PDB_2019 0x142a18580: fBowDrawTime. One definition, two functions: its dynamic initializer 0x142a18580 and its atexit
// destructor 0x142b942f0.
SettingT<GameSettingCollection> fBowDrawTime("fBowDrawTime", 1.6667f);
}   // namespace f4m_142b942f0

// @f4 0x142b94330
namespace f4m_142b94330 {
// src: PC_PDB_2019 0x142a185f0: fCheckPositionFallDistance. One definition, two functions: its dynamic initializer 0x142a185f0 and its atexit
// destructor 0x142b94330.
SettingT<GameSettingCollection> fCheckPositionFallDistance("fCheckPositionFallDistance", 72.0f);
}   // namespace f4m_142b94330

// @f4 0x142b94370
namespace f4m_142b94370 {
// src: PC_PDB_2019 0x142a18660: fCombatAbsoluteMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18660 and its atexit
// destructor 0x142b94370.
SettingT<GameSettingCollection> fCombatAbsoluteMaxRangeMult("fCombatAbsoluteMaxRangeMult", 1.5f);
}   // namespace f4m_142b94370

// @f4 0x142b943b0
namespace f4m_142b943b0 {
// src: PC_PDB_2019 0x142a186d0: fCombatAccuracyBlindFireMult. One definition, two functions: its dynamic initializer 0x142a186d0 and its atexit
// destructor 0x142b943b0.
SettingT<GameSettingCollection> fCombatAccuracyBlindFireMult("fCombatAccuracyBlindFireMult", 0.25f);
}   // namespace f4m_142b943b0

// @f4 0x142b943f0
namespace f4m_142b943f0 {
// src: PC_PDB_2019 0x142a18740: fCombatAccuracyGroupMultMax. One definition, two functions: its dynamic initializer 0x142a18740 and its atexit
// destructor 0x142b943f0.
SettingT<GameSettingCollection> fCombatAccuracyGroupMultMax("fCombatAccuracyGroupMultMax", 1.0f);
}   // namespace f4m_142b943f0

// @f4 0x142b94430
namespace f4m_142b94430 {
// src: PC_PDB_2019 0x142a187b0: fCombatAccuracyGroupMultMin. One definition, two functions: its dynamic initializer 0x142a187b0 and its atexit
// destructor 0x142b94430.
SettingT<GameSettingCollection> fCombatAccuracyGroupMultMin("fCombatAccuracyGroupMultMin", 1.0f);
}   // namespace f4m_142b94430

// @f4 0x142b94470
namespace f4m_142b94470 {
// src: PC_PDB_2019 0x142a18820: fCombatAccuracyTargetLostMult. One definition, two functions: its dynamic initializer 0x142a18820 and its atexit
// destructor 0x142b94470.
SettingT<GameSettingCollection> fCombatAccuracyTargetLostMult("fCombatAccuracyTargetLostMult", 0.0f);
}   // namespace f4m_142b94470

// @f4 0x142b944b0
namespace f4m_142b944b0 {
// src: PC_PDB_2019 0x142a18890: fCombatActiveCombatantAttackRangeDistance. One definition, two functions: its dynamic initializer 0x142a18890 and its atexit
// destructor 0x142b944b0.
SettingT<GameSettingCollection> fCombatActiveCombatantAttackRangeDistance("fCombatActiveCombatantAttackRangeDistance", 512.0f);
}   // namespace f4m_142b944b0

// @f4 0x142b944f0
namespace f4m_142b944f0 {
// src: PC_PDB_2019 0x142a18900: fCombatActiveCombatantLastSeenTime. One definition, two functions: its dynamic initializer 0x142a18900 and its atexit
// destructor 0x142b944f0.
SettingT<GameSettingCollection> fCombatActiveCombatantLastSeenTime("fCombatActiveCombatantLastSeenTime", 5.0f);
}   // namespace f4m_142b944f0

// @f4 0x142b94530
namespace f4m_142b94530 {
// src: PC_PDB_2019 0x142a18970: fCombatAdvanceNormalAttackChance. One definition, two functions: its dynamic initializer 0x142a18970 and its atexit
// destructor 0x142b94530.
SettingT<GameSettingCollection> fCombatAdvanceNormalAttackChance("fCombatAdvanceNormalAttackChance", 0.0f);
}   // namespace f4m_142b94530

// @f4 0x142b94570
namespace f4m_142b94570 {
// src: PC_PDB_2019 0x142a189e0: fCombatAttacksPerSecondMin. One definition, two functions: its dynamic initializer 0x142a189e0 and its atexit
// destructor 0x142b94570.
SettingT<GameSettingCollection> fCombatAttacksPerSecondMin("fCombatAttacksPerSecondMin", 0.001f);
}   // namespace f4m_142b94570

// @f4 0x142b945b0
namespace f4m_142b945b0 {
// src: PC_PDB_2019 0x142a18a50: fCombatAvoidThreatsChance. One definition, two functions: its dynamic initializer 0x142a18a50 and its atexit
// destructor 0x142b945b0.
SettingT<GameSettingCollection> fCombatAvoidThreatsChance("fCombatAvoidThreatsChance", 0.5f);
}   // namespace f4m_142b945b0

// @f4 0x142b945f0
namespace f4m_142b945f0 {
// src: PC_PDB_2019 0x142a18ac0: fCombatBashReach. One definition, two functions: its dynamic initializer 0x142a18ac0 and its atexit
// destructor 0x142b945f0.
SettingT<GameSettingCollection> fCombatBashReach("fCombatBashReach", 128.0f);
}   // namespace f4m_142b945f0

// @f4 0x142b94630
namespace f4m_142b94630 {
// src: PC_PDB_2019 0x142a18b30: fCombatBetweenAdvanceTimer. One definition, two functions: its dynamic initializer 0x142a18b30 and its atexit
// destructor 0x142b94630.
SettingT<GameSettingCollection> fCombatBetweenAdvanceTimer("fCombatBetweenAdvanceTimer", 2.0f);
}   // namespace f4m_142b94630

// @f4 0x142b94670
namespace f4m_142b94670 {
// src: PC_PDB_2019 0x142a18ba0: fCombatBoundWeaponDPSBonus. One definition, two functions: its dynamic initializer 0x142a18ba0 and its atexit
// destructor 0x142b94670.
SettingT<GameSettingCollection> fCombatBoundWeaponDPSBonus("fCombatBoundWeaponDPSBonus", 100000.0f);
}   // namespace f4m_142b94670

// @f4 0x142b946b0
namespace f4m_142b946b0 {
// src: PC_PDB_2019 0x142a18c10: fCombatBuffMaxTimer. One definition, two functions: its dynamic initializer 0x142a18c10 and its atexit
// destructor 0x142b946b0.
SettingT<GameSettingCollection> fCombatBuffMaxTimer("fCombatBuffMaxTimer", 6.0f);
}   // namespace f4m_142b946b0

// @f4 0x142b946f0
namespace f4m_142b946f0 {
// src: PC_PDB_2019 0x142a18c80: fCombatBuffStandoffTimer. One definition, two functions: its dynamic initializer 0x142a18c80 and its atexit
// destructor 0x142b946f0.
SettingT<GameSettingCollection> fCombatBuffStandoffTimer("fCombatBuffStandoffTimer", 3.0f);
}   // namespace f4m_142b946f0

// @f4 0x142b94730
namespace f4m_142b94730 {
// src: PC_PDB_2019 0x142a18cf0: fCombatClusterUpdateTime. One definition, two functions: its dynamic initializer 0x142a18cf0 and its atexit
// destructor 0x142b94730.
SettingT<GameSettingCollection> fCombatClusterUpdateTime("fCombatClusterUpdateTime", 1.0f);
}   // namespace f4m_142b94730

// @f4 0x142b94770
namespace f4m_142b94770 {
// src: PC_PDB_2019 0x142a18d60: fCombatCollectAlliesTimer. One definition, two functions: its dynamic initializer 0x142a18d60 and its atexit
// destructor 0x142b94770.
SettingT<GameSettingCollection> fCombatCollectAlliesTimer("fCombatCollectAlliesTimer", 1.0f);
}   // namespace f4m_142b94770

// @f4 0x142b947b0
namespace f4m_142b947b0 {
// src: PC_PDB_2019 0x142a18dd0: fCombatConfidenceModifierMax. One definition, two functions: its dynamic initializer 0x142a18dd0 and its atexit
// destructor 0x142b947b0.
SettingT<GameSettingCollection> fCombatConfidenceModifierMax("fCombatConfidenceModifierMax", 0.5f);
}   // namespace f4m_142b947b0

// @f4 0x142b947f0
namespace f4m_142b947f0 {
// src: PC_PDB_2019 0x142a18e40: fCombatConfidenceModifierMin. One definition, two functions: its dynamic initializer 0x142a18e40 and its atexit
// destructor 0x142b947f0.
SettingT<GameSettingCollection> fCombatConfidenceModifierMin("fCombatConfidenceModifierMin", -0.5f);
}   // namespace f4m_142b947f0

// @f4 0x142b94830
namespace f4m_142b94830 {
// src: PC_PDB_2019 0x142a18eb0: fCombatCoverMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18eb0 and its atexit
// destructor 0x142b94830.
SettingT<GameSettingCollection> fCombatCoverMaxRangeMult("fCombatCoverMaxRangeMult", 1.5f);
}   // namespace f4m_142b94830

// @f4 0x142b94870
namespace f4m_142b94870 {
// src: PC_PDB_2019 0x142a18f20: fCombatCurrentWeaponAbsoluteMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18f20 and its atexit
// destructor 0x142b94870.
SettingT<GameSettingCollection> fCombatCurrentWeaponAbsoluteMaxRangeMult("fCombatCurrentWeaponAbsoluteMaxRangeMult", 1.5f);
}   // namespace f4m_142b94870

// @f4 0x142b948b0
namespace f4m_142b948b0 {
// src: PC_PDB_2019 0x142a18f90: fCombatDamageBonusMeleeSneakingMult. One definition, two functions: its dynamic initializer 0x142a18f90 and its atexit
// destructor 0x142b948b0.
SettingT<GameSettingCollection> fCombatDamageBonusMeleeSneakingMult("fCombatDamageBonusMeleeSneakingMult", 5.0f);
}   // namespace f4m_142b948b0

// @f4 0x142b948f0
namespace f4m_142b948f0 {
// src: PC_PDB_2019 0x142a19000: fCombatDamageBonusSneakingMult. One definition, two functions: its dynamic initializer 0x142a19000 and its atexit
// destructor 0x142b948f0.
SettingT<GameSettingCollection> fCombatDamageBonusSneakingMult("fCombatDamageBonusSneakingMult", 1.0f);
}   // namespace f4m_142b948f0

// @f4 0x142b94930
namespace f4m_142b94930 {
// src: PC_PDB_2019 0x142a19070: fCombatDamageMeleeCrippledMultipleMult. One definition, two functions: its dynamic initializer 0x142a19070 and its atexit
// destructor 0x142b94930.
SettingT<GameSettingCollection> fCombatDamageMeleeCrippledMultipleMult("fCombatDamageMeleeCrippledMultipleMult", 0.33f);
}   // namespace f4m_142b94930

// @f4 0x142b94970
namespace f4m_142b94970 {
// src: PC_PDB_2019 0x142a190e0: fCombatDamageMeleeCrippledSingleMult. One definition, two functions: its dynamic initializer 0x142a190e0 and its atexit
// destructor 0x142b94970.
SettingT<GameSettingCollection> fCombatDamageMeleeCrippledSingleMult("fCombatDamageMeleeCrippledSingleMult", 0.67f);
}   // namespace f4m_142b94970

// @f4 0x142b949b0
namespace f4m_142b949b0 {
// src: PC_PDB_2019 0x142a19150: fCombatDamageScale. One definition, two functions: its dynamic initializer 0x142a19150 and its atexit
// destructor 0x142b949b0.
SettingT<GameSettingCollection> fCombatDamageScale("fCombatDamageScale", 0.5f);
}   // namespace f4m_142b949b0

// @f4 0x142b949f0
namespace f4m_142b949f0 {
// src: PC_PDB_2019 0x142a191c0: fCombatDeadActorHitConeMult. One definition, two functions: its dynamic initializer 0x142a191c0 and its atexit
// destructor 0x142b949f0.
SettingT<GameSettingCollection> fCombatDeadActorHitConeMult("fCombatDeadActorHitConeMult", 2.0f);
}   // namespace f4m_142b949f0

// @f4 0x142b94a30
namespace f4m_142b94a30 {
// src: PC_PDB_2019 0x142a19230: fCombatDetectionDialogueGlobalElapsedTime. One definition, two functions: its dynamic initializer 0x142a19230 and its atexit
// destructor 0x142b94a30.
SettingT<GameSettingCollection> fCombatDetectionDialogueGlobalElapsedTime("fCombatDetectionDialogueGlobalElapsedTime", 1.0f);
}   // namespace f4m_142b94a30

// @f4 0x142b94a70
namespace f4m_142b94a70 {
// src: PC_PDB_2019 0x142a192a0: fCombatDetectionDialogueIdleMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a192a0 and its atexit
// destructor 0x142b94a70.
SettingT<GameSettingCollection> fCombatDetectionDialogueIdleMaxElapsedTime("fCombatDetectionDialogueIdleMaxElapsedTime", 10.0f);
}   // namespace f4m_142b94a70

// @f4 0x142b94ab0
namespace f4m_142b94ab0 {
// src: PC_PDB_2019 0x142a19310: fCombatDetectionDialogueIdleMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19310 and its atexit
// destructor 0x142b94ab0.
SettingT<GameSettingCollection> fCombatDetectionDialogueIdleMinElapsedTime("fCombatDetectionDialogueIdleMinElapsedTime", 3.0f);
}   // namespace f4m_142b94ab0

// @f4 0x142b94af0
namespace f4m_142b94af0 {
// src: PC_PDB_2019 0x142a19380: fCombatDetectionDialogueLostAttackMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19380 and its atexit
// destructor 0x142b94af0.
SettingT<GameSettingCollection> fCombatDetectionDialogueLostAttackMinElapsedTime("fCombatDetectionDialogueLostAttackMinElapsedTime", 5.0f);
}   // namespace f4m_142b94af0

// @f4 0x142b94b30
namespace f4m_142b94b30 {
// src: PC_PDB_2019 0x142a193f0: fCombatDetectionDialogueMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a193f0 and its atexit
// destructor 0x142b94b30.
SettingT<GameSettingCollection> fCombatDetectionDialogueMaxElapsedTime("fCombatDetectionDialogueMaxElapsedTime", 3.0f);
}   // namespace f4m_142b94b30

// @f4 0x142b94b70
namespace f4m_142b94b70 {
// src: PC_PDB_2019 0x142a19460: fCombatDetectionDialogueMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19460 and its atexit
// destructor 0x142b94b70.
SettingT<GameSettingCollection> fCombatDetectionDialogueMinElapsedTime("fCombatDetectionDialogueMinElapsedTime", 1.0f);
}   // namespace f4m_142b94b70

// @f4 0x142b94bb0
namespace f4m_142b94bb0 {
// src: PC_PDB_2019 0x142a194d0: fCombatDialogueAllyKilledDistanceMult. One definition, two functions: its dynamic initializer 0x142a194d0 and its atexit
// destructor 0x142b94bb0.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledDistanceMult("fCombatDialogueAllyKilledDistanceMult", 0.75f);
}   // namespace f4m_142b94bb0

// @f4 0x142b94bf0
namespace f4m_142b94bf0 {
// src: PC_PDB_2019 0x142a19540: fCombatDialogueAllyKilledMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19540 and its atexit
// destructor 0x142b94bf0.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledMaxElapsedTime("fCombatDialogueAllyKilledMaxElapsedTime", 5.0f);
}   // namespace f4m_142b94bf0

// @f4 0x142b94c30
namespace f4m_142b94c30 {
// src: PC_PDB_2019 0x142a195b0: fCombatDialogueAllyKilledMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a195b0 and its atexit
// destructor 0x142b94c30.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledMinElapsedTime("fCombatDialogueAllyKilledMinElapsedTime", 3.0f);
}   // namespace f4m_142b94c30

// @f4 0x142b94c70
namespace f4m_142b94c70 {
// src: PC_PDB_2019 0x142a19620: fCombatDialogueAttackDistanceMult. One definition, two functions: its dynamic initializer 0x142a19620 and its atexit
// destructor 0x142b94c70.
SettingT<GameSettingCollection> fCombatDialogueAttackDistanceMult("fCombatDialogueAttackDistanceMult", 0.33f);
}   // namespace f4m_142b94c70

// @f4 0x142b94cb0
namespace f4m_142b94cb0 {
// src: PC_PDB_2019 0x142a19690: fCombatDialogueAttackMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19690 and its atexit
// destructor 0x142b94cb0.
SettingT<GameSettingCollection> fCombatDialogueAttackMaxElapsedTime("fCombatDialogueAttackMaxElapsedTime", 5.0f);
}   // namespace f4m_142b94cb0

// @f4 0x142b94cf0
namespace f4m_142b94cf0 {
// src: PC_PDB_2019 0x142a19700: fCombatDialogueAttackMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19700 and its atexit
// destructor 0x142b94cf0.
SettingT<GameSettingCollection> fCombatDialogueAttackMinElapsedTime("fCombatDialogueAttackMinElapsedTime", 1.0f);
}   // namespace f4m_142b94cf0

// @f4 0x142b94d30
namespace f4m_142b94d30 {
// src: PC_PDB_2019 0x142a19770: fCombatDialogueAvoidThreatDistanceMult. One definition, two functions: its dynamic initializer 0x142a19770 and its atexit
// destructor 0x142b94d30.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatDistanceMult("fCombatDialogueAvoidThreatDistanceMult", 1.0f);
}   // namespace f4m_142b94d30

// @f4 0x142b94d70
namespace f4m_142b94d70 {
// src: PC_PDB_2019 0x142a197e0: fCombatDialogueAvoidThreatMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a197e0 and its atexit
// destructor 0x142b94d70.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatMaxElapsedTime("fCombatDialogueAvoidThreatMaxElapsedTime", 5.0f);
}   // namespace f4m_142b94d70

// @f4 0x142b94db0
namespace f4m_142b94db0 {
// src: PC_PDB_2019 0x142a19850: fCombatDialogueAvoidThreatMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19850 and its atexit
// destructor 0x142b94db0.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatMinElapsedTime("fCombatDialogueAvoidThreatMinElapsedTime", 3.0f);
}   // namespace f4m_142b94db0

// @f4 0x142b94df0
namespace f4m_142b94df0 {
// src: PC_PDB_2019 0x142a198c0: fCombatDialogueBashDistanceMult. One definition, two functions: its dynamic initializer 0x142a198c0 and its atexit
// destructor 0x142b94df0.
SettingT<GameSettingCollection> fCombatDialogueBashDistanceMult("fCombatDialogueBashDistanceMult", 0.33f);
}   // namespace f4m_142b94df0

// @f4 0x142b94e30
namespace f4m_142b94e30 {
// src: PC_PDB_2019 0x142a19930: fCombatDialogueBleedOutMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19930 and its atexit
// destructor 0x142b94e30.
SettingT<GameSettingCollection> fCombatDialogueBleedOutMaxElapsedTime("fCombatDialogueBleedOutMaxElapsedTime", 5.0f);
}   // namespace f4m_142b94e30

// @f4 0x142b94e70
namespace f4m_142b94e70 {
// src: PC_PDB_2019 0x142a199a0: fCombatDialogueBleedOutMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a199a0 and its atexit
// destructor 0x142b94e70.
SettingT<GameSettingCollection> fCombatDialogueBleedOutMinElapsedTime("fCombatDialogueBleedOutMinElapsedTime", 1.0f);
}   // namespace f4m_142b94e70

// @f4 0x142b94eb0
namespace f4m_142b94eb0 {
// src: PC_PDB_2019 0x142a19a10: fCombatDialogueBleedoutDistanceMult. One definition, two functions: its dynamic initializer 0x142a19a10 and its atexit
// destructor 0x142b94eb0.
SettingT<GameSettingCollection> fCombatDialogueBleedoutDistanceMult("fCombatDialogueBleedoutDistanceMult", 0.75f);
}   // namespace f4m_142b94eb0

// @f4 0x142b94ef0
namespace f4m_142b94ef0 {
// src: PC_PDB_2019 0x142a19a80: fCombatDialogueBlockDistanceMult. One definition, two functions: its dynamic initializer 0x142a19a80 and its atexit
// destructor 0x142b94ef0.
SettingT<GameSettingCollection> fCombatDialogueBlockDistanceMult("fCombatDialogueBlockDistanceMult", 0.33f);
}   // namespace f4m_142b94ef0

// @f4 0x142b94f30
namespace f4m_142b94f30 {
// src: PC_PDB_2019 0x142a19af0: fCombatDialogueDeathDistanceMult. One definition, two functions: its dynamic initializer 0x142a19af0 and its atexit
// destructor 0x142b94f30.
SettingT<GameSettingCollection> fCombatDialogueDeathDistanceMult("fCombatDialogueDeathDistanceMult", 1.0f);
}   // namespace f4m_142b94f30

// @f4 0x142b94f70
namespace f4m_142b94f70 {
// src: PC_PDB_2019 0x142a19b60: fCombatDialogueFleeDistanceMult. One definition, two functions: its dynamic initializer 0x142a19b60 and its atexit
// destructor 0x142b94f70.
SettingT<GameSettingCollection> fCombatDialogueFleeDistanceMult("fCombatDialogueFleeDistanceMult", 1.0f);
}   // namespace f4m_142b94f70

// @f4 0x142b94fb0
namespace f4m_142b94fb0 {
// src: PC_PDB_2019 0x142a19bd0: fCombatDialogueFleeMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19bd0 and its atexit
// destructor 0x142b94fb0.
SettingT<GameSettingCollection> fCombatDialogueFleeMaxElapsedTime("fCombatDialogueFleeMaxElapsedTime", 5.0f);
}   // namespace f4m_142b94fb0

// @f4 0x142b94ff0
namespace f4m_142b94ff0 {
// src: PC_PDB_2019 0x142a19c40: fCombatDialogueFleeMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19c40 and its atexit
// destructor 0x142b94ff0.
SettingT<GameSettingCollection> fCombatDialogueFleeMinElapsedTime("fCombatDialogueFleeMinElapsedTime", 3.0f);
}   // namespace f4m_142b94ff0
