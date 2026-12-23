// src/f4staging/f4blk_142a30000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a39020
namespace f4m_142a39020 {
// src: PC_PDB_2019 0x142a39020: fMagicDualCastingEffectivenessBase. One definition, two functions: its dynamic initializer 0x142a39020 and its atexit
// destructor 0x142ba7260.
SettingT<GameSettingCollection> fMagicDualCastingEffectivenessBase("fMagicDualCastingEffectivenessBase", 2.0f);
}   // namespace f4m_142a39020

// @f4 0x142a39090
namespace f4m_142a39090 {
// src: PC_PDB_2019 0x142a39090: fMagicDualCastingEffectivenessMult. One definition, two functions: its dynamic initializer 0x142a39090 and its atexit
// destructor 0x142ba72a0.
SettingT<GameSettingCollection> fMagicDualCastingEffectivenessMult("fMagicDualCastingEffectivenessMult", 0.0f);
}   // namespace f4m_142a39090

// @f4 0x142a39170
namespace f4m_142a39170 {
// src: PC_PDB_2019 0x142a39170: fMagicDualCastingTimeMult. One definition, two functions: its dynamic initializer 0x142a39170 and its atexit
// destructor 0x142ba7320.
SettingT<GameSettingCollection> fMagicDualCastingTimeMult("fMagicDualCastingTimeMult", 1.5f);
}   // namespace f4m_142a39170

// @f4 0x142a391e0
namespace f4m_142a391e0 {
// src: PC_PDB_2019 0x142a391e0: fMagicDurMagBaseCostMult. One definition, two functions: its dynamic initializer 0x142a391e0 and its atexit
// destructor 0x142ba7360.
SettingT<GameSettingCollection> fMagicDurMagBaseCostMult("fMagicDurMagBaseCostMult", 0.1f);
}   // namespace f4m_142a391e0

// @f4 0x142a39250
namespace f4m_142a39250 {
// src: PC_PDB_2019 0x142a39250: fMagicEnchantmentChargeBase. One definition, two functions: its dynamic initializer 0x142a39250 and its atexit
// destructor 0x142ba73a0.
SettingT<GameSettingCollection> fMagicEnchantmentChargeBase("fMagicEnchantmentChargeBase", 0.0f);
}   // namespace f4m_142a39250

// @f4 0x142a392c0
namespace f4m_142a392c0 {
// src: PC_PDB_2019 0x142a392c0: fMagicEnchantmentChargeMult. One definition, two functions: its dynamic initializer 0x142a392c0 and its atexit
// destructor 0x142ba73e0.
SettingT<GameSettingCollection> fMagicEnchantmentChargeMult("fMagicEnchantmentChargeMult", 1.0f);
}   // namespace f4m_142a392c0

// @f4 0x142a39330
namespace f4m_142a39330 {
// src: PC_PDB_2019 0x142a39330: fMagicEnchantmentDrainBase. One definition, two functions: its dynamic initializer 0x142a39330 and its atexit
// destructor 0x142ba7420.
SettingT<GameSettingCollection> fMagicEnchantmentDrainBase("fMagicEnchantmentDrainBase", 0.0f);
}   // namespace f4m_142a39330

// @f4 0x142a393a0
namespace f4m_142a393a0 {
// src: PC_PDB_2019 0x142a393a0: fMagicEnchantmentDrainMult. One definition, two functions: its dynamic initializer 0x142a393a0 and its atexit
// destructor 0x142ba7460.
SettingT<GameSettingCollection> fMagicEnchantmentDrainMult("fMagicEnchantmentDrainMult", 0.25f);
}   // namespace f4m_142a393a0

// @f4 0x142a39410
namespace f4m_142a39410 {
// src: PC_PDB_2019 0x142a39410: fMagicExplosionAgilityMult. One definition, two functions: its dynamic initializer 0x142a39410 and its atexit
// destructor 0x142ba74a0.
SettingT<GameSettingCollection> fMagicExplosionAgilityMult("fMagicExplosionAgilityMult", 0.0f);
}   // namespace f4m_142a39410

// @f4 0x142a39480
namespace f4m_142a39480 {
// src: PC_PDB_2019 0x142a39480: fMagicExplosionClutterMult. One definition, two functions: its dynamic initializer 0x142a39480 and its atexit
// destructor 0x142ba74e0.
SettingT<GameSettingCollection> fMagicExplosionClutterMult("fMagicExplosionClutterMult", 6.5f);
}   // namespace f4m_142a39480

