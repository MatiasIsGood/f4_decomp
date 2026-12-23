// src/f4staging/f4blk_1429d0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429de010
namespace f4m_1429de010 {
// src: PC_PDB_2019 0x1429de010: fAIMaxHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429de010 and its atexit
// destructor 0x142b72c90.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistance("fAIMaxHeadTrackDistance", 400.0f);
}   // namespace f4m_1429de010

// @f4 0x1429de080
namespace f4m_1429de080 {
// src: PC_PDB_2019 0x1429de080: fAIMaxHeadTrackDistanceFar. One definition, two functions: its dynamic initializer 0x1429de080 and its atexit
// destructor 0x142b72cd0.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFar("fAIMaxHeadTrackDistanceFar", 3000.0f);
}   // namespace f4m_1429de080

// @f4 0x1429de0f0
namespace f4m_1429de0f0 {
// src: PC_PDB_2019 0x1429de0f0: fAIMaxHeadTrackDistanceFromPC. One definition, two functions: its dynamic initializer 0x1429de0f0 and its atexit
// destructor 0x142b72d10.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFromPC("fAIMaxHeadTrackDistanceFromPC", 2000.0f);
}   // namespace f4m_1429de0f0

// @f4 0x1429de160
namespace f4m_1429de160 {
// src: PC_PDB_2019 0x1429de160: fAIMaxHeadTrackDistanceWhileMoving. One definition, two functions: its dynamic initializer 0x1429de160 and its atexit
// destructor 0x142b72d50.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceWhileMoving("fAIMaxHeadTrackDistanceWhileMoving", 250.0f);
}   // namespace f4m_1429de160

// @f4 0x1429de1d0
namespace f4m_1429de1d0 {
// src: PC_PDB_2019 0x1429de1d0: fAIMaxLargeCreatureHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429de1d0 and its atexit
// destructor 0x142b72d90.
SettingT<GameSettingCollection> fAIMaxLargeCreatureHeadTrackDistance("fAIMaxLargeCreatureHeadTrackDistance", 12000.0f);
}   // namespace f4m_1429de1d0

// @f4 0x1429de240
namespace f4m_1429de240 {
// src: PC_PDB_2019 0x1429de240: fAIMaxRangeOverrideMod. One definition, two functions: its dynamic initializer 0x1429de240 and its atexit
// destructor 0x142b72dd0.
SettingT<GameSettingCollection> fAIMaxRangeOverrideMod("fAIMaxRangeOverrideMod", 2.0f);
}   // namespace f4m_1429de240

// @f4 0x1429de2b0
namespace f4m_1429de2b0 {
// src: PC_PDB_2019 0x1429de2b0: fAIMaxWanderTime. One definition, two functions: its dynamic initializer 0x1429de2b0 and its atexit
// destructor 0x142b72e10.
SettingT<GameSettingCollection> fAIMaxWanderTime("fAIMaxWanderTime", 100.0f);
}   // namespace f4m_1429de2b0

// @f4 0x1429de320
namespace f4m_1429de320 {
// src: PC_PDB_2019 0x1429de320: fAIMinGreetingDistance. One definition, two functions: its dynamic initializer 0x1429de320 and its atexit
// destructor 0x142b72e50.
SettingT<GameSettingCollection> fAIMinGreetingDistance("fAIMinGreetingDistance", 150.0f);
}   // namespace f4m_1429de320

// @f4 0x1429de390
namespace f4m_1429de390 {
// src: PC_PDB_2019 0x1429de390: fAIMinLocationHeight. One definition, two functions: its dynamic initializer 0x1429de390 and its atexit
// destructor 0x142b72e90.
SettingT<GameSettingCollection> fAIMinLocationHeight("fAIMinLocationHeight", 100.0f);
}   // namespace f4m_1429de390

