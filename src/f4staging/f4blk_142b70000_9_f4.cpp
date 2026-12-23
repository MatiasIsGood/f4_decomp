// src/f4staging/f4blk_142b70000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b79010
namespace f4m_142b79010 {
// src: PC_PDB_2019 0x1429e8ec0: fSneakLightExteriorMult. One definition, two functions: its dynamic initializer 0x1429e8ec0 and its atexit
// destructor 0x142b79010.
SettingT<GameSettingCollection> fSneakLightExteriorMult("fSneakLightExteriorMult", 0.5f);
}   // namespace f4m_142b79010

// @f4 0x142b79050
namespace f4m_142b79050 {
// src: PC_PDB_2019 0x1429e8f30: fSneakLightMoveMult. One definition, two functions: its dynamic initializer 0x1429e8f30 and its atexit
// destructor 0x142b79050.
SettingT<GameSettingCollection> fSneakLightMoveMult("fSneakLightMoveMult", 0.2f);
}   // namespace f4m_142b79050

// @f4 0x142b79090
namespace f4m_142b79090 {
// src: PC_PDB_2019 0x1429e8fa0: fSneakLightMult. One definition, two functions: its dynamic initializer 0x1429e8fa0 and its atexit
// destructor 0x142b79090.
SettingT<GameSettingCollection> fSneakLightMult("fSneakLightMult", 0.33f);
}   // namespace f4m_142b79090

// @f4 0x142b790d0
namespace f4m_142b790d0 {
// src: PC_PDB_2019 0x1429e9010: fSneakLightRunMult. One definition, two functions: its dynamic initializer 0x1429e9010 and its atexit
// destructor 0x142b790d0.
SettingT<GameSettingCollection> fSneakLightRunMult("fSneakLightRunMult", 0.4f);
}   // namespace f4m_142b790d0

// @f4 0x142b79110
namespace f4m_142b79110 {
// src: PC_PDB_2019 0x1429e9080: fSneakMaxDistance. One definition, two functions: its dynamic initializer 0x1429e9080 and its atexit
// destructor 0x142b79110.
SettingT<GameSettingCollection> fSneakMaxDistance("fSneakMaxDistance", 4096.0f);
}   // namespace f4m_142b79110

// @f4 0x142b79150
namespace f4m_142b79150 {
// src: PC_PDB_2019 0x1429e90f0: fSneakNoticedMin. One definition, two functions: its dynamic initializer 0x1429e90f0 and its atexit
// destructor 0x142b79150.
SettingT<GameSettingCollection> fSneakNoticedMin("fSneakNoticedMin", 0.0f);
}   // namespace f4m_142b79150

// @f4 0x142b79190
namespace f4m_142b79190 {
// src: PC_PDB_2019 0x1429e9160: fSneakPerceptionSkillMax. One definition, two functions: its dynamic initializer 0x1429e9160 and its atexit
// destructor 0x142b79190.
SettingT<GameSettingCollection> fSneakPerceptionSkillMax("fSneakPerceptionSkillMax", 90.0f);
}   // namespace f4m_142b79190

// @f4 0x142b791d0
namespace f4m_142b791d0 {
// src: PC_PDB_2019 0x1429e91d0: fSneakPerceptionSkillMin. One definition, two functions: its dynamic initializer 0x1429e91d0 and its atexit
// destructor 0x142b791d0.
SettingT<GameSettingCollection> fSneakPerceptionSkillMin("fSneakPerceptionSkillMin", 10.0f);
}   // namespace f4m_142b791d0

// @f4 0x142b79210
namespace f4m_142b79210 {
// src: PC_PDB_2019 0x1429e9240: fSneakRunningMult. One definition, two functions: its dynamic initializer 0x1429e9240 and its atexit
// destructor 0x142b79210.
SettingT<GameSettingCollection> fSneakRunningMult("fSneakRunningMult", 2.0f);
}   // namespace f4m_142b79210

