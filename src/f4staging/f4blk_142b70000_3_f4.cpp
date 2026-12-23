// src/f4staging/f4blk_142b70000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b73010
namespace f4m_142b73010 {
// src: PC_PDB_2019 0x1429de630: fAIPatrolHysteresisWidth. One definition, two functions: its dynamic initializer 0x1429de630 and its atexit
// destructor 0x142b73010.
SettingT<GameSettingCollection> fAIPatrolHysteresisWidth("fAIPatrolHysteresisWidth", 25.0f);
}   // namespace f4m_142b73010

// @f4 0x142b73050
namespace f4m_142b73050 {
// src: PC_PDB_2019 0x1429de6a0: fAIPatrolMinSecondsAtNormalFurniture. One definition, two functions: its dynamic initializer 0x1429de6a0 and its atexit
// destructor 0x142b73050.
SettingT<GameSettingCollection> fAIPatrolMinSecondsAtNormalFurniture("fAIPatrolMinSecondsAtNormalFurniture", 0.0f);
}   // namespace f4m_142b73050

// @f4 0x142b73090
namespace f4m_142b73090 {
// src: PC_PDB_2019 0x1429de710: fAIPercentPCapSpokenRunEndResult. One definition, two functions: its dynamic initializer 0x1429de710 and its atexit
// destructor 0x142b73090.
SettingT<GameSettingCollection> fAIPercentPCapSpokenRunEndResult("fAIPercentPCapSpokenRunEndResult", 0.3f);
}   // namespace f4m_142b73090

// @f4 0x142b730d0
namespace f4m_142b730d0 {
// src: PC_PDB_2019 0x1429de780: fAIPercentSpokenRunEndResult. One definition, two functions: its dynamic initializer 0x1429de780 and its atexit
// destructor 0x142b730d0.
SettingT<GameSettingCollection> fAIPercentSpokenRunEndResult("fAIPercentSpokenRunEndResult", 0.3f);
}   // namespace f4m_142b730d0

// @f4 0x142b73110
namespace f4m_142b73110 {
// src: PC_PDB_2019 0x1429de7f0: fAIPercentSpokenRunStartSceneEnd. One definition, two functions: its dynamic initializer 0x1429de7f0 and its atexit
// destructor 0x142b73110.
SettingT<GameSettingCollection> fAIPercentSpokenRunStartSceneEnd("fAIPercentSpokenRunStartSceneEnd", 0.5f);
}   // namespace f4m_142b73110

// @f4 0x142b73150
namespace f4m_142b73150 {
// src: PC_PDB_2019 0x1429de860: fAIPercentVoicePlayListenIdle. One definition, two functions: its dynamic initializer 0x1429de860 and its atexit
// destructor 0x142b73150.
SettingT<GameSettingCollection> fAIPercentVoicePlayListenIdle("fAIPercentVoicePlayListenIdle", 70.0f);
}   // namespace f4m_142b73150

// @f4 0x142b73190
namespace f4m_142b73190 {
// src: PC_PDB_2019 0x1429de8d0: fAIPursueDistanceLineOfSight. One definition, two functions: its dynamic initializer 0x1429de8d0 and its atexit
// destructor 0x142b73190.
SettingT<GameSettingCollection> fAIPursueDistanceLineOfSight("fAIPursueDistanceLineOfSight", 2500.0f);
}   // namespace f4m_142b73190

// @f4 0x142b731d0
namespace f4m_142b731d0 {
// src: PC_PDB_2019 0x1429de940: fAIRandomChancePlayerInterrupt. One definition, two functions: its dynamic initializer 0x1429de940 and its atexit
// destructor 0x142b731d0.
SettingT<GameSettingCollection> fAIRandomChancePlayerInterrupt("fAIRandomChancePlayerInterrupt", 100.0f);
}   // namespace f4m_142b731d0

