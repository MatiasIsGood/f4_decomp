// src/f4staging/f4blk_142a20000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a2c030
namespace f4m_142a2c030 {
// src: PC_PDB_2019 0x142a2c030: fDiffMultHPByPC_SV. One definition, two functions: its dynamic initializer 0x142a2c030 and its atexit
// destructor 0x142b9f8b0.
SettingT<GameSettingCollection> fDiffMultHPByPC_SV("fDiffMultHPByPCSV", 0.5f);
}   // namespace f4m_142a2c030

// @f4 0x142a2c0a0
namespace f4m_142a2c0a0 {
// src: PC_PDB_2019 0x142a2c0a0: fDiffMultHPByPC_TSV. One definition, two functions: its dynamic initializer 0x142a2c0a0 and its atexit
// destructor 0x142b9f8f0.
SettingT<GameSettingCollection> fDiffMultHPByPC_TSV("fDiffMultHPByPCTSV", 0.5f);
}   // namespace f4m_142a2c0a0

// @f4 0x142a2c110
namespace f4m_142a2c110 {
// src: PC_PDB_2019 0x142a2c110: fDiffMultHPByPC_VE. One definition, two functions: its dynamic initializer 0x142a2c110 and its atexit
// destructor 0x142b9f930.
SettingT<GameSettingCollection> fDiffMultHPByPC_VE("fDiffMultHPByPCVE", 2.0f);
}   // namespace f4m_142a2c110

// @f4 0x142a2c180
namespace f4m_142a2c180 {
// src: PC_PDB_2019 0x142a2c180: fDiffMultHPByPC_VH. One definition, two functions: its dynamic initializer 0x142a2c180 and its atexit
// destructor 0x142b9f970.
SettingT<GameSettingCollection> fDiffMultHPByPC_VH("fDiffMultHPByPCVH", 0.5f);
}   // namespace f4m_142a2c180

// @f4 0x142a2c1f0
namespace f4m_142a2c1f0 {
// src: PC_PDB_2019 0x142a2c1f0: fDiffMultHPToPC_E. One definition, two functions: its dynamic initializer 0x142a2c1f0 and its atexit
// destructor 0x142b9f9b0.
SettingT<GameSettingCollection> fDiffMultHPToPC_E("fDiffMultHPToPCE", 0.75f);
}   // namespace f4m_142a2c1f0

// @f4 0x142a2c260
namespace f4m_142a2c260 {
// src: PC_PDB_2019 0x142a2c260: fDiffMultHPToPC_H. One definition, two functions: its dynamic initializer 0x142a2c260 and its atexit
// destructor 0x142b9f9f0.
SettingT<GameSettingCollection> fDiffMultHPToPC_H("fDiffMultHPToPCH", 1.5f);
}   // namespace f4m_142a2c260

// @f4 0x142a2c2d0
namespace f4m_142a2c2d0 {
// src: PC_PDB_2019 0x142a2c2d0: fDiffMultHPToPC_N. One definition, two functions: its dynamic initializer 0x142a2c2d0 and its atexit
// destructor 0x142b9fa30.
SettingT<GameSettingCollection> fDiffMultHPToPC_N("fDiffMultHPToPCN", 1.0f);
}   // namespace f4m_142a2c2d0

// @f4 0x142a2c340
namespace f4m_142a2c340 {
// src: PC_PDB_2019 0x142a2c340: fDiffMultHPToPC_SV. One definition, two functions: its dynamic initializer 0x142a2c340 and its atexit
// destructor 0x142b9fa70.
SettingT<GameSettingCollection> fDiffMultHPToPC_SV("fDiffMultHPToPCSV", 2.0f);
}   // namespace f4m_142a2c340