// @f4 0x142b79250
namespace f4m_142b79250 {
// src: PC_PDB_2019 0x1429e92b0: fSneakSizeBase. One definition, two functions: its dynamic initializer 0x1429e92b0 and its atexit
// destructor 0x142b79250.
SettingT<GameSettingCollection> fSneakSizeBase("fSneakSizeBase", 20.0f);
}   // namespace f4m_142b79250

// @f4 0x142b79290
namespace f4m_142b79290 {
// src: PC_PDB_2019 0x1429e9320: fSneakSkillMovementMult. One definition, two functions: its dynamic initializer 0x1429e9320 and its atexit
// destructor 0x142b79290.
SettingT<GameSettingCollection> fSneakSkillMovementMult("fSneakSkillMovementMult", 0.25f);
}   // namespace f4m_142b79290

// @f4 0x142b792d0
namespace f4m_142b792d0 {
// src: PC_PDB_2019 0x1429e9390: fSneakSkillMult. One definition, two functions: its dynamic initializer 0x1429e9390 and its atexit
// destructor 0x142b792d0.
SettingT<GameSettingCollection> fSneakSkillMult("fSneakSkillMult", 0.5f);
}   // namespace f4m_142b792d0

// @f4 0x142b79310
namespace f4m_142b79310 {
// src: PC_PDB_2019 0x1429e9400: fSneakSleepBonus. One definition, two functions: its dynamic initializer 0x1429e9400 and its atexit
// destructor 0x142b79310.
SettingT<GameSettingCollection> fSneakSleepBonus("fSneakSleepBonus", 0.0f);
}   // namespace f4m_142b79310

// @f4 0x142b79350
namespace f4m_142b79350 {
// src: PC_PDB_2019 0x1429e9470: fSneakSleepMod. One definition, two functions: its dynamic initializer 0x1429e9470 and its atexit
// destructor 0x142b79350.
SettingT<GameSettingCollection> fSneakSleepMod("fSneakSleepMod", 0.0f);
}   // namespace f4m_142b79350

// @f4 0x142b79390
namespace f4m_142b79390 {
// src: PC_PDB_2019 0x1429e94e0: fSneakSoundBaseValue. One definition, two functions: its dynamic initializer 0x1429e94e0 and its atexit
// destructor 0x142b79390.
SettingT<GameSettingCollection> fSneakSoundBaseValue("fSneakSoundBaseValue", -20.0f);
}   // namespace f4m_142b79390

// @f4 0x142b793d0
namespace f4m_142b793d0 {
// src: PC_PDB_2019 0x1429e9550: fSneakSoundLosMult. One definition, two functions: its dynamic initializer 0x1429e9550 and its atexit
// destructor 0x142b793d0.
SettingT<GameSettingCollection> fSneakSoundLosMult("fSneakSoundLosMult", 0.3f);
}   // namespace f4m_142b793d0

// @f4 0x142b79410
namespace f4m_142b79410 {
// src: PC_PDB_2019 0x1429e95c0: fSneakSoundRatingMult. One definition, two functions: its dynamic initializer 0x1429e95c0 and its atexit
// destructor 0x142b79410.
SettingT<GameSettingCollection> fSneakSoundRatingMult("fSneakSoundRatingMult", 0.025f);
}   // namespace f4m_142b79410

// @f4 0x142b79450
namespace f4m_142b79450 {
// src: PC_PDB_2019 0x1429e9630: fSneakSoundsMult. One definition, two functions: its dynamic initializer 0x1429e9630 and its atexit
// destructor 0x142b79450.
SettingT<GameSettingCollection> fSneakSoundsMult("fSneakSoundsMult", 1.0f);
}   // namespace f4m_142b79450

// @f4 0x142b79490
namespace f4m_142b79490 {
// src: PC_PDB_2019 0x1429e96a0: fSneakStealthBoyMult. One definition, two functions: its dynamic initializer 0x1429e96a0 and its atexit
// destructor 0x142b79490.
SettingT<GameSettingCollection> fSneakStealthBoyMult("fSneakStealthBoyMult", 0.0f);
}   // namespace f4m_142b79490

