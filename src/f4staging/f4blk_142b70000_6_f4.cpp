// src/f4staging/f4blk_142b70000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b76010
namespace f4m_142b76010 {
// src: PC_PDB_2019 0x1429e3a50: fFavorCostActivator. One definition, two functions: its dynamic initializer 0x1429e3a50 and its atexit
// destructor 0x142b76010.
SettingT<GameSettingCollection> fFavorCostActivator("fFavorCostActivator", 5.0f);
}   // namespace f4m_142b76010

// @f4 0x142b76050
namespace f4m_142b76050 {
// src: PC_PDB_2019 0x1429e3ac0: fFavorCostAttack. One definition, two functions: its dynamic initializer 0x1429e3ac0 and its atexit
// destructor 0x142b76050.
SettingT<GameSettingCollection> fFavorCostAttack("fFavorCostAttack", 50.0f);
}   // namespace f4m_142b76050

// @f4 0x142b76090
namespace f4m_142b76090 {
// src: PC_PDB_2019 0x1429e3b30: fFavorCostAttackCrimeMult. One definition, two functions: its dynamic initializer 0x1429e3b30 and its atexit
// destructor 0x142b76090.
SettingT<GameSettingCollection> fFavorCostAttackCrimeMult("fFavorCostAttackCrimeMult", 3.0f);
}   // namespace f4m_142b76090

// @f4 0x142b760d0
namespace f4m_142b760d0 {
// src: PC_PDB_2019 0x1429e3ba0: fFavorCostLoadDoor. One definition, two functions: its dynamic initializer 0x1429e3ba0 and its atexit
// destructor 0x142b760d0.
SettingT<GameSettingCollection> fFavorCostLoadDoor("fFavorCostLoadDoor", 10.0f);
}   // namespace f4m_142b760d0

// @f4 0x142b76110
namespace f4m_142b76110 {
// src: PC_PDB_2019 0x1429e3c10: fFavorCostNonLoadDoor. One definition, two functions: its dynamic initializer 0x1429e3c10 and its atexit
// destructor 0x142b76110.
SettingT<GameSettingCollection> fFavorCostNonLoadDoor("fFavorCostNonLoadDoor", 0.0f);
}   // namespace f4m_142b76110

// @f4 0x142b76150
namespace f4m_142b76150 {
// src: PC_PDB_2019 0x1429e3c80: fFavorCostOwnedDoorMult. One definition, two functions: its dynamic initializer 0x1429e3c80 and its atexit
// destructor 0x142b76150.
SettingT<GameSettingCollection> fFavorCostOwnedDoorMult("fFavorCostOwnedDoorMult", 2.0f);
}   // namespace f4m_142b76150

// @f4 0x142b76190
namespace f4m_142b76190 {
// src: PC_PDB_2019 0x1429e3cf0: fFavorCostStealContainerCrime. One definition, two functions: its dynamic initializer 0x1429e3cf0 and its atexit
// destructor 0x142b76190.
SettingT<GameSettingCollection> fFavorCostStealContainerCrime("fFavorCostStealContainerCrime", 25.0f);
}   // namespace f4m_142b76190

// @f4 0x142b761d0
namespace f4m_142b761d0 {
// src: PC_PDB_2019 0x1429e3d60: fFavorCostStealContainerMult. One definition, two functions: its dynamic initializer 0x1429e3d60 and its atexit
// destructor 0x142b761d0.
SettingT<GameSettingCollection> fFavorCostStealContainerMult("fFavorCostStealContainerMult", 1.0f);
}   // namespace f4m_142b761d0

// @f4 0x142b76210
namespace f4m_142b76210 {
// src: PC_PDB_2019 0x1429e3dd0: fFavorCostStealObjectMult. One definition, two functions: its dynamic initializer 0x1429e3dd0 and its atexit
// destructor 0x142b76210.
SettingT<GameSettingCollection> fFavorCostStealObjectMult("fFavorCostStealObjectMult", 1.0f);
}   // namespace f4m_142b76210

