// src/f4staging/f4blk_142ba0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ba7020
namespace f4m_142ba7020 {
// src: PC_PDB_2019 0x142a38c30: fMagicConcentrationNotCasterMaintainedTimer. One definition, two functions: its dynamic initializer 0x142a38c30 and its atexit
// destructor 0x142ba7020.
SettingT<GameSettingCollection> fMagicConcentrationNotCasterMaintainedTimer("fMagicConcentrationNotCasterMaintainedTimer", 1.0f);
}   // namespace f4m_142ba7020

// @f4 0x142ba7060
namespace f4m_142ba7060 {
// src: PC_PDB_2019 0x142a38ca0: fMagicCostScale. One definition, two functions: its dynamic initializer 0x142a38ca0 and its atexit
// destructor 0x142ba7060.
SettingT<GameSettingCollection> fMagicCostScale("fMagicCostScale", 1.1f);
}   // namespace f4m_142ba7060

// @f4 0x142ba70a0
namespace f4m_142ba70a0 {
// src: PC_PDB_2019 0x142a38d10: fMagicDefaultAccumulatingModifierEffectRate. One definition, two functions: its dynamic initializer 0x142a38d10 and its atexit
// destructor 0x142ba70a0.
SettingT<GameSettingCollection> fMagicDefaultAccumulatingModifierEffectRate("fMagicDefaultAccumulatingModifierEffectRate", 1.0f);
}   // namespace f4m_142ba70a0

// @f4 0x142ba70e0
namespace f4m_142ba70e0 {
// src: PC_PDB_2019 0x142a38d80: fMagicDefaultTouchDistance. One definition, two functions: its dynamic initializer 0x142a38d80 and its atexit
// destructor 0x142ba70e0.
SettingT<GameSettingCollection> fMagicDefaultTouchDistance("fMagicDefaultTouchDistance", 256.0f);
}   // namespace f4m_142ba70e0

// @f4 0x142ba7120
namespace f4m_142ba7120 {
// src: PC_PDB_2019 0x142a38df0: fMagicDiseaseTransferBase. One definition, two functions: its dynamic initializer 0x142a38df0 and its atexit
// destructor 0x142ba7120.
SettingT<GameSettingCollection> fMagicDiseaseTransferBase("fMagicDiseaseTransferBase", 0.0f);
}   // namespace f4m_142ba7120

// @f4 0x142ba7160
namespace f4m_142ba7160 {
// src: PC_PDB_2019 0x142a38e60: fMagicDiseaseTransferMult. One definition, two functions: its dynamic initializer 0x142a38e60 and its atexit
// destructor 0x142ba7160.
SettingT<GameSettingCollection> fMagicDiseaseTransferMult("fMagicDiseaseTransferMult", 1.0f);
}   // namespace f4m_142ba7160

// @f4 0x142ba71a0
namespace f4m_142ba71a0 {
// src: PC_PDB_2019 0x142a38ed0: fMagicDispelMagnitudeMult. One definition, two functions: its dynamic initializer 0x142a38ed0 and its atexit
// destructor 0x142ba71a0.
SettingT<GameSettingCollection> fMagicDispelMagnitudeMult("fMagicDispelMagnitudeMult", 5.0f);
}   // namespace f4m_142ba71a0

// @f4 0x142ba71e0
namespace f4m_142ba71e0 {
// src: PC_PDB_2019 0x142a38f40: fMagicDualCastingCostBase. One definition, two functions: its dynamic initializer 0x142a38f40 and its atexit
// destructor 0x142ba71e0.
SettingT<GameSettingCollection> fMagicDualCastingCostBase("fMagicDualCastingCostBase", 0.0f);
}   // namespace f4m_142ba71e0

// @f4 0x142ba7220
namespace f4m_142ba7220 {
// src: PC_PDB_2019 0x142a38fb0: fMagicDualCastingCostMult. One definition, two functions: its dynamic initializer 0x142a38fb0 and its atexit
// destructor 0x142ba7220.
SettingT<GameSettingCollection> fMagicDualCastingCostMult("fMagicDualCastingCostMult", 1.5f);
}   // namespace f4m_142ba7220

