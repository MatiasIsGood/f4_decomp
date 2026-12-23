// src/f4staging/f4blk_142b80000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b8c010
namespace f4m_142b8c010 {
// src: PC_PDB_2019 0x142a09e30: fCombatRangedGunBurstFireTimeVarianceMult. One definition, two functions: its dynamic initializer 0x142a09e30 and its atexit
// destructor 0x142b8c010.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeVarianceMult("fCombatRangedGunBurstFireTimeVarianceMult", 0.15f);
}   // namespace f4m_142b8c010

// @f4 0x142b8c050
namespace f4m_142b8c050 {
// src: PC_PDB_2019 0x142a09ea0: fCombatRangedGunChargeCooldownTimeMult. One definition, two functions: its dynamic initializer 0x142a09ea0 and its atexit
// destructor 0x142b8c050.
SettingT<GameSettingCollection> fCombatRangedGunChargeCooldownTimeMult("fCombatRangedGunChargeCooldownTimeMult", 1.0f);
}   // namespace f4m_142b8c050

// @f4 0x142b8c090
namespace f4m_142b8c090 {
// src: PC_PDB_2019 0x142a09f10: fCombatRangedGunChargeFireTimeMult. One definition, two functions: its dynamic initializer 0x142a09f10 and its atexit
// destructor 0x142b8c090.
SettingT<GameSettingCollection> fCombatRangedGunChargeFireTimeMult("fCombatRangedGunChargeFireTimeMult", 8.0f);
}   // namespace f4m_142b8c090

// @f4 0x142b8c0d0
namespace f4m_142b8c0d0 {
// src: PC_PDB_2019 0x142a09f80: fCombatRangedGunCooldownCrippledMultipleTimeMax. One definition, two functions: its dynamic initializer 0x142a09f80 and its atexit
// destructor 0x142b8c0d0.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMax("fCombatRangedGunCooldownCrippledMultipleTimeMax", 2.0f);
}   // namespace f4m_142b8c0d0

// @f4 0x142b8c110
namespace f4m_142b8c110 {
// src: PC_PDB_2019 0x142a09ff0: fCombatRangedGunCooldownCrippledMultipleTimeMin. One definition, two functions: its dynamic initializer 0x142a09ff0 and its atexit
// destructor 0x142b8c110.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMin("fCombatRangedGunCooldownCrippledMultipleTimeMin", 1.0f);
}   // namespace f4m_142b8c110

// @f4 0x142b8c150
namespace f4m_142b8c150 {
// src: PC_PDB_2019 0x142a0a060: fCombatRangedGunCooldownCrippledSingleTimeMax. One definition, two functions: its dynamic initializer 0x142a0a060 and its atexit
// destructor 0x142b8c150.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledSingleTimeMax("fCombatRangedGunCooldownCrippledSingleTimeMax", 1.0f);
}   // namespace f4m_142b8c150

// @f4 0x142b8c190
namespace f4m_142b8c190 {
// src: PC_PDB_2019 0x142a0a0d0: fCombatRangedGunCooldownCrippledSingleTimeMin. One definition, two functions: its dynamic initializer 0x142a0a0d0 and its atexit
// destructor 0x142b8c190.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledSingleTimeMin("fCombatRangedGunCooldownCrippledSingleTimeMin", 0.5f);
}   // namespace f4m_142b8c190

// @f4 0x142b8c1d0
namespace f4m_142b8c1d0 {
// src: PC_PDB_2019 0x142a0a140: fCombatRangedGunCooldownMovementSpeedMultMax. One definition, two functions: its dynamic initializer 0x142a0a140 and its atexit
// destructor 0x142b8c1d0.
SettingT<GameSettingCollection> fCombatRangedGunCooldownMovementSpeedMultMax("fCombatRangedGunCooldownMovementSpeedMultMax", 1.5f);
}   // namespace f4m_142b8c1d0

// @f4 0x142b8c210
namespace f4m_142b8c210 {
// src: PC_PDB_2019 0x142a0a1b0: fCombatRangedGunCooldownMovementSpeedMultMin. One definition, two functions: its dynamic initializer 0x142a0a1b0 and its atexit
// destructor 0x142b8c210.
SettingT<GameSettingCollection> fCombatRangedGunCooldownMovementSpeedMultMin("fCombatRangedGunCooldownMovementSpeedMultMin", 0.5f);
}   // namespace f4m_142b8c210

