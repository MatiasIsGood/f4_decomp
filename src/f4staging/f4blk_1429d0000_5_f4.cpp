// src/f4staging/f4blk_1429d0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429d5b00
namespace f4m_1429d5b00 {
// src: PC_PDB_2019 0x1429d5b00: iDaysToRespawnVendor. One definition, two functions: its dynamic initializer 0x1429d5b00 and its atexit
// destructor 0x142b6e310.
SettingT<GameSettingCollection> iDaysToRespawnVendor("iDaysToRespawnVendor", 1);
}   // namespace f4m_1429d5b00
