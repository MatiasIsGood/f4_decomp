// src/f4staging/f4blk_142bc0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bc94c0
namespace f4m_142bc94c0 {
// src: PC_PDB_2019 0x142a7a7c0: fCompMarkerHeight. One definition, two functions: its dynamic initializer 0x142a7a7c0 and its atexit
// destructor 0x142bc94c0.
SettingT<INISettingCollection> fCompMarkerHeight("fCompMarkerHeight:Interface", 18.0f);
}   // namespace f4m_142bc94c0

// @f4 0x142bc96a0
namespace f4m_142bc96a0 {
// src: PC_PDB_2019 0x142a7acb0: bShowHUDMessages. One definition, two functions: its dynamic initializer 0x142a7acb0 and its atexit
// destructor 0x142bc96a0.
SettingT<INISettingCollection> bShowHUDMessages("bShowHUDMessages:Interface", true);
}   // namespace f4m_142bc96a0