// @f4 0x142ba7260
namespace f4m_142ba7260 {
// src: PC_PDB_2019 0x142a39020: fMagicDualCastingEffectivenessBase. One definition, two functions: its dynamic initializer 0x142a39020 and its atexit
// destructor 0x142ba7260.
SettingT<GameSettingCollection> fMagicDualCastingEffectivenessBase("fMagicDualCastingEffectivenessBase", 2.0f);
}   // namespace f4m_142ba7260

// @f4 0x142ba72a0
namespace f4m_142ba72a0 {
// src: PC_PDB_2019 0x142a39090: fMagicDualCastingEffectivenessMult. One definition, two functions: its dynamic initializer 0x142a39090 and its atexit
// destructor 0x142ba72a0.
SettingT<GameSettingCollection> fMagicDualCastingEffectivenessMult("fMagicDualCastingEffectivenessMult", 0.0f);
}   // namespace f4m_142ba72a0

// @f4 0x142ba72e0
namespace f4m_142ba72e0 {
// src: PC_PDB_2019 0x142a39100: fMagicDualCastingTimeBase. One definition, two functions: its dynamic initializer 0x142a39100 and its atexit
// destructor 0x142ba72e0.
SettingT<GameSettingCollection> fMagicDualCastingTimeBase("fMagicDualCastingTimeBase", 0.0f);
}   // namespace f4m_142ba72e0

// @f4 0x142ba7320
namespace f4m_142ba7320 {
// src: PC_PDB_2019 0x142a39170: fMagicDualCastingTimeMult. One definition, two functions: its dynamic initializer 0x142a39170 and its atexit
// destructor 0x142ba7320.
SettingT<GameSettingCollection> fMagicDualCastingTimeMult("fMagicDualCastingTimeMult", 1.5f);
}   // namespace f4m_142ba7320

// @f4 0x142ba7360
namespace f4m_142ba7360 {
// src: PC_PDB_2019 0x142a391e0: fMagicDurMagBaseCostMult. One definition, two functions: its dynamic initializer 0x142a391e0 and its atexit
// destructor 0x142ba7360.
SettingT<GameSettingCollection> fMagicDurMagBaseCostMult("fMagicDurMagBaseCostMult", 0.1f);
}   // namespace f4m_142ba7360

// @f4 0x142ba73a0
namespace f4m_142ba73a0 {
// src: PC_PDB_2019 0x142a39250: fMagicEnchantmentChargeBase. One definition, two functions: its dynamic initializer 0x142a39250 and its atexit
// destructor 0x142ba73a0.
SettingT<GameSettingCollection> fMagicEnchantmentChargeBase("fMagicEnchantmentChargeBase", 0.0f);
}   // namespace f4m_142ba73a0

// @f4 0x142ba73e0
namespace f4m_142ba73e0 {
// src: PC_PDB_2019 0x142a392c0: fMagicEnchantmentChargeMult. One definition, two functions: its dynamic initializer 0x142a392c0 and its atexit
// destructor 0x142ba73e0.
SettingT<GameSettingCollection> fMagicEnchantmentChargeMult("fMagicEnchantmentChargeMult", 1.0f);
}   // namespace f4m_142ba73e0

// @f4 0x142ba7420
namespace f4m_142ba7420 {
// src: PC_PDB_2019 0x142a39330: fMagicEnchantmentDrainBase. One definition, two functions: its dynamic initializer 0x142a39330 and its atexit
// destructor 0x142ba7420.
SettingT<GameSettingCollection> fMagicEnchantmentDrainBase("fMagicEnchantmentDrainBase", 0.0f);
}   // namespace f4m_142ba7420

// @f4 0x142ba7460
namespace f4m_142ba7460 {
// src: PC_PDB_2019 0x142a393a0: fMagicEnchantmentDrainMult. One definition, two functions: its dynamic initializer 0x142a393a0 and its atexit
// destructor 0x142ba7460.
SettingT<GameSettingCollection> fMagicEnchantmentDrainMult("fMagicEnchantmentDrainMult", 0.25f);
}   // namespace f4m_142ba7460

