// src/f4staging/f4blk_142b80000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b86010
namespace f4m_142b86010 {
// src: PC_PDB_2019 0x1429ff630: fCombatFlankingGoalAngleFarMinDistance. One definition, two functions: its dynamic initializer 0x1429ff630 and its atexit
// destructor 0x142b86010.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMinDistance("fCombatFlankingGoalAngleFarMinDistance", 384.0f);
}   // namespace f4m_142b86010

// @f4 0x142b86050
namespace f4m_142b86050 {
// src: PC_PDB_2019 0x1429ff6a0: fCombatFlankingGoalAngleNear. One definition, two functions: its dynamic initializer 0x1429ff6a0 and its atexit
// destructor 0x142b86050.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleNear("fCombatFlankingGoalAngleNear", 180.0f);
}   // namespace f4m_142b86050

// @f4 0x142b86090
namespace f4m_142b86090 {
// src: PC_PDB_2019 0x1429ff710: fCombatFlankingGoalCheckDistanceMax. One definition, two functions: its dynamic initializer 0x1429ff710 and its atexit
// destructor 0x142b86090.
SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMax("fCombatFlankingGoalCheckDistanceMax", 512.0f);
}   // namespace f4m_142b86090

// @f4 0x142b860d0
namespace f4m_142b860d0 {
// src: PC_PDB_2019 0x1429ff780: fCombatFlankingGoalCheckDistanceMin. One definition, two functions: its dynamic initializer 0x1429ff780 and its atexit
// destructor 0x142b860d0.
SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMin("fCombatFlankingGoalCheckDistanceMin", 256.0f);
}   // namespace f4m_142b860d0

// @f4 0x142b86110
namespace f4m_142b86110 {
// src: PC_PDB_2019 0x1429ff7f0: fCombatFlankingGoalCheckDistanceMult. One definition, two functions: its dynamic initializer 0x1429ff7f0 and its atexit
// destructor 0x142b86110.
SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMult("fCombatFlankingGoalCheckDistanceMult", 0.75f);
}   // namespace f4m_142b86110

// @f4 0x142b86150
namespace f4m_142b86150 {
// src: PC_PDB_2019 0x1429ff860: fCombatFlankingLocationGridSize. One definition, two functions: its dynamic initializer 0x1429ff860 and its atexit
// destructor 0x142b86150.
SettingT<GameSettingCollection> fCombatFlankingLocationGridSize("fCombatFlankingLocationGridSize", 32.0f);
}   // namespace f4m_142b86150

// @f4 0x142b86190
namespace f4m_142b86190 {
// src: PC_PDB_2019 0x1429ff8d0: fCombatFlankingMaxTurnAngleGoal. One definition, two functions: its dynamic initializer 0x1429ff8d0 and its atexit
// destructor 0x142b86190.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleGoal("fCombatFlankingMaxTurnAngleGoal", 75.0f);
}   // namespace f4m_142b86190

// @f4 0x142b861d0
namespace f4m_142b861d0 {
// src: PC_PDB_2019 0x1429ff940: fCombatFlankingMaxTurnAngleMax. One definition, two functions: its dynamic initializer 0x1429ff940 and its atexit
// destructor 0x142b861d0.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleMax("fCombatFlankingMaxTurnAngleMax", 60.0f);
}   // namespace f4m_142b861d0

// @f4 0x142b86210
namespace f4m_142b86210 {
// src: PC_PDB_2019 0x1429ff9b0: fCombatFlankingMaxTurnAngleMin. One definition, two functions: its dynamic initializer 0x1429ff9b0 and its atexit
// destructor 0x142b86210.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleMin("fCombatFlankingMaxTurnAngleMin", 45.0f);
}   // namespace f4m_142b86210

// @f4 0x142b86250
namespace f4m_142b86250 {
// src: PC_PDB_2019 0x1429ffa20: fCombatFlankingMaxTurnAngleRange. One definition, two functions: its dynamic initializer 0x1429ffa20 and its atexit
// destructor 0x142b86250.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleRange("fCombatFlankingMaxTurnAngleRange", 180.0f);
}   // namespace f4m_142b86250

