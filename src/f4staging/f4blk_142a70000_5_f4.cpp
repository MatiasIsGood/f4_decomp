// src/f4staging/f4blk_142a70000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a75160
namespace f4m_142a75160 {
// src: PC_PDB_2019 0x142a75160: iMaxViewCasterPicksFuzzy. One definition, two functions: its dynamic initializer 0x142a75160 and its atexit
// destructor 0x142bc6b70.
SettingT<INISettingCollection> iMaxViewCasterPicksFuzzy("iMaxViewCasterPicksFuzzy:Interface", 5);
}   // namespace f4m_142a75160

// @f4 0x142a751c0
namespace f4m_142a751c0 {
// src: PC_PDB_2019 0x142a751c0: iMaxViewCasterPicksGamebryo. One definition, two functions: its dynamic initializer 0x142a751c0 and its atexit
// destructor 0x142bc6bb0.
SettingT<INISettingCollection> iMaxViewCasterPicksGamebryo("iMaxViewCasterPicksGamebryo:Interface", 10);
}   // namespace f4m_142a751c0

// @f4 0x142a75220
namespace f4m_142a75220 {
// src: PC_PDB_2019 0x142a75220: iMaxViewCasterPicksHavok. One definition, two functions: its dynamic initializer 0x142a75220 and its atexit
// destructor 0x142bc6bf0.
SettingT<INISettingCollection> iMaxViewCasterPicksHavok("iMaxViewCasterPicksHavok:Interface", 10);
}   // namespace f4m_142a75220
