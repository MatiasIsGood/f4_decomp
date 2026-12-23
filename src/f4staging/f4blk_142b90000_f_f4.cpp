// src/f4staging/f4blk_142b90000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b9f030
namespace f4m_142b9f030 {
// src: PC_PDB_2019 0x142a2b150: fDamagedAVRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b150 and its atexit
// destructor 0x142b9f030.
SettingT<GameSettingCollection> fDamagedAVRegenDelay("fDamagedAVRegenDelay", 1.0f);
}   // namespace f4m_142b9f030

// @f4 0x142b9f070
namespace f4m_142b9f070 {
// src: PC_PDB_2019 0x142a2b1c0: fDamagedConditionRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b1c0 and its atexit
// destructor 0x142b9f070.
SettingT<GameSettingCollection> fDamagedConditionRegenDelay("fDamagedConditionRegenDelay", 5.0f);
}   // namespace f4m_142b9f070

// @f4 0x142b9f0b0
namespace f4m_142b9f0b0 {
// src: PC_PDB_2019 0x142a2b230: fDamagedHealthRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b230 and its atexit
// destructor 0x142b9f0b0.
SettingT<GameSettingCollection> fDamagedHealthRegenDelay("fDamagedHealthRegenDelay", 1.0f);
}   // namespace f4m_142b9f0b0

// @f4 0x142b9f0f0
namespace f4m_142b9f0f0 {
// src: PC_PDB_2019 0x142a2b2a0: fDamagedRadsRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b2a0 and its atexit
// destructor 0x142b9f0f0.
SettingT<GameSettingCollection> fDamagedRadsRegenDelay("fDamagedRadsRegenDelay", 1.0f);
}   // namespace f4m_142b9f0f0

// @f4 0x142b9f130
namespace f4m_142b9f130 {
// src: PC_PDB_2019 0x142a2b310: fDamagedStaminaRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b310 and its atexit
// destructor 0x142b9f130.
SettingT<GameSettingCollection> fDamagedStaminaRegenDelay("fDamagedStaminaRegenDelay", 1.0f);
}   // namespace f4m_142b9f130

// @f4 0x142b9f170
namespace f4m_142b9f170 {
// src: PC_PDB_2019 0x142a2b380: fDeathSoundMaxDistance. One definition, two functions: its dynamic initializer 0x142a2b380 and its atexit
// destructor 0x142b9f170.
SettingT<GameSettingCollection> fDeathSoundMaxDistance("fDeathSoundMaxDistance", 1000.0f);
}   // namespace f4m_142b9f170

// @f4 0x142b9f1b0
namespace f4m_142b9f1b0 {
// src: PC_PDB_2019 0x142a2b3f0: fDemandBase. One definition, two functions: its dynamic initializer 0x142a2b3f0 and its atexit
// destructor 0x142b9f1b0.
SettingT<GameSettingCollection> fDemandBase("fDemandBase", 10.0f);
}   // namespace f4m_142b9f1b0

// @f4 0x142b9f1f0
namespace f4m_142b9f1f0 {
// src: PC_PDB_2019 0x142a2b460: fDemandMult. One definition, two functions: its dynamic initializer 0x142a2b460 and its atexit
// destructor 0x142b9f1f0.
SettingT<GameSettingCollection> fDemandMult("fDemandMult", 0.3f);
}   // namespace f4m_142b9f1f0

// @f4 0x142b9f230
namespace f4m_142b9f230 {
// src: PC_PDB_2019 0x142a2b4d0: fDetectionNightEyeBonus. One definition, two functions: its dynamic initializer 0x142a2b4d0 and its atexit
// destructor 0x142b9f230.
SettingT<GameSettingCollection> fDetectionNightEyeBonus("fDetectionNightEyeBonus", 3.0f);
}   // namespace f4m_142b9f230

