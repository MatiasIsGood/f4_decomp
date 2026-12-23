// src/f4staging/f4blk_142a00000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a05050
namespace f4m_142a05050 {
// src: PC_PDB_2019 0x142a05050: fCombatMaintainOptimalRangeSwitchDirectionAimAngle. One definition, two functions: its dynamic initializer 0x142a05050 and its atexit
// destructor 0x142b89390.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionAimAngle("fCombatMaintainOptimalRangeSwitchDirectionAimAngle", 1.0f);
}   // namespace f4m_142a05050

// @f4 0x142a050c0
namespace f4m_142a050c0 {
// src: PC_PDB_2019 0x142a050c0: fCombatMaintainOptimalRangeSwitchDirectionAngle. One definition, two functions: its dynamic initializer 0x142a050c0 and its atexit
// destructor 0x142b893d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionAngle("fCombatMaintainOptimalRangeSwitchDirectionAngle", 2.0f);
}   // namespace f4m_142a050c0

// @f4 0x142a051a0
namespace f4m_142a051a0 {
// src: PC_PDB_2019 0x142a051a0: fCombatMaximumOptimalRange. One definition, two functions: its dynamic initializer 0x142a051a0 and its atexit
// destructor 0x142b89450.
SettingT<GameSettingCollection> fCombatMaximumOptimalRange("fCombatMaximumOptimalRange", 4096.0f);
}   // namespace f4m_142a051a0

// @f4 0x142a05210
namespace f4m_142a05210 {
// src: PC_PDB_2019 0x142a05210: fCombatMaximumOptimalRangeMultMax. One definition, two functions: its dynamic initializer 0x142a05210 and its atexit
// destructor 0x142b89490.
SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMax("fCombatMaximumOptimalRangeMultMax", 1.33f);
}   // namespace f4m_142a05210

// @f4 0x142a05360
namespace f4m_142a05360 {
// src: PC_PDB_2019 0x142a05360: fCombatMaximumProjectileRange. One definition, two functions: its dynamic initializer 0x142a05360 and its atexit
// destructor 0x142b89550.
SettingT<GameSettingCollection> fCombatMaximumProjectileRange("fCombatMaximumProjectileRange", 6400.0f);
}   // namespace f4m_142a05360

// @f4 0x142a053d0
namespace f4m_142a053d0 {
// src: PC_PDB_2019 0x142a053d0: fCombatMaximumRange. One definition, two functions: its dynamic initializer 0x142a053d0 and its atexit
// destructor 0x142b89590.
SettingT<GameSettingCollection> fCombatMaximumRange("fCombatMaximumRange", 6400.0f);
}   // namespace f4m_142a053d0

// @f4 0x142a05440
namespace f4m_142a05440 {
// src: PC_PDB_2019 0x142a05440: fCombatMeleeIdleQuickTime. One definition, two functions: its dynamic initializer 0x142a05440 and its atexit
// destructor 0x142b895d0.
SettingT<GameSettingCollection> fCombatMeleeIdleQuickTime("fCombatMeleeIdleQuickTime", 0.05f);
}   // namespace f4m_142a05440

// @f4 0x142a05520
namespace f4m_142a05520 {
// src: PC_PDB_2019 0x142a05520: fCombatMeleeTrackTargetDistanceMax. One definition, two functions: its dynamic initializer 0x142a05520 and its atexit
// destructor 0x142b89650.
SettingT<GameSettingCollection> fCombatMeleeTrackTargetDistanceMax("fCombatMeleeTrackTargetDistanceMax", 512.0f);
}   // namespace f4m_142a05520

// @f4 0x142a05590
namespace f4m_142a05590 {
// src: PC_PDB_2019 0x142a05590: fCombatMeleeTrackTargetDistanceMin. One definition, two functions: its dynamic initializer 0x142a05590 and its atexit
// destructor 0x142b89690.
SettingT<GameSettingCollection> fCombatMeleeTrackTargetDistanceMin("fCombatMeleeTrackTargetDistanceMin", 128.0f);
}   // namespace f4m_142a05590

