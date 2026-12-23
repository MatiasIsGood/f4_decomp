// src/f4staging/f4blk_1429e0000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ee060
namespace f4m_1429ee060 {
// src: PC_PDB_2019 0x1429ee060: fCombatAdvanceInnerRadiusMax. One definition, two functions: its dynamic initializer 0x1429ee060 and its atexit
// destructor 0x142b7c150.
SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMax("fCombatAdvanceInnerRadiusMax", 512.0f);
}   // namespace f4m_1429ee060

// @f4 0x1429ee0d0
namespace f4m_1429ee0d0 {
// src: PC_PDB_2019 0x1429ee0d0: fCombatAdvanceInnerRadiusMid. One definition, two functions: its dynamic initializer 0x1429ee0d0 and its atexit
// destructor 0x142b7c190.
SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMid("fCombatAdvanceInnerRadiusMid", 0.0f);
}   // namespace f4m_1429ee0d0

// @f4 0x1429ee140
namespace f4m_1429ee140 {
// src: PC_PDB_2019 0x1429ee140: fCombatAdvanceInnerRadiusMin. One definition, two functions: its dynamic initializer 0x1429ee140 and its atexit
// destructor 0x142b7c1d0.
SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMin("fCombatAdvanceInnerRadiusMin", 0.0f);
}   // namespace f4m_1429ee140

// @f4 0x1429ee1b0
namespace f4m_1429ee1b0 {
// src: PC_PDB_2019 0x1429ee1b0: fCombatAdvanceLastAttackedThreshold. One definition, two functions: its dynamic initializer 0x1429ee1b0 and its atexit
// destructor 0x142b7c210.
SettingT<GameSettingCollection> fCombatAdvanceLastAttackedThreshold("fCombatAdvanceLastAttackedThreshold", 10.0f);
}   // namespace f4m_1429ee1b0

// @f4 0x1429ee220
namespace f4m_1429ee220 {
// src: PC_PDB_2019 0x1429ee220: fCombatAdvanceOuterRadiusMax. One definition, two functions: its dynamic initializer 0x1429ee220 and its atexit
// destructor 0x142b7c250.
SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMax("fCombatAdvanceOuterRadiusMax", 1024.0f);
}   // namespace f4m_1429ee220

// @f4 0x1429ee290
namespace f4m_1429ee290 {
// src: PC_PDB_2019 0x1429ee290: fCombatAdvanceOuterRadiusMid. One definition, two functions: its dynamic initializer 0x1429ee290 and its atexit
// destructor 0x142b7c290.
SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMid("fCombatAdvanceOuterRadiusMid", 512.0f);
}   // namespace f4m_1429ee290

// @f4 0x1429ee300
namespace f4m_1429ee300 {
// src: PC_PDB_2019 0x1429ee300: fCombatAdvanceOuterRadiusMin. One definition, two functions: its dynamic initializer 0x1429ee300 and its atexit
// destructor 0x142b7c2d0.
SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMin("fCombatAdvanceOuterRadiusMin", 256.0f);
}   // namespace f4m_1429ee300

// @f4 0x1429ee370
namespace f4m_1429ee370 {
// src: PC_PDB_2019 0x1429ee370: fCombatAdvancePathRetryTime. One definition, two functions: its dynamic initializer 0x1429ee370 and its atexit
// destructor 0x142b7c310.
SettingT<GameSettingCollection> fCombatAdvancePathRetryTime("fCombatAdvancePathRetryTime", 1.0f);
}   // namespace f4m_1429ee370

// @f4 0x1429ee3e0
namespace f4m_1429ee3e0 {
// src: PC_PDB_2019 0x1429ee3e0: fCombatAdvanceRadiusStaggerMult. One definition, two functions: its dynamic initializer 0x1429ee3e0 and its atexit
// destructor 0x142b7c350.
SettingT<GameSettingCollection> fCombatAdvanceRadiusStaggerMult("fCombatAdvanceRadiusStaggerMult", 0.0f);
}   // namespace f4m_1429ee3e0