// @f4 0x142b8c250
namespace f4m_142b8c250 {
// src: PC_PDB_2019 0x142a0a220: fCombatRangedGunCooldownRecoilTimeMax. One definition, two functions: its dynamic initializer 0x142a0a220 and its atexit
// destructor 0x142b8c250.
SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMax("fCombatRangedGunCooldownRecoilTimeMax", 1.5f);
}   // namespace f4m_142b8c250

// @f4 0x142b8c290
namespace f4m_142b8c290 {
// src: PC_PDB_2019 0x142a0a290: fCombatRangedGunCooldownRecoilTimeMid. One definition, two functions: its dynamic initializer 0x142a0a290 and its atexit
// destructor 0x142b8c290.
SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMid("fCombatRangedGunCooldownRecoilTimeMid", 0.75f);
}   // namespace f4m_142b8c290

// @f4 0x142b8c2d0
namespace f4m_142b8c2d0 {
// src: PC_PDB_2019 0x142a0a300: fCombatRangedGunCooldownRecoilTimeMin. One definition, two functions: its dynamic initializer 0x142a0a300 and its atexit
// destructor 0x142b8c2d0.
SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMin("fCombatRangedGunCooldownRecoilTimeMin", 0.4f);
}   // namespace f4m_142b8c2d0

// @f4 0x142b8c310
namespace f4m_142b8c310 {
// src: PC_PDB_2019 0x142a0a370: fCombatRangedGunCooldownTimeMax. One definition, two functions: its dynamic initializer 0x142a0a370 and its atexit
// destructor 0x142b8c310.
SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMax("fCombatRangedGunCooldownTimeMax", 0.5f);
}   // namespace f4m_142b8c310

// @f4 0x142b8c350
namespace f4m_142b8c350 {
// src: PC_PDB_2019 0x142a0a3e0: fCombatRangedGunCooldownTimeMin. One definition, two functions: its dynamic initializer 0x142a0a3e0 and its atexit
// destructor 0x142b8c350.
SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMin("fCombatRangedGunCooldownTimeMin", 0.0f);
}   // namespace f4m_142b8c350

// @f4 0x142b8c390
namespace f4m_142b8c390 {
// src: PC_PDB_2019 0x142a0a450: fCombatRangedGunCooldownTimeVarianceMult. One definition, two functions: its dynamic initializer 0x142a0a450 and its atexit
// destructor 0x142b8c390.
SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeVarianceMult("fCombatRangedGunCooldownTimeVarianceMult", 0.33f);
}   // namespace f4m_142b8c390

// @f4 0x142b8c3d0
namespace f4m_142b8c3d0 {
// src: PC_PDB_2019 0x142a0a4c0: fCombatRangedGunFireChargeMultMax. One definition, two functions: its dynamic initializer 0x142a0a4c0 and its atexit
// destructor 0x142b8c3d0.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeMultMax("fCombatRangedGunFireChargeMultMax", 1.0f);
}   // namespace f4m_142b8c3d0

// @f4 0x142b8c410
namespace f4m_142b8c410 {
// src: PC_PDB_2019 0x142a0a530: fCombatRangedGunFireChargeMultMin. One definition, two functions: its dynamic initializer 0x142a0a530 and its atexit
// destructor 0x142b8c410.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeMultMin("fCombatRangedGunFireChargeMultMin", 0.5f);
}   // namespace f4m_142b8c410

// @f4 0x142b8c450
namespace f4m_142b8c450 {
// src: PC_PDB_2019 0x142a0a5a0: fCombatRangedGunFireChargeSuppressionMultMax. One definition, two functions: its dynamic initializer 0x142a0a5a0 and its atexit
// destructor 0x142b8c450.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeSuppressionMultMax("fCombatRangedGunFireChargeSuppressionMultMax", 0.25f);
}   // namespace f4m_142b8c450