// @f4 0x142ba74a0
namespace f4m_142ba74a0 {
// src: PC_PDB_2019 0x142a39410: fMagicExplosionAgilityMult. One definition, two functions: its dynamic initializer 0x142a39410 and its atexit
// destructor 0x142ba74a0.
SettingT<GameSettingCollection> fMagicExplosionAgilityMult("fMagicExplosionAgilityMult", 0.0f);
}   // namespace f4m_142ba74a0

// @f4 0x142ba74e0
namespace f4m_142ba74e0 {
// src: PC_PDB_2019 0x142a39480: fMagicExplosionClutterMult. One definition, two functions: its dynamic initializer 0x142a39480 and its atexit
// destructor 0x142ba74e0.
SettingT<GameSettingCollection> fMagicExplosionClutterMult("fMagicExplosionClutterMult", 6.5f);
}   // namespace f4m_142ba74e0

// @f4 0x142ba7520
namespace f4m_142ba7520 {
// src: PC_PDB_2019 0x142a394f0: fMagicExplosionIncorporealMult. One definition, two functions: its dynamic initializer 0x142a394f0 and its atexit
// destructor 0x142ba7520.
SettingT<GameSettingCollection> fMagicExplosionIncorporealMult("fMagicExplosionIncorporealMult", 600.0f);
}   // namespace f4m_142ba7520

// @f4 0x142ba7560
namespace f4m_142ba7560 {
// src: PC_PDB_2019 0x142a39560: fMagicExplosionIncorporealTime. One definition, two functions: its dynamic initializer 0x142a39560 and its atexit
// destructor 0x142ba7560.
SettingT<GameSettingCollection> fMagicExplosionIncorporealTime("fMagicExplosionIncorporealTime", 1.25f);
}   // namespace f4m_142ba7560

// @f4 0x142ba75a0
namespace f4m_142ba75a0 {
// src: PC_PDB_2019 0x142a395d0: fMagicExplosionPowerBase. One definition, two functions: its dynamic initializer 0x142a395d0 and its atexit
// destructor 0x142ba75a0.
SettingT<GameSettingCollection> fMagicExplosionPowerBase("fMagicExplosionPowerBase", 100.0f);
}   // namespace f4m_142ba75a0

// @f4 0x142ba75e0
namespace f4m_142ba75e0 {
// src: PC_PDB_2019 0x142a39640: fMagicExplosionPowerMax. One definition, two functions: its dynamic initializer 0x142a39640 and its atexit
// destructor 0x142ba75e0.
SettingT<GameSettingCollection> fMagicExplosionPowerMax("fMagicExplosionPowerMax", 100.0f);
}   // namespace f4m_142ba75e0

// @f4 0x142ba7620
namespace f4m_142ba7620 {
// src: PC_PDB_2019 0x142a396b0: fMagicExplosionPowerMin. One definition, two functions: its dynamic initializer 0x142a396b0 and its atexit
// destructor 0x142ba7620.
SettingT<GameSettingCollection> fMagicExplosionPowerMin("fMagicExplosionPowerMin", 0.0f);
}   // namespace f4m_142ba7620

// @f4 0x142ba7660
namespace f4m_142ba7660 {
// src: PC_PDB_2019 0x142a39720: fMagicExplosionPowerMult. One definition, two functions: its dynamic initializer 0x142a39720 and its atexit
// destructor 0x142ba7660.
SettingT<GameSettingCollection> fMagicExplosionPowerMult("fMagicExplosionPowerMult", 0.4f);
}   // namespace f4m_142ba7660

// @f4 0x142ba76a0
namespace f4m_142ba76a0 {
// src: PC_PDB_2019 0x142a39790: fMagicGuideSpacing. One definition, two functions: its dynamic initializer 0x142a39790 and its atexit
// destructor 0x142ba76a0.
SettingT<GameSettingCollection> fMagicGuideSpacing("fMagicGuideSpacing", 500.0f);
}   // namespace f4m_142ba76a0

// @f4 0x142ba76e0
namespace f4m_142ba76e0 {
// src: PC_PDB_2019 0x142a39800: fMagicLesserPowerCooldownTimer. One definition, two functions: its dynamic initializer 0x142a39800 and its atexit
// destructor 0x142ba76e0.
SettingT<GameSettingCollection> fMagicLesserPowerCooldownTimer("fMagicLesserPowerCooldownTimer", 3.0f);
}   // namespace f4m_142ba76e0