// @f4 0x142b9f270
namespace f4m_142b9f270 {
// src: PC_PDB_2019 0x142a2b540: fDialogueChangeRateFOV. One definition, two functions: its dynamic initializer 0x142a2b540 and its atexit
// destructor 0x142b9f270.
SettingT<GameSettingCollection> fDialogueChangeRateFOV("fDialogueChangeRateFOV", 1.0f);
}   // namespace f4m_142b9f270

// @f4 0x142b9f2b0
namespace f4m_142b9f2b0 {
// src: PC_PDB_2019 0x142a2b5b0: fDialogueDefaultInterruptPercent. One definition, two functions: its dynamic initializer 0x142a2b5b0 and its atexit
// destructor 0x142b9f2b0.
SettingT<GameSettingCollection> fDialogueDefaultInterruptPercent("fDialogueDefaultInterruptPercent", 0.08f);
}   // namespace f4m_142b9f2b0

// @f4 0x142b9f2f0
namespace f4m_142b9f2f0 {
// src: PC_PDB_2019 0x142a2b620: fDialogueFirstMenuFOV. One definition, two functions: its dynamic initializer 0x142a2b620 and its atexit
// destructor 0x142b9f2f0.
SettingT<GameSettingCollection> fDialogueFirstMenuFOV("fDialogueFirstMenuFOV", 50.0f);
}   // namespace f4m_142b9f2f0

// @f4 0x142b9f330
namespace f4m_142b9f330 {
// src: PC_PDB_2019 0x142a2b690: fDialogueMenuFOV. One definition, two functions: its dynamic initializer 0x142a2b690 and its atexit
// destructor 0x142b9f330.
SettingT<GameSettingCollection> fDialogueMenuFOV("fDialogueMenuFOV", 50.0f);
}   // namespace f4m_142b9f330

// @f4 0x142b9f370
namespace f4m_142b9f370 {
// src: PC_PDB_2019 0x142a2b700: fDialogueMenuPlayerSlowDownMult. One definition, two functions: its dynamic initializer 0x142a2b700 and its atexit
// destructor 0x142b9f370.
SettingT<GameSettingCollection> fDialogueMenuPlayerSlowDownMult("fDialogueMenuPlayerSlowDownMult", 0.4f);
}   // namespace f4m_142b9f370

// @f4 0x142b9f3b0
namespace f4m_142b9f3b0 {
// src: PC_PDB_2019 0x142a2b770: fDialoguePaddedAudioLengthMin. One definition, two functions: its dynamic initializer 0x142a2b770 and its atexit
// destructor 0x142b9f3b0.
SettingT<GameSettingCollection> fDialoguePaddedAudioLengthMin("fDialoguePaddedAudioLengthMin", 2.5f);
}   // namespace f4m_142b9f3b0

// @f4 0x142b9f3f0
namespace f4m_142b9f3f0 {
// src: PC_PDB_2019 0x142a2b7e0: fDialoguePaddedAudioSubtitlePercent. One definition, two functions: its dynamic initializer 0x142a2b7e0 and its atexit
// destructor 0x142b9f3f0.
SettingT<GameSettingCollection> fDialoguePaddedAudioSubtitlePercent("fDialoguePaddedAudioSubtitlePercent", 0.3f);
}   // namespace f4m_142b9f3f0

// @f4 0x142b9f430
namespace f4m_142b9f430 {
// src: PC_PDB_2019 0x142a2b850: fDialogueSmartCameraCheckHeightOffset. One definition, two functions: its dynamic initializer 0x142a2b850 and its atexit
// destructor 0x142b9f430.
SettingT<GameSettingCollection> fDialogueSmartCameraCheckHeightOffset("fDialogueSmartCameraCheckHeightOffset", -10.0f);
}   // namespace f4m_142b9f430

// @f4 0x142b9f470
namespace f4m_142b9f470 {
// src: PC_PDB_2019 0x142a2b8c0: fDiffMultEffectDuration_E. One definition, two functions: its dynamic initializer 0x142a2b8c0 and its atexit
// destructor 0x142b9f470.
SettingT<GameSettingCollection> fDiffMultEffectDuration_E("fDiffMultEffectDuration_E", 1.0f);
}   // namespace f4m_142b9f470

