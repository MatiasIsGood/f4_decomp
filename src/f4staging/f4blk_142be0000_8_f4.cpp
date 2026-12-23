// src/f4staging/f4blk_142be0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142be86a0
namespace f4m_142be86a0 {
// src: PC_PDB_2019 0x142ab4f00: iExplosionDebug. One definition, two functions: its dynamic initializer 0x142ab4f00 and its atexit
// destructor 0x142be86a0.
SettingT<GameSettingCollection> iExplosionDebug("iExplosionDebug", 0);
}   // namespace f4m_142be86a0

// @f4 0x142be8950
namespace f4m_142be8950 {
// src: PC_PDB_2019 0x142ab5470: bHazardDebug. One definition, two functions: its dynamic initializer 0x142ab5470 and its atexit
// destructor 0x142be8950.
SettingT<INISettingCollection> bHazardDebug("bHazardDebug:Combat", false);
}   // namespace f4m_142be8950

// @f4 0x142be8ed0
namespace f4m_142be8ed0 {
// src: PC_PDB_2019 0x142ab5e80: bProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5e80 and its atexit
// destructor 0x142be8ed0.
SettingT<INISettingCollection> bProjectileDebug("bProjectileDebug:Combat", false);
}   // namespace f4m_142be8ed0

// @f4 0x142be8f10
namespace f4m_142be8f10 {
// src: PC_PDB_2019 0x142ab5ee0: bVATSProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5ee0 and its atexit
// destructor 0x142be8f10.
SettingT<INISettingCollection> bVATSProjectileDebug("bVATSProjectileDebug:Combat", false);
}   // namespace f4m_142be8f10
