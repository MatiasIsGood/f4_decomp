// src/f4staging/f4blk_142a70000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a78c80
namespace f4m_142a78c80 {
// src: PC_PDB_2019 0x142a78c80: fCompMarkerY. One definition, two functions: its dynamic initializer 0x142a78c80 and its atexit
// destructor 0x142bc8350.
SettingT<INISettingCollection> fCompMarkerY("fCompMarkerY:Interface", -3.0f);
}   // namespace f4m_142a78c80

// @f4 0x142a78cf0
namespace f4m_142a78cf0 {
// src: PC_PDB_2019 0x142a78cf0: fCompassViewAngleMultiplier. One definition, two functions: its dynamic initializer 0x142a78cf0 and its atexit
// destructor 0x142bc8390.
SettingT<INISettingCollection> fCompassViewAngleMultiplier("fAestheticMaskTuningFactor:Interface", 1.15f);
}   // namespace f4m_142a78cf0

// @f4 0x142a78f50
namespace f4m_142a78f50 {
// src: PC_PDB_2019 0x142a78f50: fDefaultFadePerSecond. One definition, two functions: its dynamic initializer 0x142a78f50 and its atexit
// destructor 0x142bc8460.
SettingT<INISettingCollection> fDefaultFadePerSecond("fDefaultFadePerSecond:Interface", 1000.0f);
}   // namespace f4m_142a78f50
