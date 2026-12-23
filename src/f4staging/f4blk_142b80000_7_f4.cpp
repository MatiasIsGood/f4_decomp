// src/f4staging/f4blk_142b80000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b87010
namespace f4m_142b87010 {
// src: PC_PDB_2019 0x142a01230: fCombatFollowTargetUpdateTime. One definition, two functions: its dynamic initializer 0x142a01230 and its atexit
// destructor 0x142b87010.
SettingT<GameSettingCollection> fCombatFollowTargetUpdateTime("fCombatFollowTargetUpdateTime", 0.1f);
}   // namespace f4m_142b87010

// @f4 0x142b87050
namespace f4m_142b87050 {
// src: PC_PDB_2019 0x142a012a0: fCombatGroundAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a012a0 and its atexit
// destructor 0x142b87050.
SettingT<GameSettingCollection> fCombatGroundAttackChanceMax("fCombatGroundAttackChanceMax", 1.0f);
}   // namespace f4m_142b87050

// @f4 0x142b87090
namespace f4m_142b87090 {
// src: PC_PDB_2019 0x142a01310: fCombatGroundAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a01310 and its atexit
// destructor 0x142b87090.
SettingT<GameSettingCollection> fCombatGroundAttackChanceMin("fCombatGroundAttackChanceMin", 0.0f);
}   // namespace f4m_142b87090

// @f4 0x142b870d0
namespace f4m_142b870d0 {
// src: PC_PDB_2019 0x142a01380: fCombatGroundAttackTimeMax. One definition, two functions: its dynamic initializer 0x142a01380 and its atexit
// destructor 0x142b870d0.
SettingT<GameSettingCollection> fCombatGroundAttackTimeMax("fCombatGroundAttackTimeMax", 15.0f);
}   // namespace f4m_142b870d0

// @f4 0x142b87110
namespace f4m_142b87110 {
// src: PC_PDB_2019 0x142a013f0: fCombatGroundAttackTimeMin. One definition, two functions: its dynamic initializer 0x142a013f0 and its atexit
// destructor 0x142b87110.
SettingT<GameSettingCollection> fCombatGroundAttackTimeMin("fCombatGroundAttackTimeMin", 7.5f);
}   // namespace f4m_142b87110

// @f4 0x142b87150
namespace f4m_142b87150 {
// src: PC_PDB_2019 0x142a01460: fCombatGroupMemberKilledCommentDistance. One definition, two functions: its dynamic initializer 0x142a01460 and its atexit
// destructor 0x142b87150.
SettingT<GameSettingCollection> fCombatGroupMemberKilledCommentDistance("fCombatGroupMemberKilledCommentDistance", 1024.0f);
}   // namespace f4m_142b87150

// @f4 0x142b87190
namespace f4m_142b87190 {
// src: PC_PDB_2019 0x142a014d0: fCombatGroupMemberKilledGlanceDistance. One definition, two functions: its dynamic initializer 0x142a014d0 and its atexit
// destructor 0x142b87190.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceDistance("fCombatGroupMemberKilledGlanceDistance", 256.0f);
}   // namespace f4m_142b87190

// @f4 0x142b871d0
namespace f4m_142b871d0 {
// src: PC_PDB_2019 0x142a01540: fCombatGroupMemberKilledGlanceStartTimeMax. One definition, two functions: its dynamic initializer 0x142a01540 and its atexit
// destructor 0x142b871d0.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceStartTimeMax("fCombatGroupMemberKilledGlanceStartTimeMax", 0.33f);
}   // namespace f4m_142b871d0

// @f4 0x142b87210
namespace f4m_142b87210 {
// src: PC_PDB_2019 0x142a015b0: fCombatGroupMemberKilledGlanceStartTimeMin. One definition, two functions: its dynamic initializer 0x142a015b0 and its atexit
// destructor 0x142b87210.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceStartTimeMin("fCombatGroupMemberKilledGlanceStartTimeMin", 0.0f);
}   // namespace f4m_142b87210

