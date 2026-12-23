// src/f4staging/f4blk_1429b0000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b8d60
namespace f4m_1429b8d60 {
// src: PC_PDB_2019 0x1429b8d60: fVatsEffectBurstIntensity. One definition, two functions: its dynamic initializer 0x1429b8d60 and its atexit
// destructor 0x142b5e5c0.
SettingT<INISettingCollection> fVatsEffectBurstIntensity("fVatsEffectBurstIntensity:VATS", 1.5f);
}   // namespace f4m_1429b8d60
