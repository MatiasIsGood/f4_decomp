// src/f4staging/f4blk_142b40000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4d040
namespace f4m_142b4d040 {
// src: PC_PDB_2019 0x142b4d040: fAOBlurSigma. One definition, two functions: its dynamic initializer 0x142b4d040 and its atexit
// destructor 0x142c0a320.
SettingT<INISettingCollection> fAOBlurSigma("fAOBlurSigma:Display", 1.5f);
}   // namespace f4m_142b4d040

// @f4 0x142b4d0b0
namespace f4m_142b4d0b0 {
// src: PC_PDB_2019 0x142b4d0b0: fAOLightingStrength. One definition, two functions: its dynamic initializer 0x142b4d0b0 and its atexit
// destructor 0x142c0a360.
SettingT<INISettingCollection> fAOLightingStrength("fAOLightingStrength:Display", 1.0f);
}   // namespace f4m_142b4d0b0

// @f4 0x142b4d120
namespace f4m_142b4d120 {
// src: PC_PDB_2019 0x142b4d120: fAORadius. One definition, two functions: its dynamic initializer 0x142b4d120 and its atexit
// destructor 0x142c0a3a0.
SettingT<INISettingCollection> fAORadius("fAORadius:Display", 20.0f);
}   // namespace f4m_142b4d120

// @f4 0x142b4d4a0
namespace f4m_142b4d4a0 {
// src: PC_PDB_2019 0x142b4d4a0: fSAOBias. One definition, two functions: its dynamic initializer 0x142b4d4a0 and its atexit
// destructor 0x142c0a630.
SettingT<INISettingCollection> fSAOBias("fSAOBias:Display", 0.6f);
}   // namespace f4m_142b4d4a0

// @f4 0x142b4d510
namespace f4m_142b4d510 {
// src: PC_PDB_2019 0x142b4d510: fSAOIntensity. One definition, two functions: its dynamic initializer 0x142b4d510 and its atexit
// destructor 0x142c0a670.
SettingT<INISettingCollection> fSAOIntensity("fSAOIntensity:Display", 7.1f);
}   // namespace f4m_142b4d510

// @f4 0x142b4d580
namespace f4m_142b4d580 {
// src: PC_PDB_2019 0x142b4d580: fSAORadius. One definition, two functions: its dynamic initializer 0x142b4d580 and its atexit
// destructor 0x142c0a6b0.
SettingT<INISettingCollection> fSAORadius("fSAORadius:Display", 108.2f);
}   // namespace f4m_142b4d580

// @f4 0x142b4d5f0
namespace f4m_142b4d5f0 {
// src: PC_PDB_2019 0x142b4d5f0: fTAAHighFreq. One definition, two functions: its dynamic initializer 0x142b4d5f0 and its atexit
// destructor 0x142c0a6f0.
SettingT<INISettingCollection> fTAAHighFreq("fTAAHighFreq:Display", 0.8f);
}   // namespace f4m_142b4d5f0

// @f4 0x142b4d660
namespace f4m_142b4d660 {
// src: PC_PDB_2019 0x142b4d660: fTAALowFreq. One definition, two functions: its dynamic initializer 0x142b4d660 and its atexit
// destructor 0x142c0a730.
SettingT<INISettingCollection> fTAALowFreq("fTAALowFreq:Display", 0.5f);
}   // namespace f4m_142b4d660

// @f4 0x142b4d6d0
namespace f4m_142b4d6d0 {
// src: PC_PDB_2019 0x142b4d6d0: fTAAPostOverlay. One definition, two functions: its dynamic initializer 0x142b4d6d0 and its atexit
// destructor 0x142c0a770.
SettingT<INISettingCollection> fTAAPostOverlay("fTAAPostOverlay:Display", 0.21f);
}   // namespace f4m_142b4d6d0

// @f4 0x142b4d740
namespace f4m_142b4d740 {
// src: PC_PDB_2019 0x142b4d740: fTAAPostSharpen. One definition, two functions: its dynamic initializer 0x142b4d740 and its atexit
// destructor 0x142c0a7b0.
SettingT<INISettingCollection> fTAAPostSharpen("fTAAPostSharpen:Display", 0.21f);
}   // namespace f4m_142b4d740

// @f4 0x142b4d7b0
namespace f4m_142b4d7b0 {
// src: PC_PDB_2019 0x142b4d7b0: fTAASharpness. One definition, two functions: its dynamic initializer 0x142b4d7b0 and its atexit
// destructor 0x142c0a7f0.
SettingT<INISettingCollection> fTAASharpness("fTAASharpen:Display", 1.0f);
}   // namespace f4m_142b4d7b0

// @f4 0x142b4d8f0
namespace f4m_142b4d8f0 {
// src: PC_PDB_2019 0x142b4d8f0: fSSLRAngleThreshold. One definition, two functions: its dynamic initializer 0x142b4d8f0 and its atexit
// destructor 0x142c0a8c0.
SettingT<INISettingCollection> fSSLRAngleThreshold("fSSLRAngleThreshold:SSLR", 0.2f);
}   // namespace f4m_142b4d8f0

