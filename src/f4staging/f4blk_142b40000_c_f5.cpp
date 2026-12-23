// src/f4staging/f4blk_142b40000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4c280
namespace f4m_142b4c280 {
// src: PC_PDB_2019 0x142b4c280: fBlendSplitDirShadow. One definition, two functions: its dynamic initializer 0x142b4c280 and its atexit
// destructor 0x142c097d0.
SettingT<INIPrefSettingCollection> fBlendSplitDirShadow("fBlendSplitDirShadow:Display", 100.0f);
}   // namespace f4m_142b4c280

// @f4 0x142b4cc80
namespace f4m_142b4cc80 {
// src: PC_PDB_2019 0x142b4cc80: fCharGenBoneTintScanTime. One definition, two functions: its dynamic initializer 0x142b4cc80 and its atexit
// destructor 0x142c0a050.
SettingT<INISettingCollection> fCharGenBoneTintScanTime("fCharGenBoneTintScanTime:Interface", 1.0f);
}   // namespace f4m_142b4cc80

// @f4 0x142b4ccf0
namespace f4m_142b4ccf0 {
// src: PC_PDB_2019 0x142b4ccf0: fLODLandSpecPower. One definition, two functions: its dynamic initializer 0x142b4ccf0 and its atexit
// destructor 0x142c0a090.
SettingT<INISettingCollection> fLODLandSpecPower("fLODLandSpecPower:TerrainManager", 0.22f);
}   // namespace f4m_142b4ccf0

// @f4 0x142b4cd60
namespace f4m_142b4cd60 {
// src: PC_PDB_2019 0x142b4cd60: fLODLandSpecScale. One definition, two functions: its dynamic initializer 0x142b4cd60 and its atexit
// destructor 0x142c0a0d0.
SettingT<INISettingCollection> fLODLandSpecScale("fLODLandSpecScale:TerrainManager", 0.06f);
}   // namespace f4m_142b4cd60

// @f4 0x142b4cdd0
namespace f4m_142b4cdd0 {
// src: PC_PDB_2019 0x142b4cdd0: fPipboyScreenGlassDepth. One definition, two functions: its dynamic initializer 0x142b4cdd0 and its atexit
// destructor 0x142c0a110.
SettingT<INISettingCollection> fPipboyScreenGlassDepth("fPipboyScreenGlassDepth:Display", 0.4f);
}   // namespace f4m_142b4cdd0

// @f4 0x142b4ce40
namespace f4m_142b4ce40 {
// src: PC_PDB_2019 0x142b4ce40: fPipboyScreenGlassRefractStrength. One definition, two functions: its dynamic initializer 0x142b4ce40 and its atexit
// destructor 0x142c0a150.
SettingT<INISettingCollection> fPipboyScreenGlassRefractStrength("fPipboyScreenRefractionStrength:Display", 0.07f);
}   // namespace f4m_142b4ce40