// @f4 0x142b73210
namespace f4m_142b73210 {
// src: PC_PDB_2019 0x1429de9b0: fAIRandomizeInitialLocationMinRadius. One definition, two functions: its dynamic initializer 0x1429de9b0 and its atexit
// destructor 0x142b73210.
SettingT<GameSettingCollection> fAIRandomizeInitialLocationMinRadius("fAIRandomizeInitialLocationMinRadius", 200.0f);
}   // namespace f4m_142b73210

// @f4 0x142b73250
namespace f4m_142b73250 {
// src: PC_PDB_2019 0x1429dea20: fAIRangeLineFormationSpacing. One definition, two functions: its dynamic initializer 0x1429dea20 and its atexit
// destructor 0x142b73250.
SettingT<GameSettingCollection> fAIRangeLineFormationSpacing("fAIRangeLineFormationSpacing", 50.0f);
}   // namespace f4m_142b73250

// @f4 0x142b73290
namespace f4m_142b73290 {
// src: PC_PDB_2019 0x1429dea90: fAIRangeMinOffScreenRangingSpeed. One definition, two functions: its dynamic initializer 0x1429dea90 and its atexit
// destructor 0x142b73290.
SettingT<GameSettingCollection> fAIRangeMinOffScreenRangingSpeed("fAIRangeMinOffScreenRangingSpeed", 2.5f);
}   // namespace f4m_142b73290

// @f4 0x142b732d0
namespace f4m_142b732d0 {
// src: PC_PDB_2019 0x1429deb00: fAIRangeSideSwitchCooldown. One definition, two functions: its dynamic initializer 0x1429deb00 and its atexit
// destructor 0x142b732d0.
SettingT<GameSettingCollection> fAIRangeSideSwitchCooldown("fAIRangeSideSwitchCooldown", 5.0f);
}   // namespace f4m_142b732d0

// @f4 0x142b73310
namespace f4m_142b73310 {
// src: PC_PDB_2019 0x1429deb70: fAIRangeStartIdlingCooldown. One definition, two functions: its dynamic initializer 0x1429deb70 and its atexit
// destructor 0x142b73310.
SettingT<GameSettingCollection> fAIRangeStartIdlingCooldown("fAIRangeStartIdlingCooldown", 15.0f);
}   // namespace f4m_142b73310

// @f4 0x142b73350
namespace f4m_142b73350 {
// src: PC_PDB_2019 0x1429debe0: fAIRangeWaypointVelocityFactor. One definition, two functions: its dynamic initializer 0x1429debe0 and its atexit
// destructor 0x142b73350.
SettingT<GameSettingCollection> fAIRangeWaypointVelocityFactor("fAIRangeWaypointVelocityFactor", 2.0f);
}   // namespace f4m_142b73350

// @f4 0x142b73390
namespace f4m_142b73390 {
// src: PC_PDB_2019 0x1429dec50: fAIReturnFaceTimer. One definition, two functions: its dynamic initializer 0x1429dec50 and its atexit
// destructor 0x142b73390.
SettingT<GameSettingCollection> fAIReturnFaceTimer("fAIReturnFaceTimer", 20.0f);
}   // namespace f4m_142b73390

// @f4 0x142b733d0
namespace f4m_142b733d0 {
// src: PC_PDB_2019 0x1429decc0: fAIRevertToScriptTracking. One definition, two functions: its dynamic initializer 0x1429decc0 and its atexit
// destructor 0x142b733d0.
SettingT<GameSettingCollection> fAIRevertToScriptTracking("fAIRevertToScriptTracking", -3.0f);
}   // namespace f4m_142b733d0

// @f4 0x142b73410
namespace f4m_142b73410 {
// src: PC_PDB_2019 0x1429ded30: fAIShoutMinAimSeconds. One definition, two functions: its dynamic initializer 0x1429ded30 and its atexit
// destructor 0x142b73410.
SettingT<GameSettingCollection> fAIShoutMinAimSeconds("fAIShoutMinAimSeconds", 2.0f);
}   // namespace f4m_142b73410

// @f4 0x142b73450
namespace f4m_142b73450 {
// src: PC_PDB_2019 0x1429deda0: fAIShoutRetryDelaySeconds. One definition, two functions: its dynamic initializer 0x1429deda0 and its atexit
// destructor 0x142b73450.
SettingT<GameSettingCollection> fAIShoutRetryDelaySeconds("fAIShoutRetryDelaySeconds", 4.0f);
}   // namespace f4m_142b73450

