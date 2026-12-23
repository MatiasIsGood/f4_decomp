// src/f4staging/f4blk_142b70000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b7c010
namespace f4m_142b7c010 {
// src: PC_PDB_2019 0x1429ede30: fCombatAdjustRangeDistanceMultMax. One definition, two functions: its dynamic initializer 0x1429ede30 and its atexit
// destructor 0x142b7c010.
SettingT<GameSettingCollection> fCombatAdjustRangeDistanceMultMax("fCombatAdjustRangeDistanceMultMax", 8.0f);
}   // namespace f4m_142b7c010

// @f4 0x142b7c050
namespace f4m_142b7c050 {
// src: PC_PDB_2019 0x1429edea0: fCombatAdjustRangeDistanceMultMin. One definition, two functions: its dynamic initializer 0x1429edea0 and its atexit
// destructor 0x142b7c050.
SettingT<GameSettingCollection> fCombatAdjustRangeDistanceMultMin("fCombatAdjustRangeDistanceMultMin", 4.0f);
}   // namespace f4m_142b7c050

// @f4 0x142b7c090
namespace f4m_142b7c090 {
// src: PC_PDB_2019 0x1429edf10: fCombatAdjustRangeShuffleChance. One definition, two functions: its dynamic initializer 0x1429edf10 and its atexit
// destructor 0x142b7c090.
SettingT<GameSettingCollection> fCombatAdjustRangeShuffleChance("fCombatAdjustRangeShuffleChance", 1.0f);
}   // namespace f4m_142b7c090

// @f4 0x142b7c0d0
namespace f4m_142b7c0d0 {
// src: PC_PDB_2019 0x1429edf80: fCombatAdjustRangeShuffleDistanceMult. One definition, two functions: its dynamic initializer 0x1429edf80 and its atexit
// destructor 0x142b7c0d0.
SettingT<GameSettingCollection> fCombatAdjustRangeShuffleDistanceMult("fCombatAdjustRangeShuffleDistanceMult", 0.67f);
}   // namespace f4m_142b7c0d0

// @f4 0x142b7c110
namespace f4m_142b7c110 {
// src: PC_PDB_2019 0x1429edff0: fCombatAdjustRangeShuffleDistanceOffset. One definition, two functions: its dynamic initializer 0x1429edff0 and its atexit
// destructor 0x142b7c110.
SettingT<GameSettingCollection> fCombatAdjustRangeShuffleDistanceOffset("fCombatAdjustRangeShuffleDistanceOffset", 192.0f);
}   // namespace f4m_142b7c110

// @f4 0x142b7c150
namespace f4m_142b7c150 {
// src: PC_PDB_2019 0x1429ee060: fCombatAdvanceInnerRadiusMax. One definition, two functions: its dynamic initializer 0x1429ee060 and its atexit
// destructor 0x142b7c150.
SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMax("fCombatAdvanceInnerRadiusMax", 512.0f);
}   // namespace f4m_142b7c150

// @f4 0x142b7c190
namespace f4m_142b7c190 {
// src: PC_PDB_2019 0x1429ee0d0: fCombatAdvanceInnerRadiusMid. One definition, two functions: its dynamic initializer 0x1429ee0d0 and its atexit
// destructor 0x142b7c190.
SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMid("fCombatAdvanceInnerRadiusMid", 0.0f);
}   // namespace f4m_142b7c190

// @f4 0x142b7c1d0
namespace f4m_142b7c1d0 {
// src: PC_PDB_2019 0x1429ee140: fCombatAdvanceInnerRadiusMin. One definition, two functions: its dynamic initializer 0x1429ee140 and its atexit
// destructor 0x142b7c1d0.
SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMin("fCombatAdvanceInnerRadiusMin", 0.0f);
}   // namespace f4m_142b7c1d0

// @f4 0x142b7c210
namespace f4m_142b7c210 {
// src: PC_PDB_2019 0x1429ee1b0: fCombatAdvanceLastAttackedThreshold. One definition, two functions: its dynamic initializer 0x1429ee1b0 and its atexit
// destructor 0x142b7c210.
SettingT<GameSettingCollection> fCombatAdvanceLastAttackedThreshold("fCombatAdvanceLastAttackedThreshold", 10.0f);
}   // namespace f4m_142b7c210