// @f4 0x142b9f4b0
namespace f4m_142b9f4b0 {
// src: PC_PDB_2019 0x142a2b930: fDiffMultEffectDuration_H. One definition, two functions: its dynamic initializer 0x142a2b930 and its atexit
// destructor 0x142b9f4b0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_H("fDiffMultEffectDuration_H", 1.0f);
}   // namespace f4m_142b9f4b0

// @f4 0x142b9f4f0
namespace f4m_142b9f4f0 {
// src: PC_PDB_2019 0x142a2b9a0: fDiffMultEffectDuration_N. One definition, two functions: its dynamic initializer 0x142a2b9a0 and its atexit
// destructor 0x142b9f4f0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_N("fDiffMultEffectDuration_N", 1.0f);
}   // namespace f4m_142b9f4f0

// @f4 0x142b9f530
namespace f4m_142b9f530 {
// src: PC_PDB_2019 0x142a2ba10: fDiffMultEffectDuration_SV. One definition, two functions: its dynamic initializer 0x142a2ba10 and its atexit
// destructor 0x142b9f530.
SettingT<GameSettingCollection> fDiffMultEffectDuration_SV("fDiffMultEffectDuration_SV", 0.1f);
}   // namespace f4m_142b9f530

// @f4 0x142b9f570
namespace f4m_142b9f570 {
// src: PC_PDB_2019 0x142a2ba80: fDiffMultEffectDuration_TSV. One definition, two functions: its dynamic initializer 0x142a2ba80 and its atexit
// destructor 0x142b9f570.
SettingT<GameSettingCollection> fDiffMultEffectDuration_TSV("fDiffMultEffectDuration_TSV", 0.1f);
}   // namespace f4m_142b9f570

// @f4 0x142b9f5b0
namespace f4m_142b9f5b0 {
// src: PC_PDB_2019 0x142a2baf0: fDiffMultEffectDuration_VE. One definition, two functions: its dynamic initializer 0x142a2baf0 and its atexit
// destructor 0x142b9f5b0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_VE("fDiffMultEffectDuration_VE", 1.0f);
}   // namespace f4m_142b9f5b0

// @f4 0x142b9f5f0
namespace f4m_142b9f5f0 {
// src: PC_PDB_2019 0x142a2bb60: fDiffMultEffectDuration_VH. One definition, two functions: its dynamic initializer 0x142a2bb60 and its atexit
// destructor 0x142b9f5f0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_VH("fDiffMultEffectDuration_VH", 1.0f);
}   // namespace f4m_142b9f5f0

// @f4 0x142b9f630
namespace f4m_142b9f630 {
// src: PC_PDB_2019 0x142a2bbd0: fDiffMultEffectMagnitude_E. One definition, two functions: its dynamic initializer 0x142a2bbd0 and its atexit
// destructor 0x142b9f630.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_E("fDiffMultEffectMagnitude_E", 1.0f);
}   // namespace f4m_142b9f630

// @f4 0x142b9f670
namespace f4m_142b9f670 {
// src: PC_PDB_2019 0x142a2bc40: fDiffMultEffectMagnitude_H. One definition, two functions: its dynamic initializer 0x142a2bc40 and its atexit
// destructor 0x142b9f670.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_H("fDiffMultEffectMagnitude_H", 1.0f);
}   // namespace f4m_142b9f670

// @f4 0x142b9f6b0
namespace f4m_142b9f6b0 {
// src: PC_PDB_2019 0x142a2bcb0: fDiffMultEffectMagnitude_N. One definition, two functions: its dynamic initializer 0x142a2bcb0 and its atexit
// destructor 0x142b9f6b0.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_N("fDiffMultEffectMagnitude_N", 1.0f);
}   // namespace f4m_142b9f6b0

