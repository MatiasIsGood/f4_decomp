// src/f4staging/f4blk_1429f0000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429f0050
namespace f4m_1429f0050 {
// src: PC_PDB_2019 0x1429f0050: fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime. One definition, two functions: its dynamic initializer 0x1429f0050 and its atexit
// destructor 0x142b7d390.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime("fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime", 15.0f);
}   // namespace f4m_1429f0050

// @f4 0x1429f00c0
namespace f4m_1429f00c0 {
// src: PC_PDB_2019 0x1429f00c0: fCombatAreaStandardAttackedBufferDistance. One definition, two functions: its dynamic initializer 0x1429f00c0 and its atexit
// destructor 0x142b7d3d0.
SettingT<GameSettingCollection> fCombatAreaStandardAttackedBufferDistance("fCombatAreaStandardAttackedBufferDistance", 2048.0f);
}   // namespace f4m_1429f00c0

// @f4 0x1429f0130
namespace f4m_1429f0130 {
// src: PC_PDB_2019 0x1429f0130: fCombatAreaStandardAttackedTime. One definition, two functions: its dynamic initializer 0x1429f0130 and its atexit
// destructor 0x142b7d410.
SettingT<GameSettingCollection> fCombatAreaStandardAttackedTime("fCombatAreaStandardAttackedTime", 30.0f);
}   // namespace f4m_1429f0130

// @f4 0x1429f01a0
namespace f4m_1429f01a0 {
// src: PC_PDB_2019 0x1429f01a0: fCombatAreaStandardAttackedUpdateTime. One definition, two functions: its dynamic initializer 0x1429f01a0 and its atexit
// destructor 0x142b7d450.
SettingT<GameSettingCollection> fCombatAreaStandardAttackedUpdateTime("fCombatAreaStandardAttackedUpdateTime", 1.0f);
}   // namespace f4m_1429f01a0

// @f4 0x1429f0210
namespace f4m_1429f0210 {
// src: PC_PDB_2019 0x1429f0210: fCombatAreaStandardBufferDistance. One definition, two functions: its dynamic initializer 0x1429f0210 and its atexit
// destructor 0x142b7d490.
SettingT<GameSettingCollection> fCombatAreaStandardBufferDistance("fCombatAreaStandardBufferDistance", 512.0f);
}   // namespace f4m_1429f0210

// @f4 0x1429f0280
namespace f4m_1429f0280 {
// src: PC_PDB_2019 0x1429f0280: fCombatAreaStandardCheckViewConeDistanceMax. One definition, two functions: its dynamic initializer 0x1429f0280 and its atexit
// destructor 0x142b7d4d0.
SettingT<GameSettingCollection> fCombatAreaStandardCheckViewConeDistanceMax("fCombatAreaStandardCheckViewConeDistanceMax", 4096.0f);
}   // namespace f4m_1429f0280

// @f4 0x1429f02f0
namespace f4m_1429f02f0 {
// src: PC_PDB_2019 0x1429f02f0: fCombatAreaStandardCheckViewConeDistanceMin. One definition, two functions: its dynamic initializer 0x1429f02f0 and its atexit
// destructor 0x142b7d510.
SettingT<GameSettingCollection> fCombatAreaStandardCheckViewConeDistanceMin("fCombatAreaStandardCheckViewConeDistanceMin", 1024.0f);
}   // namespace f4m_1429f02f0

// @f4 0x1429f0360
namespace f4m_1429f0360 {
// src: PC_PDB_2019 0x1429f0360: fCombatAreaStandardFlyingRadiusMult. One definition, two functions: its dynamic initializer 0x1429f0360 and its atexit
// destructor 0x142b7d550.
SettingT<GameSettingCollection> fCombatAreaStandardFlyingRadiusMult("fCombatAreaStandardFlyingRadiusMult", 2.0f);
}   // namespace f4m_1429f0360

// @f4 0x1429f03d0
namespace f4m_1429f03d0 {
// src: PC_PDB_2019 0x1429f03d0: fCombatAreaStandardMinimumRadius. One definition, two functions: its dynamic initializer 0x1429f03d0 and its atexit
// destructor 0x142b7d590.
SettingT<GameSettingCollection> fCombatAreaStandardMinimumRadius("fCombatAreaStandardMinimumRadius", 4096.0f);
}   // namespace f4m_1429f03d0

