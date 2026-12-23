// src/f4staging/f4blk_142a20000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a2d060
namespace f4m_142a2d060 {
// src: PC_PDB_2019 0x142a2d060: fDistanceFadeActorAutoLoadDoor. One definition, two functions: its dynamic initializer 0x142a2d060 and its atexit
// destructor 0x142ba01f0.
SettingT<GameSettingCollection> fDistanceFadeActorAutoLoadDoor("fDistanceFadeActorAutoLoadDoor", 150.0f);
}   // namespace f4m_142a2d060

// @f4 0x142a2d0d0
namespace f4m_142a2d0d0 {
// src: PC_PDB_2019 0x142a2d0d0: fEnchantingCostExponent. One definition, two functions: its dynamic initializer 0x142a2d0d0 and its atexit
// destructor 0x142ba0230.
SettingT<GameSettingCollection> fEnchantingCostExponent("fEnchantingCostExponent", 1.1f);
}   // namespace f4m_142a2d0d0

// @f4 0x142a2d140
namespace f4m_142a2d140 {
// src: PC_PDB_2019 0x142a2d140: fEnchantingSkillCostBase. One definition, two functions: its dynamic initializer 0x142a2d140 and its atexit
// destructor 0x142ba0270.
SettingT<GameSettingCollection> fEnchantingSkillCostBase("fEnchantingSkillCostBase", 0.005f);
}   // namespace f4m_142a2d140

// @f4 0x142a2d1b0
namespace f4m_142a2d1b0 {
// src: PC_PDB_2019 0x142a2d1b0: fEnchantingSkillCostMult. One definition, two functions: its dynamic initializer 0x142a2d1b0 and its atexit
// destructor 0x142ba02b0.
SettingT<GameSettingCollection> fEnchantingSkillCostMult("fEnchantingSkillCostMult", 3.0f);
}   // namespace f4m_142a2d1b0

// @f4 0x142a2d220
namespace f4m_142a2d220 {
// src: PC_PDB_2019 0x142a2d220: fEnchantingSkillCostScale. One definition, two functions: its dynamic initializer 0x142a2d220 and its atexit
// destructor 0x142ba02f0.
SettingT<GameSettingCollection> fEnchantingSkillCostScale("fEnchantingSkillCostScale", 0.5f);
}   // namespace f4m_142a2d220

// @f4 0x142a2d290
namespace f4m_142a2d290 {
// src: PC_PDB_2019 0x142a2d290: fEnchantingSkillFactor. One definition, two functions: its dynamic initializer 0x142a2d290 and its atexit
// destructor 0x142ba0330.
SettingT<GameSettingCollection> fEnchantingSkillFactor("fEnchantingSkillFactor", 3.0f);
}   // namespace f4m_142a2d290

// @f4 0x142a2d300
namespace f4m_142a2d300 {
// src: PC_PDB_2019 0x142a2d300: fEnchantmentEffectPointsMult. One definition, two functions: its dynamic initializer 0x142a2d300 and its atexit
// destructor 0x142ba0370.
SettingT<GameSettingCollection> fEnchantmentEffectPointsMult("fEnchantmentEffectPointsMult", 0.4f);
}   // namespace f4m_142a2d300

// @f4 0x142a2d370
namespace f4m_142a2d370 {
// src: PC_PDB_2019 0x142a2d370: fEnchantmentPointsMult. One definition, two functions: its dynamic initializer 0x142a2d370 and its atexit
// destructor 0x142ba03b0.
SettingT<GameSettingCollection> fEnchantmentPointsMult("fEnchantmentPointsMult", 0.4f);
}   // namespace f4m_142a2d370

// @f4 0x142a2d3e0
namespace f4m_142a2d3e0 {
// src: PC_PDB_2019 0x142a2d3e0: fEssentialCompanionDeathTime. One definition, two functions: its dynamic initializer 0x142a2d3e0 and its atexit
// destructor 0x142ba03f0.
SettingT<GameSettingCollection> fEssentialCompanionDeathTime("fEssentialCompanionDeathTime", 10.0f);
}   // namespace f4m_142a2d3e0