// @f4 0x142b794d0
namespace f4m_142b794d0 {
// src: PC_PDB_2019 0x1429e9710: fSneakTargetObservedDistanceMult. One definition, two functions: its dynamic initializer 0x1429e9710 and its atexit
// destructor 0x142b794d0.
SettingT<GameSettingCollection> fSneakTargetObservedDistanceMult("fSneakTargetObservedDistanceMult", 1.25f);
}   // namespace f4m_142b794d0

// @f4 0x142b79510
namespace f4m_142b79510 {
// src: PC_PDB_2019 0x1429e9780: fSneakVisualBaseValue. One definition, two functions: its dynamic initializer 0x1429e9780 and its atexit
// destructor 0x142b79510.
SettingT<GameSettingCollection> fSneakVisualBaseValue("fSneakVisualBaseValue", -20.0f);
}   // namespace f4m_142b79510

// @f4 0x142b79550
namespace f4m_142b79550 {
// src: PC_PDB_2019 0x1429e97f0: fSneakVisualCoverMod. One definition, two functions: its dynamic initializer 0x1429e97f0 and its atexit
// destructor 0x142b79550.
SettingT<GameSettingCollection> fSneakVisualCoverMod("fSneakVisualCoverMod", 0.5f);
}   // namespace f4m_142b79550

// @f4 0x142b79590
namespace f4m_142b79590 {
// src: PC_PDB_2019 0x1429e9860: fSneakVisualMinAngle. One definition, two functions: its dynamic initializer 0x1429e9860 and its atexit
// destructor 0x142b79590.
SettingT<GameSettingCollection> fSneakVisualMinAngle("fSneakVisualMinAngle", 45.0f);
}   // namespace f4m_142b79590

// @f4 0x142b795d0
namespace f4m_142b795d0 {
// src: PC_PDB_2019 0x1429e98d0: fSneakVisualMinDistanceMax. One definition, two functions: its dynamic initializer 0x1429e98d0 and its atexit
// destructor 0x142b795d0.
SettingT<GameSettingCollection> fSneakVisualMinDistanceMax("fSneakVisualMinDistanceMax", 300.0f);
}   // namespace f4m_142b795d0

// @f4 0x142b79610
namespace f4m_142b79610 {
// src: PC_PDB_2019 0x1429e9940: fSneakVisualMinDistanceMin. One definition, two functions: its dynamic initializer 0x1429e9940 and its atexit
// destructor 0x142b79610.
SettingT<GameSettingCollection> fSneakVisualMinDistanceMin("fSneakVisualMinDistanceMin", 150.0f);
}   // namespace f4m_142b79610

// @f4 0x142b79650
namespace f4m_142b79650 {
// src: PC_PDB_2019 0x1429e99b0: fSneakVisualMinValue. One definition, two functions: its dynamic initializer 0x1429e99b0 and its atexit
// destructor 0x142b79650.
SettingT<GameSettingCollection> fSneakVisualMinValue("fSneakVisualMinValue", 25.0f);
}   // namespace f4m_142b79650

// @f4 0x142b79690
namespace f4m_142b79690 {
// src: PC_PDB_2019 0x1429e9a20: fSneakVisualRatingMult. One definition, two functions: its dynamic initializer 0x1429e9a20 and its atexit
// destructor 0x142b79690.
SettingT<GameSettingCollection> fSneakVisualRatingMult("fSneakVisualRatingMult", 0.025f);
}   // namespace f4m_142b79690

// @f4 0x142b796d0
namespace f4m_142b796d0 {
// src: PC_PDB_2019 0x1429e9a90: fSortActorDistanceListTimer. One definition, two functions: its dynamic initializer 0x1429e9a90 and its atexit
// destructor 0x142b796d0.
SettingT<GameSettingCollection> fSortActorDistanceListTimer("fSortActorDistanceListTimer", 3.0f);
}   // namespace f4m_142b796d0

