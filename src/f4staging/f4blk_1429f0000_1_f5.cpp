// src/f4staging/f4blk_1429f0000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429f1010
namespace f4m_1429f1010 {
// src: PC_PDB_2019 0x1429f1010: fCombatAvoidThreatCheckThreatTime. One definition, two functions: its dynamic initializer 0x1429f1010 and its atexit
// destructor 0x142b7dc90.
SettingT<GameSettingCollection> fCombatAvoidThreatCheckThreatTime("fCombatAvoidThreatCheckThreatTime", 0.25f);
}   // namespace f4m_1429f1010

// @f4 0x1429f1080
namespace f4m_1429f1080 {
// src: PC_PDB_2019 0x1429f1080: fCombatAvoidThreatCoverHideWaitTime. One definition, two functions: its dynamic initializer 0x1429f1080 and its atexit
// destructor 0x142b7dcd0.
SettingT<GameSettingCollection> fCombatAvoidThreatCoverHideWaitTime("fCombatAvoidThreatCoverHideWaitTime", 2.0f);
}   // namespace f4m_1429f1080

// @f4 0x1429f10f0
namespace f4m_1429f10f0 {
// src: PC_PDB_2019 0x1429f10f0: fCombatAvoidThreatCoverWaitTime. One definition, two functions: its dynamic initializer 0x1429f10f0 and its atexit
// destructor 0x142b7dd10.
SettingT<GameSettingCollection> fCombatAvoidThreatCoverWaitTime("fCombatAvoidThreatCoverWaitTime", 1.0f);
}   // namespace f4m_1429f10f0

// @f4 0x1429f1160
namespace f4m_1429f1160 {
// src: PC_PDB_2019 0x1429f1160: fCombatAvoidThreatDecelerationMult. One definition, two functions: its dynamic initializer 0x1429f1160 and its atexit
// destructor 0x142b7dd50.
SettingT<GameSettingCollection> fCombatAvoidThreatDecelerationMult("fCombatAvoidThreatDecelerationMult", 5.0f);
}   // namespace f4m_1429f1160

// @f4 0x1429f11d0
namespace f4m_1429f11d0 {
// src: PC_PDB_2019 0x1429f11d0: fCombatAvoidThreatGlanceTime. One definition, two functions: its dynamic initializer 0x1429f11d0 and its atexit
// destructor 0x142b7dd90.
SettingT<GameSettingCollection> fCombatAvoidThreatGlanceTime("fCombatAvoidThreatGlanceTime", 0.5f);
}   // namespace f4m_1429f11d0

// @f4 0x1429f1240
namespace f4m_1429f1240 {
// src: PC_PDB_2019 0x1429f1240: fCombatAvoidThreatPathingAnticipateTime. One definition, two functions: its dynamic initializer 0x1429f1240 and its atexit
// destructor 0x142b7ddd0.
SettingT<GameSettingCollection> fCombatAvoidThreatPathingAnticipateTime("fCombatAvoidThreatPathingAnticipateTime", 2.5f);
}   // namespace f4m_1429f1240

// @f4 0x1429f12b0
namespace f4m_1429f12b0 {
// src: PC_PDB_2019 0x1429f12b0: fCombatAvoidThreatPathingTargetDistance. One definition, two functions: its dynamic initializer 0x1429f12b0 and its atexit
// destructor 0x142b7de10.
SettingT<GameSettingCollection> fCombatAvoidThreatPathingTargetDistance("fCombatAvoidThreatPathingTargetDistance", 256.0f);
}   // namespace f4m_1429f12b0

// @f4 0x1429f1320
namespace f4m_1429f1320 {
// src: PC_PDB_2019 0x1429f1320: fCombatAvoidThreatSearchDistance. One definition, two functions: its dynamic initializer 0x1429f1320 and its atexit
// destructor 0x142b7de50.
SettingT<GameSettingCollection> fCombatAvoidThreatSearchDistance("fCombatAvoidThreatSearchDistance", 1536.0f);
}   // namespace f4m_1429f1320

// @f4 0x1429f1390
namespace f4m_1429f1390 {
// src: PC_PDB_2019 0x1429f1390: fCombatAvoidThreatSprintChance. One definition, two functions: its dynamic initializer 0x1429f1390 and its atexit
// destructor 0x142b7de90.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintChance("fCombatAvoidThreatSprintChance", 0.75f);
}   // namespace f4m_1429f1390

