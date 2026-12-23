// src/f4staging/f4blk_142b70000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b7b010
namespace f4m_142b7b010 {
// src: PC_PDB_2019 0x1429ec200: iVoicePointsDefault. One definition, two functions: its dynamic initializer 0x1429ec200 and its atexit
// destructor 0x142b7b010.
SettingT<GameSettingCollection> iVoicePointsDefault("iVoicePointsDefault", 50);
}   // namespace f4m_142b7b010

// @f4 0x142b7b050
namespace f4m_142b7b050 {
// src: PC_PDB_2019 0x1429ec2c0: bCombatChargingAimPowerAttacks. One definition, two functions: its dynamic initializer 0x1429ec2c0 and its atexit
// destructor 0x142b7b050.
SettingT<GameSettingCollection> bCombatChargingAimPowerAttacks("bCombatChargingAimPowerAttacks", true);
}   // namespace f4m_142b7b050

// @f4 0x142b7b090
namespace f4m_142b7b090 {
// src: PC_PDB_2019 0x1429ec320: bCombatFurnitureShouldReload. One definition, two functions: its dynamic initializer 0x1429ec320 and its atexit
// destructor 0x142b7b090.
SettingT<GameSettingCollection> bCombatFurnitureShouldReload("bCombatFurnitureShouldReload", false);
}   // namespace f4m_142b7b090

// @f4 0x142b7b0d0
namespace f4m_142b7b0d0 {
// src: PC_PDB_2019 0x1429ec380: fCombatAcquireArmorFindBatteryDistance. One definition, two functions: its dynamic initializer 0x1429ec380 and its atexit
// destructor 0x142b7b0d0.
SettingT<GameSettingCollection> fCombatAcquireArmorFindBatteryDistance("fCombatAcquireArmorFindBatteryDistance", 384.0f);
}   // namespace f4m_142b7b0d0

// @f4 0x142b7b110
namespace f4m_142b7b110 {
// src: PC_PDB_2019 0x1429ec3f0: fCombatAcquireItemPickupAnimationDelay. One definition, two functions: its dynamic initializer 0x1429ec3f0 and its atexit
// destructor 0x142b7b110.
SettingT<GameSettingCollection> fCombatAcquireItemPickupAnimationDelay("fCombatAcquireItemPickupAnimationDelay", 0.0f);
}   // namespace f4m_142b7b110

// @f4 0x142b7b150
namespace f4m_142b7b150 {
// src: PC_PDB_2019 0x1429ec460: fCombatAcquireItemReachMult. One definition, two functions: its dynamic initializer 0x1429ec460 and its atexit
// destructor 0x142b7b150.
SettingT<GameSettingCollection> fCombatAcquireItemReachMult("fCombatAcquireItemReachMult", 2.0f);
}   // namespace f4m_142b7b150

// @f4 0x142b7b190
namespace f4m_142b7b190 {
// src: PC_PDB_2019 0x1429ec4d0: fCombatAcquireItemSecondaryReachMult. One definition, two functions: its dynamic initializer 0x1429ec4d0 and its atexit
// destructor 0x142b7b190.
SettingT<GameSettingCollection> fCombatAcquireItemSecondaryReachMult("fCombatAcquireItemSecondaryReachMult", 3.0f);
}   // namespace f4m_142b7b190

// @f4 0x142b7b1d0
namespace f4m_142b7b1d0 {
// src: PC_PDB_2019 0x1429ec540: fCombatAcquireObjectAvoidTargetRadius. One definition, two functions: its dynamic initializer 0x1429ec540 and its atexit
// destructor 0x142b7b1d0.
SettingT<GameSettingCollection> fCombatAcquireObjectAvoidTargetRadius("fCombatAcquireObjectAvoidTargetRadius", 256.0f);
}   // namespace f4m_142b7b1d0

// @f4 0x142b7b210
namespace f4m_142b7b210 {
// src: PC_PDB_2019 0x1429ec5b0: fCombatAcquireObjectCloseDistanceMax. One definition, two functions: its dynamic initializer 0x1429ec5b0 and its atexit
// destructor 0x142b7b210.
SettingT<GameSettingCollection> fCombatAcquireObjectCloseDistanceMax("fCombatAcquireObjectCloseDistanceMax", 768.0f);
}   // namespace f4m_142b7b210

