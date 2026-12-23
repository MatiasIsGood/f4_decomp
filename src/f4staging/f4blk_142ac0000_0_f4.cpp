// src/f4staging/f4blk_142ac0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac0440
namespace f4m_142ac0440 {
// src: PC_PDB_2019 0x142ac0440: bCombatPathSmoothing. One definition, two functions: its dynamic initializer 0x142ac0440 and its atexit
// destructor 0x142bed8d0.
SettingT<INISettingCollection> bCombatPathSmoothing("bCombatPathSmoothing:Combat", true);
}   // namespace f4m_142ac0440

// @f4 0x142ac0da0
namespace f4m_142ac0da0 {
// src: PC_PDB_2019 0x142ac0da0: bCombatPathSprinting. One definition, two functions: its dynamic initializer 0x142ac0da0 and its atexit
// destructor 0x142bedbc0.
SettingT<INISettingCollection> bCombatPathSprinting("bCombatPathSprinting:Combat", true);
}   // namespace f4m_142ac0da0