// @f4 0x1429f0440
namespace f4m_1429f0440 {
// src: PC_PDB_2019 0x1429f0440: fCombatAreaStandardUpdateTime. One definition, two functions: its dynamic initializer 0x1429f0440 and its atexit
// destructor 0x142b7d5d0.
SettingT<GameSettingCollection> fCombatAreaStandardUpdateTime("fCombatAreaStandardUpdateTime", 0.5f);
}   // namespace f4m_1429f0440

// @f4 0x1429f04b0
namespace f4m_1429f04b0 {
// src: PC_PDB_2019 0x1429f04b0: fCombatAttackAllowedOverrunDistance. One definition, two functions: its dynamic initializer 0x1429f04b0 and its atexit
// destructor 0x142b7d610.
SettingT<GameSettingCollection> fCombatAttackAllowedOverrunDistance("fCombatAttackAllowedOverrunDistance", 128.0f);
}   // namespace f4m_1429f04b0

// @f4 0x1429f0520
namespace f4m_1429f0520 {
// src: PC_PDB_2019 0x1429f0520: fCombatAttackAnimationDrivenDelayTime. One definition, two functions: its dynamic initializer 0x1429f0520 and its atexit
// destructor 0x142b7d650.
SettingT<GameSettingCollection> fCombatAttackAnimationDrivenDelayTime("fCombatAttackAnimationDrivenDelayTime", 1.5f);
}   // namespace f4m_1429f0520

// @f4 0x1429f0590
namespace f4m_1429f0590 {
// src: PC_PDB_2019 0x1429f0590: fCombatAttackAnticipatedDistanceMin. One definition, two functions: its dynamic initializer 0x1429f0590 and its atexit
// destructor 0x142b7d690.
SettingT<GameSettingCollection> fCombatAttackAnticipatedDistanceMin("fCombatAttackAnticipatedDistanceMin", -64.0f);
}   // namespace f4m_1429f0590

// @f4 0x1429f0600
namespace f4m_1429f0600 {
// src: PC_PDB_2019 0x1429f0600: fCombatAttackChanceBlockingMultMax. One definition, two functions: its dynamic initializer 0x1429f0600 and its atexit
// destructor 0x142b7d6d0.
SettingT<GameSettingCollection> fCombatAttackChanceBlockingMultMax("fCombatAttackChanceBlockingMultMax", 0.67f);
}   // namespace f4m_1429f0600

// @f4 0x1429f0670
namespace f4m_1429f0670 {
// src: PC_PDB_2019 0x1429f0670: fCombatAttackChanceBlockingMultMin. One definition, two functions: its dynamic initializer 0x1429f0670 and its atexit
// destructor 0x142b7d710.
SettingT<GameSettingCollection> fCombatAttackChanceBlockingMultMin("fCombatAttackChanceBlockingMultMin", 0.2f);
}   // namespace f4m_1429f0670

// @f4 0x1429f06e0
namespace f4m_1429f06e0 {
// src: PC_PDB_2019 0x1429f06e0: fCombatAttackChanceBlockingSwingMult. One definition, two functions: its dynamic initializer 0x1429f06e0 and its atexit
// destructor 0x142b7d750.
SettingT<GameSettingCollection> fCombatAttackChanceBlockingSwingMult("fCombatAttackChanceBlockingSwingMult", 0.0f);
}   // namespace f4m_1429f06e0

// @f4 0x1429f0750
namespace f4m_1429f0750 {
// src: PC_PDB_2019 0x1429f0750: fCombatAttackChanceCrippledMultipleMult. One definition, two functions: its dynamic initializer 0x1429f0750 and its atexit
// destructor 0x142b7d790.
SettingT<GameSettingCollection> fCombatAttackChanceCrippledMultipleMult("fCombatAttackChanceCrippledMultipleMult", 0.125f);
}   // namespace f4m_1429f0750

// @f4 0x1429f07c0
namespace f4m_1429f07c0 {
// src: PC_PDB_2019 0x1429f07c0: fCombatAttackChanceCrippledSingleMult. One definition, two functions: its dynamic initializer 0x1429f07c0 and its atexit
// destructor 0x142b7d7d0.
SettingT<GameSettingCollection> fCombatAttackChanceCrippledSingleMult("fCombatAttackChanceCrippledSingleMult", 0.25f);
}   // namespace f4m_1429f07c0