// @f4 0x142b86290
namespace f4m_142b86290 {
// src: PC_PDB_2019 0x1429ffa90: fCombatFlankingMaxTurnAngleStart. One definition, two functions: its dynamic initializer 0x1429ffa90 and its atexit
// destructor 0x142b86290.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleStart("fCombatFlankingMaxTurnAngleStart", 15.0f);
}   // namespace f4m_142b86290

// @f4 0x142b862d0
namespace f4m_142b862d0 {
// src: PC_PDB_2019 0x1429ffb00: fCombatFlankingNearDistance. One definition, two functions: its dynamic initializer 0x1429ffb00 and its atexit
// destructor 0x142b862d0.
SettingT<GameSettingCollection> fCombatFlankingNearDistance("fCombatFlankingNearDistance", 384.0f);
}   // namespace f4m_142b862d0

// @f4 0x142b86310
namespace f4m_142b86310 {
// src: PC_PDB_2019 0x1429ffb70: fCombatFlankingRotateAngle. One definition, two functions: its dynamic initializer 0x1429ffb70 and its atexit
// destructor 0x142b86310.
SettingT<GameSettingCollection> fCombatFlankingRotateAngle("fCombatFlankingRotateAngle", 135.0f);
}   // namespace f4m_142b86310

// @f4 0x142b86350
namespace f4m_142b86350 {
// src: PC_PDB_2019 0x1429ffbe0: fCombatFlankingStalkRange. One definition, two functions: its dynamic initializer 0x1429ffbe0 and its atexit
// destructor 0x142b86350.
SettingT<GameSettingCollection> fCombatFlankingStalkRange("fCombatFlankingStalkRange", 256.0f);
}   // namespace f4m_142b86350

// @f4 0x142b86390
namespace f4m_142b86390 {
// src: PC_PDB_2019 0x1429ffc50: fCombatFlankingStalkTimeMax. One definition, two functions: its dynamic initializer 0x1429ffc50 and its atexit
// destructor 0x142b86390.
SettingT<GameSettingCollection> fCombatFlankingStalkTimeMax("fCombatFlankingStalkTimeMax", 10.0f);
}   // namespace f4m_142b86390

// @f4 0x142b863d0
namespace f4m_142b863d0 {
// src: PC_PDB_2019 0x1429ffcc0: fCombatFlankingStalkTimeMin. One definition, two functions: its dynamic initializer 0x1429ffcc0 and its atexit
// destructor 0x142b863d0.
SettingT<GameSettingCollection> fCombatFlankingStalkTimeMin("fCombatFlankingStalkTimeMin", 0.01f);
}   // namespace f4m_142b863d0

// @f4 0x142b86410
namespace f4m_142b86410 {
// src: PC_PDB_2019 0x1429ffd30: fCombatFlankingStepDistanceGoalMultMax. One definition, two functions: its dynamic initializer 0x1429ffd30 and its atexit
// destructor 0x142b86410.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceGoalMultMax("fCombatFlankingStepDistanceGoalMultMax", 0.25f);
}   // namespace f4m_142b86410

// @f4 0x142b86450
namespace f4m_142b86450 {
// src: PC_PDB_2019 0x1429ffda0: fCombatFlankingStepDistanceGoalMultMin. One definition, two functions: its dynamic initializer 0x1429ffda0 and its atexit
// destructor 0x142b86450.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceGoalMultMin("fCombatFlankingStepDistanceGoalMultMin", 0.1f);
}   // namespace f4m_142b86450

// @f4 0x142b86490
namespace f4m_142b86490 {
// src: PC_PDB_2019 0x1429ffe10: fCombatFlankingStepDistanceMax. One definition, two functions: its dynamic initializer 0x1429ffe10 and its atexit
// destructor 0x142b86490.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceMax("fCombatFlankingStepDistanceMax", 384.0f);
}   // namespace f4m_142b86490

