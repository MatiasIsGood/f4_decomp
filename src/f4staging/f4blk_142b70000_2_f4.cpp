// src/f4staging/f4blk_142b70000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b72010
namespace f4m_142b72010 {
// src: PC_PDB_2019 0x1429dca30: fAIDialogueGunDownTimer. One definition, two functions: its dynamic initializer 0x1429dca30 and its atexit
// destructor 0x142b72010.
SettingT<GameSettingCollection> fAIDialogueGunDownTimer("fAIDialogueGunDownTimer", 0.5f);
}   // namespace f4m_142b72010

// @f4 0x142b72050
namespace f4m_142b72050 {
// src: PC_PDB_2019 0x1429dcaa0: fAIDistanceRadiusForceToMinLocation. One definition, two functions: its dynamic initializer 0x1429dcaa0 and its atexit
// destructor 0x142b72050.
SettingT<GameSettingCollection> fAIDistanceRadiusForceToMinLocation("fAIDistanceRadiusForceToMinLocation", 25.0f);
}   // namespace f4m_142b72050

// @f4 0x142b72090
namespace f4m_142b72090 {
// src: PC_PDB_2019 0x1429dcb10: fAIDistanceRadiusMinLocation. One definition, two functions: its dynamic initializer 0x1429dcb10 and its atexit
// destructor 0x142b72090.
SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation("fAIDistanceRadiusMinLocation", 100.0f);
}   // namespace f4m_142b72090

// @f4 0x142b720d0
namespace f4m_142b720d0 {
// src: PC_PDB_2019 0x1429dcb80: fAIDistanceTeammateDrawWeapon. One definition, two functions: its dynamic initializer 0x1429dcb80 and its atexit
// destructor 0x142b720d0.
SettingT<GameSettingCollection> fAIDistanceTeammateDrawWeapon("fAIDistanceTeammateDrawWeapon", 2000.0f);
}   // namespace f4m_142b720d0

// @f4 0x142b72110
namespace f4m_142b72110 {
// src: PC_PDB_2019 0x1429dcbf0: fAIEnergyLevelBase. One definition, two functions: its dynamic initializer 0x1429dcbf0 and its atexit
// destructor 0x142b72110.
SettingT<GameSettingCollection> fAIEnergyLevelBase("fAIEnergyLevelBase", 0.0f);
}   // namespace f4m_142b72110

// @f4 0x142b72150
namespace f4m_142b72150 {
// src: PC_PDB_2019 0x1429dcc60: fAIEnergyLevelMult. One definition, two functions: its dynamic initializer 0x1429dcc60 and its atexit
// destructor 0x142b72150.
SettingT<GameSettingCollection> fAIEnergyLevelMult("fAIEngergyLevelMult", 1.0f);
}   // namespace f4m_142b72150

// @f4 0x142b72190
namespace f4m_142b72190 {
// src: PC_PDB_2019 0x1429dccd0: fAIEscortFastTravelMaxDistFromPath. One definition, two functions: its dynamic initializer 0x1429dccd0 and its atexit
// destructor 0x142b72190.
SettingT<GameSettingCollection> fAIEscortFastTravelMaxDistFromPath("fAIEscortFastTravelMaxDistFromPath", 5000.0f);
}   // namespace f4m_142b72190

// @f4 0x142b721d0
namespace f4m_142b721d0 {
// src: PC_PDB_2019 0x1429dcd40: fAIEscortHysteresisWidth. One definition, two functions: its dynamic initializer 0x1429dcd40 and its atexit
// destructor 0x142b721d0.
SettingT<GameSettingCollection> fAIEscortHysteresisWidth("fAIEscortHysteresisWidth", 50.0f);
}   // namespace f4m_142b721d0

// @f4 0x142b72210
namespace f4m_142b72210 {
// src: PC_PDB_2019 0x1429dcdb0: fAIEscortStartStopDelayTime. One definition, two functions: its dynamic initializer 0x1429dcdb0 and its atexit
// destructor 0x142b72210.
SettingT<GameSettingCollection> fAIEscortStartStopDelayTime("fAIEscortStartStopDelayTime", 1.0f);
}   // namespace f4m_142b72210

