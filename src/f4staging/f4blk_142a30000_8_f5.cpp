// src/f4staging/f4blk_142a30000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a38060
namespace f4m_142a38060 {
// src: PC_PDB_2019 0x142a38060: fItemPointsMult. One definition, two functions: its dynamic initializer 0x142a38060 and its atexit
// destructor 0x142ba6960.
SettingT<GameSettingCollection> fItemPointsMult("fItemPointsMult", 1.0f);
}   // namespace f4m_142a38060

// @f4 0x142a380d0
namespace f4m_142a380d0 {
// src: PC_PDB_2019 0x142a380d0: fMagicAbsorbDistanceReachMult. One definition, two functions: its dynamic initializer 0x142a380d0 and its atexit
// destructor 0x142ba69a0.
SettingT<GameSettingCollection> fMagicAbsorbDistanceReachMult("fMagicAbsorbDistanceReachMult", 3.0f);
}   // namespace f4m_142a380d0

// @f4 0x142a38140
namespace f4m_142a38140 {
// src: PC_PDB_2019 0x142a38140: fMagicAbsorbVisualTimer. One definition, two functions: its dynamic initializer 0x142a38140 and its atexit
// destructor 0x142ba69e0.
SettingT<GameSettingCollection> fMagicAbsorbVisualTimer("fMagicAbsorbVisualTimer", 4.0f);
}   // namespace f4m_142a38140

// @f4 0x142a381b0
namespace f4m_142a381b0 {
// src: PC_PDB_2019 0x142a381b0: fMagicAccumulatingModifierEffectHoldDuration. One definition, two functions: its dynamic initializer 0x142a381b0 and its atexit
// destructor 0x142ba6a20.
SettingT<GameSettingCollection> fMagicAccumulatingModifierEffectHoldDuration("fMagicAccumulatingModifierEffectHoldDuration", 0.5f);
}   // namespace f4m_142a381b0

// @f4 0x142a38220
namespace f4m_142a38220 {
// src: PC_PDB_2019 0x142a38220: fMagicAreaBaseCostMult. One definition, two functions: its dynamic initializer 0x142a38220 and its atexit
// destructor 0x142ba6a60.
SettingT<GameSettingCollection> fMagicAreaBaseCostMult("fMagicAreaBaseCostMult", 0.15f);
}   // namespace f4m_142a38220

// @f4 0x142a38290
namespace f4m_142a38290 {
// src: PC_PDB_2019 0x142a38290: fMagicAreaScale. One definition, two functions: its dynamic initializer 0x142a38290 and its atexit
// destructor 0x142ba6aa0.
SettingT<GameSettingCollection> fMagicAreaScale("fMagicAreaScale", 1.75f);
}   // namespace f4m_142a38290

// @f4 0x142a38300
namespace f4m_142a38300 {
// src: PC_PDB_2019 0x142a38300: fMagicAreaScaleMax. One definition, two functions: its dynamic initializer 0x142a38300 and its atexit
// destructor 0x142ba6ae0.
SettingT<GameSettingCollection> fMagicAreaScaleMax("fMagicAreaScaleMax", 100.0f);
}   // namespace f4m_142a38300

// @f4 0x142a38370
namespace f4m_142a38370 {
// src: PC_PDB_2019 0x142a38370: fMagicAreaScaleMin. One definition, two functions: its dynamic initializer 0x142a38370 and its atexit
// destructor 0x142ba6b20.
SettingT<GameSettingCollection> fMagicAreaScaleMin("fMagicAreaScaleMin", 2.5f);
}   // namespace f4m_142a38370

// @f4 0x142a383e0
namespace f4m_142a383e0 {
// src: PC_PDB_2019 0x142a383e0: fMagicBarrierDepth. One definition, two functions: its dynamic initializer 0x142a383e0 and its atexit
// destructor 0x142ba6b60.
SettingT<GameSettingCollection> fMagicBarrierDepth("fMagicBarrierDepth", 30.0f);
}   // namespace f4m_142a383e0

// @f4 0x142a38450
namespace f4m_142a38450 {
// src: PC_PDB_2019 0x142a38450: fMagicBarrierHeight. One definition, two functions: its dynamic initializer 0x142a38450 and its atexit
// destructor 0x142ba6ba0.
SettingT<GameSettingCollection> fMagicBarrierHeight("fMagicBarrierHeight", 500.0f);
}   // namespace f4m_142a38450

