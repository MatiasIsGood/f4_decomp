// src/f4staging/f4blk_142a80000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8c050
namespace f4m_142a8c050 {
// src: PC_PDB_2019 0x142a8c050: uPlayVideoDelay. One definition, two functions: its dynamic initializer 0x142a8c050 and its atexit
// destructor 0x142bd0d20.
SettingT<INISettingCollection> uPlayVideoDelay("uInstallMenuPlayVideoDelay:General", 30u);
}   // namespace f4m_142a8c050