// @f4 0x142b87250
namespace f4m_142b87250 {
// src: PC_PDB_2019 0x142a01620: fCombatGroupMemberKilledGlanceTimeMax. One definition, two functions: its dynamic initializer 0x142a01620 and its atexit
// destructor 0x142b87250.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceTimeMax("fCombatGroupMemberKilledGlanceTimeMax", 0.67f);
}   // namespace f4m_142b87250

// @f4 0x142b87290
namespace f4m_142b87290 {
// src: PC_PDB_2019 0x142a01690: fCombatGroupMemberKilledGlanceTimeMin. One definition, two functions: its dynamic initializer 0x142a01690 and its atexit
// destructor 0x142b87290.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceTimeMin("fCombatGroupMemberKilledGlanceTimeMin", 0.33f);
}   // namespace f4m_142b87290

// @f4 0x142b872d0
namespace f4m_142b872d0 {
// src: PC_PDB_2019 0x142a01700: fCombatGroupOffensiveMultMin. One definition, two functions: its dynamic initializer 0x142a01700 and its atexit
// destructor 0x142b872d0.
SettingT<GameSettingCollection> fCombatGroupOffensiveMultMin("fCombatGroupOffensiveMultMin", 0.0f);
}   // namespace f4m_142b872d0

// @f4 0x142b87310
namespace f4m_142b87310 {
// src: PC_PDB_2019 0x142a01770: fCombatGroupOffensiveMultMinimumAngle. One definition, two functions: its dynamic initializer 0x142a01770 and its atexit
// destructor 0x142b87310.
SettingT<GameSettingCollection> fCombatGroupOffensiveMultMinimumAngle("fCombatGroupOffensiveMultMinimumAngle", 20.0f);
}   // namespace f4m_142b87310

// @f4 0x142b87350
namespace f4m_142b87350 {
// src: PC_PDB_2019 0x142a017e0: fCombatGroupUpdateInitialTime. One definition, two functions: its dynamic initializer 0x142a017e0 and its atexit
// destructor 0x142b87350.
SettingT<GameSettingCollection> fCombatGroupUpdateInitialTime("fCombatGroupUpdateInitialTime", 0.5f);
}   // namespace f4m_142b87350

// @f4 0x142b87390
namespace f4m_142b87390 {
// src: PC_PDB_2019 0x142a01850: fCombatGroupUpdateTime. One definition, two functions: its dynamic initializer 0x142a01850 and its atexit
// destructor 0x142b87390.
SettingT<GameSettingCollection> fCombatGroupUpdateTime("fCombatGroupUpdateTime", 1.0f);
}   // namespace f4m_142b87390

// @f4 0x142b873d0
namespace f4m_142b873d0 {
// src: PC_PDB_2019 0x142a018c0: fCombatHideAttackedTimeThreshold. One definition, two functions: its dynamic initializer 0x142a018c0 and its atexit
// destructor 0x142b873d0.
SettingT<GameSettingCollection> fCombatHideAttackedTimeThreshold("fCombatHideAttackedTimeThreshold", 1.0f);
}   // namespace f4m_142b873d0

// @f4 0x142b87410
namespace f4m_142b87410 {
// src: PC_PDB_2019 0x142a01930: fCombatHideCheckViewConeDistanceMax. One definition, two functions: its dynamic initializer 0x142a01930 and its atexit
// destructor 0x142b87410.
SettingT<GameSettingCollection> fCombatHideCheckViewConeDistanceMax("fCombatHideCheckViewConeDistanceMax", 4096.0f);
}   // namespace f4m_142b87410

// @f4 0x142b87450
namespace f4m_142b87450 {
// src: PC_PDB_2019 0x142a019a0: fCombatHideCheckViewConeDistanceMin. One definition, two functions: its dynamic initializer 0x142a019a0 and its atexit
// destructor 0x142b87450.
SettingT<GameSettingCollection> fCombatHideCheckViewConeDistanceMin("fCombatHideCheckViewConeDistanceMin", 1024.0f);
}   // namespace f4m_142b87450

