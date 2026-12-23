// src/f4staging/f4blk_1429c0000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429c2370
namespace f4m_1429c2370 {
// src: PC_PDB_2019 0x1429c2370: fArrowWobbleAmplitude. One definition, two functions: its dynamic initializer 0x1429c2370 and its atexit
// destructor 0x142b634a0.
SettingT<GameSettingCollection> fArrowWobbleAmplitude("fArrowWobbleAmplitude", 0.1f);
}   // namespace f4m_1429c2370
