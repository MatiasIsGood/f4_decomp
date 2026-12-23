// src/f4staging/f4blk_1429b0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b8cf0
namespace f4m_1429b8cf0 {
// src: PC_PDB_2019 0x1429b8cf0: fVatsEffectBurstFadeRate. One definition, two functions: its dynamic initializer 0x1429b8cf0 and its atexit
// destructor 0x142b5e580.
SettingT<INISettingCollection> fVatsEffectBurstFadeRate("fVatsEffectBurstFadeRate:VATS", 5.0f);
}   // namespace f4m_1429b8cf0

// @f4 0x1429b8dd0
namespace f4m_1429b8dd0 {
// src: PC_PDB_2019 0x1429b8dd0: fVatsEffectFlickerBrightness. One definition, two functions: its dynamic initializer 0x1429b8dd0 and its atexit
// destructor 0x142b5e600.
SettingT<INISettingCollection> fVatsEffectFlickerBrightness("fVatsEffectFlickerBrightness:VATS", -0.1f);
}   // namespace f4m_1429b8dd0

// @f4 0x1429b8e40
namespace f4m_1429b8e40 {
// src: PC_PDB_2019 0x1429b8e40: fVatsEffectFlickerDelayMax. One definition, two functions: its dynamic initializer 0x1429b8e40 and its atexit
// destructor 0x142b5e640.
SettingT<INISettingCollection> fVatsEffectFlickerDelayMax("fVatsEffectFlickerDelayMax:VATS", 15.0f);
}   // namespace f4m_1429b8e40

// @f4 0x1429b8eb0
namespace f4m_1429b8eb0 {
// src: PC_PDB_2019 0x1429b8eb0: fVatsEffectFlickerDelayMin. One definition, two functions: its dynamic initializer 0x1429b8eb0 and its atexit
// destructor 0x142b5e680.
SettingT<INISettingCollection> fVatsEffectFlickerDelayMin("fVatsEffectFlickerDelayMin:VATS", 5.0f);
}   // namespace f4m_1429b8eb0

// @f4 0x1429b8f20
namespace f4m_1429b8f20 {
// src: PC_PDB_2019 0x1429b8f20: fVatsEffectFlickerDurationMax. One definition, two functions: its dynamic initializer 0x1429b8f20 and its atexit
// destructor 0x142b5e6c0.
SettingT<INISettingCollection> fVatsEffectFlickerDurationMax("fVatsEffectFlickerDurationMax:VATS", 0.6f);
}   // namespace f4m_1429b8f20

// @f4 0x1429b8f90
namespace f4m_1429b8f90 {
// src: PC_PDB_2019 0x1429b8f90: fVatsEffectFlickerDurationMin. One definition, two functions: its dynamic initializer 0x1429b8f90 and its atexit
// destructor 0x142b5e700.
SettingT<INISettingCollection> fVatsEffectFlickerDurationMin("fVatsEffectFlickerDurationMin:VATS", 0.1f);
}   // namespace f4m_1429b8f90
