// src/f4staging/f4blk_142a20000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a2fee0
namespace f4m_142a2fee0 {
// src: PC_PDB_2019 0x142a2fee0: fNPCAttributeHealthMult. One definition, two functions: its dynamic initializer 0x142a2fee0 and its atexit
// destructor 0x142ba1c70.
SettingT<GameSettingCollection> fNPCAttributeHealthMult("fNPCAttributeHealthMult", 0.5f);
}   // namespace f4m_142a2fee0
