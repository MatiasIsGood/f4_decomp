// src/f4staging/f4blk_142ad0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ad0290
namespace f4m_142ad0290 {
// src: PC_PDB_2019 0x142ad0290: fBackgroundScreenLight3Z. One definition, two functions: its dynamic initializer 0x142ad0290 and its atexit
// destructor 0x142bf5f80.
SettingT<INISettingCollection> fBackgroundScreenLight3Z("fBackgroundScreenLight3Z:Interface", -96.0f);
}   // namespace f4m_142ad0290
