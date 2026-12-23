// src/f4staging/f4blk_142ba0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ba0030
namespace f4m_142ba0030 {
// src: PC_PDB_2019 0x142a2cd50: fDiffMultXP_VE. One definition, two functions: its dynamic initializer 0x142a2cd50 and its atexit
// destructor 0x142ba0030.
SettingT<GameSettingCollection> fDiffMultXP_VE("fDiffMultXPVE", 0.5f);
}   // namespace f4m_142ba0030

// @f4 0x142ba0070
namespace f4m_142ba0070 {
// src: PC_PDB_2019 0x142a2cdc0: fDiffMultXP_VH. One definition, two functions: its dynamic initializer 0x142a2cdc0 and its atexit
// destructor 0x142ba0070.
SettingT<GameSettingCollection> fDiffMultXP_VH("fDiffMultXPVH", 2.0f);
}   // namespace f4m_142ba0070

// @f4 0x142ba00b0
namespace f4m_142ba00b0 {
// src: PC_PDB_2019 0x142a2ce30: fDifficultyDefaultValue. One definition, two functions: its dynamic initializer 0x142a2ce30 and its atexit
// destructor 0x142ba00b0.
SettingT<GameSettingCollection> fDifficultyDefaultValue("fDifficultyDefaultValue", 0.0f);
}   // namespace f4m_142ba00b0

// @f4 0x142ba00f0
namespace f4m_142ba00f0 {
// src: PC_PDB_2019 0x142a2cea0: fDifficultyMaxValue. One definition, two functions: its dynamic initializer 0x142a2cea0 and its atexit
// destructor 0x142ba00f0.
SettingT<GameSettingCollection> fDifficultyMaxValue("fDifficultyMaxValue", 2.0f);
}   // namespace f4m_142ba00f0

// @f4 0x142ba0130
namespace f4m_142ba0130 {
// src: PC_PDB_2019 0x142a2cf10: fDifficultyMinValue. One definition, two functions: its dynamic initializer 0x142a2cf10 and its atexit
// destructor 0x142ba0130.
SettingT<GameSettingCollection> fDifficultyMinValue("fDifficultyMinValue", -2.0f);
}   // namespace f4m_142ba0130

// @f4 0x142ba0170
namespace f4m_142ba0170 {
// src: PC_PDB_2019 0x142a2cf80: fDisenchantSkillUse. One definition, two functions: its dynamic initializer 0x142a2cf80 and its atexit
// destructor 0x142ba0170.
SettingT<GameSettingCollection> fDisenchantSkillUse("fDisenchantSkillUse", 6.0f);
}   // namespace f4m_142ba0170

// @f4 0x142ba01b0
namespace f4m_142ba01b0 {
// src: PC_PDB_2019 0x142a2cff0: fDistanceAutomaticallyActivateDoor. One definition, two functions: its dynamic initializer 0x142a2cff0 and its atexit
// destructor 0x142ba01b0.
SettingT<GameSettingCollection> fDistanceAutomaticallyActivateDoor("fDistanceAutomaticallyActivateDoor", 250.0f);
}   // namespace f4m_142ba01b0

// @f4 0x142ba01f0
namespace f4m_142ba01f0 {
// src: PC_PDB_2019 0x142a2d060: fDistanceFadeActorAutoLoadDoor. One definition, two functions: its dynamic initializer 0x142a2d060 and its atexit
// destructor 0x142ba01f0.
SettingT<GameSettingCollection> fDistanceFadeActorAutoLoadDoor("fDistanceFadeActorAutoLoadDoor", 150.0f);
}   // namespace f4m_142ba01f0

// @f4 0x142ba0230
namespace f4m_142ba0230 {
// src: PC_PDB_2019 0x142a2d0d0: fEnchantingCostExponent. One definition, two functions: its dynamic initializer 0x142a2d0d0 and its atexit
// destructor 0x142ba0230.
SettingT<GameSettingCollection> fEnchantingCostExponent("fEnchantingCostExponent", 1.1f);
}   // namespace f4m_142ba0230