// @f4 0x142ba7720
namespace f4m_142ba7720 {
// src: PC_PDB_2019 0x142a39870: fMagicLightForwardOffset. One definition, two functions: its dynamic initializer 0x142a39870 and its atexit
// destructor 0x142ba7720.
SettingT<GameSettingCollection> fMagicLightForwardOffset("fMagicLightForwardOffset", 22.0f);
}   // namespace f4m_142ba7720

// @f4 0x142ba7760
namespace f4m_142ba7760 {
// src: PC_PDB_2019 0x142a398e0: fMagicLightHeightOffset. One definition, two functions: its dynamic initializer 0x142a398e0 and its atexit
// destructor 0x142ba7760.
SettingT<GameSettingCollection> fMagicLightHeightOffset("fMagicLightHeightOffset", 10.0f);
}   // namespace f4m_142ba7760

// @f4 0x142ba77a0
namespace f4m_142ba77a0 {
// src: PC_PDB_2019 0x142a39950: fMagicLightRadiusBase. One definition, two functions: its dynamic initializer 0x142a39950 and its atexit
// destructor 0x142ba77a0.
SettingT<GameSettingCollection> fMagicLightRadiusBase("fMagicLightRadiusBase", 0.0f);
}   // namespace f4m_142ba77a0

// @f4 0x142ba77e0
namespace f4m_142ba77e0 {
// src: PC_PDB_2019 0x142a399c0: fMagicLightSideOffset. One definition, two functions: its dynamic initializer 0x142a399c0 and its atexit
// destructor 0x142ba77e0.
SettingT<GameSettingCollection> fMagicLightSideOffset("fMagicLightSideOffset", 0.0f);
}   // namespace f4m_142ba77e0

// @f4 0x142ba7820
namespace f4m_142ba7820 {
// src: PC_PDB_2019 0x142a39a30: fMagicNightEyeAmbient. One definition, two functions: its dynamic initializer 0x142a39a30 and its atexit
// destructor 0x142ba7820.
SettingT<GameSettingCollection> fMagicNightEyeAmbient("fMagicNightEyeAmbient", 0.75f);
}   // namespace f4m_142ba7820

// @f4 0x142ba7860
namespace f4m_142ba7860 {
// src: PC_PDB_2019 0x142a39aa0: fMagicPCSkillCostScale. One definition, two functions: its dynamic initializer 0x142a39aa0 and its atexit
// destructor 0x142ba7860.
SettingT<GameSettingCollection> fMagicPCSkillCostScale("fMagicPCSkillCostScale", 0.5f);
}   // namespace f4m_142ba7860

// @f4 0x142ba78a0
namespace f4m_142ba78a0 {
// src: PC_PDB_2019 0x142a39b10: fMagicPlayerMinimumInvisibility. One definition, two functions: its dynamic initializer 0x142a39b10 and its atexit
// destructor 0x142ba78a0.
SettingT<GameSettingCollection> fMagicPlayerMinimumInvisibility("fMagicPlayerMinimumInvisibility", 0.1f);
}   // namespace f4m_142ba78a0

// @f4 0x142ba78e0
namespace f4m_142ba78e0 {
// src: PC_PDB_2019 0x142a39b80: fMagicPostDrawCastDelay. One definition, two functions: its dynamic initializer 0x142a39b80 and its atexit
// destructor 0x142ba78e0.
SettingT<GameSettingCollection> fMagicPostDrawCastDelay("fMagicPostDrawCastDelay", 1.5f);
}   // namespace f4m_142ba78e0

// @f4 0x142ba7920
namespace f4m_142ba7920 {
// src: PC_PDB_2019 0x142a39bf0: fMagicProjectileMaxDistance. One definition, two functions: its dynamic initializer 0x142a39bf0 and its atexit
// destructor 0x142ba7920.
SettingT<GameSettingCollection> fMagicProjectileMaxDistance("fMagicProjectileMaxDistance", 10000.0f);
}   // namespace f4m_142ba7920