// @f4 0x142a394f0
namespace f4m_142a394f0 {
// src: PC_PDB_2019 0x142a394f0: fMagicExplosionIncorporealMult. One definition, two functions: its dynamic initializer 0x142a394f0 and its atexit
// destructor 0x142ba7520.
SettingT<GameSettingCollection> fMagicExplosionIncorporealMult("fMagicExplosionIncorporealMult", 600.0f);
}   // namespace f4m_142a394f0

// @f4 0x142a39560
namespace f4m_142a39560 {
// src: PC_PDB_2019 0x142a39560: fMagicExplosionIncorporealTime. One definition, two functions: its dynamic initializer 0x142a39560 and its atexit
// destructor 0x142ba7560.
SettingT<GameSettingCollection> fMagicExplosionIncorporealTime("fMagicExplosionIncorporealTime", 1.25f);
}   // namespace f4m_142a39560

// @f4 0x142a395d0
namespace f4m_142a395d0 {
// src: PC_PDB_2019 0x142a395d0: fMagicExplosionPowerBase. One definition, two functions: its dynamic initializer 0x142a395d0 and its atexit
// destructor 0x142ba75a0.
SettingT<GameSettingCollection> fMagicExplosionPowerBase("fMagicExplosionPowerBase", 100.0f);
}   // namespace f4m_142a395d0

// @f4 0x142a39640
namespace f4m_142a39640 {
// src: PC_PDB_2019 0x142a39640: fMagicExplosionPowerMax. One definition, two functions: its dynamic initializer 0x142a39640 and its atexit
// destructor 0x142ba75e0.
SettingT<GameSettingCollection> fMagicExplosionPowerMax("fMagicExplosionPowerMax", 100.0f);
}   // namespace f4m_142a39640

// @f4 0x142a39790
namespace f4m_142a39790 {
// src: PC_PDB_2019 0x142a39790: fMagicGuideSpacing. One definition, two functions: its dynamic initializer 0x142a39790 and its atexit
// destructor 0x142ba76a0.
SettingT<GameSettingCollection> fMagicGuideSpacing("fMagicGuideSpacing", 500.0f);
}   // namespace f4m_142a39790

// @f4 0x142a39870
namespace f4m_142a39870 {
// src: PC_PDB_2019 0x142a39870: fMagicLightForwardOffset. One definition, two functions: its dynamic initializer 0x142a39870 and its atexit
// destructor 0x142ba7720.
SettingT<GameSettingCollection> fMagicLightForwardOffset("fMagicLightForwardOffset", 22.0f);
}   // namespace f4m_142a39870

// @f4 0x142a39a30
namespace f4m_142a39a30 {
// src: PC_PDB_2019 0x142a39a30: fMagicNightEyeAmbient. One definition, two functions: its dynamic initializer 0x142a39a30 and its atexit
// destructor 0x142ba7820.
SettingT<GameSettingCollection> fMagicNightEyeAmbient("fMagicNightEyeAmbient", 0.75f);
}   // namespace f4m_142a39a30

// @f4 0x142a39aa0
namespace f4m_142a39aa0 {
// src: PC_PDB_2019 0x142a39aa0: fMagicPCSkillCostScale. One definition, two functions: its dynamic initializer 0x142a39aa0 and its atexit
// destructor 0x142ba7860.
SettingT<GameSettingCollection> fMagicPCSkillCostScale("fMagicPCSkillCostScale", 0.5f);
}   // namespace f4m_142a39aa0

// @f4 0x142a39b10
namespace f4m_142a39b10 {
// src: PC_PDB_2019 0x142a39b10: fMagicPlayerMinimumInvisibility. One definition, two functions: its dynamic initializer 0x142a39b10 and its atexit
// destructor 0x142ba78a0.
SettingT<GameSettingCollection> fMagicPlayerMinimumInvisibility("fMagicPlayerMinimumInvisibility", 0.1f);
}   // namespace f4m_142a39b10