// @f4 0x142b87490
namespace f4m_142b87490 {
// src: PC_PDB_2019 0x142a01a10: fCombatHideFailedTargetDistance. One definition, two functions: its dynamic initializer 0x142a01a10 and its atexit
// destructor 0x142b87490.
SettingT<GameSettingCollection> fCombatHideFailedTargetDistance("fCombatHideFailedTargetDistance", 128.0f);
}   // namespace f4m_142b87490

// @f4 0x142b874d0
namespace f4m_142b874d0 {
// src: PC_PDB_2019 0x142a01a80: fCombatHideFailedTargetLOSDistance. One definition, two functions: its dynamic initializer 0x142a01a80 and its atexit
// destructor 0x142b874d0.
SettingT<GameSettingCollection> fCombatHideFailedTargetLOSDistance("fCombatHideFailedTargetLOSDistance", 384.0f);
}   // namespace f4m_142b874d0

// @f4 0x142b87510
namespace f4m_142b87510 {
// src: PC_PDB_2019 0x142a01af0: fCombatHidePlayerTeammateDistanceMax. One definition, two functions: its dynamic initializer 0x142a01af0 and its atexit
// destructor 0x142b87510.
SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMax("fCombatHidePlayerTeammateDistanceMax", 384.0f);
}   // namespace f4m_142b87510

// @f4 0x142b87550
namespace f4m_142b87550 {
// src: PC_PDB_2019 0x142a01b60: fCombatHidePlayerTeammateDistanceMid. One definition, two functions: its dynamic initializer 0x142a01b60 and its atexit
// destructor 0x142b87550.
SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMid("fCombatHidePlayerTeammateDistanceMid", 256.0f);
}   // namespace f4m_142b87550

// @f4 0x142b87590
namespace f4m_142b87590 {
// src: PC_PDB_2019 0x142a01bd0: fCombatHidePlayerTeammateDistanceMin. One definition, two functions: its dynamic initializer 0x142a01bd0 and its atexit
// destructor 0x142b87590.
SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMin("fCombatHidePlayerTeammateDistanceMin", 192.0f);
}   // namespace f4m_142b87590

// @f4 0x142b875d0
namespace f4m_142b875d0 {
// src: PC_PDB_2019 0x142a01c40: fCombatHideUnreachableLocationDistance. One definition, two functions: its dynamic initializer 0x142a01c40 and its atexit
// destructor 0x142b875d0.
SettingT<GameSettingCollection> fCombatHideUnreachableLocationDistance("fCombatHideUnreachableLocationDistance", 128.0f);
}   // namespace f4m_142b875d0

// @f4 0x142b87610
namespace f4m_142b87610 {
// src: PC_PDB_2019 0x142a01cb0: fCombatHideUnreachableLocationDistancePlayer. One definition, two functions: its dynamic initializer 0x142a01cb0 and its atexit
// destructor 0x142b87610.
SettingT<GameSettingCollection> fCombatHideUnreachableLocationDistancePlayer("fCombatHideUnreachableLocationDistancePlayer", 1536.0f);
}   // namespace f4m_142b87610

// @f4 0x142b87650
namespace f4m_142b87650 {
// src: PC_PDB_2019 0x142a01d20: fCombatHideUnreachableLocationTargetDistanceMult. One definition, two functions: its dynamic initializer 0x142a01d20 and its atexit
// destructor 0x142b87650.
SettingT<GameSettingCollection> fCombatHideUnreachableLocationTargetDistanceMult("fCombatHideUnreachableLocationTargetDistanceMult", 1.0f);
}   // namespace f4m_142b87650

// @f4 0x142b87690
namespace f4m_142b87690 {
// src: PC_PDB_2019 0x142a01d90: fCombatHoverChanceMax. One definition, two functions: its dynamic initializer 0x142a01d90 and its atexit
// destructor 0x142b87690.
SettingT<GameSettingCollection> fCombatHoverChanceMax("fCombatHoverChanceMax", 1.0f);
}   // namespace f4m_142b87690

// @f4 0x142b876d0
namespace f4m_142b876d0 {
// src: PC_PDB_2019 0x142a01e00: fCombatHoverChanceMin. One definition, two functions: its dynamic initializer 0x142a01e00 and its atexit
// destructor 0x142b876d0.
SettingT<GameSettingCollection> fCombatHoverChanceMin("fCombatHoverChanceMin", 0.0f);
}   // namespace f4m_142b876d0