// @f4 0x142b73490
namespace f4m_142b73490 {
// src: PC_PDB_2019 0x1429dee10: fAIShoutToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429dee10 and its atexit
// destructor 0x142b73490.
SettingT<GameSettingCollection> fAIShoutToleranceDegrees("fAIShoutToleranceDegrees", 5.0f);
}   // namespace f4m_142b73490

// @f4 0x142b734d0
namespace f4m_142b734d0 {
// src: PC_PDB_2019 0x1429dee80: fAISocialRadiusToTriggerConversation. One definition, two functions: its dynamic initializer 0x1429dee80 and its atexit
// destructor 0x142b734d0.
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversation("fAISocialRadiusToTriggerConversation", 900.0f);
}   // namespace f4m_142b734d0

// @f4 0x142b73510
namespace f4m_142b73510 {
// src: PC_PDB_2019 0x1429deef0: fAISocialRadiusToTriggerConversationInterior. One definition, two functions: its dynamic initializer 0x1429deef0 and its atexit
// destructor 0x142b73510.
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversationInterior("fAISocialRadiusToTriggerConversationInterior", 500.0f);
}   // namespace f4m_142b73510

// @f4 0x142b73550
namespace f4m_142b73550 {
// src: PC_PDB_2019 0x1429def60: fAISocialTimerForConversationsMax. One definition, two functions: its dynamic initializer 0x1429def60 and its atexit
// destructor 0x142b73550.
SettingT<GameSettingCollection> fAISocialTimerForConversationsMax("fAISocialTimerForConversationsMax", 30.0f);
}   // namespace f4m_142b73550

// @f4 0x142b73590
namespace f4m_142b73590 {
// src: PC_PDB_2019 0x1429defd0: fAISocialTimerForConversationsMin. One definition, two functions: its dynamic initializer 0x1429defd0 and its atexit
// destructor 0x142b73590.
SettingT<GameSettingCollection> fAISocialTimerForConversationsMin("fAISocialTimerForConversationsMin", 5.0f);
}   // namespace f4m_142b73590

// @f4 0x142b735d0
namespace f4m_142b735d0 {
// src: PC_PDB_2019 0x1429df040: fAISocialTimerToWaitForEvent. One definition, two functions: its dynamic initializer 0x1429df040 and its atexit
// destructor 0x142b735d0.
SettingT<GameSettingCollection> fAISocialTimerToWaitForEvent("fAISocialTimerToWaitForEvent", 20.0f);
}   // namespace f4m_142b735d0

// @f4 0x142b73610
namespace f4m_142b73610 {
// src: PC_PDB_2019 0x1429df0b0: fAISocialchanceForConversation. One definition, two functions: its dynamic initializer 0x1429df0b0 and its atexit
// destructor 0x142b73610.
SettingT<GameSettingCollection> fAISocialchanceForConversation("fAISocialchanceForConversation", 60.0f);
}   // namespace f4m_142b73610

// @f4 0x142b73650
namespace f4m_142b73650 {
// src: PC_PDB_2019 0x1429df120: fAISocialchanceForConversationInterior. One definition, two functions: its dynamic initializer 0x1429df120 and its atexit
// destructor 0x142b73650.
SettingT<GameSettingCollection> fAISocialchanceForConversationInterior("fAISocialchanceForConversationInterior", 25.0f);
}   // namespace f4m_142b73650

// @f4 0x142b73690
namespace f4m_142b73690 {
// src: PC_PDB_2019 0x1429df190: fAISpectatorCommentTimer. One definition, two functions: its dynamic initializer 0x1429df190 and its atexit
// destructor 0x142b73690.
SettingT<GameSettingCollection> fAISpectatorCommentTimer("fAISpectatorCommentTimer", 20.0f);
}   // namespace f4m_142b73690

