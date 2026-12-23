// src/f4staging/f4blk_142ab0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab4f00
namespace f4m_142ab4f00 {
// src: PC_PDB_2019 0x142ab4f00: iExplosionDebug. One definition, two functions: its dynamic initializer 0x142ab4f00 and its atexit
// destructor 0x142be86a0.
SettingT<GameSettingCollection> iExplosionDebug("iExplosionDebug", 0);
}   // namespace f4m_142ab4f00
