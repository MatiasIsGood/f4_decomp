// src/f4staging/f4blk_142ab0000_5_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab5470
namespace f4m_142ab5470 {
// src: PC_PDB_2019 0x142ab5470: bHazardDebug. One definition, two functions: its dynamic initializer 0x142ab5470 and its atexit
// destructor 0x142be8950.
SettingT<INISettingCollection> bHazardDebug("bHazardDebug:Combat", false);
}   // namespace f4m_142ab5470

// @f4 0x142ab5e80
namespace f4m_142ab5e80 {
// src: PC_PDB_2019 0x142ab5e80: bProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5e80 and its atexit
// destructor 0x142be8ed0.
SettingT<INISettingCollection> bProjectileDebug("bProjectileDebug:Combat", false);
}   // namespace f4m_142ab5e80

// @f4 0x142ab5ee0
namespace f4m_142ab5ee0 {
// src: PC_PDB_2019 0x142ab5ee0: bVATSProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5ee0 and its atexit
// destructor 0x142be8f10.
SettingT<INISettingCollection> bVATSProjectileDebug("bVATSProjectileDebug:Combat", false);
}   // namespace f4m_142ab5ee0
