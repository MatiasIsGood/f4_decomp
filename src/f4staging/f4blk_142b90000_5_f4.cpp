// src/f4staging/f4blk_142b90000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b95030
namespace f4m_142b95030 {
// src: PC_PDB_2019 0x142a19cb0: fCombatDialogueHitDistanceMult. One definition, two functions: its dynamic initializer 0x142a19cb0 and its atexit
// destructor 0x142b95030.
SettingT<GameSettingCollection> fCombatDialogueHitDistanceMult("fCombatDialogueHitDistanceMult", 0.5f);
}   // namespace f4m_142b95030

// @f4 0x142b95070
namespace f4m_142b95070 {
// src: PC_PDB_2019 0x142a19d20: fCombatDialoguePowerAttackDistanceMult. One definition, two functions: its dynamic initializer 0x142a19d20 and its atexit
// destructor 0x142b95070.
SettingT<GameSettingCollection> fCombatDialoguePowerAttackDistanceMult("fCombatDialoguePowerAttackDistanceMult", 0.5f);
}   // namespace f4m_142b95070

// @f4 0x142b950b0
namespace f4m_142b950b0 {
// src: PC_PDB_2019 0x142a19d90: fCombatDialogueStandardDistanceMult. One definition, two functions: its dynamic initializer 0x142a19d90 and its atexit
// destructor 0x142b950b0.
SettingT<GameSettingCollection> fCombatDialogueStandardDistanceMult("fCombatDialogueStandardDistanceMult", 1.0f);
}   // namespace f4m_142b950b0

// @f4 0x142b950f0
namespace f4m_142b950f0 {
// src: PC_PDB_2019 0x142a19e00: fCombatDialogueStandardMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19e00 and its atexit
// destructor 0x142b950f0.
SettingT<GameSettingCollection> fCombatDialogueStandardMaxElapsedTime("fCombatDialogueStandardMaxElapsedTime", 5.0f);
}   // namespace f4m_142b950f0

// @f4 0x142b95130
namespace f4m_142b95130 {
// src: PC_PDB_2019 0x142a19e70: fCombatDialogueStandardMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19e70 and its atexit
// destructor 0x142b95130.
SettingT<GameSettingCollection> fCombatDialogueStandardMinElapsedTime("fCombatDialogueStandardMinElapsedTime", 3.0f);
}   // namespace f4m_142b95130

// @f4 0x142b95170
namespace f4m_142b95170 {
// src: PC_PDB_2019 0x142a19ee0: fCombatDialogueTauntDistanceMult. One definition, two functions: its dynamic initializer 0x142a19ee0 and its atexit
// destructor 0x142b95170.
SettingT<GameSettingCollection> fCombatDialogueTauntDistanceMult("fCombatDialogueTauntDistanceMult", 0.75f);
}   // namespace f4m_142b95170

// @f4 0x142b951b0
namespace f4m_142b951b0 {
// src: PC_PDB_2019 0x142a19f50: fCombatDialogueTauntMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19f50 and its atexit
// destructor 0x142b951b0.
SettingT<GameSettingCollection> fCombatDialogueTauntMaxElapsedTime("fCombatDialogueTauntMaxElapsedTime", 10.0f);
}   // namespace f4m_142b951b0

// @f4 0x142b951f0
namespace f4m_142b951f0 {
// src: PC_PDB_2019 0x142a19fc0: fCombatDialogueTauntMaxRetryTime. One definition, two functions: its dynamic initializer 0x142a19fc0 and its atexit
// destructor 0x142b951f0.
SettingT<GameSettingCollection> fCombatDialogueTauntMaxRetryTime("fCombatDialogueTauntMaxRetryTime", 1.0f);
}   // namespace f4m_142b951f0

// @f4 0x142b95230
namespace f4m_142b95230 {
// src: PC_PDB_2019 0x142a1a030: fCombatDialogueTauntMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a1a030 and its atexit
// destructor 0x142b95230.
SettingT<GameSettingCollection> fCombatDialogueTauntMinElapsedTime("fCombatDialogueTauntMinElapsedTime", 3.0f);
}   // namespace f4m_142b95230

