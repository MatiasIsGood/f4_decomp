// src/f4staging/f4blk_1429a0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429a0d90
namespace f4m_1429a0d90 {
// src: PC_PDB_2019 0x1429a0d90: bUseNavmeshRaycastRange. One definition, two functions: its dynamic initializer 0x1429a0d90 and its atexit
// destructor 0x142b51dc0.
SettingT<INISettingCollection> bUseNavmeshRaycastRange("bUseNavmeshRaycastRange:Pathfinding", true);
}   // namespace f4m_1429a0d90
