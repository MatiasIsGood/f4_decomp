// src/f4staging/f4blk_142a70000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a72030
namespace f4m_142a72030 {
// src: PC_PDB_2019 0x142a72030: bDebugCombatViewLocations. One definition, two functions: its dynamic initializer 0x142a72030 and its atexit
// destructor 0x142bc58c0.
SettingT<INISettingCollection> bDebugCombatViewLocations("bDebugCombatViewLocations:Combat", false);
}   // namespace f4m_142a72030

// @f4 0x142a72950
namespace f4m_142a72950 {
// src: PC_PDB_2019 0x142a72950: bDebugCombatPositionReservations. One definition, two functions: its dynamic initializer 0x142a72950 and its atexit
// destructor 0x142bc5bc0.
SettingT<INISettingCollection> bDebugCombatPositionReservations("bDebugCombatPositionReservations:Combat", false);
}   // namespace f4m_142a72950
