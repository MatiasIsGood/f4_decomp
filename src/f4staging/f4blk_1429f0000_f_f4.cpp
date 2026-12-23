// src/f4staging/f4blk_1429f0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ff010
namespace f4m_1429ff010 {
// src: PC_PDB_2019 0x1429ff010: fCombatFlankingDistanceMin. One definition, two functions: its dynamic initializer 0x1429ff010 and its atexit
// destructor 0x142b85c90.
SettingT<GameSettingCollection> fCombatFlankingDistanceMin("fCombatFlankingDistanceMin", 64.0f);
}   // namespace f4m_1429ff010

// @f4 0x1429ff080
namespace f4m_1429ff080 {
// src: PC_PDB_2019 0x1429ff080: fCombatFlankingDistractChanceMax. One definition, two functions: its dynamic initializer 0x1429ff080 and its atexit
// destructor 0x142b85cd0.
SettingT<GameSettingCollection> fCombatFlankingDistractChanceMax("fCombatFlankingDistractChanceMax", 1.0f);
}   // namespace f4m_1429ff080

// @f4 0x1429ff1d0
namespace f4m_1429ff1d0 {
// src: PC_PDB_2019 0x1429ff1d0: fCombatFlankingDistractDistanceMin. One definition, two functions: its dynamic initializer 0x1429ff1d0 and its atexit
// destructor 0x142b85d90.
SettingT<GameSettingCollection> fCombatFlankingDistractDistanceMin("fCombatFlankingDistractDistanceMin", 64.0f);
}   // namespace f4m_1429ff1d0

// @f4 0x1429ff240
namespace f4m_1429ff240 {
// src: PC_PDB_2019 0x1429ff240: fCombatFlankingDistractSwitchDirectionChance. One definition, two functions: its dynamic initializer 0x1429ff240 and its atexit
// destructor 0x142b85dd0.
SettingT<GameSettingCollection> fCombatFlankingDistractSwitchDirectionChance("fCombatFlankingDistractSwitchDirectionChance", 0.5f);
}   // namespace f4m_1429ff240

// @f4 0x1429ff2b0
namespace f4m_1429ff2b0 {
// src: PC_PDB_2019 0x1429ff2b0: fCombatFlankingDistractTargetLifeTimeMax. One definition, two functions: its dynamic initializer 0x1429ff2b0 and its atexit
// destructor 0x142b85e10.
SettingT<GameSettingCollection> fCombatFlankingDistractTargetLifeTimeMax("fCombatFlankingDistractTargetLifeTimeMax", 20.0f);
}   // namespace f4m_1429ff2b0

// @f4 0x1429ff320
namespace f4m_1429ff320 {
// src: PC_PDB_2019 0x1429ff320: fCombatFlankingDistractTargetLifeTimeMin. One definition, two functions: its dynamic initializer 0x1429ff320 and its atexit
// destructor 0x142b85e50.
SettingT<GameSettingCollection> fCombatFlankingDistractTargetLifeTimeMin("fCombatFlankingDistractTargetLifeTimeMin", 4.0f);
}   // namespace f4m_1429ff320

// @f4 0x1429ff390
namespace f4m_1429ff390 {
// src: PC_PDB_2019 0x1429ff390: fCombatFlankingDistractUpdateDistance. One definition, two functions: its dynamic initializer 0x1429ff390 and its atexit
// destructor 0x142b85e90.
SettingT<GameSettingCollection> fCombatFlankingDistractUpdateDistance("fCombatFlankingDistractUpdateDistance", 256.0f);
}   // namespace f4m_1429ff390

// @f4 0x1429ff400
namespace f4m_1429ff400 {
// src: PC_PDB_2019 0x1429ff400: fCombatFlankingDistractUpdateTime. One definition, two functions: its dynamic initializer 0x1429ff400 and its atexit
// destructor 0x142b85ed0.
SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTime("fCombatFlankingDistractUpdateTime", 0.5f);
}   // namespace f4m_1429ff400

// @f4 0x1429ff470
namespace f4m_1429ff470 {
// src: PC_PDB_2019 0x1429ff470: fCombatFlankingDistractUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429ff470 and its atexit
// destructor 0x142b85f10.
SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTimeMax("fCombatFlankingDistractUpdateTimeMax", 5.0f);
}   // namespace f4m_1429ff470

// @f4 0x1429ff4e0
namespace f4m_1429ff4e0 {
// src: PC_PDB_2019 0x1429ff4e0: fCombatFlankingGoalAngleFarMax. One definition, two functions: its dynamic initializer 0x1429ff4e0 and its atexit
// destructor 0x142b85f50.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMax("fCombatFlankingGoalAngleFarMax", 30.0f);
}   // namespace f4m_1429ff4e0

// @f4 0x1429ff550
namespace f4m_1429ff550 {
// src: PC_PDB_2019 0x1429ff550: fCombatFlankingGoalAngleFarMaxDistance. One definition, two functions: its dynamic initializer 0x1429ff550 and its atexit
// destructor 0x142b85f90.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMaxDistance("fCombatFlankingGoalAngleFarMaxDistance", 1024.0f);
}   // namespace f4m_1429ff550

