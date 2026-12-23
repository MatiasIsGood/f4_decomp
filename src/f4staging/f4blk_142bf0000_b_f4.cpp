// src/f4staging/f4blk_142bf0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bfbf70
namespace f4m_142bfbf70 {
// src: PC_PDB_2019 0x142adfa90: sHkxDBNameContextPrefixS. One definition, two functions: its dynamic initializer 0x142adfa90 and its atexit
// destructor 0x142bfbf70.
SettingT<INISettingCollection> sHkxDBNameContextPrefixS("sHkxDBNameContextPrefix:Animation", "meshes\\");
}   // namespace f4m_142bfbf70