// @f4 0x1429de400
namespace f4m_1429de400 {
// src: PC_PDB_2019 0x1429de400: fAIMinRangeOverrideMod. One definition, two functions: its dynamic initializer 0x1429de400 and its atexit
// destructor 0x142b72ed0.
SettingT<GameSettingCollection> fAIMinRangeOverrideMod("fAIMinRangeOverrideMod", 0.5f);
}   // namespace f4m_1429de400

// @f4 0x1429de470
namespace f4m_1429de470 {
// src: PC_PDB_2019 0x1429de470: fAIMoveCommandTimer. One definition, two functions: its dynamic initializer 0x1429de470 and its atexit
// destructor 0x142b72f10.
SettingT<GameSettingCollection> fAIMoveCommandTimer("fAIMoveCommandTimer", 20.0f);
}   // namespace f4m_1429de470

// @f4 0x1429de4e0
namespace f4m_1429de4e0 {
// src: PC_PDB_2019 0x1429de4e0: fAIMoveDistanceToRecalcFollowPath. One definition, two functions: its dynamic initializer 0x1429de4e0 and its atexit
// destructor 0x142b72f50.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcFollowPath("fAIMoveDistanceToRecalcFollowPath", 300.0f);
}   // namespace f4m_1429de4e0

// @f4 0x1429de550
namespace f4m_1429de550 {
// src: PC_PDB_2019 0x1429de550: fAIMoveDistanceToRecalcTravelPath. One definition, two functions: its dynamic initializer 0x1429de550 and its atexit
// destructor 0x142b72f90.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcTravelPath("fAIMoveDistanceToRecalcTravelPath", 300.0f);
}   // namespace f4m_1429de550

// @f4 0x1429de5c0
namespace f4m_1429de5c0 {
// src: PC_PDB_2019 0x1429de5c0: fAIMoveDistanceToRecalcTravelToActor. One definition, two functions: its dynamic initializer 0x1429de5c0 and its atexit
// destructor 0x142b72fd0.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcTravelToActor("fAIMoveDistanceToRecalcTravelToActor", 100.0f);
}   // namespace f4m_1429de5c0

// @f4 0x1429de630
namespace f4m_1429de630 {
// src: PC_PDB_2019 0x1429de630: fAIPatrolHysteresisWidth. One definition, two functions: its dynamic initializer 0x1429de630 and its atexit
// destructor 0x142b73010.
SettingT<GameSettingCollection> fAIPatrolHysteresisWidth("fAIPatrolHysteresisWidth", 25.0f);
}   // namespace f4m_1429de630

// @f4 0x1429de6a0
namespace f4m_1429de6a0 {
// src: PC_PDB_2019 0x1429de6a0: fAIPatrolMinSecondsAtNormalFurniture. One definition, two functions: its dynamic initializer 0x1429de6a0 and its atexit
// destructor 0x142b73050.
SettingT<GameSettingCollection> fAIPatrolMinSecondsAtNormalFurniture("fAIPatrolMinSecondsAtNormalFurniture", 0.0f);
}   // namespace f4m_1429de6a0

// @f4 0x1429de710
namespace f4m_1429de710 {
// src: PC_PDB_2019 0x1429de710: fAIPercentPCapSpokenRunEndResult. One definition, two functions: its dynamic initializer 0x1429de710 and its atexit
// destructor 0x142b73090.
SettingT<GameSettingCollection> fAIPercentPCapSpokenRunEndResult("fAIPercentPCapSpokenRunEndResult", 0.3f);
}   // namespace f4m_1429de710

// @f4 0x1429de780
namespace f4m_1429de780 {
// src: PC_PDB_2019 0x1429de780: fAIPercentSpokenRunEndResult. One definition, two functions: its dynamic initializer 0x1429de780 and its atexit
// destructor 0x142b730d0.
SettingT<GameSettingCollection> fAIPercentSpokenRunEndResult("fAIPercentSpokenRunEndResult", 0.3f);
}   // namespace f4m_1429de780

