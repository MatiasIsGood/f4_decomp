// src/f4staging/f4blk_1429a0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429a2920
namespace f4m_1429a2920 {
// src: PC_PDB_2019 0x1429a2920: bRenamePropertiesOnMaterialSwap. One definition, two functions: its dynamic initializer 0x1429a2920 and its atexit
// destructor 0x142b52890.
SettingT<INISettingCollection> bRenamePropertiesOnMaterialSwap("bRenamePropertiesOnMaterialSwap:General", false);
}   // namespace f4m_1429a2920
