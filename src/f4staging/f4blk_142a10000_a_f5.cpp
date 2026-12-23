// src/f4staging/f4blk_142a10000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a1a110
namespace f4m_142a1a110 {
// src: PC_PDB_2019 0x142a1a110: fCombatDisarmedFindBetterWeaponInitialTime. One definition, two functions: its dynamic initializer 0x142a1a110 and its atexit
// destructor 0x142b952b0.
SettingT<GameSettingCollection> fCombatDisarmedFindBetterWeaponInitialTime("fCombatDisarmedFindBetterWeaponInitialTime", 1.0f);
}   // namespace f4m_142a1a110

// @f4 0x142a1a180
namespace f4m_142a1a180 {
// src: PC_PDB_2019 0x142a1a180: fCombatDisarmedFindBetterWeaponTime. One definition, two functions: its dynamic initializer 0x142a1a180 and its atexit
// destructor 0x142b952f0.
SettingT<GameSettingCollection> fCombatDisarmedFindBetterWeaponTime("fCombatDisarmedFindBetterWeaponTime", 2.5f);
}   // namespace f4m_142a1a180

// @f4 0x142a1a1f0
namespace f4m_142a1a1f0 {
// src: PC_PDB_2019 0x142a1a1f0: fCombatDismemberedHomeRunHeadLift. One definition, two functions: its dynamic initializer 0x142a1a1f0 and its atexit
// destructor 0x142b95330.
SettingT<GameSettingCollection> fCombatDismemberedHomeRunHeadLift("fCombatDismemberedHomeRunHeadLift", 0.4f);
}   // namespace f4m_142a1a1f0

// @f4 0x142a1a260
namespace f4m_142a1a260 {
// src: PC_PDB_2019 0x142a1a260: fCombatDismemberedHomeRunHeadVelocity. One definition, two functions: its dynamic initializer 0x142a1a260 and its atexit
// destructor 0x142b95370.
SettingT<GameSettingCollection> fCombatDismemberedHomeRunHeadVelocity("fCombatDismemberedHomeRunHeadVelocity", 750.0f);
}   // namespace f4m_142a1a260

// @f4 0x142a1a2d0
namespace f4m_142a1a2d0 {
// src: PC_PDB_2019 0x142a1a2d0: fCombatDismemberedLimbVelocity. One definition, two functions: its dynamic initializer 0x142a1a2d0 and its atexit
// destructor 0x142b953b0.
SettingT<GameSettingCollection> fCombatDismemberedLimbVelocity("fCombatDismemberedLimbVelocity", 150.0f);
}   // namespace f4m_142a1a2d0

// @f4 0x142a1a340
namespace f4m_142a1a340 {
// src: PC_PDB_2019 0x142a1a340: fCombatDistance. One definition, two functions: its dynamic initializer 0x142a1a340 and its atexit
// destructor 0x142b953f0.
SettingT<GameSettingCollection> fCombatDistance("fCombatDistance", 128.0f);
}   // namespace f4m_142a1a340

// @f4 0x142a1a3b0
namespace f4m_142a1a3b0 {
// src: PC_PDB_2019 0x142a1a3b0: fCombatDistanceMin. One definition, two functions: its dynamic initializer 0x142a1a3b0 and its atexit
// destructor 0x142b95430.
SettingT<GameSettingCollection> fCombatDistanceMin("fCombatDistanceMin", 400.0f);
}   // namespace f4m_142a1a3b0

// @f4 0x142a1a420
namespace f4m_142a1a420 {
// src: PC_PDB_2019 0x142a1a420: fCombatEnvironmentBloodChance. One definition, two functions: its dynamic initializer 0x142a1a420 and its atexit
// destructor 0x142b95470.
SettingT<GameSettingCollection> fCombatEnvironmentBloodChance("fCombatEnvironmentBloodChance", 0.75f);
}   // namespace f4m_142a1a420