// @f4 0x142b736d0
namespace f4m_142b736d0 {
// src: PC_PDB_2019 0x1429df200: fAISpectatorRememberThreatTimer. One definition, two functions: its dynamic initializer 0x1429df200 and its atexit
// destructor 0x142b736d0.
SettingT<GameSettingCollection> fAISpectatorRememberThreatTimer("fAISpectatorRememberThreatTimer", 20.0f);
}   // namespace f4m_142b736d0

// @f4 0x142b73710
namespace f4m_142b73710 {
// src: PC_PDB_2019 0x1429df270: fAISpectatorShutdownDistance. One definition, two functions: its dynamic initializer 0x1429df270 and its atexit
// destructor 0x142b73710.
SettingT<GameSettingCollection> fAISpectatorShutdownDistance("fAISpectatorShutdownDistance", 1000.0f);
}   // namespace f4m_142b73710

// @f4 0x142b73750
namespace f4m_142b73750 {
// src: PC_PDB_2019 0x1429df2e0: fAISpectatorThreatDistExplosion. One definition, two functions: its dynamic initializer 0x1429df2e0 and its atexit
// destructor 0x142b73750.
SettingT<GameSettingCollection> fAISpectatorThreatDistExplosion("fAISpectatorThreatDistExplosion", 512.0f);
}   // namespace f4m_142b73750

// @f4 0x142b73790
namespace f4m_142b73790 {
// src: PC_PDB_2019 0x1429df350: fAISpectatorThreatDistMelee. One definition, two functions: its dynamic initializer 0x1429df350 and its atexit
// destructor 0x142b73790.
SettingT<GameSettingCollection> fAISpectatorThreatDistMelee("fAISpectatorThreatDistMelee", 512.0f);
}   // namespace f4m_142b73790

// @f4 0x142b737d0
namespace f4m_142b737d0 {
// src: PC_PDB_2019 0x1429df3c0: fAISpectatorThreatDistMine. One definition, two functions: its dynamic initializer 0x1429df3c0 and its atexit
// destructor 0x142b737d0.
SettingT<GameSettingCollection> fAISpectatorThreatDistMine("fAISpectatorThreatDistMine", 256.0f);
}   // namespace f4m_142b737d0

// @f4 0x142b73810
namespace f4m_142b73810 {
// src: PC_PDB_2019 0x1429df430: fAISpectatorThreatDistRanged. One definition, two functions: its dynamic initializer 0x1429df430 and its atexit
// destructor 0x142b73810.
SettingT<GameSettingCollection> fAISpectatorThreatDistRanged("fAISpectatorThreatDistRanged", 256.0f);
}   // namespace f4m_142b73810

// @f4 0x142b73850
namespace f4m_142b73850 {
// src: PC_PDB_2019 0x1429df4a0: fAISpeechChallengeRewardDelay. One definition, two functions: its dynamic initializer 0x1429df4a0 and its atexit
// destructor 0x142b73850.
SettingT<GameSettingCollection> fAISpeechChallengeRewardDelay("fAISpeechChallengeRewardDelay", 1.0f);
}   // namespace f4m_142b73850

// @f4 0x142b73890
namespace f4m_142b73890 {
// src: PC_PDB_2019 0x1429df510: fAIStayAwayHysteresis. One definition, two functions: its dynamic initializer 0x1429df510 and its atexit
// destructor 0x142b73890.
SettingT<GameSettingCollection> fAIStayAwayHysteresis("fAIStayAwayHysteresis", 25.0f);
}   // namespace f4m_142b73890

// @f4 0x142b738d0
namespace f4m_142b738d0 {
// src: PC_PDB_2019 0x1429df580: fAIStayonScriptHeadtrack. One definition, two functions: its dynamic initializer 0x1429df580 and its atexit
// destructor 0x142b738d0.
SettingT<GameSettingCollection> fAIStayonScriptHeadtrack("fAIStayonScriptHeadtrack", 20.0f);
}   // namespace f4m_142b738d0

