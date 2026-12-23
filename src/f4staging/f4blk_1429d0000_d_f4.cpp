// src/f4staging/f4blk_1429d0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429dd050
namespace f4m_1429dd050 {
// src: PC_PDB_2019 0x1429dd050: fAIFindBedChairsDistance. One definition, two functions: its dynamic initializer 0x1429dd050 and its atexit
// destructor 0x142b72390.
SettingT<GameSettingCollection> fAIFindBedChairsDistance("fAIFindBedChairsDistance", 8000.0f);
}   // namespace f4m_1429dd050

// @f4 0x1429dd0c0
namespace f4m_1429dd0c0 {
// src: PC_PDB_2019 0x1429dd0c0: fAIForceGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dd0c0 and its atexit
// destructor 0x142b723d0.
SettingT<GameSettingCollection> fAIForceGreetingTimer("fAIForceGreetingTimer", 3.0f);
}   // namespace f4m_1429dd0c0

// @f4 0x1429dd1a0
namespace f4m_1429dd1a0 {
// src: PC_PDB_2019 0x1429dd1a0: fAIGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dd1a0 and its atexit
// destructor 0x142b72450.
SettingT<GameSettingCollection> fAIGreetingTimer("fAIGreetingTimer", 20.0f);
}   // namespace f4m_1429dd1a0

// @f4 0x1429dd210
namespace f4m_1429dd210 {
// src: PC_PDB_2019 0x1429dd210: fAIHeadTrackDialogueOffsetRandomValue. One definition, two functions: its dynamic initializer 0x1429dd210 and its atexit
// destructor 0x142b72490.
SettingT<GameSettingCollection> fAIHeadTrackDialogueOffsetRandomValue("fAIHeadTrackDialogueOffsetRandomValue", 30.0f);
}   // namespace f4m_1429dd210

// @f4 0x1429dd280
namespace f4m_1429dd280 {
// src: PC_PDB_2019 0x1429dd280: fAIHeadTrackDialoguePickNewOffsetTimer. One definition, two functions: its dynamic initializer 0x1429dd280 and its atexit
// destructor 0x142b724d0.
SettingT<GameSettingCollection> fAIHeadTrackDialoguePickNewOffsetTimer("fAIHeadTrackDialoguePickNewOffsetTimer", 5.0f);
}   // namespace f4m_1429dd280

// @f4 0x1429dd2f0
namespace f4m_1429dd2f0 {
// src: PC_PDB_2019 0x1429dd2f0: fAIHeadTrackDialogueResetPositionTimer. One definition, two functions: its dynamic initializer 0x1429dd2f0 and its atexit
// destructor 0x142b72510.
SettingT<GameSettingCollection> fAIHeadTrackDialogueResetPositionTimer("fAIHeadTrackDialogueResetPositionTimer", 10.0f);
}   // namespace f4m_1429dd2f0

// @f4 0x1429dd360
namespace f4m_1429dd360 {
// src: PC_PDB_2019 0x1429dd360: fAIHeadTrackDialogueStayInOffsetMax. One definition, two functions: its dynamic initializer 0x1429dd360 and its atexit
// destructor 0x142b72550.
SettingT<GameSettingCollection> fAIHeadTrackDialogueStayInOffsetMax("fAIHeadTrackDialogueStayInOffsetMax", 4.0f);
}   // namespace f4m_1429dd360

// @f4 0x1429dd3d0
namespace f4m_1429dd3d0 {
// src: PC_PDB_2019 0x1429dd3d0: fAIHeadTrackDialogueStayInOffsetMin. One definition, two functions: its dynamic initializer 0x1429dd3d0 and its atexit
// destructor 0x142b72590.
SettingT<GameSettingCollection> fAIHeadTrackDialogueStayInOffsetMin("fAIHeadTrackDialogueStayInOffsetMin", 1.0f);
}   // namespace f4m_1429dd3d0

// @f4 0x1429dd440
namespace f4m_1429dd440 {
// src: PC_PDB_2019 0x1429dd440: fAIHeadTrackOffsetRandomValueMax. One definition, two functions: its dynamic initializer 0x1429dd440 and its atexit
// destructor 0x142b725d0.
SettingT<GameSettingCollection> fAIHeadTrackOffsetRandomValueMax("fAIHeadTrackOffsetRandomValueMax", 60.0f);
}   // namespace f4m_1429dd440

// @f4 0x1429dd4b0
namespace f4m_1429dd4b0 {
// src: PC_PDB_2019 0x1429dd4b0: fAIHeadTrackOffsetRandomValueMin. One definition, two functions: its dynamic initializer 0x1429dd4b0 and its atexit
// destructor 0x142b72610.
SettingT<GameSettingCollection> fAIHeadTrackOffsetRandomValueMin("fAIHeadTrackOffsetRandomValueMin", 30.0f);
}   // namespace f4m_1429dd4b0