// @f4 0x142b8c490
namespace f4m_142b8c490 {
// src: PC_PDB_2019 0x142a0a610: fCombatRangedGunFireChargeSuppressionMultMin. One definition, two functions: its dynamic initializer 0x142a0a610 and its atexit
// destructor 0x142b8c490.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeSuppressionMultMin("fCombatRangedGunFireChargeSuppressionMultMin", 0.1f);
}   // namespace f4m_142b8c490

// @f4 0x142b8c4d0
namespace f4m_142b8c4d0 {
// src: PC_PDB_2019 0x142a0a680: fCombatRangedGunFireWaitCrippledMultipleTimeMax. One definition, two functions: its dynamic initializer 0x142a0a680 and its atexit
// destructor 0x142b8c4d0.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledMultipleTimeMax("fCombatRangedGunFireWaitCrippledMultipleTimeMax", 2.0f);
}   // namespace f4m_142b8c4d0

// @f4 0x142b8c510
namespace f4m_142b8c510 {
// src: PC_PDB_2019 0x142a0a6f0: fCombatRangedGunFireWaitCrippledMultipleTimeMin. One definition, two functions: its dynamic initializer 0x142a0a6f0 and its atexit
// destructor 0x142b8c510.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledMultipleTimeMin("fCombatRangedGunFireWaitCrippledMultipleTimeMin", 1.0f);
}   // namespace f4m_142b8c510

// @f4 0x142b8c550
namespace f4m_142b8c550 {
// src: PC_PDB_2019 0x142a0a760: fCombatRangedGunFireWaitCrippledSingleTimeMax. One definition, two functions: its dynamic initializer 0x142a0a760 and its atexit
// destructor 0x142b8c550.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledSingleTimeMax("fCombatRangedGunFireWaitCrippledSingleTimeMax", 1.0f);
}   // namespace f4m_142b8c550

// @f4 0x142b8c590
namespace f4m_142b8c590 {
// src: PC_PDB_2019 0x142a0a7d0: fCombatRangedGunFireWaitCrippledSingleTimeMin. One definition, two functions: its dynamic initializer 0x142a0a7d0 and its atexit
// destructor 0x142b8c590.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledSingleTimeMin("fCombatRangedGunFireWaitCrippledSingleTimeMin", 0.5f);
}   // namespace f4m_142b8c590

// @f4 0x142b8c5d0
namespace f4m_142b8c5d0 {
// src: PC_PDB_2019 0x142a0a840: fCombatRangedGunFireWaitMovementSpeedMultMax. One definition, two functions: its dynamic initializer 0x142a0a840 and its atexit
// destructor 0x142b8c5d0.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitMovementSpeedMultMax("fCombatRangedGunFireWaitMovementSpeedMultMax", 1.5f);
}   // namespace f4m_142b8c5d0

// @f4 0x142b8c610
namespace f4m_142b8c610 {
// src: PC_PDB_2019 0x142a0a8b0: fCombatRangedGunFireWaitMovementSpeedMultMin. One definition, two functions: its dynamic initializer 0x142a0a8b0 and its atexit
// destructor 0x142b8c610.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitMovementSpeedMultMin("fCombatRangedGunFireWaitMovementSpeedMultMin", 0.5f);
}   // namespace f4m_142b8c610

// @f4 0x142b8c650
namespace f4m_142b8c650 {
// src: PC_PDB_2019 0x142a0a920: fCombatRangedGunFireWaitRecoilTimeMax. One definition, two functions: its dynamic initializer 0x142a0a920 and its atexit
// destructor 0x142b8c650.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMax("fCombatRangedGunFireWaitRecoilTimeMax", 1.5f);
}   // namespace f4m_142b8c650

// @f4 0x142b8c690
namespace f4m_142b8c690 {
// src: PC_PDB_2019 0x142a0a990: fCombatRangedGunFireWaitRecoilTimeMin. One definition, two functions: its dynamic initializer 0x142a0a990 and its atexit
// destructor 0x142b8c690.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMin("fCombatRangedGunFireWaitRecoilTimeMin", 0.0f);
}   // namespace f4m_142b8c690