// @f4 0x142b95270
namespace f4m_142b95270 {
// src: PC_PDB_2019 0x142a1a0a0: fCombatDialogueTauntMinRetryTime. One definition, two functions: its dynamic initializer 0x142a1a0a0 and its atexit
// destructor 0x142b95270.
SettingT<GameSettingCollection> fCombatDialogueTauntMinRetryTime("fCombatDialogueTauntMinRetryTime", 0.25f);
}   // namespace f4m_142b95270

// @f4 0x142b952b0
namespace f4m_142b952b0 {
// src: PC_PDB_2019 0x142a1a110: fCombatDisarmedFindBetterWeaponInitialTime. One definition, two functions: its dynamic initializer 0x142a1a110 and its atexit
// destructor 0x142b952b0.
SettingT<GameSettingCollection> fCombatDisarmedFindBetterWeaponInitialTime("fCombatDisarmedFindBetterWeaponInitialTime", 1.0f);
}   // namespace f4m_142b952b0

// @f4 0x142b952f0
namespace f4m_142b952f0 {
// src: PC_PDB_2019 0x142a1a180: fCombatDisarmedFindBetterWeaponTime. One definition, two functions: its dynamic initializer 0x142a1a180 and its atexit
// destructor 0x142b952f0.
SettingT<GameSettingCollection> fCombatDisarmedFindBetterWeaponTime("fCombatDisarmedFindBetterWeaponTime", 2.5f);
}   // namespace f4m_142b952f0

// @f4 0x142b95330
namespace f4m_142b95330 {
// src: PC_PDB_2019 0x142a1a1f0: fCombatDismemberedHomeRunHeadLift. One definition, two functions: its dynamic initializer 0x142a1a1f0 and its atexit
// destructor 0x142b95330.
SettingT<GameSettingCollection> fCombatDismemberedHomeRunHeadLift("fCombatDismemberedHomeRunHeadLift", 0.4f);
}   // namespace f4m_142b95330

// @f4 0x142b95370
namespace f4m_142b95370 {
// src: PC_PDB_2019 0x142a1a260: fCombatDismemberedHomeRunHeadVelocity. One definition, two functions: its dynamic initializer 0x142a1a260 and its atexit
// destructor 0x142b95370.
SettingT<GameSettingCollection> fCombatDismemberedHomeRunHeadVelocity("fCombatDismemberedHomeRunHeadVelocity", 750.0f);
}   // namespace f4m_142b95370

// @f4 0x142b953b0
namespace f4m_142b953b0 {
// src: PC_PDB_2019 0x142a1a2d0: fCombatDismemberedLimbVelocity. One definition, two functions: its dynamic initializer 0x142a1a2d0 and its atexit
// destructor 0x142b953b0.
SettingT<GameSettingCollection> fCombatDismemberedLimbVelocity("fCombatDismemberedLimbVelocity", 150.0f);
}   // namespace f4m_142b953b0

// @f4 0x142b953f0
namespace f4m_142b953f0 {
// src: PC_PDB_2019 0x142a1a340: fCombatDistance. One definition, two functions: its dynamic initializer 0x142a1a340 and its atexit
// destructor 0x142b953f0.
SettingT<GameSettingCollection> fCombatDistance("fCombatDistance", 128.0f);
}   // namespace f4m_142b953f0

// @f4 0x142b95430
namespace f4m_142b95430 {
// src: PC_PDB_2019 0x142a1a3b0: fCombatDistanceMin. One definition, two functions: its dynamic initializer 0x142a1a3b0 and its atexit
// destructor 0x142b95430.
SettingT<GameSettingCollection> fCombatDistanceMin("fCombatDistanceMin", 400.0f);
}   // namespace f4m_142b95430

// @f4 0x142b95470
namespace f4m_142b95470 {
// src: PC_PDB_2019 0x142a1a420: fCombatEnvironmentBloodChance. One definition, two functions: its dynamic initializer 0x142a1a420 and its atexit
// destructor 0x142b95470.
SettingT<GameSettingCollection> fCombatEnvironmentBloodChance("fCombatEnvironmentBloodChance", 0.75f);
}   // namespace f4m_142b95470

