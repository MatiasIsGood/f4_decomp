// src/f4staging/f4blk_142b20000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b242e0
namespace f4m_142b242e0 {
// src: PC_PDB_2019 0x142b242e0: bScaleformLargeCacheModeAllowed. One definition, two functions: its dynamic initializer 0x142b242e0 and its atexit
// destructor 0x142c01790.
SettingT<INISettingCollection> bScaleformLargeCacheModeAllowed("bScaleformLargeCacheModeAllowed:Interface", true);
}   // namespace f4m_142b242e0

// @f4 0x142b24340
namespace f4m_142b24340 {
// src: PC_PDB_2019 0x142b24340: bWriteTranslationFile. One definition, two functions: its dynamic initializer 0x142b24340 and its atexit
// destructor 0x142c017d0.
SettingT<INISettingCollection> bWriteTranslationFile("bWriteTranslationFile:Interface", false);
}   // namespace f4m_142b24340
