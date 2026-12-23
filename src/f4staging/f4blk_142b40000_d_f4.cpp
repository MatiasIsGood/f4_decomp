// src/f4staging/f4blk_142b40000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4d190
namespace f4m_142b4d190 {
// src: PC_PDB_2019 0x142b4d190: bUseAsyncComputeAO. One definition, two functions: its dynamic initializer 0x142b4d190 and its atexit
// destructor 0x142c0a3e0.
SettingT<INISettingCollection> bUseAsyncComputeAO("bUseAsyncComputeAO:Display", false);
}   // namespace f4m_142b4d190

// @f4 0x142b4d3e0
namespace f4m_142b4d3e0 {
// src: PC_PDB_2019 0x142b4d3e0: bMBEnable. One definition, two functions: its dynamic initializer 0x142b4d3e0 and its atexit
// destructor 0x142c0a5b0.
SettingT<INIPrefSettingCollection> bMBEnable("bMBEnable:Imagespace", true);
}   // namespace f4m_142b4d3e0

// @f4 0x142b4d440
namespace f4m_142b4d440 {
// src: PC_PDB_2019 0x142b4d440: bSAOEnable. One definition, two functions: its dynamic initializer 0x142b4d440 and its atexit
// destructor 0x142c0a5f0.
SettingT<INIPrefSettingCollection> bSAOEnable("bSAOEnable:Display", true);
}   // namespace f4m_142b4d440

// @f4 0x142b4d820
namespace f4m_142b4d820 {
// src: PC_PDB_2019 0x142b4d820: bScreenSpaceBokeh. One definition, two functions: its dynamic initializer 0x142b4d820 and its atexit
// destructor 0x142c0a830.
SettingT<INIPrefSettingCollection> bScreenSpaceBokeh("bScreenSpaceBokeh:ImageSpace", true);
}   // namespace f4m_142b4d820

// @f4 0x142b4d890
namespace f4m_142b4d890 {
// src: PC_PDB_2019 0x142b4d890: bSSLRMipmapGeneration. One definition, two functions: its dynamic initializer 0x142b4d890 and its atexit
// destructor 0x142c0a880.
SettingT<INISettingCollection> bSSLRMipmapGeneration("bSSLRMipmapGeneration:SSLR", true);
}   // namespace f4m_142b4d890

// @f4 0x142b4dde0
namespace f4m_142b4dde0 {
// src: PC_PDB_2019 0x142b4dde0: bNVGodraysEnable. One definition, two functions: its dynamic initializer 0x142b4dde0 and its atexit
// destructor 0x142c0ab90.
SettingT<INIPrefSettingCollection> bNVGodraysEnable("bVolumetricLightingEnable:Display", true);
}   // namespace f4m_142b4dde0

// @f4 0x142b4de40
namespace f4m_142b4de40 {
// src: PC_PDB_2019 0x142b4de40: iNVGodraysQuality. One definition, two functions: its dynamic initializer 0x142b4de40 and its atexit
// destructor 0x142c0abd0.
SettingT<INIPrefSettingCollection> iNVGodraysQuality("iVolumetricLightingQuality:Display", 0);
}   // namespace f4m_142b4de40

// @f4 0x142b4df30
namespace f4m_142b4df30 {
// src: PC_PDB_2019 0x142b4df30: bRainSplash. One definition, two functions: its dynamic initializer 0x142b4df30 and its atexit
// destructor 0x142c0ac30.
SettingT<INISettingCollection> bRainSplash("bRainSplash", false);
}   // namespace f4m_142b4df30