// @f4 0x142b72250
namespace f4m_142b72250 {
// src: PC_PDB_2019 0x1429dce20: fAIEscortWaitDistanceExterior. One definition, two functions: its dynamic initializer 0x1429dce20 and its atexit
// destructor 0x142b72250.
SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior("fAIEscortWaitDistanceExterior", 2.0f);
}   // namespace f4m_142b72250

// @f4 0x142b72290
namespace f4m_142b72290 {
// src: PC_PDB_2019 0x1429dce90: fAIEscortWaitDistanceInterior. One definition, two functions: its dynamic initializer 0x1429dce90 and its atexit
// destructor 0x142b72290.
SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior("fAIEscortWaitDistanceInterior", 512.0f);
}   // namespace f4m_142b72290

// @f4 0x142b722d0
namespace f4m_142b722d0 {
// src: PC_PDB_2019 0x1429dcf00: fAIExclusiveGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dcf00 and its atexit
// destructor 0x142b722d0.
SettingT<GameSettingCollection> fAIExclusiveGreetingTimer("fAIExclusiveGreetingTimer", 2.0f);
}   // namespace f4m_142b722d0

// @f4 0x142b72310
namespace f4m_142b72310 {
// src: PC_PDB_2019 0x1429dcf70: fAIExteriorSpectatorDetection. One definition, two functions: its dynamic initializer 0x1429dcf70 and its atexit
// destructor 0x142b72310.
SettingT<GameSettingCollection> fAIExteriorSpectatorDetection("fAIExteriorSpectatorDetection", 1000.0f);
}   // namespace f4m_142b72310

// @f4 0x142b72350
namespace f4m_142b72350 {
// src: PC_PDB_2019 0x1429dcfe0: fAIExteriorSpectatorDistance. One definition, two functions: its dynamic initializer 0x1429dcfe0 and its atexit
// destructor 0x142b72350.
SettingT<GameSettingCollection> fAIExteriorSpectatorDistance("fAIExteriorSpectatorDistance", 450.0f);
}   // namespace f4m_142b72350

// @f4 0x142b72390
namespace f4m_142b72390 {
// src: PC_PDB_2019 0x1429dd050: fAIFindBedChairsDistance. One definition, two functions: its dynamic initializer 0x1429dd050 and its atexit
// destructor 0x142b72390.
SettingT<GameSettingCollection> fAIFindBedChairsDistance("fAIFindBedChairsDistance", 8000.0f);
}   // namespace f4m_142b72390

// @f4 0x142b723d0
namespace f4m_142b723d0 {
// src: PC_PDB_2019 0x1429dd0c0: fAIForceGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dd0c0 and its atexit
// destructor 0x142b723d0.
SettingT<GameSettingCollection> fAIForceGreetingTimer("fAIForceGreetingTimer", 3.0f);
}   // namespace f4m_142b723d0

// @f4 0x142b72410
namespace f4m_142b72410 {
// src: PC_PDB_2019 0x1429dd130: fAIFurnitureDestinationRadius. One definition, two functions: its dynamic initializer 0x1429dd130 and its atexit
// destructor 0x142b72410.
SettingT<GameSettingCollection> fAIFurnitureDestinationRadius("fAIFurnitureDestinationRadius", 25.0f);
}   // namespace f4m_142b72410

// @f4 0x142b72450
namespace f4m_142b72450 {
// src: PC_PDB_2019 0x1429dd1a0: fAIGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dd1a0 and its atexit
// destructor 0x142b72450.
SettingT<GameSettingCollection> fAIGreetingTimer("fAIGreetingTimer", 20.0f);
}   // namespace f4m_142b72450

// @f4 0x142b72490
namespace f4m_142b72490 {
// src: PC_PDB_2019 0x1429dd210: fAIHeadTrackDialogueOffsetRandomValue. One definition, two functions: its dynamic initializer 0x1429dd210 and its atexit
// destructor 0x142b72490.
SettingT<GameSettingCollection> fAIHeadTrackDialogueOffsetRandomValue("fAIHeadTrackDialogueOffsetRandomValue", 30.0f);
}   // namespace f4m_142b72490