// @f4 0x1429dd520
namespace f4m_1429dd520 {
// src: PC_PDB_2019 0x1429dd520: fAIHeadTrackPickNewOffsetTimer. One definition, two functions: its dynamic initializer 0x1429dd520 and its atexit
// destructor 0x142b72650.
SettingT<GameSettingCollection> fAIHeadTrackPickNewOffsetTimer("fAIHeadTrackPickNewOffsetTimer", 2.0f);
}   // namespace f4m_1429dd520

// @f4 0x1429dd590
namespace f4m_1429dd590 {
// src: PC_PDB_2019 0x1429dd590: fAIHeadTrackResetPositionTimer. One definition, two functions: its dynamic initializer 0x1429dd590 and its atexit
// destructor 0x142b72690.
SettingT<GameSettingCollection> fAIHeadTrackResetPositionTimer("fAIHeadTrackResetPositionTimer", 10.0f);
}   // namespace f4m_1429dd590

// @f4 0x1429dd670
namespace f4m_1429dd670 {
// src: PC_PDB_2019 0x1429dd670: fAIHeadTrackStayInOffsetMin. One definition, two functions: its dynamic initializer 0x1429dd670 and its atexit
// destructor 0x142b72710.
SettingT<GameSettingCollection> fAIHeadTrackStayInOffsetMin("fAIHeadTrackStayInOffsetMin", 3.0f);
}   // namespace f4m_1429dd670

// @f4 0x1429dd6e0
namespace f4m_1429dd6e0 {
// src: PC_PDB_2019 0x1429dd6e0: fAIHelloTimer. One definition, two functions: its dynamic initializer 0x1429dd6e0 and its atexit
// destructor 0x142b72750.
SettingT<GameSettingCollection> fAIHelloTimer("fAIHelloTimer", 5.0f);
}   // namespace f4m_1429dd6e0

// @f4 0x1429dd750
namespace f4m_1429dd750 {
// src: PC_PDB_2019 0x1429dd750: fAIHoldDefaultHeadTrackTimer. One definition, two functions: its dynamic initializer 0x1429dd750 and its atexit
// destructor 0x142b72790.
SettingT<GameSettingCollection> fAIHoldDefaultHeadTrackTimer("fAIHoldDefaultHeadTrackTimer", 5.0f);
}   // namespace f4m_1429dd750

// @f4 0x1429dd7c0
namespace f4m_1429dd7c0 {
// src: PC_PDB_2019 0x1429dd7c0: fAIHorseSearchDistance. One definition, two functions: its dynamic initializer 0x1429dd7c0 and its atexit
// destructor 0x142b727d0.
SettingT<GameSettingCollection> fAIHorseSearchDistance("fAIHorseSearchDistance", 3000.0f);
}   // namespace f4m_1429dd7c0

// @f4 0x1429dd830
namespace f4m_1429dd830 {
// src: PC_PDB_2019 0x1429dd830: fAIIdleAnimationDistance. One definition, two functions: its dynamic initializer 0x1429dd830 and its atexit
// destructor 0x142b72810.
SettingT<GameSettingCollection> fAIIdleAnimationDistance("fAIIdleAnimationDistance", 2000.0f);
}   // namespace f4m_1429dd830

// @f4 0x1429dd8a0
namespace f4m_1429dd8a0 {
// src: PC_PDB_2019 0x1429dd8a0: fAIIdleAnimationLargeCreatureDistanceMult. One definition, two functions: its dynamic initializer 0x1429dd8a0 and its atexit
// destructor 0x142b72850.
SettingT<GameSettingCollection> fAIIdleAnimationLargeCreatureDistanceMult("fAIIdleAnimationLargeCreatureDistanceMult", 3.0f);
}   // namespace f4m_1429dd8a0

// @f4 0x1429dd910
namespace f4m_1429dd910 {
// src: PC_PDB_2019 0x1429dd910: fAIIdleChatterDistance. One definition, two functions: its dynamic initializer 0x1429dd910 and its atexit
// destructor 0x142b72890.
SettingT<GameSettingCollection> fAIIdleChatterDistance("fAIIdleChatterDistance", 1000.0f);
}   // namespace f4m_1429dd910

// @f4 0x1429dd980
namespace f4m_1429dd980 {
// src: PC_PDB_2019 0x1429dd980: fAIIdleWaitTime. One definition, two functions: its dynamic initializer 0x1429dd980 and its atexit
// destructor 0x142b728d0.
SettingT<GameSettingCollection> fAIIdleWaitTime("fAIIdleWaitTime", 1.0f);
}   // namespace f4m_1429dd980

// @f4 0x1429dd9f0
namespace f4m_1429dd9f0 {
// src: PC_PDB_2019 0x1429dd9f0: fAIIdleWaitTimeComplexScene. One definition, two functions: its dynamic initializer 0x1429dd9f0 and its atexit
// destructor 0x142b72910.
SettingT<GameSettingCollection> fAIIdleWaitTimeComplexScene("fAIIdleWaitTimeComplexScene", 3.0f);
}   // namespace f4m_1429dd9f0