// @f4 0x142b954b0
namespace f4m_142b954b0 {
// src: PC_PDB_2019 0x142a1a490: fCombatExplosionStaggerPowerThreshold. One definition, two functions: its dynamic initializer 0x142a1a490 and its atexit
// destructor 0x142b954b0.
SettingT<GameSettingCollection> fCombatExplosionStaggerPowerThreshold("fCombatExplosionStaggerPowerThreshold", 0.25f);
}   // namespace f4m_142b954b0

// @f4 0x142b954f0
namespace f4m_142b954f0 {
// src: PC_PDB_2019 0x142a1a500: fCombatFindBetterWeaponTime. One definition, two functions: its dynamic initializer 0x142a1a500 and its atexit
// destructor 0x142b954f0.
SettingT<GameSettingCollection> fCombatFindBetterWeaponTime("fCombatFindBetterWeaponTime", 5.0f);
}   // namespace f4m_142b954f0

// @f4 0x142b95530
namespace f4m_142b95530 {
// src: PC_PDB_2019 0x142a1a570: fCombatFiringArcStationaryTurnMult. One definition, two functions: its dynamic initializer 0x142a1a570 and its atexit
// destructor 0x142b95530.
SettingT<GameSettingCollection> fCombatFiringArcStationaryTurnMult("fCombatFiringArcStationaryTurnMult", 0.75f);
}   // namespace f4m_142b95530

// @f4 0x142b95570
namespace f4m_142b95570 {
// src: PC_PDB_2019 0x142a1a5e0: fCombatFollowRadiusBase. One definition, two functions: its dynamic initializer 0x142a1a5e0 and its atexit
// destructor 0x142b95570.
SettingT<GameSettingCollection> fCombatFollowRadiusBase("fCombatFollowRadiusBase", 512.0f);
}   // namespace f4m_142b95570

// @f4 0x142b955b0
namespace f4m_142b955b0 {
// src: PC_PDB_2019 0x142a1a650: fCombatFollowRadiusMin. One definition, two functions: its dynamic initializer 0x142a1a650 and its atexit
// destructor 0x142b955b0.
SettingT<GameSettingCollection> fCombatFollowRadiusMin("fCombatFollowRadiusMin", 512.0f);
}   // namespace f4m_142b955b0

// @f4 0x142b955f0
namespace f4m_142b955f0 {
// src: PC_PDB_2019 0x142a1a6c0: fCombatFollowRadiusMult. One definition, two functions: its dynamic initializer 0x142a1a6c0 and its atexit
// destructor 0x142b955f0.
SettingT<GameSettingCollection> fCombatFollowRadiusMult("fCombatFollowRadiusMult", 3.0f);
}   // namespace f4m_142b955f0

// @f4 0x142b95630
namespace f4m_142b95630 {
// src: PC_PDB_2019 0x142a1a730: fCombatFollowSneakFollowRadius. One definition, two functions: its dynamic initializer 0x142a1a730 and its atexit
// destructor 0x142b95630.
SettingT<GameSettingCollection> fCombatFollowSneakFollowRadius("fCombatFollowSneakFollowRadius", 512.0f);
}   // namespace f4m_142b95630

// @f4 0x142b95670
namespace f4m_142b95670 {
// src: PC_PDB_2019 0x142a1a7a0: fCombatForwardAttackChance. One definition, two functions: its dynamic initializer 0x142a1a7a0 and its atexit
// destructor 0x142b95670.
SettingT<GameSettingCollection> fCombatForwardAttackChance("fCombatForwardAttackChance", 0.25f);
}   // namespace f4m_142b95670

// @f4 0x142b956b0
namespace f4m_142b956b0 {
// src: PC_PDB_2019 0x142a1a810: fCombatGiantCreatureReachMult. One definition, two functions: its dynamic initializer 0x142a1a810 and its atexit
// destructor 0x142b956b0.
SettingT<GameSettingCollection> fCombatGiantCreatureReachMult("fCombatGiantCreatureReachMult", 2.0f);
}   // namespace f4m_142b956b0