// @f4 0x142b87710
namespace f4m_142b87710 {
// src: PC_PDB_2019 0x142a01e70: fCombatHoverHeightMax. One definition, two functions: its dynamic initializer 0x142a01e70 and its atexit
// destructor 0x142b87710.
SettingT<GameSettingCollection> fCombatHoverHeightMax("fCombatHoverHeightMax", 1536.0f);
}   // namespace f4m_142b87710

// @f4 0x142b87750
namespace f4m_142b87750 {
// src: PC_PDB_2019 0x142a01ee0: fCombatHoverHeightMin. One definition, two functions: its dynamic initializer 0x142a01ee0 and its atexit
// destructor 0x142b87750.
SettingT<GameSettingCollection> fCombatHoverHeightMin("fCombatHoverHeightMin", 0.0f);
}   // namespace f4m_142b87750

// @f4 0x142b87790
namespace f4m_142b87790 {
// src: PC_PDB_2019 0x142a01f50: fCombatHoverLOSLostTimeLimit. One definition, two functions: its dynamic initializer 0x142a01f50 and its atexit
// destructor 0x142b87790.
SettingT<GameSettingCollection> fCombatHoverLOSLostTimeLimit("fCombatHoverLOSLostTimeLimit", 5.0f);
}   // namespace f4m_142b87790

// @f4 0x142b877d0
namespace f4m_142b877d0 {
// src: PC_PDB_2019 0x142a01fc0: fCombatHoverOptimalRangeBufferDistance. One definition, two functions: its dynamic initializer 0x142a01fc0 and its atexit
// destructor 0x142b877d0.
SettingT<GameSettingCollection> fCombatHoverOptimalRangeBufferDistance("fCombatHoverOptimalRangeBufferDistance", 256.0f);
}   // namespace f4m_142b877d0

// @f4 0x142b87810
namespace f4m_142b87810 {
// src: PC_PDB_2019 0x142a02030: fCombatHoverStrafeDistanceMin. One definition, two functions: its dynamic initializer 0x142a02030 and its atexit
// destructor 0x142b87810.
SettingT<GameSettingCollection> fCombatHoverStrafeDistanceMin("fCombatHoverStrafeDistanceMin", 768.0f);
}   // namespace f4m_142b87810

// @f4 0x142b87850
namespace f4m_142b87850 {
// src: PC_PDB_2019 0x142a020a0: fCombatHoverStrafeMinHoverTime. One definition, two functions: its dynamic initializer 0x142a020a0 and its atexit
// destructor 0x142b87850.
SettingT<GameSettingCollection> fCombatHoverStrafeMinHoverTime("fCombatHoverStrafeMinHoverTime", 0.0f);
}   // namespace f4m_142b87850

// @f4 0x142b87890
namespace f4m_142b87890 {
// src: PC_PDB_2019 0x142a02110: fCombatHoverStrafeTimeMax. One definition, two functions: its dynamic initializer 0x142a02110 and its atexit
// destructor 0x142b87890.
SettingT<GameSettingCollection> fCombatHoverStrafeTimeMax("fCombatHoverStrafeTimeMax", 0.0f);
}   // namespace f4m_142b87890

// @f4 0x142b878d0
namespace f4m_142b878d0 {
// src: PC_PDB_2019 0x142a02180: fCombatHoverStrafeTimeMin. One definition, two functions: its dynamic initializer 0x142a02180 and its atexit
// destructor 0x142b878d0.
SettingT<GameSettingCollection> fCombatHoverStrafeTimeMin("fCombatHoverStrafeTimeMin", 0.0f);
}   // namespace f4m_142b878d0

// @f4 0x142b87910
namespace f4m_142b87910 {
// src: PC_PDB_2019 0x142a021f0: fCombatHoverTimeMax. One definition, two functions: its dynamic initializer 0x142a021f0 and its atexit
// destructor 0x142b87910.
SettingT<GameSettingCollection> fCombatHoverTimeMax("fCombatHoverTimeMax", 120.0f);
}   // namespace f4m_142b87910