// @f4 0x142b76250
namespace f4m_142b76250 {
// src: PC_PDB_2019 0x1429e3e40: fFavorCostTakeObject. One definition, two functions: its dynamic initializer 0x1429e3e40 and its atexit
// destructor 0x142b76250.
SettingT<GameSettingCollection> fFavorCostTakeObject("fFavorCostTakeObject", 5.0f);
}   // namespace f4m_142b76250

// @f4 0x142b76290
namespace f4m_142b76290 {
// src: PC_PDB_2019 0x1429e3eb0: fFavorCostUnlockContainer. One definition, two functions: its dynamic initializer 0x1429e3eb0 and its atexit
// destructor 0x142b76290.
SettingT<GameSettingCollection> fFavorCostUnlockContainer("fFavorCostUnlockContainer", 25.0f);
}   // namespace f4m_142b76290

// @f4 0x142b762d0
namespace f4m_142b762d0 {
// src: PC_PDB_2019 0x1429e3f20: fFavorCostUnlockDoor. One definition, two functions: its dynamic initializer 0x1429e3f20 and its atexit
// destructor 0x142b762d0.
SettingT<GameSettingCollection> fFavorCostUnlockDoor("fFavorCostUnlockDoor", 25.0f);
}   // namespace f4m_142b762d0

// @f4 0x142b76310
namespace f4m_142b76310 {
// src: PC_PDB_2019 0x1429e3f90: fFavorEventStopDistance. One definition, two functions: its dynamic initializer 0x1429e3f90 and its atexit
// destructor 0x142b76310.
SettingT<GameSettingCollection> fFavorEventStopDistance("fFavorEventStopDistance", 650.0f);
}   // namespace f4m_142b76310

// @f4 0x142b76350
namespace f4m_142b76350 {
// src: PC_PDB_2019 0x1429e4000: fFavorEventTriggerDistance. One definition, two functions: its dynamic initializer 0x1429e4000 and its atexit
// destructor 0x142b76350.
SettingT<GameSettingCollection> fFavorEventTriggerDistance("fFavorEventTriggerDistance", 220.0f);
}   // namespace f4m_142b76350

// @f4 0x142b76390
namespace f4m_142b76390 {
// src: PC_PDB_2019 0x1429e4070: fFavorRequestRadius. One definition, two functions: its dynamic initializer 0x1429e4070 and its atexit
// destructor 0x142b76390.
SettingT<GameSettingCollection> fFavorRequestRadius("fFavorRequestRadius", 1000.0f);
}   // namespace f4m_142b76390

// @f4 0x142b763d0
namespace f4m_142b763d0 {
// src: PC_PDB_2019 0x1429e40e0: fFavorRequestWaitTimer. One definition, two functions: its dynamic initializer 0x1429e40e0 and its atexit
// destructor 0x142b763d0.
SettingT<GameSettingCollection> fFavorRequestWaitTimer("fFavorRequestWaitTimer", 20.0f);
}   // namespace f4m_142b763d0

// @f4 0x142b76410
namespace f4m_142b76410 {
// src: PC_PDB_2019 0x1429e4150: fFleeIsSafeTimer. One definition, two functions: its dynamic initializer 0x1429e4150 and its atexit
// destructor 0x142b76410.
SettingT<GameSettingCollection> fFleeIsSafeTimer("fFleeIsSafeTimer", 30.0f);
}   // namespace f4m_142b76410

// @f4 0x142b76490
namespace f4m_142b76490 {
// src: PC_PDB_2019 0x1429e4240: fFollowExtraCatchUpSpeedMult. One definition, two functions: its dynamic initializer 0x1429e4240 and its atexit
// destructor 0x142b76490.
SettingT<GameSettingCollection> fFollowExtraCatchUpSpeedMult("fFollowExtraCatchUpSpeedMult", 0.2f);
}   // namespace f4m_142b76490

