// src/f4staging/f4blk_1429c0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429c0d60
namespace f4m_1429c0d60 {
// src: PC_PDB_2019 0x1429c0d60: fDefaultVATSDescriptorThreshold. One definition, two functions: its dynamic initializer 0x1429c0d60 and its atexit
// destructor 0x142b62660.
SettingT<INISettingCollection> fDefaultVATSDescriptorThreshold("fDefaultVATSDescriptorThreshold:Audio", 0.3f);
}   // namespace f4m_1429c0d60

// @f4 0x1429c0f80
namespace f4m_1429c0f80 {
// src: PC_PDB_2019 0x1429c0f80: fDefaultSplineColorB. One definition, two functions: its dynamic initializer 0x1429c0f80 and its atexit
// destructor 0x142b62830.
SettingT<INISettingCollection> fDefaultSplineColorB("fDefaultSplineColorB:General", 0.1f);
}   // namespace f4m_1429c0f80

// @f4 0x1429c0ff0
namespace f4m_1429c0ff0 {
// src: PC_PDB_2019 0x1429c0ff0: fDefaultSplineColorG. One definition, two functions: its dynamic initializer 0x1429c0ff0 and its atexit
// destructor 0x142b62870.
SettingT<INISettingCollection> fDefaultSplineColorG("fDefaultSplineColorG:General", 0.1f);
}   // namespace f4m_1429c0ff0
