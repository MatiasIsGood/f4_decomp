// src/f4staging/f4blk_142ba0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142baa030
namespace f4m_142baa030 {
// src: PC_PDB_2019 0x142a3f4d0: fMapMarkerMinPercentSize. One definition, two functions: its dynamic initializer 0x142a3f4d0 and its atexit
// destructor 0x142baa030.
SettingT<GameSettingCollection> fMapMarkerMinPercentSize("fMapMarkerMinPercentSize", 90.0f);
}   // namespace f4m_142baa030

// @f4 0x142baa070
namespace f4m_142baa070 {
// src: PC_PDB_2019 0x142a3f540: fMaxSellMult. One definition, two functions: its dynamic initializer 0x142a3f540 and its atexit
// destructor 0x142baa070.
SettingT<GameSettingCollection> fMaxSellMult("fMaxSellMult", 1.0f);
}   // namespace f4m_142baa070

// @f4 0x142baa0b0
namespace f4m_142baa0b0 {
// src: PC_PDB_2019 0x142a3f5b0: fMinBuyMult. One definition, two functions: its dynamic initializer 0x142a3f5b0 and its atexit
// destructor 0x142baa0b0.
SettingT<GameSettingCollection> fMinBuyMult("fMinBuyMult", 1.0f);
}   // namespace f4m_142baa0b0

// @f4 0x142baa0f0
namespace f4m_142baa0f0 {
// src: PC_PDB_2019 0x142a3f620: fPerceptionCompassBase. One definition, two functions: its dynamic initializer 0x142a3f620 and its atexit
// destructor 0x142baa0f0.
SettingT<GameSettingCollection> fPerceptionCompassBase("fPerceptionCompassBase", 768.0f);
}   // namespace f4m_142baa0f0

// @f4 0x142baa130
namespace f4m_142baa130 {
// src: PC_PDB_2019 0x142a3f690: fPerceptionCompassMult. One definition, two functions: its dynamic initializer 0x142a3f690 and its atexit
// destructor 0x142baa130.
SettingT<GameSettingCollection> fPerceptionCompassMult("fPerceptionCompassMult", 128.0f);
}   // namespace f4m_142baa130

// @f4 0x142baa170
namespace f4m_142baa170 {
// src: PC_PDB_2019 0x142a3f700: fPipboyRotationInputScalar. One definition, two functions: its dynamic initializer 0x142a3f700 and its atexit
// destructor 0x142baa170.
SettingT<GameSettingCollection> fPipboyRotationInputScalar("fPipboyRoationInputScalar", 2.5f);
}   // namespace f4m_142baa170

// @f4 0x142baa1b0
namespace f4m_142baa1b0 {
// src: PC_PDB_2019 0x142a3f770: fPotentialVassalDistance. One definition, two functions: its dynamic initializer 0x142a3f770 and its atexit
// destructor 0x142baa1b0.
SettingT<GameSettingCollection> fPotentialVassalDistance("fPotentialVassalDistance", 50000.0f);
}   // namespace f4m_142baa1b0

// @f4 0x142baa1f0
namespace f4m_142baa1f0 {
// src: PC_PDB_2019 0x142a3f7e0: fQuestCinematicCharacterFadeIn. One definition, two functions: its dynamic initializer 0x142a3f7e0 and its atexit
// destructor 0x142baa1f0.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeIn("fQuestCinematicCharacterFadeIn", 2.0f);
}   // namespace f4m_142baa1f0

// @f4 0x142baa230
namespace f4m_142baa230 {
// src: PC_PDB_2019 0x142a3f850: fQuestCinematicCharacterFadeInDelay. One definition, two functions: its dynamic initializer 0x142a3f850 and its atexit
// destructor 0x142baa230.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeInDelay("fQuestCinematicCharacterFadeInDelay", 0.1f);
}   // namespace f4m_142baa230