// @f4 0x142b764d0
namespace f4m_142b764d0 {
// src: PC_PDB_2019 0x1429e42b0: fFollowMatchSpeedZoneWidth. One definition, two functions: its dynamic initializer 0x1429e42b0 and its atexit
// destructor 0x142b764d0.
SettingT<GameSettingCollection> fFollowMatchSpeedZoneWidth("fFollowMatchSpeedZoneWidth", 128.0f);
}   // namespace f4m_142b764d0

// @f4 0x142b76510
namespace f4m_142b76510 {
// src: PC_PDB_2019 0x1429e4320: fFollowMaxRadiusPadding. One definition, two functions: its dynamic initializer 0x1429e4320 and its atexit
// destructor 0x142b76510.
SettingT<GameSettingCollection> fFollowMaxRadiusPadding("fFollowMaxRadiusPadding", 50.0f);
}   // namespace f4m_142b76510

// @f4 0x142b76550
namespace f4m_142b76550 {
// src: PC_PDB_2019 0x1429e4390: fFollowMinRadiusPadding. One definition, two functions: its dynamic initializer 0x1429e4390 and its atexit
// destructor 0x142b76550.
SettingT<GameSettingCollection> fFollowMinRadiusPadding("fFollowMinRadiusPadding", 50.0f);
}   // namespace f4m_142b76550

// @f4 0x142b76590
namespace f4m_142b76590 {
// src: PC_PDB_2019 0x1429e4400: fFollowRunMaxSpeedupMultiplier. One definition, two functions: its dynamic initializer 0x1429e4400 and its atexit
// destructor 0x142b76590.
SettingT<GameSettingCollection> fFollowRunMaxSpeedupMultiplier("fFollowRunMaxSpeedupMultiplier", 1.25f);
}   // namespace f4m_142b76590

// @f4 0x142b765d0
namespace f4m_142b765d0 {
// src: PC_PDB_2019 0x1429e4470: fFollowRunMinSlowdownMultiplier. One definition, two functions: its dynamic initializer 0x1429e4470 and its atexit
// destructor 0x142b765d0.
SettingT<GameSettingCollection> fFollowRunMinSlowdownMultiplier("fFollowRunMinSlowdownMultiplier", 0.9f);
}   // namespace f4m_142b765d0

// @f4 0x142b76610
namespace f4m_142b76610 {
// src: PC_PDB_2019 0x1429e44e0: fFollowSlowdownZoneWidth. One definition, two functions: its dynamic initializer 0x1429e44e0 and its atexit
// destructor 0x142b76610.
SettingT<GameSettingCollection> fFollowSlowdownZoneWidth("fFollowSlowdownZoneWidth", 150.0f);
}   // namespace f4m_142b76610

// @f4 0x142b76650
namespace f4m_142b76650 {
// src: PC_PDB_2019 0x1429e4550: fFollowSpaceBetweenFollowers. One definition, two functions: its dynamic initializer 0x1429e4550 and its atexit
// destructor 0x142b76650.
SettingT<GameSettingCollection> fFollowSpaceBetweenFollowers("fFollowSpaceBetweenFollowers", 100.0f);
}   // namespace f4m_142b76650

// @f4 0x142b76690
namespace f4m_142b76690 {
// src: PC_PDB_2019 0x1429e45c0: fFollowStartSprintDistance. One definition, two functions: its dynamic initializer 0x1429e45c0 and its atexit
// destructor 0x142b76690.
SettingT<GameSettingCollection> fFollowStartSprintDistance("fFollowStartSprintDistance", 500.0f);
}   // namespace f4m_142b76690

// @f4 0x142b766d0
namespace f4m_142b766d0 {
// src: PC_PDB_2019 0x1429e4630: fFollowStopZoneMinMult. One definition, two functions: its dynamic initializer 0x1429e4630 and its atexit
// destructor 0x142b766d0.
SettingT<GameSettingCollection> fFollowStopZoneMinMult("fFollowStopZoneMinMult", 0.5f);
}   // namespace f4m_142b766d0