// @f4 0x142b7c250
namespace f4m_142b7c250 {
// src: PC_PDB_2019 0x1429ee220: fCombatAdvanceOuterRadiusMax. One definition, two functions: its dynamic initializer 0x1429ee220 and its atexit
// destructor 0x142b7c250.
SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMax("fCombatAdvanceOuterRadiusMax", 1024.0f);
}   // namespace f4m_142b7c250

// @f4 0x142b7c290
namespace f4m_142b7c290 {
// src: PC_PDB_2019 0x1429ee290: fCombatAdvanceOuterRadiusMid. One definition, two functions: its dynamic initializer 0x1429ee290 and its atexit
// destructor 0x142b7c290.
SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMid("fCombatAdvanceOuterRadiusMid", 512.0f);
}   // namespace f4m_142b7c290

// @f4 0x142b7c2d0
namespace f4m_142b7c2d0 {
// src: PC_PDB_2019 0x1429ee300: fCombatAdvanceOuterRadiusMin. One definition, two functions: its dynamic initializer 0x1429ee300 and its atexit
// destructor 0x142b7c2d0.
SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMin("fCombatAdvanceOuterRadiusMin", 256.0f);
}   // namespace f4m_142b7c2d0

// @f4 0x142b7c310
namespace f4m_142b7c310 {
// src: PC_PDB_2019 0x1429ee370: fCombatAdvancePathRetryTime. One definition, two functions: its dynamic initializer 0x1429ee370 and its atexit
// destructor 0x142b7c310.
SettingT<GameSettingCollection> fCombatAdvancePathRetryTime("fCombatAdvancePathRetryTime", 1.0f);
}   // namespace f4m_142b7c310

// @f4 0x142b7c350
namespace f4m_142b7c350 {
// src: PC_PDB_2019 0x1429ee3e0: fCombatAdvanceRadiusStaggerMult. One definition, two functions: its dynamic initializer 0x1429ee3e0 and its atexit
// destructor 0x142b7c350.
SettingT<GameSettingCollection> fCombatAdvanceRadiusStaggerMult("fCombatAdvanceRadiusStaggerMult", 0.0f);
}   // namespace f4m_142b7c350

// @f4 0x142b7c390
namespace f4m_142b7c390 {
// src: PC_PDB_2019 0x1429ee450: fCombatAimDeltaThreshold. One definition, two functions: its dynamic initializer 0x1429ee450 and its atexit
// destructor 0x142b7c390.
SettingT<GameSettingCollection> fCombatAimDeltaThreshold("fCombatAimDeltaThreshold", 0.033f);
}   // namespace f4m_142b7c390

// @f4 0x142b7c3d0
namespace f4m_142b7c3d0 {
// src: PC_PDB_2019 0x1429ee4c0: fCombatAimLastAttackLocationTimeLimit. One definition, two functions: its dynamic initializer 0x1429ee4c0 and its atexit
// destructor 0x142b7c3d0.
SettingT<GameSettingCollection> fCombatAimLastAttackLocationTimeLimit("fCombatAimLastAttackLocationTimeLimit", 10.0f);
}   // namespace f4m_142b7c3d0

// @f4 0x142b7c410
namespace f4m_142b7c410 {
// src: PC_PDB_2019 0x1429ee530: fCombatAimLastKnownLocationTimeLimit. One definition, two functions: its dynamic initializer 0x1429ee530 and its atexit
// destructor 0x142b7c410.
SettingT<GameSettingCollection> fCombatAimLastKnownLocationTimeLimit("fCombatAimLastKnownLocationTimeLimit", 10.0f);
}   // namespace f4m_142b7c410

// @f4 0x142b7c450
namespace f4m_142b7c450 {
// src: PC_PDB_2019 0x1429ee5a0: fCombatAimLastSeenLocationTimeLimit. One definition, two functions: its dynamic initializer 0x1429ee5a0 and its atexit
// destructor 0x142b7c450.
SettingT<GameSettingCollection> fCombatAimLastSeenLocationTimeLimit("fCombatAimLastSeenLocationTimeLimit", 10.0f);
}   // namespace f4m_142b7c450

