// src/f4staging/f4blk_142b70000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b7f010
namespace f4m_142b7f010 {
// src: PC_PDB_2019 0x1429f3230: fCombatChargingFlipThrowDamageToThrownRef. One definition, two functions: its dynamic initializer 0x1429f3230 and its atexit
// destructor 0x142b7f010.
SettingT<GameSettingCollection> fCombatChargingFlipThrowDamageToThrownRef("fCombatChargingFlipThrowDamageToThrownRef", 1.0f);
}   // namespace f4m_142b7f010

// @f4 0x142b7f050
namespace f4m_142b7f050 {
// src: PC_PDB_2019 0x1429f32a0: fCombatChargingFlipThrowMaxDegrees. One definition, two functions: its dynamic initializer 0x1429f32a0 and its atexit
// destructor 0x142b7f050.
SettingT<GameSettingCollection> fCombatChargingFlipThrowMaxDegrees("fCombatChargingFlipThrowMaxAngle", 90.0f);
}   // namespace f4m_142b7f050

// @f4 0x142b7f090
namespace f4m_142b7f090 {
// src: PC_PDB_2019 0x1429f3310: fCombatChargingFlipThrowMinUpSpeed. One definition, two functions: its dynamic initializer 0x1429f3310 and its atexit
// destructor 0x142b7f090.
SettingT<GameSettingCollection> fCombatChargingFlipThrowMinUpSpeed("fCombatChargingFlipThrowMinUpSpeed", 100.0f);
}   // namespace f4m_142b7f090

// @f4 0x142b7f0d0
namespace f4m_142b7f0d0 {
// src: PC_PDB_2019 0x1429f3380: fCombatChargingFlipThrowPopUpSpeed. One definition, two functions: its dynamic initializer 0x1429f3380 and its atexit
// destructor 0x142b7f0d0.
SettingT<GameSettingCollection> fCombatChargingFlipThrowPopUpSpeed("fCombatChargingfFlipThrowPopUpSpeed", 400.0f);
}   // namespace f4m_142b7f0d0

// @f4 0x142b7f110
namespace f4m_142b7f110 {
// src: PC_PDB_2019 0x1429f33f0: fCombatChargingFlipThrowPopUpTime. One definition, two functions: its dynamic initializer 0x1429f33f0 and its atexit
// destructor 0x142b7f110.
SettingT<GameSettingCollection> fCombatChargingFlipThrowPopUpTime("fCombatChargingfFlipThrowPopUpTime", 0.1f);
}   // namespace f4m_142b7f110

// @f4 0x142b7f150
namespace f4m_142b7f150 {
// src: PC_PDB_2019 0x1429f3460: fCombatChargingFlipThrowQuickRechargeTime. One definition, two functions: its dynamic initializer 0x1429f3460 and its atexit
// destructor 0x142b7f150.
SettingT<GameSettingCollection> fCombatChargingFlipThrowQuickRechargeTime("fCombatChargingFlipThrowQuickRechargeTime", 0.5f);
}   // namespace f4m_142b7f150

// @f4 0x142b7f190
namespace f4m_142b7f190 {
// src: PC_PDB_2019 0x1429f34d0: fCombatChargingFlipThrowRadiusPadding. One definition, two functions: its dynamic initializer 0x1429f34d0 and its atexit
// destructor 0x142b7f190.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRadiusPadding("fCombatChargingFlipThrowRadiusPadding", 75.0f);
}   // namespace f4m_142b7f190

// @f4 0x142b7f1d0
namespace f4m_142b7f1d0 {
// src: PC_PDB_2019 0x1429f3540: fCombatChargingFlipThrowRechargeMaxTime. One definition, two functions: its dynamic initializer 0x1429f3540 and its atexit
// destructor 0x142b7f1d0.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRechargeMaxTime("fCombatChargingFlipThrowRechargeMaxTime", 60.0f);
}   // namespace f4m_142b7f1d0

// @f4 0x142b7f210
namespace f4m_142b7f210 {
// src: PC_PDB_2019 0x1429f35b0: fCombatChargingFlipThrowRechargeMinTime. One definition, two functions: its dynamic initializer 0x1429f35b0 and its atexit
// destructor 0x142b7f210.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRechargeMinTime("fCombatChargingFlipThrowRechargeMinTime", 30.0f);
}   // namespace f4m_142b7f210