// @f4 0x142b7b250
namespace f4m_142b7b250 {
// src: PC_PDB_2019 0x1429ec620: fCombatAcquireObjectCloseDistanceMin. One definition, two functions: its dynamic initializer 0x1429ec620 and its atexit
// destructor 0x142b7b250.
SettingT<GameSettingCollection> fCombatAcquireObjectCloseDistanceMin("fCombatAcquireObjectCloseDistanceMin", 256.0f);
}   // namespace f4m_142b7b250

// @f4 0x142b7b290
namespace f4m_142b7b290 {
// src: PC_PDB_2019 0x1429ec690: fCombatAcquireObjectDisarmedAcquireTime. One definition, two functions: its dynamic initializer 0x1429ec690 and its atexit
// destructor 0x142b7b290.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedAcquireTime("fCombatAcquireObjectDisarmedAcquireTime", 0.5f);
}   // namespace f4m_142b7b290

// @f4 0x142b7b2d0
namespace f4m_142b7b2d0 {
// src: PC_PDB_2019 0x1429ec700: fCombatAcquireObjectDisarmedDistanceMax. One definition, two functions: its dynamic initializer 0x1429ec700 and its atexit
// destructor 0x142b7b2d0.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedDistanceMax("fCombatAcquireObjectDisarmedDistanceMax", 2048.0f);
}   // namespace f4m_142b7b2d0

// @f4 0x142b7b310
namespace f4m_142b7b310 {
// src: PC_PDB_2019 0x1429ec770: fCombatAcquireObjectDisarmedDistanceMin. One definition, two functions: its dynamic initializer 0x1429ec770 and its atexit
// destructor 0x142b7b310.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedDistanceMin("fCombatAcquireObjectDisarmedDistanceMin", 512.0f);
}   // namespace f4m_142b7b310

// @f4 0x142b7b350
namespace f4m_142b7b350 {
// src: PC_PDB_2019 0x1429ec7e0: fCombatAcquireObjectDisarmedTime. One definition, two functions: its dynamic initializer 0x1429ec7e0 and its atexit
// destructor 0x142b7b350.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedTime("fCombatAcquireObjectDisarmedTime", 30.0f);
}   // namespace f4m_142b7b350

// @f4 0x142b7b390
namespace f4m_142b7b390 {
// src: PC_PDB_2019 0x1429ec850: fCombatAcquireObjectMaximumDistance. One definition, two functions: its dynamic initializer 0x1429ec850 and its atexit
// destructor 0x142b7b390.
SettingT<GameSettingCollection> fCombatAcquireObjectMaximumDistance("fCombatAcquireObjectMaximumDistance", 6144.0f);
}   // namespace f4m_142b7b390

// @f4 0x142b7b3d0
namespace f4m_142b7b3d0 {
// src: PC_PDB_2019 0x1429ec8c0: fCombatAcquireObjectMinimumDefensiveScoreMult. One definition, two functions: its dynamic initializer 0x1429ec8c0 and its atexit
// destructor 0x142b7b3d0.
SettingT<GameSettingCollection> fCombatAcquireObjectMinimumDefensiveScoreMult("fCombatAcquireObjectMinimumDefensiveScoreMult", 3.0f);
}   // namespace f4m_142b7b3d0

// @f4 0x142b7b410
namespace f4m_142b7b410 {
// src: PC_PDB_2019 0x1429ec930: fCombatAcquireObjectMinimumOffensiveScoreMult. One definition, two functions: its dynamic initializer 0x1429ec930 and its atexit
// destructor 0x142b7b410.
SettingT<GameSettingCollection> fCombatAcquireObjectMinimumOffensiveScoreMult("fCombatAcquireObjectMinimumOffensiveScoreMult", 3.0f);
}   // namespace f4m_142b7b410

// @f4 0x142b7b450
namespace f4m_142b7b450 {
// src: PC_PDB_2019 0x1429ec9a0: fCombatAcquireObjectMinimumTargetDistance. One definition, two functions: its dynamic initializer 0x1429ec9a0 and its atexit
// destructor 0x142b7b450.
SettingT<GameSettingCollection> fCombatAcquireObjectMinimumTargetDistance("fCombatAcquireObjectMinimumTargetDistance", 384.0f);
}   // namespace f4m_142b7b450

