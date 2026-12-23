// src/f4staging/f4blk_1429a0000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429adf60
namespace f4m_1429adf60 {
// src: PC_PDB_2019 0x1429adf60: fSprayDecalsGravity. One definition, two functions: its dynamic initializer 0x1429adf60 and its atexit
// destructor 0x142b58d40.
SettingT<GameSettingCollection> fSprayDecalsGravity("fSprayDecalsGravity", 128.0f);
}   // namespace f4m_1429adf60