// @f4 0x142b7f250
namespace f4m_142b7f250 {
// src: PC_PDB_2019 0x1429f3620: fCombatChargingFlipThrowRecheckPathTime. One definition, two functions: its dynamic initializer 0x1429f3620 and its atexit
// destructor 0x142b7f250.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRecheckPathTime("fCombatChargingFlipThrowRecheckPathTime", 1.0f);
}   // namespace f4m_142b7f250

// @f4 0x142b7f290
namespace f4m_142b7f290 {
// src: PC_PDB_2019 0x1429f3690: fCombatChargingFlipThrowSpeed. One definition, two functions: its dynamic initializer 0x1429f3690 and its atexit
// destructor 0x142b7f290.
SettingT<GameSettingCollection> fCombatChargingFlipThrowSpeed("fCombatChargingFlipThrowSpeed", 750.0f);
}   // namespace f4m_142b7f290

// @f4 0x142b7f2d0
namespace f4m_142b7f2d0 {
// src: PC_PDB_2019 0x1429f3700: fCombatChargingGoCloseIfNotHittingDistance. One definition, two functions: its dynamic initializer 0x1429f3700 and its atexit
// destructor 0x142b7f2d0.
SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingDistance("fCombatChargingGoCloseIfNotHittingDistance", 400.0f);
}   // namespace f4m_142b7f2d0

// @f4 0x142b7f310
namespace f4m_142b7f310 {
// src: PC_PDB_2019 0x1429f3770: fCombatChargingGoCloseIfNotHittingTime. One definition, two functions: its dynamic initializer 0x1429f3770 and its atexit
// destructor 0x142b7f310.
SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingTime("fCombatChargingGoCloseIfNotHittingTime", 6.0f);
}   // namespace f4m_142b7f310

// @f4 0x142b7f350
namespace f4m_142b7f350 {
// src: PC_PDB_2019 0x1429f37e0: fCombatChargingGoalAngleFarMax. One definition, two functions: its dynamic initializer 0x1429f37e0 and its atexit
// destructor 0x142b7f350.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMax("fCombatChargingGoalAngleFarMax", 30.0f);
}   // namespace f4m_142b7f350

// @f4 0x142b7f390
namespace f4m_142b7f390 {
// src: PC_PDB_2019 0x1429f3850: fCombatChargingGoalAngleFarMaxDistance. One definition, two functions: its dynamic initializer 0x1429f3850 and its atexit
// destructor 0x142b7f390.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMaxDistance("fCombatChargingGoalAngleFarMaxDistance", 1024.0f);
}   // namespace f4m_142b7f390

// @f4 0x142b7f3d0
namespace f4m_142b7f3d0 {
// src: PC_PDB_2019 0x1429f38c0: fCombatChargingGoalAngleFarMin. One definition, two functions: its dynamic initializer 0x1429f38c0 and its atexit
// destructor 0x142b7f3d0.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMin("fCombatChargingGoalAngleFarMin", 10.0f);
}   // namespace f4m_142b7f3d0

// @f4 0x142b7f410
namespace f4m_142b7f410 {
// src: PC_PDB_2019 0x1429f3930: fCombatChargingGoalAngleFarMinDistance. One definition, two functions: its dynamic initializer 0x1429f3930 and its atexit
// destructor 0x142b7f410.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMinDistance("fCombatChargingGoalAngleFarMinDistance", 384.0f);
}   // namespace f4m_142b7f410

// @f4 0x142b7f450
namespace f4m_142b7f450 {
// src: PC_PDB_2019 0x1429f39a0: fCombatChargingGoalAngleNear. One definition, two functions: its dynamic initializer 0x1429f39a0 and its atexit
// destructor 0x142b7f450.
SettingT<GameSettingCollection> fCombatChargingGoalAngleNear("fCombatChargingGoalAngleNear", 180.0f);
}   // namespace f4m_142b7f450

// @f4 0x142b7f490
namespace f4m_142b7f490 {
// src: PC_PDB_2019 0x1429f3a10: fCombatChargingGoalCheckDistanceMax. One definition, two functions: its dynamic initializer 0x1429f3a10 and its atexit
// destructor 0x142b7f490.
SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMax("fCombatChargingGoalCheckDistanceMax", 512.0f);
}   // namespace f4m_142b7f490

