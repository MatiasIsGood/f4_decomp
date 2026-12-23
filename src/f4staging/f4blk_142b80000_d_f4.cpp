// src/f4staging/f4blk_142b80000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b8d010
namespace f4m_142b8d010 {
// src: PC_PDB_2019 0x142a0ba30: fCombatRangedGunSuppressiveFireBurstTimeVariance. One definition, two functions: its dynamic initializer 0x142a0ba30 and its atexit
// destructor 0x142b8d010.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireBurstTimeVariance("fCombatRangedGunSuppressiveFireBurstTimeVariance", 0.5f);
}   // namespace f4m_142b8d010

// @f4 0x142b8d050
namespace f4m_142b8d050 {
// src: PC_PDB_2019 0x142a0baa0: fCombatRangedGunSuppressiveFireLastAttackedTime. One definition, two functions: its dynamic initializer 0x142a0baa0 and its atexit
// destructor 0x142b8d050.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireLastAttackedTime("fCombatRangedGunSuppressiveFireLastAttackedTime", 5.0f);
}   // namespace f4m_142b8d050

// @f4 0x142b8d090
namespace f4m_142b8d090 {
// src: PC_PDB_2019 0x142a0bb10: fCombatRangedGunSuppressiveFireLastSeenTime. One definition, two functions: its dynamic initializer 0x142a0bb10 and its atexit
// destructor 0x142b8d090.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireLastSeenTime("fCombatRangedGunSuppressiveFireLastSeenTime", 4.0f);
}   // namespace f4m_142b8d090

// @f4 0x142b8d0d0
namespace f4m_142b8d0d0 {
// src: PC_PDB_2019 0x142a0bb80: fCombatRangedGunTargetVisibleAttackThreshold. One definition, two functions: its dynamic initializer 0x142a0bb80 and its atexit
// destructor 0x142b8d0d0.
SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleAttackThreshold("fCombatRangedGunTargetVisibleAttackThreshold", 0.5f);
}   // namespace f4m_142b8d0d0

// @f4 0x142b8d110
namespace f4m_142b8d110 {
// src: PC_PDB_2019 0x142a0bbf0: fCombatRangedGunTargetVisibleReactionTimeMax. One definition, two functions: its dynamic initializer 0x142a0bbf0 and its atexit
// destructor 0x142b8d110.
SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleReactionTimeMax("fCombatRangedGunTargetVisibleReactionTimeMax", 0.67f);
}   // namespace f4m_142b8d110

// @f4 0x142b8d150
namespace f4m_142b8d150 {
// src: PC_PDB_2019 0x142a0bc60: fCombatRangedGunTargetVisibleReactionTimeMin. One definition, two functions: its dynamic initializer 0x142a0bc60 and its atexit
// destructor 0x142b8d150.
SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleReactionTimeMin("fCombatRangedGunTargetVisibleReactionTimeMin", 0.33f);
}   // namespace f4m_142b8d150

// @f4 0x142b8d190
namespace f4m_142b8d190 {
// src: PC_PDB_2019 0x142a0bcd0: fCombatRangedGunUpdateGunStateTime. One definition, two functions: its dynamic initializer 0x142a0bcd0 and its atexit
// destructor 0x142b8d190.
SettingT<GameSettingCollection> fCombatRangedGunUpdateGunStateTime("fCombatRangedGunUpdateGunStateTime", 0.1f);
}   // namespace f4m_142b8d190

// @f4 0x142b8d1d0
namespace f4m_142b8d1d0 {
// src: PC_PDB_2019 0x142a0bd40: fCombatRangedGunUpdateTime. One definition, two functions: its dynamic initializer 0x142a0bd40 and its atexit
// destructor 0x142b8d1d0.
SettingT<GameSettingCollection> fCombatRangedGunUpdateTime("fCombatRangedGunUpdateTime", 0.1f);
}   // namespace f4m_142b8d1d0

// @f4 0x142b8d210
namespace f4m_142b8d210 {
// src: PC_PDB_2019 0x142a0bdb0: fCombatRangedMinimumRange. One definition, two functions: its dynamic initializer 0x142a0bdb0 and its atexit
// destructor 0x142b8d210.
SettingT<GameSettingCollection> fCombatRangedMinimumRange("fCombatRangedMinimumRange", 256.0f);
}   // namespace f4m_142b8d210

