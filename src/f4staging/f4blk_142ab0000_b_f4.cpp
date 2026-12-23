// src/f4staging/f4blk_142ab0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142abb0e0
namespace f4m_142abb0e0 {
// src: PC_PDB_2019 0x142abb0e0: bDebugCombatThreats. One definition, two functions: its dynamic initializer 0x142abb0e0 and its atexit
// destructor 0x142beafb0.
SettingT<INISettingCollection> bDebugCombatThreats("bDebugCombatThreats:Combat", false);
}   // namespace f4m_142abb0e0

// @f4 0x142abb430
namespace f4m_142abb430 {
// src: PC_PDB_2019 0x142abb430: bDebugCombatLOS. One definition, two functions: its dynamic initializer 0x142abb430 and its atexit
// destructor 0x142beb0f0.
SettingT<INISettingCollection> bDebugCombatLOS("bDebugCombatLOS:Combat", false);
}   // namespace f4m_142abb430

// @f4 0x142abb490
namespace f4m_142abb490 {
// src: PC_PDB_2019 0x142abb490: bDebugCombatProjectileLOS. One definition, two functions: its dynamic initializer 0x142abb490 and its atexit
// destructor 0x142beb130.
SettingT<INISettingCollection> bDebugCombatProjectileLOS("bDebugCombatProjectileLOS:Combat", false);
}   // namespace f4m_142abb490

// @f4 0x142abb4f0
namespace f4m_142abb4f0 {
// src: PC_PDB_2019 0x142abb4f0: bDebugCombatTextColorDark. One definition, two functions: its dynamic initializer 0x142abb4f0 and its atexit
// destructor 0x142beb170.
SettingT<INISettingCollection> bDebugCombatTextColorDark("bDebugCombatTextColorDark:Combat", false);
}   // namespace f4m_142abb4f0

// @f4 0x142abb570
namespace f4m_142abb570 {
// src: PC_PDB_2019 0x142abb570: fDebugCombatProjectileLOSTime. One definition, two functions: its dynamic initializer 0x142abb570 and its atexit
// destructor 0x142beb1b0.
SettingT<INISettingCollection> fDebugCombatProjectileLOSTime("fDebugCombatProjectileLOSTime:Combat", 5.0f);
}   // namespace f4m_142abb570

// @f4 0x142abb700
namespace f4m_142abb700 {
// src: PC_PDB_2019 0x142abb700: fMountedAttackRangeMultiplier. One definition, two functions: its dynamic initializer 0x142abb700 and its atexit
// destructor 0x142beb270.
SettingT<INISettingCollection> fMountedAttackRangeMultiplier("fMountedAttackRangeMultiplier:Combat", 1.1f);
}   // namespace f4m_142abb700