// @f4 0x142b956f0
namespace f4m_142b956f0 {
// src: PC_PDB_2019 0x142a1a880: fCombatGrenadeBounceTimeMax. One definition, two functions: its dynamic initializer 0x142a1a880 and its atexit
// destructor 0x142b956f0.
SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMax("fCombatGrenadeBounceTimeMax", 5.0f);
}   // namespace f4m_142b956f0

// @f4 0x142b95730
namespace f4m_142b95730 {
// src: PC_PDB_2019 0x142a1a8f0: fCombatGrenadeBounceTimeMin. One definition, two functions: its dynamic initializer 0x142a1a8f0 and its atexit
// destructor 0x142b95730.
SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMin("fCombatGrenadeBounceTimeMin", 0.5f);
}   // namespace f4m_142b95730

// @f4 0x142b95770
namespace f4m_142b95770 {
// src: PC_PDB_2019 0x142a1a960: fCombatGroupCombatStrengthUpdateTime. One definition, two functions: its dynamic initializer 0x142a1a960 and its atexit
// destructor 0x142b95770.
SettingT<GameSettingCollection> fCombatGroupCombatStrengthUpdateTime("fCombatGroupCombatStrengthUpdateTime", 2.0f);
}   // namespace f4m_142b95770

// @f4 0x142b957b0
namespace f4m_142b957b0 {
// src: PC_PDB_2019 0x142a1a9d0: fCombatGroupCombatStrengthUpdateTimeLimit. One definition, two functions: its dynamic initializer 0x142a1a9d0 and its atexit
// destructor 0x142b957b0.
SettingT<GameSettingCollection> fCombatGroupCombatStrengthUpdateTimeLimit("fCombatGroupCombatStrengthUpdateTimeLimit", 0.05f);
}   // namespace f4m_142b957b0

// @f4 0x142b957f0
namespace f4m_142b957f0 {
// src: PC_PDB_2019 0x142a1aa40: fCombatGuardFollowBufferDistance. One definition, two functions: its dynamic initializer 0x142a1aa40 and its atexit
// destructor 0x142b957f0.
SettingT<GameSettingCollection> fCombatGuardFollowBufferDistance("fCombatGuardFollowBufferDistance", 384.0f);
}   // namespace f4m_142b957f0

// @f4 0x142b95830
namespace f4m_142b95830 {
// src: PC_PDB_2019 0x142a1aab0: fCombatGuardRadiusMin. One definition, two functions: its dynamic initializer 0x142a1aab0 and its atexit
// destructor 0x142b95830.
SettingT<GameSettingCollection> fCombatGuardRadiusMin("fCombatGuardRadiusMin", 384.0f);
}   // namespace f4m_142b95830

// @f4 0x142b95870
namespace f4m_142b95870 {
// src: PC_PDB_2019 0x142a1ab20: fCombatGuardRadiusMult. One definition, two functions: its dynamic initializer 0x142a1ab20 and its atexit
// destructor 0x142b95870.
SettingT<GameSettingCollection> fCombatGuardRadiusMult("fCombatGuardRadiusMult", 1.5f);
}   // namespace f4m_142b95870

// @f4 0x142b958b0
namespace f4m_142b958b0 {
// src: PC_PDB_2019 0x142a1ab90: fCombatHitConeAngle. One definition, two functions: its dynamic initializer 0x142a1ab90 and its atexit
// destructor 0x142b958b0.
SettingT<GameSettingCollection> fCombatHitConeAngle("fCombatHitConeAngle", 35.0f);
}   // namespace f4m_142b958b0

// @f4 0x142b958f0
namespace f4m_142b958f0 {
// src: PC_PDB_2019 0x142a1ac00: fCombatInTheWayTimer. One definition, two functions: its dynamic initializer 0x142a1ac00 and its atexit
// destructor 0x142b958f0.
SettingT<GameSettingCollection> fCombatInTheWayTimer("fCombatInTheWayTimer", 1.0f);
}   // namespace f4m_142b958f0

// @f4 0x142b95930
namespace f4m_142b95930 {
// src: PC_PDB_2019 0x142a1ac70: fCombatInventoryUpdateTimer. One definition, two functions: its dynamic initializer 0x142a1ac70 and its atexit
// destructor 0x142b95930.
SettingT<GameSettingCollection> fCombatInventoryUpdateTimer("fCombatInventoryUpdateTimer", 5.0f);
}   // namespace f4m_142b95930

