// src/f4staging/f4blk_142b90000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b91010
namespace f4m_142b91010 {
// src: PC_PDB_2019 0x142a12a30: fCombatThreatExplosionDetectionDistance. One definition, two functions: its dynamic initializer 0x142a12a30 and its atexit
// destructor 0x142b91010.
SettingT<GameSettingCollection> fCombatThreatExplosionDetectionDistance("fCombatThreatExplosionDetectionDistance", 384.0f);
}   // namespace f4m_142b91010

// @f4 0x142b91050
namespace f4m_142b91050 {
// src: PC_PDB_2019 0x142a12aa0: fCombatThreatExplosionExpireTime. One definition, two functions: its dynamic initializer 0x142a12aa0 and its atexit
// destructor 0x142b91050.
SettingT<GameSettingCollection> fCombatThreatExplosionExpireTime("fCombatThreatExplosionExpireTime", 1.0f);
}   // namespace f4m_142b91050

// @f4 0x142b91090
namespace f4m_142b91090 {
// src: PC_PDB_2019 0x142a12b10: fCombatThreatExplosionMinimumDamage. One definition, two functions: its dynamic initializer 0x142a12b10 and its atexit
// destructor 0x142b91090.
SettingT<GameSettingCollection> fCombatThreatExplosionMinimumDamage("fCombatThreatExplosionMinimumDamage", 20.0f);
}   // namespace f4m_142b91090

// @f4 0x142b910d0
namespace f4m_142b910d0 {
// src: PC_PDB_2019 0x142a12b80: fCombatThreatExplosionMinimumRadius. One definition, two functions: its dynamic initializer 0x142a12b80 and its atexit
// destructor 0x142b910d0.
SettingT<GameSettingCollection> fCombatThreatExplosionMinimumRadius("fCombatThreatExplosionMinimumRadius", 32.0f);
}   // namespace f4m_142b910d0

// @f4 0x142b91110
namespace f4m_142b91110 {
// src: PC_PDB_2019 0x142a12bf0: fCombatThreatExplosiveObjectThreatTime. One definition, two functions: its dynamic initializer 0x142a12bf0 and its atexit
// destructor 0x142b91110.
SettingT<GameSettingCollection> fCombatThreatExplosiveObjectThreatTime("fCombatThreatExplosiveObjectThreatTime", 3.0f);
}   // namespace f4m_142b91110

// @f4 0x142b91150
namespace f4m_142b91150 {
// src: PC_PDB_2019 0x142a12c60: fCombatThreatGrenadeStartTime. One definition, two functions: its dynamic initializer 0x142a12c60 and its atexit
// destructor 0x142b91150.
SettingT<GameSettingCollection> fCombatThreatGrenadeStartTime("fCombatThreatGrenadeStartTime", 0.5f);
}   // namespace f4m_142b91150

// @f4 0x142b91190
namespace f4m_142b91190 {
// src: PC_PDB_2019 0x142a12cd0: fCombatThreatLOFExpireTime. One definition, two functions: its dynamic initializer 0x142a12cd0 and its atexit
// destructor 0x142b91190.
SettingT<GameSettingCollection> fCombatThreatLOFExpireTime("fCombatThreatLOFExpireTime", 0.25f);
}   // namespace f4m_142b91190

// @f4 0x142b911d0
namespace f4m_142b911d0 {
// src: PC_PDB_2019 0x142a12d40: fCombatThreatLOFMaxLength. One definition, two functions: its dynamic initializer 0x142a12d40 and its atexit
// destructor 0x142b911d0.
SettingT<GameSettingCollection> fCombatThreatLOFMaxLength("fCombatThreatLOFMaxLength", 4096.0f);
}   // namespace f4m_142b911d0

// @f4 0x142b91210
namespace f4m_142b91210 {
// src: PC_PDB_2019 0x142a12db0: fCombatThreatLOFSpeedThreshold. One definition, two functions: its dynamic initializer 0x142a12db0 and its atexit
// destructor 0x142b91210.
SettingT<GameSettingCollection> fCombatThreatLOFSpeedThreshold("fCombatThreatLOFSpeedThreshold", 2500.0f);
}   // namespace f4m_142b91210