// @f4 0x142b87950
namespace f4m_142b87950 {
// src: PC_PDB_2019 0x142a02260: fCombatHoverTimeMin. One definition, two functions: its dynamic initializer 0x142a02260 and its atexit
// destructor 0x142b87950.
SettingT<GameSettingCollection> fCombatHoverTimeMin("fCombatHoverTimeMin", 10.0f);
}   // namespace f4m_142b87950

// @f4 0x142b87990
namespace f4m_142b87990 {
// src: PC_PDB_2019 0x142a022d0: fCombatInitialMovementDelayTime. One definition, two functions: its dynamic initializer 0x142a022d0 and its atexit
// destructor 0x142b87990.
SettingT<GameSettingCollection> fCombatInitialMovementDelayTime("fCombatInitialMovementDelayTime", 0.25f);
}   // namespace f4m_142b87990

// @f4 0x142b879d0
namespace f4m_142b879d0 {
// src: PC_PDB_2019 0x142a02340: fCombatInventoryAttackRangeModifier. One definition, two functions: its dynamic initializer 0x142a02340 and its atexit
// destructor 0x142b879d0.
SettingT<GameSettingCollection> fCombatInventoryAttackRangeModifier("fmodifiedTargetAttackRange", 512.0f);
}   // namespace f4m_142b879d0

// @f4 0x142b87a10
namespace f4m_142b87a10 {
// src: PC_PDB_2019 0x142a023b0: fCombatInventoryDesiredRangeScoreMultMax. One definition, two functions: its dynamic initializer 0x142a023b0 and its atexit
// destructor 0x142b87a10.
SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMax("fCombatInventoryDesiredRangeScoreMultMax", 10.0f);
}   // namespace f4m_142b87a10

// @f4 0x142b87a50
namespace f4m_142b87a50 {
// src: PC_PDB_2019 0x142a02420: fCombatInventoryDesiredRangeScoreMultMid. One definition, two functions: its dynamic initializer 0x142a02420 and its atexit
// destructor 0x142b87a50.
SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMid("fCombatInventoryDesiredRangeScoreMultMid", 2.0f);
}   // namespace f4m_142b87a50

// @f4 0x142b87a90
namespace f4m_142b87a90 {
// src: PC_PDB_2019 0x142a02490: fCombatInventoryDesiredRangeScoreMultMin. One definition, two functions: its dynamic initializer 0x142a02490 and its atexit
// destructor 0x142b87a90.
SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMin("fCombatInventoryDesiredRangeScoreMultMin", 1.5f);
}   // namespace f4m_142b87a90

// @f4 0x142b87ad0
namespace f4m_142b87ad0 {
// src: PC_PDB_2019 0x142a02500: fCombatInventoryDualWieldScorePenalty. One definition, two functions: its dynamic initializer 0x142a02500 and its atexit
// destructor 0x142b87ad0.
SettingT<GameSettingCollection> fCombatInventoryDualWieldScorePenalty("fCombatInventoryDualWieldScorePenalty", 0.01f);
}   // namespace f4m_142b87ad0

// @f4 0x142b87b10
namespace f4m_142b87b10 {
// src: PC_PDB_2019 0x142a02570: fCombatInventoryEquipmentMinScoreMult. One definition, two functions: its dynamic initializer 0x142a02570 and its atexit
// destructor 0x142b87b10.
SettingT<GameSettingCollection> fCombatInventoryEquipmentMinScoreMult("fCombatInventoryEquipmentMinScoreMult", 0.1f);
}   // namespace f4m_142b87b10

// @f4 0x142b87b50
namespace f4m_142b87b50 {
// src: PC_PDB_2019 0x142a025e0: fCombatInventoryEquippedScoreBonus. One definition, two functions: its dynamic initializer 0x142a025e0 and its atexit
// destructor 0x142b87b50.
SettingT<GameSettingCollection> fCombatInventoryEquippedScoreBonus("fCombatInventoryEquippedScoreBonus", 0.1f);
}   // namespace f4m_142b87b50