// @f4 0x142b864d0
namespace f4m_142b864d0 {
// src: PC_PDB_2019 0x1429ffe80: fCombatFlankingStepDistanceMin. One definition, two functions: its dynamic initializer 0x1429ffe80 and its atexit
// destructor 0x142b864d0.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceMin("fCombatFlankingStepDistanceMin", 96.0f);
}   // namespace f4m_142b864d0

// @f4 0x142b86510
namespace f4m_142b86510 {
// src: PC_PDB_2019 0x1429ffef0: fCombatFlankingStepDistanceMult. One definition, two functions: its dynamic initializer 0x1429ffef0 and its atexit
// destructor 0x142b86510.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceMult("fCombatFlankingStepDistanceMult", 0.33f);
}   // namespace f4m_142b86510

// @f4 0x142b86550
namespace f4m_142b86550 {
// src: PC_PDB_2019 0x1429fff60: fCombatFlankingVarianceMax. One definition, two functions: its dynamic initializer 0x1429fff60 and its atexit
// destructor 0x142b86550.
SettingT<GameSettingCollection> fCombatFlankingVarianceMax("fCombatFlankingVarianceMax", 0.5f);
}   // namespace f4m_142b86550

// @f4 0x142b86590
namespace f4m_142b86590 {
// src: PC_PDB_2019 0x1429fffd0: fCombatFlankingVarianceMin. One definition, two functions: its dynamic initializer 0x1429fffd0 and its atexit
// destructor 0x142b86590.
SettingT<GameSettingCollection> fCombatFlankingVarianceMin("fCombatFlankingVarianceMin", 0.0f);
}   // namespace f4m_142b86590

// @f4 0x142b865d0
namespace f4m_142b865d0 {
// src: PC_PDB_2019 0x142a00040: fCombatFleeAllyDistanceMax. One definition, two functions: its dynamic initializer 0x142a00040 and its atexit
// destructor 0x142b865d0.
SettingT<GameSettingCollection> fCombatFleeAllyDistanceMax("fCombatFleeAllyDistanceMax", 4096.0f);
}   // namespace f4m_142b865d0

// @f4 0x142b86610
namespace f4m_142b86610 {
// src: PC_PDB_2019 0x142a000b0: fCombatFleeAllyDistanceMin. One definition, two functions: its dynamic initializer 0x142a000b0 and its atexit
// destructor 0x142b86610.
SettingT<GameSettingCollection> fCombatFleeAllyDistanceMin("fCombatFleeAllyDistanceMin", 1536.0f);
}   // namespace f4m_142b86610

// @f4 0x142b86650
namespace f4m_142b86650 {
// src: PC_PDB_2019 0x142a00120: fCombatFleeAllyRadius. One definition, two functions: its dynamic initializer 0x142a00120 and its atexit
// destructor 0x142b86650.
SettingT<GameSettingCollection> fCombatFleeAllyRadius("fCombatFleeAllyRadius", 64.0f);
}   // namespace f4m_142b86650

// @f4 0x142b86690
namespace f4m_142b86690 {
// src: PC_PDB_2019 0x142a00190: fCombatFleeCoverDistanceMax. One definition, two functions: its dynamic initializer 0x142a00190 and its atexit
// destructor 0x142b86690.
SettingT<GameSettingCollection> fCombatFleeCoverDistanceMax("fCombatFleeCoverDistanceMax", 2048.0f);
}   // namespace f4m_142b86690

// @f4 0x142b866d0
namespace f4m_142b866d0 {
// src: PC_PDB_2019 0x142a00200: fCombatFleeCoverDistanceMin. One definition, two functions: its dynamic initializer 0x142a00200 and its atexit
// destructor 0x142b866d0.
SettingT<GameSettingCollection> fCombatFleeCoverDistanceMin("fCombatFleeCoverDistanceMin", 1024.0f);
}   // namespace f4m_142b866d0

// @f4 0x142b86710
namespace f4m_142b86710 {
// src: PC_PDB_2019 0x142a00270: fCombatFleeCoverSearchDistance. One definition, two functions: its dynamic initializer 0x142a00270 and its atexit
// destructor 0x142b86710.
SettingT<GameSettingCollection> fCombatFleeCoverSearchDistance("fCombatFleeCoverSearchDistance", 4096.0f);
}   // namespace f4m_142b86710

