// src/f4staging/f4blk_142a00000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a01000
namespace f4m_142a01000 {
// src: PC_PDB_2019 0x142a01000: fCombatFollowTargetMatchStanceDistanceMin. One definition, two functions: its dynamic initializer 0x142a01000 and its atexit
// destructor 0x142b86ed0.
SettingT<GameSettingCollection> fCombatFollowTargetMatchStanceDistanceMin("fCombatFollowTargetMatchStanceDistanceMin", 128.0f);
}   // namespace f4m_142a01000

// @f4 0x142a01070
namespace f4m_142a01070 {
// src: PC_PDB_2019 0x142a01070: fCombatFollowTargetMinDistanceMult. One definition, two functions: its dynamic initializer 0x142a01070 and its atexit
// destructor 0x142b86f10.
SettingT<GameSettingCollection> fCombatFollowTargetMinDistanceMult("fCombatFollowTargetMinDistanceMult", 0.5f);
}   // namespace f4m_142a01070

// @f4 0x142a010e0
namespace f4m_142a010e0 {
// src: PC_PDB_2019 0x142a010e0: fCombatFollowTargetRetryTime. One definition, two functions: its dynamic initializer 0x142a010e0 and its atexit
// destructor 0x142b86f50.
SettingT<GameSettingCollection> fCombatFollowTargetRetryTime("fCombatFollowTargetRetryTime", 3.0f);
}   // namespace f4m_142a010e0

// @f4 0x142a01150
namespace f4m_142a01150 {
// src: PC_PDB_2019 0x142a01150: fCombatFollowTargetStationaryDistanceOffset. One definition, two functions: its dynamic initializer 0x142a01150 and its atexit
// destructor 0x142b86f90.
SettingT<GameSettingCollection> fCombatFollowTargetStationaryDistanceOffset("fCombatFollowTargetStationaryDistanceOffset", 192.0f);
}   // namespace f4m_142a01150

// @f4 0x142a011c0
namespace f4m_142a011c0 {
// src: PC_PDB_2019 0x142a011c0: fCombatFollowTargetStationarySpeedThreshold. One definition, two functions: its dynamic initializer 0x142a011c0 and its atexit
// destructor 0x142b86fd0.
SettingT<GameSettingCollection> fCombatFollowTargetStationarySpeedThreshold("fCombatFollowTargetStationarySpeedThreshold", 64.0f);
}   // namespace f4m_142a011c0

// @f4 0x142a01230
namespace f4m_142a01230 {
// src: PC_PDB_2019 0x142a01230: fCombatFollowTargetUpdateTime. One definition, two functions: its dynamic initializer 0x142a01230 and its atexit
// destructor 0x142b87010.
SettingT<GameSettingCollection> fCombatFollowTargetUpdateTime("fCombatFollowTargetUpdateTime", 0.1f);
}   // namespace f4m_142a01230

// @f4 0x142a012a0
namespace f4m_142a012a0 {
// src: PC_PDB_2019 0x142a012a0: fCombatGroundAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a012a0 and its atexit
// destructor 0x142b87050.
SettingT<GameSettingCollection> fCombatGroundAttackChanceMax("fCombatGroundAttackChanceMax", 1.0f);
}   // namespace f4m_142a012a0

// @f4 0x142a01310
namespace f4m_142a01310 {
// src: PC_PDB_2019 0x142a01310: fCombatGroundAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a01310 and its atexit
// destructor 0x142b87090.
SettingT<GameSettingCollection> fCombatGroundAttackChanceMin("fCombatGroundAttackChanceMin", 0.0f);
}   // namespace f4m_142a01310

// @f4 0x142a01380
namespace f4m_142a01380 {
// src: PC_PDB_2019 0x142a01380: fCombatGroundAttackTimeMax. One definition, two functions: its dynamic initializer 0x142a01380 and its atexit
// destructor 0x142b870d0.
SettingT<GameSettingCollection> fCombatGroundAttackTimeMax("fCombatGroundAttackTimeMax", 15.0f);
}   // namespace f4m_142a01380