// @f4 0x142b87b90
namespace f4m_142b87b90 {
// src: PC_PDB_2019 0x142a02650: fCombatInventoryGrenadeEquipRange. One definition, two functions: its dynamic initializer 0x142a02650 and its atexit
// destructor 0x142b87b90.
SettingT<GameSettingCollection> fCombatInventoryGrenadeEquipRange("fCombatInventoryGrenadeEquipRange", 512.0f);
}   // namespace f4m_142b87b90

// @f4 0x142b87bd0
namespace f4m_142b87bd0 {
// src: PC_PDB_2019 0x142a026c0: fCombatInventoryMaxRangeEquippedBonus. One definition, two functions: its dynamic initializer 0x142a026c0 and its atexit
// destructor 0x142b87bd0.
SettingT<GameSettingCollection> fCombatInventoryMaxRangeEquippedBonus("fCombatInventoryMaxRangeEquippedBonus", 384.0f);
}   // namespace f4m_142b87bd0

// @f4 0x142b87c10
namespace f4m_142b87c10 {
// src: PC_PDB_2019 0x142a02730: fCombatInventoryMaxRangeScoreMult. One definition, two functions: its dynamic initializer 0x142a02730 and its atexit
// destructor 0x142b87c10.
SettingT<GameSettingCollection> fCombatInventoryMaxRangeScoreMult("fCombatInventoryMaxRangeScoreMult", 0.1f);
}   // namespace f4m_142b87c10

// @f4 0x142b87c50
namespace f4m_142b87c50 {
// src: PC_PDB_2019 0x142a027a0: fCombatInventoryMeleeEquipRange. One definition, two functions: its dynamic initializer 0x142a027a0 and its atexit
// destructor 0x142b87c50.
SettingT<GameSettingCollection> fCombatInventoryMeleeEquipRange("fCombatInventoryMeleeEquipRange", 256.0f);
}   // namespace f4m_142b87c50

// @f4 0x142b87c90
namespace f4m_142b87c90 {
// src: PC_PDB_2019 0x142a02810: fCombatInventoryMinEquipTimeBlock. One definition, two functions: its dynamic initializer 0x142a02810 and its atexit
// destructor 0x142b87c90.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeBlock("fCombatInventoryMinEquipTimeBlock", 5.0f);
}   // namespace f4m_142b87c90

// @f4 0x142b87cd0
namespace f4m_142b87cd0 {
// src: PC_PDB_2019 0x142a02880: fCombatInventoryMinEquipTimeDefault. One definition, two functions: its dynamic initializer 0x142a02880 and its atexit
// destructor 0x142b87cd0.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeDefault("fCombatInventoryMinEquipTimeDefault", 0.0f);
}   // namespace f4m_142b87cd0

// @f4 0x142b87d10
namespace f4m_142b87d10 {
// src: PC_PDB_2019 0x142a028f0: fCombatInventoryMinEquipTimeMagic. One definition, two functions: its dynamic initializer 0x142a028f0 and its atexit
// destructor 0x142b87d10.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeMagic("fCombatInventoryMinEquipTimeMagic", 3.0f);
}   // namespace f4m_142b87d10

// @f4 0x142b87d50
namespace f4m_142b87d50 {
// src: PC_PDB_2019 0x142a02960: fCombatInventoryMinEquipTimeStaff. One definition, two functions: its dynamic initializer 0x142a02960 and its atexit
// destructor 0x142b87d50.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeStaff("fCombatInventoryMinEquipTimeStaff", 5.0f);
}   // namespace f4m_142b87d50

// @f4 0x142b87d90
namespace f4m_142b87d90 {
// src: PC_PDB_2019 0x142a029d0: fCombatInventoryMinEquipTimeTorch. One definition, two functions: its dynamic initializer 0x142a029d0 and its atexit
// destructor 0x142b87d90.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeTorch("fCombatInventoryMinEquipTimeTorch", 5.0f);
}   // namespace f4m_142b87d90

// @f4 0x142b87dd0
namespace f4m_142b87dd0 {
// src: PC_PDB_2019 0x142a02a40: fCombatInventoryMinEquipTimeWeapon. One definition, two functions: its dynamic initializer 0x142a02a40 and its atexit
// destructor 0x142b87dd0.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeWeapon("fCombatInventoryMinEquipTimeWeapon", 5.0f);
}   // namespace f4m_142b87dd0