// @f4 0x142b7b490
namespace f4m_142b7b490 {
// src: PC_PDB_2019 0x1429eca10: fCombatAcquireObjectOptimalRangeOffset. One definition, two functions: its dynamic initializer 0x1429eca10 and its atexit
// destructor 0x142b7b490.
SettingT<GameSettingCollection> fCombatAcquireObjectOptimalRangeOffset("fCombatAcquireObjectOptimalRangeOffset", 384.0f);
}   // namespace f4m_142b7b490

// @f4 0x142b7b4d0
namespace f4m_142b7b4d0 {
// src: PC_PDB_2019 0x1429eca80: fCombatAcquireObjectPickupSecondaryItemScoreMult. One definition, two functions: its dynamic initializer 0x1429eca80 and its atexit
// destructor 0x142b7b4d0.
SettingT<GameSettingCollection> fCombatAcquireObjectPickupSecondaryItemScoreMult("fCombatAcquireObjectPickupSecondaryItemScoreMult", 0.75f);
}   // namespace f4m_142b7b4d0

// @f4 0x142b7b510
namespace f4m_142b7b510 {
// src: PC_PDB_2019 0x1429ecaf0: fCombatAcquireObjectRangedDistanceMax. One definition, two functions: its dynamic initializer 0x1429ecaf0 and its atexit
// destructor 0x142b7b510.
SettingT<GameSettingCollection> fCombatAcquireObjectRangedDistanceMax("fCombatAcquireObjectRangedDistanceMax", 2048.0f);
}   // namespace f4m_142b7b510

// @f4 0x142b7b550
namespace f4m_142b7b550 {
// src: PC_PDB_2019 0x1429ecb60: fCombatAcquireObjectRangedDistanceMin. One definition, two functions: its dynamic initializer 0x1429ecb60 and its atexit
// destructor 0x142b7b550.
SettingT<GameSettingCollection> fCombatAcquireObjectRangedDistanceMin("fCombatAcquireObjectRangedDistanceMin", 512.0f);
}   // namespace f4m_142b7b550

// @f4 0x142b7b590
namespace f4m_142b7b590 {
// src: PC_PDB_2019 0x1429ecbd0: fCombatAcquireObjectRetryDelay. One definition, two functions: its dynamic initializer 0x1429ecbd0 and its atexit
// destructor 0x142b7b590.
SettingT<GameSettingCollection> fCombatAcquireObjectRetryDelay("fCombatAcquireObjectRetryDelay", 0.25f);
}   // namespace f4m_142b7b590

// @f4 0x142b7b5d0
namespace f4m_142b7b5d0 {
// src: PC_PDB_2019 0x1429ecc40: fCombatAcquireObjectScoreCostMult. One definition, two functions: its dynamic initializer 0x1429ecc40 and its atexit
// destructor 0x142b7b5d0.
SettingT<GameSettingCollection> fCombatAcquireObjectScoreCostMult("fCombatAcquireObjectScoreCostMult", 4096.0f);
}   // namespace f4m_142b7b5d0

// @f4 0x142b7b610
namespace f4m_142b7b610 {
// src: PC_PDB_2019 0x1429eccb0: fCombatAcquireObjectScoreRatioMax. One definition, two functions: its dynamic initializer 0x1429eccb0 and its atexit
// destructor 0x142b7b610.
SettingT<GameSettingCollection> fCombatAcquireObjectScoreRatioMax("fCombatAcquireObjectScoreRatioMax", 5.0f);
}   // namespace f4m_142b7b610

// @f4 0x142b7b650
namespace f4m_142b7b650 {
// src: PC_PDB_2019 0x1429ecd20: fCombatAcquireObjectSearchDisarmedFailedDelay. One definition, two functions: its dynamic initializer 0x1429ecd20 and its atexit
// destructor 0x142b7b650.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchDisarmedFailedDelay("fCombatAcquireObjectSearchDisarmedFailedDelay", 2.0f);
}   // namespace f4m_142b7b650

// @f4 0x142b7b690
namespace f4m_142b7b690 {
// src: PC_PDB_2019 0x1429ecd90: fCombatAcquireObjectSearchDistanceBuffer. One definition, two functions: its dynamic initializer 0x1429ecd90 and its atexit
// destructor 0x142b7b690.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchDistanceBuffer("fCombatAcquireObjectSearchDistanceBuffer", 1024.0f);
}   // namespace f4m_142b7b690