// @f4 0x142b9f6f0
namespace f4m_142b9f6f0 {
// src: PC_PDB_2019 0x142a2bd20: fDiffMultEffectMagnitude_SV. One definition, two functions: its dynamic initializer 0x142a2bd20 and its atexit
// destructor 0x142b9f6f0.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_SV("fDiffMultEffectMagnitude_SV", 0.1f);
}   // namespace f4m_142b9f6f0

// @f4 0x142b9f730
namespace f4m_142b9f730 {
// src: PC_PDB_2019 0x142a2bd90: fDiffMultEffectMagnitude_TSV. One definition, two functions: its dynamic initializer 0x142a2bd90 and its atexit
// destructor 0x142b9f730.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_TSV("fDiffMultEffectMagnitude_TSV", 0.1f);
}   // namespace f4m_142b9f730

// @f4 0x142b9f770
namespace f4m_142b9f770 {
// src: PC_PDB_2019 0x142a2be00: fDiffMultEffectMagnitude_VE. One definition, two functions: its dynamic initializer 0x142a2be00 and its atexit
// destructor 0x142b9f770.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_VE("fDiffMultEffectMagnitude_VE", 1.0f);
}   // namespace f4m_142b9f770

// @f4 0x142b9f7b0
namespace f4m_142b9f7b0 {
// src: PC_PDB_2019 0x142a2be70: fDiffMultEffectMagnitude_VH. One definition, two functions: its dynamic initializer 0x142a2be70 and its atexit
// destructor 0x142b9f7b0.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_VH("fDiffMultEffectMagnitude_VH", 1.0f);
}   // namespace f4m_142b9f7b0

// @f4 0x142b9f7f0
namespace f4m_142b9f7f0 {
// src: PC_PDB_2019 0x142a2bee0: fDiffMultHPByPC_E. One definition, two functions: its dynamic initializer 0x142a2bee0 and its atexit
// destructor 0x142b9f7f0.
SettingT<GameSettingCollection> fDiffMultHPByPC_E("fDiffMultHPByPCE", 1.5f);
}   // namespace f4m_142b9f7f0

// @f4 0x142b9f830
namespace f4m_142b9f830 {
// src: PC_PDB_2019 0x142a2bf50: fDiffMultHPByPC_H. One definition, two functions: its dynamic initializer 0x142a2bf50 and its atexit
// destructor 0x142b9f830.
SettingT<GameSettingCollection> fDiffMultHPByPC_H("fDiffMultHPByPCH", 0.75f);
}   // namespace f4m_142b9f830

// @f4 0x142b9f870
namespace f4m_142b9f870 {
// src: PC_PDB_2019 0x142a2bfc0: fDiffMultHPByPC_N. One definition, two functions: its dynamic initializer 0x142a2bfc0 and its atexit
// destructor 0x142b9f870.
SettingT<GameSettingCollection> fDiffMultHPByPC_N("fDiffMultHPByPCN", 1.0f);
}   // namespace f4m_142b9f870

// @f4 0x142b9f8b0
namespace f4m_142b9f8b0 {
// src: PC_PDB_2019 0x142a2c030: fDiffMultHPByPC_SV. One definition, two functions: its dynamic initializer 0x142a2c030 and its atexit
// destructor 0x142b9f8b0.
SettingT<GameSettingCollection> fDiffMultHPByPC_SV("fDiffMultHPByPCSV", 0.5f);
}   // namespace f4m_142b9f8b0

// @f4 0x142b9f8f0
namespace f4m_142b9f8f0 {
// src: PC_PDB_2019 0x142a2c0a0: fDiffMultHPByPC_TSV. One definition, two functions: its dynamic initializer 0x142a2c0a0 and its atexit
// destructor 0x142b9f8f0.
SettingT<GameSettingCollection> fDiffMultHPByPC_TSV("fDiffMultHPByPCTSV", 0.5f);
}   // namespace f4m_142b9f8f0

