// src/f4staging/f4blk_142ad0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ad1420
namespace f4m_142ad1420 {
// src: PC_PDB_2019 0x142ad1420: uUISaveBatchLoadInterval. One definition, two functions: its dynamic initializer 0x142ad1420 and its atexit
// destructor 0x142bf68f0.
SettingT<INISettingCollection> uUISaveBatchLoadInterval("uUISaveBatchLoadInterval:Menu", 125u);
}   // namespace f4m_142ad1420