// @f4 0x142b79710
namespace f4m_142b79710 {
// src: PC_PDB_2019 0x1429e9b00: fSpeechcraftFavorMax. One definition, two functions: its dynamic initializer 0x1429e9b00 and its atexit
// destructor 0x142b79710.
SettingT<GameSettingCollection> fSpeechcraftFavorMax("fSpeechcraftFavorMax", 1.0f);
}   // namespace f4m_142b79710

// @f4 0x142b79750
namespace f4m_142b79750 {
// src: PC_PDB_2019 0x1429e9b70: fSpeechcraftFavorMin. One definition, two functions: its dynamic initializer 0x1429e9b70 and its atexit
// destructor 0x142b79750.
SettingT<GameSettingCollection> fSpeechcraftFavorMin("fSpeechcraftFavorMin", 0.5f);
}   // namespace f4m_142b79750

// @f4 0x142b79790
namespace f4m_142b79790 {
// src: PC_PDB_2019 0x1429e9be0: fSpellCastingDetectionHitActorMod. One definition, two functions: its dynamic initializer 0x1429e9be0 and its atexit
// destructor 0x142b79790.
SettingT<GameSettingCollection> fSpellCastingDetectionHitActorMod("fSpellCastingDetectionHitActorMod", 40.0f);
}   // namespace f4m_142b79790

// @f4 0x142b797d0
namespace f4m_142b797d0 {
// src: PC_PDB_2019 0x1429e9c50: fSpellCastingDetectionMod. One definition, two functions: its dynamic initializer 0x1429e9c50 and its atexit
// destructor 0x142b797d0.
SettingT<GameSettingCollection> fSpellCastingDetectionMod("fSpellCastingDetectionMod", 10.0f);
}   // namespace f4m_142b797d0

// @f4 0x142b79810
namespace f4m_142b79810 {
// src: PC_PDB_2019 0x1429e9cc0: fStaminaRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e9cc0 and its atexit
// destructor 0x142b79810.
SettingT<GameSettingCollection> fStaminaRegenDelayMax("fStaminaRegenDelayMax", 5.0f);
}   // namespace f4m_142b79810

// @f4 0x142b79850
namespace f4m_142b79850 {
// src: PC_PDB_2019 0x1429e9d30: fSummonedCreatureFadeOutSeconds. One definition, two functions: its dynamic initializer 0x1429e9d30 and its atexit
// destructor 0x142b79850.
SettingT<GameSettingCollection> fSummonedCreatureFadeOutSeconds("fSummonedCreatureFadeOutSeconds", 3.0f);
}   // namespace f4m_142b79850

// @f4 0x142b79890
namespace f4m_142b79890 {
// src: PC_PDB_2019 0x1429e9da0: fSummonedCreatureMaxFollowDist. One definition, two functions: its dynamic initializer 0x1429e9da0 and its atexit
// destructor 0x142b79890.
SettingT<GameSettingCollection> fSummonedCreatureMaxFollowDist("fSummonedCreatureMaxFollowDist", 400.0f);
}   // namespace f4m_142b79890

// @f4 0x142b798d0
namespace f4m_142b798d0 {
// src: PC_PDB_2019 0x1429e9e10: fSummonedCreatureMinFollowDist. One definition, two functions: its dynamic initializer 0x1429e9e10 and its atexit
// destructor 0x142b798d0.
SettingT<GameSettingCollection> fSummonedCreatureMinFollowDist("fSummonedCreatureMinFollowDist", 200.0f);
}   // namespace f4m_142b798d0

// @f4 0x142b79910
namespace f4m_142b79910 {
// src: PC_PDB_2019 0x1429e9e80: fTakeBackTimerSetting. One definition, two functions: its dynamic initializer 0x1429e9e80 and its atexit
// destructor 0x142b79910.
SettingT<GameSettingCollection> fTakeBackTimerSetting("fTakeBackTimerSetting", 20.0f);
}   // namespace f4m_142b79910