// @f4 0x142ba7960
namespace f4m_142ba7960 {
// src: PC_PDB_2019 0x142a39c60: fMagicRangeTargetCostMult. One definition, two functions: its dynamic initializer 0x142a39c60 and its atexit
// destructor 0x142ba7960.
SettingT<GameSettingCollection> fMagicRangeTargetCostMult("fMagicRangeTargetCostMult", 1.5f);
}   // namespace f4m_142ba7960

// @f4 0x142ba79a0
namespace f4m_142ba79a0 {
// src: PC_PDB_2019 0x142a39cd0: fMagicResistActorSkillBase. One definition, two functions: its dynamic initializer 0x142a39cd0 and its atexit
// destructor 0x142ba79a0.
SettingT<GameSettingCollection> fMagicResistActorSkillBase("fMagicResistActorSkillBase", 0.0f);
}   // namespace f4m_142ba79a0

// @f4 0x142ba79e0
namespace f4m_142ba79e0 {
// src: PC_PDB_2019 0x142a39d40: fMagicResistActorSkillMult. One definition, two functions: its dynamic initializer 0x142a39d40 and its atexit
// destructor 0x142ba79e0.
SettingT<GameSettingCollection> fMagicResistActorSkillMult("fMagicResistActorSkillMult", -0.0025f);
}   // namespace f4m_142ba79e0

// @f4 0x142ba7a20
namespace f4m_142ba7a20 {
// src: PC_PDB_2019 0x142a39db0: fMagicResistTargetWillpowerBase. One definition, two functions: its dynamic initializer 0x142a39db0 and its atexit
// destructor 0x142ba7a20.
SettingT<GameSettingCollection> fMagicResistTargetWillpowerBase("fMagicResistTargetWillpowerBase", 0.0f);
}   // namespace f4m_142ba7a20

// @f4 0x142ba7a60
namespace f4m_142ba7a60 {
// src: PC_PDB_2019 0x142a39e20: fMagicResistTargetWillpowerMult. One definition, two functions: its dynamic initializer 0x142a39e20 and its atexit
// destructor 0x142ba7a60.
SettingT<GameSettingCollection> fMagicResistTargetWillpowerMult("fMagicResistTargetWillpowerMult", 0.005f);
}   // namespace f4m_142ba7a60

// @f4 0x142ba7aa0
namespace f4m_142ba7aa0 {
// src: PC_PDB_2019 0x142a39e90: fMagicSkillCostScale. One definition, two functions: its dynamic initializer 0x142a39e90 and its atexit
// destructor 0x142ba7aa0.
SettingT<GameSettingCollection> fMagicSkillCostScale("fMagicSkillCostScale", 0.5f);
}   // namespace f4m_142ba7aa0

// @f4 0x142ba7ae0
namespace f4m_142ba7ae0 {
// src: PC_PDB_2019 0x142a39f00: fMagicSummonMaxAppearTime. One definition, two functions: its dynamic initializer 0x142a39f00 and its atexit
// destructor 0x142ba7ae0.
SettingT<GameSettingCollection> fMagicSummonMaxAppearTime("fMagicSummonMaxAppearTime", 4.0f);
}   // namespace f4m_142ba7ae0

// @f4 0x142ba7b20
namespace f4m_142ba7b20 {
// src: PC_PDB_2019 0x142a39f70: fMagicTelekinesiDistanceMult. One definition, two functions: its dynamic initializer 0x142a39f70 and its atexit
// destructor 0x142ba7b20.
SettingT<GameSettingCollection> fMagicTelekinesiDistanceMult("fMagicTelekinesiDistanceMult", 1.0f);
}   // namespace f4m_142ba7b20

// @f4 0x142ba7b60
namespace f4m_142ba7b60 {
// src: PC_PDB_2019 0x142a39fe0: fMagicTelekinesisBaseDistance. One definition, two functions: its dynamic initializer 0x142a39fe0 and its atexit
// destructor 0x142ba7b60.
SettingT<GameSettingCollection> fMagicTelekinesisBaseDistance("fMagicTelekinesisBaseDistance", 15.0f);
}   // namespace f4m_142ba7b60

// @f4 0x142ba7ba0
namespace f4m_142ba7ba0 {
// src: PC_PDB_2019 0x142a3a050: fMagicTelekinesisComplexMaxForce. One definition, two functions: its dynamic initializer 0x142a3a050 and its atexit
// destructor 0x142ba7ba0.
SettingT<GameSettingCollection> fMagicTelekinesisComplexMaxForce("fMagicTelekinesisComplexMaxForce", 1000.0f);
}   // namespace f4m_142ba7ba0