// @f4 0x142b7c490
namespace f4m_142b7c490 {
// src: PC_PDB_2019 0x1429ee610: fCombatAimMatchTargetAimDistance. One definition, two functions: its dynamic initializer 0x1429ee610 and its atexit
// destructor 0x142b7c490.
SettingT<GameSettingCollection> fCombatAimMatchTargetAimDistance("fCombatAimMatchTargetAimDistance", 2048.0f);
}   // namespace f4m_142b7c490

// @f4 0x142b7c4d0
namespace f4m_142b7c4d0 {
// src: PC_PDB_2019 0x1429ee680: fCombatAimMatchTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee680 and its atexit
// destructor 0x142b7c4d0.
SettingT<GameSettingCollection> fCombatAimMatchTargetUpdateTime("fCombatAimMatchTargetUpdateTime", 0.25f);
}   // namespace f4m_142b7c4d0

// @f4 0x142b7c510
namespace f4m_142b7c510 {
// src: PC_PDB_2019 0x1429ee6f0: fCombatAimMeleeHighPriorityPlayerUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee6f0 and its atexit
// destructor 0x142b7c510.
SettingT<GameSettingCollection> fCombatAimMeleeHighPriorityPlayerUpdateTime("fCombatAimMeleeHighPriorityPlayerUpdateTime", 0.0f);
}   // namespace f4m_142b7c510

// @f4 0x142b7c550
namespace f4m_142b7c550 {
// src: PC_PDB_2019 0x1429ee760: fCombatAimMeleeHighPriorityUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee760 and its atexit
// destructor 0x142b7c550.
SettingT<GameSettingCollection> fCombatAimMeleeHighPriorityUpdateTime("fCombatAimMeleeHighPriorityUpdateTime", 0.1f);
}   // namespace f4m_142b7c550

// @f4 0x142b7c590
namespace f4m_142b7c590 {
// src: PC_PDB_2019 0x1429ee7d0: fCombatAimMeleeUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee7d0 and its atexit
// destructor 0x142b7c590.
SettingT<GameSettingCollection> fCombatAimMeleeUpdateTime("fCombatAimMeleeUpdateTime", 0.25f);
}   // namespace f4m_142b7c590

// @f4 0x142b7c5d0
namespace f4m_142b7c5d0 {
// src: PC_PDB_2019 0x1429ee840: fCombatAimProjectileAdjacentLocationDistance. One definition, two functions: its dynamic initializer 0x1429ee840 and its atexit
// destructor 0x142b7c5d0.
SettingT<GameSettingCollection> fCombatAimProjectileAdjacentLocationDistance("fCombatAimProjectileAdjacentLocationDistance", 384.0f);
}   // namespace f4m_142b7c5d0

// @f4 0x142b7c610
namespace f4m_142b7c610 {
// src: PC_PDB_2019 0x1429ee8b0: fCombatAimProjectileBlockedPartialTime. One definition, two functions: its dynamic initializer 0x1429ee8b0 and its atexit
// destructor 0x142b7c610.
SettingT<GameSettingCollection> fCombatAimProjectileBlockedPartialTime("fCombatAimProjectileBlockedPartialTime", 0.75f);
}   // namespace f4m_142b7c610

// @f4 0x142b7c650
namespace f4m_142b7c650 {
// src: PC_PDB_2019 0x1429ee920: fCombatAimProjectileBlockedTime. One definition, two functions: its dynamic initializer 0x1429ee920 and its atexit
// destructor 0x142b7c650.
SettingT<GameSettingCollection> fCombatAimProjectileBlockedTime("fCombatAimProjectileBlockedTime", 1.5f);
}   // namespace f4m_142b7c650

// @f4 0x142b7c690
namespace f4m_142b7c690 {
// src: PC_PDB_2019 0x1429ee990: fCombatAimProjectileDestructibleExplosionMinDamage. One definition, two functions: its dynamic initializer 0x1429ee990 and its atexit
// destructor 0x142b7c690.
SettingT<GameSettingCollection> fCombatAimProjectileDestructibleExplosionMinDamage("fCombatAimProjectileDestructibleExplosionMinDamage", 30.0f);
}   // namespace f4m_142b7c690