// @f4 0x142b724d0
namespace f4m_142b724d0 {
// src: PC_PDB_2019 0x1429dd280: fAIHeadTrackDialoguePickNewOffsetTimer. One definition, two functions: its dynamic initializer 0x1429dd280 and its atexit
// destructor 0x142b724d0.
SettingT<GameSettingCollection> fAIHeadTrackDialoguePickNewOffsetTimer("fAIHeadTrackDialoguePickNewOffsetTimer", 5.0f);
}   // namespace f4m_142b724d0

// @f4 0x142b72510
namespace f4m_142b72510 {
// src: PC_PDB_2019 0x1429dd2f0: fAIHeadTrackDialogueResetPositionTimer. One definition, two functions: its dynamic initializer 0x1429dd2f0 and its atexit
// destructor 0x142b72510.
SettingT<GameSettingCollection> fAIHeadTrackDialogueResetPositionTimer("fAIHeadTrackDialogueResetPositionTimer", 10.0f);
}   // namespace f4m_142b72510

// @f4 0x142b72550
namespace f4m_142b72550 {
// src: PC_PDB_2019 0x1429dd360: fAIHeadTrackDialogueStayInOffsetMax. One definition, two functions: its dynamic initializer 0x1429dd360 and its atexit
// destructor 0x142b72550.
SettingT<GameSettingCollection> fAIHeadTrackDialogueStayInOffsetMax("fAIHeadTrackDialogueStayInOffsetMax", 4.0f);
}   // namespace f4m_142b72550

// @f4 0x142b72590
namespace f4m_142b72590 {
// src: PC_PDB_2019 0x1429dd3d0: fAIHeadTrackDialogueStayInOffsetMin. One definition, two functions: its dynamic initializer 0x1429dd3d0 and its atexit
// destructor 0x142b72590.
SettingT<GameSettingCollection> fAIHeadTrackDialogueStayInOffsetMin("fAIHeadTrackDialogueStayInOffsetMin", 1.0f);
}   // namespace f4m_142b72590

// @f4 0x142b725d0
namespace f4m_142b725d0 {
// src: PC_PDB_2019 0x1429dd440: fAIHeadTrackOffsetRandomValueMax. One definition, two functions: its dynamic initializer 0x1429dd440 and its atexit
// destructor 0x142b725d0.
SettingT<GameSettingCollection> fAIHeadTrackOffsetRandomValueMax("fAIHeadTrackOffsetRandomValueMax", 60.0f);
}   // namespace f4m_142b725d0

// @f4 0x142b72610
namespace f4m_142b72610 {
// src: PC_PDB_2019 0x1429dd4b0: fAIHeadTrackOffsetRandomValueMin. One definition, two functions: its dynamic initializer 0x1429dd4b0 and its atexit
// destructor 0x142b72610.
SettingT<GameSettingCollection> fAIHeadTrackOffsetRandomValueMin("fAIHeadTrackOffsetRandomValueMin", 30.0f);
}   // namespace f4m_142b72610

// @f4 0x142b72650
namespace f4m_142b72650 {
// src: PC_PDB_2019 0x1429dd520: fAIHeadTrackPickNewOffsetTimer. One definition, two functions: its dynamic initializer 0x1429dd520 and its atexit
// destructor 0x142b72650.
SettingT<GameSettingCollection> fAIHeadTrackPickNewOffsetTimer("fAIHeadTrackPickNewOffsetTimer", 2.0f);
}   // namespace f4m_142b72650

// @f4 0x142b72690
namespace f4m_142b72690 {
// src: PC_PDB_2019 0x1429dd590: fAIHeadTrackResetPositionTimer. One definition, two functions: its dynamic initializer 0x1429dd590 and its atexit
// destructor 0x142b72690.
SettingT<GameSettingCollection> fAIHeadTrackResetPositionTimer("fAIHeadTrackResetPositionTimer", 10.0f);
}   // namespace f4m_142b72690