// @f4 0x142baa270
namespace f4m_142baa270 {
// src: PC_PDB_2019 0x142a3f8c0: fQuestCinematicCharacterFadeOut. One definition, two functions: its dynamic initializer 0x142a3f8c0 and its atexit
// destructor 0x142baa270.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeOut("fQuestCinematicCharacterFadeOut", 2.0f);
}   // namespace f4m_142baa270

// @f4 0x142baa2b0
namespace f4m_142baa2b0 {
// src: PC_PDB_2019 0x142a3f930: fQuestCinematicCharacterRemain. One definition, two functions: its dynamic initializer 0x142a3f930 and its atexit
// destructor 0x142baa2b0.
SettingT<GameSettingCollection> fQuestCinematicCharacterRemain("fQuestCinematicCharacterRemain", 4.0f);
}   // namespace f4m_142baa2b0

// @f4 0x142baa2f0
namespace f4m_142baa2f0 {
// src: PC_PDB_2019 0x142a3f9a0: fQuestCinematicObjectiveFadeIn. One definition, two functions: its dynamic initializer 0x142a3f9a0 and its atexit
// destructor 0x142baa2f0.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeIn("fQuestCinematicObjectiveFadeIn", 0.5f);
}   // namespace f4m_142baa2f0

// @f4 0x142baa330
namespace f4m_142baa330 {
// src: PC_PDB_2019 0x142a3fa10: fQuestCinematicObjectiveFadeInDelay. One definition, two functions: its dynamic initializer 0x142a3fa10 and its atexit
// destructor 0x142baa330.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeInDelay("fQuestCinematicObjectiveFadeInDelay", 1.0f);
}   // namespace f4m_142baa330

// @f4 0x142baa370
namespace f4m_142baa370 {
// src: PC_PDB_2019 0x142a3fa80: fQuestCinematicObjectiveFadeOut. One definition, two functions: its dynamic initializer 0x142a3fa80 and its atexit
// destructor 0x142baa370.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeOut("fQuestCinematicObjectiveFadeOut", 0.5f);
}   // namespace f4m_142baa370

// @f4 0x142baa3b0
namespace f4m_142baa3b0 {
// src: PC_PDB_2019 0x142a3faf0: fQuestCinematicObjectivePauseTime. One definition, two functions: its dynamic initializer 0x142a3faf0 and its atexit
// destructor 0x142baa3b0.
SettingT<GameSettingCollection> fQuestCinematicObjectivePauseTime("fQuestCinematicObjectivePauseTime", 3.0f);
}   // namespace f4m_142baa3b0

// @f4 0x142baa3f0
namespace f4m_142baa3f0 {
// src: PC_PDB_2019 0x142a3fb60: fQuestCinematicObjectiveScrollTime. One definition, two functions: its dynamic initializer 0x142a3fb60 and its atexit
// destructor 0x142baa3f0.
SettingT<GameSettingCollection> fQuestCinematicObjectiveScrollTime("fQuestCinematicObjectiveScrollTime", 0.5f);
}   // namespace f4m_142baa3f0

// @f4 0x142baa430
namespace f4m_142baa430 {
// src: PC_PDB_2019 0x142a3fbd0: fQuestMarkerFullSizeDistance. One definition, two functions: its dynamic initializer 0x142a3fbd0 and its atexit
// destructor 0x142baa430.
SettingT<GameSettingCollection> fQuestMarkerFullSizeDistance("fQuestMarkerFullSizeDistance", 100.0f);
}   // namespace f4m_142baa430

// @f4 0x142baa470
namespace f4m_142baa470 {
// src: PC_PDB_2019 0x142a3fc40: fQuestMarkerMaxPercentSize. One definition, two functions: its dynamic initializer 0x142a3fc40 and its atexit
// destructor 0x142baa470.
SettingT<GameSettingCollection> fQuestMarkerMaxPercentSize("fMapQuestMarkerMaxPercentSize", 100.0f);
}   // namespace f4m_142baa470

