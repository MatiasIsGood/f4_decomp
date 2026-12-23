// src/f4staging/f4blk_142ab0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab8b40
namespace f4m_142ab8b40 {
// src: PC_PDB_2019 0x142ab8b40: bDebugCombatDialogue. One definition, two functions: its dynamic initializer 0x142ab8b40 and its atexit
// destructor 0x142bea3d0.
SettingT<INISettingCollection> bDebugCombatDialogue("bDebugCombatDialogue:Combat", false);
}   // namespace f4m_142ab8b40

// @f4 0x142ab8ba0
namespace f4m_142ab8ba0 {
// src: PC_PDB_2019 0x142ab8ba0: bDisableCombatDialogue. One definition, two functions: its dynamic initializer 0x142ab8ba0 and its atexit
// destructor 0x142bea410.
SettingT<INISettingCollection> bDisableCombatDialogue("bDisableCombatDialogue:Combat", false);
}   // namespace f4m_142ab8ba0