// @f4 0x142a2c3b0
namespace f4m_142a2c3b0 {
// src: PC_PDB_2019 0x142a2c3b0: fDiffMultHPToPC_TSV. One definition, two functions: its dynamic initializer 0x142a2c3b0 and its atexit
// destructor 0x142b9fab0.
SettingT<GameSettingCollection> fDiffMultHPToPC_TSV("fDiffMultHPToPCTSV", 2.0f);
}   // namespace f4m_142a2c3b0

// @f4 0x142a2c420
namespace f4m_142a2c420 {
// src: PC_PDB_2019 0x142a2c420: fDiffMultHPToPC_VE. One definition, two functions: its dynamic initializer 0x142a2c420 and its atexit
// destructor 0x142b9faf0.
SettingT<GameSettingCollection> fDiffMultHPToPC_VE("fDiffMultHPToPCVE", 0.5f);
}   // namespace f4m_142a2c420

// @f4 0x142a2c490
namespace f4m_142a2c490 {
// src: PC_PDB_2019 0x142a2c490: fDiffMultHPToPC_VH. One definition, two functions: its dynamic initializer 0x142a2c490 and its atexit
// destructor 0x142b9fb30.
SettingT<GameSettingCollection> fDiffMultHPToPC_VH("fDiffMultHPToPCVH", 2.0f);
}   // namespace f4m_142a2c490

// @f4 0x142a2c500
namespace f4m_142a2c500 {
// src: PC_PDB_2019 0x142a2c500: fDiffMultLegendaryChance_E. One definition, two functions: its dynamic initializer 0x142a2c500 and its atexit
// destructor 0x142b9fb70.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_E("fDiffMultLegendaryChance_E", 1.0f);
}   // namespace f4m_142a2c500

// @f4 0x142a2c570
namespace f4m_142a2c570 {
// src: PC_PDB_2019 0x142a2c570: fDiffMultLegendaryChance_H. One definition, two functions: its dynamic initializer 0x142a2c570 and its atexit
// destructor 0x142b9fbb0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_H("fDiffMultLegendaryChance_H", 5.0f);
}   // namespace f4m_142a2c570

// @f4 0x142a2c5e0
namespace f4m_142a2c5e0 {
// src: PC_PDB_2019 0x142a2c5e0: fDiffMultLegendaryChance_N. One definition, two functions: its dynamic initializer 0x142a2c5e0 and its atexit
// destructor 0x142b9fbf0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_N("fDiffMultLegendaryChance_N", 2.0f);
}   // namespace f4m_142a2c5e0

// @f4 0x142a2c650
namespace f4m_142a2c650 {
// src: PC_PDB_2019 0x142a2c650: fDiffMultLegendaryChance_SV. One definition, two functions: its dynamic initializer 0x142a2c650 and its atexit
// destructor 0x142b9fc30.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_SV("fDiffMultLegendaryChance_SV", 20.0f);
}   // namespace f4m_142a2c650

// @f4 0x142a2c6c0
namespace f4m_142a2c6c0 {
// src: PC_PDB_2019 0x142a2c6c0: fDiffMultLegendaryChance_TSV. One definition, two functions: its dynamic initializer 0x142a2c6c0 and its atexit
// destructor 0x142b9fc70.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_TSV("fDiffMultLegendaryChance_TSV", 20.0f);
}   // namespace f4m_142a2c6c0

// @f4 0x142a2c730
namespace f4m_142a2c730 {
// src: PC_PDB_2019 0x142a2c730: fDiffMultLegendaryChance_VE. One definition, two functions: its dynamic initializer 0x142a2c730 and its atexit
// destructor 0x142b9fcb0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_VE("fDiffMultLegendaryChance_VE", 0.5f);
}   // namespace f4m_142a2c730

// @f4 0x142a2c7a0
namespace f4m_142a2c7a0 {
// src: PC_PDB_2019 0x142a2c7a0: fDiffMultLegendaryChance_VH. One definition, two functions: its dynamic initializer 0x142a2c7a0 and its atexit
// destructor 0x142b9fcf0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_VH("fDiffMultLegendaryChance_VH", 10.0f);
}   // namespace f4m_142a2c7a0