// @f4 0x142b9f930
namespace f4m_142b9f930 {
// src: PC_PDB_2019 0x142a2c110: fDiffMultHPByPC_VE. One definition, two functions: its dynamic initializer 0x142a2c110 and its atexit
// destructor 0x142b9f930.
SettingT<GameSettingCollection> fDiffMultHPByPC_VE("fDiffMultHPByPCVE", 2.0f);
}   // namespace f4m_142b9f930

// @f4 0x142b9f970
namespace f4m_142b9f970 {
// src: PC_PDB_2019 0x142a2c180: fDiffMultHPByPC_VH. One definition, two functions: its dynamic initializer 0x142a2c180 and its atexit
// destructor 0x142b9f970.
SettingT<GameSettingCollection> fDiffMultHPByPC_VH("fDiffMultHPByPCVH", 0.5f);
}   // namespace f4m_142b9f970

// @f4 0x142b9f9b0
namespace f4m_142b9f9b0 {
// src: PC_PDB_2019 0x142a2c1f0: fDiffMultHPToPC_E. One definition, two functions: its dynamic initializer 0x142a2c1f0 and its atexit
// destructor 0x142b9f9b0.
SettingT<GameSettingCollection> fDiffMultHPToPC_E("fDiffMultHPToPCE", 0.75f);
}   // namespace f4m_142b9f9b0

// @f4 0x142b9f9f0
namespace f4m_142b9f9f0 {
// src: PC_PDB_2019 0x142a2c260: fDiffMultHPToPC_H. One definition, two functions: its dynamic initializer 0x142a2c260 and its atexit
// destructor 0x142b9f9f0.
SettingT<GameSettingCollection> fDiffMultHPToPC_H("fDiffMultHPToPCH", 1.5f);
}   // namespace f4m_142b9f9f0

// @f4 0x142b9fa30
namespace f4m_142b9fa30 {
// src: PC_PDB_2019 0x142a2c2d0: fDiffMultHPToPC_N. One definition, two functions: its dynamic initializer 0x142a2c2d0 and its atexit
// destructor 0x142b9fa30.
SettingT<GameSettingCollection> fDiffMultHPToPC_N("fDiffMultHPToPCN", 1.0f);
}   // namespace f4m_142b9fa30

// @f4 0x142b9fa70
namespace f4m_142b9fa70 {
// src: PC_PDB_2019 0x142a2c340: fDiffMultHPToPC_SV. One definition, two functions: its dynamic initializer 0x142a2c340 and its atexit
// destructor 0x142b9fa70.
SettingT<GameSettingCollection> fDiffMultHPToPC_SV("fDiffMultHPToPCSV", 2.0f);
}   // namespace f4m_142b9fa70

// @f4 0x142b9fab0
namespace f4m_142b9fab0 {
// src: PC_PDB_2019 0x142a2c3b0: fDiffMultHPToPC_TSV. One definition, two functions: its dynamic initializer 0x142a2c3b0 and its atexit
// destructor 0x142b9fab0.
SettingT<GameSettingCollection> fDiffMultHPToPC_TSV("fDiffMultHPToPCTSV", 2.0f);
}   // namespace f4m_142b9fab0

// @f4 0x142b9faf0
namespace f4m_142b9faf0 {
// src: PC_PDB_2019 0x142a2c420: fDiffMultHPToPC_VE. One definition, two functions: its dynamic initializer 0x142a2c420 and its atexit
// destructor 0x142b9faf0.
SettingT<GameSettingCollection> fDiffMultHPToPC_VE("fDiffMultHPToPCVE", 0.5f);
}   // namespace f4m_142b9faf0

// @f4 0x142b9fb30
namespace f4m_142b9fb30 {
// src: PC_PDB_2019 0x142a2c490: fDiffMultHPToPC_VH. One definition, two functions: its dynamic initializer 0x142a2c490 and its atexit
// destructor 0x142b9fb30.
SettingT<GameSettingCollection> fDiffMultHPToPC_VH("fDiffMultHPToPCVH", 2.0f);
}   // namespace f4m_142b9fb30