// @f4 0x142b7f4d0
namespace f4m_142b7f4d0 {
// src: PC_PDB_2019 0x1429f3a80: fCombatChargingGoalCheckDistanceMin. One definition, two functions: its dynamic initializer 0x1429f3a80 and its atexit
// destructor 0x142b7f4d0.
SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMin("fCombatChargingGoalCheckDistanceMin", 256.0f);
}   // namespace f4m_142b7f4d0

// @f4 0x142b7f510
namespace f4m_142b7f510 {
// src: PC_PDB_2019 0x1429f3af0: fCombatChargingGoalCheckDistanceMult. One definition, two functions: its dynamic initializer 0x1429f3af0 and its atexit
// destructor 0x142b7f510.
SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMult("fCombatChargingGoalCheckDistanceMult", 0.75f);
}   // namespace f4m_142b7f510

// @f4 0x142b7f550
namespace f4m_142b7f550 {
// src: PC_PDB_2019 0x1429f3b60: fCombatChargingHealthLow. One definition, two functions: its dynamic initializer 0x1429f3b60 and its atexit
// destructor 0x142b7f550.
SettingT<GameSettingCollection> fCombatChargingHealthLow("fCombatChargingHealthLow", 0.5f);
}   // namespace f4m_142b7f550

// @f4 0x142b7f590
namespace f4m_142b7f590 {
// src: PC_PDB_2019 0x1429f3bd0: fCombatChargingLocationGridSize. One definition, two functions: its dynamic initializer 0x1429f3bd0 and its atexit
// destructor 0x142b7f590.
SettingT<GameSettingCollection> fCombatChargingLocationGridSize("fCombatChargingLocationGridSize", 32.0f);
}   // namespace f4m_142b7f590

// @f4 0x142b7f5d0
namespace f4m_142b7f5d0 {
// src: PC_PDB_2019 0x1429f3c40: fCombatChargingMaxTurnAngle. One definition, two functions: its dynamic initializer 0x1429f3c40 and its atexit
// destructor 0x142b7f5d0.
SettingT<GameSettingCollection> fCombatChargingMaxTurnAngle("fCombatChargingMaxTurnAngle", 45.0f);
}   // namespace f4m_142b7f5d0

// @f4 0x142b7f610
namespace f4m_142b7f610 {
// src: PC_PDB_2019 0x1429f3cb0: fCombatChargingMaxTurnAngleGoal. One definition, two functions: its dynamic initializer 0x1429f3cb0 and its atexit
// destructor 0x142b7f610.
SettingT<GameSettingCollection> fCombatChargingMaxTurnAngleGoal("fCombatChargingMaxTurnAngleGoal", 75.0f);
}   // namespace f4m_142b7f610

// @f4 0x142b7f650
namespace f4m_142b7f650 {
// src: PC_PDB_2019 0x1429f3d20: fCombatChargingNearDistance. One definition, two functions: its dynamic initializer 0x1429f3d20 and its atexit
// destructor 0x142b7f650.
SettingT<GameSettingCollection> fCombatChargingNearDistance("fCombatChargingNearDistance", 384.0f);
}   // namespace f4m_142b7f650

// @f4 0x142b7f690
namespace f4m_142b7f690 {
// src: PC_PDB_2019 0x1429f3d90: fCombatChargingProblematicTargetIgnoreSeconds. One definition, two functions: its dynamic initializer 0x1429f3d90 and its atexit
// destructor 0x142b7f690.
SettingT<GameSettingCollection> fCombatChargingProblematicTargetIgnoreSeconds("fCombatChargingProblematicTargetIgnoreSeconds", 5.0f);
}   // namespace f4m_142b7f690

// @f4 0x142b7f6d0
namespace f4m_142b7f6d0 {
// src: PC_PDB_2019 0x1429f3e00: fCombatChargingRelentDistancePadding. One definition, two functions: its dynamic initializer 0x1429f3e00 and its atexit
// destructor 0x142b7f6d0.
SettingT<GameSettingCollection> fCombatChargingRelentDistancePadding("fCombatChargingRelentDistancePadding", 50.0f);
}   // namespace f4m_142b7f6d0