// @f4 0x142b8c6d0
namespace f4m_142b8c6d0 {
// src: PC_PDB_2019 0x142a0aa00: fCombatRangedGunFireWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0aa00 and its atexit
// destructor 0x142b8c6d0.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMax("fCombatRangedGunFireWaitTimeMax", 2.0f);
}   // namespace f4m_142b8c6d0

// @f4 0x142b8c710
namespace f4m_142b8c710 {
// src: PC_PDB_2019 0x142a0aa70: fCombatRangedGunFireWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0aa70 and its atexit
// destructor 0x142b8c710.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMin("fCombatRangedGunFireWaitTimeMin", 0.0f);
}   // namespace f4m_142b8c710

// @f4 0x142b8c750
namespace f4m_142b8c750 {
// src: PC_PDB_2019 0x142a0aae0: fCombatRangedGunMovementSpeedMax. One definition, two functions: its dynamic initializer 0x142a0aae0 and its atexit
// destructor 0x142b8c750.
SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMax("fCombatRangedGunMovementSpeedMax", 250.0f);
}   // namespace f4m_142b8c750

// @f4 0x142b8c790
namespace f4m_142b8c790 {
// src: PC_PDB_2019 0x142a0ab50: fCombatRangedGunMovementSpeedMin. One definition, two functions: its dynamic initializer 0x142a0ab50 and its atexit
// destructor 0x142b8c790.
SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMin("fCombatRangedGunMovementSpeedMin", 100.0f);
}   // namespace f4m_142b8c790

// @f4 0x142b8c7d0
namespace f4m_142b8c7d0 {
// src: PC_PDB_2019 0x142a0abc0: fCombatRangedGunMovementSpeedThreshold. One definition, two functions: its dynamic initializer 0x142a0abc0 and its atexit
// destructor 0x142b8c7d0.
SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedThreshold("fCombatRangedGunMovementSpeedThreshold", 32.0f);
}   // namespace f4m_142b8c7d0

// @f4 0x142b8c810
namespace f4m_142b8c810 {
// src: PC_PDB_2019 0x142a0ac30: fCombatRangedGunProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a0ac30 and its atexit
// destructor 0x142b8c810.
SettingT<GameSettingCollection> fCombatRangedGunProjectileFiringArc("fCombatRangedGunProjectileFiringArc", 30.0f);
}   // namespace f4m_142b8c810

// @f4 0x142b8c850
namespace f4m_142b8c850 {
// src: PC_PDB_2019 0x142a0aca0: fCombatRangedGunReadyHeadingAngleMax. One definition, two functions: its dynamic initializer 0x142a0aca0 and its atexit
// destructor 0x142b8c850.
SettingT<GameSettingCollection> fCombatRangedGunReadyHeadingAngleMax("fCombatRangedGunReadyHeadingAngleMax", 45.0f);
}   // namespace f4m_142b8c850

// @f4 0x142b8c890
namespace f4m_142b8c890 {
// src: PC_PDB_2019 0x142a0ad10: fCombatRangedGunReadyHeadingAngleMin. One definition, two functions: its dynamic initializer 0x142a0ad10 and its atexit
// destructor 0x142b8c890.
SettingT<GameSettingCollection> fCombatRangedGunReadyHeadingAngleMin("fCombatRangedGunReadyHeadingAngleMin", 30.0f);
}   // namespace f4m_142b8c890

// @f4 0x142b8c8d0
namespace f4m_142b8c8d0 {
// src: PC_PDB_2019 0x142a0ad80: fCombatRangedGunReloadBehindCoverChanceMax. One definition, two functions: its dynamic initializer 0x142a0ad80 and its atexit
// destructor 0x142b8c8d0.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMax("fCombatRangedGunReloadBehindCoverChanceMax", 1.0f);
}   // namespace f4m_142b8c8d0

// @f4 0x142b8c910
namespace f4m_142b8c910 {
// src: PC_PDB_2019 0x142a0adf0: fCombatRangedGunReloadBehindCoverChanceMid. One definition, two functions: its dynamic initializer 0x142a0adf0 and its atexit
// destructor 0x142b8c910.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMid("fCombatRangedGunReloadBehindCoverChanceMid", 0.75f);
}   // namespace f4m_142b8c910