// @f4 0x142ba7be0
namespace f4m_142ba7be0 {
// src: PC_PDB_2019 0x142a3a0c0: fMagicTelekinesisComplexObjectDamping. One definition, two functions: its dynamic initializer 0x142a3a0c0 and its atexit
// destructor 0x142ba7be0.
SettingT<GameSettingCollection> fMagicTelekinesisComplexObjectDamping("fMagicTelekinesisComplexObjectDamping", 0.7f);
}   // namespace f4m_142ba7be0

// @f4 0x142ba7c20
namespace f4m_142ba7c20 {
// src: PC_PDB_2019 0x142a3a130: fMagicTelekinesisComplexSpringDamping. One definition, two functions: its dynamic initializer 0x142a3a130 and its atexit
// destructor 0x142ba7c20.
SettingT<GameSettingCollection> fMagicTelekinesisComplexSpringDamping("fMagicTelekinesisComplexSpringDamping", 0.9f);
}   // namespace f4m_142ba7c20

// @f4 0x142ba7c60
namespace f4m_142ba7c60 {
// src: PC_PDB_2019 0x142a3a1a0: fMagicTelekinesisComplexSpringElasticity. One definition, two functions: its dynamic initializer 0x142a3a1a0 and its atexit
// destructor 0x142ba7c60.
SettingT<GameSettingCollection> fMagicTelekinesisComplexSpringElasticity("fMagicTelekinesisComplexSpringElasticity", 0.1f);
}   // namespace f4m_142ba7c60

// @f4 0x142ba7ca0
namespace f4m_142ba7ca0 {
// src: PC_PDB_2019 0x142a3a210: fMagicTelekinesisDamageBase. One definition, two functions: its dynamic initializer 0x142a3a210 and its atexit
// destructor 0x142ba7ca0.
SettingT<GameSettingCollection> fMagicTelekinesisDamageBase("fMagicTelekinesisDamageBase", 5.0f);
}   // namespace f4m_142ba7ca0

// @f4 0x142ba7ce0
namespace f4m_142ba7ce0 {
// src: PC_PDB_2019 0x142a3a280: fMagicTelekinesisDamageMult. One definition, two functions: its dynamic initializer 0x142a3a280 and its atexit
// destructor 0x142ba7ce0.
SettingT<GameSettingCollection> fMagicTelekinesisDamageMult("fMagicTelekinesisDamageMult", 1.0f);
}   // namespace f4m_142ba7ce0

// @f4 0x142ba7d20
namespace f4m_142ba7d20 {
// src: PC_PDB_2019 0x142a3a2f0: fMagicTelekinesisDistanceMin. One definition, two functions: its dynamic initializer 0x142a3a2f0 and its atexit
// destructor 0x142ba7d20.
SettingT<GameSettingCollection> fMagicTelekinesisDistanceMin("fMagicTelekinesisDistanceMin", 48.0f);
}   // namespace f4m_142ba7d20

// @f4 0x142ba7d60
namespace f4m_142ba7d60 {
// src: PC_PDB_2019 0x142a3a360: fMagicTelekinesisDualCastDamageMult. One definition, two functions: its dynamic initializer 0x142a3a360 and its atexit
// destructor 0x142ba7d60.
SettingT<GameSettingCollection> fMagicTelekinesisDualCastDamageMult("fMagicTelekinesisDualCastDamageMult", 2.0f);
}   // namespace f4m_142ba7d60

// @f4 0x142ba7da0
namespace f4m_142ba7da0 {
// src: PC_PDB_2019 0x142a3a3d0: fMagicTelekinesisDualCastThrowMult. One definition, two functions: its dynamic initializer 0x142a3a3d0 and its atexit
// destructor 0x142ba7da0.
SettingT<GameSettingCollection> fMagicTelekinesisDualCastThrowMult("fMagicTelekinesisDualCastThrowMult", 2.0f);
}   // namespace f4m_142ba7da0