// @f4 0x142a2c810
namespace f4m_142a2c810 {
// src: PC_PDB_2019 0x142a2c810: fDiffMultLegendaryRarity_E. One definition, two functions: its dynamic initializer 0x142a2c810 and its atexit
// destructor 0x142b9fd30.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_E("fDiffMultLegendaryRarity_E", 5.0f);
}   // namespace f4m_142a2c810

// @f4 0x142a2c880
namespace f4m_142a2c880 {
// src: PC_PDB_2019 0x142a2c880: fDiffMultLegendaryRarity_H. One definition, two functions: its dynamic initializer 0x142a2c880 and its atexit
// destructor 0x142b9fd70.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_H("fDiffMultLegendaryRarity_H", 1.0f);
}   // namespace f4m_142a2c880

// @f4 0x142a2c8f0
namespace f4m_142a2c8f0 {
// src: PC_PDB_2019 0x142a2c8f0: fDiffMultLegendaryRarity_N. One definition, two functions: its dynamic initializer 0x142a2c8f0 and its atexit
// destructor 0x142b9fdb0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_N("fDiffMultLegendaryRarity_N", 2.0f);
}   // namespace f4m_142a2c8f0

// @f4 0x142a2c960
namespace f4m_142a2c960 {
// src: PC_PDB_2019 0x142a2c960: fDiffMultLegendaryRarity_SV. One definition, two functions: its dynamic initializer 0x142a2c960 and its atexit
// destructor 0x142b9fdf0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_SV("fDiffMultLegendaryRarity_SV", 0.1f);
}   // namespace f4m_142a2c960

// @f4 0x142a2c9d0
namespace f4m_142a2c9d0 {
// src: PC_PDB_2019 0x142a2c9d0: fDiffMultLegendaryRarity_TSV. One definition, two functions: its dynamic initializer 0x142a2c9d0 and its atexit
// destructor 0x142b9fe30.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_TSV("fDiffMultLegendaryRarity_TSV", 0.1f);
}   // namespace f4m_142a2c9d0

// @f4 0x142a2ca40
namespace f4m_142a2ca40 {
// src: PC_PDB_2019 0x142a2ca40: fDiffMultLegendaryRarity_VE. One definition, two functions: its dynamic initializer 0x142a2ca40 and its atexit
// destructor 0x142b9fe70.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_VE("fDiffMultLegendaryRarity_VE", 10.0f);
}   // namespace f4m_142a2ca40

// @f4 0x142a2cab0
namespace f4m_142a2cab0 {
// src: PC_PDB_2019 0x142a2cab0: fDiffMultLegendaryRarity_VH. One definition, two functions: its dynamic initializer 0x142a2cab0 and its atexit
// destructor 0x142b9feb0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_VH("fDiffMultLegendaryRarity_VH", 0.5f);
}   // namespace f4m_142a2cab0

// @f4 0x142a2cb20
namespace f4m_142a2cb20 {
// src: PC_PDB_2019 0x142a2cb20: fDiffMultXP_E. One definition, two functions: its dynamic initializer 0x142a2cb20 and its atexit
// destructor 0x142b9fef0.
SettingT<GameSettingCollection> fDiffMultXP_E("fDiffMultXPE", 0.75f);
}   // namespace f4m_142a2cb20

// @f4 0x142a2cb90
namespace f4m_142a2cb90 {
// src: PC_PDB_2019 0x142a2cb90: fDiffMultXP_H. One definition, two functions: its dynamic initializer 0x142a2cb90 and its atexit
// destructor 0x142b9ff30.
SettingT<GameSettingCollection> fDiffMultXP_H("fDiffMultXPH", 1.5f);
}   // namespace f4m_142a2cb90