// @f4 0x142b8c950
namespace f4m_142b8c950 {
// src: PC_PDB_2019 0x142a0ae60: fCombatRangedGunReloadBehindCoverChanceMin. One definition, two functions: its dynamic initializer 0x142a0ae60 and its atexit
// destructor 0x142b8c950.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMin("fCombatRangedGunReloadBehindCoverChanceMin", 0.0f);
}   // namespace f4m_142b8c950

// @f4 0x142b8c990
namespace f4m_142b8c990 {
// src: PC_PDB_2019 0x142a0aed0: fCombatRangedGunReloadBehindCoverShuffleChance. One definition, two functions: its dynamic initializer 0x142a0aed0 and its atexit
// destructor 0x142b8c990.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverShuffleChance("fCombatRangedGunReloadBehindCoverShuffleChance", 1.0f);
}   // namespace f4m_142b8c990

// @f4 0x142b8c9d0
namespace f4m_142b8c9d0 {
// src: PC_PDB_2019 0x142a0af40: fCombatRangedGunReloadBehindCoverWidthMultMax. One definition, two functions: its dynamic initializer 0x142a0af40 and its atexit
// destructor 0x142b8c9d0.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverWidthMultMax("fCombatRangedGunReloadBehindCoverWidthMultMax", 3.0f);
}   // namespace f4m_142b8c9d0

// @f4 0x142b8ca10
namespace f4m_142b8ca10 {
// src: PC_PDB_2019 0x142a0afb0: fCombatRangedGunReloadBehindCoverWidthMultMin. One definition, two functions: its dynamic initializer 0x142a0afb0 and its atexit
// destructor 0x142b8ca10.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverWidthMultMin("fCombatRangedGunReloadBehindCoverWidthMultMin", 1.0f);
}   // namespace f4m_142b8ca10

// @f4 0x142b8ca50
namespace f4m_142b8ca50 {
// src: PC_PDB_2019 0x142a0b020: fCombatRangedGunReloadChargingChance. One definition, two functions: its dynamic initializer 0x142a0b020 and its atexit
// destructor 0x142b8ca50.
SettingT<GameSettingCollection> fCombatRangedGunReloadChargingChance("fCombatRangedGunReloadChargingChance", 0.75f);
}   // namespace f4m_142b8ca50

// @f4 0x142b8ca90
namespace f4m_142b8ca90 {
// src: PC_PDB_2019 0x142a0b090: fCombatRangedGunReloadChargingClipPercent. One definition, two functions: its dynamic initializer 0x142a0b090 and its atexit
// destructor 0x142b8ca90.
SettingT<GameSettingCollection> fCombatRangedGunReloadChargingClipPercent("fCombatRangedGunReloadChargingClipPercent", 1.0f);
}   // namespace f4m_142b8ca90

// @f4 0x142b8cad0
namespace f4m_142b8cad0 {
// src: PC_PDB_2019 0x142a0b100: fCombatRangedGunReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a0b100 and its atexit
// destructor 0x142b8cad0.
SettingT<GameSettingCollection> fCombatRangedGunReloadClipPercent("fCombatRangedGunReloadClipPercent", 0.67f);
}   // namespace f4m_142b8cad0

// @f4 0x142b8cb10
namespace f4m_142b8cb10 {
// src: PC_PDB_2019 0x142a0b170: fCombatRangedGunReloadTargetLastSeenTime. One definition, two functions: its dynamic initializer 0x142a0b170 and its atexit
// destructor 0x142b8cb10.
SettingT<GameSettingCollection> fCombatRangedGunReloadTargetLastSeenTime("fCombatRangedGunReloadTargetLastSeenTime", 1.0f);
}   // namespace f4m_142b8cb10

// @f4 0x142b8cb50
namespace f4m_142b8cb50 {
// src: PC_PDB_2019 0x142a0b1e0: fCombatRangedGunSemiAutoRecoilMax. One definition, two functions: its dynamic initializer 0x142a0b1e0 and its atexit
// destructor 0x142b8cb50.
SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMax("fCombatRangedGunSemiAutoRecoilMax", 10.0f);
}   // namespace f4m_142b8cb50