// @f4 0x142a013f0
namespace f4m_142a013f0 {
// src: PC_PDB_2019 0x142a013f0: fCombatGroundAttackTimeMin. One definition, two functions: its dynamic initializer 0x142a013f0 and its atexit
// destructor 0x142b87110.
SettingT<GameSettingCollection> fCombatGroundAttackTimeMin("fCombatGroundAttackTimeMin", 7.5f);
}   // namespace f4m_142a013f0

// @f4 0x142a01460
namespace f4m_142a01460 {
// src: PC_PDB_2019 0x142a01460: fCombatGroupMemberKilledCommentDistance. One definition, two functions: its dynamic initializer 0x142a01460 and its atexit
// destructor 0x142b87150.
SettingT<GameSettingCollection> fCombatGroupMemberKilledCommentDistance("fCombatGroupMemberKilledCommentDistance", 1024.0f);
}   // namespace f4m_142a01460

// @f4 0x142a014d0
namespace f4m_142a014d0 {
// src: PC_PDB_2019 0x142a014d0: fCombatGroupMemberKilledGlanceDistance. One definition, two functions: its dynamic initializer 0x142a014d0 and its atexit
// destructor 0x142b87190.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceDistance("fCombatGroupMemberKilledGlanceDistance", 256.0f);
}   // namespace f4m_142a014d0

// @f4 0x142a01540
namespace f4m_142a01540 {
// src: PC_PDB_2019 0x142a01540: fCombatGroupMemberKilledGlanceStartTimeMax. One definition, two functions: its dynamic initializer 0x142a01540 and its atexit
// destructor 0x142b871d0.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceStartTimeMax("fCombatGroupMemberKilledGlanceStartTimeMax", 0.33f);
}   // namespace f4m_142a01540

// @f4 0x142a015b0
namespace f4m_142a015b0 {
// src: PC_PDB_2019 0x142a015b0: fCombatGroupMemberKilledGlanceStartTimeMin. One definition, two functions: its dynamic initializer 0x142a015b0 and its atexit
// destructor 0x142b87210.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceStartTimeMin("fCombatGroupMemberKilledGlanceStartTimeMin", 0.0f);
}   // namespace f4m_142a015b0

// @f4 0x142a01690
namespace f4m_142a01690 {
// src: PC_PDB_2019 0x142a01690: fCombatGroupMemberKilledGlanceTimeMin. One definition, two functions: its dynamic initializer 0x142a01690 and its atexit
// destructor 0x142b87290.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceTimeMin("fCombatGroupMemberKilledGlanceTimeMin", 0.33f);
}   // namespace f4m_142a01690

// @f4 0x142a01700
namespace f4m_142a01700 {
// src: PC_PDB_2019 0x142a01700: fCombatGroupOffensiveMultMin. One definition, two functions: its dynamic initializer 0x142a01700 and its atexit
// destructor 0x142b872d0.
SettingT<GameSettingCollection> fCombatGroupOffensiveMultMin("fCombatGroupOffensiveMultMin", 0.0f);
}   // namespace f4m_142a01700

// @f4 0x142a01770
namespace f4m_142a01770 {
// src: PC_PDB_2019 0x142a01770: fCombatGroupOffensiveMultMinimumAngle. One definition, two functions: its dynamic initializer 0x142a01770 and its atexit
// destructor 0x142b87310.
SettingT<GameSettingCollection> fCombatGroupOffensiveMultMinimumAngle("fCombatGroupOffensiveMultMinimumAngle", 20.0f);
}   // namespace f4m_142a01770

// @f4 0x142a017e0
namespace f4m_142a017e0 {
// src: PC_PDB_2019 0x142a017e0: fCombatGroupUpdateInitialTime. One definition, two functions: its dynamic initializer 0x142a017e0 and its atexit
// destructor 0x142b87350.
SettingT<GameSettingCollection> fCombatGroupUpdateInitialTime("fCombatGroupUpdateInitialTime", 0.5f);
}   // namespace f4m_142a017e0

