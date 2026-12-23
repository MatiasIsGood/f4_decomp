// src/f4staging/f4blk_142b40000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4c020
namespace f4m_142b4c020 {
// src: PC_PDB_2019 0x142b4c020: bComputeShaderDeferredTiledLighting. One definition, two functions: its dynamic initializer 0x142b4c020 and its atexit
// destructor 0x142c09640.
SettingT<INIPrefSettingCollection> bComputeShaderDeferredTiledLighting("bComputeShaderDeferredTiledLighting:Display", true);
}   // namespace f4m_142b4c020

// @f4 0x142b4c080
namespace f4m_142b4c080 {
// src: PC_PDB_2019 0x142b4c080: bForceIgnoreSmoothness. One definition, two functions: its dynamic initializer 0x142b4c080 and its atexit
// destructor 0x142c09680.
SettingT<INIPrefSettingCollection> bForceIgnoreSmoothness("bForceIgnoreSmoothness:Display", false);
}   // namespace f4m_142b4c080

// @f4 0x142b4c0e0
namespace f4m_142b4c0e0 {
// src: PC_PDB_2019 0x142b4c0e0: bNVGodrays_ForceCasters. One definition, two functions: its dynamic initializer 0x142b4c0e0 and its atexit
// destructor 0x142c096c0.
SettingT<INIPrefSettingCollection> bNVGodrays_ForceCasters("bVolumetricLightingForceCasters:Display", false);
}   // namespace f4m_142b4c0e0

// @f4 0x142b4c140
namespace f4m_142b4c140 {
// src: PC_PDB_2019 0x142b4c140: bSinglePassDirShadow. One definition, two functions: its dynamic initializer 0x142b4c140 and its atexit
// destructor 0x142c09700.
SettingT<INIPrefSettingCollection> bSinglePassDirShadow("bSinglePassDirShadow:Display", true);
}   // namespace f4m_142b4c140

// @f4 0x142b4c1a0
namespace f4m_142b4c1a0 {
// src: PC_PDB_2019 0x142b4c1a0: bUseAutoDynamicResolution. One definition, two functions: its dynamic initializer 0x142b4c1a0 and its atexit
// destructor 0x142c09740.
SettingT<INISettingCollection> bUseAutoDynamicResolution("bUseAutoDynamicResolution:Display", false);
}   // namespace f4m_142b4c1a0

// @f4 0x142b4c200
namespace f4m_142b4c200 {
// src: PC_PDB_2019 0x142b4c200: bZPrePass. One definition, two functions: its dynamic initializer 0x142b4c200 and its atexit
// destructor 0x142c09780.
SettingT<INISettingCollection> bZPrePass("bZPrePass:Display", true);
}   // namespace f4m_142b4c200

// @f4 0x142b4c2f0
namespace f4m_142b4c2f0 {
// src: PC_PDB_2019 0x142b4c2f0: iMaxFocusShadows. One definition, two functions: its dynamic initializer 0x142b4c2f0 and its atexit
// destructor 0x142c09810.
SettingT<INIPrefSettingCollection> iMaxFocusShadows("iMaxFocusShadows:Display", 1);
}   // namespace f4m_142b4c2f0

// @f4 0x142b4c350
namespace f4m_142b4c350 {
// src: PC_PDB_2019 0x142b4c350: iMaxFocusShadowsDialogue. One definition, two functions: its dynamic initializer 0x142b4c350 and its atexit
// destructor 0x142c09850.
SettingT<INIPrefSettingCollection> iMaxFocusShadowsDialogue("iMaxFocusShadowsDialogue:Display", 4);
}   // namespace f4m_142b4c350

// @f4 0x142b4c3b0
namespace f4m_142b4c3b0 {
// src: PC_PDB_2019 0x142b4c3b0: iTiledLightingMinLights. One definition, two functions: its dynamic initializer 0x142b4c3b0 and its atexit
// destructor 0x142c09890.
SettingT<INIPrefSettingCollection> iTiledLightingMinLights("iTiledLightingMinLights:Display", 40);
}   // namespace f4m_142b4c3b0

// @f4 0x142b4ca20
namespace f4m_142b4ca20 {
// src: PC_PDB_2019 0x142b4ca20: bDisableComputeShaderOnCombinations. One definition, two functions: its dynamic initializer 0x142b4ca20 and its atexit
// destructor 0x142c09d50.
SettingT<INISettingCollection> bDisableComputeShaderOnCombinations("bDisableComputeShaderOnCombinations:General", false);
}   // namespace f4m_142b4ca20

// @f4 0x142b4caa0
namespace f4m_142b4caa0 {
// src: PC_PDB_2019 0x142b4caa0: bWarnOnMaterialCollisions. One definition, two functions: its dynamic initializer 0x142b4caa0 and its atexit
// destructor 0x142c09dc0.
SettingT<INISettingCollection> bWarnOnMaterialCollisions("bWarnOnMaterialCollisions:General", false);
}   // namespace f4m_142b4caa0

// @f4 0x142b4ceb0
namespace f4m_142b4ceb0 {
// src: PC_PDB_2019 0x142b4ceb0: sCharGenBoneTintMaskTexture. One definition, two functions: its dynamic initializer 0x142b4ceb0 and its atexit
// destructor 0x142c0a190.
SettingT<INISettingCollection> sCharGenBoneTintMaskTexture("sCharGenBoneTintMaskTexture:Interface", "Interface/CharacterGen/SelectionTest_d.dds");
}   // namespace f4m_142b4ceb0

// @f4 0x142b4cf10
namespace f4m_142b4cf10 {
// src: PC_PDB_2019 0x142b4cf10: sCharGenBoneTintScanTexture. One definition, two functions: its dynamic initializer 0x142b4cf10 and its atexit
// destructor 0x142c0a1d0.
SettingT<INISettingCollection> sCharGenBoneTintScanTexture("sCharGenBoneTintScanTexture:Interface", "Effects/Gradients/CGScanGrad.dds");
}   // namespace f4m_142b4cf10

// @f4 0x142b4cfa0
namespace f4m_142b4cfa0 {
// src: PC_PDB_2019 0x142b4cfa0: bHDRinCS. One definition, two functions: its dynamic initializer 0x142b4cfa0 and its atexit
// destructor 0x142c0a270.
SettingT<INISettingCollection> bHDRinCS("bHDRinCS:Display", false);
}   // namespace f4m_142b4cfa0