// @f4 0x142b95970
namespace f4m_142b95970 {
// src: PC_PDB_2019 0x142a1ace0: fCombatIronSightsDistance. One definition, two functions: its dynamic initializer 0x142a1ace0 and its atexit
// destructor 0x142b95970.
SettingT<GameSettingCollection> fCombatIronSightsDistance("fCombatIronSightsDistance", 512.0f);
}   // namespace f4m_142b95970

// @f4 0x142b959b0
namespace f4m_142b959b0 {
// src: PC_PDB_2019 0x142a1ad50: fCombatIronSightsRangeMult. One definition, two functions: its dynamic initializer 0x142a1ad50 and its atexit
// destructor 0x142b959b0.
SettingT<GameSettingCollection> fCombatIronSightsRangeMult("fCombatIronSightsRangeMult", 5.0f);
}   // namespace f4m_142b959b0

// @f4 0x142b959f0
namespace f4m_142b959f0 {
// src: PC_PDB_2019 0x142a1adc0: fCombatItemBuffTimer. One definition, two functions: its dynamic initializer 0x142a1adc0 and its atexit
// destructor 0x142b959f0.
SettingT<GameSettingCollection> fCombatItemBuffTimer("fCombatItemBuffTimer", 45.0f);
}   // namespace f4m_142b959f0

// @f4 0x142b95a30
namespace f4m_142b95a30 {
// src: PC_PDB_2019 0x142a1ae30: fCombatItemRestoreTimer. One definition, two functions: its dynamic initializer 0x142a1ae30 and its atexit
// destructor 0x142b95a30.
SettingT<GameSettingCollection> fCombatItemRestoreTimer("fCombatItemRestoreTimer", 30.0f);
}   // namespace f4m_142b95a30

// @f4 0x142b95a70
namespace f4m_142b95a70 {
// src: PC_PDB_2019 0x142a1aea0: fCombatKillMoveDamageMult. One definition, two functions: its dynamic initializer 0x142a1aea0 and its atexit
// destructor 0x142b95a70.
SettingT<GameSettingCollection> fCombatKillMoveDamageMult("fCombatKillMoveDamageMult", 10.0f);
}   // namespace f4m_142b95a70

// @f4 0x142b95ab0
namespace f4m_142b95ab0 {
// src: PC_PDB_2019 0x142a1af10: fCombatLineOfSightTimer. One definition, two functions: its dynamic initializer 0x142a1af10 and its atexit
// destructor 0x142b95ab0.
SettingT<GameSettingCollection> fCombatLineOfSightTimer("fCombatLineOfSightTimer", 0.25f);
}   // namespace f4m_142b95ab0

// @f4 0x142b95af0
namespace f4m_142b95af0 {
// src: PC_PDB_2019 0x142a1af80: fCombatLocationTargetRadiusMin. One definition, two functions: its dynamic initializer 0x142a1af80 and its atexit
// destructor 0x142b95af0.
SettingT<GameSettingCollection> fCombatLocationTargetRadiusMin("fCombatLocationTargetRadiusMin", 10.0f);
}   // namespace f4m_142b95af0

// @f4 0x142b95b30
namespace f4m_142b95b30 {
// src: PC_PDB_2019 0x142a1aff0: fCombatLowFleeingTargetHitPercent. One definition, two functions: its dynamic initializer 0x142a1aff0 and its atexit
// destructor 0x142b95b30.
SettingT<GameSettingCollection> fCombatLowFleeingTargetHitPercent("fCombatLowFleeingTargetHitPercent", 0.25f);
}   // namespace f4m_142b95b30

// @f4 0x142b95b70
namespace f4m_142b95b70 {
// src: PC_PDB_2019 0x142a1b060: fCombatLowMaxAttackDistance. One definition, two functions: its dynamic initializer 0x142a1b060 and its atexit
// destructor 0x142b95b70.
SettingT<GameSettingCollection> fCombatLowMaxAttackDistance("fCombatLowMaxAttackDistance", 2048.0f);
}   // namespace f4m_142b95b70

