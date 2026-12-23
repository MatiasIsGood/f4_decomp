// src/f4staging/f4blk_142ab0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab2350
namespace f4m_142ab2350 {
// src: PC_PDB_2019 0x142ab2350: bDebugSpectatorThreats. One definition, two functions: its dynamic initializer 0x142ab2350 and its atexit
// destructor 0x142be6a50.
SettingT<INISettingCollection> bDebugSpectatorThreats("bDebugSpectatorThreats:General", false);
}   // namespace f4m_142ab2350