// @f4 0x1429ee450
namespace f4m_1429ee450 {
// src: PC_PDB_2019 0x1429ee450: fCombatAimDeltaThreshold. One definition, two functions: its dynamic initializer 0x1429ee450 and its atexit
// destructor 0x142b7c390.
SettingT<GameSettingCollection> fCombatAimDeltaThreshold("fCombatAimDeltaThreshold", 0.033f);
}   // namespace f4m_1429ee450

// @f4 0x1429ee4c0
namespace f4m_1429ee4c0 {
// src: PC_PDB_2019 0x1429ee4c0: fCombatAimLastAttackLocationTimeLimit. One definition, two functions: its dynamic initializer 0x1429ee4c0 and its atexit
// destructor 0x142b7c3d0.
SettingT<GameSettingCollection> fCombatAimLastAttackLocationTimeLimit("fCombatAimLastAttackLocationTimeLimit", 10.0f);
}   // namespace f4m_1429ee4c0

// @f4 0x1429ee530
namespace f4m_1429ee530 {
// src: PC_PDB_2019 0x1429ee530: fCombatAimLastKnownLocationTimeLimit. One definition, two functions: its dynamic initializer 0x1429ee530 and its atexit
// destructor 0x142b7c410.
SettingT<GameSettingCollection> fCombatAimLastKnownLocationTimeLimit("fCombatAimLastKnownLocationTimeLimit", 10.0f);
}   // namespace f4m_1429ee530

// @f4 0x1429ee5a0
namespace f4m_1429ee5a0 {
// src: PC_PDB_2019 0x1429ee5a0: fCombatAimLastSeenLocationTimeLimit. One definition, two functions: its dynamic initializer 0x1429ee5a0 and its atexit
// destructor 0x142b7c450.
SettingT<GameSettingCollection> fCombatAimLastSeenLocationTimeLimit("fCombatAimLastSeenLocationTimeLimit", 10.0f);
}   // namespace f4m_1429ee5a0

// @f4 0x1429ee610
namespace f4m_1429ee610 {
// src: PC_PDB_2019 0x1429ee610: fCombatAimMatchTargetAimDistance. One definition, two functions: its dynamic initializer 0x1429ee610 and its atexit
// destructor 0x142b7c490.
SettingT<GameSettingCollection> fCombatAimMatchTargetAimDistance("fCombatAimMatchTargetAimDistance", 2048.0f);
}   // namespace f4m_1429ee610

// @f4 0x1429ee680
namespace f4m_1429ee680 {
// src: PC_PDB_2019 0x1429ee680: fCombatAimMatchTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee680 and its atexit
// destructor 0x142b7c4d0.
SettingT<GameSettingCollection> fCombatAimMatchTargetUpdateTime("fCombatAimMatchTargetUpdateTime", 0.25f);
}   // namespace f4m_1429ee680

// @f4 0x1429ee6f0
namespace f4m_1429ee6f0 {
// src: PC_PDB_2019 0x1429ee6f0: fCombatAimMeleeHighPriorityPlayerUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee6f0 and its atexit
// destructor 0x142b7c510.
SettingT<GameSettingCollection> fCombatAimMeleeHighPriorityPlayerUpdateTime("fCombatAimMeleeHighPriorityPlayerUpdateTime", 0.0f);
}   // namespace f4m_1429ee6f0

// @f4 0x1429ee760
namespace f4m_1429ee760 {
// src: PC_PDB_2019 0x1429ee760: fCombatAimMeleeHighPriorityUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee760 and its atexit
// destructor 0x142b7c550.
SettingT<GameSettingCollection> fCombatAimMeleeHighPriorityUpdateTime("fCombatAimMeleeHighPriorityUpdateTime", 0.1f);
}   // namespace f4m_1429ee760

// @f4 0x1429ee7d0
namespace f4m_1429ee7d0 {
// src: PC_PDB_2019 0x1429ee7d0: fCombatAimMeleeUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee7d0 and its atexit
// destructor 0x142b7c590.
SettingT<GameSettingCollection> fCombatAimMeleeUpdateTime("fCombatAimMeleeUpdateTime", 0.25f);
}   // namespace f4m_1429ee7d0

