// src/f4staging/f4blk_142a90000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a903e0
namespace f4m_142a903e0 {
// src: PC_PDB_2019 0x142a903e0: fPipboyFlickerFrequency. One definition, two functions: its dynamic initializer 0x142a903e0 and its atexit
// destructor 0x142bd2f20.
SettingT<INISettingCollection> fPipboyFlickerFrequency("fPipboyFlickerFrequency:Pipboy", 22.0f);
}   // namespace f4m_142a903e0

// @f4 0x142a90680
namespace f4m_142a90680 {
// src: PC_PDB_2019 0x142a90680: fPipboyPulseIntensity. One definition, two functions: its dynamic initializer 0x142a90680 and its atexit
// destructor 0x142bd30a0.
SettingT<INISettingCollection> fPipboyPulseIntensity("fPipboyPulseIntensity:Pipboy", 0.5f);
}   // namespace f4m_142a90680

// @f4 0x142a90b50
namespace f4m_142a90b50 {
// src: PC_PDB_2019 0x142a90b50: fPipboySmallBurstFadeRate. One definition, two functions: its dynamic initializer 0x142a90b50 and its atexit
// destructor 0x142bd3360.
SettingT<INISettingCollection> fPipboySmallBurstFadeRate("fPipboySmallBurstFadeRate:Pipboy", 2.0f);
}   // namespace f4m_142a90b50
