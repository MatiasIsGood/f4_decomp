// src/f4staging/f4blk_1429e0000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429e18a0
namespace f4m_1429e18a0 {
// src: PC_PDB_2019 0x1429e18a0: fCommandRequestPickDistance. One definition, two functions: its dynamic initializer 0x1429e18a0 and its atexit
// destructor 0x142b74cd0.
SettingT<GameSettingCollection> fCommandRequestPickDistance("fCommandRequestPickDistance", 2000.0f);
}   // namespace f4m_1429e18a0

// @f4 0x1429e1b40
namespace f4m_1429e1b40 {
// src: PC_PDB_2019 0x1429e1b40: fCrimeRegardMult. One definition, two functions: its dynamic initializer 0x1429e1b40 and its atexit
// destructor 0x142b74e50.
SettingT<GameSettingCollection> fCrimeRegardMult("fCrimeRegardMult", 0.25f);
}   // namespace f4m_1429e1b40
