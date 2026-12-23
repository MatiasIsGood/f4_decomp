// src/f4staging/f4blk_1429e0000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429e4000
namespace f4m_1429e4000 {
// src: PC_PDB_2019 0x1429e4000: fFavorEventTriggerDistance. One definition, two functions: its dynamic initializer 0x1429e4000 and its atexit
// destructor 0x142b76350.
SettingT<GameSettingCollection> fFavorEventTriggerDistance("fFavorEventTriggerDistance", 220.0f);
}   // namespace f4m_1429e4000

// @f4 0x1429e4070
namespace f4m_1429e4070 {
// src: PC_PDB_2019 0x1429e4070: fFavorRequestRadius. One definition, two functions: its dynamic initializer 0x1429e4070 and its atexit
// destructor 0x142b76390.
SettingT<GameSettingCollection> fFavorRequestRadius("fFavorRequestRadius", 1000.0f);
}   // namespace f4m_1429e4070

// @f4 0x1429e40e0
namespace f4m_1429e40e0 {
// src: PC_PDB_2019 0x1429e40e0: fFavorRequestWaitTimer. One definition, two functions: its dynamic initializer 0x1429e40e0 and its atexit
// destructor 0x142b763d0.
SettingT<GameSettingCollection> fFavorRequestWaitTimer("fFavorRequestWaitTimer", 20.0f);
}   // namespace f4m_1429e40e0

// @f4 0x1429e4150
namespace f4m_1429e4150 {
// src: PC_PDB_2019 0x1429e4150: fFleeIsSafeTimer. One definition, two functions: its dynamic initializer 0x1429e4150 and its atexit
// destructor 0x142b76410.
SettingT<GameSettingCollection> fFleeIsSafeTimer("fFleeIsSafeTimer", 30.0f);
}   // namespace f4m_1429e4150

// @f4 0x1429e4240
namespace f4m_1429e4240 {
// src: PC_PDB_2019 0x1429e4240: fFollowExtraCatchUpSpeedMult. One definition, two functions: its dynamic initializer 0x1429e4240 and its atexit
// destructor 0x142b76490.
SettingT<GameSettingCollection> fFollowExtraCatchUpSpeedMult("fFollowExtraCatchUpSpeedMult", 0.2f);
}   // namespace f4m_1429e4240

// @f4 0x1429e42b0
namespace f4m_1429e42b0 {
// src: PC_PDB_2019 0x1429e42b0: fFollowMatchSpeedZoneWidth. One definition, two functions: its dynamic initializer 0x1429e42b0 and its atexit
// destructor 0x142b764d0.
SettingT<GameSettingCollection> fFollowMatchSpeedZoneWidth("fFollowMatchSpeedZoneWidth", 128.0f);
}   // namespace f4m_1429e42b0

// @f4 0x1429e4320
namespace f4m_1429e4320 {
// src: PC_PDB_2019 0x1429e4320: fFollowMaxRadiusPadding. One definition, two functions: its dynamic initializer 0x1429e4320 and its atexit
// destructor 0x142b76510.
SettingT<GameSettingCollection> fFollowMaxRadiusPadding("fFollowMaxRadiusPadding", 50.0f);
}   // namespace f4m_1429e4320

// @f4 0x1429e4390
namespace f4m_1429e4390 {
// src: PC_PDB_2019 0x1429e4390: fFollowMinRadiusPadding. One definition, two functions: its dynamic initializer 0x1429e4390 and its atexit
// destructor 0x142b76550.
SettingT<GameSettingCollection> fFollowMinRadiusPadding("fFollowMinRadiusPadding", 50.0f);
}   // namespace f4m_1429e4390

// @f4 0x1429e4400
namespace f4m_1429e4400 {
// src: PC_PDB_2019 0x1429e4400: fFollowRunMaxSpeedupMultiplier. One definition, two functions: its dynamic initializer 0x1429e4400 and its atexit
// destructor 0x142b76590.
SettingT<GameSettingCollection> fFollowRunMaxSpeedupMultiplier("fFollowRunMaxSpeedupMultiplier", 1.25f);
}   // namespace f4m_1429e4400