// @f4 0x142b73910
namespace f4m_142b73910 {
// src: PC_PDB_2019 0x1429df5f0: fAISwitchHeadtrackTargetTimerMax. One definition, two functions: its dynamic initializer 0x1429df5f0 and its atexit
// destructor 0x142b73910.
SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMax("fAISwitchHeadtrackTargetTimerMax", 10.0f);
}   // namespace f4m_142b73910

// @f4 0x142b73950
namespace f4m_142b73950 {
// src: PC_PDB_2019 0x1429df660: fAISwitchHeadtrackTargetTimerMin. One definition, two functions: its dynamic initializer 0x1429df660 and its atexit
// destructor 0x142b73950.
SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMin("fAISwitchHeadtrackTargetTimerMin", 2.0f);
}   // namespace f4m_142b73950

// @f4 0x142b73990
namespace f4m_142b73990 {
// src: PC_PDB_2019 0x1429df6d0: fAITeammateKeepWeaponDrawnAfterCombatTimer. One definition, two functions: its dynamic initializer 0x1429df6d0 and its atexit
// destructor 0x142b73990.
SettingT<GameSettingCollection> fAITeammateKeepWeaponDrawnAfterCombatTimer("fAITeammateKeepWeaponDrawnAfterCombatTimer", 20.0f);
}   // namespace f4m_142b73990

// @f4 0x142b739d0
namespace f4m_142b739d0 {
// src: PC_PDB_2019 0x1429df740: fAITrespassWarningTimer. One definition, two functions: its dynamic initializer 0x1429df740 and its atexit
// destructor 0x142b739d0.
SettingT<GameSettingCollection> fAITrespassWarningTimer("fAITrespassWarningTimer", 10.0f);
}   // namespace f4m_142b739d0

// @f4 0x142b73a10
namespace f4m_142b73a10 {
// src: PC_PDB_2019 0x1429df7b0: fAIUseMagicToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429df7b0 and its atexit
// destructor 0x142b73a10.
SettingT<GameSettingCollection> fAIUseMagicToleranceDegrees("fAIUseMagicToleranceDegrees", 5.0f);
}   // namespace f4m_142b73a10

// @f4 0x142b73a50
namespace f4m_142b73a50 {
// src: PC_PDB_2019 0x1429df820: fAIUseWeaponAnimationTimeoutSeconds. One definition, two functions: its dynamic initializer 0x1429df820 and its atexit
// destructor 0x142b73a50.
SettingT<GameSettingCollection> fAIUseWeaponAnimationTimeoutSeconds("fAIUseWeaponAnimationTimeoutSeconds", 10.0f);
}   // namespace f4m_142b73a50

// @f4 0x142b73a90
namespace f4m_142b73a90 {
// src: PC_PDB_2019 0x1429df890: fAIUseWeaponDistance. One definition, two functions: its dynamic initializer 0x1429df890 and its atexit
// destructor 0x142b73a90.
SettingT<GameSettingCollection> fAIUseWeaponDistance("fAIUseWeaponDistance", 5000.0f);
}   // namespace f4m_142b73a90

// @f4 0x142b73ad0
namespace f4m_142b73ad0 {
// src: PC_PDB_2019 0x1429df900: fAIUseWeaponToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429df900 and its atexit
// destructor 0x142b73ad0.
SettingT<GameSettingCollection> fAIUseWeaponToleranceDegrees("fAIUseWeaponToleranceDegrees", 20.0f);
}   // namespace f4m_142b73ad0

// @f4 0x142b73b10
namespace f4m_142b73b10 {
// src: PC_PDB_2019 0x1429df970: fAIWaitingforScriptCallback. One definition, two functions: its dynamic initializer 0x1429df970 and its atexit
// destructor 0x142b73b10.
SettingT<GameSettingCollection> fAIWaitingforScriptCallback("fAIWaitingforScriptCallback", 5.0f);
}   // namespace f4m_142b73b10

// @f4 0x142b73b50
namespace f4m_142b73b50 {
// src: PC_PDB_2019 0x1429df9e0: fAIWalkAwayTimerForConversation. One definition, two functions: its dynamic initializer 0x1429df9e0 and its atexit
// destructor 0x142b73b50.
SettingT<GameSettingCollection> fAIWalkAwayTimerForConversation("fAIWalkAwayTimerForConversation", 2.0f);
}   // namespace f4m_142b73b50