// @f4 0x142b76710
namespace f4m_142b76710 {
// src: PC_PDB_2019 0x1429e46a0: fFollowWalkMaxPlayerinDialogueDistance. One definition, two functions: its dynamic initializer 0x1429e46a0 and its atexit
// destructor 0x142b76710.
SettingT<GameSettingCollection> fFollowWalkMaxPlayerinDialogueDistance("fFollowWalkMaxPlayerinDialogueDistance", 400.0f);
}   // namespace f4m_142b76710

// @f4 0x142b76750
namespace f4m_142b76750 {
// src: PC_PDB_2019 0x1429e4710: fFollowWalkMaxSpeedupMultiplier. One definition, two functions: its dynamic initializer 0x1429e4710 and its atexit
// destructor 0x142b76750.
SettingT<GameSettingCollection> fFollowWalkMaxSpeedupMultiplier("fFollowWalkMaxSpeedupMultiplier", 1.5f);
}   // namespace f4m_142b76750

// @f4 0x142b76790
namespace f4m_142b76790 {
// src: PC_PDB_2019 0x1429e4780: fFollowWalkMinPlayerinDialogueDistance. One definition, two functions: its dynamic initializer 0x1429e4780 and its atexit
// destructor 0x142b76790.
SettingT<GameSettingCollection> fFollowWalkMinPlayerinDialogueDistance("fFollowWalkMinPlayerinDialogueDistance", 300.0f);
}   // namespace f4m_142b76790

// @f4 0x142b767d0
namespace f4m_142b767d0 {
// src: PC_PDB_2019 0x1429e47f0: fFollowWalkMinSlowdownMultiplier. One definition, two functions: its dynamic initializer 0x1429e47f0 and its atexit
// destructor 0x142b767d0.
SettingT<GameSettingCollection> fFollowWalkMinSlowdownMultiplier("fFollowWalkMinSlowdownMultiplier", 0.75f);
}   // namespace f4m_142b767d0

// @f4 0x142b76810
namespace f4m_142b76810 {
// src: PC_PDB_2019 0x1429e4860: fFollowWalkZoneMult. One definition, two functions: its dynamic initializer 0x1429e4860 and its atexit
// destructor 0x142b76810.
SettingT<GameSettingCollection> fFollowWalkZoneMult("fFollowWalkZoneMult", 1.0f);
}   // namespace f4m_142b76810

// @f4 0x142b76850
namespace f4m_142b76850 {
// src: PC_PDB_2019 0x1429e48d0: fFollowerSpacingAtTeleportDoors. One definition, two functions: its dynamic initializer 0x1429e48d0 and its atexit
// destructor 0x142b76850.
SettingT<GameSettingCollection> fFollowerSpacingAtTeleportDoors("fFollowerSpacingAtDoors", 200.0f);
}   // namespace f4m_142b76850

// @f4 0x142b76890
namespace f4m_142b76890 {
// src: PC_PDB_2019 0x1429e4940: fFriendHitTimer. One definition, two functions: its dynamic initializer 0x1429e4940 and its atexit
// destructor 0x142b76890.
SettingT<GameSettingCollection> fFriendHitTimer("fFriendHitTimer", 10.0f);
}   // namespace f4m_142b76890

// @f4 0x142b768d0
namespace f4m_142b768d0 {
// src: PC_PDB_2019 0x1429e49b0: fFriendMinimumLastHitTime. One definition, two functions: its dynamic initializer 0x1429e49b0 and its atexit
// destructor 0x142b768d0.
SettingT<GameSettingCollection> fFriendMinimumLastHitTime("fFriendMinimumLastHitTime", 0.5f);
}   // namespace f4m_142b768d0

// @f4 0x142b76910
namespace f4m_142b76910 {
// src: PC_PDB_2019 0x1429e4a20: fFurnitureEntryHolsterDistance. One definition, two functions: its dynamic initializer 0x1429e4a20 and its atexit
// destructor 0x142b76910.
SettingT<GameSettingCollection> fFurnitureEntryHolsterDistance("fFurnitureEntryHolsterDistance", 275.0f);
}   // namespace f4m_142b76910