// @f4 0x142baa4b0
namespace f4m_142baa4b0 {
// src: PC_PDB_2019 0x142a3fcb0: fQuestMarkerMinFadeAlpha. One definition, two functions: its dynamic initializer 0x142a3fcb0 and its atexit
// destructor 0x142baa4b0.
SettingT<GameSettingCollection> fQuestMarkerMinFadeAlpha("fQuestMarkerMinFadeAlpha", 90.0f);
}   // namespace f4m_142baa4b0

// @f4 0x142baa4f0
namespace f4m_142baa4f0 {
// src: PC_PDB_2019 0x142a3fd20: fQuestMarkerMinPercentSize. One definition, two functions: its dynamic initializer 0x142a3fd20 and its atexit
// destructor 0x142baa4f0.
SettingT<GameSettingCollection> fQuestMarkerMinPercentSize("fQuestMarkerMinPercentSize", 67.0f);
}   // namespace f4m_142baa4f0

// @f4 0x142baa530
namespace f4m_142baa530 {
// src: PC_PDB_2019 0x142a3fd90: fQuestMarkerMinSizeDistance. One definition, two functions: its dynamic initializer 0x142a3fd90 and its atexit
// destructor 0x142baa530.
SettingT<GameSettingCollection> fQuestMarkerMinSizeDistance("fQuestMarkerMinSizeDistance", 150.0f);
}   // namespace f4m_142baa530

// @f4 0x142baa570
namespace f4m_142baa570 {
// src: PC_PDB_2019 0x142a3fe00: fQuestMarkerZDiffThreshold. One definition, two functions: its dynamic initializer 0x142a3fe00 and its atexit
// destructor 0x142baa570.
SettingT<GameSettingCollection> fQuestMarkerZDiffThreshold("fQuestMarkerZDiffThreshold:Interface", 250.0f);
}   // namespace f4m_142baa570

// @f4 0x142baa5b0
namespace f4m_142baa5b0 {
// src: PC_PDB_2019 0x142a3fe70: fRobotExpBase. One definition, two functions: its dynamic initializer 0x142a3fe70 and its atexit
// destructor 0x142baa5b0.
SettingT<GameSettingCollection> fRobotExpBase("fRobotExpBase", 0.0f);
}   // namespace f4m_142baa5b0

// @f4 0x142baa5f0
namespace f4m_142baa5f0 {
// src: PC_PDB_2019 0x142a3fee0: fRobotExpMax. One definition, two functions: its dynamic initializer 0x142a3fee0 and its atexit
// destructor 0x142baa5f0.
SettingT<GameSettingCollection> fRobotExpMax("fRobotExpMax", 200.0f);
}   // namespace f4m_142baa5f0

// @f4 0x142baa630
namespace f4m_142baa630 {
// src: PC_PDB_2019 0x142a3ff50: fRobotExpMult. One definition, two functions: its dynamic initializer 0x142a3ff50 and its atexit
// destructor 0x142baa630.
SettingT<GameSettingCollection> fRobotExpMult("fRobotExpMult", 0.5f);
}   // namespace f4m_142baa630

// @f4 0x142baa670
namespace f4m_142baa670 {
// src: PC_PDB_2019 0x142a3ffc0: fScopeEnteringFadeInSec. One definition, two functions: its dynamic initializer 0x142a3ffc0 and its atexit
// destructor 0x142baa670.
SettingT<GameSettingCollection> fScopeEnteringFadeInSec("fScopeEnteringFadeInSec", 0.25f);
}   // namespace f4m_142baa670

// @f4 0x142baa6b0
namespace f4m_142baa6b0 {
// src: PC_PDB_2019 0x142a40030: fScopeEnteringFadeOutSec. One definition, two functions: its dynamic initializer 0x142a40030 and its atexit
// destructor 0x142baa6b0.
SettingT<GameSettingCollection> fScopeEnteringFadeOutSec("fScopeEnteringFadeOutSec", 0.75f);
}   // namespace f4m_142baa6b0

