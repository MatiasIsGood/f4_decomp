// src/f4staging/f4blk_1429b0000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429bc2f0
namespace f4m_1429bc2f0 {
// src: PC_PDB_2019 0x1429bc2f0: fWorkshopWireMaxLength. One definition, two functions: its dynamic initializer 0x1429bc2f0 and its atexit
// destructor 0x142b60130.
SettingT<GameSettingCollection> fWorkshopWireMaxLength("fWorkshopWireMaxLength", 1100.0f);
}   // namespace f4m_1429bc2f0