// @f4 0x142b76950
namespace f4m_142b76950 {
// src: PC_PDB_2019 0x1429e4a90: fFurnitureMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e4a90 and its atexit
// destructor 0x142b76950.
SettingT<GameSettingCollection> fFurnitureMarkerAngleTolerance("fFurnitureMarkerAngleTolerance", 1.0f);
}   // namespace f4m_142b76950

// @f4 0x142b76990
namespace f4m_142b76990 {
// src: PC_PDB_2019 0x1429e4b00: fFurnitureScaleAnimDurationNPC. One definition, two functions: its dynamic initializer 0x1429e4b00 and its atexit
// destructor 0x142b76990.
SettingT<GameSettingCollection> fFurnitureScaleAnimDurationNPC("fFurnitureScaleAnimDurationNPC", 0.5f);
}   // namespace f4m_142b76990

// @f4 0x142b769d0
namespace f4m_142b769d0 {
// src: PC_PDB_2019 0x1429e4b70: fFurnitureScaleAnimDurationPlayer. One definition, two functions: its dynamic initializer 0x1429e4b70 and its atexit
// destructor 0x142b769d0.
SettingT<GameSettingCollection> fFurnitureScaleAnimDurationPlayer("fFurnitureScaleAnimDurationPlayer", 0.01f);
}   // namespace f4m_142b769d0

// @f4 0x142b76a10
namespace f4m_142b76a10 {
// src: PC_PDB_2019 0x1429e4be0: fGuardPackageAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e4be0 and its atexit
// destructor 0x142b76a10.
SettingT<GameSettingCollection> fGuardPackageAttackRadiusMult("fGuardPackageAttackRadiusMult", 0.25f);
}   // namespace f4m_142b76a10

// @f4 0x142b76a50
namespace f4m_142b76a50 {
// src: PC_PDB_2019 0x1429e4c50: fGuardWarnApproachDistance. One definition, two functions: its dynamic initializer 0x1429e4c50 and its atexit
// destructor 0x142b76a50.
SettingT<GameSettingCollection> fGuardWarnApproachDistance("fGuardWarnApproachDistance", 450.0f);
}   // namespace f4m_142b76a50

// @f4 0x142b76a90
namespace f4m_142b76a90 {
// src: PC_PDB_2019 0x1429e4cc0: fGuardWarnStartApproachDistance. One definition, two functions: its dynamic initializer 0x1429e4cc0 and its atexit
// destructor 0x142b76a90.
SettingT<GameSettingCollection> fGuardWarnStartApproachDistance("fGuardWarnStartApproachDistance", 950.0f);
}   // namespace f4m_142b76a90

// @f4 0x142b76ad0
namespace f4m_142b76ad0 {
// src: PC_PDB_2019 0x1429e4d30: fHeadTrackSpeedMax. One definition, two functions: its dynamic initializer 0x1429e4d30 and its atexit
// destructor 0x142b76ad0.
SettingT<GameSettingCollection> fHeadTrackSpeedMax("fHeadTrackSpeedMax", 150.0f);
}   // namespace f4m_142b76ad0

// @f4 0x142b76b10
namespace f4m_142b76b10 {
// src: PC_PDB_2019 0x1429e4da0: fHeadTrackSpeedMaxAngle. One definition, two functions: its dynamic initializer 0x1429e4da0 and its atexit
// destructor 0x142b76b10.
SettingT<GameSettingCollection> fHeadTrackSpeedMaxAngle("fHeadTrackSpeedMaxAngle", 40.0f);
}   // namespace f4m_142b76b10

// @f4 0x142b76b50
namespace f4m_142b76b50 {
// src: PC_PDB_2019 0x1429e4e10: fHeadTrackSpeedMin. One definition, two functions: its dynamic initializer 0x1429e4e10 and its atexit
// destructor 0x142b76b50.
SettingT<GameSettingCollection> fHeadTrackSpeedMin("fHeadTrackSpeedMin", 50.0f);
}   // namespace f4m_142b76b50