// @f4 0x1429e4470
namespace f4m_1429e4470 {
// src: PC_PDB_2019 0x1429e4470: fFollowRunMinSlowdownMultiplier. One definition, two functions: its dynamic initializer 0x1429e4470 and its atexit
// destructor 0x142b765d0.
SettingT<GameSettingCollection> fFollowRunMinSlowdownMultiplier("fFollowRunMinSlowdownMultiplier", 0.9f);
}   // namespace f4m_1429e4470

// @f4 0x1429e44e0
namespace f4m_1429e44e0 {
// src: PC_PDB_2019 0x1429e44e0: fFollowSlowdownZoneWidth. One definition, two functions: its dynamic initializer 0x1429e44e0 and its atexit
// destructor 0x142b76610.
SettingT<GameSettingCollection> fFollowSlowdownZoneWidth("fFollowSlowdownZoneWidth", 150.0f);
}   // namespace f4m_1429e44e0

// @f4 0x1429e4550
namespace f4m_1429e4550 {
// src: PC_PDB_2019 0x1429e4550: fFollowSpaceBetweenFollowers. One definition, two functions: its dynamic initializer 0x1429e4550 and its atexit
// destructor 0x142b76650.
SettingT<GameSettingCollection> fFollowSpaceBetweenFollowers("fFollowSpaceBetweenFollowers", 100.0f);
}   // namespace f4m_1429e4550

// @f4 0x1429e45c0
namespace f4m_1429e45c0 {
// src: PC_PDB_2019 0x1429e45c0: fFollowStartSprintDistance. One definition, two functions: its dynamic initializer 0x1429e45c0 and its atexit
// destructor 0x142b76690.
SettingT<GameSettingCollection> fFollowStartSprintDistance("fFollowStartSprintDistance", 500.0f);
}   // namespace f4m_1429e45c0

// @f4 0x1429e4630
namespace f4m_1429e4630 {
// src: PC_PDB_2019 0x1429e4630: fFollowStopZoneMinMult. One definition, two functions: its dynamic initializer 0x1429e4630 and its atexit
// destructor 0x142b766d0.
SettingT<GameSettingCollection> fFollowStopZoneMinMult("fFollowStopZoneMinMult", 0.5f);
}   // namespace f4m_1429e4630

// @f4 0x1429e46a0
namespace f4m_1429e46a0 {
// src: PC_PDB_2019 0x1429e46a0: fFollowWalkMaxPlayerinDialogueDistance. One definition, two functions: its dynamic initializer 0x1429e46a0 and its atexit
// destructor 0x142b76710.
SettingT<GameSettingCollection> fFollowWalkMaxPlayerinDialogueDistance("fFollowWalkMaxPlayerinDialogueDistance", 400.0f);
}   // namespace f4m_1429e46a0

// @f4 0x1429e4710
namespace f4m_1429e4710 {
// src: PC_PDB_2019 0x1429e4710: fFollowWalkMaxSpeedupMultiplier. One definition, two functions: its dynamic initializer 0x1429e4710 and its atexit
// destructor 0x142b76750.
SettingT<GameSettingCollection> fFollowWalkMaxSpeedupMultiplier("fFollowWalkMaxSpeedupMultiplier", 1.5f);
}   // namespace f4m_1429e4710

// @f4 0x1429e4780
namespace f4m_1429e4780 {
// src: PC_PDB_2019 0x1429e4780: fFollowWalkMinPlayerinDialogueDistance. One definition, two functions: its dynamic initializer 0x1429e4780 and its atexit
// destructor 0x142b76790.
SettingT<GameSettingCollection> fFollowWalkMinPlayerinDialogueDistance("fFollowWalkMinPlayerinDialogueDistance", 300.0f);
}   // namespace f4m_1429e4780

// @f4 0x1429e47f0
namespace f4m_1429e47f0 {
// src: PC_PDB_2019 0x1429e47f0: fFollowWalkMinSlowdownMultiplier. One definition, two functions: its dynamic initializer 0x1429e47f0 and its atexit
// destructor 0x142b767d0.
SettingT<GameSettingCollection> fFollowWalkMinSlowdownMultiplier("fFollowWalkMinSlowdownMultiplier", 0.75f);
}   // namespace f4m_1429e47f0