// @f4 0x142a1a490
namespace f4m_142a1a490 {
// src: PC_PDB_2019 0x142a1a490: fCombatExplosionStaggerPowerThreshold. One definition, two functions: its dynamic initializer 0x142a1a490 and its atexit
// destructor 0x142b954b0.
SettingT<GameSettingCollection> fCombatExplosionStaggerPowerThreshold("fCombatExplosionStaggerPowerThreshold", 0.25f);
}   // namespace f4m_142a1a490

// @f4 0x142a1a500
namespace f4m_142a1a500 {
// src: PC_PDB_2019 0x142a1a500: fCombatFindBetterWeaponTime. One definition, two functions: its dynamic initializer 0x142a1a500 and its atexit
// destructor 0x142b954f0.
SettingT<GameSettingCollection> fCombatFindBetterWeaponTime("fCombatFindBetterWeaponTime", 5.0f);
}   // namespace f4m_142a1a500

// @f4 0x142a1a570
namespace f4m_142a1a570 {
// src: PC_PDB_2019 0x142a1a570: fCombatFiringArcStationaryTurnMult. One definition, two functions: its dynamic initializer 0x142a1a570 and its atexit
// destructor 0x142b95530.
SettingT<GameSettingCollection> fCombatFiringArcStationaryTurnMult("fCombatFiringArcStationaryTurnMult", 0.75f);
}   // namespace f4m_142a1a570

// @f4 0x142a1a5e0
namespace f4m_142a1a5e0 {
// src: PC_PDB_2019 0x142a1a5e0: fCombatFollowRadiusBase. One definition, two functions: its dynamic initializer 0x142a1a5e0 and its atexit
// destructor 0x142b95570.
SettingT<GameSettingCollection> fCombatFollowRadiusBase("fCombatFollowRadiusBase", 512.0f);
}   // namespace f4m_142a1a5e0

// @f4 0x142a1a650
namespace f4m_142a1a650 {
// src: PC_PDB_2019 0x142a1a650: fCombatFollowRadiusMin. One definition, two functions: its dynamic initializer 0x142a1a650 and its atexit
// destructor 0x142b955b0.
SettingT<GameSettingCollection> fCombatFollowRadiusMin("fCombatFollowRadiusMin", 512.0f);
}   // namespace f4m_142a1a650

// @f4 0x142a1a6c0
namespace f4m_142a1a6c0 {
// src: PC_PDB_2019 0x142a1a6c0: fCombatFollowRadiusMult. One definition, two functions: its dynamic initializer 0x142a1a6c0 and its atexit
// destructor 0x142b955f0.
SettingT<GameSettingCollection> fCombatFollowRadiusMult("fCombatFollowRadiusMult", 3.0f);
}   // namespace f4m_142a1a6c0

// @f4 0x142a1a730
namespace f4m_142a1a730 {
// src: PC_PDB_2019 0x142a1a730: fCombatFollowSneakFollowRadius. One definition, two functions: its dynamic initializer 0x142a1a730 and its atexit
// destructor 0x142b95630.
SettingT<GameSettingCollection> fCombatFollowSneakFollowRadius("fCombatFollowSneakFollowRadius", 512.0f);
}   // namespace f4m_142a1a730

// @f4 0x142a1a7a0
namespace f4m_142a1a7a0 {
// src: PC_PDB_2019 0x142a1a7a0: fCombatForwardAttackChance. One definition, two functions: its dynamic initializer 0x142a1a7a0 and its atexit
// destructor 0x142b95670.
SettingT<GameSettingCollection> fCombatForwardAttackChance("fCombatForwardAttackChance", 0.25f);
}   // namespace f4m_142a1a7a0

// @f4 0x142a1a810
namespace f4m_142a1a810 {
// src: PC_PDB_2019 0x142a1a810: fCombatGiantCreatureReachMult. One definition, two functions: its dynamic initializer 0x142a1a810 and its atexit
// destructor 0x142b956b0.
SettingT<GameSettingCollection> fCombatGiantCreatureReachMult("fCombatGiantCreatureReachMult", 2.0f);
}   // namespace f4m_142a1a810