// @f4 0x142a2d450
namespace f4m_142a2d450 {
// src: PC_PDB_2019 0x142a2d450: fEssentialDeathTime. One definition, two functions: its dynamic initializer 0x142a2d450 and its atexit
// destructor 0x142ba0430.
SettingT<GameSettingCollection> fEssentialDeathTime("fEssentialDeathTime", 30.0f);
}   // namespace f4m_142a2d450

// @f4 0x142a2d4c0
namespace f4m_142a2d4c0 {
// src: PC_PDB_2019 0x142a2d4c0: fEssentialHealthPercentReGain. One definition, two functions: its dynamic initializer 0x142a2d4c0 and its atexit
// destructor 0x142ba0470.
SettingT<GameSettingCollection> fEssentialHealthPercentReGain("fEssentialHealthPercentReGain", 0.3f);
}   // namespace f4m_142a2d4c0

// @f4 0x142a2d530
namespace f4m_142a2d530 {
// src: PC_PDB_2019 0x142a2d530: fEssentialStimpakTime. One definition, two functions: its dynamic initializer 0x142a2d530 and its atexit
// destructor 0x142ba04b0.
SettingT<GameSettingCollection> fEssentialStimpakTime("fEssentialStimpakTime", 2.0f);
}   // namespace f4m_142a2d530

// @f4 0x142a2d5a0
namespace f4m_142a2d5a0 {
// src: PC_PDB_2019 0x142a2d5a0: fExplosionDecalMinObjectSize. One definition, two functions: its dynamic initializer 0x142a2d5a0 and its atexit
// destructor 0x142ba04f0.
SettingT<GameSettingCollection> fExplosionDecalMinObjectSize("fExplosionDecalMinObjectSize", 64.0f);
}   // namespace f4m_142a2d5a0

// @f4 0x142a2d610
namespace f4m_142a2d610 {
// src: PC_PDB_2019 0x142a2d610: fExplosionForceClutterUpBias. One definition, two functions: its dynamic initializer 0x142a2d610 and its atexit
// destructor 0x142ba0530.
SettingT<GameSettingCollection> fExplosionForceClutterUpBias("fExplosionForceClutterUpBias", 0.5f);
}   // namespace f4m_142a2d610

// @f4 0x142a2d680
namespace f4m_142a2d680 {
// src: PC_PDB_2019 0x142a2d680: fExplosionForceKnockdownMinimum. One definition, two functions: its dynamic initializer 0x142a2d680 and its atexit
// destructor 0x142ba0570.
SettingT<GameSettingCollection> fExplosionForceKnockdownMinimum("fExplosionForceKnockdownMinimum", 0.15f);
}   // namespace f4m_142a2d680

// @f4 0x142a2d6f0
namespace f4m_142a2d6f0 {
// src: PC_PDB_2019 0x142a2d6f0: fExplosionForceMultAngular. One definition, two functions: its dynamic initializer 0x142a2d6f0 and its atexit
// destructor 0x142ba05b0.
SettingT<GameSettingCollection> fExplosionForceMultAngular("fExplosionForceMultAngular", 1.0f);
}   // namespace f4m_142a2d6f0

// @f4 0x142a2d760
namespace f4m_142a2d760 {
// src: PC_PDB_2019 0x142a2d760: fExplosionForceMultLinear. One definition, two functions: its dynamic initializer 0x142a2d760 and its atexit
// destructor 0x142ba05f0.
SettingT<GameSettingCollection> fExplosionForceMultLinear("fExplosionForceMultLinear", 1.0f);
}   // namespace f4m_142a2d760

// @f4 0x142a2d7d0
namespace f4m_142a2d7d0 {
// src: PC_PDB_2019 0x142a2d7d0: fExplosionImageSpaceSwapPower. One definition, two functions: its dynamic initializer 0x142a2d7d0 and its atexit
// destructor 0x142ba0630.
SettingT<GameSettingCollection> fExplosionImageSpaceSwapPower("fExplosionImageSpaceSwapPower", 0.6f);
}   // namespace f4m_142a2d7d0