// @f4 0x1429ff5c0
namespace f4m_1429ff5c0 {
// src: PC_PDB_2019 0x1429ff5c0: fCombatFlankingGoalAngleFarMin. One definition, two functions: its dynamic initializer 0x1429ff5c0 and its atexit
// destructor 0x142b85fd0.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMin("fCombatFlankingGoalAngleFarMin", 10.0f);
}   // namespace f4m_1429ff5c0

// @f4 0x1429ff630
namespace f4m_1429ff630 {
// src: PC_PDB_2019 0x1429ff630: fCombatFlankingGoalAngleFarMinDistance. One definition, two functions: its dynamic initializer 0x1429ff630 and its atexit
// destructor 0x142b86010.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMinDistance("fCombatFlankingGoalAngleFarMinDistance", 384.0f);
}   // namespace f4m_1429ff630

// @f4 0x1429ff6a0
namespace f4m_1429ff6a0 {
// src: PC_PDB_2019 0x1429ff6a0: fCombatFlankingGoalAngleNear. One definition, two functions: its dynamic initializer 0x1429ff6a0 and its atexit
// destructor 0x142b86050.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleNear("fCombatFlankingGoalAngleNear", 180.0f);
}   // namespace f4m_1429ff6a0

// @f4 0x1429ff710
namespace f4m_1429ff710 {
// src: PC_PDB_2019 0x1429ff710: fCombatFlankingGoalCheckDistanceMax. One definition, two functions: its dynamic initializer 0x1429ff710 and its atexit
// destructor 0x142b86090.
SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMax("fCombatFlankingGoalCheckDistanceMax", 512.0f);
}   // namespace f4m_1429ff710

// @f4 0x1429ff780
namespace f4m_1429ff780 {
// src: PC_PDB_2019 0x1429ff780: fCombatFlankingGoalCheckDistanceMin. One definition, two functions: its dynamic initializer 0x1429ff780 and its atexit
// destructor 0x142b860d0.
SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMin("fCombatFlankingGoalCheckDistanceMin", 256.0f);
}   // namespace f4m_1429ff780

// @f4 0x1429ff7f0
namespace f4m_1429ff7f0 {
// src: PC_PDB_2019 0x1429ff7f0: fCombatFlankingGoalCheckDistanceMult. One definition, two functions: its dynamic initializer 0x1429ff7f0 and its atexit
// destructor 0x142b86110.
SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMult("fCombatFlankingGoalCheckDistanceMult", 0.75f);
}   // namespace f4m_1429ff7f0

// @f4 0x1429ff860
namespace f4m_1429ff860 {
// src: PC_PDB_2019 0x1429ff860: fCombatFlankingLocationGridSize. One definition, two functions: its dynamic initializer 0x1429ff860 and its atexit
// destructor 0x142b86150.
SettingT<GameSettingCollection> fCombatFlankingLocationGridSize("fCombatFlankingLocationGridSize", 32.0f);
}   // namespace f4m_1429ff860

// @f4 0x1429ff8d0
namespace f4m_1429ff8d0 {
// src: PC_PDB_2019 0x1429ff8d0: fCombatFlankingMaxTurnAngleGoal. One definition, two functions: its dynamic initializer 0x1429ff8d0 and its atexit
// destructor 0x142b86190.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleGoal("fCombatFlankingMaxTurnAngleGoal", 75.0f);
}   // namespace f4m_1429ff8d0

// @f4 0x1429ff940
namespace f4m_1429ff940 {
// src: PC_PDB_2019 0x1429ff940: fCombatFlankingMaxTurnAngleMax. One definition, two functions: its dynamic initializer 0x1429ff940 and its atexit
// destructor 0x142b861d0.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleMax("fCombatFlankingMaxTurnAngleMax", 60.0f);
}   // namespace f4m_1429ff940

// @f4 0x1429ff9b0
namespace f4m_1429ff9b0 {
// src: PC_PDB_2019 0x1429ff9b0: fCombatFlankingMaxTurnAngleMin. One definition, two functions: its dynamic initializer 0x1429ff9b0 and its atexit
// destructor 0x142b86210.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleMin("fCombatFlankingMaxTurnAngleMin", 45.0f);
}   // namespace f4m_1429ff9b0

// @f4 0x1429ffa20
namespace f4m_1429ffa20 {
// src: PC_PDB_2019 0x1429ffa20: fCombatFlankingMaxTurnAngleRange. One definition, two functions: its dynamic initializer 0x1429ffa20 and its atexit
// destructor 0x142b86250.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleRange("fCombatFlankingMaxTurnAngleRange", 180.0f);
}   // namespace f4m_1429ffa20

// @f4 0x1429ffa90
namespace f4m_1429ffa90 {
// src: PC_PDB_2019 0x1429ffa90: fCombatFlankingMaxTurnAngleStart. One definition, two functions: its dynamic initializer 0x1429ffa90 and its atexit
// destructor 0x142b86290.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleStart("fCombatFlankingMaxTurnAngleStart", 15.0f);
}   // namespace f4m_1429ffa90