// @f4 0x142a1a880
namespace f4m_142a1a880 {
// src: PC_PDB_2019 0x142a1a880: fCombatGrenadeBounceTimeMax. One definition, two functions: its dynamic initializer 0x142a1a880 and its atexit
// destructor 0x142b956f0.
SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMax("fCombatGrenadeBounceTimeMax", 5.0f);
}   // namespace f4m_142a1a880

// @f4 0x142a1a8f0
namespace f4m_142a1a8f0 {
// src: PC_PDB_2019 0x142a1a8f0: fCombatGrenadeBounceTimeMin. One definition, two functions: its dynamic initializer 0x142a1a8f0 and its atexit
// destructor 0x142b95730.
SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMin("fCombatGrenadeBounceTimeMin", 0.5f);
}   // namespace f4m_142a1a8f0

// @f4 0x142a1a960
namespace f4m_142a1a960 {
// src: PC_PDB_2019 0x142a1a960: fCombatGroupCombatStrengthUpdateTime. One definition, two functions: its dynamic initializer 0x142a1a960 and its atexit
// destructor 0x142b95770.
SettingT<GameSettingCollection> fCombatGroupCombatStrengthUpdateTime("fCombatGroupCombatStrengthUpdateTime", 2.0f);
}   // namespace f4m_142a1a960

// @f4 0x142a1a9d0
namespace f4m_142a1a9d0 {
// src: PC_PDB_2019 0x142a1a9d0: fCombatGroupCombatStrengthUpdateTimeLimit. One definition, two functions: its dynamic initializer 0x142a1a9d0 and its atexit
// destructor 0x142b957b0.
SettingT<GameSettingCollection> fCombatGroupCombatStrengthUpdateTimeLimit("fCombatGroupCombatStrengthUpdateTimeLimit", 0.05f);
}   // namespace f4m_142a1a9d0

// @f4 0x142a1aa40
namespace f4m_142a1aa40 {
// src: PC_PDB_2019 0x142a1aa40: fCombatGuardFollowBufferDistance. One definition, two functions: its dynamic initializer 0x142a1aa40 and its atexit
// destructor 0x142b957f0.
SettingT<GameSettingCollection> fCombatGuardFollowBufferDistance("fCombatGuardFollowBufferDistance", 384.0f);
}   // namespace f4m_142a1aa40

// @f4 0x142a1aab0
namespace f4m_142a1aab0 {
// src: PC_PDB_2019 0x142a1aab0: fCombatGuardRadiusMin. One definition, two functions: its dynamic initializer 0x142a1aab0 and its atexit
// destructor 0x142b95830.
SettingT<GameSettingCollection> fCombatGuardRadiusMin("fCombatGuardRadiusMin", 384.0f);
}   // namespace f4m_142a1aab0

// @f4 0x142a1ab20
namespace f4m_142a1ab20 {
// src: PC_PDB_2019 0x142a1ab20: fCombatGuardRadiusMult. One definition, two functions: its dynamic initializer 0x142a1ab20 and its atexit
// destructor 0x142b95870.
SettingT<GameSettingCollection> fCombatGuardRadiusMult("fCombatGuardRadiusMult", 1.5f);
}   // namespace f4m_142a1ab20

// @f4 0x142a1ab90
namespace f4m_142a1ab90 {
// src: PC_PDB_2019 0x142a1ab90: fCombatHitConeAngle. One definition, two functions: its dynamic initializer 0x142a1ab90 and its atexit
// destructor 0x142b958b0.
SettingT<GameSettingCollection> fCombatHitConeAngle("fCombatHitConeAngle", 35.0f);
}   // namespace f4m_142a1ab90

// @f4 0x142a1ac00
namespace f4m_142a1ac00 {
// src: PC_PDB_2019 0x142a1ac00: fCombatInTheWayTimer. One definition, two functions: its dynamic initializer 0x142a1ac00 and its atexit
// destructor 0x142b958f0.
SettingT<GameSettingCollection> fCombatInTheWayTimer("fCombatInTheWayTimer", 1.0f);
}   // namespace f4m_142a1ac00