// @f4 0x142a2d840
namespace f4m_142a2d840 {
// src: PC_PDB_2019 0x142a2d840: fExplosionKnockStateExplodeDownTime. One definition, two functions: its dynamic initializer 0x142a2d840 and its atexit
// destructor 0x142ba0670.
SettingT<GameSettingCollection> fExplosionKnockStateExplodeDownTime("fExplosionKnockStateExplodeDownTime", 15.0f);
}   // namespace f4m_142a2d840

// @f4 0x142a2d8b0
namespace f4m_142a2d8b0 {
// src: PC_PDB_2019 0x142a2d8b0: fExplosionLOSBuffer. One definition, two functions: its dynamic initializer 0x142a2d8b0 and its atexit
// destructor 0x142ba06b0.
SettingT<GameSettingCollection> fExplosionLOSBuffer("fExplosionLOSBuffer", 3.0f);
}   // namespace f4m_142a2d8b0

// @f4 0x142a2d920
namespace f4m_142a2d920 {
// src: PC_PDB_2019 0x142a2d920: fExplosionLOSBufferDistance. One definition, two functions: its dynamic initializer 0x142a2d920 and its atexit
// destructor 0x142ba06f0.
SettingT<GameSettingCollection> fExplosionLOSBufferDistance("fExplosionLOSBufferDistance", 24.0f);
}   // namespace f4m_142a2d920

// @f4 0x142a2d990
namespace f4m_142a2d990 {
// src: PC_PDB_2019 0x142a2d990: fExplosionMaxImpulse. One definition, two functions: its dynamic initializer 0x142a2d990 and its atexit
// destructor 0x142ba0730.
SettingT<GameSettingCollection> fExplosionMaxImpulse("fExplosionMaxImpulse", 8000.0f);
}   // namespace f4m_142a2d990

// @f4 0x142a2da00
namespace f4m_142a2da00 {
// src: PC_PDB_2019 0x142a2da00: fExplosionSourceRefMult. One definition, two functions: its dynamic initializer 0x142a2da00 and its atexit
// destructor 0x142ba0770.
SettingT<GameSettingCollection> fExplosionSourceRefMult("fExplosionSourceRefMult", 1.0f);
}   // namespace f4m_142a2da00

// @f4 0x142a2da70
namespace f4m_142a2da70 {
// src: PC_PDB_2019 0x142a2da70: fExplosionSplashRadius. One definition, two functions: its dynamic initializer 0x142a2da70 and its atexit
// destructor 0x142ba07b0.
SettingT<GameSettingCollection> fExplosionSplashRadius("fExplosionSplashRadius", 1.0f);
}   // namespace f4m_142a2da70

// @f4 0x142a2dae0
namespace f4m_142a2dae0 {
// src: PC_PDB_2019 0x142a2dae0: fExplosionWaterRadiusRatio. One definition, two functions: its dynamic initializer 0x142a2dae0 and its atexit
// destructor 0x142ba07f0.
SettingT<GameSettingCollection> fExplosionWaterRadiusRatio("fExplosionWaterRadiusRatio", 0.75f);
}   // namespace f4m_142a2dae0

// @f4 0x142a2db50
namespace f4m_142a2db50 {
// src: PC_PDB_2019 0x142a2db50: fFallLegDamageMult. One definition, two functions: its dynamic initializer 0x142a2db50 and its atexit
// destructor 0x142ba0830.
SettingT<GameSettingCollection> fFallLegDamageMult("fFallLegDamageMult", 0.5f);
}   // namespace f4m_142a2db50

// @f4 0x142a2dbc0
namespace f4m_142a2dbc0 {
// src: PC_PDB_2019 0x142a2dbc0: fFastTravelSpeedMult. One definition, two functions: its dynamic initializer 0x142a2dbc0 and its atexit
// destructor 0x142ba0870.
SettingT<GameSettingCollection> fFastTravelSpeedMult("fFastTravelSpeedMult", 1.0f);
}   // namespace f4m_142a2dbc0