// @f4 0x142ba0270
namespace f4m_142ba0270 {
// src: PC_PDB_2019 0x142a2d140: fEnchantingSkillCostBase. One definition, two functions: its dynamic initializer 0x142a2d140 and its atexit
// destructor 0x142ba0270.
SettingT<GameSettingCollection> fEnchantingSkillCostBase("fEnchantingSkillCostBase", 0.005f);
}   // namespace f4m_142ba0270

// @f4 0x142ba02b0
namespace f4m_142ba02b0 {
// src: PC_PDB_2019 0x142a2d1b0: fEnchantingSkillCostMult. One definition, two functions: its dynamic initializer 0x142a2d1b0 and its atexit
// destructor 0x142ba02b0.
SettingT<GameSettingCollection> fEnchantingSkillCostMult("fEnchantingSkillCostMult", 3.0f);
}   // namespace f4m_142ba02b0

// @f4 0x142ba02f0
namespace f4m_142ba02f0 {
// src: PC_PDB_2019 0x142a2d220: fEnchantingSkillCostScale. One definition, two functions: its dynamic initializer 0x142a2d220 and its atexit
// destructor 0x142ba02f0.
SettingT<GameSettingCollection> fEnchantingSkillCostScale("fEnchantingSkillCostScale", 0.5f);
}   // namespace f4m_142ba02f0

// @f4 0x142ba0330
namespace f4m_142ba0330 {
// src: PC_PDB_2019 0x142a2d290: fEnchantingSkillFactor. One definition, two functions: its dynamic initializer 0x142a2d290 and its atexit
// destructor 0x142ba0330.
SettingT<GameSettingCollection> fEnchantingSkillFactor("fEnchantingSkillFactor", 3.0f);
}   // namespace f4m_142ba0330

// @f4 0x142ba0370
namespace f4m_142ba0370 {
// src: PC_PDB_2019 0x142a2d300: fEnchantmentEffectPointsMult. One definition, two functions: its dynamic initializer 0x142a2d300 and its atexit
// destructor 0x142ba0370.
SettingT<GameSettingCollection> fEnchantmentEffectPointsMult("fEnchantmentEffectPointsMult", 0.4f);
}   // namespace f4m_142ba0370

// @f4 0x142ba03b0
namespace f4m_142ba03b0 {
// src: PC_PDB_2019 0x142a2d370: fEnchantmentPointsMult. One definition, two functions: its dynamic initializer 0x142a2d370 and its atexit
// destructor 0x142ba03b0.
SettingT<GameSettingCollection> fEnchantmentPointsMult("fEnchantmentPointsMult", 0.4f);
}   // namespace f4m_142ba03b0

// @f4 0x142ba03f0
namespace f4m_142ba03f0 {
// src: PC_PDB_2019 0x142a2d3e0: fEssentialCompanionDeathTime. One definition, two functions: its dynamic initializer 0x142a2d3e0 and its atexit
// destructor 0x142ba03f0.
SettingT<GameSettingCollection> fEssentialCompanionDeathTime("fEssentialCompanionDeathTime", 10.0f);
}   // namespace f4m_142ba03f0

// @f4 0x142ba0430
namespace f4m_142ba0430 {
// src: PC_PDB_2019 0x142a2d450: fEssentialDeathTime. One definition, two functions: its dynamic initializer 0x142a2d450 and its atexit
// destructor 0x142ba0430.
SettingT<GameSettingCollection> fEssentialDeathTime("fEssentialDeathTime", 30.0f);
}   // namespace f4m_142ba0430

// @f4 0x142ba0470
namespace f4m_142ba0470 {
// src: PC_PDB_2019 0x142a2d4c0: fEssentialHealthPercentReGain. One definition, two functions: its dynamic initializer 0x142a2d4c0 and its atexit
// destructor 0x142ba0470.
SettingT<GameSettingCollection> fEssentialHealthPercentReGain("fEssentialHealthPercentReGain", 0.3f);
}   // namespace f4m_142ba0470

// @f4 0x142ba04b0
namespace f4m_142ba04b0 {
// src: PC_PDB_2019 0x142a2d530: fEssentialStimpakTime. One definition, two functions: its dynamic initializer 0x142a2d530 and its atexit
// destructor 0x142ba04b0.
SettingT<GameSettingCollection> fEssentialStimpakTime("fEssentialStimpakTime", 2.0f);
}   // namespace f4m_142ba04b0

