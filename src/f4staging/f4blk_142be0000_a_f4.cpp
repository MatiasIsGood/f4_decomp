// src/f4staging/f4blk_142be0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bea3d0
namespace f4m_142bea3d0 {
// src: PC_PDB_2019 0x142ab8b40: bDebugCombatDialogue. One definition, two functions: its dynamic initializer 0x142ab8b40 and its atexit
// destructor 0x142bea3d0.
SettingT<INISettingCollection> bDebugCombatDialogue("bDebugCombatDialogue:Combat", false);
}   // namespace f4m_142bea3d0

// @f4 0x142bea410
namespace f4m_142bea410 {
// src: PC_PDB_2019 0x142ab8ba0: bDisableCombatDialogue. One definition, two functions: its dynamic initializer 0x142ab8ba0 and its atexit
// destructor 0x142bea410.
SettingT<INISettingCollection> bDisableCombatDialogue("bDisableCombatDialogue:Combat", false);
}   // namespace f4m_142bea410

// @f4 0x142beab90
namespace f4m_142beab90 {
// src: PC_PDB_2019 0x142aba580: bDebugCombat. One definition, two functions: its dynamic initializer 0x142aba580 and its atexit
// destructor 0x142beab90.
SettingT<INISettingCollection> bDebugCombat("bDebugCombat:Combat", false);
}   // namespace f4m_142beab90

// @f4 0x142beabd0
namespace f4m_142beabd0 {
// src: PC_PDB_2019 0x142aba5e0: bDebugCombatThreading. One definition, two functions: its dynamic initializer 0x142aba5e0 and its atexit
// destructor 0x142beabd0.
SettingT<INISettingCollection> bDebugCombatThreading("bDebugCombatThreading:Combat", false);
}   // namespace f4m_142beabd0

// @f4 0x142bead80
namespace f4m_142bead80 {
// src: PC_PDB_2019 0x142abab80: bDebugCombatTargetLocations. One definition, two functions: its dynamic initializer 0x142abab80 and its atexit
// destructor 0x142bead80.
SettingT<INISettingCollection> bDebugCombatTargetLocations("bDebugCombatTargetLocations:Combat", false);
}   // namespace f4m_142bead80

// @f4 0x142beae80
namespace f4m_142beae80 {
// src: PC_PDB_2019 0x142abae40: bEncounterZoneTargetRestrict. One definition, two functions: its dynamic initializer 0x142abae40 and its atexit
// destructor 0x142beae80.
SettingT<INISettingCollection> bEncounterZoneTargetRestrict("bEncounterZoneTargetRestrict:Combat", true);
}   // namespace f4m_142beae80

// @f4 0x142beafb0
namespace f4m_142beafb0 {
// src: PC_PDB_2019 0x142abb0e0: bDebugCombatThreats. One definition, two functions: its dynamic initializer 0x142abb0e0 and its atexit
// destructor 0x142beafb0.
SettingT<INISettingCollection> bDebugCombatThreats("bDebugCombatThreats:Combat", false);
}   // namespace f4m_142beafb0