// @f4 0x142baa6f0
namespace f4m_142baa6f0 {
// src: PC_PDB_2019 0x142a400a0: fScopeExitingFadeInSec. One definition, two functions: its dynamic initializer 0x142a400a0 and its atexit
// destructor 0x142baa6f0.
SettingT<GameSettingCollection> fScopeExitingFadeInSec("fScopeExitingFadeInSec", 0.25f);
}   // namespace f4m_142baa6f0

// @f4 0x142baa730
namespace f4m_142baa730 {
// src: PC_PDB_2019 0x142a40110: fScopeExitingFadeOutSec. One definition, two functions: its dynamic initializer 0x142a40110 and its atexit
// destructor 0x142baa730.
SettingT<GameSettingCollection> fScopeExitingFadeOutSec("fScopeExitingFadeOutSec", 0.25f);
}   // namespace f4m_142baa730

// @f4 0x142baa770
namespace f4m_142baa770 {
// src: PC_PDB_2019 0x142a40180: fSneakNoticeMin. One definition, two functions: its dynamic initializer 0x142a40180 and its atexit
// destructor 0x142baa770.
SettingT<GameSettingCollection> fSneakNoticeMin("fSneakNoticeMin", -20.0f);
}   // namespace f4m_142baa770

// @f4 0x142baa7b0
namespace f4m_142baa7b0 {
// src: PC_PDB_2019 0x142a401f0: fSubtitleSpeechDelay. One definition, two functions: its dynamic initializer 0x142a401f0 and its atexit
// destructor 0x142baa7b0.
SettingT<GameSettingCollection> fSubtitleSpeechDelay("fSubtitleSpeechDelay", 1.5f);
}   // namespace f4m_142baa7b0

// @f4 0x142baa7f0
namespace f4m_142baa7f0 {
// src: PC_PDB_2019 0x142a40260: fSurvivalCompassLocationMaxDist. One definition, two functions: its dynamic initializer 0x142a40260 and its atexit
// destructor 0x142baa7f0.
SettingT<GameSettingCollection> fSurvivalCompassLocationMaxDist("fSurvivalCompassLocationMaxDist", 5000.0f);
}   // namespace f4m_142baa7f0

// @f4 0x142baa830
namespace f4m_142baa830 {
// src: PC_PDB_2019 0x142a402d0: fSurvivalPerceptionCompassBase. One definition, two functions: its dynamic initializer 0x142a402d0 and its atexit
// destructor 0x142baa830.
SettingT<GameSettingCollection> fSurvivalPerceptionCompassBase("fSurvivalPerceptionCompassBase", 0.0f);
}   // namespace f4m_142baa830

// @f4 0x142baa870
namespace f4m_142baa870 {
// src: PC_PDB_2019 0x142a40340: fSurvivalPerceptionCompassMult. One definition, two functions: its dynamic initializer 0x142a40340 and its atexit
// destructor 0x142baa870.
SettingT<GameSettingCollection> fSurvivalPerceptionCompassMult("fSurvivalPerceptionCompassMult", 0.0f);
}   // namespace f4m_142baa870

// @f4 0x142baa8b0
namespace f4m_142baa8b0 {
// src: PC_PDB_2019 0x142a403b0: fTerminalHoldButtonClose. One definition, two functions: its dynamic initializer 0x142a403b0 and its atexit
// destructor 0x142baa8b0.
SettingT<GameSettingCollection> fTerminalHoldButtonClose("fTerminalHoldButtonClose", 0.5f);
}   // namespace f4m_142baa8b0

// @f4 0x142baa8f0
namespace f4m_142baa8f0 {
// src: PC_PDB_2019 0x142a40420: fVATSCamZoomInTime. One definition, two functions: its dynamic initializer 0x142a40420 and its atexit
// destructor 0x142baa8f0.
SettingT<GameSettingCollection> fVATSCamZoomInTime("fVATSCamZoomInTime", 0.75f);
}   // namespace f4m_142baa8f0