// @f4 0x142b8d250
namespace f4m_142b8d250 {
// src: PC_PDB_2019 0x142a0be20: fCombatRangedMovementInitialDelayTime. One definition, two functions: its dynamic initializer 0x142a0be20 and its atexit
// destructor 0x142b8d250.
SettingT<GameSettingCollection> fCombatRangedMovementInitialDelayTime("fCombatRangedMovementInitialDelayTime", 0.01f);
}   // namespace f4m_142b8d250

// @f4 0x142b8d290
namespace f4m_142b8d290 {
// src: PC_PDB_2019 0x142a0be90: fCombatRangedMovementMaxWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0be90 and its atexit
// destructor 0x142b8d290.
SettingT<GameSettingCollection> fCombatRangedMovementMaxWaitTimeMax("fCombatRangedMovementMaxWaitTimeMax", 5.0f);
}   // namespace f4m_142b8d290

// @f4 0x142b8d2d0
namespace f4m_142b8d2d0 {
// src: PC_PDB_2019 0x142a0bf00: fCombatRangedMovementMaxWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0bf00 and its atexit
// destructor 0x142b8d2d0.
SettingT<GameSettingCollection> fCombatRangedMovementMaxWaitTimeMin("fCombatRangedMovementMaxWaitTimeMin", 0.75f);
}   // namespace f4m_142b8d2d0

// @f4 0x142b8d310
namespace f4m_142b8d310 {
// src: PC_PDB_2019 0x142a0bf70: fCombatRangedMovementMinWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0bf70 and its atexit
// destructor 0x142b8d310.
SettingT<GameSettingCollection> fCombatRangedMovementMinWaitTimeMax("fCombatRangedMovementMinWaitTimeMax", 2.5f);
}   // namespace f4m_142b8d310

// @f4 0x142b8d350
namespace f4m_142b8d350 {
// src: PC_PDB_2019 0x142a0bfe0: fCombatRangedMovementMinWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0bfe0 and its atexit
// destructor 0x142b8d350.
SettingT<GameSettingCollection> fCombatRangedMovementMinWaitTimeMin("fCombatRangedMovementMinWaitTimeMin", 0.25f);
}   // namespace f4m_142b8d350

// @f4 0x142b8d390
namespace f4m_142b8d390 {
// src: PC_PDB_2019 0x142a0c050: fCombatRangedTargetCloseDistanceMax. One definition, two functions: its dynamic initializer 0x142a0c050 and its atexit
// destructor 0x142b8d390.
SettingT<GameSettingCollection> fCombatRangedTargetCloseDistanceMax("fCombatRangedTargetCloseDistanceMax", 512.0f);
}   // namespace f4m_142b8d390

// @f4 0x142b8d3d0
namespace f4m_142b8d3d0 {
// src: PC_PDB_2019 0x142a0c0c0: fCombatRangedTargetCloseDistanceMin. One definition, two functions: its dynamic initializer 0x142a0c0c0 and its atexit
// destructor 0x142b8d3d0.
SettingT<GameSettingCollection> fCombatRangedTargetCloseDistanceMin("fCombatRangedTargetCloseDistanceMin", 256.0f);
}   // namespace f4m_142b8d3d0

// @f4 0x142b8d410
namespace f4m_142b8d410 {
// src: PC_PDB_2019 0x142a0c130: fCombatRangedTargetCloseOffsensiveMult. One definition, two functions: its dynamic initializer 0x142a0c130 and its atexit
// destructor 0x142b8d410.
SettingT<GameSettingCollection> fCombatRangedTargetCloseOffsensiveMult("fCombatRangedTargetCloseOffsensiveMult", 1.0f);
}   // namespace f4m_142b8d410

// @f4 0x142b8d450
namespace f4m_142b8d450 {
// src: PC_PDB_2019 0x142a0c1a0: fCombatRangedThrowChanceMax. One definition, two functions: its dynamic initializer 0x142a0c1a0 and its atexit
// destructor 0x142b8d450.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMax("fCombatRangedThrowChanceMax", 0.1f);
}   // namespace f4m_142b8d450