// @f4 0x142a384c0
namespace f4m_142a384c0 {
// src: PC_PDB_2019 0x142a384c0: fMagicBarrierSpacing. One definition, two functions: its dynamic initializer 0x142a384c0 and its atexit
// destructor 0x142ba6be0.
SettingT<GameSettingCollection> fMagicBarrierSpacing("fMagicBarrierSpacing", 25.0f);
}   // namespace f4m_142a384c0

// @f4 0x142a38530
namespace f4m_142a38530 {
// src: PC_PDB_2019 0x142a38530: fMagicBoltDuration. One definition, two functions: its dynamic initializer 0x142a38530 and its atexit
// destructor 0x142ba6c20.
SettingT<GameSettingCollection> fMagicBoltDuration("fMagicBoltDuration", 1.5f);
}   // namespace f4m_142a38530

// @f4 0x142a385a0
namespace f4m_142a385a0 {
// src: PC_PDB_2019 0x142a385a0: fMagicBoltSegmentLength. One definition, two functions: its dynamic initializer 0x142a385a0 and its atexit
// destructor 0x142ba6c60.
SettingT<GameSettingCollection> fMagicBoltSegmentLength("fMagicBoltSegmentLength", 300.0f);
}   // namespace f4m_142a385a0

// @f4 0x142a38610
namespace f4m_142a38610 {
// src: PC_PDB_2019 0x142a38610: fMagicCEEnchantMagOffset. One definition, two functions: its dynamic initializer 0x142a38610 and its atexit
// destructor 0x142ba6ca0.
SettingT<GameSettingCollection> fMagicCEEnchantMagOffset("fMagicCEEnchantMagOffset", 5.0f);
}   // namespace f4m_142a38610

// @f4 0x142a38680
namespace f4m_142a38680 {
// src: PC_PDB_2019 0x142a38680: fMagicCasterPCSkillCostBase. One definition, two functions: its dynamic initializer 0x142a38680 and its atexit
// destructor 0x142ba6ce0.
SettingT<GameSettingCollection> fMagicCasterPCSkillCostBase("fMagicCasterPCSkillCostBase", 0.005f);
}   // namespace f4m_142a38680

// @f4 0x142a386f0
namespace f4m_142a386f0 {
// src: PC_PDB_2019 0x142a386f0: fMagicCasterPCSkillCostMult. One definition, two functions: its dynamic initializer 0x142a386f0 and its atexit
// destructor 0x142ba6d20.
SettingT<GameSettingCollection> fMagicCasterPCSkillCostMult("fMagicCasterPCSkillCostMult", 1.0f);
}   // namespace f4m_142a386f0

// @f4 0x142a38760
namespace f4m_142a38760 {
// src: PC_PDB_2019 0x142a38760: fMagicCasterSkillCostBase. One definition, two functions: its dynamic initializer 0x142a38760 and its atexit
// destructor 0x142ba6d60.
SettingT<GameSettingCollection> fMagicCasterSkillCostBase("fMagicCasterSkillCostBase", 0.005f);
}   // namespace f4m_142a38760

// @f4 0x142a387d0
namespace f4m_142a387d0 {
// src: PC_PDB_2019 0x142a387d0: fMagicCasterSkillCostMult. One definition, two functions: its dynamic initializer 0x142a387d0 and its atexit
// destructor 0x142ba6da0.
SettingT<GameSettingCollection> fMagicCasterSkillCostMult("fMagicCasterSkillCostMult", 1.0f);
}   // namespace f4m_142a387d0

// @f4 0x142a38840
namespace f4m_142a38840 {
// src: PC_PDB_2019 0x142a38840: fMagicChainExplosionEffectivenessDelta. One definition, two functions: its dynamic initializer 0x142a38840 and its atexit
// destructor 0x142ba6de0.
SettingT<GameSettingCollection> fMagicChainExplosionEffectivenessDelta("fMagicChainExplosionEffectivenessDelta", 0.35f);
}   // namespace f4m_142a38840

// @f4 0x142a388b0
namespace f4m_142a388b0 {
// src: PC_PDB_2019 0x142a388b0: fMagicCloudAreaMin. One definition, two functions: its dynamic initializer 0x142a388b0 and its atexit
// destructor 0x142ba6e20.
SettingT<GameSettingCollection> fMagicCloudAreaMin("fMagicCloudAreaMin", 1.0f);
}   // namespace f4m_142a388b0

