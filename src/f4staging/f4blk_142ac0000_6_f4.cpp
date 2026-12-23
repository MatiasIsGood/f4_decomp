// src/f4staging/f4blk_142ac0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac6840
namespace f4m_142ac6840 {
// src: PC_PDB_2019 0x142ac6840: fBookMenuLightDimmerVal. One definition, two functions: its dynamic initializer 0x142ac6840 and its atexit
// destructor 0x142bf05f0.
SettingT<INISettingCollection> fBookMenuLightDimmerVal("fBookMenuLightDimmerVal:Interface", 1.33f);
}   // namespace f4m_142ac6840

// @f4 0x142ac6c30
namespace f4m_142ac6c30 {
// src: PC_PDB_2019 0x142ac6c30: fBookPosWidthPercentage. One definition, two functions: its dynamic initializer 0x142ac6c30 and its atexit
// destructor 0x142bf0830.
SettingT<INISettingCollection> fBookPosWidthPercentage("fBookPosWidthPercentage:Interface", 0.5f);
}   // namespace f4m_142ac6c30