// @f4 0x142b8d490
namespace f4m_142b8d490 {
// src: PC_PDB_2019 0x142a0c210: fCombatRangedThrowChanceMin. One definition, two functions: its dynamic initializer 0x142a0c210 and its atexit
// destructor 0x142b8d490.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMin("fCombatRangedThrowChanceMin", 0.0f);
}   // namespace f4m_142b8d490

// @f4 0x142b8d4d0
namespace f4m_142b8d4d0 {
// src: PC_PDB_2019 0x142a0c280: fCombatRangedThrowChanceMultInitial. One definition, two functions: its dynamic initializer 0x142a0c280 and its atexit
// destructor 0x142b8d4d0.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultInitial("fCombatRangedThrowChanceMultInitial", 8.0f);
}   // namespace f4m_142b8d4d0

// @f4 0x142b8d510
namespace f4m_142b8d510 {
// src: PC_PDB_2019 0x142a0c2f0: fCombatRangedThrowChanceMultLimited. One definition, two functions: its dynamic initializer 0x142a0c2f0 and its atexit
// destructor 0x142b8d510.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultLimited("fCombatRangedThrowChanceMultLimited", 0.5f);
}   // namespace f4m_142b8d510

// @f4 0x142b8d550
namespace f4m_142b8d550 {
// src: PC_PDB_2019 0x142a0c360: fCombatRangedThrowChanceMultMax. One definition, two functions: its dynamic initializer 0x142a0c360 and its atexit
// destructor 0x142b8d550.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultMax("fCombatRangedThrowChanceMultMax", 10.0f);
}   // namespace f4m_142b8d550

// @f4 0x142b8d590
namespace f4m_142b8d590 {
// src: PC_PDB_2019 0x142a0c3d0: fCombatRangedThrowChanceMultMin. One definition, two functions: its dynamic initializer 0x142a0c3d0 and its atexit
// destructor 0x142b8d590.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultMin("fCombatRangedThrowChanceMultMin", 1.0f);
}   // namespace f4m_142b8d590

// @f4 0x142b8d5d0
namespace f4m_142b8d5d0 {
// src: PC_PDB_2019 0x142a0c440: fCombatRangedThrowChanceMultTimeMax. One definition, two functions: its dynamic initializer 0x142a0c440 and its atexit
// destructor 0x142b8d5d0.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultTimeMax("fCombatRangedThrowChanceMultTimeMax", 15.0f);
}   // namespace f4m_142b8d5d0

// @f4 0x142b8d610
namespace f4m_142b8d610 {
// src: PC_PDB_2019 0x142a0c4b0: fCombatRangedThrowChanceMultTimeMin. One definition, two functions: its dynamic initializer 0x142a0c4b0 and its atexit
// destructor 0x142b8d610.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultTimeMin("fCombatRangedThrowChanceMultTimeMin", 2.5f);
}   // namespace f4m_142b8d610

// @f4 0x142b8d650
namespace f4m_142b8d650 {
// src: PC_PDB_2019 0x142a0c520: fCombatRangedThrowDelay. One definition, two functions: its dynamic initializer 0x142a0c520 and its atexit
// destructor 0x142b8d650.
SettingT<GameSettingCollection> fCombatRangedThrowDelay("fCombatRangedThrowDelay", 5.0f);
}   // namespace f4m_142b8d650

// @f4 0x142b8d690
namespace f4m_142b8d690 {
// src: PC_PDB_2019 0x142a0c590: fCombatRangedThrowMinimumRange. One definition, two functions: its dynamic initializer 0x142a0c590 and its atexit
// destructor 0x142b8d690.
SettingT<GameSettingCollection> fCombatRangedThrowMinimumRange("fCombatRangedThrowMinimumRange", 384.0f);
}   // namespace f4m_142b8d690

// @f4 0x142b8d6d0
namespace f4m_142b8d6d0 {
// src: PC_PDB_2019 0x142a0c600: fCombatRangedThrowProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a0c600 and its atexit
// destructor 0x142b8d6d0.
SettingT<GameSettingCollection> fCombatRangedThrowProjectileFiringArc("fCombatRangedThrowProjectileFiringArc", 90.0f);
}   // namespace f4m_142b8d6d0