// @f4 0x142b9fb70
namespace f4m_142b9fb70 {
// src: PC_PDB_2019 0x142a2c500: fDiffMultLegendaryChance_E. One definition, two functions: its dynamic initializer 0x142a2c500 and its atexit
// destructor 0x142b9fb70.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_E("fDiffMultLegendaryChance_E", 1.0f);
}   // namespace f4m_142b9fb70

// @f4 0x142b9fbb0
namespace f4m_142b9fbb0 {
// src: PC_PDB_2019 0x142a2c570: fDiffMultLegendaryChance_H. One definition, two functions: its dynamic initializer 0x142a2c570 and its atexit
// destructor 0x142b9fbb0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_H("fDiffMultLegendaryChance_H", 5.0f);
}   // namespace f4m_142b9fbb0

// @f4 0x142b9fbf0
namespace f4m_142b9fbf0 {
// src: PC_PDB_2019 0x142a2c5e0: fDiffMultLegendaryChance_N. One definition, two functions: its dynamic initializer 0x142a2c5e0 and its atexit
// destructor 0x142b9fbf0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_N("fDiffMultLegendaryChance_N", 2.0f);
}   // namespace f4m_142b9fbf0

// @f4 0x142b9fc30
namespace f4m_142b9fc30 {
// src: PC_PDB_2019 0x142a2c650: fDiffMultLegendaryChance_SV. One definition, two functions: its dynamic initializer 0x142a2c650 and its atexit
// destructor 0x142b9fc30.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_SV("fDiffMultLegendaryChance_SV", 20.0f);
}   // namespace f4m_142b9fc30

// @f4 0x142b9fc70
namespace f4m_142b9fc70 {
// src: PC_PDB_2019 0x142a2c6c0: fDiffMultLegendaryChance_TSV. One definition, two functions: its dynamic initializer 0x142a2c6c0 and its atexit
// destructor 0x142b9fc70.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_TSV("fDiffMultLegendaryChance_TSV", 20.0f);
}   // namespace f4m_142b9fc70

// @f4 0x142b9fcb0
namespace f4m_142b9fcb0 {
// src: PC_PDB_2019 0x142a2c730: fDiffMultLegendaryChance_VE. One definition, two functions: its dynamic initializer 0x142a2c730 and its atexit
// destructor 0x142b9fcb0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_VE("fDiffMultLegendaryChance_VE", 0.5f);
}   // namespace f4m_142b9fcb0

// @f4 0x142b9fcf0
namespace f4m_142b9fcf0 {
// src: PC_PDB_2019 0x142a2c7a0: fDiffMultLegendaryChance_VH. One definition, two functions: its dynamic initializer 0x142a2c7a0 and its atexit
// destructor 0x142b9fcf0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_VH("fDiffMultLegendaryChance_VH", 10.0f);
}   // namespace f4m_142b9fcf0

// @f4 0x142b9fd30
namespace f4m_142b9fd30 {
// src: PC_PDB_2019 0x142a2c810: fDiffMultLegendaryRarity_E. One definition, two functions: its dynamic initializer 0x142a2c810 and its atexit
// destructor 0x142b9fd30.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_E("fDiffMultLegendaryRarity_E", 5.0f);
}   // namespace f4m_142b9fd30

// @f4 0x142b9fd70
namespace f4m_142b9fd70 {
// src: PC_PDB_2019 0x142a2c880: fDiffMultLegendaryRarity_H. One definition, two functions: its dynamic initializer 0x142a2c880 and its atexit
// destructor 0x142b9fd70.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_H("fDiffMultLegendaryRarity_H", 1.0f);
}   // namespace f4m_142b9fd70

// @f4 0x142b9fdb0
namespace f4m_142b9fdb0 {
// src: PC_PDB_2019 0x142a2c8f0: fDiffMultLegendaryRarity_N. One definition, two functions: its dynamic initializer 0x142a2c8f0 and its atexit
// destructor 0x142b9fdb0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_N("fDiffMultLegendaryRarity_N", 2.0f);
}   // namespace f4m_142b9fdb0