// @f4 0x1429f1400
namespace f4m_1429f1400 {
// src: PC_PDB_2019 0x1429f1400: fCombatAvoidThreatSprintHealthPercentage. One definition, two functions: its dynamic initializer 0x1429f1400 and its atexit
// destructor 0x142b7ded0.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintHealthPercentage("fCombatAvoidThreatSprintHealthPercentage", 1.0f);
}   // namespace f4m_1429f1400

// @f4 0x1429f1470
namespace f4m_1429f1470 {
// src: PC_PDB_2019 0x1429f1470: fCombatAvoidThreatSprintMinDistance. One definition, two functions: its dynamic initializer 0x1429f1470 and its atexit
// destructor 0x142b7df10.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintMinDistance("fCombatAvoidThreatSprintMinDistance", 384.0f);
}   // namespace f4m_1429f1470

// @f4 0x1429f14e0
namespace f4m_1429f14e0 {
// src: PC_PDB_2019 0x1429f14e0: fCombatAvoidThreatSprintStopDistance. One definition, two functions: its dynamic initializer 0x1429f14e0 and its atexit
// destructor 0x142b7df50.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintStopDistance("fCombatAvoidThreatSprintStopDistance", 256.0f);
}   // namespace f4m_1429f14e0

// @f4 0x1429f1550
namespace f4m_1429f1550 {
// src: PC_PDB_2019 0x1429f1550: fCombatAvoidThreatStraightPathBufferDistance. One definition, two functions: its dynamic initializer 0x1429f1550 and its atexit
// destructor 0x142b7df90.
SettingT<GameSettingCollection> fCombatAvoidThreatStraightPathBufferDistance("fCombatAvoidThreatStraightPathBufferDistance", 128.0f);
}   // namespace f4m_1429f1550

// @f4 0x1429f15c0
namespace f4m_1429f15c0 {
// src: PC_PDB_2019 0x1429f15c0: fCombatAvoidThreatStraightPathMinimumDistance. One definition, two functions: its dynamic initializer 0x1429f15c0 and its atexit
// destructor 0x142b7dfd0.
SettingT<GameSettingCollection> fCombatAvoidThreatStraightPathMinimumDistance("fCombatAvoidThreatStraightPathMinimumDistance", 32.0f);
}   // namespace f4m_1429f15c0

// @f4 0x1429f1630
namespace f4m_1429f1630 {
// src: PC_PDB_2019 0x1429f1630: fCombatAvoidThreatThreatScorePercentage. One definition, two functions: its dynamic initializer 0x1429f1630 and its atexit
// destructor 0x142b7e010.
SettingT<GameSettingCollection> fCombatAvoidThreatThreatScorePercentage("fCombatAvoidThreatThreatScorePercentage", 0.5f);
}   // namespace f4m_1429f1630

// @f4 0x1429f16a0
namespace f4m_1429f16a0 {
// src: PC_PDB_2019 0x1429f16a0: fCombatAvoidThreatWaitTime. One definition, two functions: its dynamic initializer 0x1429f16a0 and its atexit
// destructor 0x142b7e050.
SettingT<GameSettingCollection> fCombatAvoidThreatWaitTime("fCombatAvoidThreatWaitTime", 1.0f);
}   // namespace f4m_1429f16a0

// @f4 0x1429f1710
namespace f4m_1429f1710 {
// src: PC_PDB_2019 0x1429f1710: fCombatBackoffChance. One definition, two functions: its dynamic initializer 0x1429f1710 and its atexit
// destructor 0x142b7e090.
SettingT<GameSettingCollection> fCombatBackoffChance("fCombatBackoffChance", 0.25f);
}   // namespace f4m_1429f1710

// @f4 0x1429f1780
namespace f4m_1429f1780 {
// src: PC_PDB_2019 0x1429f1780: fCombatBackoffMinDistanceMult. One definition, two functions: its dynamic initializer 0x1429f1780 and its atexit
// destructor 0x142b7e0d0.
SettingT<GameSettingCollection> fCombatBackoffMinDistanceMult("fCombatBackoffMinDistanceMult", 0.75f);
}   // namespace f4m_1429f1780