// @f4 0x142b91250
namespace f4m_142b91250 {
// src: PC_PDB_2019 0x142a12e20: fCombatThreatMeleeExpireTime. One definition, two functions: its dynamic initializer 0x142a12e20 and its atexit
// destructor 0x142b91250.
SettingT<GameSettingCollection> fCombatThreatMeleeExpireTime("fCombatThreatMeleeExpireTime", 0.5f);
}   // namespace f4m_142b91250

// @f4 0x142b91290
namespace f4m_142b91290 {
// src: PC_PDB_2019 0x142a12e90: fCombatThreatMineEndTime. One definition, two functions: its dynamic initializer 0x142a12e90 and its atexit
// destructor 0x142b91290.
SettingT<GameSettingCollection> fCombatThreatMineEndTime("fCombatThreatMineEndTime", 3.0f);
}   // namespace f4m_142b91290

// @f4 0x142b912d0
namespace f4m_142b912d0 {
// src: PC_PDB_2019 0x142a12f00: fCombatThreatMissedThreatAnticipateTime. One definition, two functions: its dynamic initializer 0x142a12f00 and its atexit
// destructor 0x142b912d0.
SettingT<GameSettingCollection> fCombatThreatMissedThreatAnticipateTime("fCombatThreatMissedThreatAnticipateTime", 0.25f);
}   // namespace f4m_142b912d0

// @f4 0x142b91310
namespace f4m_142b91310 {
// src: PC_PDB_2019 0x142a12f70: fCombatThreatMissedThreatRadius. One definition, two functions: its dynamic initializer 0x142a12f70 and its atexit
// destructor 0x142b91310.
SettingT<GameSettingCollection> fCombatThreatMissedThreatRadius("fCombatThreatMissedThreatRadius", 64.0f);
}   // namespace f4m_142b91310

// @f4 0x142b91350
namespace f4m_142b91350 {
// src: PC_PDB_2019 0x142a12fe0: fCombatThreatProjectileCacheVelocityTime. One definition, two functions: its dynamic initializer 0x142a12fe0 and its atexit
// destructor 0x142b91350.
SettingT<GameSettingCollection> fCombatThreatProjectileCacheVelocityTime("fCombatThreatProjectileCacheVelocityTime", 0.1f);
}   // namespace f4m_142b91350

// @f4 0x142b91390
namespace f4m_142b91390 {
// src: PC_PDB_2019 0x142a13050: fCombatThreatProjectileMaxDistance. One definition, two functions: its dynamic initializer 0x142a13050 and its atexit
// destructor 0x142b91390.
SettingT<GameSettingCollection> fCombatThreatProjectileMaxDistance("fCombatThreatProjectileMaxDistance", 8192.0f);
}   // namespace f4m_142b91390

// @f4 0x142b913d0
namespace f4m_142b913d0 {
// src: PC_PDB_2019 0x142a130c0: fCombatThreatSetupPathAnticipateTime. One definition, two functions: its dynamic initializer 0x142a130c0 and its atexit
// destructor 0x142b913d0.
SettingT<GameSettingCollection> fCombatThreatSetupPathAnticipateTime("fCombatThreatSetupPathAnticipateTime", 0.5f);
}   // namespace f4m_142b913d0

// @f4 0x142b91410
namespace f4m_142b91410 {
// src: PC_PDB_2019 0x142a13130: fCombatThreatSetupPathAvoidNodeCost. One definition, two functions: its dynamic initializer 0x142a13130 and its atexit
// destructor 0x142b91410.
SettingT<GameSettingCollection> fCombatThreatSetupPathAvoidNodeCost("fCombatThreatSetupPathAvoidNodeCost", 1.5f);
}   // namespace f4m_142b91410

// @f4 0x142b91450
namespace f4m_142b91450 {
// src: PC_PDB_2019 0x142a131a0: fCombatThreatSetupPathEndTime. One definition, two functions: its dynamic initializer 0x142a131a0 and its atexit
// destructor 0x142b91450.
SettingT<GameSettingCollection> fCombatThreatSetupPathEndTime("fCombatThreatSetupPathEndTime", 10.0f);
}   // namespace f4m_142b91450