// @f4 0x142b7f710
namespace f4m_142b7f710 {
// src: PC_PDB_2019 0x1429f3e70: fCombatChargingRelentTime. One definition, two functions: its dynamic initializer 0x1429f3e70 and its atexit
// destructor 0x142b7f710.
SettingT<GameSettingCollection> fCombatChargingRelentTime("fCombatChargingRelentTime", 5.0f);
}   // namespace f4m_142b7f710

// @f4 0x142b7f750
namespace f4m_142b7f750 {
// src: PC_PDB_2019 0x1429f3ee0: fCombatChargingResolveContactMaxXYErrorPerSecond. One definition, two functions: its dynamic initializer 0x1429f3ee0 and its atexit
// destructor 0x142b7f750.
SettingT<GameSettingCollection> fCombatChargingResolveContactMaxXYErrorPerSecond("fCombatChargingResolveContactMaxXYErrorPerSecond", 25.0f);
}   // namespace f4m_142b7f750

// @f4 0x142b7f790
namespace f4m_142b7f790 {
// src: PC_PDB_2019 0x1429f3f50: fCombatChargingResolveContactMinSampleTime. One definition, two functions: its dynamic initializer 0x1429f3f50 and its atexit
// destructor 0x142b7f790.
SettingT<GameSettingCollection> fCombatChargingResolveContactMinSampleTime("fCombatChargingResolveContactMinSampleTime", 0.25f);
}   // namespace f4m_142b7f790

// @f4 0x142b7f7d0
namespace f4m_142b7f7d0 {
// src: PC_PDB_2019 0x1429f3fc0: fCombatChargingRotateAngle. One definition, two functions: its dynamic initializer 0x1429f3fc0 and its atexit
// destructor 0x142b7f7d0.
SettingT<GameSettingCollection> fCombatChargingRotateAngle("fCombatChargingRotateAngle", 135.0f);
}   // namespace f4m_142b7f7d0

// @f4 0x142b7f810
namespace f4m_142b7f810 {
// src: PC_PDB_2019 0x1429f4030: fCombatChargingSideswipePosAngleSpread. One definition, two functions: its dynamic initializer 0x1429f4030 and its atexit
// destructor 0x142b7f810.
SettingT<GameSettingCollection> fCombatChargingSideswipePosAngleSpread("fCombatChargingSideswipePosAngleSpread", 15.0f);
}   // namespace f4m_142b7f810

// @f4 0x142b7f850
namespace f4m_142b7f850 {
// src: PC_PDB_2019 0x1429f40a0: fCombatChargingSideswipeRechargeRadius. One definition, two functions: its dynamic initializer 0x1429f40a0 and its atexit
// destructor 0x142b7f850.
SettingT<GameSettingCollection> fCombatChargingSideswipeRechargeRadius("fCombatChargingSideswipeRechargeRadius", 280.0f);
}   // namespace f4m_142b7f850

// @f4 0x142b7f890
namespace f4m_142b7f890 {
// src: PC_PDB_2019 0x1429f4110: fCombatChargingSideswipeRechargeTime. One definition, two functions: its dynamic initializer 0x1429f4110 and its atexit
// destructor 0x142b7f890.
SettingT<GameSettingCollection> fCombatChargingSideswipeRechargeTime("fCombatChargingSideswipeRechargeTime", 1.5f);
}   // namespace f4m_142b7f890

// @f4 0x142b7f8d0
namespace f4m_142b7f8d0 {
// src: PC_PDB_2019 0x1429f4180: fCombatChargingSideswipeRelentTime. One definition, two functions: its dynamic initializer 0x1429f4180 and its atexit
// destructor 0x142b7f8d0.
SettingT<GameSettingCollection> fCombatChargingSideswipeRelentTime("fCombatChargingSideswipeRelentTime", 2.0f);
}   // namespace f4m_142b7f8d0

// @f4 0x142b7f910
namespace f4m_142b7f910 {
// src: PC_PDB_2019 0x1429f41f0: fCombatChargingSprintAlwaysRange. One definition, two functions: its dynamic initializer 0x1429f41f0 and its atexit
// destructor 0x142b7f910.
SettingT<GameSettingCollection> fCombatChargingSprintAlwaysRange("fCombatChargingSprintAlwaysRange", 1200.0f);
}   // namespace f4m_142b7f910