// @f4 0x142b7b6d0
namespace f4m_142b7b6d0 {
// src: PC_PDB_2019 0x1429ece00: fCombatAcquireObjectSearchFailedDelay. One definition, two functions: its dynamic initializer 0x1429ece00 and its atexit
// destructor 0x142b7b6d0.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchFailedDelay("fCombatAcquireObjectSearchFailedDelay", 5.0f);
}   // namespace f4m_142b7b6d0

// @f4 0x142b7b710
namespace f4m_142b7b710 {
// src: PC_PDB_2019 0x1429ece70: fCombatAcquireObjectSearchRadiusBuffer. One definition, two functions: its dynamic initializer 0x1429ece70 and its atexit
// destructor 0x142b7b710.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchRadiusBuffer("fCombatAcquireObjectSearchRadiusBuffer", 384.0f);
}   // namespace f4m_142b7b710

// @f4 0x142b7b750
namespace f4m_142b7b750 {
// src: PC_PDB_2019 0x1429ecee0: fCombatAcquireObjectSearchSuccessDelay. One definition, two functions: its dynamic initializer 0x1429ecee0 and its atexit
// destructor 0x142b7b750.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchSuccessDelay("fCombatAcquireObjectSearchSuccessDelay", 15.0f);
}   // namespace f4m_142b7b750

// @f4 0x142b7b790
namespace f4m_142b7b790 {
// src: PC_PDB_2019 0x1429ecf50: fCombatAcquireObjectTargetDistanceCheck. One definition, two functions: its dynamic initializer 0x1429ecf50 and its atexit
// destructor 0x142b7b790.
SettingT<GameSettingCollection> fCombatAcquireObjectTargetDistanceCheck("fCombatAcquireObjectTargetDistanceCheck", 256.0f);
}   // namespace f4m_142b7b790

// @f4 0x142b7b7d0
namespace f4m_142b7b7d0 {
// src: PC_PDB_2019 0x1429ecfc0: fCombatAcquireObjectTargetSeenRecentlyTime. One definition, two functions: its dynamic initializer 0x1429ecfc0 and its atexit
// destructor 0x142b7b7d0.
SettingT<GameSettingCollection> fCombatAcquireObjectTargetSeenRecentlyTime("fCombatAcquireObjectTargetSeenRecentlyTime", 5.0f);
}   // namespace f4m_142b7b7d0

// @f4 0x142b7b810
namespace f4m_142b7b810 {
// src: PC_PDB_2019 0x1429ed030: fCombatAcquireObjectUnarmedDistanceMax. One definition, two functions: its dynamic initializer 0x1429ed030 and its atexit
// destructor 0x142b7b810.
SettingT<GameSettingCollection> fCombatAcquireObjectUnarmedDistanceMax("fCombatAcquireObjectUnarmedDistanceMax", 2048.0f);
}   // namespace f4m_142b7b810

// @f4 0x142b7b850
namespace f4m_142b7b850 {
// src: PC_PDB_2019 0x1429ed0a0: fCombatAcquireObjectUnarmedDistanceMin. One definition, two functions: its dynamic initializer 0x1429ed0a0 and its atexit
// destructor 0x142b7b850.
SettingT<GameSettingCollection> fCombatAcquireObjectUnarmedDistanceMin("fCombatAcquireObjectUnarmedDistanceMin", 256.0f);
}   // namespace f4m_142b7b850

// @f4 0x142b7b890
namespace f4m_142b7b890 {
// src: PC_PDB_2019 0x1429ed110: fCombatAcquireOptimalRangeAvoidTargetDistance. One definition, two functions: its dynamic initializer 0x1429ed110 and its atexit
// destructor 0x142b7b890.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeAvoidTargetDistance("fCombatAcquireOptimalRangeAvoidTargetDistance", 192.0f);
}   // namespace f4m_142b7b890

// @f4 0x142b7b8d0
namespace f4m_142b7b8d0 {
// src: PC_PDB_2019 0x1429ed180: fCombatAcquireOptimalRangeAvoidTargetOffset. One definition, two functions: its dynamic initializer 0x1429ed180 and its atexit
// destructor 0x142b7b8d0.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeAvoidTargetOffset("fCombatAcquireOptimalRangeAvoidTargetOffset", 32.0f);
}   // namespace f4m_142b7b8d0