// @f4 0x142b91490
namespace f4m_142b91490 {
// src: PC_PDB_2019 0x142a13210: fCombatThreatSetupPathStartTime. One definition, two functions: its dynamic initializer 0x142a13210 and its atexit
// destructor 0x142b91490.
SettingT<GameSettingCollection> fCombatThreatSetupPathStartTime("fCombatThreatSetupPathStartTime", 0.25f);
}   // namespace f4m_142b91490

// @f4 0x142b914d0
namespace f4m_142b914d0 {
// src: PC_PDB_2019 0x142a13280: fCombatThreatTimedExplosionLength. One definition, two functions: its dynamic initializer 0x142a13280 and its atexit
// destructor 0x142b914d0.
SettingT<GameSettingCollection> fCombatThreatTimedExplosionLength("fCombatThreatTimedExplosionLength", 7.5f);
}   // namespace f4m_142b914d0

// @f4 0x142b91510
namespace f4m_142b91510 {
// src: PC_PDB_2019 0x142a132f0: fCombatThreatUpdateTimeMax. One definition, two functions: its dynamic initializer 0x142a132f0 and its atexit
// destructor 0x142b91510.
SettingT<GameSettingCollection> fCombatThreatUpdateTimeMax("fCombatThreatUpdateTimeMax", 0.25f);
}   // namespace f4m_142b91510

// @f4 0x142b91550
namespace f4m_142b91550 {
// src: PC_PDB_2019 0x142a13360: fCombatThreatUpdateTimeMin. One definition, two functions: its dynamic initializer 0x142a13360 and its atexit
// destructor 0x142b91550.
SettingT<GameSettingCollection> fCombatThreatUpdateTimeMin("fCombatThreatUpdateTimeMin", 0.125f);
}   // namespace f4m_142b91550

// @f4 0x142b91590
namespace f4m_142b91590 {
// src: PC_PDB_2019 0x142a133d0: fCombatThreatViewCone. One definition, two functions: its dynamic initializer 0x142a133d0 and its atexit
// destructor 0x142b91590.
SettingT<GameSettingCollection> fCombatThreatViewCone("fCombatThreatViewCone", 120.0f);
}   // namespace f4m_142b91590

// @f4 0x142b915d0
namespace f4m_142b915d0 {
// src: PC_PDB_2019 0x142a13440: fCombatUnreachableTargetCheckTime. One definition, two functions: its dynamic initializer 0x142a13440 and its atexit
// destructor 0x142b915d0.
SettingT<GameSettingCollection> fCombatUnreachableTargetCheckTime("fCombatUnreachableTargetCheckTime", 1.0f);
}   // namespace f4m_142b915d0

// @f4 0x142b91610
namespace f4m_142b91610 {
// src: PC_PDB_2019 0x142a134b0: fCombatUnreachableTargetCurrentScoreMult. One definition, two functions: its dynamic initializer 0x142a134b0 and its atexit
// destructor 0x142b91610.
SettingT<GameSettingCollection> fCombatUnreachableTargetCurrentScoreMult("fCombatUnreachableTargetCurrentScoreMult", 2.0f);
}   // namespace f4m_142b91610

// @f4 0x142b91650
namespace f4m_142b91650 {
// src: PC_PDB_2019 0x142a13520: fCombatUnreachableTargetPlayerScoreMult. One definition, two functions: its dynamic initializer 0x142a13520 and its atexit
// destructor 0x142b91650.
SettingT<GameSettingCollection> fCombatUnreachableTargetPlayerScoreMult("fCombatUnreachableTargetPlayerScoreMult", 2.0f);
}   // namespace f4m_142b91650

// @f4 0x142b91690
namespace f4m_142b91690 {
// src: PC_PDB_2019 0x142a13590: fCombatUseTurretInitialUpdateTime. One definition, two functions: its dynamic initializer 0x142a13590 and its atexit
// destructor 0x142b91690.
SettingT<GameSettingCollection> fCombatUseTurretInitialUpdateTime("fCombatUseTurretInitialUpdateTime", 2.0f);
}   // namespace f4m_142b91690