// @f4 0x142a2cc00
namespace f4m_142a2cc00 {
// src: PC_PDB_2019 0x142a2cc00: fDiffMultXP_N. One definition, two functions: its dynamic initializer 0x142a2cc00 and its atexit
// destructor 0x142b9ff70.
SettingT<GameSettingCollection> fDiffMultXP_N("fDiffMultXPN", 1.0f);
}   // namespace f4m_142a2cc00

// @f4 0x142a2cc70
namespace f4m_142a2cc70 {
// src: PC_PDB_2019 0x142a2cc70: fDiffMultXP_SV. One definition, two functions: its dynamic initializer 0x142a2cc70 and its atexit
// destructor 0x142b9ffb0.
SettingT<GameSettingCollection> fDiffMultXP_SV("fDiffMultXPSV", 2.0f);
}   // namespace f4m_142a2cc70

// @f4 0x142a2cd50
namespace f4m_142a2cd50 {
// src: PC_PDB_2019 0x142a2cd50: fDiffMultXP_VE. One definition, two functions: its dynamic initializer 0x142a2cd50 and its atexit
// destructor 0x142ba0030.
SettingT<GameSettingCollection> fDiffMultXP_VE("fDiffMultXPVE", 0.5f);
}   // namespace f4m_142a2cd50

// @f4 0x142a2cdc0
namespace f4m_142a2cdc0 {
// src: PC_PDB_2019 0x142a2cdc0: fDiffMultXP_VH. One definition, two functions: its dynamic initializer 0x142a2cdc0 and its atexit
// destructor 0x142ba0070.
SettingT<GameSettingCollection> fDiffMultXP_VH("fDiffMultXPVH", 2.0f);
}   // namespace f4m_142a2cdc0

// @f4 0x142a2ce30
namespace f4m_142a2ce30 {
// src: PC_PDB_2019 0x142a2ce30: fDifficultyDefaultValue. One definition, two functions: its dynamic initializer 0x142a2ce30 and its atexit
// destructor 0x142ba00b0.
SettingT<GameSettingCollection> fDifficultyDefaultValue("fDifficultyDefaultValue", 0.0f);
}   // namespace f4m_142a2ce30

// @f4 0x142a2cea0
namespace f4m_142a2cea0 {
// src: PC_PDB_2019 0x142a2cea0: fDifficultyMaxValue. One definition, two functions: its dynamic initializer 0x142a2cea0 and its atexit
// destructor 0x142ba00f0.
SettingT<GameSettingCollection> fDifficultyMaxValue("fDifficultyMaxValue", 2.0f);
}   // namespace f4m_142a2cea0

// @f4 0x142a2cf10
namespace f4m_142a2cf10 {
// src: PC_PDB_2019 0x142a2cf10: fDifficultyMinValue. One definition, two functions: its dynamic initializer 0x142a2cf10 and its atexit
// destructor 0x142ba0130.
SettingT<GameSettingCollection> fDifficultyMinValue("fDifficultyMinValue", -2.0f);
}   // namespace f4m_142a2cf10

// @f4 0x142a2cf80
namespace f4m_142a2cf80 {
// src: PC_PDB_2019 0x142a2cf80: fDisenchantSkillUse. One definition, two functions: its dynamic initializer 0x142a2cf80 and its atexit
// destructor 0x142ba0170.
SettingT<GameSettingCollection> fDisenchantSkillUse("fDisenchantSkillUse", 6.0f);
}   // namespace f4m_142a2cf80

// @f4 0x142a2cff0
namespace f4m_142a2cff0 {
// src: PC_PDB_2019 0x142a2cff0: fDistanceAutomaticallyActivateDoor. One definition, two functions: its dynamic initializer 0x142a2cff0 and its atexit
// destructor 0x142ba01b0.
SettingT<GameSettingCollection> fDistanceAutomaticallyActivateDoor("fDistanceAutomaticallyActivateDoor", 250.0f);
}   // namespace f4m_142a2cff0