// @f4 0x142b7b910
namespace f4m_142b7b910 {
// src: PC_PDB_2019 0x1429ed1f0: fCombatAcquireOptimalRangeFindPartnerDistance. One definition, two functions: its dynamic initializer 0x1429ed1f0 and its atexit
// destructor 0x142b7b910.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeFindPartnerDistance("fCombatAcquireOptimalRangeFindPartnerDistance", 768.0f);
}   // namespace f4m_142b7b910

// @f4 0x142b7b950
namespace f4m_142b7b950 {
// src: PC_PDB_2019 0x1429ed260: fCombatAcquireOptimalRangeInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429ed260 and its atexit
// destructor 0x142b7b950.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeInitialUpdateTime("fCombatAcquireOptimalRangeInitialUpdateTime", 1.0f);
}   // namespace f4m_142b7b950

// @f4 0x142b7b990
namespace f4m_142b7b990 {
// src: PC_PDB_2019 0x1429ed2d0: fCombatAcquireOptimalRangeMinMovementDistance. One definition, two functions: its dynamic initializer 0x1429ed2d0 and its atexit
// destructor 0x142b7b990.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeMinMovementDistance("fCombatAcquireOptimalRangeMinMovementDistance", 256.0f);
}   // namespace f4m_142b7b990

// @f4 0x142b7b9d0
namespace f4m_142b7b9d0 {
// src: PC_PDB_2019 0x1429ed340: fCombatAcquireOptimalRangeUpdateTime. One definition, two functions: its dynamic initializer 0x1429ed340 and its atexit
// destructor 0x142b7b9d0.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeUpdateTime("fCombatAcquireOptimalRangeUpdateTime", 0.5f);
}   // namespace f4m_142b7b9d0

// @f4 0x142b7ba10
namespace f4m_142b7ba10 {
// src: PC_PDB_2019 0x1429ed3b0: fCombatAcquireTargetRange. One definition, two functions: its dynamic initializer 0x1429ed3b0 and its atexit
// destructor 0x142b7ba10.
SettingT<GameSettingCollection> fCombatAcquireTargetRange("fCombatAcquireTargetRange", 128.0f);
}   // namespace f4m_142b7ba10

// @f4 0x142b7ba50
namespace f4m_142b7ba50 {
// src: PC_PDB_2019 0x1429ed420: fCombatAcquireTurretFindAmmoDistance. One definition, two functions: its dynamic initializer 0x1429ed420 and its atexit
// destructor 0x142b7ba50.
SettingT<GameSettingCollection> fCombatAcquireTurretFindAmmoDistance("fCombatAcquireTurretFindAmmoDistance", 384.0f);
}   // namespace f4m_142b7ba50

// @f4 0x142b7ba90
namespace f4m_142b7ba90 {
// src: PC_PDB_2019 0x1429ed490: fCombatAcquireTurretTargetAngleThreshold. One definition, two functions: its dynamic initializer 0x1429ed490 and its atexit
// destructor 0x142b7ba90.
SettingT<GameSettingCollection> fCombatAcquireTurretTargetAngleThreshold("fCombatAcquireTurretTargetAngleThreshold", 40.0f);
}   // namespace f4m_142b7ba90

// @f4 0x142b7bad0
namespace f4m_142b7bad0 {
// src: PC_PDB_2019 0x1429ed500: fCombatAcquireWeaponFindAmmoDistance. One definition, two functions: its dynamic initializer 0x1429ed500 and its atexit
// destructor 0x142b7bad0.
SettingT<GameSettingCollection> fCombatAcquireWeaponFindAmmoDistance("fCombatAcquireWeaponFindAmmoDistance", 384.0f);
}   // namespace f4m_142b7bad0

// @f4 0x142b7bb10
namespace f4m_142b7bb10 {
// src: PC_PDB_2019 0x1429ed570: fCombatAcquireWeaponMeleeScoreMult. One definition, two functions: its dynamic initializer 0x1429ed570 and its atexit
// destructor 0x142b7bb10.
SettingT<GameSettingCollection> fCombatAcquireWeaponMeleeScoreMult("fCombatAcquireWeaponMeleeScoreMult", 0.5f);
}   // namespace f4m_142b7bb10