// @f4 0x142ba04f0
namespace f4m_142ba04f0 {
// src: PC_PDB_2019 0x142a2d5a0: fExplosionDecalMinObjectSize. One definition, two functions: its dynamic initializer 0x142a2d5a0 and its atexit
// destructor 0x142ba04f0.
SettingT<GameSettingCollection> fExplosionDecalMinObjectSize("fExplosionDecalMinObjectSize", 64.0f);
}   // namespace f4m_142ba04f0

// @f4 0x142ba0530
namespace f4m_142ba0530 {
// src: PC_PDB_2019 0x142a2d610: fExplosionForceClutterUpBias. One definition, two functions: its dynamic initializer 0x142a2d610 and its atexit
// destructor 0x142ba0530.
SettingT<GameSettingCollection> fExplosionForceClutterUpBias("fExplosionForceClutterUpBias", 0.5f);
}   // namespace f4m_142ba0530

// @f4 0x142ba0570
namespace f4m_142ba0570 {
// src: PC_PDB_2019 0x142a2d680: fExplosionForceKnockdownMinimum. One definition, two functions: its dynamic initializer 0x142a2d680 and its atexit
// destructor 0x142ba0570.
SettingT<GameSettingCollection> fExplosionForceKnockdownMinimum("fExplosionForceKnockdownMinimum", 0.15f);
}   // namespace f4m_142ba0570

// @f4 0x142ba05b0
namespace f4m_142ba05b0 {
// src: PC_PDB_2019 0x142a2d6f0: fExplosionForceMultAngular. One definition, two functions: its dynamic initializer 0x142a2d6f0 and its atexit
// destructor 0x142ba05b0.
SettingT<GameSettingCollection> fExplosionForceMultAngular("fExplosionForceMultAngular", 1.0f);
}   // namespace f4m_142ba05b0

// @f4 0x142ba05f0
namespace f4m_142ba05f0 {
// src: PC_PDB_2019 0x142a2d760: fExplosionForceMultLinear. One definition, two functions: its dynamic initializer 0x142a2d760 and its atexit
// destructor 0x142ba05f0.
SettingT<GameSettingCollection> fExplosionForceMultLinear("fExplosionForceMultLinear", 1.0f);
}   // namespace f4m_142ba05f0

// @f4 0x142ba0630
namespace f4m_142ba0630 {
// src: PC_PDB_2019 0x142a2d7d0: fExplosionImageSpaceSwapPower. One definition, two functions: its dynamic initializer 0x142a2d7d0 and its atexit
// destructor 0x142ba0630.
SettingT<GameSettingCollection> fExplosionImageSpaceSwapPower("fExplosionImageSpaceSwapPower", 0.6f);
}   // namespace f4m_142ba0630

// @f4 0x142ba0670
namespace f4m_142ba0670 {
// src: PC_PDB_2019 0x142a2d840: fExplosionKnockStateExplodeDownTime. One definition, two functions: its dynamic initializer 0x142a2d840 and its atexit
// destructor 0x142ba0670.
SettingT<GameSettingCollection> fExplosionKnockStateExplodeDownTime("fExplosionKnockStateExplodeDownTime", 15.0f);
}   // namespace f4m_142ba0670

// @f4 0x142ba06b0
namespace f4m_142ba06b0 {
// src: PC_PDB_2019 0x142a2d8b0: fExplosionLOSBuffer. One definition, two functions: its dynamic initializer 0x142a2d8b0 and its atexit
// destructor 0x142ba06b0.
SettingT<GameSettingCollection> fExplosionLOSBuffer("fExplosionLOSBuffer", 3.0f);
}   // namespace f4m_142ba06b0

// @f4 0x142ba06f0
namespace f4m_142ba06f0 {
// src: PC_PDB_2019 0x142a2d920: fExplosionLOSBufferDistance. One definition, two functions: its dynamic initializer 0x142a2d920 and its atexit
// destructor 0x142ba06f0.
SettingT<GameSettingCollection> fExplosionLOSBufferDistance("fExplosionLOSBufferDistance", 24.0f);
}   // namespace f4m_142ba06f0