// @f4 0x142b95bb0
namespace f4m_142b95bb0 {
// src: PC_PDB_2019 0x142a1b0d0: fCombatLowTargetHitPercent. One definition, two functions: its dynamic initializer 0x142a1b0d0 and its atexit
// destructor 0x142b95bb0.
SettingT<GameSettingCollection> fCombatLowTargetHitPercent("fCombatLowTargetHitPercent", 0.5f);
}   // namespace f4m_142b95bb0

// @f4 0x142b95bf0
namespace f4m_142b95bf0 {
// src: PC_PDB_2019 0x142a1b140: fCombatMaxHoldScore. One definition, two functions: its dynamic initializer 0x142a1b140 and its atexit
// destructor 0x142b95bf0.
SettingT<GameSettingCollection> fCombatMaxHoldScore("fCombatMaxHoldScore", 30.0f);
}   // namespace f4m_142b95bf0

// @f4 0x142b95c30
namespace f4m_142b95c30 {
// src: PC_PDB_2019 0x142a1b1b0: fCombatMeleeStrikeAngleDeadPenalty. One definition, two functions: its dynamic initializer 0x142a1b1b0 and its atexit
// destructor 0x142b95c30.
SettingT<GameSettingCollection> fCombatMeleeStrikeAngleDeadPenalty("fCombatMeleeStrikeAngleDeadPenalty", 30.0f);
}   // namespace f4m_142b95c30

// @f4 0x142b95c70
namespace f4m_142b95c70 {
// src: PC_PDB_2019 0x142a1b220: fCombatMeleeStrikeAngleNonHostilePenalty. One definition, two functions: its dynamic initializer 0x142a1b220 and its atexit
// destructor 0x142b95c70.
SettingT<GameSettingCollection> fCombatMeleeStrikeAngleNonHostilePenalty("fCombatMeleeStrikeAngleNonHostilePenalty", 15.0f);
}   // namespace f4m_142b95c70

// @f4 0x142b95cb0
namespace f4m_142b95cb0 {
// src: PC_PDB_2019 0x142a1b290: fCombatMinEngageDistance. One definition, two functions: its dynamic initializer 0x142a1b290 and its atexit
// destructor 0x142b95cb0.
SettingT<GameSettingCollection> fCombatMinEngageDistance("fCombatMinEngageDistance", 64.0f);
}   // namespace f4m_142b95cb0

// @f4 0x142b95cf0
namespace f4m_142b95cf0 {
// src: PC_PDB_2019 0x142a1b300: fCombatMissileImpaleDepth. One definition, two functions: its dynamic initializer 0x142a1b300 and its atexit
// destructor 0x142b95cf0.
SettingT<GameSettingCollection> fCombatMissileImpaleDepth("fCombatMissileImpaleDepth", -4.0f);
}   // namespace f4m_142b95cf0

// @f4 0x142b95d30
namespace f4m_142b95d30 {
// src: PC_PDB_2019 0x142a1b370: fCombatMissileLimbOffset. One definition, two functions: its dynamic initializer 0x142a1b370 and its atexit
// destructor 0x142b95d30.
SettingT<GameSettingCollection> fCombatMissileLimbOffset("fCombatMissileLimbOffset", 4.0f);
}   // namespace f4m_142b95d30

// @f4 0x142b95d70
namespace f4m_142b95d70 {
// src: PC_PDB_2019 0x142a1b3e0: fCombatMissileStickDepth. One definition, two functions: its dynamic initializer 0x142a1b3e0 and its atexit
// destructor 0x142b95d70.
SettingT<GameSettingCollection> fCombatMissileStickDepth("fCombatMissileStickDepth", 2.0f);
}   // namespace f4m_142b95d70

// @f4 0x142b95db0
namespace f4m_142b95db0 {
// src: PC_PDB_2019 0x142a1b450: fCombatMonitorBuffsTimer. One definition, two functions: its dynamic initializer 0x142a1b450 and its atexit
// destructor 0x142b95db0.
SettingT<GameSettingCollection> fCombatMonitorBuffsTimer("fCombatMonitorBuffsTimer", 3.0f);
}   // namespace f4m_142b95db0

