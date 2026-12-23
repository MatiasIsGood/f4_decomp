// src/f4staging/f4blk_142ab0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aba580
namespace f4m_142aba580 {
// src: PC_PDB_2019 0x142aba580: bDebugCombat. One definition, two functions: its dynamic initializer 0x142aba580 and its atexit
// destructor 0x142beab90.
SettingT<INISettingCollection> bDebugCombat("bDebugCombat:Combat", false);
}   // namespace f4m_142aba580

// @f4 0x142aba5e0
namespace f4m_142aba5e0 {
// src: PC_PDB_2019 0x142aba5e0: bDebugCombatThreading. One definition, two functions: its dynamic initializer 0x142aba5e0 and its atexit
// destructor 0x142beabd0.
SettingT<INISettingCollection> bDebugCombatThreading("bDebugCombatThreading:Combat", false);
}   // namespace f4m_142aba5e0

// @f4 0x142abab80
namespace f4m_142abab80 {
// src: PC_PDB_2019 0x142abab80: bDebugCombatTargetLocations. One definition, two functions: its dynamic initializer 0x142abab80 and its atexit
// destructor 0x142bead80.
SettingT<INISettingCollection> bDebugCombatTargetLocations("bDebugCombatTargetLocations:Combat", false);
}   // namespace f4m_142abab80

// @f4 0x142abae40
namespace f4m_142abae40 {
// src: PC_PDB_2019 0x142abae40: bEncounterZoneTargetRestrict. One definition, two functions: its dynamic initializer 0x142abae40 and its atexit
// destructor 0x142beae80.
SettingT<INISettingCollection> bEncounterZoneTargetRestrict("bEncounterZoneTargetRestrict:Combat", true);
}   // namespace f4m_142abae40