// @f4 0x142ba0730
namespace f4m_142ba0730 {
// src: PC_PDB_2019 0x142a2d990: fExplosionMaxImpulse. One definition, two functions: its dynamic initializer 0x142a2d990 and its atexit
// destructor 0x142ba0730.
SettingT<GameSettingCollection> fExplosionMaxImpulse("fExplosionMaxImpulse", 8000.0f);
}   // namespace f4m_142ba0730

// @f4 0x142ba0770
namespace f4m_142ba0770 {
// src: PC_PDB_2019 0x142a2da00: fExplosionSourceRefMult. One definition, two functions: its dynamic initializer 0x142a2da00 and its atexit
// destructor 0x142ba0770.
SettingT<GameSettingCollection> fExplosionSourceRefMult("fExplosionSourceRefMult", 1.0f);
}   // namespace f4m_142ba0770

// @f4 0x142ba07b0
namespace f4m_142ba07b0 {
// src: PC_PDB_2019 0x142a2da70: fExplosionSplashRadius. One definition, two functions: its dynamic initializer 0x142a2da70 and its atexit
// destructor 0x142ba07b0.
SettingT<GameSettingCollection> fExplosionSplashRadius("fExplosionSplashRadius", 1.0f);
}   // namespace f4m_142ba07b0

// @f4 0x142ba07f0
namespace f4m_142ba07f0 {
// src: PC_PDB_2019 0x142a2dae0: fExplosionWaterRadiusRatio. One definition, two functions: its dynamic initializer 0x142a2dae0 and its atexit
// destructor 0x142ba07f0.
SettingT<GameSettingCollection> fExplosionWaterRadiusRatio("fExplosionWaterRadiusRatio", 0.75f);
}   // namespace f4m_142ba07f0

// @f4 0x142ba0830
namespace f4m_142ba0830 {
// src: PC_PDB_2019 0x142a2db50: fFallLegDamageMult. One definition, two functions: its dynamic initializer 0x142a2db50 and its atexit
// destructor 0x142ba0830.
SettingT<GameSettingCollection> fFallLegDamageMult("fFallLegDamageMult", 0.5f);
}   // namespace f4m_142ba0830

// @f4 0x142ba0870
namespace f4m_142ba0870 {
// src: PC_PDB_2019 0x142a2dbc0: fFastTravelSpeedMult. One definition, two functions: its dynamic initializer 0x142a2dbc0 and its atexit
// destructor 0x142ba0870.
SettingT<GameSettingCollection> fFastTravelSpeedMult("fFastTravelSpeedMult", 1.0f);
}   // namespace f4m_142ba0870

// @f4 0x142ba08b0
namespace f4m_142ba08b0 {
// src: PC_PDB_2019 0x142a2dc30: fFeetUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a2dc30 and its atexit
// destructor 0x142ba08b0.
SettingT<GameSettingCollection> fFeetUnderwaterThreshold("fFeetUnderwaterThreshold", 0.3f);
}   // namespace f4m_142ba08b0

// @f4 0x142ba08f0
namespace f4m_142ba08f0 {
// src: PC_PDB_2019 0x142a2dca0: fGameOutofDialogueCameraMenuTimer. One definition, two functions: its dynamic initializer 0x142a2dca0 and its atexit
// destructor 0x142ba08f0.
SettingT<GameSettingCollection> fGameOutofDialogueCameraMenuTimer("fGameOutofDialogueCameraMenuTimer", 0.1f);
}   // namespace f4m_142ba08f0

// @f4 0x142ba0930
namespace f4m_142ba0930 {
// src: PC_PDB_2019 0x142a2dd10: fGameOutofDialogueMenuTimer. One definition, two functions: its dynamic initializer 0x142a2dd10 and its atexit
// destructor 0x142ba0930.
SettingT<GameSettingCollection> fGameOutofDialogueMenuTimer("fGameOutofDialogueMenuTimer", 25.0f);
}   // namespace f4m_142ba0930