// @f4 0x142b916d0
namespace f4m_142b916d0 {
// src: PC_PDB_2019 0x142a13600: fCombatUseTurretTargetAngleThreshold. One definition, two functions: its dynamic initializer 0x142a13600 and its atexit
// destructor 0x142b916d0.
SettingT<GameSettingCollection> fCombatUseTurretTargetAngleThreshold("fCombatUseTurretTargetAngleThreshold", 50.0f);
}   // namespace f4m_142b916d0

// @f4 0x142b91710
namespace f4m_142b91710 {
// src: PC_PDB_2019 0x142a13670: fCombatUseTurretUpdateTime. One definition, two functions: its dynamic initializer 0x142a13670 and its atexit
// destructor 0x142b91710.
SettingT<GameSettingCollection> fCombatUseTurretUpdateTime("fCombatUseTurretUpdateTime", 0.5f);
}   // namespace f4m_142b91710

// @f4 0x142b91750
namespace f4m_142b91750 {
// src: PC_PDB_2019 0x142a136e0: fCombatViewAngleThresholdMax. One definition, two functions: its dynamic initializer 0x142a136e0 and its atexit
// destructor 0x142b91750.
SettingT<GameSettingCollection> fCombatViewAngleThresholdMax("fCombatViewAngleThresholdMax", 180.0f);
}   // namespace f4m_142b91750

// @f4 0x142b91790
namespace f4m_142b91790 {
// src: PC_PDB_2019 0x142a13750: fCombatViewAngleThresholdMin. One definition, two functions: its dynamic initializer 0x142a13750 and its atexit
// destructor 0x142b91790.
SettingT<GameSettingCollection> fCombatViewAngleThresholdMin("fCombatViewAngleThresholdMin", 90.0f);
}   // namespace f4m_142b91790

// @f4 0x142b917d0
namespace f4m_142b917d0 {
// src: PC_PDB_2019 0x142a137c0: fCombatViewDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a137c0 and its atexit
// destructor 0x142b917d0.
SettingT<GameSettingCollection> fCombatViewDistanceThreshold("fCombatViewDistanceThreshold", 384.0f);
}   // namespace f4m_142b917d0

// @f4 0x142b91810
namespace f4m_142b91810 {
// src: PC_PDB_2019 0x142a13830: fCombatViewGlanceTimeMax. One definition, two functions: its dynamic initializer 0x142a13830 and its atexit
// destructor 0x142b91810.
SettingT<GameSettingCollection> fCombatViewGlanceTimeMax("fCombatViewGlanceTimeMax", 0.4f);
}   // namespace f4m_142b91810

// @f4 0x142b91850
namespace f4m_142b91850 {
// src: PC_PDB_2019 0x142a138a0: fCombatViewGlanceTimeMin. One definition, two functions: its dynamic initializer 0x142a138a0 and its atexit
// destructor 0x142b91850.
SettingT<GameSettingCollection> fCombatViewGlanceTimeMin("fCombatViewGlanceTimeMin", 0.25f);
}   // namespace f4m_142b91850

// @f4 0x142b91890
namespace f4m_142b91890 {
// src: PC_PDB_2019 0x142a13910: fCombatViewPathDistanceMax. One definition, two functions: its dynamic initializer 0x142a13910 and its atexit
// destructor 0x142b91890.
SettingT<GameSettingCollection> fCombatViewPathDistanceMax("fCombatViewPathDistanceMax", 256.0f);
}   // namespace f4m_142b91890

// @f4 0x142b918d0
namespace f4m_142b918d0 {
// src: PC_PDB_2019 0x142a13980: fCombatViewPathDistanceMin. One definition, two functions: its dynamic initializer 0x142a13980 and its atexit
// destructor 0x142b918d0.
SettingT<GameSettingCollection> fCombatViewPathDistanceMin("fCombatViewPathDistanceMin", 128.0f);
}   // namespace f4m_142b918d0

// @f4 0x142b91910
namespace f4m_142b91910 {
// src: PC_PDB_2019 0x142a139f0: fCombatViewPathLookAheadTime. One definition, two functions: its dynamic initializer 0x142a139f0 and its atexit
// destructor 0x142b91910.
SettingT<GameSettingCollection> fCombatViewPathLookAheadTime("fCombatViewPathLookAheadTime", 1.0f);
}   // namespace f4m_142b91910

