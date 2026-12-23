// src/f4staging/f4blk_142a60000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6b050
namespace f4m_142a6b050 {
// src: PC_PDB_2019 0x142a6b050: bEnableStoryManagerLogging. One definition, two functions: its dynamic initializer 0x142a6b050 and its atexit
// destructor 0x142bc1fd0.
SettingT<INIPrefSettingCollection> bEnableStoryManagerLogging("bEnableStoryManagerLogging:General", false);
}   // namespace f4m_142a6b050

// @f4 0x142a6b130
namespace f4m_142a6b130 {
// src: PC_PDB_2019 0x142a6b130: iStoryManagerLoggingEvent. One definition, two functions: its dynamic initializer 0x142a6b130 and its atexit
// destructor 0x142bc2010.
SettingT<INIPrefSettingCollection> iStoryManagerLoggingEvent("iStoryManagerLoggingEvent:General", -1);
}   // namespace f4m_142a6b130