// @f4 0x142ba0970
namespace f4m_142ba0970 {
// src: PC_PDB_2019 0x142a2dd80: fGameplayImpulseMinMass. One definition, two functions: its dynamic initializer 0x142a2dd80 and its atexit
// destructor 0x142ba0970.
SettingT<GameSettingCollection> fGameplayImpulseMinMass("fGameplayImpulseMinMass", 5.0f);
}   // namespace f4m_142ba0970

// @f4 0x142ba09b0
namespace f4m_142ba09b0 {
// src: PC_PDB_2019 0x142a2ddf0: fGameplayImpulseMultBiped. One definition, two functions: its dynamic initializer 0x142a2ddf0 and its atexit
// destructor 0x142ba09b0.
SettingT<GameSettingCollection> fGameplayImpulseMultBiped("fGameplayImpulseMultBiped", 0.2f);
}   // namespace f4m_142ba09b0

// @f4 0x142ba09f0
namespace f4m_142ba09f0 {
// src: PC_PDB_2019 0x142a2de60: fGameplayImpulseMultClutter. One definition, two functions: its dynamic initializer 0x142a2de60 and its atexit
// destructor 0x142ba09f0.
SettingT<GameSettingCollection> fGameplayImpulseMultClutter("fGameplayImpulseMultClutter", 1.0f);
}   // namespace f4m_142ba09f0

// @f4 0x142ba0a30
namespace f4m_142ba0a30 {
// src: PC_PDB_2019 0x142a2ded0: fGameplayImpulseMultDebrisLarge. One definition, two functions: its dynamic initializer 0x142a2ded0 and its atexit
// destructor 0x142ba0a30.
SettingT<GameSettingCollection> fGameplayImpulseMultDebrisLarge("fGameplayImpulseMultDebrisLarge", 1.0f);
}   // namespace f4m_142ba0a30

// @f4 0x142ba0a70
namespace f4m_142ba0a70 {
// src: PC_PDB_2019 0x142a2df40: fGameplayImpulseMultProp. One definition, two functions: its dynamic initializer 0x142a2df40 and its atexit
// destructor 0x142ba0a70.
SettingT<GameSettingCollection> fGameplayImpulseMultProp("fGameplayImpulseMultProp", 0.1f);
}   // namespace f4m_142ba0a70

// @f4 0x142ba0ab0
namespace f4m_142ba0ab0 {
// src: PC_PDB_2019 0x142a2dfb0: fGameplayImpulseMultTrap. One definition, two functions: its dynamic initializer 0x142a2dfb0 and its atexit
// destructor 0x142ba0ab0.
SettingT<GameSettingCollection> fGameplayImpulseMultTrap("fGameplayImpulseMultTrap", 0.15f);
}   // namespace f4m_142ba0ab0

// @f4 0x142ba0af0
namespace f4m_142ba0af0 {
// src: PC_PDB_2019 0x142a2e020: fGameplayImpulseScale. One definition, two functions: its dynamic initializer 0x142a2e020 and its atexit
// destructor 0x142ba0af0.
SettingT<GameSettingCollection> fGameplayImpulseScale("fGameplayImpulseScale", 150.0f);
}   // namespace f4m_142ba0af0

// @f4 0x142ba0b30
namespace f4m_142ba0b30 {
// src: PC_PDB_2019 0x142a2e090: fGameplaySpeakingEmotionMaxChangeValue. One definition, two functions: its dynamic initializer 0x142a2e090 and its atexit
// destructor 0x142ba0b30.
SettingT<GameSettingCollection> fGameplaySpeakingEmotionMaxChangeValue("fGameplaySpeakingEmotionMaxChangeValue", 1.5f);
}   // namespace f4m_142ba0b30

// @f4 0x142ba0b70
namespace f4m_142ba0b70 {
// src: PC_PDB_2019 0x142a2e100: fGameplaySpeakingEmotionMinChangeValue. One definition, two functions: its dynamic initializer 0x142a2e100 and its atexit
// destructor 0x142ba0b70.
SettingT<GameSettingCollection> fGameplaySpeakingEmotionMinChangeValue("fGameplaySpeakingEmotionMinChangeValue", 0.0f);
}   // namespace f4m_142ba0b70