// @f4 0x142a38920
namespace f4m_142a38920 {
// src: PC_PDB_2019 0x142a38920: fMagicCloudDurationMin. One definition, two functions: its dynamic initializer 0x142a38920 and its atexit
// destructor 0x142ba6e60.
SettingT<GameSettingCollection> fMagicCloudDurationMin("fMagicCloudDurationMin", 5.0f);
}   // namespace f4m_142a38920

// @f4 0x142a38990
namespace f4m_142a38990 {
// src: PC_PDB_2019 0x142a38990: fMagicCloudFindTargetTime. One definition, two functions: its dynamic initializer 0x142a38990 and its atexit
// destructor 0x142ba6ea0.
SettingT<GameSettingCollection> fMagicCloudFindTargetTime("fMagicCloudFindTargetTime", 0.25f);
}   // namespace f4m_142a38990

// @f4 0x142a38a00
namespace f4m_142a38a00 {
// src: PC_PDB_2019 0x142a38a00: fMagicCloudLifeScale. One definition, two functions: its dynamic initializer 0x142a38a00 and its atexit
// destructor 0x142ba6ee0.
SettingT<GameSettingCollection> fMagicCloudLifeScale("fMagicCloudLifeScale", 0.5f);
}   // namespace f4m_142a38a00

// @f4 0x142a38a70
namespace f4m_142a38a70 {
// src: PC_PDB_2019 0x142a38a70: fMagicCloudSizeScale. One definition, two functions: its dynamic initializer 0x142a38a70 and its atexit
// destructor 0x142ba6f20.
SettingT<GameSettingCollection> fMagicCloudSizeScale("fMagicCloudSizeScale", 2.0f);
}   // namespace f4m_142a38a70

// @f4 0x142a38ae0
namespace f4m_142a38ae0 {
// src: PC_PDB_2019 0x142a38ae0: fMagicCloudSlowdownRate. One definition, two functions: its dynamic initializer 0x142a38ae0 and its atexit
// destructor 0x142ba6f60.
SettingT<GameSettingCollection> fMagicCloudSlowdownRate("fMagicCloudSlowdownRate", 0.2f);
}   // namespace f4m_142a38ae0

// @f4 0x142a38b50
namespace f4m_142a38b50 {
// src: PC_PDB_2019 0x142a38b50: fMagicCloudSpeedBase. One definition, two functions: its dynamic initializer 0x142a38b50 and its atexit
// destructor 0x142ba6fa0.
SettingT<GameSettingCollection> fMagicCloudSpeedBase("fMagicCloudSpeedBase", 750.0f);
}   // namespace f4m_142a38b50

// @f4 0x142a38ca0
namespace f4m_142a38ca0 {
// src: PC_PDB_2019 0x142a38ca0: fMagicCostScale. One definition, two functions: its dynamic initializer 0x142a38ca0 and its atexit
// destructor 0x142ba7060.
SettingT<GameSettingCollection> fMagicCostScale("fMagicCostScale", 1.1f);
}   // namespace f4m_142a38ca0

// @f4 0x142a38d80
namespace f4m_142a38d80 {
// src: PC_PDB_2019 0x142a38d80: fMagicDefaultTouchDistance. One definition, two functions: its dynamic initializer 0x142a38d80 and its atexit
// destructor 0x142ba70e0.
SettingT<GameSettingCollection> fMagicDefaultTouchDistance("fMagicDefaultTouchDistance", 256.0f);
}   // namespace f4m_142a38d80

// @f4 0x142a38ed0
namespace f4m_142a38ed0 {
// src: PC_PDB_2019 0x142a38ed0: fMagicDispelMagnitudeMult. One definition, two functions: its dynamic initializer 0x142a38ed0 and its atexit
// destructor 0x142ba71a0.
SettingT<GameSettingCollection> fMagicDispelMagnitudeMult("fMagicDispelMagnitudeMult", 5.0f);
}   // namespace f4m_142a38ed0

// @f4 0x142a38fb0
namespace f4m_142a38fb0 {
// src: PC_PDB_2019 0x142a38fb0: fMagicDualCastingCostMult. One definition, two functions: its dynamic initializer 0x142a38fb0 and its atexit
// destructor 0x142ba7220.
SettingT<GameSettingCollection> fMagicDualCastingCostMult("fMagicDualCastingCostMult", 1.5f);
}   // namespace f4m_142a38fb0