// @f4 0x142b79950
namespace f4m_142b79950 {
// src: PC_PDB_2019 0x1429e9ef0: fTeammateAggroOnDistancefromPlayer. One definition, two functions: its dynamic initializer 0x1429e9ef0 and its atexit
// destructor 0x142b79950.
SettingT<GameSettingCollection> fTeammateAggroOnDistancefromPlayer("fTeammateAggroOnDistancefromPlayer", 4000.0f);
}   // namespace f4m_142b79950

// @f4 0x142b79990
namespace f4m_142b79990 {
// src: PC_PDB_2019 0x1429e9f60: fTeleportDoorActivateDelayTimer. One definition, two functions: its dynamic initializer 0x1429e9f60 and its atexit
// destructor 0x142b79990.
SettingT<GameSettingCollection> fTeleportDoorActivateDelayTimer("fTeleportDoorActivateDelayTimer", 0.0f);
}   // namespace f4m_142b79990

// @f4 0x142b799d0
namespace f4m_142b799d0 {
// src: PC_PDB_2019 0x1429e9fd0: fTeleportDoorActivatePlayerBusyTimer. One definition, two functions: its dynamic initializer 0x1429e9fd0 and its atexit
// destructor 0x142b799d0.
SettingT<GameSettingCollection> fTeleportDoorActivatePlayerBusyTimer("fTeleportDoorActivatePlayerBusyTimer", 7.0f);
}   // namespace f4m_142b799d0

// @f4 0x142b79a10
namespace f4m_142b79a10 {
// src: PC_PDB_2019 0x1429ea040: fTimeBetweenIdleChatter. One definition, two functions: its dynamic initializer 0x1429ea040 and its atexit
// destructor 0x142b79a10.
SettingT<GameSettingCollection> fTimeBetweenIdleChatter("fTimeBetweenIdleChatter", 4.0f);
}   // namespace f4m_142b79a10

// @f4 0x142b79a50
namespace f4m_142b79a50 {
// src: PC_PDB_2019 0x1429ea0b0: fTriggerAvoidPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ea0b0 and its atexit
// destructor 0x142b79a50.
SettingT<GameSettingCollection> fTriggerAvoidPlayerDistance("fTriggerAvoidPlayerDistance", 400.0f);
}   // namespace f4m_142b79a50

// @f4 0x142b79a90
namespace f4m_142b79a90 {
// src: PC_PDB_2019 0x1429ea120: fVoiceRateBase. One definition, two functions: its dynamic initializer 0x1429ea120 and its atexit
// destructor 0x142b79a90.
SettingT<GameSettingCollection> fVoiceRateBase("fVoiceRateBase", 5.0f);
}   // namespace f4m_142b79a90

// @f4 0x142b79ad0
namespace f4m_142b79ad0 {
// src: PC_PDB_2019 0x1429ea190: fWarningTimer. One definition, two functions: its dynamic initializer 0x1429ea190 and its atexit
// destructor 0x142b79ad0.
SettingT<GameSettingCollection> fWarningTimer("fWarningTimer", 5.0f);
}   // namespace f4m_142b79ad0

// @f4 0x142b79b10
namespace f4m_142b79b10 {
// src: PC_PDB_2019 0x1429ea200: fWarningWarnTimer. One definition, two functions: its dynamic initializer 0x1429ea200 and its atexit
// destructor 0x142b79b10.
SettingT<GameSettingCollection> fWarningWarnTimer("fWarningWarnTimer", 1.0f);
}   // namespace f4m_142b79b10

// @f4 0x142b79b50
namespace f4m_142b79b50 {
// src: PC_PDB_2019 0x1429ea270: fWaterKnockdownSizeLarge. One definition, two functions: its dynamic initializer 0x1429ea270 and its atexit
// destructor 0x142b79b50.
SettingT<GameSettingCollection> fWaterKnockdownSizeLarge("fWaterKnockdownSizeLarge", 0.75f);
}   // namespace f4m_142b79b50

