// src/f4staging/f4blk_142bd0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bd4010
namespace f4m_142bd4010 {
// src: PC_PDB_2019 0x142a92c20: fRadioStaticBurstFreq. One definition, two functions: its dynamic initializer 0x142a92c20 and its atexit
// destructor 0x142bd4010.
SettingT<INISettingCollection> fRadioStaticBurstFreq("fRadioStaticBurstFreq:Pipboy", 0.05f);
}   // namespace f4m_142bd4010

// @f4 0x142bd4050
namespace f4m_142bd4050 {
// src: PC_PDB_2019 0x142a92c90: fRadioStationChaseSpeed. One definition, two functions: its dynamic initializer 0x142a92c90 and its atexit
// destructor 0x142bd4050.
SettingT<INISettingCollection> fRadioStationChaseSpeed("fRadioStationChaseSpeed:Pipboy", 1.0f);
}   // namespace f4m_142bd4050

// @f4 0x142bd4aa0
namespace f4m_142bd4aa0 {
// src: PC_PDB_2019 0x142a949f0: fCloakEffectUpdateInterval. One definition, two functions: its dynamic initializer 0x142a949f0 and its atexit
// destructor 0x142bd4aa0.
SettingT<INISettingCollection> fCloakEffectUpdateInterval("fCloakEffectUpdateInterval:General", 0.5f);
}   // namespace f4m_142bd4aa0