// @f4 0x142b76b90
namespace f4m_142b76b90 {
// src: PC_PDB_2019 0x1429e4e80: fHeadTrackSpeedMinAngle. One definition, two functions: its dynamic initializer 0x1429e4e80 and its atexit
// destructor 0x142b76b90.
SettingT<GameSettingCollection> fHeadTrackSpeedMinAngle("fHeadTrackSpeedMinAngle", 5.0f);
}   // namespace f4m_142b76b90

// @f4 0x142b76bd0
namespace f4m_142b76bd0 {
// src: PC_PDB_2019 0x1429e4ef0: fHeadingMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e4ef0 and its atexit
// destructor 0x142b76bd0.
SettingT<GameSettingCollection> fHeadingMarkerAngleTolerance("fHeadingMarkerAngleTolerance", 5.0f);
}   // namespace f4m_142b76bd0

// @f4 0x142b76c10
namespace f4m_142b76c10 {
// src: PC_PDB_2019 0x1429e4f60: fHealthEnduranceMult. One definition, two functions: its dynamic initializer 0x1429e4f60 and its atexit
// destructor 0x142b76c10.
SettingT<GameSettingCollection> fHealthEnduranceMult("fHealthEnduranceMult", 0.5f);
}   // namespace f4m_142b76c10

// @f4 0x142b76c50
namespace f4m_142b76c50 {
// src: PC_PDB_2019 0x1429e4fd0: fHealthEnduranceOffset. One definition, two functions: its dynamic initializer 0x1429e4fd0 and its atexit
// destructor 0x142b76c50.
SettingT<GameSettingCollection> fHealthEnduranceOffset("fHealthEnduranceOffset", 5.0f);
}   // namespace f4m_142b76c50

// @f4 0x142b76c90
namespace f4m_142b76c90 {
// src: PC_PDB_2019 0x1429e5040: fHealthRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e5040 and its atexit
// destructor 0x142b76c90.
SettingT<GameSettingCollection> fHealthRegenDelayMax("fHealthRegenDelayMax", 5.0f);
}   // namespace f4m_142b76c90

// @f4 0x142b76cd0
namespace f4m_142b76cd0 {
// src: PC_PDB_2019 0x1429e50b0: fIdleMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e50b0 and its atexit
// destructor 0x142b76cd0.
SettingT<GameSettingCollection> fIdleMarkerAngleTolerance("fIdleMarkerAngleTolerance", 1.0f);
}   // namespace f4m_142b76cd0

// @f4 0x142b76d10
namespace f4m_142b76d10 {
// src: PC_PDB_2019 0x1429e5120: fIntimidateConfidenceMultAverage. One definition, two functions: its dynamic initializer 0x1429e5120 and its atexit
// destructor 0x142b76d10.
SettingT<GameSettingCollection> fIntimidateConfidenceMultAverage("fIntimidateConfidenceMultAverage", 1.0f);
}   // namespace f4m_142b76d10

// @f4 0x142b76d50
namespace f4m_142b76d50 {
// src: PC_PDB_2019 0x1429e5190: fIntimidateConfidenceMultBrave. One definition, two functions: its dynamic initializer 0x1429e5190 and its atexit
// destructor 0x142b76d50.
SettingT<GameSettingCollection> fIntimidateConfidenceMultBrave("fIntimidateConfidenceMultBrave", 1.5f);
}   // namespace f4m_142b76d50

// @f4 0x142b76d90
namespace f4m_142b76d90 {
// src: PC_PDB_2019 0x1429e5200: fIntimidateConfidenceMultCautious. One definition, two functions: its dynamic initializer 0x1429e5200 and its atexit
// destructor 0x142b76d90.
SettingT<GameSettingCollection> fIntimidateConfidenceMultCautious("fIntimidateConfidenceMultCautious", 0.5f);
}   // namespace f4m_142b76d90

