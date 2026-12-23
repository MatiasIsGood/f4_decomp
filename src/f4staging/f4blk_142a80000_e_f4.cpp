// src/f4staging/f4blk_142a80000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8e410
namespace f4m_142a8e410 {
// src: PC_PDB_2019 0x142a8e410: iWorkshopMenuBuildRequirementsFormat. One definition, two functions: its dynamic initializer 0x142a8e410 and its atexit
// destructor 0x142bd2230.
SettingT<INISettingCollection> iWorkshopMenuBuildRequirementsFormat("iWorkshopMenuBuildRequirementsFormat:Workshop", 0);
}   // namespace f4m_142a8e410
