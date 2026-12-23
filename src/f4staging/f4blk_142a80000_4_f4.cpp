// src/f4staging/f4blk_142a80000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a84390
namespace f4m_142a84390 {
// src: PC_PDB_2019 0x142a84390: uVaultBoyConditionDisplayTime. One definition, two functions: its dynamic initializer 0x142a84390 and its atexit
// destructor 0x142bcc5d0.
SettingT<INISettingCollection> uVaultBoyConditionDisplayTime("uVaultBoyConditionDisplayTime:Interface", 5000u);
}   // namespace f4m_142a84390

// @f4 0x142a84880
namespace f4m_142a84880 {
// src: PC_PDB_2019 0x142a84880: bTEMPGridRowsByLevel. One definition, two functions: its dynamic initializer 0x142a84880 and its atexit
// destructor 0x142bcc810.
SettingT<INISettingCollection> bTEMPGridRowsByLevel("bTEMPGridRowsByLevel:Pipboy", false);
}   // namespace f4m_142a84880

// @f4 0x142a84990
namespace f4m_142a84990 {
// src: PC_PDB_2019 0x142a84990: fPipboyGridZoomSpeed. One definition, two functions: its dynamic initializer 0x142a84990 and its atexit
// destructor 0x142bcc8a0.
SettingT<INISettingCollection> fPipboyGridZoomSpeed("fPipboyGridZoomSpeed:Pipboy", 2.0f);
}   // namespace f4m_142a84990

// @f4 0x142a84df0
namespace f4m_142a84df0 {
// src: PC_PDB_2019 0x142a84df0: fLooksMenuBodyMouseScale. One definition, two functions: its dynamic initializer 0x142a84df0 and its atexit
// destructor 0x142bccb70.
SettingT<INISettingCollection> fLooksMenuBodyMouseScale("fLooksMenuBodyMouseScale:Interface", 0.001f);
}   // namespace f4m_142a84df0