// @f4 0x142b91950
namespace f4m_142b91950 {
// src: PC_PDB_2019 0x142a13a60: fCombatViewPathUpdateTime. One definition, two functions: its dynamic initializer 0x142a13a60 and its atexit
// destructor 0x142b91950.
SettingT<GameSettingCollection> fCombatViewPathUpdateTime("fCombatViewPathUpdateTime", 0.1f);
}   // namespace f4m_142b91950

// @f4 0x142b91990
namespace f4m_142b91990 {
// src: PC_PDB_2019 0x142a13ad0: fCombatViewPathWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a13ad0 and its atexit
// destructor 0x142b91990.
SettingT<GameSettingCollection> fCombatViewPathWaitTimeMax("fCombatViewPathWaitTimeMax", 5.0f);
}   // namespace f4m_142b91990

// @f4 0x142b919d0
namespace f4m_142b919d0 {
// src: PC_PDB_2019 0x142a13b40: fCombatViewPathWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a13b40 and its atexit
// destructor 0x142b919d0.
SettingT<GameSettingCollection> fCombatViewPathWaitTimeMin("fCombatViewPathWaitTimeMin", 2.5f);
}   // namespace f4m_142b919d0

// @f4 0x142b91a10
namespace f4m_142b91a10 {
// src: PC_PDB_2019 0x142a13bb0: fCombatViewTargetLastSeenTimeLimit. One definition, two functions: its dynamic initializer 0x142a13bb0 and its atexit
// destructor 0x142b91a10.
SettingT<GameSettingCollection> fCombatViewTargetLastSeenTimeLimit("fCombatViewTargetLastSeenTimeLimit", 5.0f);
}   // namespace f4m_142b91a10

// @f4 0x142b91a50
namespace f4m_142b91a50 {
// src: PC_PDB_2019 0x142a13c20: fcombatRangedGunFireChargeUpdateTime. One definition, two functions: its dynamic initializer 0x142a13c20 and its atexit
// destructor 0x142b91a50.
SettingT<GameSettingCollection> fcombatRangedGunFireChargeUpdateTime("fcombatRangedGunFireChargeUpdateTime", 0.1f);
}   // namespace f4m_142b91a50

// @f4 0x142b91a90
namespace f4m_142b91a90 {
// src: PC_PDB_2019 0x142a13c90: iCombatAimMaxIterations. One definition, two functions: its dynamic initializer 0x142a13c90 and its atexit
// destructor 0x142b91a90.
SettingT<GameSettingCollection> iCombatAimMaxIterations("iCombatAimMaxIterations", 10);
}   // namespace f4m_142b91a90

// @f4 0x142b91ad0
namespace f4m_142b91ad0 {
// src: PC_PDB_2019 0x142a13cf0: iCombatAlternateTargetAttractionMinGroupCount. One definition, two functions: its dynamic initializer 0x142a13cf0 and its atexit
// destructor 0x142b91ad0.
SettingT<GameSettingCollection> iCombatAlternateTargetAttractionMinGroupCount("iCombatAlternateTargetAttractionMinGroupCount", 4);
}   // namespace f4m_142b91ad0

// @f4 0x142b91b10
namespace f4m_142b91b10 {
// src: PC_PDB_2019 0x142a13d50: iCombatChargingAngleOffsetCount. One definition, two functions: its dynamic initializer 0x142a13d50 and its atexit
// destructor 0x142b91b10.
SettingT<GameSettingCollection> iCombatChargingAngleOffsetCount("iCombatChargingAngleOffsetCount", 2);
}   // namespace f4m_142b91b10

// @f4 0x142b91b50
namespace f4m_142b91b50 {
// src: PC_PDB_2019 0x142a13db0: iCombatChargingAngleOffsetGoalCount. One definition, two functions: its dynamic initializer 0x142a13db0 and its atexit
// destructor 0x142b91b50.
SettingT<GameSettingCollection> iCombatChargingAngleOffsetGoalCount("iCombatChargingAngleOffsetGoalCount", 2);
}   // namespace f4m_142b91b50