// @f4 0x142b8d710
namespace f4m_142b8d710 {
// src: PC_PDB_2019 0x142a0c670: fCombatRangedThrowUnreachableDelay. One definition, two functions: its dynamic initializer 0x142a0c670 and its atexit
// destructor 0x142b8d710.
SettingT<GameSettingCollection> fCombatRangedThrowUnreachableDelay("fCombatRangedThrowUnreachableDelay", 2.5f);
}   // namespace f4m_142b8d710

// @f4 0x142b8d750
namespace f4m_142b8d750 {
// src: PC_PDB_2019 0x142a0c6e0: fCombatRestoreHealthPercentMax. One definition, two functions: its dynamic initializer 0x142a0c6e0 and its atexit
// destructor 0x142b8d750.
SettingT<GameSettingCollection> fCombatRestoreHealthPercentMax("fCombatRestoreHealthPercentMax", 0.5f);
}   // namespace f4m_142b8d750

// @f4 0x142b8d790
namespace f4m_142b8d790 {
// src: PC_PDB_2019 0x142a0c750: fCombatRestoreHealthPercentMin. One definition, two functions: its dynamic initializer 0x142a0c750 and its atexit
// destructor 0x142b8d790.
SettingT<GameSettingCollection> fCombatRestoreHealthPercentMin("fCombatRestoreHealthPercentMin", 0.0f);
}   // namespace f4m_142b8d790

// @f4 0x142b8d7d0
namespace f4m_142b8d7d0 {
// src: PC_PDB_2019 0x142a0c7c0: fCombatRestoreHealthRestrictTime. One definition, two functions: its dynamic initializer 0x142a0c7c0 and its atexit
// destructor 0x142b8d7d0.
SettingT<GameSettingCollection> fCombatRestoreHealthRestrictTime("fCombatRestoreHealthRestrictTime", 15.0f);
}   // namespace f4m_142b8d7d0

// @f4 0x142b8d810
namespace f4m_142b8d810 {
// src: PC_PDB_2019 0x142a0c830: fCombatRestoreStopCastThreshold. One definition, two functions: its dynamic initializer 0x142a0c830 and its atexit
// destructor 0x142b8d810.
SettingT<GameSettingCollection> fCombatRestoreStopCastThreshold("fCombatRestoreStopCastThreshold", 0.25f);
}   // namespace f4m_142b8d810

// @f4 0x142b8d850
namespace f4m_142b8d850 {
// src: PC_PDB_2019 0x142a0c8a0: fCombatRetargetAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a0c8a0 and its atexit
// destructor 0x142b8d850.
SettingT<GameSettingCollection> fCombatRetargetAttackChanceMax("fCombatRetargetAttackChanceMax", 1.0f);
}   // namespace f4m_142b8d850

// @f4 0x142b8d890
namespace f4m_142b8d890 {
// src: PC_PDB_2019 0x142a0c910: fCombatRetargetAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a0c910 and its atexit
// destructor 0x142b8d890.
SettingT<GameSettingCollection> fCombatRetargetAttackChanceMin("fCombatRetargetAttackChanceMin", 0.025f);
}   // namespace f4m_142b8d890

// @f4 0x142b8d8d0
namespace f4m_142b8d8d0 {
// src: PC_PDB_2019 0x142a0c980: fCombatReturnToCombatAreaRetryTime. One definition, two functions: its dynamic initializer 0x142a0c980 and its atexit
// destructor 0x142b8d8d0.
SettingT<GameSettingCollection> fCombatReturnToCombatAreaRetryTime("fCombatReturnToCombatAreaRetryTime", 1.0f);
}   // namespace f4m_142b8d8d0

// @f4 0x142b8d910
namespace f4m_142b8d910 {
// src: PC_PDB_2019 0x142a0c9f0: fCombatSearchAreaUpdateTime. One definition, two functions: its dynamic initializer 0x142a0c9f0 and its atexit
// destructor 0x142b8d910.
SettingT<GameSettingCollection> fCombatSearchAreaUpdateTime("fCombatSearchAreaUpdateTime", 5.0f);
}   // namespace f4m_142b8d910