// @f4 0x142b86750
namespace f4m_142b86750 {
// src: PC_PDB_2019 0x142a002e0: fCombatFleeCoverSearchRadius. One definition, two functions: its dynamic initializer 0x142a002e0 and its atexit
// destructor 0x142b86750.
SettingT<GameSettingCollection> fCombatFleeCoverSearchRadius("fCombatFleeCoverSearchRadius", 3072.0f);
}   // namespace f4m_142b86750

// @f4 0x142b86790
namespace f4m_142b86790 {
// src: PC_PDB_2019 0x142a00350: fCombatFleeDistanceExterior. One definition, two functions: its dynamic initializer 0x142a00350 and its atexit
// destructor 0x142b86790.
SettingT<GameSettingCollection> fCombatFleeDistanceExterior("fCombatFleeDistanceExterior", 4096.0f);
}   // namespace f4m_142b86790

// @f4 0x142b867d0
namespace f4m_142b867d0 {
// src: PC_PDB_2019 0x142a003c0: fCombatFleeDistanceInterior. One definition, two functions: its dynamic initializer 0x142a003c0 and its atexit
// destructor 0x142b867d0.
SettingT<GameSettingCollection> fCombatFleeDistanceInterior("fCombatFleeDistanceInterior", 2048.0f);
}   // namespace f4m_142b867d0

// @f4 0x142b86810
namespace f4m_142b86810 {
// src: PC_PDB_2019 0x142a00430: fCombatFleeDoorDistanceMax. One definition, two functions: its dynamic initializer 0x142a00430 and its atexit
// destructor 0x142b86810.
SettingT<GameSettingCollection> fCombatFleeDoorDistanceMax("fCombatFleeDoorDistanceMax", 1024.0f);
}   // namespace f4m_142b86810

// @f4 0x142b86850
namespace f4m_142b86850 {
// src: PC_PDB_2019 0x142a004a0: fCombatFleeDoorTargetCheckDistance. One definition, two functions: its dynamic initializer 0x142a004a0 and its atexit
// destructor 0x142b86850.
SettingT<GameSettingCollection> fCombatFleeDoorTargetCheckDistance("fCombatFleeDoorTargetCheckDistance", 128.0f);
}   // namespace f4m_142b86850

// @f4 0x142b86890
namespace f4m_142b86890 {
// src: PC_PDB_2019 0x142a00510: fCombatFleeInitialDoorRestrictChance. One definition, two functions: its dynamic initializer 0x142a00510 and its atexit
// destructor 0x142b86890.
SettingT<GameSettingCollection> fCombatFleeInitialDoorRestrictChance("fCombatFleeInitialDoorRestrictChance", 0.75f);
}   // namespace f4m_142b86890

// @f4 0x142b868d0
namespace f4m_142b868d0 {
// src: PC_PDB_2019 0x142a00580: fCombatFleeLastDoorRestrictTime. One definition, two functions: its dynamic initializer 0x142a00580 and its atexit
// destructor 0x142b868d0.
SettingT<GameSettingCollection> fCombatFleeLastDoorRestrictTime("fCombatFleeLastDoorRestrictTime", 30.0f);
}   // namespace f4m_142b868d0

// @f4 0x142b86910
namespace f4m_142b86910 {
// src: PC_PDB_2019 0x142a005f0: fCombatFleePanicChance. One definition, two functions: its dynamic initializer 0x142a005f0 and its atexit
// destructor 0x142b86910.
SettingT<GameSettingCollection> fCombatFleePanicChance("fCombatFleePanicChance", 0.5f);
}   // namespace f4m_142b86910

// @f4 0x142b86950
namespace f4m_142b86950 {
// src: PC_PDB_2019 0x142a00660: fCombatFleeTargetAvoidRadius. One definition, two functions: its dynamic initializer 0x142a00660 and its atexit
// destructor 0x142b86950.
SettingT<GameSettingCollection> fCombatFleeTargetAvoidRadius("fCombatFleeTargetAvoidRadius", 256.0f);
}   // namespace f4m_142b86950