// @f4 0x1429ffb00
namespace f4m_1429ffb00 {
// src: PC_PDB_2019 0x1429ffb00: fCombatFlankingNearDistance. One definition, two functions: its dynamic initializer 0x1429ffb00 and its atexit
// destructor 0x142b862d0.
SettingT<GameSettingCollection> fCombatFlankingNearDistance("fCombatFlankingNearDistance", 384.0f);
}   // namespace f4m_1429ffb00

// @f4 0x1429ffb70
namespace f4m_1429ffb70 {
// src: PC_PDB_2019 0x1429ffb70: fCombatFlankingRotateAngle. One definition, two functions: its dynamic initializer 0x1429ffb70 and its atexit
// destructor 0x142b86310.
SettingT<GameSettingCollection> fCombatFlankingRotateAngle("fCombatFlankingRotateAngle", 135.0f);
}   // namespace f4m_1429ffb70

// @f4 0x1429ffbe0
namespace f4m_1429ffbe0 {
// src: PC_PDB_2019 0x1429ffbe0: fCombatFlankingStalkRange. One definition, two functions: its dynamic initializer 0x1429ffbe0 and its atexit
// destructor 0x142b86350.
SettingT<GameSettingCollection> fCombatFlankingStalkRange("fCombatFlankingStalkRange", 256.0f);
}   // namespace f4m_1429ffbe0

// @f4 0x1429ffc50
namespace f4m_1429ffc50 {
// src: PC_PDB_2019 0x1429ffc50: fCombatFlankingStalkTimeMax. One definition, two functions: its dynamic initializer 0x1429ffc50 and its atexit
// destructor 0x142b86390.
SettingT<GameSettingCollection> fCombatFlankingStalkTimeMax("fCombatFlankingStalkTimeMax", 10.0f);
}   // namespace f4m_1429ffc50

// @f4 0x1429ffcc0
namespace f4m_1429ffcc0 {
// src: PC_PDB_2019 0x1429ffcc0: fCombatFlankingStalkTimeMin. One definition, two functions: its dynamic initializer 0x1429ffcc0 and its atexit
// destructor 0x142b863d0.
SettingT<GameSettingCollection> fCombatFlankingStalkTimeMin("fCombatFlankingStalkTimeMin", 0.01f);
}   // namespace f4m_1429ffcc0

// @f4 0x1429ffd30
namespace f4m_1429ffd30 {
// src: PC_PDB_2019 0x1429ffd30: fCombatFlankingStepDistanceGoalMultMax. One definition, two functions: its dynamic initializer 0x1429ffd30 and its atexit
// destructor 0x142b86410.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceGoalMultMax("fCombatFlankingStepDistanceGoalMultMax", 0.25f);
}   // namespace f4m_1429ffd30

// @f4 0x1429ffe10
namespace f4m_1429ffe10 {
// src: PC_PDB_2019 0x1429ffe10: fCombatFlankingStepDistanceMax. One definition, two functions: its dynamic initializer 0x1429ffe10 and its atexit
// destructor 0x142b86490.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceMax("fCombatFlankingStepDistanceMax", 384.0f);
}   // namespace f4m_1429ffe10

// @f4 0x1429ffe80
namespace f4m_1429ffe80 {
// src: PC_PDB_2019 0x1429ffe80: fCombatFlankingStepDistanceMin. One definition, two functions: its dynamic initializer 0x1429ffe80 and its atexit
// destructor 0x142b864d0.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceMin("fCombatFlankingStepDistanceMin", 96.0f);
}   // namespace f4m_1429ffe80

// @f4 0x1429ffef0
namespace f4m_1429ffef0 {
// src: PC_PDB_2019 0x1429ffef0: fCombatFlankingStepDistanceMult. One definition, two functions: its dynamic initializer 0x1429ffef0 and its atexit
// destructor 0x142b86510.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceMult("fCombatFlankingStepDistanceMult", 0.33f);
}   // namespace f4m_1429ffef0

// @f4 0x1429fff60
namespace f4m_1429fff60 {
// src: PC_PDB_2019 0x1429fff60: fCombatFlankingVarianceMax. One definition, two functions: its dynamic initializer 0x1429fff60 and its atexit
// destructor 0x142b86550.
SettingT<GameSettingCollection> fCombatFlankingVarianceMax("fCombatFlankingVarianceMax", 0.5f);
}   // namespace f4m_1429fff60

// @f4 0x1429fffd0
namespace f4m_1429fffd0 {
// src: PC_PDB_2019 0x1429fffd0: fCombatFlankingVarianceMin. One definition, two functions: its dynamic initializer 0x1429fffd0 and its atexit
// destructor 0x142b86590.
SettingT<GameSettingCollection> fCombatFlankingVarianceMin("fCombatFlankingVarianceMin", 0.0f);
}   // namespace f4m_1429fffd0