// @f4 0x1429f0830
namespace f4m_1429f0830 {
// src: PC_PDB_2019 0x1429f0830: fCombatAttackChanceLastAttackBonus. One definition, two functions: its dynamic initializer 0x1429f0830 and its atexit
// destructor 0x142b7d810.
SettingT<GameSettingCollection> fCombatAttackChanceLastAttackBonus("fCombatAttackChanceLastAttackBonus", 1.5f);
}   // namespace f4m_1429f0830

// @f4 0x1429f08a0
namespace f4m_1429f08a0 {
// src: PC_PDB_2019 0x1429f08a0: fCombatAttackChanceLastAttackBonusTime. One definition, two functions: its dynamic initializer 0x1429f08a0 and its atexit
// destructor 0x142b7d850.
SettingT<GameSettingCollection> fCombatAttackChanceLastAttackBonusTime("fCombatAttackChanceLastAttackBonusTime", 5.0f);
}   // namespace f4m_1429f08a0

// @f4 0x1429f0910
namespace f4m_1429f0910 {
// src: PC_PDB_2019 0x1429f0910: fCombatAttackChanceMax. One definition, two functions: its dynamic initializer 0x1429f0910 and its atexit
// destructor 0x142b7d890.
SettingT<GameSettingCollection> fCombatAttackChanceMax("fCombatAttackChanceMax", 1.0f);
}   // namespace f4m_1429f0910

// @f4 0x1429f0980
namespace f4m_1429f0980 {
// src: PC_PDB_2019 0x1429f0980: fCombatAttackChanceMin. One definition, two functions: its dynamic initializer 0x1429f0980 and its atexit
// destructor 0x142b7d8d0.
SettingT<GameSettingCollection> fCombatAttackChanceMin("fCombatAttackChanceMin", 0.025f);
}   // namespace f4m_1429f0980

// @f4 0x1429f09f0
namespace f4m_1429f09f0 {
// src: PC_PDB_2019 0x1429f09f0: fCombatAttackCheckTargetRangeDistance. One definition, two functions: its dynamic initializer 0x1429f09f0 and its atexit
// destructor 0x142b7d910.
SettingT<GameSettingCollection> fCombatAttackCheckTargetRangeDistance("fCombatAttackCheckTargetRangeDistance", 512.0f);
}   // namespace f4m_1429f09f0

// @f4 0x1429f0a60
namespace f4m_1429f0a60 {
// src: PC_PDB_2019 0x1429f0a60: fCombatAttackDirectionalStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f0a60 and its atexit
// destructor 0x142b7d950.
SettingT<GameSettingCollection> fCombatAttackDirectionalStrikeAngleMult("fCombatAttackDirectionalStrikeAngleMult", 0.75f);
}   // namespace f4m_1429f0a60

// @f4 0x1429f0ad0
namespace f4m_1429f0ad0 {
// src: PC_PDB_2019 0x1429f0ad0: fCombatAttackMovingAttackDistance. One definition, two functions: its dynamic initializer 0x1429f0ad0 and its atexit
// destructor 0x142b7d990.
SettingT<GameSettingCollection> fCombatAttackMovingAttackDistance("fCombatAttackMovingAttackDistance", 32.0f);
}   // namespace f4m_1429f0ad0

// @f4 0x1429f0b40
namespace f4m_1429f0b40 {
// src: PC_PDB_2019 0x1429f0b40: fCombatAttackMovingAttackReachMult. One definition, two functions: its dynamic initializer 0x1429f0b40 and its atexit
// destructor 0x142b7d9d0.
SettingT<GameSettingCollection> fCombatAttackMovingAttackReachMult("fCombatAttackMovingAttackReachMult", 0.9f);
}   // namespace f4m_1429f0b40

// @f4 0x1429f0bb0
namespace f4m_1429f0bb0 {
// src: PC_PDB_2019 0x1429f0bb0: fCombatAttackMovingStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f0bb0 and its atexit
// destructor 0x142b7da10.
SettingT<GameSettingCollection> fCombatAttackMovingStrikeAngleMult("fCombatAttackMovingStrikeAngleMult", 1.5f);
}   // namespace f4m_1429f0bb0