// @f4 0x142a1ac70
namespace f4m_142a1ac70 {
// src: PC_PDB_2019 0x142a1ac70: fCombatInventoryUpdateTimer. One definition, two functions: its dynamic initializer 0x142a1ac70 and its atexit
// destructor 0x142b95930.
SettingT<GameSettingCollection> fCombatInventoryUpdateTimer("fCombatInventoryUpdateTimer", 5.0f);
}   // namespace f4m_142a1ac70

// @f4 0x142a1ace0
namespace f4m_142a1ace0 {
// src: PC_PDB_2019 0x142a1ace0: fCombatIronSightsDistance. One definition, two functions: its dynamic initializer 0x142a1ace0 and its atexit
// destructor 0x142b95970.
SettingT<GameSettingCollection> fCombatIronSightsDistance("fCombatIronSightsDistance", 512.0f);
}   // namespace f4m_142a1ace0

// @f4 0x142a1ad50
namespace f4m_142a1ad50 {
// src: PC_PDB_2019 0x142a1ad50: fCombatIronSightsRangeMult. One definition, two functions: its dynamic initializer 0x142a1ad50 and its atexit
// destructor 0x142b959b0.
SettingT<GameSettingCollection> fCombatIronSightsRangeMult("fCombatIronSightsRangeMult", 5.0f);
}   // namespace f4m_142a1ad50

// @f4 0x142a1adc0
namespace f4m_142a1adc0 {
// src: PC_PDB_2019 0x142a1adc0: fCombatItemBuffTimer. One definition, two functions: its dynamic initializer 0x142a1adc0 and its atexit
// destructor 0x142b959f0.
SettingT<GameSettingCollection> fCombatItemBuffTimer("fCombatItemBuffTimer", 45.0f);
}   // namespace f4m_142a1adc0

// @f4 0x142a1ae30
namespace f4m_142a1ae30 {
// src: PC_PDB_2019 0x142a1ae30: fCombatItemRestoreTimer. One definition, two functions: its dynamic initializer 0x142a1ae30 and its atexit
// destructor 0x142b95a30.
SettingT<GameSettingCollection> fCombatItemRestoreTimer("fCombatItemRestoreTimer", 30.0f);
}   // namespace f4m_142a1ae30

// @f4 0x142a1aea0
namespace f4m_142a1aea0 {
// src: PC_PDB_2019 0x142a1aea0: fCombatKillMoveDamageMult. One definition, two functions: its dynamic initializer 0x142a1aea0 and its atexit
// destructor 0x142b95a70.
SettingT<GameSettingCollection> fCombatKillMoveDamageMult("fCombatKillMoveDamageMult", 10.0f);
}   // namespace f4m_142a1aea0

// @f4 0x142a1af10
namespace f4m_142a1af10 {
// src: PC_PDB_2019 0x142a1af10: fCombatLineOfSightTimer. One definition, two functions: its dynamic initializer 0x142a1af10 and its atexit
// destructor 0x142b95ab0.
SettingT<GameSettingCollection> fCombatLineOfSightTimer("fCombatLineOfSightTimer", 0.25f);
}   // namespace f4m_142a1af10

// @f4 0x142a1af80
namespace f4m_142a1af80 {
// src: PC_PDB_2019 0x142a1af80: fCombatLocationTargetRadiusMin. One definition, two functions: its dynamic initializer 0x142a1af80 and its atexit
// destructor 0x142b95af0.
SettingT<GameSettingCollection> fCombatLocationTargetRadiusMin("fCombatLocationTargetRadiusMin", 10.0f);
}   // namespace f4m_142a1af80

// @f4 0x142a1aff0
namespace f4m_142a1aff0 {
// src: PC_PDB_2019 0x142a1aff0: fCombatLowFleeingTargetHitPercent. One definition, two functions: its dynamic initializer 0x142a1aff0 and its atexit
// destructor 0x142b95b30.
SettingT<GameSettingCollection> fCombatLowFleeingTargetHitPercent("fCombatLowFleeingTargetHitPercent", 0.25f);
}   // namespace f4m_142a1aff0