// @f4 0x142b86990
namespace f4m_142b86990 {
// src: PC_PDB_2019 0x142a006d0: fCombatFleeTargetGatherRadius. One definition, two functions: its dynamic initializer 0x142a006d0 and its atexit
// destructor 0x142b86990.
SettingT<GameSettingCollection> fCombatFleeTargetGatherRadius("fCombatFleeTargetGatherRadius", 3072.0f);
}   // namespace f4m_142b86990

// @f4 0x142b869d0
namespace f4m_142b869d0 {
// src: PC_PDB_2019 0x142a00740: fCombatFleeUseDoorChance. One definition, two functions: its dynamic initializer 0x142a00740 and its atexit
// destructor 0x142b869d0.
SettingT<GameSettingCollection> fCombatFleeUseDoorChance("fCombatFleeUseDoorChance", 0.33f);
}   // namespace f4m_142b869d0

// @f4 0x142b86a10
namespace f4m_142b86a10 {
// src: PC_PDB_2019 0x142a007b0: fCombatFleeUseDoorRestrictTime. One definition, two functions: its dynamic initializer 0x142a007b0 and its atexit
// destructor 0x142b86a10.
SettingT<GameSettingCollection> fCombatFleeUseDoorRestrictTime("fCombatFleeUseDoorRestrictTime", 15.0f);
}   // namespace f4m_142b86a10

// @f4 0x142b86a50
namespace f4m_142b86a50 {
// src: PC_PDB_2019 0x142a00820: fCombatFlightEffectiveDistance. One definition, two functions: its dynamic initializer 0x142a00820 and its atexit
// destructor 0x142b86a50.
SettingT<GameSettingCollection> fCombatFlightEffectiveDistance("fCombatFlightEffectiveDistance", 512.0f);
}   // namespace f4m_142b86a50

// @f4 0x142b86a90
namespace f4m_142b86a90 {
// src: PC_PDB_2019 0x142a00890: fCombatFlightMinimumRange. One definition, two functions: its dynamic initializer 0x142a00890 and its atexit
// destructor 0x142b86a90.
SettingT<GameSettingCollection> fCombatFlightMinimumRange("fCombatFlightMinimumRange", 1536.0f);
}   // namespace f4m_142b86a90

// @f4 0x142b86ad0
namespace f4m_142b86ad0 {
// src: PC_PDB_2019 0x142a00900: fCombatFlyingAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a00900 and its atexit
// destructor 0x142b86ad0.
SettingT<GameSettingCollection> fCombatFlyingAttackChanceMax("fCombatFlyingAttackChanceMax", 1.0f);
}   // namespace f4m_142b86ad0

// @f4 0x142b86b10
namespace f4m_142b86b10 {
// src: PC_PDB_2019 0x142a00970: fCombatFlyingAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a00970 and its atexit
// destructor 0x142b86b10.
SettingT<GameSettingCollection> fCombatFlyingAttackChanceMin("fCombatFlyingAttackChanceMin", 0.0f);
}   // namespace f4m_142b86b10

// @f4 0x142b86b50
namespace f4m_142b86b50 {
// src: PC_PDB_2019 0x142a009e0: fCombatFlyingAttackTargetDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a009e0 and its atexit
// destructor 0x142b86b50.
SettingT<GameSettingCollection> fCombatFlyingAttackTargetDistanceThreshold("fCombatFlyingAttackTargetDistanceThreshold", 256.0f);
}   // namespace f4m_142b86b50

// @f4 0x142b86b90
namespace f4m_142b86b90 {
// src: PC_PDB_2019 0x142a00a50: fCombatFollowTargetAccelerationMult. One definition, two functions: its dynamic initializer 0x142a00a50 and its atexit
// destructor 0x142b86b90.
SettingT<GameSettingCollection> fCombatFollowTargetAccelerationMult("fCombatFollowTargetAccelerationMult", 5.0f);
}   // namespace f4m_142b86b90