// @f4 0x1429f0c20
namespace f4m_1429f0c20 {
// src: PC_PDB_2019 0x1429f0c20: fCombatAttackPlayerAnticipateMult. One definition, two functions: its dynamic initializer 0x1429f0c20 and its atexit
// destructor 0x142b7da50.
SettingT<GameSettingCollection> fCombatAttackPlayerAnticipateMult("fCombatAttackPlayerAnticipateMult", 0.5f);
}   // namespace f4m_1429f0c20

// @f4 0x1429f0c90
namespace f4m_1429f0c90 {
// src: PC_PDB_2019 0x1429f0c90: fCombatAttackStationaryAttackDistance. One definition, two functions: its dynamic initializer 0x1429f0c90 and its atexit
// destructor 0x142b7da90.
SettingT<GameSettingCollection> fCombatAttackStationaryAttackDistance("fCombatAttackStationaryAttackDistance", 5.0f);
}   // namespace f4m_1429f0c90

// @f4 0x1429f0d00
namespace f4m_1429f0d00 {
// src: PC_PDB_2019 0x1429f0d00: fCombatAttackStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f0d00 and its atexit
// destructor 0x142b7dad0.
SettingT<GameSettingCollection> fCombatAttackStrikeAngleMult("fCombatAttackStrikeAngleMult", 0.67f);
}   // namespace f4m_1429f0d00

// @f4 0x1429f0d70
namespace f4m_1429f0d70 {
// src: PC_PDB_2019 0x1429f0d70: fCombatAttackWhenIncapacitatedTimeLimit. One definition, two functions: its dynamic initializer 0x1429f0d70 and its atexit
// destructor 0x142b7db10.
SettingT<GameSettingCollection> fCombatAttackWhenIncapacitatedTimeLimit("fCombatAttackWhenIncapacitatedTimeLimit", 1.0f);
}   // namespace f4m_1429f0d70

// @f4 0x1429f0de0
namespace f4m_1429f0de0 {
// src: PC_PDB_2019 0x1429f0de0: fCombatAvoidThreatAccelerationMult. One definition, two functions: its dynamic initializer 0x1429f0de0 and its atexit
// destructor 0x142b7db50.
SettingT<GameSettingCollection> fCombatAvoidThreatAccelerationMult("fCombatAvoidThreatAccelerationMult", 5.0f);
}   // namespace f4m_1429f0de0

// @f4 0x1429f0e50
namespace f4m_1429f0e50 {
// src: PC_PDB_2019 0x1429f0e50: fCombatAvoidThreatCalculateThreatScoreTime. One definition, two functions: its dynamic initializer 0x1429f0e50 and its atexit
// destructor 0x142b7db90.
SettingT<GameSettingCollection> fCombatAvoidThreatCalculateThreatScoreTime("fCombatAvoidThreatCalculateThreatScoreTime", 2.0f);
}   // namespace f4m_1429f0e50

// @f4 0x1429f0ec0
namespace f4m_1429f0ec0 {
// src: PC_PDB_2019 0x1429f0ec0: fCombatAvoidThreatChanceMax. One definition, two functions: its dynamic initializer 0x1429f0ec0 and its atexit
// destructor 0x142b7dbd0.
SettingT<GameSettingCollection> fCombatAvoidThreatChanceMax("fCombatAvoidThreatChanceMax", 1.0f);
}   // namespace f4m_1429f0ec0

// @f4 0x1429f0f30
namespace f4m_1429f0f30 {
// src: PC_PDB_2019 0x1429f0f30: fCombatAvoidThreatChanceMin. One definition, two functions: its dynamic initializer 0x1429f0f30 and its atexit
// destructor 0x142b7dc10.
SettingT<GameSettingCollection> fCombatAvoidThreatChanceMin("fCombatAvoidThreatChanceMin", 0.0f);
}   // namespace f4m_1429f0f30

// @f4 0x1429f0fa0
namespace f4m_1429f0fa0 {
// src: PC_PDB_2019 0x1429f0fa0: fCombatAvoidThreatCheckThreatInitialTime. One definition, two functions: its dynamic initializer 0x1429f0fa0 and its atexit
// destructor 0x142b7dc50.
SettingT<GameSettingCollection> fCombatAvoidThreatCheckThreatInitialTime("fCombatAvoidThreatCheckThreatInitialTime", 1.0f);
}   // namespace f4m_1429f0fa0
