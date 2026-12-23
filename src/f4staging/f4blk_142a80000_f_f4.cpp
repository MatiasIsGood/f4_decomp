// src/f4staging/f4blk_142a80000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8fab0
namespace f4m_142a8fab0 {
// src: PC_PDB_2019 0x142a8fab0: uAmmoWeightPrecision. One definition, two functions: its dynamic initializer 0x142a8fab0 and its atexit
// destructor 0x142bd2ab0.
SettingT<INISettingCollection> uAmmoWeightPrecision("uAmmoWeightPrecision:Interface", 3u);
}   // namespace f4m_142a8fab0

// @f4 0x142a8fe50
namespace f4m_142a8fe50 {
// src: PC_PDB_2019 0x142a8fe50: bPipboyDisableFX. One definition, two functions: its dynamic initializer 0x142a8fe50 and its atexit
// destructor 0x142bd2c20.
SettingT<INISettingCollection> bPipboyDisableFX("bPipboyDisableFX:Pipboy", false);
}   // namespace f4m_142a8fe50