// @f4 0x142b76dd0
namespace f4m_142b76dd0 {
// src: PC_PDB_2019 0x1429e5270: fIntimidateConfidenceMultCowardly. One definition, two functions: its dynamic initializer 0x1429e5270 and its atexit
// destructor 0x142b76dd0.
SettingT<GameSettingCollection> fIntimidateConfidenceMultCowardly("fIntimidateConfidenceMultCowardly", 0.0f);
}   // namespace f4m_142b76dd0

// @f4 0x142b76e10
namespace f4m_142b76e10 {
// src: PC_PDB_2019 0x1429e52e0: fIntimidateConfidenceMultFoolhardy. One definition, two functions: its dynamic initializer 0x1429e52e0 and its atexit
// destructor 0x142b76e10.
SettingT<GameSettingCollection> fIntimidateConfidenceMultFoolhardy("fIntimidateConfidenceMultFoolhardy", 100.0f);
}   // namespace f4m_142b76e10

// @f4 0x142b76e50
namespace f4m_142b76e50 {
// src: PC_PDB_2019 0x1429e5350: fIntimidateSpeechcraftCurve. One definition, two functions: its dynamic initializer 0x1429e5350 and its atexit
// destructor 0x142b76e50.
SettingT<GameSettingCollection> fIntimidateSpeechcraftCurve("fIntimidateSpeechcraftCurve", 1.5f);
}   // namespace f4m_142b76e50

// @f4 0x142b76e90
namespace f4m_142b76e90 {
// src: PC_PDB_2019 0x1429e53c0: fJogInterpolationBetweenWalkAndRun. One definition, two functions: its dynamic initializer 0x1429e53c0 and its atexit
// destructor 0x142b76e90.
SettingT<GameSettingCollection> fJogInterpolationBetweenWalkAndRun("fJogInterpolationBetweenWalkAndRun", 0.5f);
}   // namespace f4m_142b76e90

// @f4 0x142b76ed0
namespace f4m_142b76ed0 {
// src: PC_PDB_2019 0x1429e5430: fKarmaModKillingEvilActor. One definition, two functions: its dynamic initializer 0x1429e5430 and its atexit
// destructor 0x142b76ed0.
SettingT<GameSettingCollection> fKarmaModKillingEvilActor("fKarmaModKillingEvilActor", 1.0f);
}   // namespace f4m_142b76ed0

// @f4 0x142b76f10
namespace f4m_142b76f10 {
// src: PC_PDB_2019 0x1429e54a0: fKarmaModMurderingNonEvilCreature. One definition, two functions: its dynamic initializer 0x1429e54a0 and its atexit
// destructor 0x142b76f10.
SettingT<GameSettingCollection> fKarmaModMurderingNonEvilCreature("fKarmaModMurderingNonEvilCreature", -25.0f);
}   // namespace f4m_142b76f10

// @f4 0x142b76f50
namespace f4m_142b76f50 {
// src: PC_PDB_2019 0x1429e5510: fKarmaModMurderingNonEvilNPC. One definition, two functions: its dynamic initializer 0x1429e5510 and its atexit
// destructor 0x142b76f50.
SettingT<GameSettingCollection> fKarmaModMurderingNonEvilNPC("fKarmaModMurderingNonEvilNPC", -100.0f);
}   // namespace f4m_142b76f50

// @f4 0x142b76f90
namespace f4m_142b76f90 {
// src: PC_PDB_2019 0x1429e5580: fKarmaModStealing. One definition, two functions: its dynamic initializer 0x1429e5580 and its atexit
// destructor 0x142b76f90.
SettingT<GameSettingCollection> fKarmaModStealing("fKarmaModStealing", -5.0f);
}   // namespace f4m_142b76f90

// @f4 0x142b76fd0
namespace f4m_142b76fd0 {
// src: PC_PDB_2019 0x1429e55f0: fKillWitnessesTimerSetting. One definition, two functions: its dynamic initializer 0x1429e55f0 and its atexit
// destructor 0x142b76fd0.
SettingT<GameSettingCollection> fKillWitnessesTimerSetting("fKillWitnessesTimerSetting", 30.0f);
}   // namespace f4m_142b76fd0