// @f4 0x1429e4860
namespace f4m_1429e4860 {
// src: PC_PDB_2019 0x1429e4860: fFollowWalkZoneMult. One definition, two functions: its dynamic initializer 0x1429e4860 and its atexit
// destructor 0x142b76810.
SettingT<GameSettingCollection> fFollowWalkZoneMult("fFollowWalkZoneMult", 1.0f);
}   // namespace f4m_1429e4860

// @f4 0x1429e48d0
namespace f4m_1429e48d0 {
// src: PC_PDB_2019 0x1429e48d0: fFollowerSpacingAtTeleportDoors. One definition, two functions: its dynamic initializer 0x1429e48d0 and its atexit
// destructor 0x142b76850.
SettingT<GameSettingCollection> fFollowerSpacingAtTeleportDoors("fFollowerSpacingAtDoors", 200.0f);
}   // namespace f4m_1429e48d0

// @f4 0x1429e4940
namespace f4m_1429e4940 {
// src: PC_PDB_2019 0x1429e4940: fFriendHitTimer. One definition, two functions: its dynamic initializer 0x1429e4940 and its atexit
// destructor 0x142b76890.
SettingT<GameSettingCollection> fFriendHitTimer("fFriendHitTimer", 10.0f);
}   // namespace f4m_1429e4940

// @f4 0x1429e49b0
namespace f4m_1429e49b0 {
// src: PC_PDB_2019 0x1429e49b0: fFriendMinimumLastHitTime. One definition, two functions: its dynamic initializer 0x1429e49b0 and its atexit
// destructor 0x142b768d0.
SettingT<GameSettingCollection> fFriendMinimumLastHitTime("fFriendMinimumLastHitTime", 0.5f);
}   // namespace f4m_1429e49b0

// @f4 0x1429e4a20
namespace f4m_1429e4a20 {
// src: PC_PDB_2019 0x1429e4a20: fFurnitureEntryHolsterDistance. One definition, two functions: its dynamic initializer 0x1429e4a20 and its atexit
// destructor 0x142b76910.
SettingT<GameSettingCollection> fFurnitureEntryHolsterDistance("fFurnitureEntryHolsterDistance", 275.0f);
}   // namespace f4m_1429e4a20

// @f4 0x1429e4a90
namespace f4m_1429e4a90 {
// src: PC_PDB_2019 0x1429e4a90: fFurnitureMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e4a90 and its atexit
// destructor 0x142b76950.
SettingT<GameSettingCollection> fFurnitureMarkerAngleTolerance("fFurnitureMarkerAngleTolerance", 1.0f);
}   // namespace f4m_1429e4a90

// @f4 0x1429e4b00
namespace f4m_1429e4b00 {
// src: PC_PDB_2019 0x1429e4b00: fFurnitureScaleAnimDurationNPC. One definition, two functions: its dynamic initializer 0x1429e4b00 and its atexit
// destructor 0x142b76990.
SettingT<GameSettingCollection> fFurnitureScaleAnimDurationNPC("fFurnitureScaleAnimDurationNPC", 0.5f);
}   // namespace f4m_1429e4b00

// @f4 0x1429e4b70
namespace f4m_1429e4b70 {
// src: PC_PDB_2019 0x1429e4b70: fFurnitureScaleAnimDurationPlayer. One definition, two functions: its dynamic initializer 0x1429e4b70 and its atexit
// destructor 0x142b769d0.
SettingT<GameSettingCollection> fFurnitureScaleAnimDurationPlayer("fFurnitureScaleAnimDurationPlayer", 0.01f);
}   // namespace f4m_1429e4b70

// @f4 0x1429e4be0
namespace f4m_1429e4be0 {
// src: PC_PDB_2019 0x1429e4be0: fGuardPackageAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e4be0 and its atexit
// destructor 0x142b76a10.
SettingT<GameSettingCollection> fGuardPackageAttackRadiusMult("fGuardPackageAttackRadiusMult", 0.25f);
}   // namespace f4m_1429e4be0

