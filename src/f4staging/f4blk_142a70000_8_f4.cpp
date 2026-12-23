// src/f4staging/f4blk_142a70000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a78560
namespace f4m_142a78560 {
// src: PC_PDB_2019 0x142a78560: uAmmoCounterFadeTimeMS. One definition, two functions: its dynamic initializer 0x142a78560 and its atexit
// destructor 0x142bc80b0.
SettingT<INISettingCollection> uAmmoCounterFadeTimeMS("uAmmoCounterFadeTimeMS:Interface", 10000u);
}   // namespace f4m_142a78560

// @f4 0x142a789f0
namespace f4m_142a789f0 {
// src: PC_PDB_2019 0x142a789f0: bShowCompass. One definition, two functions: its dynamic initializer 0x142a789f0 and its atexit
// destructor 0x142bc8280.
SettingT<INIPrefSettingCollection> bShowCompass("bShowCompass:Interface", true);
}   // namespace f4m_142a789f0
