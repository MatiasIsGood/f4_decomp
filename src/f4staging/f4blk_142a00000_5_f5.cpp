// src/f4staging/f4blk_142a00000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a05130
namespace f4m_142a05130 {
// src: PC_PDB_2019 0x142a05130: fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle. One definition, two functions: its dynamic initializer 0x142a05130 and its atexit
// destructor 0x142b89410.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle("fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle", 1.0f);
}   // namespace f4m_142a05130

// @f4 0x142a05280
namespace f4m_142a05280 {
// src: PC_PDB_2019 0x142a05280: fCombatMaximumOptimalRangeMultMid. One definition, two functions: its dynamic initializer 0x142a05280 and its atexit
// destructor 0x142b894d0.
SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMid("fCombatMaximumOptimalRangeMultMid", 1.0f);
}   // namespace f4m_142a05280

// @f4 0x142a052f0
namespace f4m_142a052f0 {
// src: PC_PDB_2019 0x142a052f0: fCombatMaximumOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x142a052f0 and its atexit
// destructor 0x142b89510.
SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMin("fCombatMaximumOptimalRangeMultMin", 0.67f);
}   // namespace f4m_142a052f0

// @f4 0x142a054b0
namespace f4m_142a054b0 {
// src: PC_PDB_2019 0x142a054b0: fCombatMeleeIdleTime. One definition, two functions: its dynamic initializer 0x142a054b0 and its atexit
// destructor 0x142b89610.
SettingT<GameSettingCollection> fCombatMeleeIdleTime("fCombatMeleeIdleTime", 0.25f);
}   // namespace f4m_142a054b0

// @f4 0x142a05600
namespace f4m_142a05600 {
// src: PC_PDB_2019 0x142a05600: fCombatOffensiveBashChanceMax. One definition, two functions: its dynamic initializer 0x142a05600 and its atexit
// destructor 0x142b896d0.
SettingT<GameSettingCollection> fCombatOffensiveBashChanceMax("fCombatOffensiveBashChanceMax", 0.05f);
}   // namespace f4m_142a05600

// @f4 0x142a05670
namespace f4m_142a05670 {
// src: PC_PDB_2019 0x142a05670: fCombatOffensiveBashChanceMin. One definition, two functions: its dynamic initializer 0x142a05670 and its atexit
// destructor 0x142b89710.
SettingT<GameSettingCollection> fCombatOffensiveBashChanceMin("fCombatOffensiveBashChanceMin", 0.0f);
}   // namespace f4m_142a05670

// @f4 0x142a057c0
namespace f4m_142a057c0 {
// src: PC_PDB_2019 0x142a057c0: fCombatOptimalActiveMinRangeMult. One definition, two functions: its dynamic initializer 0x142a057c0 and its atexit
// destructor 0x142b897d0.
SettingT<GameSettingCollection> fCombatOptimalActiveMinRangeMult("fCombatOptimalActiveMinRangeMult", 0.33f);
}   // namespace f4m_142a057c0

// @f4 0x142a05980
namespace f4m_142a05980 {
// src: PC_PDB_2019 0x142a05980: fCombatOptimalActiveMinimumRangeMin. One definition, two functions: its dynamic initializer 0x142a05980 and its atexit
// destructor 0x142b898d0.
SettingT<GameSettingCollection> fCombatOptimalActiveMinimumRangeMin("fCombatOptimalActiveMinimumRangeMin", 384.0f);
}   // namespace f4m_142a05980
