// src/f4staging/f4blk_142b50000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b5f430
namespace f4m_142b5f430 {
// src: PC_PDB_2019 0x1429bad30: bWorkshopEnableGridBasedSnapping. One definition, two functions: its dynamic initializer 0x1429bad30 and its atexit
// destructor 0x142b5f430.
SettingT<INISettingCollection> bWorkshopEnableGridBasedSnapping("bWorkshopEnableGridBasedSnapping:Workshop", false);
}   // namespace f4m_142b5f430

// @f4 0x142b5f4b0
namespace f4m_142b5f4b0 {
// src: PC_PDB_2019 0x1429badf0: bWorkshopItemCastSphere. One definition, two functions: its dynamic initializer 0x1429badf0 and its atexit
// destructor 0x142b5f4b0.
SettingT<INISettingCollection> bWorkshopItemCastSphere("bWorkshopItemCastSphere:Workshop", false);
}   // namespace f4m_142b5f4b0

// @f4 0x142b5fef0
namespace f4m_142b5fef0 {
// src: PC_PDB_2019 0x1429bbf00: fWorkshopSnapIntersectAdjust. One definition, two functions: its dynamic initializer 0x1429bbf00 and its atexit
// destructor 0x142b5fef0.
SettingT<INISettingCollection> fWorkshopSnapIntersectAdjust("fWorkshopSnapIntersectAdjust:Workshop", 8.0f);
}   // namespace f4m_142b5fef0

// @f4 0x142b5ffb0
namespace f4m_142b5ffb0 {
// src: PC_PDB_2019 0x1429bc050: fWorkshopSplineMaxSlack. One definition, two functions: its dynamic initializer 0x1429bc050 and its atexit
// destructor 0x142b5ffb0.
SettingT<INISettingCollection> fWorkshopSplineMaxSlack("fWorkshopSplineMaxSlack:Workshop", 0.15f);
}   // namespace f4m_142b5ffb0

// @f4 0x142b5fff0
namespace f4m_142b5fff0 {
// src: PC_PDB_2019 0x1429bc0c0: fWorkshopSplineMinSlack. One definition, two functions: its dynamic initializer 0x1429bc0c0 and its atexit
// destructor 0x142b5fff0.
SettingT<INISettingCollection> fWorkshopSplineMinSlack("fWorkshopSplineMinSlack:Workshop", 0.05f);
}   // namespace f4m_142b5fff0