// @f4 0x1429f17f0
namespace f4m_1429f17f0 {
// src: PC_PDB_2019 0x1429f17f0: fCombatBashChanceMax. One definition, two functions: its dynamic initializer 0x1429f17f0 and its atexit
// destructor 0x142b7e110.
SettingT<GameSettingCollection> fCombatBashChanceMax("fCombatBashChanceMax", 0.2f);
}   // namespace f4m_1429f17f0

// @f4 0x1429f1860
namespace f4m_1429f1860 {
// src: PC_PDB_2019 0x1429f1860: fCombatBashChanceMin. One definition, two functions: its dynamic initializer 0x1429f1860 and its atexit
// destructor 0x142b7e150.
SettingT<GameSettingCollection> fCombatBashChanceMin("fCombatBashChanceMin", 0.025f);
}   // namespace f4m_1429f1860

// @f4 0x1429f18d0
namespace f4m_1429f18d0 {
// src: PC_PDB_2019 0x1429f18d0: fCombatBashTargetBlockingMult. One definition, two functions: its dynamic initializer 0x1429f18d0 and its atexit
// destructor 0x142b7e190.
SettingT<GameSettingCollection> fCombatBashTargetBlockingMult("fCombatBashTargetBlockingMult", 0.0f);
}   // namespace f4m_1429f18d0

// @f4 0x1429f1940
namespace f4m_1429f1940 {
// src: PC_PDB_2019 0x1429f1940: fCombatBlockAttackChanceMax. One definition, two functions: its dynamic initializer 0x1429f1940 and its atexit
// destructor 0x142b7e1d0.
SettingT<GameSettingCollection> fCombatBlockAttackChanceMax("fCombatBlockAttackChanceMax", 1.0f);
}   // namespace f4m_1429f1940

// @f4 0x1429f19b0
namespace f4m_1429f19b0 {
// src: PC_PDB_2019 0x1429f19b0: fCombatBlockAttackChanceMin. One definition, two functions: its dynamic initializer 0x1429f19b0 and its atexit
// destructor 0x142b7e210.
SettingT<GameSettingCollection> fCombatBlockAttackChanceMin("fCombatBlockAttackChanceMin", 0.0f);
}   // namespace f4m_1429f19b0

// @f4 0x1429f1a20
namespace f4m_1429f1a20 {
// src: PC_PDB_2019 0x1429f1a20: fCombatBlockChanceMax. One definition, two functions: its dynamic initializer 0x1429f1a20 and its atexit
// destructor 0x142b7e250.
SettingT<GameSettingCollection> fCombatBlockChanceMax("fCombatBlockChanceMax", 0.0f);
}   // namespace f4m_1429f1a20

// @f4 0x1429f1a90
namespace f4m_1429f1a90 {
// src: PC_PDB_2019 0x1429f1a90: fCombatBlockChanceMin. One definition, two functions: its dynamic initializer 0x1429f1a90 and its atexit
// destructor 0x142b7e290.
SettingT<GameSettingCollection> fCombatBlockChanceMin("fCombatBlockChanceMin", 0.0f);
}   // namespace f4m_1429f1a90

// @f4 0x1429f1b00
namespace f4m_1429f1b00 {
// src: PC_PDB_2019 0x1429f1b00: fCombatBlockChanceWeaponMult. One definition, two functions: its dynamic initializer 0x1429f1b00 and its atexit
// destructor 0x142b7e2d0.
SettingT<GameSettingCollection> fCombatBlockChanceWeaponMult("fCombatBlockChanceWeaponMult", 0.25f);
}   // namespace f4m_1429f1b00

// @f4 0x1429f1b70
namespace f4m_1429f1b70 {
// src: PC_PDB_2019 0x1429f1b70: fCombatBlockMaxTargetRetreatVelocity. One definition, two functions: its dynamic initializer 0x1429f1b70 and its atexit
// destructor 0x142b7e310.
SettingT<GameSettingCollection> fCombatBlockMaxTargetRetreatVelocity("fCombatBlockMaxTargetRetreatVelocity", 128.0f);
}   // namespace f4m_1429f1b70

// @f4 0x1429f1be0
namespace f4m_1429f1be0 {
// src: PC_PDB_2019 0x1429f1be0: fCombatBlockStartDistanceMax. One definition, two functions: its dynamic initializer 0x1429f1be0 and its atexit
// destructor 0x142b7e350.
SettingT<GameSettingCollection> fCombatBlockStartDistanceMax("fCombatBlockStartDistanceMax", 192.0f);
}   // namespace f4m_1429f1be0