// @f4 0x142b7c6d0
namespace f4m_142b7c6d0 {
// src: PC_PDB_2019 0x1429eea00: fCombatAimProjectileDestructibleMaxDamage. One definition, two functions: its dynamic initializer 0x1429eea00 and its atexit
// destructor 0x142b7c6d0.
SettingT<GameSettingCollection> fCombatAimProjectileDestructibleMaxDamage("fCombatAimProjectileDestructibleMaxDamage", 500.0f);
}   // namespace f4m_142b7c6d0

// @f4 0x142b7c710
namespace f4m_142b7c710 {
// src: PC_PDB_2019 0x1429eea70: fCombatAimProjectileDestructibleMinDistance. One definition, two functions: its dynamic initializer 0x1429eea70 and its atexit
// destructor 0x142b7c710.
SettingT<GameSettingCollection> fCombatAimProjectileDestructibleMinDistance("fCombatAimProjectileDestructibleMinDistance", 512.0f);
}   // namespace f4m_142b7c710

// @f4 0x142b7c750
namespace f4m_142b7c750 {
// src: PC_PDB_2019 0x1429eeae0: fCombatAimProjectileGroundMinRadius. One definition, two functions: its dynamic initializer 0x1429eeae0 and its atexit
// destructor 0x142b7c750.
SettingT<GameSettingCollection> fCombatAimProjectileGroundMinRadius("fCombatAimProjectileGroundMinRadius", 128.0f);
}   // namespace f4m_142b7c750

// @f4 0x142b7c790
namespace f4m_142b7c790 {
// src: PC_PDB_2019 0x1429eeb50: fCombatAimProjectileLOSCheckTime. One definition, two functions: its dynamic initializer 0x1429eeb50 and its atexit
// destructor 0x142b7c790.
SettingT<GameSettingCollection> fCombatAimProjectileLOSCheckTime("fCombatAimProjectileLOSCheckTime", 0.5f);
}   // namespace f4m_142b7c790

// @f4 0x142b7c7d0
namespace f4m_142b7c7d0 {
// src: PC_PDB_2019 0x1429eebc0: fCombatAimProjectileSuppressiveFireHitFraction. One definition, two functions: its dynamic initializer 0x1429eebc0 and its atexit
// destructor 0x142b7c7d0.
SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFireHitFraction("fCombatAimProjectileSuppressiveFireHitFraction", 0.5f);
}   // namespace f4m_142b7c7d0

// @f4 0x142b7c810
namespace f4m_142b7c810 {
// src: PC_PDB_2019 0x1429eec30: fCombatAimProjectileSuppressiveFireLastVisibleHeightMult. One definition, two functions: its dynamic initializer 0x1429eec30 and its atexit
// destructor 0x142b7c810.
SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFireLastVisibleHeightMult("fCombatAimProjectileSuppressiveFireLastVisibleHeightMult", 0.5f);
}   // namespace f4m_142b7c810

// @f4 0x142b7c850
namespace f4m_142b7c850 {
// src: PC_PDB_2019 0x1429eeca0: fCombatAimProjectileSuppressiveFirePullbackDistance. One definition, two functions: its dynamic initializer 0x1429eeca0 and its atexit
// destructor 0x142b7c850.
SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFirePullbackDistance("fCombatAimProjectileSuppressiveFirePullbackDistance", 16.0f);
}   // namespace f4m_142b7c850

// @f4 0x142b7c890
namespace f4m_142b7c890 {
// src: PC_PDB_2019 0x1429eed10: fCombatAimProjectileUpdateDistanceMax. One definition, two functions: its dynamic initializer 0x1429eed10 and its atexit
// destructor 0x142b7c890.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateDistanceMax("fCombatAimProjectileUpdateDistanceMax", 512.0f);
}   // namespace f4m_142b7c890

// @f4 0x142b7c8d0
namespace f4m_142b7c8d0 {
// src: PC_PDB_2019 0x1429eed80: fCombatAimProjectileUpdateDistanceMin. One definition, two functions: its dynamic initializer 0x1429eed80 and its atexit
// destructor 0x142b7c8d0.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateDistanceMin("fCombatAimProjectileUpdateDistanceMin", 256.0f);
}   // namespace f4m_142b7c8d0