// @f4 0x142b7f950
namespace f4m_142b7f950 {
// src: PC_PDB_2019 0x1429f4260: fCombatChargingSprintAwayDistance. One definition, two functions: its dynamic initializer 0x1429f4260 and its atexit
// destructor 0x142b7f950.
SettingT<GameSettingCollection> fCombatChargingSprintAwayDistance("fCombatChargingSprintAwayDistance", 300.0f);
}   // namespace f4m_142b7f950

// @f4 0x142b7f990
namespace f4m_142b7f990 {
// src: PC_PDB_2019 0x1429f42d0: fCombatChargingSprintGoalRadiusMult. One definition, two functions: its dynamic initializer 0x1429f42d0 and its atexit
// destructor 0x142b7f990.
SettingT<GameSettingCollection> fCombatChargingSprintGoalRadiusMult("fCombatChargingSprintGoalRadiusMult", 2.0f);
}   // namespace f4m_142b7f990

// @f4 0x142b7f9d0
namespace f4m_142b7f9d0 {
// src: PC_PDB_2019 0x1429f4340: fCombatChargingSprintSometimesRange. One definition, two functions: its dynamic initializer 0x1429f4340 and its atexit
// destructor 0x142b7f9d0.
SettingT<GameSettingCollection> fCombatChargingSprintSometimesRange("fCombatChargingSprintSometimesRange", 900.0f);
}   // namespace f4m_142b7f9d0

// @f4 0x142b7fa10
namespace f4m_142b7fa10 {
// src: PC_PDB_2019 0x1429f43b0: fCombatChargingStepDistanceMax. One definition, two functions: its dynamic initializer 0x1429f43b0 and its atexit
// destructor 0x142b7fa10.
SettingT<GameSettingCollection> fCombatChargingStepDistanceMax("fCombatChargingStepDistanceMax", 384.0f);
}   // namespace f4m_142b7fa10

// @f4 0x142b7fa50
namespace f4m_142b7fa50 {
// src: PC_PDB_2019 0x1429f4420: fCombatChargingStepDistanceMin. One definition, two functions: its dynamic initializer 0x1429f4420 and its atexit
// destructor 0x142b7fa50.
SettingT<GameSettingCollection> fCombatChargingStepDistanceMin("fCombatChargingStepDistanceMin", 96.0f);
}   // namespace f4m_142b7fa50

// @f4 0x142b7fa90
namespace f4m_142b7fa90 {
// src: PC_PDB_2019 0x1429f4490: fCombatChargingStepDistanceMult. One definition, two functions: its dynamic initializer 0x1429f4490 and its atexit
// destructor 0x142b7fa90.
SettingT<GameSettingCollection> fCombatChargingStepDistanceMult("fCombatChargingStepDistanceMult", 0.33f);
}   // namespace f4m_142b7fa90

// @f4 0x142b7fad0
namespace f4m_142b7fad0 {
// src: PC_PDB_2019 0x1429f4500: fCombatChargingTargetMovedRepathScale. One definition, two functions: its dynamic initializer 0x1429f4500 and its atexit
// destructor 0x142b7fad0.
SettingT<GameSettingCollection> fCombatChargingTargetMovedRepathScale("fCombatChargingTargetMovedRepathScale", 1.0f);
}   // namespace f4m_142b7fad0

// @f4 0x142b7fb10
namespace f4m_142b7fb10 {
// src: PC_PDB_2019 0x1429f4570: fCombatChargingWithdrawMinDistance. One definition, two functions: its dynamic initializer 0x1429f4570 and its atexit
// destructor 0x142b7fb10.
SettingT<GameSettingCollection> fCombatChargingWithdrawMinDistance("fCombatChargingWithdrawMinDistance", 128.0f);
}   // namespace f4m_142b7fb10

// @f4 0x142b7fb50
namespace f4m_142b7fb50 {
// src: PC_PDB_2019 0x1429f45e0: fCombatChargingWithdrawTurnCostMult. One definition, two functions: its dynamic initializer 0x1429f45e0 and its atexit
// destructor 0x142b7fb50.
SettingT<GameSettingCollection> fCombatChargingWithdrawTurnCostMult("fCombatChargingWithdrawTurnCostMult", 4.0f);
}   // namespace f4m_142b7fb50