// @f4 0x142a2dc30
namespace f4m_142a2dc30 {
// src: PC_PDB_2019 0x142a2dc30: fFeetUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a2dc30 and its atexit
// destructor 0x142ba08b0.
SettingT<GameSettingCollection> fFeetUnderwaterThreshold("fFeetUnderwaterThreshold", 0.3f);
}   // namespace f4m_142a2dc30

// @f4 0x142a2dca0
namespace f4m_142a2dca0 {
// src: PC_PDB_2019 0x142a2dca0: fGameOutofDialogueCameraMenuTimer. One definition, two functions: its dynamic initializer 0x142a2dca0 and its atexit
// destructor 0x142ba08f0.
SettingT<GameSettingCollection> fGameOutofDialogueCameraMenuTimer("fGameOutofDialogueCameraMenuTimer", 0.1f);
}   // namespace f4m_142a2dca0

// @f4 0x142a2dd10
namespace f4m_142a2dd10 {
// src: PC_PDB_2019 0x142a2dd10: fGameOutofDialogueMenuTimer. One definition, two functions: its dynamic initializer 0x142a2dd10 and its atexit
// destructor 0x142ba0930.
SettingT<GameSettingCollection> fGameOutofDialogueMenuTimer("fGameOutofDialogueMenuTimer", 25.0f);
}   // namespace f4m_142a2dd10

// @f4 0x142a2dd80
namespace f4m_142a2dd80 {
// src: PC_PDB_2019 0x142a2dd80: fGameplayImpulseMinMass. One definition, two functions: its dynamic initializer 0x142a2dd80 and its atexit
// destructor 0x142ba0970.
SettingT<GameSettingCollection> fGameplayImpulseMinMass("fGameplayImpulseMinMass", 5.0f);
}   // namespace f4m_142a2dd80

// @f4 0x142a2ddf0
namespace f4m_142a2ddf0 {
// src: PC_PDB_2019 0x142a2ddf0: fGameplayImpulseMultBiped. One definition, two functions: its dynamic initializer 0x142a2ddf0 and its atexit
// destructor 0x142ba09b0.
SettingT<GameSettingCollection> fGameplayImpulseMultBiped("fGameplayImpulseMultBiped", 0.2f);
}   // namespace f4m_142a2ddf0

// @f4 0x142a2de60
namespace f4m_142a2de60 {
// src: PC_PDB_2019 0x142a2de60: fGameplayImpulseMultClutter. One definition, two functions: its dynamic initializer 0x142a2de60 and its atexit
// destructor 0x142ba09f0.
SettingT<GameSettingCollection> fGameplayImpulseMultClutter("fGameplayImpulseMultClutter", 1.0f);
}   // namespace f4m_142a2de60

// @f4 0x142a2ded0
namespace f4m_142a2ded0 {
// src: PC_PDB_2019 0x142a2ded0: fGameplayImpulseMultDebrisLarge. One definition, two functions: its dynamic initializer 0x142a2ded0 and its atexit
// destructor 0x142ba0a30.
SettingT<GameSettingCollection> fGameplayImpulseMultDebrisLarge("fGameplayImpulseMultDebrisLarge", 1.0f);
}   // namespace f4m_142a2ded0

// @f4 0x142a2df40
namespace f4m_142a2df40 {
// src: PC_PDB_2019 0x142a2df40: fGameplayImpulseMultProp. One definition, two functions: its dynamic initializer 0x142a2df40 and its atexit
// destructor 0x142ba0a70.
SettingT<GameSettingCollection> fGameplayImpulseMultProp("fGameplayImpulseMultProp", 0.1f);
}   // namespace f4m_142a2df40

// @f4 0x142a2dfb0
namespace f4m_142a2dfb0 {
// src: PC_PDB_2019 0x142a2dfb0: fGameplayImpulseMultTrap. One definition, two functions: its dynamic initializer 0x142a2dfb0 and its atexit
// destructor 0x142ba0ab0.
SettingT<GameSettingCollection> fGameplayImpulseMultTrap("fGameplayImpulseMultTrap", 0.15f);
}   // namespace f4m_142a2dfb0