// @f4 0x142ba0bb0
namespace f4m_142ba0bb0 {
// src: PC_PDB_2019 0x142a2e170: fGameplayVoiceFilePadding. One definition, two functions: its dynamic initializer 0x142a2e170 and its atexit
// destructor 0x142ba0bb0.
SettingT<GameSettingCollection> fGameplayVoiceFilePadding("fGameplayVoiceFilePadding", 0.0f);
}   // namespace f4m_142ba0bb0

// @f4 0x142ba0bf0
namespace f4m_142ba0bf0 {
// src: PC_PDB_2019 0x142a2e1e0: fGameplayiSpeakingEmotionMaxDeltaChange. One definition, two functions: its dynamic initializer 0x142a2e1e0 and its atexit
// destructor 0x142ba0bf0.
SettingT<GameSettingCollection> fGameplayiSpeakingEmotionMaxDeltaChange("fGameplayiSpeakingEmotionMaxDeltaChange", 30.0f);
}   // namespace f4m_142ba0bf0

// @f4 0x142ba0c30
namespace f4m_142ba0c30 {
// src: PC_PDB_2019 0x142a2e250: fGameplayiSpeakingEmotionMinDeltaChange. One definition, two functions: its dynamic initializer 0x142a2e250 and its atexit
// destructor 0x142ba0c30.
SettingT<GameSettingCollection> fGameplayiSpeakingEmotionMinDeltaChange("fGameplayiSpeakingEmotionMinDeltaChange", 30.0f);
}   // namespace f4m_142ba0c30

// @f4 0x142ba0c70
namespace f4m_142ba0c70 {
// src: PC_PDB_2019 0x142a2e2c0: fGrabMaxWeightRunning. One definition, two functions: its dynamic initializer 0x142a2e2c0 and its atexit
// destructor 0x142ba0c70.
SettingT<GameSettingCollection> fGrabMaxWeightRunning("fGrabMaxWeightRunning", 50.0f);
}   // namespace f4m_142ba0c70

// @f4 0x142ba0cb0
namespace f4m_142ba0cb0 {
// src: PC_PDB_2019 0x142a2e330: fGrabMaxWeightWalking. One definition, two functions: its dynamic initializer 0x142a2e330 and its atexit
// destructor 0x142ba0cb0.
SettingT<GameSettingCollection> fGrabMaxWeightWalking("fGrabMaxWeightWalking", 100.0f);
}   // namespace f4m_142ba0cb0

// @f4 0x142ba0cf0
namespace f4m_142ba0cf0 {
// src: PC_PDB_2019 0x142a2e3a0: fHackingExperienceBase. One definition, two functions: its dynamic initializer 0x142a2e3a0 and its atexit
// destructor 0x142ba0cf0.
SettingT<GameSettingCollection> fHackingExperienceBase("fHackingExperienceBase", 10.0f);
}   // namespace f4m_142ba0cf0

// @f4 0x142ba0d30
namespace f4m_142ba0d30 {
// src: PC_PDB_2019 0x142a2e410: fHazardDropMaxDistance. One definition, two functions: its dynamic initializer 0x142a2e410 and its atexit
// destructor 0x142ba0d30.
SettingT<GameSettingCollection> fHazardDropMaxDistance("fHazardDropMaxDistance", 1024.0f);
}   // namespace f4m_142ba0d30

// @f4 0x142ba0d70
namespace f4m_142ba0d70 {
// src: PC_PDB_2019 0x142a2e480: fHorseMountOffsetX. One definition, two functions: its dynamic initializer 0x142a2e480 and its atexit
// destructor 0x142ba0d70.
SettingT<GameSettingCollection> fHorseMountOffsetX("fHorseMountOffsetX", -63.479f);
}   // namespace f4m_142ba0d70

// @f4 0x142ba0db0
namespace f4m_142ba0db0 {
// src: PC_PDB_2019 0x142a2e4f0: fHorseMountOffsetY. One definition, two functions: its dynamic initializer 0x142a2e4f0 and its atexit
// destructor 0x142ba0db0.
SettingT<GameSettingCollection> fHorseMountOffsetY("fHorseMountOffsetY", 0.0f);
}   // namespace f4m_142ba0db0

