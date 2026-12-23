// src/f4staging/f4blk_1429a0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429adef0
namespace f4m_1429adef0 {
// src: PC_PDB_2019 0x1429adef0: fSprayDecalsDistance. One definition, two functions: its dynamic initializer 0x1429adef0 and its atexit
// destructor 0x142b58d00.
SettingT<GameSettingCollection> fSprayDecalsDistance("fSprayDecalsDistance", 64.0f);
}   // namespace f4m_1429adef0

// @f4 0x1429adfd0
namespace f4m_1429adfd0 {
// src: PC_PDB_2019 0x1429adfd0: iSprayDecalsDebug. One definition, two functions: its dynamic initializer 0x1429adfd0 and its atexit
// destructor 0x142b58d80.
SettingT<GameSettingCollection> iSprayDecalsDebug("iSprayDecalsDebug", 0);
}   // namespace f4m_1429adfd0
