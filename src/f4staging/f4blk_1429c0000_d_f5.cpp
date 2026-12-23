// src/f4staging/f4blk_1429c0000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429cde60
namespace f4m_1429cde60 {
// src: PC_PDB_2019 0x1429cde60: fPrimitiveAlphaSoundEmitter. One definition, two functions: its dynamic initializer 0x1429cde60 and its atexit
// destructor 0x142b6a1e0.
SettingT<INISettingCollection> fPrimitiveAlphaSoundEmitter("fPrimitiveAlphaSoundEmitter:Graphics", 1.0f);
}   // namespace f4m_1429cde60