// @f4 0x142ba0df0
namespace f4m_142ba0df0 {
// src: PC_PDB_2019 0x142a2e560: fHostileActorExteriorDistance. One definition, two functions: its dynamic initializer 0x142a2e560 and its atexit
// destructor 0x142ba0df0.
SettingT<GameSettingCollection> fHostileActorExteriorDistance("fHostileActorExteriorDistance", 3000.0f);
}   // namespace f4m_142ba0df0

// @f4 0x142ba0e30
namespace f4m_142ba0e30 {
// src: PC_PDB_2019 0x142a2e5d0: fHostileActorInteriorDistance. One definition, two functions: its dynamic initializer 0x142a2e5d0 and its atexit
// destructor 0x142ba0e30.
SettingT<GameSettingCollection> fHostileActorInteriorDistance("fHostileActorInteriorDistance", 2000.0f);
}   // namespace f4m_142ba0e30

// @f4 0x142ba0e70
namespace f4m_142ba0e70 {
// src: PC_PDB_2019 0x142a2e640: fHostileFlyingActorExteriorDistance. One definition, two functions: its dynamic initializer 0x142a2e640 and its atexit
// destructor 0x142ba0e70.
SettingT<GameSettingCollection> fHostileFlyingActorExteriorDistance("fHostileFlyingActorExteriorDistance", 15000.0f);
}   // namespace f4m_142ba0e70

// @f4 0x142ba0eb0
namespace f4m_142ba0eb0 {
// src: PC_PDB_2019 0x142a2e6b0: fImpactShaderMaxDistance. One definition, two functions: its dynamic initializer 0x142a2e6b0 and its atexit
// destructor 0x142ba0eb0.
SettingT<GameSettingCollection> fImpactShaderMaxDistance("fImpactShaderMaxDistance", 5000.0f);
}   // namespace f4m_142ba0eb0

// @f4 0x142ba0ef0
namespace f4m_142ba0ef0 {
// src: PC_PDB_2019 0x142a2e720: fImpactShaderMaxMagnitude. One definition, two functions: its dynamic initializer 0x142a2e720 and its atexit
// destructor 0x142ba0ef0.
SettingT<GameSettingCollection> fImpactShaderMaxMagnitude("fImpactShaderMaxMagnitude", 5.0f);
}   // namespace f4m_142ba0ef0

// @f4 0x142ba0f30
namespace f4m_142ba0f30 {
// src: PC_PDB_2019 0x142a2e790: fImpactShaderMinMagnitude. One definition, two functions: its dynamic initializer 0x142a2e790 and its atexit
// destructor 0x142ba0f30.
SettingT<GameSettingCollection> fImpactShaderMinMagnitude("fImpactShaderMinMagnitude", 0.1f);
}   // namespace f4m_142ba0f30

// @f4 0x142ba0f70
namespace f4m_142ba0f70 {
// src: PC_PDB_2019 0x142a2e800: fItemRepairCostMult. One definition, two functions: its dynamic initializer 0x142a2e800 and its atexit
// destructor 0x142ba0f70.
SettingT<GameSettingCollection> fItemRepairCostMult("fItemRepairCostMult", 1.0f);
}   // namespace f4m_142ba0f70

// @f4 0x142ba0fb0
namespace f4m_142ba0fb0 {
// src: PC_PDB_2019 0x142a2e870: fJumpDoubleMult. One definition, two functions: its dynamic initializer 0x142a2e870 and its atexit
// destructor 0x142ba0fb0.
SettingT<GameSettingCollection> fJumpDoubleMult("fJumpDoubleMult", 0.5f);
}   // namespace f4m_142ba0fb0

// @f4 0x142ba0ff0
namespace f4m_142ba0ff0 {
// src: PC_PDB_2019 0x142a2e8e0: fJumpFallHeightExponent. One definition, two functions: its dynamic initializer 0x142a2e8e0 and its atexit
// destructor 0x142ba0ff0.
SettingT<GameSettingCollection> fJumpFallHeightExponent("fJumpFallHeightExponent", 1.65f);
}   // namespace f4m_142ba0ff0