// @f4 0x1429e4c50
namespace f4m_1429e4c50 {
// src: PC_PDB_2019 0x1429e4c50: fGuardWarnApproachDistance. One definition, two functions: its dynamic initializer 0x1429e4c50 and its atexit
// destructor 0x142b76a50.
SettingT<GameSettingCollection> fGuardWarnApproachDistance("fGuardWarnApproachDistance", 450.0f);
}   // namespace f4m_1429e4c50

// @f4 0x1429e4cc0
namespace f4m_1429e4cc0 {
// src: PC_PDB_2019 0x1429e4cc0: fGuardWarnStartApproachDistance. One definition, two functions: its dynamic initializer 0x1429e4cc0 and its atexit
// destructor 0x142b76a90.
SettingT<GameSettingCollection> fGuardWarnStartApproachDistance("fGuardWarnStartApproachDistance", 950.0f);
}   // namespace f4m_1429e4cc0

// @f4 0x1429e4d30
namespace f4m_1429e4d30 {
// src: PC_PDB_2019 0x1429e4d30: fHeadTrackSpeedMax. One definition, two functions: its dynamic initializer 0x1429e4d30 and its atexit
// destructor 0x142b76ad0.
SettingT<GameSettingCollection> fHeadTrackSpeedMax("fHeadTrackSpeedMax", 150.0f);
}   // namespace f4m_1429e4d30

// @f4 0x1429e4da0
namespace f4m_1429e4da0 {
// src: PC_PDB_2019 0x1429e4da0: fHeadTrackSpeedMaxAngle. One definition, two functions: its dynamic initializer 0x1429e4da0 and its atexit
// destructor 0x142b76b10.
SettingT<GameSettingCollection> fHeadTrackSpeedMaxAngle("fHeadTrackSpeedMaxAngle", 40.0f);
}   // namespace f4m_1429e4da0

// @f4 0x1429e4e10
namespace f4m_1429e4e10 {
// src: PC_PDB_2019 0x1429e4e10: fHeadTrackSpeedMin. One definition, two functions: its dynamic initializer 0x1429e4e10 and its atexit
// destructor 0x142b76b50.
SettingT<GameSettingCollection> fHeadTrackSpeedMin("fHeadTrackSpeedMin", 50.0f);
}   // namespace f4m_1429e4e10

// @f4 0x1429e4e80
namespace f4m_1429e4e80 {
// src: PC_PDB_2019 0x1429e4e80: fHeadTrackSpeedMinAngle. One definition, two functions: its dynamic initializer 0x1429e4e80 and its atexit
// destructor 0x142b76b90.
SettingT<GameSettingCollection> fHeadTrackSpeedMinAngle("fHeadTrackSpeedMinAngle", 5.0f);
}   // namespace f4m_1429e4e80

// @f4 0x1429e4ef0
namespace f4m_1429e4ef0 {
// src: PC_PDB_2019 0x1429e4ef0: fHeadingMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e4ef0 and its atexit
// destructor 0x142b76bd0.
SettingT<GameSettingCollection> fHeadingMarkerAngleTolerance("fHeadingMarkerAngleTolerance", 5.0f);
}   // namespace f4m_1429e4ef0

// @f4 0x1429e4f60
namespace f4m_1429e4f60 {
// src: PC_PDB_2019 0x1429e4f60: fHealthEnduranceMult. One definition, two functions: its dynamic initializer 0x1429e4f60 and its atexit
// destructor 0x142b76c10.
SettingT<GameSettingCollection> fHealthEnduranceMult("fHealthEnduranceMult", 0.5f);
}   // namespace f4m_1429e4f60

// @f4 0x1429e4fd0
namespace f4m_1429e4fd0 {
// src: PC_PDB_2019 0x1429e4fd0: fHealthEnduranceOffset. One definition, two functions: its dynamic initializer 0x1429e4fd0 and its atexit
// destructor 0x142b76c50.
SettingT<GameSettingCollection> fHealthEnduranceOffset("fHealthEnduranceOffset", 5.0f);
}   // namespace f4m_1429e4fd0