// @f4 0x142a39b80
namespace f4m_142a39b80 {
// src: PC_PDB_2019 0x142a39b80: fMagicPostDrawCastDelay. One definition, two functions: its dynamic initializer 0x142a39b80 and its atexit
// destructor 0x142ba78e0.
SettingT<GameSettingCollection> fMagicPostDrawCastDelay("fMagicPostDrawCastDelay", 1.5f);
}   // namespace f4m_142a39b80

// @f4 0x142a39c60
namespace f4m_142a39c60 {
// src: PC_PDB_2019 0x142a39c60: fMagicRangeTargetCostMult. One definition, two functions: its dynamic initializer 0x142a39c60 and its atexit
// destructor 0x142ba7960.
SettingT<GameSettingCollection> fMagicRangeTargetCostMult("fMagicRangeTargetCostMult", 1.5f);
}   // namespace f4m_142a39c60

// @f4 0x142a39cd0
namespace f4m_142a39cd0 {
// src: PC_PDB_2019 0x142a39cd0: fMagicResistActorSkillBase. One definition, two functions: its dynamic initializer 0x142a39cd0 and its atexit
// destructor 0x142ba79a0.
SettingT<GameSettingCollection> fMagicResistActorSkillBase("fMagicResistActorSkillBase", 0.0f);
}   // namespace f4m_142a39cd0

// @f4 0x142a39d40
namespace f4m_142a39d40 {
// src: PC_PDB_2019 0x142a39d40: fMagicResistActorSkillMult. One definition, two functions: its dynamic initializer 0x142a39d40 and its atexit
// destructor 0x142ba79e0.
SettingT<GameSettingCollection> fMagicResistActorSkillMult("fMagicResistActorSkillMult", -0.0025f);
}   // namespace f4m_142a39d40

// @f4 0x142a39db0
namespace f4m_142a39db0 {
// src: PC_PDB_2019 0x142a39db0: fMagicResistTargetWillpowerBase. One definition, two functions: its dynamic initializer 0x142a39db0 and its atexit
// destructor 0x142ba7a20.
SettingT<GameSettingCollection> fMagicResistTargetWillpowerBase("fMagicResistTargetWillpowerBase", 0.0f);
}   // namespace f4m_142a39db0

// @f4 0x142a39e20
namespace f4m_142a39e20 {
// src: PC_PDB_2019 0x142a39e20: fMagicResistTargetWillpowerMult. One definition, two functions: its dynamic initializer 0x142a39e20 and its atexit
// destructor 0x142ba7a60.
SettingT<GameSettingCollection> fMagicResistTargetWillpowerMult("fMagicResistTargetWillpowerMult", 0.005f);
}   // namespace f4m_142a39e20

// @f4 0x142a39e90
namespace f4m_142a39e90 {
// src: PC_PDB_2019 0x142a39e90: fMagicSkillCostScale. One definition, two functions: its dynamic initializer 0x142a39e90 and its atexit
// destructor 0x142ba7aa0.
SettingT<GameSettingCollection> fMagicSkillCostScale("fMagicSkillCostScale", 0.5f);
}   // namespace f4m_142a39e90

// @f4 0x142a39f00
namespace f4m_142a39f00 {
// src: PC_PDB_2019 0x142a39f00: fMagicSummonMaxAppearTime. One definition, two functions: its dynamic initializer 0x142a39f00 and its atexit
// destructor 0x142ba7ae0.
SettingT<GameSettingCollection> fMagicSummonMaxAppearTime("fMagicSummonMaxAppearTime", 4.0f);
}   // namespace f4m_142a39f00

// @f4 0x142a39f70
namespace f4m_142a39f70 {
// src: PC_PDB_2019 0x142a39f70: fMagicTelekinesiDistanceMult. One definition, two functions: its dynamic initializer 0x142a39f70 and its atexit
// destructor 0x142ba7b20.
SettingT<GameSettingCollection> fMagicTelekinesiDistanceMult("fMagicTelekinesiDistanceMult", 1.0f);
}   // namespace f4m_142a39f70

// @f4 0x142a39fe0
namespace f4m_142a39fe0 {
// src: PC_PDB_2019 0x142a39fe0: fMagicTelekinesisBaseDistance. One definition, two functions: its dynamic initializer 0x142a39fe0 and its atexit
// destructor 0x142ba7b60.
SettingT<GameSettingCollection> fMagicTelekinesisBaseDistance("fMagicTelekinesisBaseDistance", 15.0f);
}   // namespace f4m_142a39fe0