// @f4 0x142baa930
namespace f4m_142baa930 {
// src: PC_PDB_2019 0x142a40490: fVATSCriticalChargeLimit. One definition, two functions: its dynamic initializer 0x142a40490 and its atexit
// destructor 0x142baa930.
SettingT<GameSettingCollection> fVATSCriticalChargeLimit("fVATSCriticalChargeLimit", 100.0f);
}   // namespace f4m_142baa930

// @f4 0x142baa970
namespace f4m_142baa970 {
// src: PC_PDB_2019 0x142a40500: fVATSLimbSelectCamPanTime. One definition, two functions: its dynamic initializer 0x142a40500 and its atexit
// destructor 0x142baa970.
SettingT<GameSettingCollection> fVATSLimbSelectCamPanTime("fVATSLimbSelectCamPanTime", 0.3f);
}   // namespace f4m_142baa970

// @f4 0x142baa9b0
namespace f4m_142baa9b0 {
// src: PC_PDB_2019 0x142a40570: fVATSMaxEngageDistance. One definition, two functions: its dynamic initializer 0x142a40570 and its atexit
// destructor 0x142baa9b0.
SettingT<GameSettingCollection> fVATSMaxEngageDistance("fVATSMaxEngageDistance", 5000.0f);
}   // namespace f4m_142baa9b0

// @f4 0x142baa9f0
namespace f4m_142baa9f0 {
// src: PC_PDB_2019 0x142a405e0: fVATSTargetSelectCamPanTime. One definition, two functions: its dynamic initializer 0x142a405e0 and its atexit
// destructor 0x142baa9f0.
SettingT<GameSettingCollection> fVATSTargetSelectCamPanTime("fVATSTargetSelectCamPanTime", 0.75f);
}   // namespace f4m_142baa9f0

// @f4 0x142baaa30
namespace f4m_142baaa30 {
// src: PC_PDB_2019 0x142a40650: fVATSTimeMultEnter. One definition, two functions: its dynamic initializer 0x142a40650 and its atexit
// destructor 0x142baaa30.
SettingT<GameSettingCollection> fVATSTimeMultEnter("fVATSTimeMultEnter", 1.0f);
}   // namespace f4m_142baaa30

// @f4 0x142baaa70
namespace f4m_142baaa70 {
// src: PC_PDB_2019 0x142a406c0: fVATSTimeMultExit. One definition, two functions: its dynamic initializer 0x142a406c0 and its atexit
// destructor 0x142baaa70.
SettingT<GameSettingCollection> fVATSTimeMultExit("fVATSTimeMultExit", 1.0f);
}   // namespace f4m_142baaa70

// @f4 0x142baaab0
namespace f4m_142baaab0 {
// src: PC_PDB_2019 0x142a40730: fVATSTimeMultTargetSelect. One definition, two functions: its dynamic initializer 0x142a40730 and its atexit
// destructor 0x142baaab0.
SettingT<GameSettingCollection> fVATSTimeMultTargetSelect("fVATSTimeMultTargetSelect", 0.08f);
}   // namespace f4m_142baaab0

// @f4 0x142baaaf0
namespace f4m_142baaaf0 {
// src: PC_PDB_2019 0x142a407a0: fWorkbenchExperienceBase. One definition, two functions: its dynamic initializer 0x142a407a0 and its atexit
// destructor 0x142baaaf0.
SettingT<GameSettingCollection> fWorkbenchExperienceBase("fWorkbenchExperienceBase", 0.0f);
}   // namespace f4m_142baaaf0

// @f4 0x142baab30
namespace f4m_142baab30 {
// src: PC_PDB_2019 0x142a40810: fWorkbenchExperienceMax. One definition, two functions: its dynamic initializer 0x142a40810 and its atexit
// destructor 0x142baab30.
SettingT<GameSettingCollection> fWorkbenchExperienceMax("fWorkbenchExperienceMax", 200.0f);
}   // namespace f4m_142baab30

