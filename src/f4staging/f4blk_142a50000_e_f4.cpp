// src/f4staging/f4blk_142a50000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a5ed80
namespace f4m_142a5ed80 {
// src: PC_PDB_2019 0x142a5ed80: bSandboxPathFailedDebug. One definition, two functions: its dynamic initializer 0x142a5ed80 and its atexit
// destructor 0x142bbb790.
SettingT<INISettingCollection> bSandboxPathFailedDebug("bSandboxPathFailedDebug:AI", false);
}   // namespace f4m_142a5ed80

// @f4 0x142a5ede0
namespace f4m_142a5ede0 {
// src: PC_PDB_2019 0x142a5ede0: bSandboxSmoothPathDebug. One definition, two functions: its dynamic initializer 0x142a5ede0 and its atexit
// destructor 0x142bbb7d0.
SettingT<INISettingCollection> bSandboxSmoothPathDebug("bSandboxSmoothPathDebug:AI", false);
}   // namespace f4m_142a5ede0

// @f4 0x142a5ee40
namespace f4m_142a5ee40 {
// src: PC_PDB_2019 0x142a5ee40: bSandboxStandingEnterDebug. One definition, two functions: its dynamic initializer 0x142a5ee40 and its atexit
// destructor 0x142bbb810.
SettingT<INISettingCollection> bSandboxStandingEnterDebug("bSandboxStandingEnterDebug:AI", false);
}   // namespace f4m_142a5ee40