// @f4 0x142b8d950
namespace f4m_142b8d950 {
// src: PC_PDB_2019 0x142a0ca60: fCombatSearchCenterRadius. One definition, two functions: its dynamic initializer 0x142a0ca60 and its atexit
// destructor 0x142b8d950.
SettingT<GameSettingCollection> fCombatSearchCenterRadius("fCombatSearchCenterRadius", 128.0f);
}   // namespace f4m_142b8d950

// @f4 0x142b8d990
namespace f4m_142b8d990 {
// src: PC_PDB_2019 0x142a0cad0: fCombatSearchCheckDestinationCoverDistance. One definition, two functions: its dynamic initializer 0x142a0cad0 and its atexit
// destructor 0x142b8d990.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationCoverDistance("fCombatSearchCheckDestinationCoverDistance", 512.0f);
}   // namespace f4m_142b8d990

// @f4 0x142b8d9d0
namespace f4m_142b8d9d0 {
// src: PC_PDB_2019 0x142a0cb40: fCombatSearchCheckDestinationDistanceMax. One definition, two functions: its dynamic initializer 0x142a0cb40 and its atexit
// destructor 0x142b8d9d0.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationDistanceMax("fCombatSearchCheckDestinationDistanceMax", 384.0f);
}   // namespace f4m_142b8d9d0

// @f4 0x142b8da10
namespace f4m_142b8da10 {
// src: PC_PDB_2019 0x142a0cbb0: fCombatSearchCheckDestinationDistanceMid. One definition, two functions: its dynamic initializer 0x142a0cbb0 and its atexit
// destructor 0x142b8da10.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationDistanceMid("fCombatSearchCheckDestinationDistanceMid", 256.0f);
}   // namespace f4m_142b8da10

// @f4 0x142b8da50
namespace f4m_142b8da50 {
// src: PC_PDB_2019 0x142a0cc20: fCombatSearchCheckDestinationDistanceMin. One definition, two functions: its dynamic initializer 0x142a0cc20 and its atexit
// destructor 0x142b8da50.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationDistanceMin("fCombatSearchCheckDestinationDistanceMin", 128.0f);
}   // namespace f4m_142b8da50

// @f4 0x142b8da90
namespace f4m_142b8da90 {
// src: PC_PDB_2019 0x142a0cc90: fCombatSearchCheckDestinationTime. One definition, two functions: its dynamic initializer 0x142a0cc90 and its atexit
// destructor 0x142b8da90.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationTime("fCombatSearchCheckDestinationTime", 1.0f);
}   // namespace f4m_142b8da90

// @f4 0x142b8dad0
namespace f4m_142b8dad0 {
// src: PC_PDB_2019 0x142a0cd00: fCombatSearchCheckInterruptDelayTime. One definition, two functions: its dynamic initializer 0x142a0cd00 and its atexit
// destructor 0x142b8dad0.
SettingT<GameSettingCollection> fCombatSearchCheckInterruptDelayTime("fCombatSearchCheckInterruptDelayTime", 0.5f);
}   // namespace f4m_142b8dad0

// @f4 0x142b8db10
namespace f4m_142b8db10 {
// src: PC_PDB_2019 0x142a0cd70: fCombatSearchCheckInterruptInitialTime. One definition, two functions: its dynamic initializer 0x142a0cd70 and its atexit
// destructor 0x142b8db10.
SettingT<GameSettingCollection> fCombatSearchCheckInterruptInitialTime("fCombatSearchCheckInterruptInitialTime", 1.5f);
}   // namespace f4m_142b8db10

// @f4 0x142b8db50
namespace f4m_142b8db50 {
// src: PC_PDB_2019 0x142a0cde0: fCombatSearchCheckInterruptUpdateTime. One definition, two functions: its dynamic initializer 0x142a0cde0 and its atexit
// destructor 0x142b8db50.
SettingT<GameSettingCollection> fCombatSearchCheckInterruptUpdateTime("fCombatSearchCheckInterruptUpdateTime", 0.5f);
}   // namespace f4m_142b8db50