// @f4 0x142b7c910
namespace f4m_142b7c910 {
// src: PC_PDB_2019 0x1429eedf0: fCombatAimProjectileUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429eedf0 and its atexit
// destructor 0x142b7c910.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateTimeMax("fCombatAimProjectileUpdateTimeMax", 0.25f);
}   // namespace f4m_142b7c910

// @f4 0x142b7c950
namespace f4m_142b7c950 {
// src: PC_PDB_2019 0x1429eee60: fCombatAimProjectileUpdateTimeMin. One definition, two functions: its dynamic initializer 0x1429eee60 and its atexit
// destructor 0x142b7c950.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateTimeMin("fCombatAimProjectileUpdateTimeMin", 0.0f);
}   // namespace f4m_142b7c950

// @f4 0x142b7c990
namespace f4m_142b7c990 {
// src: PC_PDB_2019 0x1429eeed0: fCombatAimProjectileVarianceFeetMult. One definition, two functions: its dynamic initializer 0x1429eeed0 and its atexit
// destructor 0x142b7c990.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceFeetMult("fCombatAimProjectileVarianceFeetMult", 0.5f);
}   // namespace f4m_142b7c990

// @f4 0x142b7c9d0
namespace f4m_142b7c9d0 {
// src: PC_PDB_2019 0x1429eef40: fCombatAimProjectileVarianceHeadMult. One definition, two functions: its dynamic initializer 0x1429eef40 and its atexit
// destructor 0x142b7c9d0.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceHeadMult("fCombatAimProjectileVarianceHeadMult", 0.33f);
}   // namespace f4m_142b7c9d0

// @f4 0x142b7ca10
namespace f4m_142b7ca10 {
// src: PC_PDB_2019 0x1429eefb0: fCombatAimProjectileVarianceLocationMult. One definition, two functions: its dynamic initializer 0x1429eefb0 and its atexit
// destructor 0x142b7ca10.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceLocationMult("fCombatAimProjectileVarianceLocationMult", 1.0f);
}   // namespace f4m_142b7ca10

// @f4 0x142b7ca50
namespace f4m_142b7ca50 {
// src: PC_PDB_2019 0x1429ef020: fCombatAimProjectileVarianceTorsoMult. One definition, two functions: its dynamic initializer 0x1429ef020 and its atexit
// destructor 0x142b7ca50.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceTorsoMult("fCombatAimProjectileVarianceTorsoMult", 0.75f);
}   // namespace f4m_142b7ca50

// @f4 0x142b7ca90
namespace f4m_142b7ca90 {
// src: PC_PDB_2019 0x1429ef090: fCombatAimTrackTargetLastKnownThreshold. One definition, two functions: its dynamic initializer 0x1429ef090 and its atexit
// destructor 0x142b7ca90.
SettingT<GameSettingCollection> fCombatAimTrackTargetLastKnownThreshold("fCombatAimTrackTargetLastKnownThreshold", 1.0f);
}   // namespace f4m_142b7ca90

// @f4 0x142b7cad0
namespace f4m_142b7cad0 {
// src: PC_PDB_2019 0x1429ef100: fCombatAimTrackTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429ef100 and its atexit
// destructor 0x142b7cad0.
SettingT<GameSettingCollection> fCombatAimTrackTargetUpdateTime("fCombatAimTrackTargetUpdateTime", 0.33f);
}   // namespace f4m_142b7cad0

// @f4 0x142b7cb10
namespace f4m_142b7cb10 {
// src: PC_PDB_2019 0x1429ef170: fCombatAlternateTargetAttackTime. One definition, two functions: its dynamic initializer 0x1429ef170 and its atexit
// destructor 0x142b7cb10.
SettingT<GameSettingCollection> fCombatAlternateTargetAttackTime("fCombatAlternateTargetAttackTime", 3.0f);
}   // namespace f4m_142b7cb10

// @f4 0x142b7cb50
namespace f4m_142b7cb50 {
// src: PC_PDB_2019 0x1429ef1e0: fCombatAlternateTargetAttractionMaximumRange. One definition, two functions: its dynamic initializer 0x1429ef1e0 and its atexit
// destructor 0x142b7cb50.
SettingT<GameSettingCollection> fCombatAlternateTargetAttractionMaximumRange("fCombatAlternateTargetAttractionMaximumRange", 2048.0f);
}   // namespace f4m_142b7cb50