// @f4 0x142b79b90
namespace f4m_142b79b90 {
// src: PC_PDB_2019 0x1429ea2e0: fWaterKnockdownSizeNormal. One definition, two functions: its dynamic initializer 0x1429ea2e0 and its atexit
// destructor 0x142b79b90.
SettingT<GameSettingCollection> fWaterKnockdownSizeNormal("fWaterKnockdownSizeNormal", 0.5f);
}   // namespace f4m_142b79b90

// @f4 0x142b79bd0
namespace f4m_142b79bd0 {
// src: PC_PDB_2019 0x1429ea350: fWaterKnockdownSizeSmall. One definition, two functions: its dynamic initializer 0x1429ea350 and its atexit
// destructor 0x142b79bd0.
SettingT<GameSettingCollection> fWaterKnockdownSizeSmall("fWaterKnockdownSizeSmall", 0.25f);
}   // namespace f4m_142b79bd0

// @f4 0x142b79c10
namespace f4m_142b79c10 {
// src: PC_PDB_2019 0x1429ea3c0: fWaterKnockdownSizeVeryLarge. One definition, two functions: its dynamic initializer 0x1429ea3c0 and its atexit
// destructor 0x142b79c10.
SettingT<GameSettingCollection> fWaterKnockdownSizeVeryLarge("fWaterKnockdownSizeVeryLarge", 1.0f);
}   // namespace f4m_142b79c10

// @f4 0x142b79c50
namespace f4m_142b79c50 {
// src: PC_PDB_2019 0x1429ea430: fWaterKnockdownVelocity. One definition, two functions: its dynamic initializer 0x1429ea430 and its atexit
// destructor 0x142b79c50.
SettingT<GameSettingCollection> fWaterKnockdownVelocity("fWaterKnockdownVelocity", 10.0f);
}   // namespace f4m_142b79c50

// @f4 0x142b79c90
namespace f4m_142b79c90 {
// src: PC_PDB_2019 0x1429ea4a0: fXPModBase. One definition, two functions: its dynamic initializer 0x1429ea4a0 and its atexit
// destructor 0x142b79c90.
SettingT<GameSettingCollection> fXPModBase("fXPModBase", 0.5f);
}   // namespace f4m_142b79c90

// @f4 0x142b79cd0
namespace f4m_142b79cd0 {
// src: PC_PDB_2019 0x1429ea510: fXPModMult. One definition, two functions: its dynamic initializer 0x1429ea510 and its atexit
// destructor 0x142b79cd0.
SettingT<GameSettingCollection> fXPModMult("fXPModMult", 0.1f);
}   // namespace f4m_142b79cd0

// @f4 0x142b79d10
namespace f4m_142b79d10 {
// src: PC_PDB_2019 0x1429ea580: iAIMaxSocialDistanceToTriggerEvent. One definition, two functions: its dynamic initializer 0x1429ea580 and its atexit
// destructor 0x142b79d10.
SettingT<GameSettingCollection> iAIMaxSocialDistanceToTriggerEvent("iAIMaxSocialDistanceToTriggerEvent", 500);
}   // namespace f4m_142b79d10

// @f4 0x142b79d50
namespace f4m_142b79d50 {
// src: PC_PDB_2019 0x1429ea5e0: iAINumberActorsComplexScene. One definition, two functions: its dynamic initializer 0x1429ea5e0 and its atexit
// destructor 0x142b79d50.
SettingT<GameSettingCollection> iAINumberActorsComplexScene("iAINumberActorsComplexScene", 20);
}   // namespace f4m_142b79d50

// @f4 0x142b79d90
namespace f4m_142b79d90 {
// src: PC_PDB_2019 0x1429ea640: iAINumberDaysToStayAngryforCrime. One definition, two functions: its dynamic initializer 0x1429ea640 and its atexit
// destructor 0x142b79d90.
SettingT<GameSettingCollection> iAINumberDaysToStayAngryforCrime("iAINumberDaysToStayAngryforCrime", 1);
}   // namespace f4m_142b79d90