// @f4 0x1429f1c50
namespace f4m_1429f1c50 {
// src: PC_PDB_2019 0x1429f1c50: fCombatBlockStartDistanceMin. One definition, two functions: its dynamic initializer 0x1429f1c50 and its atexit
// destructor 0x142b7e390.
SettingT<GameSettingCollection> fCombatBlockStartDistanceMin("fCombatBlockStartDistanceMin", 32.0f);
}   // namespace f4m_1429f1c50

// @f4 0x1429f1cc0
namespace f4m_1429f1cc0 {
// src: PC_PDB_2019 0x1429f1cc0: fCombatBlockStopDistanceMax. One definition, two functions: its dynamic initializer 0x1429f1cc0 and its atexit
// destructor 0x142b7e3d0.
SettingT<GameSettingCollection> fCombatBlockStopDistanceMax("fCombatBlockStopDistanceMax", 384.0f);
}   // namespace f4m_1429f1cc0

// @f4 0x1429f1d30
namespace f4m_1429f1d30 {
// src: PC_PDB_2019 0x1429f1d30: fCombatBlockStopDistanceMin. One definition, two functions: its dynamic initializer 0x1429f1d30 and its atexit
// destructor 0x142b7e410.
SettingT<GameSettingCollection> fCombatBlockStopDistanceMin("fCombatBlockStopDistanceMin", 128.0f);
}   // namespace f4m_1429f1d30

// @f4 0x1429f1da0
namespace f4m_1429f1da0 {
// src: PC_PDB_2019 0x1429f1da0: fCombatBlockStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f1da0 and its atexit
// destructor 0x142b7e450.
SettingT<GameSettingCollection> fCombatBlockStrikeAngleMult("fCombatBlockStrikeAngleMult", 0.9f);
}   // namespace f4m_1429f1da0

// @f4 0x1429f1e10
namespace f4m_1429f1e10 {
// src: PC_PDB_2019 0x1429f1e10: fCombatBlockThreatChanceMax. One definition, two functions: its dynamic initializer 0x1429f1e10 and its atexit
// destructor 0x142b7e490.
SettingT<GameSettingCollection> fCombatBlockThreatChanceMax("fCombatBlockThreatChanceMax", 1.0f);
}   // namespace f4m_1429f1e10

// @f4 0x1429f1e80
namespace f4m_1429f1e80 {
// src: PC_PDB_2019 0x1429f1e80: fCombatBlockThreatChanceMin. One definition, two functions: its dynamic initializer 0x1429f1e80 and its atexit
// destructor 0x142b7e4d0.
SettingT<GameSettingCollection> fCombatBlockThreatChanceMin("fCombatBlockThreatChanceMin", 0.0f);
}   // namespace f4m_1429f1e80

// @f4 0x1429f1ef0
namespace f4m_1429f1ef0 {
// src: PC_PDB_2019 0x1429f1ef0: fCombatBlockThreatCooldownTimeMax. One definition, two functions: its dynamic initializer 0x1429f1ef0 and its atexit
// destructor 0x142b7e510.
SettingT<GameSettingCollection> fCombatBlockThreatCooldownTimeMax("fCombatBlockThreatCooldownTimeMax", 4.0f);
}   // namespace f4m_1429f1ef0

// @f4 0x1429f1f60
namespace f4m_1429f1f60 {
// src: PC_PDB_2019 0x1429f1f60: fCombatBlockThreatCooldownTimeMin. One definition, two functions: its dynamic initializer 0x1429f1f60 and its atexit
// destructor 0x142b7e550.
SettingT<GameSettingCollection> fCombatBlockThreatCooldownTimeMin("fCombatBlockThreatCooldownTimeMin", 2.0f);
}   // namespace f4m_1429f1f60

// @f4 0x1429f1fd0
namespace f4m_1429f1fd0 {
// src: PC_PDB_2019 0x1429f1fd0: fCombatBlockThreatUpdateTime. One definition, two functions: its dynamic initializer 0x1429f1fd0 and its atexit
// destructor 0x142b7e590.
SettingT<GameSettingCollection> fCombatBlockThreatUpdateTime("fCombatBlockThreatUpdateTime", 0.5f);
}   // namespace f4m_1429f1fd0