// @f4 0x142b726d0
namespace f4m_142b726d0 {
// src: PC_PDB_2019 0x1429dd600: fAIHeadTrackStayInOffsetMax. One definition, two functions: its dynamic initializer 0x1429dd600 and its atexit
// destructor 0x142b726d0.
SettingT<GameSettingCollection> fAIHeadTrackStayInOffsetMax("fAIHeadTrackStayInOffsetMax", 6.0f);
}   // namespace f4m_142b726d0

// @f4 0x142b72710
namespace f4m_142b72710 {
// src: PC_PDB_2019 0x1429dd670: fAIHeadTrackStayInOffsetMin. One definition, two functions: its dynamic initializer 0x1429dd670 and its atexit
// destructor 0x142b72710.
SettingT<GameSettingCollection> fAIHeadTrackStayInOffsetMin("fAIHeadTrackStayInOffsetMin", 3.0f);
}   // namespace f4m_142b72710

// @f4 0x142b72750
namespace f4m_142b72750 {
// src: PC_PDB_2019 0x1429dd6e0: fAIHelloTimer. One definition, two functions: its dynamic initializer 0x1429dd6e0 and its atexit
// destructor 0x142b72750.
SettingT<GameSettingCollection> fAIHelloTimer("fAIHelloTimer", 5.0f);
}   // namespace f4m_142b72750

// @f4 0x142b72790
namespace f4m_142b72790 {
// src: PC_PDB_2019 0x1429dd750: fAIHoldDefaultHeadTrackTimer. One definition, two functions: its dynamic initializer 0x1429dd750 and its atexit
// destructor 0x142b72790.
SettingT<GameSettingCollection> fAIHoldDefaultHeadTrackTimer("fAIHoldDefaultHeadTrackTimer", 5.0f);
}   // namespace f4m_142b72790

// @f4 0x142b727d0
namespace f4m_142b727d0 {
// src: PC_PDB_2019 0x1429dd7c0: fAIHorseSearchDistance. One definition, two functions: its dynamic initializer 0x1429dd7c0 and its atexit
// destructor 0x142b727d0.
SettingT<GameSettingCollection> fAIHorseSearchDistance("fAIHorseSearchDistance", 3000.0f);
}   // namespace f4m_142b727d0

// @f4 0x142b72810
namespace f4m_142b72810 {
// src: PC_PDB_2019 0x1429dd830: fAIIdleAnimationDistance. One definition, two functions: its dynamic initializer 0x1429dd830 and its atexit
// destructor 0x142b72810.
SettingT<GameSettingCollection> fAIIdleAnimationDistance("fAIIdleAnimationDistance", 2000.0f);
}   // namespace f4m_142b72810

// @f4 0x142b72850
namespace f4m_142b72850 {
// src: PC_PDB_2019 0x1429dd8a0: fAIIdleAnimationLargeCreatureDistanceMult. One definition, two functions: its dynamic initializer 0x1429dd8a0 and its atexit
// destructor 0x142b72850.
SettingT<GameSettingCollection> fAIIdleAnimationLargeCreatureDistanceMult("fAIIdleAnimationLargeCreatureDistanceMult", 3.0f);
}   // namespace f4m_142b72850

// @f4 0x142b72890
namespace f4m_142b72890 {
// src: PC_PDB_2019 0x1429dd910: fAIIdleChatterDistance. One definition, two functions: its dynamic initializer 0x1429dd910 and its atexit
// destructor 0x142b72890.
SettingT<GameSettingCollection> fAIIdleChatterDistance("fAIIdleChatterDistance", 1000.0f);
}   // namespace f4m_142b72890

// @f4 0x142b728d0
namespace f4m_142b728d0 {
// src: PC_PDB_2019 0x1429dd980: fAIIdleWaitTime. One definition, two functions: its dynamic initializer 0x1429dd980 and its atexit
// destructor 0x142b728d0.
SettingT<GameSettingCollection> fAIIdleWaitTime("fAIIdleWaitTime", 1.0f);
}   // namespace f4m_142b728d0

