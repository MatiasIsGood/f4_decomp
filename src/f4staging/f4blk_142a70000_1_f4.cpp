// src/f4staging/f4blk_142a70000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a71e50
namespace f4m_142a71e50 {
// src: PC_PDB_2019 0x142a71e50: bDebugCombatAimLocations. One definition, two functions: its dynamic initializer 0x142a71e50 and its atexit
// destructor 0x142bc5780.
SettingT<INISettingCollection> bDebugCombatAimLocations("bDebugCombatAimLocations:Combat", false);
}   // namespace f4m_142a71e50

// @f4 0x142a71eb0
namespace f4m_142a71eb0 {
// src: PC_PDB_2019 0x142a71eb0: bDebugCombatArea. One definition, two functions: its dynamic initializer 0x142a71eb0 and its atexit
// destructor 0x142bc57c0.
SettingT<INISettingCollection> bDebugCombatArea("bDebugCombatArea:Combat", false);
}   // namespace f4m_142a71eb0

// @f4 0x142a71f10
namespace f4m_142a71f10 {
// src: PC_PDB_2019 0x142a71f10: bDebugCombatAttackRange. One definition, two functions: its dynamic initializer 0x142a71f10 and its atexit
// destructor 0x142bc5800.
SettingT<INISettingCollection> bDebugCombatAttackRange("bDebugCombatAttackRange:Combat", false);
}   // namespace f4m_142a71f10

// @f4 0x142a71f70
namespace f4m_142a71f70 {
// src: PC_PDB_2019 0x142a71f70: bDebugCombatTargets. One definition, two functions: its dynamic initializer 0x142a71f70 and its atexit
// destructor 0x142bc5840.
SettingT<INISettingCollection> bDebugCombatTargets("bDebugCombatTargets:Combat", false);
}   // namespace f4m_142a71f70

// @f4 0x142a71fd0
namespace f4m_142a71fd0 {
// src: PC_PDB_2019 0x142a71fd0: bDebugCombatUnreachableLocations. One definition, two functions: its dynamic initializer 0x142a71fd0 and its atexit
// destructor 0x142bc5880.
SettingT<INISettingCollection> bDebugCombatUnreachableLocations("bDebugCombatUnreachableLocations:Combat", false);
}   // namespace f4m_142a71fd0
