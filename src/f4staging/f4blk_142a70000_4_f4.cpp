// src/f4staging/f4blk_142a70000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a74c40
namespace f4m_142a74c40 {
// src: PC_PDB_2019 0x142a74c40: bUseFuzzyPicking. One definition, two functions: its dynamic initializer 0x142a74c40 and its atexit
// destructor 0x142bc68f0.
SettingT<INISettingCollection> bUseFuzzyPicking("bUseFuzzyPicking:Interface", true);
}   // namespace f4m_142a74c40

// @f4 0x142a74ef0
namespace f4m_142a74ef0 {
// src: PC_PDB_2019 0x142a74ef0: fLargeActivatePickLength_G. One definition, two functions: its dynamic initializer 0x142a74ef0 and its atexit
// destructor 0x142bc6a70.
SettingT<INISettingCollection> fLargeActivatePickLength_G("fLargeActivatePickLength_G:Interface", 500.0f);
}   // namespace f4m_142a74ef0