// @f4 0x142a056e0
namespace f4m_142a056e0 {
// src: PC_PDB_2019 0x142a056e0: fCombatOptimalActiveMaxRangeMax. One definition, two functions: its dynamic initializer 0x142a056e0 and its atexit
// destructor 0x142b89750.
SettingT<GameSettingCollection> fCombatOptimalActiveMaxRangeMax("fCombatOptimalActiveMaxRangeMax", 3072.0f);
}   // namespace f4m_142a056e0

// @f4 0x142a05750
namespace f4m_142a05750 {
// src: PC_PDB_2019 0x142a05750: fCombatOptimalActiveMaxRangeOffset. One definition, two functions: its dynamic initializer 0x142a05750 and its atexit
// destructor 0x142b89790.
SettingT<GameSettingCollection> fCombatOptimalActiveMaxRangeOffset("fCombatOptimalActiveMaxRangeOffset", 0.0f);
}   // namespace f4m_142a05750

// @f4 0x142a05830
namespace f4m_142a05830 {
// src: PC_PDB_2019 0x142a05830: fCombatOptimalActiveMinRangeOffset. One definition, two functions: its dynamic initializer 0x142a05830 and its atexit
// destructor 0x142b89810.
SettingT<GameSettingCollection> fCombatOptimalActiveMinRangeOffset("fCombatOptimalActiveMinRangeOffset", 1024.0f);
}   // namespace f4m_142a05830

// @f4 0x142a058a0
namespace f4m_142a058a0 {
// src: PC_PDB_2019 0x142a058a0: fCombatOptimalActiveMinimumRangeMax. One definition, two functions: its dynamic initializer 0x142a058a0 and its atexit
// destructor 0x142b89850.
SettingT<GameSettingCollection> fCombatOptimalActiveMinimumRangeMax("fCombatOptimalActiveMinimumRangeMax", 64.0f);
}   // namespace f4m_142a058a0

// @f4 0x142a05910
namespace f4m_142a05910 {
// src: PC_PDB_2019 0x142a05910: fCombatOptimalActiveMinimumRangeMid. One definition, two functions: its dynamic initializer 0x142a05910 and its atexit
// destructor 0x142b89890.
SettingT<GameSettingCollection> fCombatOptimalActiveMinimumRangeMid("fCombatOptimalActiveMinimumRangeMid", 128.0f);
}   // namespace f4m_142a05910

// @f4 0x142a059f0
namespace f4m_142a059f0 {
// src: PC_PDB_2019 0x142a059f0: fCombatOptimalActiveRangeActorOffset. One definition, two functions: its dynamic initializer 0x142a059f0 and its atexit
// destructor 0x142b89910.
SettingT<GameSettingCollection> fCombatOptimalActiveRangeActorOffset("fCombatOptimalActiveRangeActorOffset", 128.0f);
}   // namespace f4m_142a059f0

// @f4 0x142a05a60
namespace f4m_142a05a60 {
// src: PC_PDB_2019 0x142a05a60: fCombatOptimalMaxRangeOffsetMin. One definition, two functions: its dynamic initializer 0x142a05a60 and its atexit
// destructor 0x142b89950.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMin("fCombatOptimalMaxRangeOffsetMin", 128.0f);
}   // namespace f4m_142a05a60

// @f4 0x142a05ad0
namespace f4m_142a05ad0 {
// src: PC_PDB_2019 0x142a05ad0: fCombatOptimalMaxRangeOffsetMultMax. One definition, two functions: its dynamic initializer 0x142a05ad0 and its atexit
// destructor 0x142b89990.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMax("fCombatOptimalMaxRangeOffsetMultMax", 0.25f);
}   // namespace f4m_142a05ad0

// @f4 0x142a05b40
namespace f4m_142a05b40 {
// src: PC_PDB_2019 0x142a05b40: fCombatOptimalMaxRangeOffsetMultMid. One definition, two functions: its dynamic initializer 0x142a05b40 and its atexit
// destructor 0x142b899d0.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMid("fCombatOptimalMaxRangeOffsetMultMid", 0.1f);
}   // namespace f4m_142a05b40