// @f4 0x142b86bd0
namespace f4m_142b86bd0 {
// src: PC_PDB_2019 0x142a00ac0: fCombatFollowTargetAimConeAngle. One definition, two functions: its dynamic initializer 0x142a00ac0 and its atexit
// destructor 0x142b86bd0.
SettingT<GameSettingCollection> fCombatFollowTargetAimConeAngle("fCombatFollowTargetAimConeAngle", 120.0f);
}   // namespace f4m_142b86bd0

// @f4 0x142b86c10
namespace f4m_142b86c10 {
// src: PC_PDB_2019 0x142a00b30: fCombatFollowTargetAvoidAimConeAngle. One definition, two functions: its dynamic initializer 0x142a00b30 and its atexit
// destructor 0x142b86c10.
SettingT<GameSettingCollection> fCombatFollowTargetAvoidAimConeAngle("fCombatFollowTargetAvoidAimConeAngle", 90.0f);
}   // namespace f4m_142b86c10

// @f4 0x142b86c50
namespace f4m_142b86c50 {
// src: PC_PDB_2019 0x142a00ba0: fCombatFollowTargetAvoidDistanceMult. One definition, two functions: its dynamic initializer 0x142a00ba0 and its atexit
// destructor 0x142b86c50.
SettingT<GameSettingCollection> fCombatFollowTargetAvoidDistanceMult("fCombatFollowTargetAvoidDistanceMult", 1.0f);
}   // namespace f4m_142b86c50

// @f4 0x142b86c90
namespace f4m_142b86c90 {
// src: PC_PDB_2019 0x142a00c10: fCombatFollowTargetCheckNearPathDistance. One definition, two functions: its dynamic initializer 0x142a00c10 and its atexit
// destructor 0x142b86c90.
SettingT<GameSettingCollection> fCombatFollowTargetCheckNearPathDistance("fCombatFollowTargetCheckNearPathDistance", 96.0f);
}   // namespace f4m_142b86c90

// @f4 0x142b86cd0
namespace f4m_142b86cd0 {
// src: PC_PDB_2019 0x142a00c80: fCombatFollowTargetCheckNearPathDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a00c80 and its atexit
// destructor 0x142b86cd0.
SettingT<GameSettingCollection> fCombatFollowTargetCheckNearPathDistanceThreshold("fCombatFollowTargetCheckNearPathDistanceThreshold", 64.0f);
}   // namespace f4m_142b86cd0

// @f4 0x142b86d10
namespace f4m_142b86d10 {
// src: PC_PDB_2019 0x142a00cf0: fCombatFollowTargetDecelerationMult. One definition, two functions: its dynamic initializer 0x142a00cf0 and its atexit
// destructor 0x142b86d10.
SettingT<GameSettingCollection> fCombatFollowTargetDecelerationMult("fCombatFollowTargetDecelerationMult", 5.0f);
}   // namespace f4m_142b86d10

// @f4 0x142b86d50
namespace f4m_142b86d50 {
// src: PC_PDB_2019 0x142a00d60: fCombatFollowTargetDesiredGoalAngle. One definition, two functions: its dynamic initializer 0x142a00d60 and its atexit
// destructor 0x142b86d50.
SettingT<GameSettingCollection> fCombatFollowTargetDesiredGoalAngle("fCombatFollowTargetDesiredGoalAngle", 135.0f);
}   // namespace f4m_142b86d50

// @f4 0x142b86d90
namespace f4m_142b86d90 {
// src: PC_PDB_2019 0x142a00dd0: fCombatFollowTargetLeaderMatchSpeedTime. One definition, two functions: its dynamic initializer 0x142a00dd0 and its atexit
// destructor 0x142b86d90.
SettingT<GameSettingCollection> fCombatFollowTargetLeaderMatchSpeedTime("fCombatFollowTargetLeaderMatchSpeedTime", 1.0f);
}   // namespace f4m_142b86d90

// @f4 0x142b86dd0
namespace f4m_142b86dd0 {
// src: PC_PDB_2019 0x142a00e40: fCombatFollowTargetMatchAimDistanceMax. One definition, two functions: its dynamic initializer 0x142a00e40 and its atexit
// destructor 0x142b86dd0.
SettingT<GameSettingCollection> fCombatFollowTargetMatchAimDistanceMax("fCombatFollowTargetMatchAimDistanceMax", 1024.0f);
}   // namespace f4m_142b86dd0

