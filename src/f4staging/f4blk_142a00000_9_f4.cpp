// src/f4staging/f4blk_142a00000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a090a0
namespace f4m_142a090a0 {
// src: PC_PDB_2019 0x142a090a0: fCombatRangedGrenadeThrowMinimumRange. One definition, two functions: its dynamic initializer 0x142a090a0 and its atexit
// destructor 0x142b8b850.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowMinimumRange("fCombatRangedGrenadeThrowMinimumRange", 512.0f);
}   // namespace f4m_142a090a0

// @f4 0x142a09180
namespace f4m_142a09180 {
// src: PC_PDB_2019 0x142a09180: fCombatRangedGunAccuracyExplosionRadiusMult. One definition, two functions: its dynamic initializer 0x142a09180 and its atexit
// destructor 0x142b8b8d0.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyExplosionRadiusMult("fCombatRangedGunAccuracyExplosionRadiusMult", 0.5f);
}   // namespace f4m_142a09180

// @f4 0x142a091f0
namespace f4m_142a091f0 {
// src: PC_PDB_2019 0x142a091f0: fCombatRangedGunAccuracyMinAccuracy. One definition, two functions: its dynamic initializer 0x142a091f0 and its atexit
// destructor 0x142b8b910.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMinAccuracy("fCombatRangedGunAccuracyMinAccuracy", 0.4f);
}   // namespace f4m_142a091f0

// @f4 0x142a09260
namespace f4m_142a09260 {
// src: PC_PDB_2019 0x142a09260: fCombatRangedGunAccuracyMinFireConeSize. One definition, two functions: its dynamic initializer 0x142a09260 and its atexit
// destructor 0x142b8b950.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMinFireConeSize("fCombatRangedGunAccuracyMinFireConeSize", 0.1f);
}   // namespace f4m_142a09260

// @f4 0x142a092d0
namespace f4m_142a092d0 {
// src: PC_PDB_2019 0x142a092d0: fCombatRangedGunAccuracyMinRange. One definition, two functions: its dynamic initializer 0x142a092d0 and its atexit
// destructor 0x142b8b990.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMinRange("fCombatRangedGunAccuracyMinRange", 512.0f);
}   // namespace f4m_142a092d0

// @f4 0x142a09340
namespace f4m_142a09340 {
// src: PC_PDB_2019 0x142a09340: fCombatRangedGunAccuracyMultipleProjectileMult. One definition, two functions: its dynamic initializer 0x142a09340 and its atexit
// destructor 0x142b8b9d0.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMultipleProjectileMult("fCombatRangedGunAccuracyMultipleProjectileMult", 1.33f);
}   // namespace f4m_142a09340

// @f4 0x142a093b0
namespace f4m_142a093b0 {
// src: PC_PDB_2019 0x142a093b0: fCombatRangedGunAccuracyRoFCapacityThreshold. One definition, two functions: its dynamic initializer 0x142a093b0 and its atexit
// destructor 0x142b8ba10.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyRoFCapacityThreshold("fCombatRangedGunAccuracyRoFCapacityThreshold", 100.0f);
}   // namespace f4m_142a093b0

// @f4 0x142a09420
namespace f4m_142a09420 {
// src: PC_PDB_2019 0x142a09420: fCombatRangedGunAccuracyRoFMult. One definition, two functions: its dynamic initializer 0x142a09420 and its atexit
// destructor 0x142b8ba50.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyRoFMult("fCombatRangedGunAccuracyRoFMult", 3.0f);
}   // namespace f4m_142a09420

// @f4 0x142a09490
namespace f4m_142a09490 {
// src: PC_PDB_2019 0x142a09490: fCombatRangedGunAccuracyRoFThreshold. One definition, two functions: its dynamic initializer 0x142a09490 and its atexit
// destructor 0x142b8ba90.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyRoFThreshold("fCombatRangedGunAccuracyRoFThreshold", 20.0f);
}   // namespace f4m_142a09490

// @f4 0x142a09500
namespace f4m_142a09500 {
// src: PC_PDB_2019 0x142a09500: fCombatRangedGunAccuracyTargetDefaultSize. One definition, two functions: its dynamic initializer 0x142a09500 and its atexit
// destructor 0x142b8bad0.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyTargetDefaultSize("fCombatRangedGunAccuracyTargetDefaultSize", 32.0f);
}   // namespace f4m_142a09500

// @f4 0x142a09570
namespace f4m_142a09570 {
// src: PC_PDB_2019 0x142a09570: fCombatRangedGunAimVariance. One definition, two functions: its dynamic initializer 0x142a09570 and its atexit
// destructor 0x142b8bb10.
SettingT<GameSettingCollection> fCombatRangedGunAimVariance("fCombatRangedGunAimVariance", 0.9f);
}   // namespace f4m_142a09570