// @f4 0x142baab70
namespace f4m_142baab70 {
// src: PC_PDB_2019 0x142a40880: fWorkbenchExperienceMult. One definition, two functions: its dynamic initializer 0x142a40880 and its atexit
// destructor 0x142baab70.
SettingT<GameSettingCollection> fWorkbenchExperienceMult("fWorkbenchExperienceMult", 0.5f);
}   // namespace f4m_142baab70

// @f4 0x142baabb0
namespace f4m_142baabb0 {
// src: PC_PDB_2019 0x142a408f0: iAllowAlchemyDuringCombat. One definition, two functions: its dynamic initializer 0x142a408f0 and its atexit
// destructor 0x142baabb0.
SettingT<GameSettingCollection> iAllowAlchemyDuringCombat("iAllowAlchemyDuringCombat", 0);
}   // namespace f4m_142baabb0

// @f4 0x142baabf0
namespace f4m_142baabf0 {
// src: PC_PDB_2019 0x142a40950: iAllowRechargeDuringCombat. One definition, two functions: its dynamic initializer 0x142a40950 and its atexit
// destructor 0x142baabf0.
SettingT<GameSettingCollection> iAllowRechargeDuringCombat("iAllowRechargeDuringCombat", 1);
}   // namespace f4m_142baabf0

// @f4 0x142baac30
namespace f4m_142baac30 {
// src: PC_PDB_2019 0x142a409b0: iAllowRepairDuringCombat. One definition, two functions: its dynamic initializer 0x142a409b0 and its atexit
// destructor 0x142baac30.
SettingT<GameSettingCollection> iAllowRepairDuringCombat("iAllowRepairDuringCombat", 0);
}   // namespace f4m_142baac30

// @f4 0x142baac70
namespace f4m_142baac70 {
// src: PC_PDB_2019 0x142a40a10: iFeaturedItemMessageWaitTime. One definition, two functions: its dynamic initializer 0x142a40a10 and its atexit
// destructor 0x142baac70.
SettingT<GameSettingCollection> iFeaturedItemMessageWaitTime("iFeaturedItemMessageWaitTime", 1500);
}   // namespace f4m_142baac70

// @f4 0x142baacb0
namespace f4m_142baacb0 {
// src: PC_PDB_2019 0x142a40a70: iFeaturedItemVaultboyDisplayTime. One definition, two functions: its dynamic initializer 0x142a40a70 and its atexit
// destructor 0x142baacb0.
SettingT<GameSettingCollection> iFeaturedItemVaultboyDisplayTime("iFeaturedItemVaultboyDisplayTime", 4000);
}   // namespace f4m_142baacb0

// @f4 0x142baacf0
namespace f4m_142baacf0 {
// src: PC_PDB_2019 0x142a40ad0: iFeaturedItemVaultboyWaitTime. One definition, two functions: its dynamic initializer 0x142a40ad0 and its atexit
// destructor 0x142baacf0.
SettingT<GameSettingCollection> iFeaturedItemVaultboyWaitTime("iFeaturedItemVaultboyWaitTime", 500);
}   // namespace f4m_142baacf0

// @f4 0x142baad30
namespace f4m_142baad30 {
// src: PC_PDB_2019 0x142a40b30: iHUDEnemyHealthSkullIconLevelDifference. One definition, two functions: its dynamic initializer 0x142a40b30 and its atexit
// destructor 0x142baad30.
SettingT<GameSettingCollection> iHUDEnemyHealthSkullIconLevelDifference("iHUDEnemyHealthSkullIconLevelDifference", 10);
}   // namespace f4m_142baad30

// @f4 0x142baad70
namespace f4m_142baad70 {
// src: PC_PDB_2019 0x142a40b90: iHairColor00. One definition, two functions: its dynamic initializer 0x142a40b90 and its atexit
// destructor 0x142baad70.
SettingT<GameSettingCollection> iHairColor00("iHairColor00", 8289918);
}   // namespace f4m_142baad70