// @f4 0x142b72910
namespace f4m_142b72910 {
// src: PC_PDB_2019 0x1429dd9f0: fAIIdleWaitTimeComplexScene. One definition, two functions: its dynamic initializer 0x1429dd9f0 and its atexit
// destructor 0x142b72910.
SettingT<GameSettingCollection> fAIIdleWaitTimeComplexScene("fAIIdleWaitTimeComplexScene", 3.0f);
}   // namespace f4m_142b72910

// @f4 0x142b72950
namespace f4m_142b72950 {
// src: PC_PDB_2019 0x1429dda60: fAIInDialogueCameraPlayerDistanceEntry. One definition, two functions: its dynamic initializer 0x1429dda60 and its atexit
// destructor 0x142b72950.
SettingT<GameSettingCollection> fAIInDialogueCameraPlayerDistanceEntry("fAIInDialogueCameraPlayerDistanceEntry", 250.0f);
}   // namespace f4m_142b72950

// @f4 0x142b72990
namespace f4m_142b72990 {
// src: PC_PDB_2019 0x1429ddad0: fAIInDialogueCameraPlayerDistanceExit. One definition, two functions: its dynamic initializer 0x1429ddad0 and its atexit
// destructor 0x142b72990.
SettingT<GameSettingCollection> fAIInDialogueCameraPlayerDistanceExit("fAIInDialogueCameraPlayerDistanceExit", 300.0f);
}   // namespace f4m_142b72990

// @f4 0x142b729d0
namespace f4m_142b729d0 {
// src: PC_PDB_2019 0x1429ddb40: fAIInDialogueModeSlowDownPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ddb40 and its atexit
// destructor 0x142b729d0.
SettingT<GameSettingCollection> fAIInDialogueModeSlowDownPlayerDistance("fAIInDialogueModeSlowDownPlayerDistance", 190.0f);
}   // namespace f4m_142b729d0

// @f4 0x142b72a10
namespace f4m_142b72a10 {
// src: PC_PDB_2019 0x1429ddbb0: fAIInDialogueModeWithPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ddbb0 and its atexit
// destructor 0x142b72a10.
SettingT<GameSettingCollection> fAIInDialogueModeWithPlayerDistance("fAIInDialogueModeWithPlayerDistance", 250.0f);
}   // namespace f4m_142b72a10

// @f4 0x142b72a50
namespace f4m_142b72a50 {
// src: PC_PDB_2019 0x1429ddc20: fAIInDialogueModewithPlayerTimer. One definition, two functions: its dynamic initializer 0x1429ddc20 and its atexit
// destructor 0x142b72a50.
SettingT<GameSettingCollection> fAIInDialogueModewithPlayerTimer("fAIInDialogueModewithPlayerTimer", 30.0f);
}   // namespace f4m_142b72a50

// @f4 0x142b72a90
namespace f4m_142b72a90 {
// src: PC_PDB_2019 0x1429ddc90: fAIInspectCommandTimer. One definition, two functions: its dynamic initializer 0x1429ddc90 and its atexit
// destructor 0x142b72a90.
SettingT<GameSettingCollection> fAIInspectCommandTimer("fAIInspectCommandTimer", 5.0f);
}   // namespace f4m_142b72a90

// @f4 0x142b72ad0
namespace f4m_142b72ad0 {
// src: PC_PDB_2019 0x1429ddd00: fAIInteriorHeadTrackMult. One definition, two functions: its dynamic initializer 0x1429ddd00 and its atexit
// destructor 0x142b72ad0.
SettingT<GameSettingCollection> fAIInteriorHeadTrackMult("fAIInteriorHeadTrackMult", 0.5f);
}   // namespace f4m_142b72ad0

// @f4 0x142b72b10
namespace f4m_142b72b10 {
// src: PC_PDB_2019 0x1429ddd70: fAIInteriorSpectatorDetection. One definition, two functions: its dynamic initializer 0x1429ddd70 and its atexit
// destructor 0x142b72b10.
SettingT<GameSettingCollection> fAIInteriorSpectatorDetection("fAIInteriorSpectatorDetection", 600.0f);
}   // namespace f4m_142b72b10