// @f4 0x1429de7f0
namespace f4m_1429de7f0 {
// src: PC_PDB_2019 0x1429de7f0: fAIPercentSpokenRunStartSceneEnd. One definition, two functions: its dynamic initializer 0x1429de7f0 and its atexit
// destructor 0x142b73110.
SettingT<GameSettingCollection> fAIPercentSpokenRunStartSceneEnd("fAIPercentSpokenRunStartSceneEnd", 0.5f);
}   // namespace f4m_1429de7f0

// @f4 0x1429de860
namespace f4m_1429de860 {
// src: PC_PDB_2019 0x1429de860: fAIPercentVoicePlayListenIdle. One definition, two functions: its dynamic initializer 0x1429de860 and its atexit
// destructor 0x142b73150.
SettingT<GameSettingCollection> fAIPercentVoicePlayListenIdle("fAIPercentVoicePlayListenIdle", 70.0f);
}   // namespace f4m_1429de860

// @f4 0x1429de8d0
namespace f4m_1429de8d0 {
// src: PC_PDB_2019 0x1429de8d0: fAIPursueDistanceLineOfSight. One definition, two functions: its dynamic initializer 0x1429de8d0 and its atexit
// destructor 0x142b73190.
SettingT<GameSettingCollection> fAIPursueDistanceLineOfSight("fAIPursueDistanceLineOfSight", 2500.0f);
}   // namespace f4m_1429de8d0

// @f4 0x1429de940
namespace f4m_1429de940 {
// src: PC_PDB_2019 0x1429de940: fAIRandomChancePlayerInterrupt. One definition, two functions: its dynamic initializer 0x1429de940 and its atexit
// destructor 0x142b731d0.
SettingT<GameSettingCollection> fAIRandomChancePlayerInterrupt("fAIRandomChancePlayerInterrupt", 100.0f);
}   // namespace f4m_1429de940

// @f4 0x1429de9b0
namespace f4m_1429de9b0 {
// src: PC_PDB_2019 0x1429de9b0: fAIRandomizeInitialLocationMinRadius. One definition, two functions: its dynamic initializer 0x1429de9b0 and its atexit
// destructor 0x142b73210.
SettingT<GameSettingCollection> fAIRandomizeInitialLocationMinRadius("fAIRandomizeInitialLocationMinRadius", 200.0f);
}   // namespace f4m_1429de9b0

// @f4 0x1429dea20
namespace f4m_1429dea20 {
// src: PC_PDB_2019 0x1429dea20: fAIRangeLineFormationSpacing. One definition, two functions: its dynamic initializer 0x1429dea20 and its atexit
// destructor 0x142b73250.
SettingT<GameSettingCollection> fAIRangeLineFormationSpacing("fAIRangeLineFormationSpacing", 50.0f);
}   // namespace f4m_1429dea20

// @f4 0x1429dea90
namespace f4m_1429dea90 {
// src: PC_PDB_2019 0x1429dea90: fAIRangeMinOffScreenRangingSpeed. One definition, two functions: its dynamic initializer 0x1429dea90 and its atexit
// destructor 0x142b73290.
SettingT<GameSettingCollection> fAIRangeMinOffScreenRangingSpeed("fAIRangeMinOffScreenRangingSpeed", 2.5f);
}   // namespace f4m_1429dea90

// @f4 0x1429deb70
namespace f4m_1429deb70 {
// src: PC_PDB_2019 0x1429deb70: fAIRangeStartIdlingCooldown. One definition, two functions: its dynamic initializer 0x1429deb70 and its atexit
// destructor 0x142b73310.
SettingT<GameSettingCollection> fAIRangeStartIdlingCooldown("fAIRangeStartIdlingCooldown", 15.0f);
}   // namespace f4m_1429deb70

// @f4 0x1429debe0
namespace f4m_1429debe0 {
// src: PC_PDB_2019 0x1429debe0: fAIRangeWaypointVelocityFactor. One definition, two functions: its dynamic initializer 0x1429debe0 and its atexit
// destructor 0x142b73350.
SettingT<GameSettingCollection> fAIRangeWaypointVelocityFactor("fAIRangeWaypointVelocityFactor", 2.0f);
}   // namespace f4m_1429debe0

