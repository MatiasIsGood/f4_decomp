// src/f4staging/f4blk_142a80000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a86380
namespace f4m_142a86380 {
// src: PC_PDB_2019 0x142a86380: fEULATimeOutSeconds. One definition, two functions: its dynamic initializer 0x142a86380 and its atexit
// destructor 0x142bcdfb0.
SettingT<INISettingCollection> fEULATimeOutSeconds("fEULATimeOutSeconds:Bethesda.net", 30.0f);
}   // namespace f4m_142a86380

// @f4 0x142a863f0
namespace f4m_142a863f0 {
// src: PC_PDB_2019 0x142a863f0: fModLimitVisibilityThreshold. One definition, two functions: its dynamic initializer 0x142a863f0 and its atexit
// destructor 0x142bcdff0.
SettingT<INISettingCollection> fModLimitVisibilityThreshold("fModLimitVisibilityThreshold:Bethesda.net", 0.85f);
}   // namespace f4m_142a863f0

// @f4 0x142a86aa0
namespace f4m_142a86aa0 {
// src: PC_PDB_2019 0x142a86aa0: fLoadGameFadeSecs. One definition, two functions: its dynamic initializer 0x142a86aa0 and its atexit
// destructor 0x142bce4f0.
SettingT<INISettingCollection> fLoadGameFadeSecs("fLoadGameFadeSecs:General", 1.0f);
}   // namespace f4m_142a86aa0
