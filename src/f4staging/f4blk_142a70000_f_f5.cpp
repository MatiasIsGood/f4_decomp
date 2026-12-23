// src/f4staging/f4blk_142a70000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a7fe40
namespace f4m_142a7fe40 {
// src: PC_PDB_2019 0x142a7fe40: fQuestFadePerSecond. One definition, two functions: its dynamic initializer 0x142a7fe40 and its atexit
// destructor 0x142bca3c0.
SettingT<INISettingCollection> fQuestFadePerSecond("fQuestFadePerSecond:Interface", 150.0f);
}   // namespace f4m_142a7fe40

// @f4 0x142a7feb0
namespace f4m_142a7feb0 {
// src: PC_PDB_2019 0x142a7feb0: fXPAnimSpeed. One definition, two functions: its dynamic initializer 0x142a7feb0 and its atexit
// destructor 0x142bca400.
SettingT<INISettingCollection> fXPAnimSpeed("fXPAnimSpeed:Interface", 0.0025f);
}   // namespace f4m_142a7feb0