// @f4 0x1429dec50
namespace f4m_1429dec50 {
// src: PC_PDB_2019 0x1429dec50: fAIReturnFaceTimer. One definition, two functions: its dynamic initializer 0x1429dec50 and its atexit
// destructor 0x142b73390.
SettingT<GameSettingCollection> fAIReturnFaceTimer("fAIReturnFaceTimer", 20.0f);
}   // namespace f4m_1429dec50

// @f4 0x1429decc0
namespace f4m_1429decc0 {
// src: PC_PDB_2019 0x1429decc0: fAIRevertToScriptTracking. One definition, two functions: its dynamic initializer 0x1429decc0 and its atexit
// destructor 0x142b733d0.
SettingT<GameSettingCollection> fAIRevertToScriptTracking("fAIRevertToScriptTracking", -3.0f);
}   // namespace f4m_1429decc0

// @f4 0x1429ded30
namespace f4m_1429ded30 {
// src: PC_PDB_2019 0x1429ded30: fAIShoutMinAimSeconds. One definition, two functions: its dynamic initializer 0x1429ded30 and its atexit
// destructor 0x142b73410.
SettingT<GameSettingCollection> fAIShoutMinAimSeconds("fAIShoutMinAimSeconds", 2.0f);
}   // namespace f4m_1429ded30

// @f4 0x1429deda0
namespace f4m_1429deda0 {
// src: PC_PDB_2019 0x1429deda0: fAIShoutRetryDelaySeconds. One definition, two functions: its dynamic initializer 0x1429deda0 and its atexit
// destructor 0x142b73450.
SettingT<GameSettingCollection> fAIShoutRetryDelaySeconds("fAIShoutRetryDelaySeconds", 4.0f);
}   // namespace f4m_1429deda0

// @f4 0x1429dee10
namespace f4m_1429dee10 {
// src: PC_PDB_2019 0x1429dee10: fAIShoutToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429dee10 and its atexit
// destructor 0x142b73490.
SettingT<GameSettingCollection> fAIShoutToleranceDegrees("fAIShoutToleranceDegrees", 5.0f);
}   // namespace f4m_1429dee10

// @f4 0x1429dee80
namespace f4m_1429dee80 {
// src: PC_PDB_2019 0x1429dee80: fAISocialRadiusToTriggerConversation. One definition, two functions: its dynamic initializer 0x1429dee80 and its atexit
// destructor 0x142b734d0.
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversation("fAISocialRadiusToTriggerConversation", 900.0f);
}   // namespace f4m_1429dee80

// @f4 0x1429deef0
namespace f4m_1429deef0 {
// src: PC_PDB_2019 0x1429deef0: fAISocialRadiusToTriggerConversationInterior. One definition, two functions: its dynamic initializer 0x1429deef0 and its atexit
// destructor 0x142b73510.
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversationInterior("fAISocialRadiusToTriggerConversationInterior", 500.0f);
}   // namespace f4m_1429deef0

// @f4 0x1429def60
namespace f4m_1429def60 {
// src: PC_PDB_2019 0x1429def60: fAISocialTimerForConversationsMax. One definition, two functions: its dynamic initializer 0x1429def60 and its atexit
// destructor 0x142b73550.
SettingT<GameSettingCollection> fAISocialTimerForConversationsMax("fAISocialTimerForConversationsMax", 30.0f);
}   // namespace f4m_1429def60

// @f4 0x1429defd0
namespace f4m_1429defd0 {
// src: PC_PDB_2019 0x1429defd0: fAISocialTimerForConversationsMin. One definition, two functions: its dynamic initializer 0x1429defd0 and its atexit
// destructor 0x142b73590.
SettingT<GameSettingCollection> fAISocialTimerForConversationsMin("fAISocialTimerForConversationsMin", 5.0f);
}   // namespace f4m_1429defd0