// @f4 0x142a01850
namespace f4m_142a01850 {
// src: PC_PDB_2019 0x142a01850: fCombatGroupUpdateTime. One definition, two functions: its dynamic initializer 0x142a01850 and its atexit
// destructor 0x142b87390.
SettingT<GameSettingCollection> fCombatGroupUpdateTime("fCombatGroupUpdateTime", 1.0f);
}   // namespace f4m_142a01850

// @f4 0x142a018c0
namespace f4m_142a018c0 {
// src: PC_PDB_2019 0x142a018c0: fCombatHideAttackedTimeThreshold. One definition, two functions: its dynamic initializer 0x142a018c0 and its atexit
// destructor 0x142b873d0.
SettingT<GameSettingCollection> fCombatHideAttackedTimeThreshold("fCombatHideAttackedTimeThreshold", 1.0f);
}   // namespace f4m_142a018c0

// @f4 0x142a01930
namespace f4m_142a01930 {
// src: PC_PDB_2019 0x142a01930: fCombatHideCheckViewConeDistanceMax. One definition, two functions: its dynamic initializer 0x142a01930 and its atexit
// destructor 0x142b87410.
SettingT<GameSettingCollection> fCombatHideCheckViewConeDistanceMax("fCombatHideCheckViewConeDistanceMax", 4096.0f);
}   // namespace f4m_142a01930

// @f4 0x142a019a0
namespace f4m_142a019a0 {
// src: PC_PDB_2019 0x142a019a0: fCombatHideCheckViewConeDistanceMin. One definition, two functions: its dynamic initializer 0x142a019a0 and its atexit
// destructor 0x142b87450.
SettingT<GameSettingCollection> fCombatHideCheckViewConeDistanceMin("fCombatHideCheckViewConeDistanceMin", 1024.0f);
}   // namespace f4m_142a019a0

// @f4 0x142a01a10
namespace f4m_142a01a10 {
// src: PC_PDB_2019 0x142a01a10: fCombatHideFailedTargetDistance. One definition, two functions: its dynamic initializer 0x142a01a10 and its atexit
// destructor 0x142b87490.
SettingT<GameSettingCollection> fCombatHideFailedTargetDistance("fCombatHideFailedTargetDistance", 128.0f);
}   // namespace f4m_142a01a10

// @f4 0x142a01a80
namespace f4m_142a01a80 {
// src: PC_PDB_2019 0x142a01a80: fCombatHideFailedTargetLOSDistance. One definition, two functions: its dynamic initializer 0x142a01a80 and its atexit
// destructor 0x142b874d0.
SettingT<GameSettingCollection> fCombatHideFailedTargetLOSDistance("fCombatHideFailedTargetLOSDistance", 384.0f);
}   // namespace f4m_142a01a80

// @f4 0x142a01af0
namespace f4m_142a01af0 {
// src: PC_PDB_2019 0x142a01af0: fCombatHidePlayerTeammateDistanceMax. One definition, two functions: its dynamic initializer 0x142a01af0 and its atexit
// destructor 0x142b87510.
SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMax("fCombatHidePlayerTeammateDistanceMax", 384.0f);
}   // namespace f4m_142a01af0

// @f4 0x142a01b60
namespace f4m_142a01b60 {
// src: PC_PDB_2019 0x142a01b60: fCombatHidePlayerTeammateDistanceMid. One definition, two functions: its dynamic initializer 0x142a01b60 and its atexit
// destructor 0x142b87550.
SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMid("fCombatHidePlayerTeammateDistanceMid", 256.0f);
}   // namespace f4m_142a01b60

// @f4 0x142a01bd0
namespace f4m_142a01bd0 {
// src: PC_PDB_2019 0x142a01bd0: fCombatHidePlayerTeammateDistanceMin. One definition, two functions: its dynamic initializer 0x142a01bd0 and its atexit
// destructor 0x142b87590.
SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMin("fCombatHidePlayerTeammateDistanceMin", 192.0f);
}   // namespace f4m_142a01bd0

