// src/f4staging/f4blk_1429b0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b9000
namespace f4m_1429b9000 {
// src: PC_PDB_2019 0x1429b9000: fVatsEffectFlickerFrequency. One definition, two functions: its dynamic initializer 0x1429b9000 and its atexit
// destructor 0x142b5e740.
SettingT<INISettingCollection> fVatsEffectFlickerFrequency("fVatsEffectFlickerFrequency:VATS", 22.0f);
}   // namespace f4m_1429b9000

// @f4 0x1429b9070
namespace f4m_1429b9070 {
// src: PC_PDB_2019 0x1429b9070: fVatsEffectPulseIntensity. One definition, two functions: its dynamic initializer 0x1429b9070 and its atexit
// destructor 0x142b5e780.
SettingT<INISettingCollection> fVatsEffectPulseIntensity("fVatsEffectPulseIntensity:VATS", 0.5f);
}   // namespace f4m_1429b9070

// @f4 0x1429b90e0
namespace f4m_1429b90e0 {
// src: PC_PDB_2019 0x1429b90e0: fVatsEffectPulseRate. One definition, two functions: its dynamic initializer 0x1429b90e0 and its atexit
// destructor 0x142b5e7c0.
SettingT<INISettingCollection> fVatsEffectPulseRate("fVatsEffectPulseRate:VATS", 0.5f);
}   // namespace f4m_1429b90e0

// @f4 0x1429b9150
namespace f4m_1429b9150 {
// src: PC_PDB_2019 0x1429b9150: fVatsEffectVerticalScanDelayMax. One definition, two functions: its dynamic initializer 0x1429b9150 and its atexit
// destructor 0x142b5e800.
SettingT<INISettingCollection> fVatsEffectVerticalScanDelayMax("fVatsEffectVerticalScanDelayMax:VATS", 5.0f);
}   // namespace f4m_1429b9150

// @f4 0x1429b91c0
namespace f4m_1429b91c0 {
// src: PC_PDB_2019 0x1429b91c0: fVatsEffectVerticalScanDelayMin. One definition, two functions: its dynamic initializer 0x1429b91c0 and its atexit
// destructor 0x142b5e840.
SettingT<INISettingCollection> fVatsEffectVerticalScanDelayMin("fVatsEffectVerticalScanDelayMin:VATS", 1.0f);
}   // namespace f4m_1429b91c0

// @f4 0x1429b9230
namespace f4m_1429b9230 {
// src: PC_PDB_2019 0x1429b9230: fVatsEffectVerticalScanRate. One definition, two functions: its dynamic initializer 0x1429b9230 and its atexit
// destructor 0x142b5e880.
SettingT<INISettingCollection> fVatsEffectVerticalScanRate("fVatsEffectVerticalScanRate:VATS", 0.5f);
}   // namespace f4m_1429b9230