// @f4 0x142b9fdf0
namespace f4m_142b9fdf0 {
// src: PC_PDB_2019 0x142a2c960: fDiffMultLegendaryRarity_SV. One definition, two functions: its dynamic initializer 0x142a2c960 and its atexit
// destructor 0x142b9fdf0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_SV("fDiffMultLegendaryRarity_SV", 0.1f);
}   // namespace f4m_142b9fdf0

// @f4 0x142b9fe30
namespace f4m_142b9fe30 {
// src: PC_PDB_2019 0x142a2c9d0: fDiffMultLegendaryRarity_TSV. One definition, two functions: its dynamic initializer 0x142a2c9d0 and its atexit
// destructor 0x142b9fe30.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_TSV("fDiffMultLegendaryRarity_TSV", 0.1f);
}   // namespace f4m_142b9fe30

// @f4 0x142b9fe70
namespace f4m_142b9fe70 {
// src: PC_PDB_2019 0x142a2ca40: fDiffMultLegendaryRarity_VE. One definition, two functions: its dynamic initializer 0x142a2ca40 and its atexit
// destructor 0x142b9fe70.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_VE("fDiffMultLegendaryRarity_VE", 10.0f);
}   // namespace f4m_142b9fe70

// @f4 0x142b9feb0
namespace f4m_142b9feb0 {
// src: PC_PDB_2019 0x142a2cab0: fDiffMultLegendaryRarity_VH. One definition, two functions: its dynamic initializer 0x142a2cab0 and its atexit
// destructor 0x142b9feb0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_VH("fDiffMultLegendaryRarity_VH", 0.5f);
}   // namespace f4m_142b9feb0

// @f4 0x142b9fef0
namespace f4m_142b9fef0 {
// src: PC_PDB_2019 0x142a2cb20: fDiffMultXP_E. One definition, two functions: its dynamic initializer 0x142a2cb20 and its atexit
// destructor 0x142b9fef0.
SettingT<GameSettingCollection> fDiffMultXP_E("fDiffMultXPE", 0.75f);
}   // namespace f4m_142b9fef0

// @f4 0x142b9ff30
namespace f4m_142b9ff30 {
// src: PC_PDB_2019 0x142a2cb90: fDiffMultXP_H. One definition, two functions: its dynamic initializer 0x142a2cb90 and its atexit
// destructor 0x142b9ff30.
SettingT<GameSettingCollection> fDiffMultXP_H("fDiffMultXPH", 1.5f);
}   // namespace f4m_142b9ff30

// @f4 0x142b9ff70
namespace f4m_142b9ff70 {
// src: PC_PDB_2019 0x142a2cc00: fDiffMultXP_N. One definition, two functions: its dynamic initializer 0x142a2cc00 and its atexit
// destructor 0x142b9ff70.
SettingT<GameSettingCollection> fDiffMultXP_N("fDiffMultXPN", 1.0f);
}   // namespace f4m_142b9ff70

// @f4 0x142b9ffb0
namespace f4m_142b9ffb0 {
// src: PC_PDB_2019 0x142a2cc70: fDiffMultXP_SV. One definition, two functions: its dynamic initializer 0x142a2cc70 and its atexit
// destructor 0x142b9ffb0.
SettingT<GameSettingCollection> fDiffMultXP_SV("fDiffMultXPSV", 2.0f);
}   // namespace f4m_142b9ffb0

// @f4 0x142b9fff0
namespace f4m_142b9fff0 {
// src: PC_PDB_2019 0x142a2cce0: fDiffMultXP_TSV. One definition, two functions: its dynamic initializer 0x142a2cce0 and its atexit
// destructor 0x142b9fff0.
SettingT<GameSettingCollection> fDiffMultXP_TSV("fDiffMultXPTSV", 2.0f);
}   // namespace f4m_142b9fff0