// @f4 0x142a01c40
namespace f4m_142a01c40 {
// src: PC_PDB_2019 0x142a01c40: fCombatHideUnreachableLocationDistance. One definition, two functions: its dynamic initializer 0x142a01c40 and its atexit
// destructor 0x142b875d0.
SettingT<GameSettingCollection> fCombatHideUnreachableLocationDistance("fCombatHideUnreachableLocationDistance", 128.0f);
}   // namespace f4m_142a01c40

// @f4 0x142a01cb0
namespace f4m_142a01cb0 {
// src: PC_PDB_2019 0x142a01cb0: fCombatHideUnreachableLocationDistancePlayer. One definition, two functions: its dynamic initializer 0x142a01cb0 and its atexit
// destructor 0x142b87610.
SettingT<GameSettingCollection> fCombatHideUnreachableLocationDistancePlayer("fCombatHideUnreachableLocationDistancePlayer", 1536.0f);
}   // namespace f4m_142a01cb0

// @f4 0x142a01d20
namespace f4m_142a01d20 {
// src: PC_PDB_2019 0x142a01d20: fCombatHideUnreachableLocationTargetDistanceMult. One definition, two functions: its dynamic initializer 0x142a01d20 and its atexit
// destructor 0x142b87650.
SettingT<GameSettingCollection> fCombatHideUnreachableLocationTargetDistanceMult("fCombatHideUnreachableLocationTargetDistanceMult", 1.0f);
}   // namespace f4m_142a01d20

// @f4 0x142a01d90
namespace f4m_142a01d90 {
// src: PC_PDB_2019 0x142a01d90: fCombatHoverChanceMax. One definition, two functions: its dynamic initializer 0x142a01d90 and its atexit
// destructor 0x142b87690.
SettingT<GameSettingCollection> fCombatHoverChanceMax("fCombatHoverChanceMax", 1.0f);
}   // namespace f4m_142a01d90

// @f4 0x142a01e00
namespace f4m_142a01e00 {
// src: PC_PDB_2019 0x142a01e00: fCombatHoverChanceMin. One definition, two functions: its dynamic initializer 0x142a01e00 and its atexit
// destructor 0x142b876d0.
SettingT<GameSettingCollection> fCombatHoverChanceMin("fCombatHoverChanceMin", 0.0f);
}   // namespace f4m_142a01e00

// @f4 0x142a01e70
namespace f4m_142a01e70 {
// src: PC_PDB_2019 0x142a01e70: fCombatHoverHeightMax. One definition, two functions: its dynamic initializer 0x142a01e70 and its atexit
// destructor 0x142b87710.
SettingT<GameSettingCollection> fCombatHoverHeightMax("fCombatHoverHeightMax", 1536.0f);
}   // namespace f4m_142a01e70

// @f4 0x142a01ee0
namespace f4m_142a01ee0 {
// src: PC_PDB_2019 0x142a01ee0: fCombatHoverHeightMin. One definition, two functions: its dynamic initializer 0x142a01ee0 and its atexit
// destructor 0x142b87750.
SettingT<GameSettingCollection> fCombatHoverHeightMin("fCombatHoverHeightMin", 0.0f);
}   // namespace f4m_142a01ee0

// @f4 0x142a01f50
namespace f4m_142a01f50 {
// src: PC_PDB_2019 0x142a01f50: fCombatHoverLOSLostTimeLimit. One definition, two functions: its dynamic initializer 0x142a01f50 and its atexit
// destructor 0x142b87790.
SettingT<GameSettingCollection> fCombatHoverLOSLostTimeLimit("fCombatHoverLOSLostTimeLimit", 5.0f);
}   // namespace f4m_142a01f50

// @f4 0x142a01fc0
namespace f4m_142a01fc0 {
// src: PC_PDB_2019 0x142a01fc0: fCombatHoverOptimalRangeBufferDistance. One definition, two functions: its dynamic initializer 0x142a01fc0 and its atexit
// destructor 0x142b877d0.
SettingT<GameSettingCollection> fCombatHoverOptimalRangeBufferDistance("fCombatHoverOptimalRangeBufferDistance", 256.0f);
}   // namespace f4m_142a01fc0