// @f4 0x1429ee840
namespace f4m_1429ee840 {
// src: PC_PDB_2019 0x1429ee840: fCombatAimProjectileAdjacentLocationDistance. One definition, two functions: its dynamic initializer 0x1429ee840 and its atexit
// destructor 0x142b7c5d0.
SettingT<GameSettingCollection> fCombatAimProjectileAdjacentLocationDistance("fCombatAimProjectileAdjacentLocationDistance", 384.0f);
}   // namespace f4m_1429ee840

// @f4 0x1429ee8b0
namespace f4m_1429ee8b0 {
// src: PC_PDB_2019 0x1429ee8b0: fCombatAimProjectileBlockedPartialTime. One definition, two functions: its dynamic initializer 0x1429ee8b0 and its atexit
// destructor 0x142b7c610.
SettingT<GameSettingCollection> fCombatAimProjectileBlockedPartialTime("fCombatAimProjectileBlockedPartialTime", 0.75f);
}   // namespace f4m_1429ee8b0

// @f4 0x1429ee920
namespace f4m_1429ee920 {
// src: PC_PDB_2019 0x1429ee920: fCombatAimProjectileBlockedTime. One definition, two functions: its dynamic initializer 0x1429ee920 and its atexit
// destructor 0x142b7c650.
SettingT<GameSettingCollection> fCombatAimProjectileBlockedTime("fCombatAimProjectileBlockedTime", 1.5f);
}   // namespace f4m_1429ee920

// @f4 0x1429ee990
namespace f4m_1429ee990 {
// src: PC_PDB_2019 0x1429ee990: fCombatAimProjectileDestructibleExplosionMinDamage. One definition, two functions: its dynamic initializer 0x1429ee990 and its atexit
// destructor 0x142b7c690.
SettingT<GameSettingCollection> fCombatAimProjectileDestructibleExplosionMinDamage("fCombatAimProjectileDestructibleExplosionMinDamage", 30.0f);
}   // namespace f4m_1429ee990

// @f4 0x1429eea00
namespace f4m_1429eea00 {
// src: PC_PDB_2019 0x1429eea00: fCombatAimProjectileDestructibleMaxDamage. One definition, two functions: its dynamic initializer 0x1429eea00 and its atexit
// destructor 0x142b7c6d0.
SettingT<GameSettingCollection> fCombatAimProjectileDestructibleMaxDamage("fCombatAimProjectileDestructibleMaxDamage", 500.0f);
}   // namespace f4m_1429eea00

// @f4 0x1429eea70
namespace f4m_1429eea70 {
// src: PC_PDB_2019 0x1429eea70: fCombatAimProjectileDestructibleMinDistance. One definition, two functions: its dynamic initializer 0x1429eea70 and its atexit
// destructor 0x142b7c710.
SettingT<GameSettingCollection> fCombatAimProjectileDestructibleMinDistance("fCombatAimProjectileDestructibleMinDistance", 512.0f);
}   // namespace f4m_1429eea70

// @f4 0x1429eeae0
namespace f4m_1429eeae0 {
// src: PC_PDB_2019 0x1429eeae0: fCombatAimProjectileGroundMinRadius. One definition, two functions: its dynamic initializer 0x1429eeae0 and its atexit
// destructor 0x142b7c750.
SettingT<GameSettingCollection> fCombatAimProjectileGroundMinRadius("fCombatAimProjectileGroundMinRadius", 128.0f);
}   // namespace f4m_1429eeae0

// @f4 0x1429eeb50
namespace f4m_1429eeb50 {
// src: PC_PDB_2019 0x1429eeb50: fCombatAimProjectileLOSCheckTime. One definition, two functions: its dynamic initializer 0x1429eeb50 and its atexit
// destructor 0x142b7c790.
SettingT<GameSettingCollection> fCombatAimProjectileLOSCheckTime("fCombatAimProjectileLOSCheckTime", 0.5f);
}   // namespace f4m_1429eeb50