// @f4 0x142b72b50
namespace f4m_142b72b50 {
// src: PC_PDB_2019 0x1429ddde0: fAIInteriorSpectatorDistance. One definition, two functions: its dynamic initializer 0x1429ddde0 and its atexit
// destructor 0x142b72b50.
SettingT<GameSettingCollection> fAIInteriorSpectatorDistance("fAIInteriorSpectatorDistance", 200.0f);
}   // namespace f4m_142b72b50

// @f4 0x142b72b90
namespace f4m_142b72b90 {
// src: PC_PDB_2019 0x1429dde50: fAILockDoorsSeenRecentlySeconds. One definition, two functions: its dynamic initializer 0x1429dde50 and its atexit
// destructor 0x142b72b90.
SettingT<GameSettingCollection> fAILockDoorsSeenRecentlySeconds("fAILockDoorsSeenRecentlySeconds", 5.0f);
}   // namespace f4m_142b72b90

// @f4 0x142b72bd0
namespace f4m_142b72bd0 {
// src: PC_PDB_2019 0x1429ddec0: fAIMarkerDestinationRadius. One definition, two functions: its dynamic initializer 0x1429ddec0 and its atexit
// destructor 0x142b72bd0.
SettingT<GameSettingCollection> fAIMarkerDestinationRadius("fAIMarkerDestinationRadius", 25.0f);
}   // namespace f4m_142b72bd0

// @f4 0x142b72c10
namespace f4m_142b72c10 {
// src: PC_PDB_2019 0x1429ddf30: fAIMaxAngleRangeMovingToStartSceneDialogue. One definition, two functions: its dynamic initializer 0x1429ddf30 and its atexit
// destructor 0x142b72c10.
SettingT<GameSettingCollection> fAIMaxAngleRangeMovingToStartSceneDialogue("fAIMaxAngleRangeMovingToStartSceneDialogue", 80.0f);
}   // namespace f4m_142b72c10

// @f4 0x142b72c50
namespace f4m_142b72c50 {
// src: PC_PDB_2019 0x1429ddfa0: fAIMaxAngleRangeToStartSceneDialogue. One definition, two functions: its dynamic initializer 0x1429ddfa0 and its atexit
// destructor 0x142b72c50.
SettingT<GameSettingCollection> fAIMaxAngleRangeToStartSceneDialogue("fAIMinAngleRangeToStartSceneDialogue", 10.0f);
}   // namespace f4m_142b72c50

// @f4 0x142b72c90
namespace f4m_142b72c90 {
// src: PC_PDB_2019 0x1429de010: fAIMaxHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429de010 and its atexit
// destructor 0x142b72c90.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistance("fAIMaxHeadTrackDistance", 400.0f);
}   // namespace f4m_142b72c90

// @f4 0x142b72cd0
namespace f4m_142b72cd0 {
// src: PC_PDB_2019 0x1429de080: fAIMaxHeadTrackDistanceFar. One definition, two functions: its dynamic initializer 0x1429de080 and its atexit
// destructor 0x142b72cd0.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFar("fAIMaxHeadTrackDistanceFar", 3000.0f);
}   // namespace f4m_142b72cd0

// @f4 0x142b72d10
namespace f4m_142b72d10 {
// src: PC_PDB_2019 0x1429de0f0: fAIMaxHeadTrackDistanceFromPC. One definition, two functions: its dynamic initializer 0x1429de0f0 and its atexit
// destructor 0x142b72d10.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFromPC("fAIMaxHeadTrackDistanceFromPC", 2000.0f);
}   // namespace f4m_142b72d10

// @f4 0x142b72d50
namespace f4m_142b72d50 {
// src: PC_PDB_2019 0x1429de160: fAIMaxHeadTrackDistanceWhileMoving. One definition, two functions: its dynamic initializer 0x1429de160 and its atexit
// destructor 0x142b72d50.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceWhileMoving("fAIMaxHeadTrackDistanceWhileMoving", 250.0f);
}   // namespace f4m_142b72d50