// @f4 0x142b73b90
namespace f4m_142b73b90 {
// src: PC_PDB_2019 0x1429dfa50: fAIWanderDefaultMinDist. One definition, two functions: its dynamic initializer 0x1429dfa50 and its atexit
// destructor 0x142b73b90.
SettingT<GameSettingCollection> fAIWanderDefaultMinDist("fAIWanderDefaultMinDist", 200.0f);
}   // namespace f4m_142b73b90

// @f4 0x142b73bd0
namespace f4m_142b73bd0 {
// src: PC_PDB_2019 0x1429dfac0: fAItalktoNPCtimer. One definition, two functions: its dynamic initializer 0x1429dfac0 and its atexit
// destructor 0x142b73bd0.
SettingT<GameSettingCollection> fAItalktoNPCtimer("fAItalktoNPCtimer", 60.0f);
}   // namespace f4m_142b73bd0

// @f4 0x142b73c10
namespace f4m_142b73c10 {
// src: PC_PDB_2019 0x1429dfb30: fAItalktosameNPCtimer. One definition, two functions: its dynamic initializer 0x1429dfb30 and its atexit
// destructor 0x142b73c10.
SettingT<GameSettingCollection> fAItalktosameNPCtimer("fAItalktosameNPCtimer", 120.0f);
}   // namespace f4m_142b73c10

// @f4 0x142b73c50
namespace f4m_142b73c50 {
// src: PC_PDB_2019 0x1429dfba0: fAVDActionPointsBase. One definition, two functions: its dynamic initializer 0x1429dfba0 and its atexit
// destructor 0x142b73c50.
SettingT<GameSettingCollection> fAVDActionPointsBase("fAVDActionPointsBase", 65.0f);
}   // namespace f4m_142b73c50

// @f4 0x142b73c90
namespace f4m_142b73c90 {
// src: PC_PDB_2019 0x1429dfc10: fAVDActionPointsMult. One definition, two functions: its dynamic initializer 0x1429dfc10 and its atexit
// destructor 0x142b73c90.
SettingT<GameSettingCollection> fAVDActionPointsMult("fAVDActionPointsMult", 2.0f);
}   // namespace f4m_142b73c90

// @f4 0x142b73cd0
namespace f4m_142b73cd0 {
// src: PC_PDB_2019 0x1429dfc80: fAVDCarryWeightBase. One definition, two functions: its dynamic initializer 0x1429dfc80 and its atexit
// destructor 0x142b73cd0.
SettingT<GameSettingCollection> fAVDCarryWeightBase("fAVDCarryWeightBase", 150.0f);
}   // namespace f4m_142b73cd0

// @f4 0x142b73d10
namespace f4m_142b73d10 {
// src: PC_PDB_2019 0x1429dfcf0: fAVDCarryWeightMult. One definition, two functions: its dynamic initializer 0x1429dfcf0 and its atexit
// destructor 0x142b73d10.
SettingT<GameSettingCollection> fAVDCarryWeightMult("fAVDCarryWeightMult", 25.0f);
}   // namespace f4m_142b73d10

// @f4 0x142b73d50
namespace f4m_142b73d50 {
// src: PC_PDB_2019 0x1429dfd60: fAVDCharismaBaseEasy. One definition, two functions: its dynamic initializer 0x1429dfd60 and its atexit
// destructor 0x142b73d50.
SettingT<GameSettingCollection> fAVDCharismaBaseEasy("fAVDCharismaBaseEasy", 50.0f);
}   // namespace f4m_142b73d50

// @f4 0x142b73d90
namespace f4m_142b73d90 {
// src: PC_PDB_2019 0x1429dfdd0: fAVDCharismaBaseHard. One definition, two functions: its dynamic initializer 0x1429dfdd0 and its atexit
// destructor 0x142b73d90.
SettingT<GameSettingCollection> fAVDCharismaBaseHard("fAVDCharismaBaseHard", 0.0f);
}   // namespace f4m_142b73d90