// @f4 0x1429eebc0
namespace f4m_1429eebc0 {
// src: PC_PDB_2019 0x1429eebc0: fCombatAimProjectileSuppressiveFireHitFraction. One definition, two functions: its dynamic initializer 0x1429eebc0 and its atexit
// destructor 0x142b7c7d0.
SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFireHitFraction("fCombatAimProjectileSuppressiveFireHitFraction", 0.5f);
}   // namespace f4m_1429eebc0

// @f4 0x1429eec30
namespace f4m_1429eec30 {
// src: PC_PDB_2019 0x1429eec30: fCombatAimProjectileSuppressiveFireLastVisibleHeightMult. One definition, two functions: its dynamic initializer 0x1429eec30 and its atexit
// destructor 0x142b7c810.
SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFireLastVisibleHeightMult("fCombatAimProjectileSuppressiveFireLastVisibleHeightMult", 0.5f);
}   // namespace f4m_1429eec30

// @f4 0x1429eeca0
namespace f4m_1429eeca0 {
// src: PC_PDB_2019 0x1429eeca0: fCombatAimProjectileSuppressiveFirePullbackDistance. One definition, two functions: its dynamic initializer 0x1429eeca0 and its atexit
// destructor 0x142b7c850.
SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFirePullbackDistance("fCombatAimProjectileSuppressiveFirePullbackDistance", 16.0f);
}   // namespace f4m_1429eeca0

// @f4 0x1429eed10
namespace f4m_1429eed10 {
// src: PC_PDB_2019 0x1429eed10: fCombatAimProjectileUpdateDistanceMax. One definition, two functions: its dynamic initializer 0x1429eed10 and its atexit
// destructor 0x142b7c890.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateDistanceMax("fCombatAimProjectileUpdateDistanceMax", 512.0f);
}   // namespace f4m_1429eed10

// @f4 0x1429eed80
namespace f4m_1429eed80 {
// src: PC_PDB_2019 0x1429eed80: fCombatAimProjectileUpdateDistanceMin. One definition, two functions: its dynamic initializer 0x1429eed80 and its atexit
// destructor 0x142b7c8d0.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateDistanceMin("fCombatAimProjectileUpdateDistanceMin", 256.0f);
}   // namespace f4m_1429eed80

// @f4 0x1429eedf0
namespace f4m_1429eedf0 {
// src: PC_PDB_2019 0x1429eedf0: fCombatAimProjectileUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429eedf0 and its atexit
// destructor 0x142b7c910.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateTimeMax("fCombatAimProjectileUpdateTimeMax", 0.25f);
}   // namespace f4m_1429eedf0

// @f4 0x1429eee60
namespace f4m_1429eee60 {
// src: PC_PDB_2019 0x1429eee60: fCombatAimProjectileUpdateTimeMin. One definition, two functions: its dynamic initializer 0x1429eee60 and its atexit
// destructor 0x142b7c950.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateTimeMin("fCombatAimProjectileUpdateTimeMin", 0.0f);
}   // namespace f4m_1429eee60

// @f4 0x1429eeed0
namespace f4m_1429eeed0 {
// src: PC_PDB_2019 0x1429eeed0: fCombatAimProjectileVarianceFeetMult. One definition, two functions: its dynamic initializer 0x1429eeed0 and its atexit
// destructor 0x142b7c990.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceFeetMult("fCombatAimProjectileVarianceFeetMult", 0.5f);
}   // namespace f4m_1429eeed0

// @f4 0x1429eef40
namespace f4m_1429eef40 {
// src: PC_PDB_2019 0x1429eef40: fCombatAimProjectileVarianceHeadMult. One definition, two functions: its dynamic initializer 0x1429eef40 and its atexit
// destructor 0x142b7c9d0.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceHeadMult("fCombatAimProjectileVarianceHeadMult", 0.33f);
}   // namespace f4m_1429eef40

// @f4 0x1429eefb0
namespace f4m_1429eefb0 {
// src: PC_PDB_2019 0x1429eefb0: fCombatAimProjectileVarianceLocationMult. One definition, two functions: its dynamic initializer 0x1429eefb0 and its atexit
// destructor 0x142b7ca10.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceLocationMult("fCombatAimProjectileVarianceLocationMult", 1.0f);
}   // namespace f4m_1429eefb0