// @f4 0x142b8cb90
namespace f4m_142b8cb90 {
// src: PC_PDB_2019 0x142a0b250: fCombatRangedGunSemiAutoRecoilMin. One definition, two functions: its dynamic initializer 0x142a0b250 and its atexit
// destructor 0x142b8cb90.
SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMin("fCombatRangedGunSemiAutoRecoilMin", 1.0f);
}   // namespace f4m_142b8cb90

// @f4 0x142b8cbd0
namespace f4m_142b8cbd0 {
// src: PC_PDB_2019 0x142a0b2c0: fCombatRangedGunShotTime. One definition, two functions: its dynamic initializer 0x142a0b2c0 and its atexit
// destructor 0x142b8cbd0.
SettingT<GameSettingCollection> fCombatRangedGunShotTime("fCombatRangedGunShotTime", 0.1f);
}   // namespace f4m_142b8cbd0

// @f4 0x142b8cc10
namespace f4m_142b8cc10 {
// src: PC_PDB_2019 0x142a0b330: fCombatRangedGunSightedDistanceMax. One definition, two functions: its dynamic initializer 0x142a0b330 and its atexit
// destructor 0x142b8cc10.
SettingT<GameSettingCollection> fCombatRangedGunSightedDistanceMax("fCombatRangedGunSightedDistanceMax", 768.0f);
}   // namespace f4m_142b8cc10

// @f4 0x142b8cc50
namespace f4m_142b8cc50 {
// src: PC_PDB_2019 0x142a0b3a0: fCombatRangedGunSightedDistanceMin. One definition, two functions: its dynamic initializer 0x142a0b3a0 and its atexit
// destructor 0x142b8cc50.
SettingT<GameSettingCollection> fCombatRangedGunSightedDistanceMin("fCombatRangedGunSightedDistanceMin", 512.0f);
}   // namespace f4m_142b8cc50

// @f4 0x142b8cc90
namespace f4m_142b8cc90 {
// src: PC_PDB_2019 0x142a0b410: fCombatRangedGunSightedLastSeenTime. One definition, two functions: its dynamic initializer 0x142a0b410 and its atexit
// destructor 0x142b8cc90.
SettingT<GameSettingCollection> fCombatRangedGunSightedLastSeenTime("fCombatRangedGunSightedLastSeenTime", 5.0f);
}   // namespace f4m_142b8cc90

// @f4 0x142b8ccd0
namespace f4m_142b8ccd0 {
// src: PC_PDB_2019 0x142a0b480: fCombatRangedGunSuppressionBurstFireTimeContinuousMax. One definition, two functions: its dynamic initializer 0x142a0b480 and its atexit
// destructor 0x142b8ccd0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeContinuousMax("fCombatRangedGunSuppressionBurstFireTimeContinuousMax", 6.0f);
}   // namespace f4m_142b8ccd0

// @f4 0x142b8cd10
namespace f4m_142b8cd10 {
// src: PC_PDB_2019 0x142a0b4f0: fCombatRangedGunSuppressionBurstFireTimeContinuousMin. One definition, two functions: its dynamic initializer 0x142a0b4f0 and its atexit
// destructor 0x142b8cd10.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeContinuousMin("fCombatRangedGunSuppressionBurstFireTimeContinuousMin", 3.0f);
}   // namespace f4m_142b8cd10

// @f4 0x142b8cd50
namespace f4m_142b8cd50 {
// src: PC_PDB_2019 0x142a0b560: fCombatRangedGunSuppressionBurstFireTimeDistanceMult. One definition, two functions: its dynamic initializer 0x142a0b560 and its atexit
// destructor 0x142b8cd50.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeDistanceMult("fCombatRangedGunSuppressionBurstFireTimeDistanceMult", 0.25f);
}   // namespace f4m_142b8cd50

// @f4 0x142b8cd90
namespace f4m_142b8cd90 {
// src: PC_PDB_2019 0x142a0b5d0: fCombatRangedGunSuppressionBurstFireTimeMax. One definition, two functions: its dynamic initializer 0x142a0b5d0 and its atexit
// destructor 0x142b8cd90.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeMax("fCombatRangedGunSuppressionBurstFireTimeMax", 3.0f);
}   // namespace f4m_142b8cd90