// @f4 0x142a095e0
namespace f4m_142a095e0 {
// src: PC_PDB_2019 0x142a095e0: fCombatRangedGunAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a095e0 and its atexit
// destructor 0x142b8bb50.
SettingT<GameSettingCollection> fCombatRangedGunAttackChanceMax("fCombatRangedGunAttackChanceMax", 1.0f);
}   // namespace f4m_142a095e0

// @f4 0x142a09650
namespace f4m_142a09650 {
// src: PC_PDB_2019 0x142a09650: fCombatRangedGunAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a09650 and its atexit
// destructor 0x142b8bb90.
SettingT<GameSettingCollection> fCombatRangedGunAttackChanceMin("fCombatRangedGunAttackChanceMin", 0.1f);
}   // namespace f4m_142a09650

// @f4 0x142a096c0
namespace f4m_142a096c0 {
// src: PC_PDB_2019 0x142a096c0: fCombatRangedGunAutomaticRecoilMax. One definition, two functions: its dynamic initializer 0x142a096c0 and its atexit
// destructor 0x142b8bbd0.
SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax("fCombatRangedGunAutomaticRecoilMax", 6.0f);
}   // namespace f4m_142a096c0

// @f4 0x142a09730
namespace f4m_142a09730 {
// src: PC_PDB_2019 0x142a09730: fCombatRangedGunAutomaticRecoilMid. One definition, two functions: its dynamic initializer 0x142a09730 and its atexit
// destructor 0x142b8bc10.
SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid("fCombatRangedGunAutomaticRecoilMid", 3.0f);
}   // namespace f4m_142a09730

// @f4 0x142a097a0
namespace f4m_142a097a0 {
// src: PC_PDB_2019 0x142a097a0: fCombatRangedGunAutomaticRecoilMin. One definition, two functions: its dynamic initializer 0x142a097a0 and its atexit
// destructor 0x142b8bc50.
SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin("fCombatRangedGunAutomaticRecoilMin", 0.0f);
}   // namespace f4m_142a097a0

// @f4 0x142a09810
namespace f4m_142a09810 {
// src: PC_PDB_2019 0x142a09810: fCombatRangedGunBlindFireFiringArc. One definition, two functions: its dynamic initializer 0x142a09810 and its atexit
// destructor 0x142b8bc90.
SettingT<GameSettingCollection> fCombatRangedGunBlindFireFiringArc("fCombatRangedGunBlindFireFiringArc", 150.0f);
}   // namespace f4m_142a09810

// @f4 0x142a09880
namespace f4m_142a09880 {
// src: PC_PDB_2019 0x142a09880: fCombatRangedGunBurstFireCrippledMultipleMultMax. One definition, two functions: its dynamic initializer 0x142a09880 and its atexit
// destructor 0x142b8bcd0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledMultipleMultMax("fCombatRangedGunBurstFireCrippledMultipleMultMax", -0.67f);
}   // namespace f4m_142a09880

// @f4 0x142a098f0
namespace f4m_142a098f0 {
// src: PC_PDB_2019 0x142a098f0: fCombatRangedGunBurstFireCrippledMultipleMultMin. One definition, two functions: its dynamic initializer 0x142a098f0 and its atexit
// destructor 0x142b8bd10.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledMultipleMultMin("fCombatRangedGunBurstFireCrippledMultipleMultMin", -0.25f);
}   // namespace f4m_142a098f0

// @f4 0x142a09960
namespace f4m_142a09960 {
// src: PC_PDB_2019 0x142a09960: fCombatRangedGunBurstFireCrippledSingleMultMax. One definition, two functions: its dynamic initializer 0x142a09960 and its atexit
// destructor 0x142b8bd50.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledSingleMultMax("fCombatRangedGunBurstFireCrippledSingleMultMax", -0.33f);
}   // namespace f4m_142a09960

// @f4 0x142a099d0
namespace f4m_142a099d0 {
// src: PC_PDB_2019 0x142a099d0: fCombatRangedGunBurstFireCrippledSingleMultMin. One definition, two functions: its dynamic initializer 0x142a099d0 and its atexit
// destructor 0x142b8bd90.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledSingleMultMin("fCombatRangedGunBurstFireCrippledSingleMultMin", -0.16f);
}   // namespace f4m_142a099d0

// @f4 0x142a09a40
namespace f4m_142a09a40 {
// src: PC_PDB_2019 0x142a09a40: fCombatRangedGunBurstFireTimeContinuous. One definition, two functions: its dynamic initializer 0x142a09a40 and its atexit
// destructor 0x142b8bdd0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeContinuous("fCombatRangedGunBurstFireTimeContinuous", 1000.0f);
}   // namespace f4m_142a09a40

// @f4 0x142a09ab0
namespace f4m_142a09ab0 {
// src: PC_PDB_2019 0x142a09ab0: fCombatRangedGunBurstFireTimeDistanceMult. One definition, two functions: its dynamic initializer 0x142a09ab0 and its atexit
// destructor 0x142b8be10.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeDistanceMult("fCombatRangedGunBurstFireTimeDistanceMult", 0.2f);
}   // namespace f4m_142a09ab0