// @f4 0x142ba7de0
namespace f4m_142ba7de0 {
// src: PC_PDB_2019 0x142a3a440: fMagicTelekinesisLiftPowerMult. One definition, two functions: its dynamic initializer 0x142a3a440 and its atexit
// destructor 0x142ba7de0.
SettingT<GameSettingCollection> fMagicTelekinesisLiftPowerMult("fMagicTelekinesisLiftPowerMult", 0.5f);
}   // namespace f4m_142ba7de0

// @f4 0x142ba7e20
namespace f4m_142ba7e20 {
// src: PC_PDB_2019 0x142a3a4b0: fMagicTelekinesisMaxForce. One definition, two functions: its dynamic initializer 0x142a3a4b0 and its atexit
// destructor 0x142ba7e20.
SettingT<GameSettingCollection> fMagicTelekinesisMaxForce("fMagicTelekinesisMaxForce", 1000.0f);
}   // namespace f4m_142ba7e20

// @f4 0x142ba7e60
namespace f4m_142ba7e60 {
// src: PC_PDB_2019 0x142a3a520: fMagicTelekinesisMoveAccelerate. One definition, two functions: its dynamic initializer 0x142a3a520 and its atexit
// destructor 0x142ba7e60.
SettingT<GameSettingCollection> fMagicTelekinesisMoveAccelerate("fMagicTelekinesisMoveAccelerate", 400.0f);
}   // namespace f4m_142ba7e60

// @f4 0x142ba7ea0
namespace f4m_142ba7ea0 {
// src: PC_PDB_2019 0x142a3a590: fMagicTelekinesisMoveBase. One definition, two functions: its dynamic initializer 0x142a3a590 and its atexit
// destructor 0x142ba7ea0.
SettingT<GameSettingCollection> fMagicTelekinesisMoveBase("fMagicTelekinesisMoveBase", 50.0f);
}   // namespace f4m_142ba7ea0

// @f4 0x142ba7ee0
namespace f4m_142ba7ee0 {
// src: PC_PDB_2019 0x142a3a600: fMagicTelekinesisMoveMax. One definition, two functions: its dynamic initializer 0x142a3a600 and its atexit
// destructor 0x142ba7ee0.
SettingT<GameSettingCollection> fMagicTelekinesisMoveMax("fMagicTelekinesisMoveMax", 1000.0f);
}   // namespace f4m_142ba7ee0

// @f4 0x142ba7f20
namespace f4m_142ba7f20 {
// src: PC_PDB_2019 0x142a3a670: fMagicTelekinesisObjectDamping. One definition, two functions: its dynamic initializer 0x142a3a670 and its atexit
// destructor 0x142ba7f20.
SettingT<GameSettingCollection> fMagicTelekinesisObjectDamping("fMagicTelekinesisObjectDamping", 0.95f);
}   // namespace f4m_142ba7f20

// @f4 0x142ba7f60
namespace f4m_142ba7f60 {
// src: PC_PDB_2019 0x142a3a6e0: fMagicTelekinesisSpringDamping. One definition, two functions: its dynamic initializer 0x142a3a6e0 and its atexit
// destructor 0x142ba7f60.
SettingT<GameSettingCollection> fMagicTelekinesisSpringDamping("fMagicTelekinesisSpringDamping", 0.5f);
}   // namespace f4m_142ba7f60

// @f4 0x142ba7fa0
namespace f4m_142ba7fa0 {
// src: PC_PDB_2019 0x142a3a750: fMagicTelekinesisSpringElasticity. One definition, two functions: its dynamic initializer 0x142a3a750 and its atexit
// destructor 0x142ba7fa0.
SettingT<GameSettingCollection> fMagicTelekinesisSpringElasticity("fMagicTelekinesisSpringElasticity", 0.075f);
}   // namespace f4m_142ba7fa0

// @f4 0x142ba7fe0
namespace f4m_142ba7fe0 {
// src: PC_PDB_2019 0x142a3a7c0: fMagicTelekinesisThrow. One definition, two functions: its dynamic initializer 0x142a3a7c0 and its atexit
// destructor 0x142ba7fe0.
SettingT<GameSettingCollection> fMagicTelekinesisThrow("fMagicTelekinesisThrow", 1000.0f);
}   // namespace f4m_142ba7fe0