// @f4 0x142b91b90
namespace f4m_142b91b90 {
// src: PC_PDB_2019 0x142a13e10: iCombatChargingDirectionOffsetCount. One definition, two functions: its dynamic initializer 0x142a13e10 and its atexit
// destructor 0x142b91b90.
SettingT<GameSettingCollection> iCombatChargingDirectionOffsetCount("iCombatChargingDirectionOffsetCount", 2);
}   // namespace f4m_142b91b90

// @f4 0x142b91bd0
namespace f4m_142b91bd0 {
// src: PC_PDB_2019 0x142a13e70: iCombatCoverBlindFireMinClipCount. One definition, two functions: its dynamic initializer 0x142a13e70 and its atexit
// destructor 0x142b91bd0.
SettingT<GameSettingCollection> iCombatCoverBlindFireMinClipCount("iCombatCoverBlindFireMinClipCount", 5);
}   // namespace f4m_142b91bd0

// @f4 0x142b91c10
namespace f4m_142b91c10 {
// src: PC_PDB_2019 0x142a13ed0: iCombatCoverFlankMemberCount. One definition, two functions: its dynamic initializer 0x142a13ed0 and its atexit
// destructor 0x142b91c10.
SettingT<GameSettingCollection> iCombatCoverFlankMemberCount("iCombatCoverFlankMemberCount", 2);
}   // namespace f4m_142b91c10

// @f4 0x142b91c50
namespace f4m_142b91c50 {
// src: PC_PDB_2019 0x142a13f30: iCombatCoverMantleCollisionQueryCount. One definition, two functions: its dynamic initializer 0x142a13f30 and its atexit
// destructor 0x142b91c50.
SettingT<GameSettingCollection> iCombatCoverMantleCollisionQueryCount("iCombatMantleCollisionQueryCount", 6);
}   // namespace f4m_142b91c50

// @f4 0x142b91c90
namespace f4m_142b91c90 {
// src: PC_PDB_2019 0x142a13f90: iCombatFlankingAngleOffsetCount. One definition, two functions: its dynamic initializer 0x142a13f90 and its atexit
// destructor 0x142b91c90.
SettingT<GameSettingCollection> iCombatFlankingAngleOffsetCount("iCombatFlankingAngleOffsetCount", 2);
}   // namespace f4m_142b91c90

// @f4 0x142b91cd0
namespace f4m_142b91cd0 {
// src: PC_PDB_2019 0x142a13ff0: iCombatFlankingAngleOffsetGoalCount. One definition, two functions: its dynamic initializer 0x142a13ff0 and its atexit
// destructor 0x142b91cd0.
SettingT<GameSettingCollection> iCombatFlankingAngleOffsetGoalCount("iCombatFlankingAngleOffsetGoalCount", 2);
}   // namespace f4m_142b91cd0

// @f4 0x142b91d10
namespace f4m_142b91d10 {
// src: PC_PDB_2019 0x142a14050: iCombatFlankingDirectionOffsetCount. One definition, two functions: its dynamic initializer 0x142a14050 and its atexit
// destructor 0x142b91d10.
SettingT<GameSettingCollection> iCombatFlankingDirectionOffsetCount("iCombatFlankingDirectionOffsetCount", 2);
}   // namespace f4m_142b91d10

// @f4 0x142b91d50
namespace f4m_142b91d50 {
// src: PC_PDB_2019 0x142a140b0: iCombatFollowTargetGoalLocationCount. One definition, two functions: its dynamic initializer 0x142a140b0 and its atexit
// destructor 0x142b91d50.
SettingT<GameSettingCollection> iCombatFollowTargetGoalLocationCount("iCombatFollowTargetGoalLocationCount", 24);
}   // namespace f4m_142b91d50

// @f4 0x142b91d90
namespace f4m_142b91d90 {
// src: PC_PDB_2019 0x142a14110: iCombatGroupMemberKilledGlanceCount. One definition, two functions: its dynamic initializer 0x142a14110 and its atexit
// destructor 0x142b91d90.
SettingT<GameSettingCollection> iCombatGroupMemberKilledGlanceCount("iCombatGroupMemberKilledGlanceCount", 2);
}   // namespace f4m_142b91d90