// @f4 0x142b7fb90
namespace f4m_142b7fb90 {
// src: PC_PDB_2019 0x1429f4650: fCombatChargingWithdrawTurnTolerance. One definition, two functions: its dynamic initializer 0x1429f4650 and its atexit
// destructor 0x142b7fb90.
SettingT<GameSettingCollection> fCombatChargingWithdrawTurnTolerance("fCombatChargingWithdrawTurnTolerance", 30.0f);
}   // namespace f4m_142b7fb90

// @f4 0x142b7fbd0
namespace f4m_142b7fbd0 {
// src: PC_PDB_2019 0x1429f46c0: fCombatCheckRangedTargetInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f46c0 and its atexit
// destructor 0x142b7fbd0.
SettingT<GameSettingCollection> fCombatCheckRangedTargetInitialUpdateTime("fCombatCheckRangedTargetInitialUpdateTime", 0.25f);
}   // namespace f4m_142b7fbd0

// @f4 0x142b7fc10
namespace f4m_142b7fc10 {
// src: PC_PDB_2019 0x1429f4730: fCombatCheckRangedTargetLastSeenTime. One definition, two functions: its dynamic initializer 0x1429f4730 and its atexit
// destructor 0x142b7fc10.
SettingT<GameSettingCollection> fCombatCheckRangedTargetLastSeenTime("fCombatCheckRangedTargetLastSeenTime", 3.0f);
}   // namespace f4m_142b7fc10

// @f4 0x142b7fc50
namespace f4m_142b7fc50 {
// src: PC_PDB_2019 0x1429f47a0: fCombatCheckRangedTargetLostLOSDistance. One definition, two functions: its dynamic initializer 0x1429f47a0 and its atexit
// destructor 0x142b7fc50.
SettingT<GameSettingCollection> fCombatCheckRangedTargetLostLOSDistance("fCombatCheckRangedTargetLostLOSDistance", 512.0f);
}   // namespace f4m_142b7fc50

// @f4 0x142b7fc90
namespace f4m_142b7fc90 {
// src: PC_PDB_2019 0x1429f4810: fCombatCheckRangedTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429f4810 and its atexit
// destructor 0x142b7fc90.
SettingT<GameSettingCollection> fCombatCheckRangedTargetUpdateTime("fCombatCheckRangedTargetUpdateTime", 0.25f);
}   // namespace f4m_142b7fc90

// @f4 0x142b7fcd0
namespace f4m_142b7fcd0 {
// src: PC_PDB_2019 0x1429f4880: fCombatCircleAngleMax. One definition, two functions: its dynamic initializer 0x1429f4880 and its atexit
// destructor 0x142b7fcd0.
SettingT<GameSettingCollection> fCombatCircleAngleMax("fCombatCircleAngleMax", 90.0f);
}   // namespace f4m_142b7fcd0

// @f4 0x142b7fd10
namespace f4m_142b7fd10 {
// src: PC_PDB_2019 0x1429f48f0: fCombatCircleAngleMin. One definition, two functions: its dynamic initializer 0x1429f48f0 and its atexit
// destructor 0x142b7fd10.
SettingT<GameSettingCollection> fCombatCircleAngleMin("fCombatCircleAngleMin", 30.0f);
}   // namespace f4m_142b7fd10

// @f4 0x142b7fd50
namespace f4m_142b7fd50 {
// src: PC_PDB_2019 0x1429f4960: fCombatCircleAnglePlayerMult. One definition, two functions: its dynamic initializer 0x1429f4960 and its atexit
// destructor 0x142b7fd50.
SettingT<GameSettingCollection> fCombatCircleAnglePlayerMult("fCombatCircleAnglePlayerMult", 0.75f);
}   // namespace f4m_142b7fd50

// @f4 0x142b7fd90
namespace f4m_142b7fd90 {
// src: PC_PDB_2019 0x1429f49d0: fCombatCircleChanceMax. One definition, two functions: its dynamic initializer 0x1429f49d0 and its atexit
// destructor 0x142b7fd90.
SettingT<GameSettingCollection> fCombatCircleChanceMax("fCombatCircleChanceMax", 0.75f);
}   // namespace f4m_142b7fd90