// @f4 0x142b8db90
namespace f4m_142b8db90 {
// src: PC_PDB_2019 0x142a0ce50: fCombatSearchDoorDistance. One definition, two functions: its dynamic initializer 0x142a0ce50 and its atexit
// destructor 0x142b8db90.
SettingT<GameSettingCollection> fCombatSearchDoorDistance("fCombatSearchDoorDistance", 384.0f);
}   // namespace f4m_142b8db90

// @f4 0x142b8dbd0
namespace f4m_142b8dbd0 {
// src: PC_PDB_2019 0x142a0cec0: fCombatSearchDoorDistanceLow. One definition, two functions: its dynamic initializer 0x142a0cec0 and its atexit
// destructor 0x142b8dbd0.
SettingT<GameSettingCollection> fCombatSearchDoorDistanceLow("fCombatSearchDoorDistanceLow", 4096.0f);
}   // namespace f4m_142b8dbd0

// @f4 0x142b8dc10
namespace f4m_142b8dc10 {
// src: PC_PDB_2019 0x142a0cf30: fCombatSearchDoorSearchDistance. One definition, two functions: its dynamic initializer 0x142a0cf30 and its atexit
// destructor 0x142b8dc10.
SettingT<GameSettingCollection> fCombatSearchDoorSearchDistance("fCombatSearchDoorSearchDistance", 1024.0f);
}   // namespace f4m_142b8dc10

// @f4 0x142b8dc50
namespace f4m_142b8dc50 {
// src: PC_PDB_2019 0x142a0cfa0: fCombatSearchDoorSearchRadius. One definition, two functions: its dynamic initializer 0x142a0cfa0 and its atexit
// destructor 0x142b8dc50.
SettingT<GameSettingCollection> fCombatSearchDoorSearchRadius("fCombatSearchDoorSearchRadius", 512.0f);
}   // namespace f4m_142b8dc50

// @f4 0x142b8dc90
namespace f4m_142b8dc90 {
// src: PC_PDB_2019 0x142a0d010: fCombatSearchExteriorRadiusMax. One definition, two functions: its dynamic initializer 0x142a0d010 and its atexit
// destructor 0x142b8dc90.
SettingT<GameSettingCollection> fCombatSearchExteriorRadiusMax("fCombatSearchExteriorRadiusMax", 3072.0f);
}   // namespace f4m_142b8dc90

// @f4 0x142b8dcd0
namespace f4m_142b8dcd0 {
// src: PC_PDB_2019 0x142a0d080: fCombatSearchExteriorRadiusMin. One definition, two functions: its dynamic initializer 0x142a0d080 and its atexit
// destructor 0x142b8dcd0.
SettingT<GameSettingCollection> fCombatSearchExteriorRadiusMin("fCombatSearchExteriorRadiusMin", 1536.0f);
}   // namespace f4m_142b8dcd0

// @f4 0x142b8dd10
namespace f4m_142b8dd10 {
// src: PC_PDB_2019 0x142a0d0f0: fCombatSearchFindPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0d0f0 and its atexit
// destructor 0x142b8dd10.
SettingT<GameSettingCollection> fCombatSearchFindPartnerDistance("fCombatSearchFindPartnerDistance", 384.0f);
}   // namespace f4m_142b8dd10

// @f4 0x142b8dd50
namespace f4m_142b8dd50 {
// src: PC_PDB_2019 0x142a0d160: fCombatSearchIgnoreLocationRadius. One definition, two functions: its dynamic initializer 0x142a0d160 and its atexit
// destructor 0x142b8dd50.
SettingT<GameSettingCollection> fCombatSearchIgnoreLocationRadius("fCombatSearchIgnoreLocationRadius", 384.0f);
}   // namespace f4m_142b8dd50

// @f4 0x142b8dd90
namespace f4m_142b8dd90 {
// src: PC_PDB_2019 0x142a0d1d0: fCombatSearchInteriorRadiusMax. One definition, two functions: its dynamic initializer 0x142a0d1d0 and its atexit
// destructor 0x142b8dd90.
SettingT<GameSettingCollection> fCombatSearchInteriorRadiusMax("fCombatSearchInteriorRadiusMax", 1536.0f);
}   // namespace f4m_142b8dd90