// @f4 0x142a09b20
namespace f4m_142a09b20 {
// src: PC_PDB_2019 0x142a09b20: fCombatRangedGunBurstFireTimeMax. One definition, two functions: its dynamic initializer 0x142a09b20 and its atexit
// destructor 0x142b8be50.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMax("fCombatRangedGunBurstFireTimeMax", 10.0f);
}   // namespace f4m_142a09b20

// @f4 0x142a09b90
namespace f4m_142a09b90 {
// src: PC_PDB_2019 0x142a09b90: fCombatRangedGunBurstFireTimeMaxDistance. One definition, two functions: its dynamic initializer 0x142a09b90 and its atexit
// destructor 0x142b8be90.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistance("fCombatRangedGunBurstFireTimeMaxDistance", 1536.0f);
}   // namespace f4m_142a09b90

// @f4 0x142a09c00
namespace f4m_142a09c00 {
// src: PC_PDB_2019 0x142a09c00: fCombatRangedGunBurstFireTimeMaxDistanceMult. One definition, two functions: its dynamic initializer 0x142a09c00 and its atexit
// destructor 0x142b8bed0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistanceMult("fCombatRangedGunBurstFireTimeMaxDistanceMult", 1.5f);
}   // namespace f4m_142a09c00

// @f4 0x142a09c70
namespace f4m_142a09c70 {
// src: PC_PDB_2019 0x142a09c70: fCombatRangedGunBurstFireTimeMid. One definition, two functions: its dynamic initializer 0x142a09c70 and its atexit
// destructor 0x142b8bf10.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMid("fCombatRangedGunBurstFireTimeMid", 1.0f);
}   // namespace f4m_142a09c70

// @f4 0x142a09d50
namespace f4m_142a09d50 {
// src: PC_PDB_2019 0x142a09d50: fCombatRangedGunBurstFireTimeMinDistance. One definition, two functions: its dynamic initializer 0x142a09d50 and its atexit
// destructor 0x142b8bf90.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistance("fCombatRangedGunBurstFireTimeMinDistance", 384.0f);
}   // namespace f4m_142a09d50

// @f4 0x142a09dc0
namespace f4m_142a09dc0 {
// src: PC_PDB_2019 0x142a09dc0: fCombatRangedGunBurstFireTimeMinDistanceMult. One definition, two functions: its dynamic initializer 0x142a09dc0 and its atexit
// destructor 0x142b8bfd0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistanceMult("fCombatRangedGunBurstFireTimeMinDistanceMult", 0.5f);
}   // namespace f4m_142a09dc0

// @f4 0x142a09e30
namespace f4m_142a09e30 {
// src: PC_PDB_2019 0x142a09e30: fCombatRangedGunBurstFireTimeVarianceMult. One definition, two functions: its dynamic initializer 0x142a09e30 and its atexit
// destructor 0x142b8c010.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeVarianceMult("fCombatRangedGunBurstFireTimeVarianceMult", 0.15f);
}   // namespace f4m_142a09e30

// @f4 0x142a09ea0
namespace f4m_142a09ea0 {
// src: PC_PDB_2019 0x142a09ea0: fCombatRangedGunChargeCooldownTimeMult. One definition, two functions: its dynamic initializer 0x142a09ea0 and its atexit
// destructor 0x142b8c050.
SettingT<GameSettingCollection> fCombatRangedGunChargeCooldownTimeMult("fCombatRangedGunChargeCooldownTimeMult", 1.0f);
}   // namespace f4m_142a09ea0

// @f4 0x142a09f10
namespace f4m_142a09f10 {
// src: PC_PDB_2019 0x142a09f10: fCombatRangedGunChargeFireTimeMult. One definition, two functions: its dynamic initializer 0x142a09f10 and its atexit
// destructor 0x142b8c090.
SettingT<GameSettingCollection> fCombatRangedGunChargeFireTimeMult("fCombatRangedGunChargeFireTimeMult", 8.0f);
}   // namespace f4m_142a09f10

// @f4 0x142a09f80
namespace f4m_142a09f80 {
// src: PC_PDB_2019 0x142a09f80: fCombatRangedGunCooldownCrippledMultipleTimeMax. One definition, two functions: its dynamic initializer 0x142a09f80 and its atexit
// destructor 0x142b8c0d0.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMax("fCombatRangedGunCooldownCrippledMultipleTimeMax", 2.0f);
}   // namespace f4m_142a09f80

// @f4 0x142a09ff0
namespace f4m_142a09ff0 {
// src: PC_PDB_2019 0x142a09ff0: fCombatRangedGunCooldownCrippledMultipleTimeMin. One definition, two functions: its dynamic initializer 0x142a09ff0 and its atexit
// destructor 0x142b8c110.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMin("fCombatRangedGunCooldownCrippledMultipleTimeMin", 1.0f);
}   // namespace f4m_142a09ff0