// @f4 0x142a05bb0
namespace f4m_142a05bb0 {
// src: PC_PDB_2019 0x142a05bb0: fCombatOptimalMaxRangeOffsetMultMin. One definition, two functions: its dynamic initializer 0x142a05bb0 and its atexit
// destructor 0x142b89a10.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMin("fCombatOptimalMaxRangeOffsetMultMin", 0.1f);
}   // namespace f4m_142a05bb0

// @f4 0x142a05c20
namespace f4m_142a05c20 {
// src: PC_PDB_2019 0x142a05c20: fCombatOptimalMinRangeOffsetMin. One definition, two functions: its dynamic initializer 0x142a05c20 and its atexit
// destructor 0x142b89a50.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMin("fCombatOptimalMinRangeOffsetMin", 128.0f);
}   // namespace f4m_142a05c20

// @f4 0x142a05c90
namespace f4m_142a05c90 {
// src: PC_PDB_2019 0x142a05c90: fCombatOptimalMinRangeOffsetMultMax. One definition, two functions: its dynamic initializer 0x142a05c90 and its atexit
// destructor 0x142b89a90.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMax("fCombatOptimalMinRangeOffsetMultMax", 0.1f);
}   // namespace f4m_142a05c90

// @f4 0x142a05d00
namespace f4m_142a05d00 {
// src: PC_PDB_2019 0x142a05d00: fCombatOptimalMinRangeOffsetMultMid. One definition, two functions: its dynamic initializer 0x142a05d00 and its atexit
// destructor 0x142b89ad0.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMid("fCombatOptimalMinRangeOffsetMultMid", 0.1f);
}   // namespace f4m_142a05d00

// @f4 0x142a05d70
namespace f4m_142a05d70 {
// src: PC_PDB_2019 0x142a05d70: fCombatOptimalMinRangeOffsetMultMin. One definition, two functions: its dynamic initializer 0x142a05d70 and its atexit
// destructor 0x142b89b10.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMin("fCombatOptimalMinRangeOffsetMultMin", 0.33f);
}   // namespace f4m_142a05d70

// @f4 0x142a05de0
namespace f4m_142a05de0 {
// src: PC_PDB_2019 0x142a05de0: fCombatOptimalRangeMultMax. One definition, two functions: its dynamic initializer 0x142a05de0 and its atexit
// destructor 0x142b89b50.
SettingT<GameSettingCollection> fCombatOptimalRangeMultMax("fCombatOptimalRangeMultMax", 1.5f);
}   // namespace f4m_142a05de0

// @f4 0x142a05e50
namespace f4m_142a05e50 {
// src: PC_PDB_2019 0x142a05e50: fCombatOptimalRangeMultMid. One definition, two functions: its dynamic initializer 0x142a05e50 and its atexit
// destructor 0x142b89b90.
SettingT<GameSettingCollection> fCombatOptimalRangeMultMid("fCombatOptimalRangeMultMid", 1.0f);
}   // namespace f4m_142a05e50

// @f4 0x142a05ec0
namespace f4m_142a05ec0 {
// src: PC_PDB_2019 0x142a05ec0: fCombatOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x142a05ec0 and its atexit
// destructor 0x142b89bd0.
SettingT<GameSettingCollection> fCombatOptimalRangeMultMin("fCombatOptimalRangeMultMin", 0.1f);
}   // namespace f4m_142a05ec0

// @f4 0x142a05f30
namespace f4m_142a05f30 {
// src: PC_PDB_2019 0x142a05f30: fCombatOptimalRangeTargetVisibilityMultMax. One definition, two functions: its dynamic initializer 0x142a05f30 and its atexit
// destructor 0x142b89c10.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityMultMax("fCombatOptimalRangeTargetVisibilityMultMax", 1.0f);
}   // namespace f4m_142a05f30

// @f4 0x142a05fa0
namespace f4m_142a05fa0 {
// src: PC_PDB_2019 0x142a05fa0: fCombatOptimalRangeTargetVisibilityMultMin. One definition, two functions: its dynamic initializer 0x142a05fa0 and its atexit
// destructor 0x142b89c50.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityMultMin("fCombatOptimalRangeTargetVisibilityMultMin", 0.33f);
}   // namespace f4m_142a05fa0