// @f4 0x142b8ddd0
namespace f4m_142b8ddd0 {
// src: PC_PDB_2019 0x142a0d240: fCombatSearchInteriorRadiusMin. One definition, two functions: its dynamic initializer 0x142a0d240 and its atexit
// destructor 0x142b8ddd0.
SettingT<GameSettingCollection> fCombatSearchInteriorRadiusMin("fCombatSearchInteriorRadiusMin", 768.0f);
}   // namespace f4m_142b8ddd0

// @f4 0x142b8de10
namespace f4m_142b8de10 {
// src: PC_PDB_2019 0x142a0d2b0: fCombatSearchInvestigateTime. One definition, two functions: its dynamic initializer 0x142a0d2b0 and its atexit
// destructor 0x142b8de10.
SettingT<GameSettingCollection> fCombatSearchInvestigateTime("fCombatSearchInvestigateTime", 2.5f);
}   // namespace f4m_142b8de10

// @f4 0x142b8de50
namespace f4m_142b8de50 {
// src: PC_PDB_2019 0x142a0d320: fCombatSearchLocationAlertTargetScore. One definition, two functions: its dynamic initializer 0x142a0d320 and its atexit
// destructor 0x142b8de50.
SettingT<GameSettingCollection> fCombatSearchLocationAlertTargetScore("fCombatSearchLocationAlertTargetScore", 15.0f);
}   // namespace f4m_142b8de50

// @f4 0x142b8de90
namespace f4m_142b8de90 {
// src: PC_PDB_2019 0x142a0d390: fCombatSearchLocationAttackHeardRadius. One definition, two functions: its dynamic initializer 0x142a0d390 and its atexit
// destructor 0x142b8de90.
SettingT<GameSettingCollection> fCombatSearchLocationAttackHeardRadius("fCombatSearchLocationAttackHeardRadius", 512.0f);
}   // namespace f4m_142b8de90

// @f4 0x142b8ded0
namespace f4m_142b8ded0 {
// src: PC_PDB_2019 0x142a0d400: fCombatSearchLocationAttackHitRadius. One definition, two functions: its dynamic initializer 0x142a0d400 and its atexit
// destructor 0x142b8ded0.
SettingT<GameSettingCollection> fCombatSearchLocationAttackHitRadius("fCombatSearchLocationAttackHitRadius", 128.0f);
}   // namespace f4m_142b8ded0

// @f4 0x142b8df10
namespace f4m_142b8df10 {
// src: PC_PDB_2019 0x142a0d470: fCombatSearchLocationAttackInitialRadius. One definition, two functions: its dynamic initializer 0x142a0d470 and its atexit
// destructor 0x142b8df10.
SettingT<GameSettingCollection> fCombatSearchLocationAttackInitialRadius("fCombatSearchLocationAttackInitialRadius", 1536.0f);
}   // namespace f4m_142b8df10

// @f4 0x142b8df50
namespace f4m_142b8df50 {
// src: PC_PDB_2019 0x142a0d4e0: fCombatSearchLocationAttackKilledRadius. One definition, two functions: its dynamic initializer 0x142a0d4e0 and its atexit
// destructor 0x142b8df50.
SettingT<GameSettingCollection> fCombatSearchLocationAttackKilledRadius("fCombatSearchLocationAttackKilledRadius", 256.0f);
}   // namespace f4m_142b8df50

// @f4 0x142b8df90
namespace f4m_142b8df90 {
// src: PC_PDB_2019 0x142a0d550: fCombatSearchLocationAttackLocationScore. One definition, two functions: its dynamic initializer 0x142a0d550 and its atexit
// destructor 0x142b8df90.
SettingT<GameSettingCollection> fCombatSearchLocationAttackLocationScore("fCombatSearchLocationAttackLocationScore", 60.0f);
}   // namespace f4m_142b8df90

// @f4 0x142b8dfd0
namespace f4m_142b8dfd0 {
// src: PC_PDB_2019 0x142a0d5c0: fCombatSearchLocationAttackSeenRadius. One definition, two functions: its dynamic initializer 0x142a0d5c0 and its atexit
// destructor 0x142b8dfd0.
SettingT<GameSettingCollection> fCombatSearchLocationAttackSeenRadius("fCombatSearchLocationAttackSeenRadius", 256.0f);
}   // namespace f4m_142b8dfd0
