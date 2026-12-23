// src/f4staging/f4blk_142b50000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b5e580
namespace f4m_142b5e580 {
// src: PC_PDB_2019 0x1429b8cf0: fVatsEffectBurstFadeRate. One definition, two functions: its dynamic initializer 0x1429b8cf0 and its atexit
// destructor 0x142b5e580.
SettingT<INISettingCollection> fVatsEffectBurstFadeRate("fVatsEffectBurstFadeRate:VATS", 5.0f);
}   // namespace f4m_142b5e580

// @f4 0x142b5e5c0
namespace f4m_142b5e5c0 {
// src: PC_PDB_2019 0x1429b8d60: fVatsEffectBurstIntensity. One definition, two functions: its dynamic initializer 0x1429b8d60 and its atexit
// destructor 0x142b5e5c0.
SettingT<INISettingCollection> fVatsEffectBurstIntensity("fVatsEffectBurstIntensity:VATS", 1.5f);
}   // namespace f4m_142b5e5c0

// @f4 0x142b5e600
namespace f4m_142b5e600 {
// src: PC_PDB_2019 0x1429b8dd0: fVatsEffectFlickerBrightness. One definition, two functions: its dynamic initializer 0x1429b8dd0 and its atexit
// destructor 0x142b5e600.
SettingT<INISettingCollection> fVatsEffectFlickerBrightness("fVatsEffectFlickerBrightness:VATS", -0.1f);
}   // namespace f4m_142b5e600

// @f4 0x142b5e640
namespace f4m_142b5e640 {
// src: PC_PDB_2019 0x1429b8e40: fVatsEffectFlickerDelayMax. One definition, two functions: its dynamic initializer 0x1429b8e40 and its atexit
// destructor 0x142b5e640.
SettingT<INISettingCollection> fVatsEffectFlickerDelayMax("fVatsEffectFlickerDelayMax:VATS", 15.0f);
}   // namespace f4m_142b5e640

// @f4 0x142b5e680
namespace f4m_142b5e680 {
// src: PC_PDB_2019 0x1429b8eb0: fVatsEffectFlickerDelayMin. One definition, two functions: its dynamic initializer 0x1429b8eb0 and its atexit
// destructor 0x142b5e680.
SettingT<INISettingCollection> fVatsEffectFlickerDelayMin("fVatsEffectFlickerDelayMin:VATS", 5.0f);
}   // namespace f4m_142b5e680

// @f4 0x142b5e6c0
namespace f4m_142b5e6c0 {
// src: PC_PDB_2019 0x1429b8f20: fVatsEffectFlickerDurationMax. One definition, two functions: its dynamic initializer 0x1429b8f20 and its atexit
// destructor 0x142b5e6c0.
SettingT<INISettingCollection> fVatsEffectFlickerDurationMax("fVatsEffectFlickerDurationMax:VATS", 0.6f);
}   // namespace f4m_142b5e6c0

// @f4 0x142b5e700
namespace f4m_142b5e700 {
// src: PC_PDB_2019 0x1429b8f90: fVatsEffectFlickerDurationMin. One definition, two functions: its dynamic initializer 0x1429b8f90 and its atexit
// destructor 0x142b5e700.
SettingT<INISettingCollection> fVatsEffectFlickerDurationMin("fVatsEffectFlickerDurationMin:VATS", 0.1f);
}   // namespace f4m_142b5e700

// @f4 0x142b5e740
namespace f4m_142b5e740 {
// src: PC_PDB_2019 0x1429b9000: fVatsEffectFlickerFrequency. One definition, two functions: its dynamic initializer 0x1429b9000 and its atexit
// destructor 0x142b5e740.
SettingT<INISettingCollection> fVatsEffectFlickerFrequency("fVatsEffectFlickerFrequency:VATS", 22.0f);
}   // namespace f4m_142b5e740

// @f4 0x142b5e780
namespace f4m_142b5e780 {
// src: PC_PDB_2019 0x1429b9070: fVatsEffectPulseIntensity. One definition, two functions: its dynamic initializer 0x1429b9070 and its atexit
// destructor 0x142b5e780.
SettingT<INISettingCollection> fVatsEffectPulseIntensity("fVatsEffectPulseIntensity:VATS", 0.5f);
}   // namespace f4m_142b5e780

// @f4 0x142b5e7c0
namespace f4m_142b5e7c0 {
// src: PC_PDB_2019 0x1429b90e0: fVatsEffectPulseRate. One definition, two functions: its dynamic initializer 0x1429b90e0 and its atexit
// destructor 0x142b5e7c0.
SettingT<INISettingCollection> fVatsEffectPulseRate("fVatsEffectPulseRate:VATS", 0.5f);
}   // namespace f4m_142b5e7c0

// @f4 0x142b5e800
namespace f4m_142b5e800 {
// src: PC_PDB_2019 0x1429b9150: fVatsEffectVerticalScanDelayMax. One definition, two functions: its dynamic initializer 0x1429b9150 and its atexit
// destructor 0x142b5e800.
SettingT<INISettingCollection> fVatsEffectVerticalScanDelayMax("fVatsEffectVerticalScanDelayMax:VATS", 5.0f);
}   // namespace f4m_142b5e800

// @f4 0x142b5e840
namespace f4m_142b5e840 {
// src: PC_PDB_2019 0x1429b91c0: fVatsEffectVerticalScanDelayMin. One definition, two functions: its dynamic initializer 0x1429b91c0 and its atexit
// destructor 0x142b5e840.
SettingT<INISettingCollection> fVatsEffectVerticalScanDelayMin("fVatsEffectVerticalScanDelayMin:VATS", 1.0f);
}   // namespace f4m_142b5e840

// @f4 0x142b5e880
namespace f4m_142b5e880 {
// src: PC_PDB_2019 0x1429b9230: fVatsEffectVerticalScanRate. One definition, two functions: its dynamic initializer 0x1429b9230 and its atexit
// destructor 0x142b5e880.
SettingT<INISettingCollection> fVatsEffectVerticalScanRate("fVatsEffectVerticalScanRate:VATS", 0.5f);
}   // namespace f4m_142b5e880