// @f4 0x142b7cb90
namespace f4m_142b7cb90 {
// src: PC_PDB_2019 0x1429ef250: fCombatAlternateTargetCheckBlockedTime. One definition, two functions: its dynamic initializer 0x1429ef250 and its atexit
// destructor 0x142b7cb90.
SettingT<GameSettingCollection> fCombatAlternateTargetCheckBlockedTime("fCombatAlternateTargetCheckBlockedTime", 0.5f);
}   // namespace f4m_142b7cb90

// @f4 0x142b7cbd0
namespace f4m_142b7cbd0 {
// src: PC_PDB_2019 0x1429ef2c0: fCombatAlternateTargetDPSMult. One definition, two functions: its dynamic initializer 0x1429ef2c0 and its atexit
// destructor 0x142b7cbd0.
SettingT<GameSettingCollection> fCombatAlternateTargetDPSMult("fCombatAlternateTargetDPSMult", 1.0f);
}   // namespace f4m_142b7cbd0

// @f4 0x142b7cc10
namespace f4m_142b7cc10 {
// src: PC_PDB_2019 0x1429ef330: fCombatAlternateTargetMinimumRange. One definition, two functions: its dynamic initializer 0x1429ef330 and its atexit
// destructor 0x142b7cc10.
SettingT<GameSettingCollection> fCombatAlternateTargetMinimumRange("fCombatAlternateTargetMinimumRange", 512.0f);
}   // namespace f4m_142b7cc10

// @f4 0x142b7cc50
namespace f4m_142b7cc50 {
// src: PC_PDB_2019 0x1429ef3a0: fCombatAlternateTargetSearchBoundDistance. One definition, two functions: its dynamic initializer 0x1429ef3a0 and its atexit
// destructor 0x142b7cc50.
SettingT<GameSettingCollection> fCombatAlternateTargetSearchBoundDistance("fCombatAlternateTargetSearchBoundDistance", 256.0f);
}   // namespace f4m_142b7cc50

// @f4 0x142b7cc90
namespace f4m_142b7cc90 {
// src: PC_PDB_2019 0x1429ef410: fCombatAlternateTargetSearchDistance. One definition, two functions: its dynamic initializer 0x1429ef410 and its atexit
// destructor 0x142b7cc90.
SettingT<GameSettingCollection> fCombatAlternateTargetSearchDistance("fCombatAlternateTargetSearchDistance", 512.0f);
}   // namespace f4m_142b7cc90

// @f4 0x142b7ccd0
namespace f4m_142b7ccd0 {
// src: PC_PDB_2019 0x1429ef480: fCombatAlternateTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429ef480 and its atexit
// destructor 0x142b7ccd0.
SettingT<GameSettingCollection> fCombatAlternateTargetUpdateTime("fCombatAlternateTargetUpdateTime", 1.0f);
}   // namespace f4m_142b7ccd0

// @f4 0x142b7cd10
namespace f4m_142b7cd10 {
// src: PC_PDB_2019 0x1429ef4f0: fCombatAnimationDirectionTweenSpeed. One definition, two functions: its dynamic initializer 0x1429ef4f0 and its atexit
// destructor 0x142b7cd10.
SettingT<GameSettingCollection> fCombatAnimationDirectionTweenSpeed("fCombatAnimationDirectionTweenSpeed", 180.0f);
}   // namespace f4m_142b7cd10

// @f4 0x142b7cd50
namespace f4m_142b7cd50 {
// src: PC_PDB_2019 0x1429ef560: fCombatAnticipateAttackReachMult. One definition, two functions: its dynamic initializer 0x1429ef560 and its atexit
// destructor 0x142b7cd50.
SettingT<GameSettingCollection> fCombatAnticipateAttackReachMult("fCombatAnticipateAttackReachMult", 1.5f);
}   // namespace f4m_142b7cd50

// @f4 0x142b7cd90
namespace f4m_142b7cd90 {
// src: PC_PDB_2019 0x1429ef5d0: fCombatAnticipateAttackStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429ef5d0 and its atexit
// destructor 0x142b7cd90.
SettingT<GameSettingCollection> fCombatAnticipateAttackStrikeAngleMult("fCombatAnticipateAttackStrikeAngleMult", 1.25f);
}   // namespace f4m_142b7cd90