// @f4 0x142b7bb50
namespace f4m_142b7bb50 {
// src: PC_PDB_2019 0x1429ed5e0: fCombatActiveOptimalRangeMaxRangeOffset. One definition, two functions: its dynamic initializer 0x1429ed5e0 and its atexit
// destructor 0x142b7bb50.
SettingT<GameSettingCollection> fCombatActiveOptimalRangeMaxRangeOffset("fCombatActiveOptimalRangeMaxRangeOffset", 128.0f);
}   // namespace f4m_142b7bb50

// @f4 0x142b7bb90
namespace f4m_142b7bb90 {
// src: PC_PDB_2019 0x1429ed650: fCombatActiveOptimalRangeTargetHeightMult. One definition, two functions: its dynamic initializer 0x1429ed650 and its atexit
// destructor 0x142b7bb90.
SettingT<GameSettingCollection> fCombatActiveOptimalRangeTargetHeightMult("fCombatActiveOptimalRangeTargetHeightMult", 2.0f);
}   // namespace f4m_142b7bb90

// @f4 0x142b7bbd0
namespace f4m_142b7bbd0 {
// src: PC_PDB_2019 0x1429ed6c0: fCombatAdjustRangeAngleChanceMax. One definition, two functions: its dynamic initializer 0x1429ed6c0 and its atexit
// destructor 0x142b7bbd0.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleChanceMax("fCombatAdjustRangeAngleChanceMax", 0.75f);
}   // namespace f4m_142b7bbd0

// @f4 0x142b7bc10
namespace f4m_142b7bc10 {
// src: PC_PDB_2019 0x1429ed730: fCombatAdjustRangeAngleChanceMin. One definition, two functions: its dynamic initializer 0x1429ed730 and its atexit
// destructor 0x142b7bc10.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleChanceMin("fCombatAdjustRangeAngleChanceMin", 0.5f);
}   // namespace f4m_142b7bc10

// @f4 0x142b7bc50
namespace f4m_142b7bc50 {
// src: PC_PDB_2019 0x1429ed7a0: fCombatAdjustRangeAngleMax. One definition, two functions: its dynamic initializer 0x1429ed7a0 and its atexit
// destructor 0x142b7bc50.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleMax("fCombatAdjustRangeAngleMax", 45.0f);
}   // namespace f4m_142b7bc50

// @f4 0x142b7bc90
namespace f4m_142b7bc90 {
// src: PC_PDB_2019 0x1429ed810: fCombatAdjustRangeAngleMin. One definition, two functions: its dynamic initializer 0x1429ed810 and its atexit
// destructor 0x142b7bc90.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleMin("fCombatAdjustRangeAngleMin", 30.0f);
}   // namespace f4m_142b7bc90

// @f4 0x142b7bcd0
namespace f4m_142b7bcd0 {
// src: PC_PDB_2019 0x1429ed880: fCombatAdjustRangeAngleTargetAimCone. One definition, two functions: its dynamic initializer 0x1429ed880 and its atexit
// destructor 0x142b7bcd0.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleTargetAimCone("fCombatAdjustRangeAngleTargetAimCone", 2.5f);
}   // namespace f4m_142b7bcd0

// @f4 0x142b7bd10
namespace f4m_142b7bd10 {
// src: PC_PDB_2019 0x1429ed8f0: fCombatAdjustRangeBufferDistance. One definition, two functions: its dynamic initializer 0x1429ed8f0 and its atexit
// destructor 0x142b7bd10.
SettingT<GameSettingCollection> fCombatAdjustRangeBufferDistance("fCombatAdjustRangeBufferDistance", 64.0f);
}   // namespace f4m_142b7bd10

// @f4 0x142b7bd50
namespace f4m_142b7bd50 {
// src: PC_PDB_2019 0x1429ed960: fCombatAdjustRangeChanceMax. One definition, two functions: its dynamic initializer 0x1429ed960 and its atexit
// destructor 0x142b7bd50.
SettingT<GameSettingCollection> fCombatAdjustRangeChanceMax("fCombatAdjustRangeChanceMax", 1.0f);
}   // namespace f4m_142b7bd50

// @f4 0x142b7bd90
namespace f4m_142b7bd90 {
// src: PC_PDB_2019 0x1429ed9d0: fCombatAdjustRangeChanceMin. One definition, two functions: its dynamic initializer 0x1429ed9d0 and its atexit
// destructor 0x142b7bd90.
SettingT<GameSettingCollection> fCombatAdjustRangeChanceMin("fCombatAdjustRangeChanceMin", 0.0f);
}   // namespace f4m_142b7bd90