// @f4 0x142b8cdd0
namespace f4m_142b8cdd0 {
// src: PC_PDB_2019 0x142a0b640: fCombatRangedGunSuppressionBurstFireTimeMid. One definition, two functions: its dynamic initializer 0x142a0b640 and its atexit
// destructor 0x142b8cdd0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeMid("fCombatRangedGunSuppressionBurstFireTimeMid", 2.0f);
}   // namespace f4m_142b8cdd0

// @f4 0x142b8ce10
namespace f4m_142b8ce10 {
// src: PC_PDB_2019 0x142a0b6b0: fCombatRangedGunSuppressionBurstFireTimeMin. One definition, two functions: its dynamic initializer 0x142a0b6b0 and its atexit
// destructor 0x142b8ce10.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeMin("fCombatRangedGunSuppressionBurstFireTimeMin", 1.5f);
}   // namespace f4m_142b8ce10

// @f4 0x142b8ce50
namespace f4m_142b8ce50 {
// src: PC_PDB_2019 0x142a0b720: fCombatRangedGunSuppressionBurstFireTimeVarianceMult. One definition, two functions: its dynamic initializer 0x142a0b720 and its atexit
// destructor 0x142b8ce50.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeVarianceMult("fCombatRangedGunSuppressionBurstFireTimeVarianceMult", 0.25f);
}   // namespace f4m_142b8ce50

// @f4 0x142b8ce90
namespace f4m_142b8ce90 {
// src: PC_PDB_2019 0x142a0b790: fCombatRangedGunSuppressionFireWaitRecoilTimeMax. One definition, two functions: its dynamic initializer 0x142a0b790 and its atexit
// destructor 0x142b8ce90.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitRecoilTimeMax("fCombatRangedGunSuppressionFireWaitRecoilTimeMax", 0.75f);
}   // namespace f4m_142b8ce90

// @f4 0x142b8ced0
namespace f4m_142b8ced0 {
// src: PC_PDB_2019 0x142a0b800: fCombatRangedGunSuppressionFireWaitRecoilTimeMin. One definition, two functions: its dynamic initializer 0x142a0b800 and its atexit
// destructor 0x142b8ced0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitRecoilTimeMin("fCombatRangedGunSuppressionFireWaitRecoilTimeMin", 0.0f);
}   // namespace f4m_142b8ced0

// @f4 0x142b8cf10
namespace f4m_142b8cf10 {
// src: PC_PDB_2019 0x142a0b870: fCombatRangedGunSuppressionFireWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0b870 and its atexit
// destructor 0x142b8cf10.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitTimeMax("fCombatRangedGunSuppressionFireWaitTimeMax", 0.5f);
}   // namespace f4m_142b8cf10

// @f4 0x142b8cf50
namespace f4m_142b8cf50 {
// src: PC_PDB_2019 0x142a0b8e0: fCombatRangedGunSuppressionFireWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0b8e0 and its atexit
// destructor 0x142b8cf50.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitTimeMin("fCombatRangedGunSuppressionFireWaitTimeMin", 0.0f);
}   // namespace f4m_142b8cf50

// @f4 0x142b8cf90
namespace f4m_142b8cf90 {
// src: PC_PDB_2019 0x142a0b950: fCombatRangedGunSuppressionFiringArc. One definition, two functions: its dynamic initializer 0x142a0b950 and its atexit
// destructor 0x142b8cf90.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFiringArc("fCombatRangedGunSuppressionFiringArc", 45.0f);
}   // namespace f4m_142b8cf90

// @f4 0x142b8cfd0
namespace f4m_142b8cfd0 {
// src: PC_PDB_2019 0x142a0b9c0: fCombatRangedGunSuppressiveFireBurstTimeMin. One definition, two functions: its dynamic initializer 0x142a0b9c0 and its atexit
// destructor 0x142b8cfd0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireBurstTimeMin("fCombatRangedGunSuppressiveFireBurstTimeMin", 1.0f);
}   // namespace f4m_142b8cfd0
