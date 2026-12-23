// src/f4staging/f4blk_142ab0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab71d0
namespace f4m_142ab71d0 {
// src: PC_PDB_2019 0x142ab71d0: fVatsLightColorB. One definition, two functions: its dynamic initializer 0x142ab71d0 and its atexit
// destructor 0x142be9a40.
SettingT<INISettingCollection> fVatsLightColorB("fVatsLightColorB:VATS", 0.7f);
}   // namespace f4m_142ab71d0

// @f4 0x142ab7240
namespace f4m_142ab7240 {
// src: PC_PDB_2019 0x142ab7240: fVatsLightColorG. One definition, two functions: its dynamic initializer 0x142ab7240 and its atexit
// destructor 0x142be9a80.
SettingT<INISettingCollection> fVatsLightColorG("fVatsLightColorG:VATS", 0.7f);
}   // namespace f4m_142ab7240

// @f4 0x142ab7c70
namespace f4m_142ab7c70 {
// src: PC_PDB_2019 0x142ab7c70: bDebugCombatCoverReservations. One definition, two functions: its dynamic initializer 0x142ab7c70 and its atexit
// destructor 0x142be9ff0.
SettingT<INISettingCollection> bDebugCombatCoverReservations("bDebugCombatCoverReservations:Combat", false);
}   // namespace f4m_142ab7c70
