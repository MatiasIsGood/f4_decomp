// src/f4staging/f4blk_1429b0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429bad30
namespace f4m_1429bad30 {
// src: PC_PDB_2019 0x1429bad30: bWorkshopEnableGridBasedSnapping. One definition, two functions: its dynamic initializer 0x1429bad30 and its atexit
// destructor 0x142b5f430.
SettingT<INISettingCollection> bWorkshopEnableGridBasedSnapping("bWorkshopEnableGridBasedSnapping:Workshop", false);
}   // namespace f4m_1429bad30

// @f4 0x1429badf0
namespace f4m_1429badf0 {
// src: PC_PDB_2019 0x1429badf0: bWorkshopItemCastSphere. One definition, two functions: its dynamic initializer 0x1429badf0 and its atexit
// destructor 0x142b5f4b0.
SettingT<INISettingCollection> bWorkshopItemCastSphere("bWorkshopItemCastSphere:Workshop", false);
}   // namespace f4m_1429badf0