// @f4 0x142b7cdd0
namespace f4m_142b7cdd0 {
// src: PC_PDB_2019 0x1429ef640: fCombatAnticipateTime. One definition, two functions: its dynamic initializer 0x1429ef640 and its atexit
// destructor 0x142b7cdd0.
SettingT<GameSettingCollection> fCombatAnticipateTime("fCombatAnticipateTime", 0.5f);
}   // namespace f4m_142b7cdd0

// @f4 0x142b7ce10
namespace f4m_142b7ce10 {
// src: PC_PDB_2019 0x1429ef6b0: fCombatAnticipatedLocationCheckDistance. One definition, two functions: its dynamic initializer 0x1429ef6b0 and its atexit
// destructor 0x142b7ce10.
SettingT<GameSettingCollection> fCombatAnticipatedLocationCheckDistance("fCombatAnticipatedLocationCheckDistance", 32.0f);
}   // namespace f4m_142b7ce10

// @f4 0x142b7ce50
namespace f4m_142b7ce50 {
// src: PC_PDB_2019 0x1429ef720: fCombatAnticipatedLocationMinTime. One definition, two functions: its dynamic initializer 0x1429ef720 and its atexit
// destructor 0x142b7ce50.
SettingT<GameSettingCollection> fCombatAnticipatedLocationMinTime("fCombatAnticipatedLocationMinTime", 0.0167f);
}   // namespace f4m_142b7ce50

// @f4 0x142b7ce90
namespace f4m_142b7ce90 {
// src: PC_PDB_2019 0x1429ef790: fCombatApproachTargetSlowdownDecelerationMult. One definition, two functions: its dynamic initializer 0x1429ef790 and its atexit
// destructor 0x142b7ce90.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownDecelerationMult("fCombatApproachTargetSlowdownDecelerationMult", 10.0f);
}   // namespace f4m_142b7ce90

// @f4 0x142b7ced0
namespace f4m_142b7ced0 {
// src: PC_PDB_2019 0x1429ef800: fCombatApproachTargetSlowdownDistance. One definition, two functions: its dynamic initializer 0x1429ef800 and its atexit
// destructor 0x142b7ced0.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownDistance("fCombatApproachTargetSlowdownDistance", 96.0f);
}   // namespace f4m_142b7ced0

// @f4 0x142b7cf10
namespace f4m_142b7cf10 {
// src: PC_PDB_2019 0x1429ef870: fCombatApproachTargetSlowdownUpdateTime. One definition, two functions: its dynamic initializer 0x1429ef870 and its atexit
// destructor 0x142b7cf10.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownUpdateTime("fCombatApproachTargetSlowdownUpdateTime", 0.05f);
}   // namespace f4m_142b7cf10

// @f4 0x142b7cf50
namespace f4m_142b7cf50 {
// src: PC_PDB_2019 0x1429ef8e0: fCombatApproachTargetSlowdownVelocityAngle. One definition, two functions: its dynamic initializer 0x1429ef8e0 and its atexit
// destructor 0x142b7cf50.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownVelocityAngle("fCombatApproachTargetSlowdownVelocityAngle", 45.0f);
}   // namespace f4m_142b7cf50

// @f4 0x142b7cf90
namespace f4m_142b7cf90 {
// src: PC_PDB_2019 0x1429ef950: fCombatApproachTargetSprintBufferDistance. One definition, two functions: its dynamic initializer 0x1429ef950 and its atexit
// destructor 0x142b7cf90.
SettingT<GameSettingCollection> fCombatApproachTargetSprintBufferDistance("fCombatApproachTargetSprintBufferDistance", 128.0f);
}   // namespace f4m_142b7cf90

// @f4 0x142b7cfd0
namespace f4m_142b7cfd0 {
// src: PC_PDB_2019 0x1429ef9c0: fCombatApproachTargetSprintStopMovingRange. One definition, two functions: its dynamic initializer 0x1429ef9c0 and its atexit
// destructor 0x142b7cfd0.
SettingT<GameSettingCollection> fCombatApproachTargetSprintStopMovingRange("fCombatApproachTargetSprintStopMovingRange", 0.0f);
}   // namespace f4m_142b7cfd0