// @f4 0x142b79dd0
namespace f4m_142b79dd0 {
// src: PC_PDB_2019 0x1429ea6a0: iAINumberDaysToStayBribed. One definition, two functions: its dynamic initializer 0x1429ea6a0 and its atexit
// destructor 0x142b79dd0.
SettingT<GameSettingCollection> iAINumberDaysToStayBribed("iAINumberDaysToStayBribed", 1);
}   // namespace f4m_142b79dd0

// @f4 0x142b79e10
namespace f4m_142b79e10 {
// src: PC_PDB_2019 0x1429ea700: iAINumberDaysToStayIntimidated. One definition, two functions: its dynamic initializer 0x1429ea700 and its atexit
// destructor 0x142b79e10.
SettingT<GameSettingCollection> iAINumberDaysToStayIntimidated("iAINumberDaysToStayIntimidated", 1);
}   // namespace f4m_142b79e10

// @f4 0x142b79e50
namespace f4m_142b79e50 {
// src: PC_PDB_2019 0x1429ea760: iAISocialDistanceToTriggerEvent. One definition, two functions: its dynamic initializer 0x1429ea760 and its atexit
// destructor 0x142b79e50.
SettingT<GameSettingCollection> iAISocialDistanceToTriggerEvent("iAISocialDistanceToTriggerEvent", 90);
}   // namespace f4m_142b79e50

// @f4 0x142b79e90
namespace f4m_142b79e90 {
// src: PC_PDB_2019 0x1429ea7c0: iAIVoicefileFadeOut. One definition, two functions: its dynamic initializer 0x1429ea7c0 and its atexit
// destructor 0x142b79e90.
SettingT<GameSettingCollection> iAIVoicefileFadeOut("iAIVoicefileFadeOut", 1000);
}   // namespace f4m_142b79e90

// @f4 0x142b79ed0
namespace f4m_142b79ed0 {
// src: PC_PDB_2019 0x1429ea820: iActorIntelligenceHigh. One definition, two functions: its dynamic initializer 0x1429ea820 and its atexit
// destructor 0x142b79ed0.
SettingT<GameSettingCollection> iActorIntelligenceHigh("iActorIntelligenceHigh", 7);
}   // namespace f4m_142b79ed0

// @f4 0x142b79f10
namespace f4m_142b79f10 {
// src: PC_PDB_2019 0x1429ea880: iActorIntelligenceModerate. One definition, two functions: its dynamic initializer 0x1429ea880 and its atexit
// destructor 0x142b79f10.
SettingT<GameSettingCollection> iActorIntelligenceModerate("iActorIntelligenceModerate", 3);
}   // namespace f4m_142b79f10

// @f4 0x142b79f50
namespace f4m_142b79f50 {
// src: PC_PDB_2019 0x1429ea8e0: iActorIntelligenceNone. One definition, two functions: its dynamic initializer 0x1429ea8e0 and its atexit
// destructor 0x142b79f50.
SettingT<GameSettingCollection> iActorIntelligenceNone("iActorIntelligenceNone", 0);
}   // namespace f4m_142b79f50

// @f4 0x142b79f90
namespace f4m_142b79f90 {
// src: PC_PDB_2019 0x1429ea940: iActorIntelligenceNormal. One definition, two functions: its dynamic initializer 0x1429ea940 and its atexit
// destructor 0x142b79f90.
SettingT<GameSettingCollection> iActorIntelligenceNormal("iActorIntelligenceNormal", 5);
}   // namespace f4m_142b79f90

// @f4 0x142b79fd0
namespace f4m_142b79fd0 {
// src: PC_PDB_2019 0x1429ea9a0: iActorKeepTurnDegree. One definition, two functions: its dynamic initializer 0x1429ea9a0 and its atexit
// destructor 0x142b79fd0.
SettingT<GameSettingCollection> iActorKeepTurnDegree("iActorKeepTurnDegree", 10);
}   // namespace f4m_142b79fd0