// @f4 0x142b4d960
namespace f4m_142b4d960 {
// src: PC_PDB_2019 0x142b4d960: fSSLRBlendingPower. One definition, two functions: its dynamic initializer 0x142b4d960 and its atexit
// destructor 0x142c0a900.
SettingT<INISettingCollection> fSSLRBlendingPower("fSSLRBlendingPower:SSLR", 1.0f);
}   // namespace f4m_142b4d960

// @f4 0x142b4d9d0
namespace f4m_142b4d9d0 {
// src: PC_PDB_2019 0x142b4d9d0: fSSLREdgeFadeFactor. One definition, two functions: its dynamic initializer 0x142b4d9d0 and its atexit
// destructor 0x142c0a940.
SettingT<INISettingCollection> fSSLREdgeFadeFactor("fSSLREdgeFadeFactor:SSLR", 0.2f);
}   // namespace f4m_142b4d9d0

// @f4 0x142b4da40
namespace f4m_142b4da40 {
// src: PC_PDB_2019 0x142b4da40: fSSLRIntensity. One definition, two functions: its dynamic initializer 0x142b4da40 and its atexit
// destructor 0x142c0a980.
SettingT<INISettingCollection> fSSLRIntensity("fSSLRIntensity:SSLR", 1.0f);
}   // namespace f4m_142b4da40

// @f4 0x142b4dab0
namespace f4m_142b4dab0 {
// src: PC_PDB_2019 0x142b4dab0: fSSLRRayStepScale. One definition, two functions: its dynamic initializer 0x142b4dab0 and its atexit
// destructor 0x142c0a9c0.
SettingT<INISettingCollection> fSSLRRayStepScale("fSSLRRayStepScale:SSLR", 5.0f);
}   // namespace f4m_142b4dab0

// @f4 0x142b4db20
namespace f4m_142b4db20 {
// src: PC_PDB_2019 0x142b4db20: fSSLRVerticalAlignmentPower. One definition, two functions: its dynamic initializer 0x142b4db20 and its atexit
// destructor 0x142c0aa00.
SettingT<INISettingCollection> fSSLRVerticalAlignmentPower("fSSLRVerticalAlignmentPower:SSLR", 2.0f);
}   // namespace f4m_142b4db20

// @f4 0x142b4db90
namespace f4m_142b4db90 {
// src: PC_PDB_2019 0x142b4db90: fSSLRVerticalBlurPower. One definition, two functions: its dynamic initializer 0x142b4db90 and its atexit
// destructor 0x142c0aa40.
SettingT<INISettingCollection> fSSLRVerticalBlurPower("fSSLRVerticalBlurPower:SSLR", 10.0f);
}   // namespace f4m_142b4db90

// @f4 0x142b4dc00
namespace f4m_142b4dc00 {
// src: PC_PDB_2019 0x142b4dc00: fSSLRVerticalStretchingPower. One definition, two functions: its dynamic initializer 0x142b4dc00 and its atexit
// destructor 0x142c0aa80.
SettingT<INISettingCollection> fSSLRVerticalStretchingPower("fSSLRVerticalStretchingPower:SSLR", 1.0f);
}   // namespace f4m_142b4dc00

// @f4 0x142b4dc70
namespace f4m_142b4dc70 {
// src: PC_PDB_2019 0x142b4dc70: fSSSSS1stPersonDepthMultiplier. One definition, two functions: its dynamic initializer 0x142b4dc70 and its atexit
// destructor 0x142c0aac0.
SettingT<INISettingCollection> fSSSSS1stPersonDepthMultiplier("fSSSSS1stPersonDepthMultiplier:SSSSS", 9.0f);
}   // namespace f4m_142b4dc70

// @f4 0x142b4dce0
namespace f4m_142b4dce0 {
// src: PC_PDB_2019 0x142b4dce0: fSSSSSDepthCorrection. One definition, two functions: its dynamic initializer 0x142b4dce0 and its atexit
// destructor 0x142c0ab00.
SettingT<INISettingCollection> fSSSSSDepthCorrection("fSSSSSDepthCorrection:SSSSS", 2.5f);
}   // namespace f4m_142b4dce0

// @f4 0x142b4dd50
namespace f4m_142b4dd50 {
// src: PC_PDB_2019 0x142b4dd50: fSSSSSPower. One definition, two functions: its dynamic initializer 0x142b4dd50 and its atexit
// destructor 0x142c0ab40.
SettingT<INISettingCollection> fSSSSSPower("fSSSSSPower:SSSSS", 4.0f);
}   // namespace f4m_142b4dd50

// @f4 0x142b4df90
namespace f4m_142b4df90 {
// src: PC_PDB_2019 0x142b4df90: fDensityDistModifier. One definition, two functions: its dynamic initializer 0x142b4df90 and its atexit
// destructor 0x142c0ac70.
SettingT<INISettingCollection> fDensityDistModifier("fDensityDistModifier", 0.089f);
}   // namespace f4m_142b4df90