// @f4 0x142b86e10
namespace f4m_142b86e10 {
// src: PC_PDB_2019 0x142a00eb0: fCombatFollowTargetMatchAimDistanceMin. One definition, two functions: its dynamic initializer 0x142a00eb0 and its atexit
// destructor 0x142b86e10.
SettingT<GameSettingCollection> fCombatFollowTargetMatchAimDistanceMin("fCombatFollowTargetMatchAimDistanceMin", 768.0f);
}   // namespace f4m_142b86e10

// @f4 0x142b86e50
namespace f4m_142b86e50 {
// src: PC_PDB_2019 0x142a00f20: fCombatFollowTargetMatchSpeedTime. One definition, two functions: its dynamic initializer 0x142a00f20 and its atexit
// destructor 0x142b86e50.
SettingT<GameSettingCollection> fCombatFollowTargetMatchSpeedTime("fCombatFollowTargetMatchSpeedTime", 0.5f);
}   // namespace f4m_142b86e50

// @f4 0x142b86e90
namespace f4m_142b86e90 {
// src: PC_PDB_2019 0x142a00f90: fCombatFollowTargetMatchStanceDistanceMax. One definition, two functions: its dynamic initializer 0x142a00f90 and its atexit
// destructor 0x142b86e90.
SettingT<GameSettingCollection> fCombatFollowTargetMatchStanceDistanceMax("fCombatFollowTargetMatchStanceDistanceMax", 256.0f);
}   // namespace f4m_142b86e90

// @f4 0x142b86ed0
namespace f4m_142b86ed0 {
// src: PC_PDB_2019 0x142a01000: fCombatFollowTargetMatchStanceDistanceMin. One definition, two functions: its dynamic initializer 0x142a01000 and its atexit
// destructor 0x142b86ed0.
SettingT<GameSettingCollection> fCombatFollowTargetMatchStanceDistanceMin("fCombatFollowTargetMatchStanceDistanceMin", 128.0f);
}   // namespace f4m_142b86ed0

// @f4 0x142b86f10
namespace f4m_142b86f10 {
// src: PC_PDB_2019 0x142a01070: fCombatFollowTargetMinDistanceMult. One definition, two functions: its dynamic initializer 0x142a01070 and its atexit
// destructor 0x142b86f10.
SettingT<GameSettingCollection> fCombatFollowTargetMinDistanceMult("fCombatFollowTargetMinDistanceMult", 0.5f);
}   // namespace f4m_142b86f10

// @f4 0x142b86f50
namespace f4m_142b86f50 {
// src: PC_PDB_2019 0x142a010e0: fCombatFollowTargetRetryTime. One definition, two functions: its dynamic initializer 0x142a010e0 and its atexit
// destructor 0x142b86f50.
SettingT<GameSettingCollection> fCombatFollowTargetRetryTime("fCombatFollowTargetRetryTime", 3.0f);
}   // namespace f4m_142b86f50

// @f4 0x142b86f90
namespace f4m_142b86f90 {
// src: PC_PDB_2019 0x142a01150: fCombatFollowTargetStationaryDistanceOffset. One definition, two functions: its dynamic initializer 0x142a01150 and its atexit
// destructor 0x142b86f90.
SettingT<GameSettingCollection> fCombatFollowTargetStationaryDistanceOffset("fCombatFollowTargetStationaryDistanceOffset", 192.0f);
}   // namespace f4m_142b86f90

// @f4 0x142b86fd0
namespace f4m_142b86fd0 {
// src: PC_PDB_2019 0x142a011c0: fCombatFollowTargetStationarySpeedThreshold. One definition, two functions: its dynamic initializer 0x142a011c0 and its atexit
// destructor 0x142b86fd0.
SettingT<GameSettingCollection> fCombatFollowTargetStationarySpeedThreshold("fCombatFollowTargetStationarySpeedThreshold", 64.0f);
}   // namespace f4m_142b86fd0