// @f4 0x142b91dd0
namespace f4m_142b91dd0 {
// src: PC_PDB_2019 0x142a14170: iCombatHoverLocationCheckCount. One definition, two functions: its dynamic initializer 0x142a14170 and its atexit
// destructor 0x142b91dd0.
SettingT<GameSettingCollection> iCombatHoverLocationCheckCount("iCombatHoverLocationCheckCount", 8);
}   // namespace f4m_142b91dd0

// @f4 0x142b91e10
namespace f4m_142b91e10 {
// src: PC_PDB_2019 0x142a141d0: iCombatMaintainOptimalRangeLocationCount. One definition, two functions: its dynamic initializer 0x142a141d0 and its atexit
// destructor 0x142b91e10.
SettingT<GameSettingCollection> iCombatMaintainOptimalRangeLocationCount("iCombatMaintainOptimalRangeLocationCount", 5);
}   // namespace f4m_142b91e10

// @f4 0x142b91e50
namespace f4m_142b91e50 {
// src: PC_PDB_2019 0x142a14230: iCombatOptimalRangeTargetVisibilityGroupCount. One definition, two functions: its dynamic initializer 0x142a14230 and its atexit
// destructor 0x142b91e50.
SettingT<GameSettingCollection> iCombatOptimalRangeTargetVisibilityGroupCount("iCombatOptimalRangeTargetVisibilityGroupCount", 2);
}   // namespace f4m_142b91e50

// @f4 0x142b91e90
namespace f4m_142b91e90 {
// src: PC_PDB_2019 0x142a14290: iCombatPathingSplineSubSegmentCount. One definition, two functions: its dynamic initializer 0x142a14290 and its atexit
// destructor 0x142b91e90.
SettingT<GameSettingCollection> iCombatPathingSplineSubSegmentCount("iCombatPathingSplineSubSegmentCount", 10);
}   // namespace f4m_142b91e90

// @f4 0x142b91ed0
namespace f4m_142b91ed0 {
// src: PC_PDB_2019 0x142a142f0: iCombatPathingStraightPathIntervalMaxCount. One definition, two functions: its dynamic initializer 0x142a142f0 and its atexit
// destructor 0x142b91ed0.
SettingT<GameSettingCollection> iCombatPathingStraightPathIntervalMaxCount("iCombatPathingStraightPathIntervalMaxCount", 4);
}   // namespace f4m_142b91ed0

// @f4 0x142b91f10
namespace f4m_142b91f10 {
// src: PC_PDB_2019 0x142a14350: iCombatRangedGrenadeThrowAtGroupTargetCountMax. One definition, two functions: its dynamic initializer 0x142a14350 and its atexit
// destructor 0x142b91f10.
SettingT<GameSettingCollection> iCombatRangedGrenadeThrowAtGroupTargetCountMax("iCombatRangedGrenadeThrowAtGroupTargetCountMax", 3);
}   // namespace f4m_142b91f10

// @f4 0x142b91f50
namespace f4m_142b91f50 {
// src: PC_PDB_2019 0x142a143b0: iCombatRangedGrenadeThrowAtGroupTargetCountMin. One definition, two functions: its dynamic initializer 0x142a143b0 and its atexit
// destructor 0x142b91f50.
SettingT<GameSettingCollection> iCombatRangedGrenadeThrowAtGroupTargetCountMin("iCombatRangedGrenadeThrowAtGroupTargetCountMin", 2);
}   // namespace f4m_142b91f50

// @f4 0x142b91f90
namespace f4m_142b91f90 {
// src: PC_PDB_2019 0x142a14410: iCombatRetargetAttackMinimumTargetCount. One definition, two functions: its dynamic initializer 0x142a14410 and its atexit
// destructor 0x142b91f90.
SettingT<GameSettingCollection> iCombatRetargetAttackMinimumTargetCount("iCombatRetargetAttackMinimumTargetCount", 2);
}   // namespace f4m_142b91f90

// @f4 0x142b91fd0
namespace f4m_142b91fd0 {
// src: PC_PDB_2019 0x142a14470: iCombatSearchDoorFailureMax. One definition, two functions: its dynamic initializer 0x142a14470 and its atexit
// destructor 0x142b91fd0.
SettingT<GameSettingCollection> iCombatSearchDoorFailureMax("iCombatSearchDoorFailureMax", 3);
}   // namespace f4m_142b91fd0
