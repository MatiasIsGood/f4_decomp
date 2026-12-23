// src/f4staging/f4blk_142a10000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a17da0
namespace f4m_142a17da0 {
// src: PC_PDB_2019 0x142a17da0: fBlockWeaponBase. One definition, two functions: its dynamic initializer 0x142a17da0 and its atexit
// destructor 0x142b93e70.
SettingT<GameSettingCollection> fBlockWeaponBase("fBlockWeaponBase", 0.05f);
}   // namespace f4m_142a17da0