// @f4 0x142b87e10
namespace f4m_142b87e10 {
// src: PC_PDB_2019 0x142a02ab0: fCombatInventoryMinRangeScoreMult. One definition, two functions: its dynamic initializer 0x142a02ab0 and its atexit
// destructor 0x142b87e10.
SettingT<GameSettingCollection> fCombatInventoryMinRangeScoreMult("fCombatInventoryMinRangeScoreMult", 0.1f);
}   // namespace f4m_142b87e10

// @f4 0x142b87e50
namespace f4m_142b87e50 {
// src: PC_PDB_2019 0x142a02b20: fCombatInventoryMinRangeUnequippedBonus. One definition, two functions: its dynamic initializer 0x142a02b20 and its atexit
// destructor 0x142b87e50.
SettingT<GameSettingCollection> fCombatInventoryMinRangeUnequippedBonus("fCombatInventoryMinRangeUnequippedBonus", 256.0f);
}   // namespace f4m_142b87e50

// @f4 0x142b87e90
namespace f4m_142b87e90 {
// src: PC_PDB_2019 0x142a02b90: fCombatInventoryOptimalRangeCollisionOffset. One definition, two functions: its dynamic initializer 0x142a02b90 and its atexit
// destructor 0x142b87e90.
SettingT<GameSettingCollection> fCombatInventoryOptimalRangeCollisionOffset("fCombatInventoryOptimalRangeCollisionOffset", 1.0f);
}   // namespace f4m_142b87e90

// @f4 0x142b87ed0
namespace f4m_142b87ed0 {
// src: PC_PDB_2019 0x142a02c00: fCombatInventoryOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x142a02c00 and its atexit
// destructor 0x142b87ed0.
SettingT<GameSettingCollection> fCombatInventoryOptimalRangeMultMin("fCombatInventoryOptimalRangeMultMin", 128.0f);
}   // namespace f4m_142b87ed0

// @f4 0x142b87f10
namespace f4m_142b87f10 {
// src: PC_PDB_2019 0x142a02c70: fCombatInventoryOptimalRangePercent. One definition, two functions: its dynamic initializer 0x142a02c70 and its atexit
// destructor 0x142b87f10.
SettingT<GameSettingCollection> fCombatInventoryOptimalRangePercent("fCombatInventoryOptimalRangePercent", 0.5f);
}   // namespace f4m_142b87f10

// @f4 0x142b87f50
namespace f4m_142b87f50 {
// src: PC_PDB_2019 0x142a02ce0: fCombatInventoryOptimalWeaponRangeDamagePercent. One definition, two functions: its dynamic initializer 0x142a02ce0 and its atexit
// destructor 0x142b87f50.
SettingT<GameSettingCollection> fCombatInventoryOptimalWeaponRangeDamagePercent("fCombatInventoryOptimalWeaponRangeDamagePercent", 0.75f);
}   // namespace f4m_142b87f50

// @f4 0x142b87f90
namespace f4m_142b87f90 {
// src: PC_PDB_2019 0x142a02d50: fCombatInventoryOptimalWeaponRangeMax. One definition, two functions: its dynamic initializer 0x142a02d50 and its atexit
// destructor 0x142b87f90.
SettingT<GameSettingCollection> fCombatInventoryOptimalWeaponRangeMax("fCombatInventoryOptimalWeaponRangeMax", 3072.0f);
}   // namespace f4m_142b87f90

// @f4 0x142b87fd0
namespace f4m_142b87fd0 {
// src: PC_PDB_2019 0x142a02dc0: fCombatInventoryOptimalWeaponRangeScopeMax. One definition, two functions: its dynamic initializer 0x142a02dc0 and its atexit
// destructor 0x142b87fd0.
SettingT<GameSettingCollection> fCombatInventoryOptimalWeaponRangeScopeMax("fCombatInventoryOptimalWeaponRangeScopeMax", 4096.0f);
}   // namespace f4m_142b87fd0