// @f4 0x142b73dd0
namespace f4m_142b73dd0 {
// src: PC_PDB_2019 0x1429dfe40: fAVDCharismaBaseMedium. One definition, two functions: its dynamic initializer 0x1429dfe40 and its atexit
// destructor 0x142b73dd0.
SettingT<GameSettingCollection> fAVDCharismaBaseMedium("fAVDCharismaBaseMedium", 25.0f);
}   // namespace f4m_142b73dd0

// @f4 0x142b73e10
namespace f4m_142b73e10 {
// src: PC_PDB_2019 0x1429dfeb0: fAVDCharismaMax. One definition, two functions: its dynamic initializer 0x1429dfeb0 and its atexit
// destructor 0x142b73e10.
SettingT<GameSettingCollection> fAVDCharismaMax("fAVDCharismaMax", 95.0f);
}   // namespace f4m_142b73e10

// @f4 0x142b73e50
namespace f4m_142b73e50 {
// src: PC_PDB_2019 0x1429dff20: fAVDCharismaMin. One definition, two functions: its dynamic initializer 0x1429dff20 and its atexit
// destructor 0x142b73e50.
SettingT<GameSettingCollection> fAVDCharismaMin("fAVDCharismaMin", 5.0f);
}   // namespace f4m_142b73e50

// @f4 0x142b73e90
namespace f4m_142b73e90 {
// src: PC_PDB_2019 0x1429dff90: fAVDCharismaMultEasy. One definition, two functions: its dynamic initializer 0x1429dff90 and its atexit
// destructor 0x142b73e90.
SettingT<GameSettingCollection> fAVDCharismaMultEasy("fAVDCharismaMultEasy", 5.0f);
}   // namespace f4m_142b73e90

// @f4 0x142b73ed0
namespace f4m_142b73ed0 {
// src: PC_PDB_2019 0x1429e0000: fAVDCharismaMultHard. One definition, two functions: its dynamic initializer 0x1429e0000 and its atexit
// destructor 0x142b73ed0.
SettingT<GameSettingCollection> fAVDCharismaMultHard("fAVDCharismaMultHard", 3.0f);
}   // namespace f4m_142b73ed0

// @f4 0x142b73f10
namespace f4m_142b73f10 {
// src: PC_PDB_2019 0x1429e0070: fAVDCharismaMultMedium. One definition, two functions: its dynamic initializer 0x1429e0070 and its atexit
// destructor 0x142b73f10.
SettingT<GameSettingCollection> fAVDCharismaMultMedium("fAVDCharismaMultMedium", 4.0f);
}   // namespace f4m_142b73f10

// @f4 0x142b73f50
namespace f4m_142b73f50 {
// src: PC_PDB_2019 0x1429e00e0: fAVDCharismaXPEasy. One definition, two functions: its dynamic initializer 0x1429e00e0 and its atexit
// destructor 0x142b73f50.
SettingT<GameSettingCollection> fAVDCharismaXPEasy("fAVDCharismaXPEasy", 5.0f);
}   // namespace f4m_142b73f50

// @f4 0x142b73f90
namespace f4m_142b73f90 {
// src: PC_PDB_2019 0x1429e0150: fAVDCharismaXPHard. One definition, two functions: its dynamic initializer 0x1429e0150 and its atexit
// destructor 0x142b73f90.
SettingT<GameSettingCollection> fAVDCharismaXPHard("fAVDCharismaXPHard", 15.0f);
}   // namespace f4m_142b73f90

// @f4 0x142b73fd0
namespace f4m_142b73fd0 {
// src: PC_PDB_2019 0x1429e01c0: fAVDCharismaXPMedium. One definition, two functions: its dynamic initializer 0x1429e01c0 and its atexit
// destructor 0x142b73fd0.
SettingT<GameSettingCollection> fAVDCharismaXPMedium("fAVDCharismaXPMedium", 10.0f);
}   // namespace f4m_142b73fd0
