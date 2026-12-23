// src/f4staging/f4blk_142ab0000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab7010
namespace f4m_142ab7010 {
// src: PC_PDB_2019 0x142ab7010: fVATSRangedPercentTargetNoThreat. One definition, two functions: its dynamic initializer 0x142ab7010 and its atexit
// destructor 0x142be9940.
SettingT<INISettingCollection> fVATSRangedPercentTargetNoThreat("fVATSRangedPercentTargetNoThreat:VATS", 10.0f);
}   // namespace f4m_142ab7010

// @f4 0x142ab7080
namespace f4m_142ab7080 {
// src: PC_PDB_2019 0x142ab7080: fVATSRangedTargetLowLevelMult. One definition, two functions: its dynamic initializer 0x142ab7080 and its atexit
// destructor 0x142be9980.
SettingT<INISettingCollection> fVATSRangedTargetLowLevelMult("fVATSRangedTargetLowLevelMult:VATS", 0.3f);
}   // namespace f4m_142ab7080

// @f4 0x142ab70f0
namespace f4m_142ab70f0 {
// src: PC_PDB_2019 0x142ab70f0: fVATSReloadMinTimeMult. One definition, two functions: its dynamic initializer 0x142ab70f0 and its atexit
// destructor 0x142be99c0.
SettingT<INISettingCollection> fVATSReloadMinTimeMult("fVATSReloadMinTimeMult:VATS", 0.66f);
}   // namespace f4m_142ab70f0

// @f4 0x142ab7160
namespace f4m_142ab7160 {
// src: PC_PDB_2019 0x142ab7160: fVATSSightedEnterSec. One definition, two functions: its dynamic initializer 0x142ab7160 and its atexit
// destructor 0x142be9a00.
SettingT<INISettingCollection> fVATSSightedEnterSec("fVATSSightedEnterSec:VATS", 0.5f);
}   // namespace f4m_142ab7160

// @f4 0x142ab72b0
namespace f4m_142ab72b0 {
// src: PC_PDB_2019 0x142ab72b0: fVatsLightColorR. One definition, two functions: its dynamic initializer 0x142ab72b0 and its atexit
// destructor 0x142be9ac0.
SettingT<INISettingCollection> fVatsLightColorR("fVatsLightColorR:VATS", 0.7f);
}   // namespace f4m_142ab72b0