// @f4 0x142b72d90
namespace f4m_142b72d90 {
// src: PC_PDB_2019 0x1429de1d0: fAIMaxLargeCreatureHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429de1d0 and its atexit
// destructor 0x142b72d90.
SettingT<GameSettingCollection> fAIMaxLargeCreatureHeadTrackDistance("fAIMaxLargeCreatureHeadTrackDistance", 12000.0f);
}   // namespace f4m_142b72d90

// @f4 0x142b72dd0
namespace f4m_142b72dd0 {
// src: PC_PDB_2019 0x1429de240: fAIMaxRangeOverrideMod. One definition, two functions: its dynamic initializer 0x1429de240 and its atexit
// destructor 0x142b72dd0.
SettingT<GameSettingCollection> fAIMaxRangeOverrideMod("fAIMaxRangeOverrideMod", 2.0f);
}   // namespace f4m_142b72dd0

// @f4 0x142b72e10
namespace f4m_142b72e10 {
// src: PC_PDB_2019 0x1429de2b0: fAIMaxWanderTime. One definition, two functions: its dynamic initializer 0x1429de2b0 and its atexit
// destructor 0x142b72e10.
SettingT<GameSettingCollection> fAIMaxWanderTime("fAIMaxWanderTime", 100.0f);
}   // namespace f4m_142b72e10

// @f4 0x142b72e50
namespace f4m_142b72e50 {
// src: PC_PDB_2019 0x1429de320: fAIMinGreetingDistance. One definition, two functions: its dynamic initializer 0x1429de320 and its atexit
// destructor 0x142b72e50.
SettingT<GameSettingCollection> fAIMinGreetingDistance("fAIMinGreetingDistance", 150.0f);
}   // namespace f4m_142b72e50

// @f4 0x142b72e90
namespace f4m_142b72e90 {
// src: PC_PDB_2019 0x1429de390: fAIMinLocationHeight. One definition, two functions: its dynamic initializer 0x1429de390 and its atexit
// destructor 0x142b72e90.
SettingT<GameSettingCollection> fAIMinLocationHeight("fAIMinLocationHeight", 100.0f);
}   // namespace f4m_142b72e90

// @f4 0x142b72ed0
namespace f4m_142b72ed0 {
// src: PC_PDB_2019 0x1429de400: fAIMinRangeOverrideMod. One definition, two functions: its dynamic initializer 0x1429de400 and its atexit
// destructor 0x142b72ed0.
SettingT<GameSettingCollection> fAIMinRangeOverrideMod("fAIMinRangeOverrideMod", 0.5f);
}   // namespace f4m_142b72ed0

// @f4 0x142b72f10
namespace f4m_142b72f10 {
// src: PC_PDB_2019 0x1429de470: fAIMoveCommandTimer. One definition, two functions: its dynamic initializer 0x1429de470 and its atexit
// destructor 0x142b72f10.
SettingT<GameSettingCollection> fAIMoveCommandTimer("fAIMoveCommandTimer", 20.0f);
}   // namespace f4m_142b72f10

// @f4 0x142b72f50
namespace f4m_142b72f50 {
// src: PC_PDB_2019 0x1429de4e0: fAIMoveDistanceToRecalcFollowPath. One definition, two functions: its dynamic initializer 0x1429de4e0 and its atexit
// destructor 0x142b72f50.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcFollowPath("fAIMoveDistanceToRecalcFollowPath", 300.0f);
}   // namespace f4m_142b72f50

// @f4 0x142b72f90
namespace f4m_142b72f90 {
// src: PC_PDB_2019 0x1429de550: fAIMoveDistanceToRecalcTravelPath. One definition, two functions: its dynamic initializer 0x1429de550 and its atexit
// destructor 0x142b72f90.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcTravelPath("fAIMoveDistanceToRecalcTravelPath", 300.0f);
}   // namespace f4m_142b72f90

// @f4 0x142b72fd0
namespace f4m_142b72fd0 {
// src: PC_PDB_2019 0x1429de5c0: fAIMoveDistanceToRecalcTravelToActor. One definition, two functions: its dynamic initializer 0x1429de5c0 and its atexit
// destructor 0x142b72fd0.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcTravelToActor("fAIMoveDistanceToRecalcTravelToActor", 100.0f);
}   // namespace f4m_142b72fd0
