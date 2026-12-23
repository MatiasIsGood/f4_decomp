// src/f4staging/f4blk_142a80000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a88610
namespace f4m_142a88610 {
// src: PC_PDB_2019 0x142a88610: iPipboyColorB. One definition, two functions: its dynamic initializer 0x142a88610 and its atexit
// destructor 0x142bcf290.
SettingT<INISettingCollection> iPipboyColorB("iPipboyColorB", 23);
}   // namespace f4m_142a88610

// @f4 0x142a88670
namespace f4m_142a88670 {
// src: PC_PDB_2019 0x142a88670: iPipboyColorG. One definition, two functions: its dynamic initializer 0x142a88670 and its atexit
// destructor 0x142bcf2d0.
SettingT<INISettingCollection> iPipboyColorG("iPipboyColorG", 255);
}   // namespace f4m_142a88670

// @f4 0x142a886d0
namespace f4m_142a886d0 {
// src: PC_PDB_2019 0x142a886d0: iPipboyColorR. One definition, two functions: its dynamic initializer 0x142a886d0 and its atexit
// destructor 0x142bcf310.
SettingT<INISettingCollection> iPipboyColorR("iPipboyColorR", 20);
}   // namespace f4m_142a886d0