// @f4 0x142b7bdd0
namespace f4m_142b7bdd0 {
// src: PC_PDB_2019 0x1429eda40: fCombatAdjustRangeCrouchChance. One definition, two functions: its dynamic initializer 0x1429eda40 and its atexit
// destructor 0x142b7bdd0.
SettingT<GameSettingCollection> fCombatAdjustRangeCrouchChance("fCombatAdjustRangeCrouchChance", 0.75f);
}   // namespace f4m_142b7bdd0

// @f4 0x142b7be10
namespace f4m_142b7be10 {
// src: PC_PDB_2019 0x1429edab0: fCombatAdjustRangeCrouchDistanceMax. One definition, two functions: its dynamic initializer 0x1429edab0 and its atexit
// destructor 0x142b7be10.
SettingT<GameSettingCollection> fCombatAdjustRangeCrouchDistanceMax("fCombatAdjustRangeCrouchDistanceMax", 192.0f);
}   // namespace f4m_142b7be10

// @f4 0x142b7be50
namespace f4m_142b7be50 {
// src: PC_PDB_2019 0x1429edb20: fCombatAdjustRangeDelayTimeMax. One definition, two functions: its dynamic initializer 0x1429edb20 and its atexit
// destructor 0x142b7be50.
SettingT<GameSettingCollection> fCombatAdjustRangeDelayTimeMax("fCombatAdjustRangeDelayTimeMax", 5.0f);
}   // namespace f4m_142b7be50

// @f4 0x142b7be90
namespace f4m_142b7be90 {
// src: PC_PDB_2019 0x1429edb90: fCombatAdjustRangeDelayTimeMin. One definition, two functions: its dynamic initializer 0x1429edb90 and its atexit
// destructor 0x142b7be90.
SettingT<GameSettingCollection> fCombatAdjustRangeDelayTimeMin("fCombatAdjustRangeDelayTimeMin", 0.5f);
}   // namespace f4m_142b7be90

// @f4 0x142b7bed0
namespace f4m_142b7bed0 {
// src: PC_PDB_2019 0x1429edc00: fCombatAdjustRangeDirectionChanceMax. One definition, two functions: its dynamic initializer 0x1429edc00 and its atexit
// destructor 0x142b7bed0.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionChanceMax("fCombatAdjustRangeDirectionChanceMax", 0.9f);
}   // namespace f4m_142b7bed0

// @f4 0x142b7bf10
namespace f4m_142b7bf10 {
// src: PC_PDB_2019 0x1429edc70: fCombatAdjustRangeDirectionChanceMid. One definition, two functions: its dynamic initializer 0x1429edc70 and its atexit
// destructor 0x142b7bf10.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionChanceMid("fCombatAdjustRangeDirectionChanceMid", 0.5f);
}   // namespace f4m_142b7bf10

// @f4 0x142b7bf50
namespace f4m_142b7bf50 {
// src: PC_PDB_2019 0x1429edce0: fCombatAdjustRangeDirectionChanceMin. One definition, two functions: its dynamic initializer 0x1429edce0 and its atexit
// destructor 0x142b7bf50.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionChanceMin("fCombatAdjustRangeDirectionChanceMin", 0.1f);
}   // namespace f4m_142b7bf50

// @f4 0x142b7bf90
namespace f4m_142b7bf90 {
// src: PC_PDB_2019 0x1429edd50: fCombatAdjustRangeDirectionDistanceMultMax. One definition, two functions: its dynamic initializer 0x1429edd50 and its atexit
// destructor 0x142b7bf90.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionDistanceMultMax("fCombatAdjustRangeDirectionDistanceMultMax", 0.75f);
}   // namespace f4m_142b7bf90

// @f4 0x142b7bfd0
namespace f4m_142b7bfd0 {
// src: PC_PDB_2019 0x1429eddc0: fCombatAdjustRangeDirectionDistanceMultMin. One definition, two functions: its dynamic initializer 0x1429eddc0 and its atexit
// destructor 0x142b7bfd0.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionDistanceMultMin("fCombatAdjustRangeDirectionDistanceMultMin", 0.25f);
}   // namespace f4m_142b7bfd0