// @f4 0x1429dda60
namespace f4m_1429dda60 {
// src: PC_PDB_2019 0x1429dda60: fAIInDialogueCameraPlayerDistanceEntry. One definition, two functions: its dynamic initializer 0x1429dda60 and its atexit
// destructor 0x142b72950.
SettingT<GameSettingCollection> fAIInDialogueCameraPlayerDistanceEntry("fAIInDialogueCameraPlayerDistanceEntry", 250.0f);
}   // namespace f4m_1429dda60

// @f4 0x1429ddad0
namespace f4m_1429ddad0 {
// src: PC_PDB_2019 0x1429ddad0: fAIInDialogueCameraPlayerDistanceExit. One definition, two functions: its dynamic initializer 0x1429ddad0 and its atexit
// destructor 0x142b72990.
SettingT<GameSettingCollection> fAIInDialogueCameraPlayerDistanceExit("fAIInDialogueCameraPlayerDistanceExit", 300.0f);
}   // namespace f4m_1429ddad0

// @f4 0x1429ddb40
namespace f4m_1429ddb40 {
// src: PC_PDB_2019 0x1429ddb40: fAIInDialogueModeSlowDownPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ddb40 and its atexit
// destructor 0x142b729d0.
SettingT<GameSettingCollection> fAIInDialogueModeSlowDownPlayerDistance("fAIInDialogueModeSlowDownPlayerDistance", 190.0f);
}   // namespace f4m_1429ddb40

// @f4 0x1429ddc90
namespace f4m_1429ddc90 {
// src: PC_PDB_2019 0x1429ddc90: fAIInspectCommandTimer. One definition, two functions: its dynamic initializer 0x1429ddc90 and its atexit
// destructor 0x142b72a90.
SettingT<GameSettingCollection> fAIInspectCommandTimer("fAIInspectCommandTimer", 5.0f);
}   // namespace f4m_1429ddc90

// @f4 0x1429ddd00
namespace f4m_1429ddd00 {
// src: PC_PDB_2019 0x1429ddd00: fAIInteriorHeadTrackMult. One definition, two functions: its dynamic initializer 0x1429ddd00 and its atexit
// destructor 0x142b72ad0.
SettingT<GameSettingCollection> fAIInteriorHeadTrackMult("fAIInteriorHeadTrackMult", 0.5f);
}   // namespace f4m_1429ddd00

// @f4 0x1429ddde0
namespace f4m_1429ddde0 {
// src: PC_PDB_2019 0x1429ddde0: fAIInteriorSpectatorDistance. One definition, two functions: its dynamic initializer 0x1429ddde0 and its atexit
// destructor 0x142b72b50.
SettingT<GameSettingCollection> fAIInteriorSpectatorDistance("fAIInteriorSpectatorDistance", 200.0f);
}   // namespace f4m_1429ddde0

// @f4 0x1429dde50
namespace f4m_1429dde50 {
// src: PC_PDB_2019 0x1429dde50: fAILockDoorsSeenRecentlySeconds. One definition, two functions: its dynamic initializer 0x1429dde50 and its atexit
// destructor 0x142b72b90.
SettingT<GameSettingCollection> fAILockDoorsSeenRecentlySeconds("fAILockDoorsSeenRecentlySeconds", 5.0f);
}   // namespace f4m_1429dde50

// @f4 0x1429ddec0
namespace f4m_1429ddec0 {
// src: PC_PDB_2019 0x1429ddec0: fAIMarkerDestinationRadius. One definition, two functions: its dynamic initializer 0x1429ddec0 and its atexit
// destructor 0x142b72bd0.
SettingT<GameSettingCollection> fAIMarkerDestinationRadius("fAIMarkerDestinationRadius", 25.0f);
}   // namespace f4m_1429ddec0

// @f4 0x1429ddf30
namespace f4m_1429ddf30 {
// src: PC_PDB_2019 0x1429ddf30: fAIMaxAngleRangeMovingToStartSceneDialogue. One definition, two functions: its dynamic initializer 0x1429ddf30 and its atexit
// destructor 0x142b72c10.
SettingT<GameSettingCollection> fAIMaxAngleRangeMovingToStartSceneDialogue("fAIMaxAngleRangeMovingToStartSceneDialogue", 80.0f);
}   // namespace f4m_1429ddf30

// @f4 0x1429ddfa0
namespace f4m_1429ddfa0 {
// src: PC_PDB_2019 0x1429ddfa0: fAIMaxAngleRangeToStartSceneDialogue. One definition, two functions: its dynamic initializer 0x1429ddfa0 and its atexit
// destructor 0x142b72c50.
SettingT<GameSettingCollection> fAIMaxAngleRangeToStartSceneDialogue("fAIMinAngleRangeToStartSceneDialogue", 10.0f);
}   // namespace f4m_1429ddfa0