// @f4 0x142b7fdd0
namespace f4m_142b7fdd0 {
// src: PC_PDB_2019 0x1429f4a40: fCombatCircleChanceMin. One definition, two functions: its dynamic initializer 0x1429f4a40 and its atexit
// destructor 0x142b7fdd0.
SettingT<GameSettingCollection> fCombatCircleChanceMin("fCombatCircleChanceMin", 0.0f);
}   // namespace f4m_142b7fdd0

// @f4 0x142b7fe10
namespace f4m_142b7fe10 {
// src: PC_PDB_2019 0x1429f4ab0: fCombatCircleDistanceMax. One definition, two functions: its dynamic initializer 0x1429f4ab0 and its atexit
// destructor 0x142b7fe10.
SettingT<GameSettingCollection> fCombatCircleDistanceMax("fCombatCircleDistanceMax", 1024.0f);
}   // namespace f4m_142b7fe10

// @f4 0x142b7fe50
namespace f4m_142b7fe50 {
// src: PC_PDB_2019 0x1429f4b20: fCombatCircleDistantChanceMax. One definition, two functions: its dynamic initializer 0x1429f4b20 and its atexit
// destructor 0x142b7fe50.
SettingT<GameSettingCollection> fCombatCircleDistantChanceMax("fCombatCircleDistantChanceMax", 0.75f);
}   // namespace f4m_142b7fe50

// @f4 0x142b7fe90
namespace f4m_142b7fe90 {
// src: PC_PDB_2019 0x1429f4b90: fCombatCircleDistantChanceMin. One definition, two functions: its dynamic initializer 0x1429f4b90 and its atexit
// destructor 0x142b7fe90.
SettingT<GameSettingCollection> fCombatCircleDistantChanceMin("fCombatCircleDistantChanceMin", 0.25f);
}   // namespace f4m_142b7fe90

// @f4 0x142b7fed0
namespace f4m_142b7fed0 {
// src: PC_PDB_2019 0x1429f4c00: fCombatCircleMinDistance. One definition, two functions: its dynamic initializer 0x1429f4c00 and its atexit
// destructor 0x142b7fed0.
SettingT<GameSettingCollection> fCombatCircleMinDistance("fCombatCircleMinDistance", 64.0f);
}   // namespace f4m_142b7fed0

// @f4 0x142b7ff10
namespace f4m_142b7ff10 {
// src: PC_PDB_2019 0x1429f4c70: fCombatCircleMinDistanceMult. One definition, two functions: its dynamic initializer 0x1429f4c70 and its atexit
// destructor 0x142b7ff10.
SettingT<GameSettingCollection> fCombatCircleMinDistanceMult("fCombatCircleMinDistanceMult", 0.5f);
}   // namespace f4m_142b7ff10

// @f4 0x142b7ff50
namespace f4m_142b7ff50 {
// src: PC_PDB_2019 0x1429f4ce0: fCombatCircleMinDistanceWidthMult. One definition, two functions: its dynamic initializer 0x1429f4ce0 and its atexit
// destructor 0x142b7ff50.
SettingT<GameSettingCollection> fCombatCircleMinDistanceWidthMult("fCombatCircleMinDistanceWidthMult", 1.0f);
}   // namespace f4m_142b7ff50

// @f4 0x142b7ff90
namespace f4m_142b7ff90 {
// src: PC_PDB_2019 0x1429f4d50: fCombatCircleMinMovementDistance. One definition, two functions: its dynamic initializer 0x1429f4d50 and its atexit
// destructor 0x142b7ff90.
SettingT<GameSettingCollection> fCombatCircleMinMovementDistance("fCombatCircleMinMovementDistance", 64.0f);
}   // namespace f4m_142b7ff90

// @f4 0x142b7ffd0
namespace f4m_142b7ffd0 {
// src: PC_PDB_2019 0x1429f4dc0: fCombatCircleViewConeAngle. One definition, two functions: its dynamic initializer 0x1429f4dc0 and its atexit
// destructor 0x142b7ffd0.
SettingT<GameSettingCollection> fCombatCircleViewConeAngle("fCombatCircleViewConeAngle", 150.0f);
}   // namespace f4m_142b7ffd0