// @f4 0x142b95df0
namespace f4m_142b95df0 {
// src: PC_PDB_2019 0x142a1b4c0: fCombatMoveToActorBufferDistance. One definition, two functions: its dynamic initializer 0x142a1b4c0 and its atexit
// destructor 0x142b95df0.
SettingT<GameSettingCollection> fCombatMoveToActorBufferDistance("fCombatMoveToActorBufferDistance", 64.0f);
}   // namespace f4m_142b95df0

// @f4 0x142b95e30
namespace f4m_142b95e30 {
// src: PC_PDB_2019 0x142a1b530: fCombatMusicGroupThreatRatioMax. One definition, two functions: its dynamic initializer 0x142a1b530 and its atexit
// destructor 0x142b95e30.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMax("fCombatMusicGroupThreatRatioMax", 2.0f);
}   // namespace f4m_142b95e30

// @f4 0x142b95e70
namespace f4m_142b95e70 {
// src: PC_PDB_2019 0x142a1b5a0: fCombatMusicGroupThreatRatioMin. One definition, two functions: its dynamic initializer 0x142a1b5a0 and its atexit
// destructor 0x142b95e70.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMin("fCombatMusicGroupThreatRatioMin", 0.5f);
}   // namespace f4m_142b95e70

// @f4 0x142b95eb0
namespace f4m_142b95eb0 {
// src: PC_PDB_2019 0x142a1b610: fCombatMusicGroupThreatRatioTimer. One definition, two functions: its dynamic initializer 0x142a1b610 and its atexit
// destructor 0x142b95eb0.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioTimer("fCombatMusicGroupThreatRatioTimer", 1.0f);
}   // namespace f4m_142b95eb0

// @f4 0x142b95ef0
namespace f4m_142b95ef0 {
// src: PC_PDB_2019 0x142a1b680: fCombatMusicNearCombatInnerRadius. One definition, two functions: its dynamic initializer 0x142a1b680 and its atexit
// destructor 0x142b95ef0.
SettingT<GameSettingCollection> fCombatMusicNearCombatInnerRadius("fCombatMusicNearCombatInnerRadius", 2500.0f);
}   // namespace f4m_142b95ef0

// @f4 0x142b95f30
namespace f4m_142b95f30 {
// src: PC_PDB_2019 0x142a1b6f0: fCombatMusicNearCombatOuterRadius. One definition, two functions: its dynamic initializer 0x142a1b6f0 and its atexit
// destructor 0x142b95f30.
SettingT<GameSettingCollection> fCombatMusicNearCombatOuterRadius("fCombatMusicNearCombatOuterRadius", 3500.0f);
}   // namespace f4m_142b95f30

// @f4 0x142b95f70
namespace f4m_142b95f70 {
// src: PC_PDB_2019 0x142a1b760: fCombatMusicPlayerCombatStrengthCap. One definition, two functions: its dynamic initializer 0x142a1b760 and its atexit
// destructor 0x142b95f70.
SettingT<GameSettingCollection> fCombatMusicPlayerCombatStrengthCap("fCombatMusicPlayerCombatStrengthCap", 35000.0f);
}   // namespace f4m_142b95f70

// @f4 0x142b95fb0
namespace f4m_142b95fb0 {
// src: PC_PDB_2019 0x142a1b7d0: fCombatMusicPlayerNearStrengthMult. One definition, two functions: its dynamic initializer 0x142a1b7d0 and its atexit
// destructor 0x142b95fb0.
SettingT<GameSettingCollection> fCombatMusicPlayerNearStrengthMult("fCombatMusicPlayerNearStrengthMult", 1.0f);
}   // namespace f4m_142b95fb0

// @f4 0x142b95ff0
namespace f4m_142b95ff0 {
// src: PC_PDB_2019 0x142a1b840: fCombatMusicPlayerTargetedThreatRatio. One definition, two functions: its dynamic initializer 0x142a1b840 and its atexit
// destructor 0x142b95ff0.
SettingT<GameSettingCollection> fCombatMusicPlayerTargetedThreatRatio("fCombatMusicPlayerTargetedThreatRatio", 2.0f);
}   // namespace f4m_142b95ff0