// @f4 0x142baadb0
namespace f4m_142baadb0 {
// src: PC_PDB_2019 0x142a40bf0: iHairColor01. One definition, two functions: its dynamic initializer 0x142a40bf0 and its atexit
// destructor 0x142baadb0.
SettingT<GameSettingCollection> iHairColor01("iHairColor01", 3618617);
}   // namespace f4m_142baadb0

// @f4 0x142baadf0
namespace f4m_142baadf0 {
// src: PC_PDB_2019 0x142a40c50: iHairColor02. One definition, two functions: its dynamic initializer 0x142a40c50 and its atexit
// destructor 0x142baadf0.
SettingT<GameSettingCollection> iHairColor02("iHairColor02", 2039585);
}   // namespace f4m_142baadf0

// @f4 0x142baae30
namespace f4m_142baae30 {
// src: PC_PDB_2019 0x142a40cb0: iHairColor03. One definition, two functions: its dynamic initializer 0x142a40cb0 and its atexit
// destructor 0x142baae30.
SettingT<GameSettingCollection> iHairColor03("iHairColor03", 4289146);
}   // namespace f4m_142baae30

// @f4 0x142baae70
namespace f4m_142baae70 {
// src: PC_PDB_2019 0x142a40d10: iHairColor04. One definition, two functions: its dynamic initializer 0x142a40d10 and its atexit
// destructor 0x142baae70.
SettingT<GameSettingCollection> iHairColor04("iHairColor04", 4680837);
}   // namespace f4m_142baae70

// @f4 0x142baaeb0
namespace f4m_142baaeb0 {
// src: PC_PDB_2019 0x142a40d70: iHairColor05. One definition, two functions: its dynamic initializer 0x142a40d70 and its atexit
// destructor 0x142baaeb0.
SettingT<GameSettingCollection> iHairColor05("iHairColor05", 3557724);
}   // namespace f4m_142baaeb0

// @f4 0x142baaef0
namespace f4m_142baaef0 {
// src: PC_PDB_2019 0x142a40dd0: iHairColor06. One definition, two functions: its dynamic initializer 0x142a40dd0 and its atexit
// destructor 0x142baaef0.
SettingT<GameSettingCollection> iHairColor06("iHairColor06", 3360589);
}   // namespace f4m_142baaef0

// @f4 0x142baaf30
namespace f4m_142baaf30 {
// src: PC_PDB_2019 0x142a40e30: iHairColor07. One definition, two functions: its dynamic initializer 0x142a40e30 and its atexit
// destructor 0x142baaf30.
SettingT<GameSettingCollection> iHairColor07("iHairColor07", 2830157);
}   // namespace f4m_142baaf30

// @f4 0x142baaf70
namespace f4m_142baaf70 {
// src: PC_PDB_2019 0x142a40e90: iHairColor08. One definition, two functions: its dynamic initializer 0x142a40e90 and its atexit
// destructor 0x142baaf70.
SettingT<GameSettingCollection> iHairColor08("iHairColor08", 2965094);
}   // namespace f4m_142baaf70

// @f4 0x142baafb0
namespace f4m_142baafb0 {
// src: PC_PDB_2019 0x142a40ef0: iHairColor09. One definition, two functions: its dynamic initializer 0x142a40ef0 and its atexit
// destructor 0x142baafb0.
SettingT<GameSettingCollection> iHairColor09("iHairColor09", 4287105);
}   // namespace f4m_142baafb0

// @f4 0x142baaff0
namespace f4m_142baaff0 {
// src: PC_PDB_2019 0x142a40f50: iHairColor10. One definition, two functions: its dynamic initializer 0x142a40f50 and its atexit
// destructor 0x142baaff0.
SettingT<GameSettingCollection> iHairColor10("iHairColor10", 1000298);
}   // namespace f4m_142baaff0
