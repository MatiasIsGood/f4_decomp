// src/f4staging/f4blk_142bb0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bbe7a0
namespace f4m_142bbe7a0 {
// src: PC_PDB_2019 0x142a66be0: fFlightLandingSearchRadiusBaseDefault. One definition, two functions: its dynamic initializer 0x142a66be0 and its atexit
// destructor 0x142bbe7a0.
SettingT<INISettingCollection> fFlightLandingSearchRadiusBaseDefault("fFlightLandingSearchRadiusBaseDefault:Pathfinding", 550.0f);
}   // namespace f4m_142bbe7a0

// @f4 0x142bbe9c0
namespace f4m_142bbe9c0 {
// src: PC_PDB_2019 0x142a67220: uDistantTreeBlockCacheSizePerCell. One definition, two functions: its dynamic initializer 0x142a67220 and its atexit
// destructor 0x142bbe9c0.
SettingT<INISettingCollection> uDistantTreeBlockCacheSizePerCell("uDistantTreeBlockCacheSizePerCell:TerrainManager", 1u);
}   // namespace f4m_142bbe9c0

// @f4 0x142bbedd0
namespace f4m_142bbedd0 {
// src: PC_PDB_2019 0x142a675c0: bShowLODInEditor. One definition, two functions: its dynamic initializer 0x142a675c0 and its atexit
// destructor 0x142bbedd0.
SettingT<INIPrefSettingCollection> bShowLODInEditor("bShowLODInEditor:TerrainManager", false);
}   // namespace f4m_142bbedd0

// @f4 0x142bbee10
namespace f4m_142bbee10 {
// src: PC_PDB_2019 0x142a67620: bUseNewTerrainSystem. One definition, two functions: its dynamic initializer 0x142a67620 and its atexit
// destructor 0x142bbee10.
SettingT<INISettingCollection> bUseNewTerrainSystem("bUseNewTerrainSystem:TerrainManager", true);
}   // namespace f4m_142bbee10

// @f4 0x142bbee50
namespace f4m_142bbee50 {
// src: PC_PDB_2019 0x142a676b0: fCameraAboveMaxHeightThreshold. One definition, two functions: its dynamic initializer 0x142a676b0 and its atexit
// destructor 0x142bbee50.
SettingT<INISettingCollection> fCameraAboveMaxHeightThreshold("fCameraAboveMaxHeightThreshold:TerrainManager", 2048.0f);
}   // namespace f4m_142bbee50

// @f4 0x142bbeef0
namespace f4m_142bbeef0 {
// src: PC_PDB_2019 0x142a67860: bEnableCrossfading. One definition, two functions: its dynamic initializer 0x142a67860 and its atexit
// destructor 0x142bbeef0.
SettingT<INISettingCollection> bEnableCrossfading("bEnableCrossfading:TerrainManager", true);
}   // namespace f4m_142bbeef0

// @f4 0x142bbef30
namespace f4m_142bbef30 {
// src: PC_PDB_2019 0x142a678c0: bKeepLowDetailTerrain. One definition, two functions: its dynamic initializer 0x142a678c0 and its atexit
// destructor 0x142bbef30.
SettingT<INISettingCollection> bKeepLowDetailTerrain("bKeepLowDetailTerrain:TerrainManager", true);
}   // namespace f4m_142bbef30

// @f4 0x142bbef70
namespace f4m_142bbef70 {
// src: PC_PDB_2019 0x142a67920: fBlockLevel0Distance. One definition, two functions: its dynamic initializer 0x142a67920 and its atexit
// destructor 0x142bbef70.
SettingT<INIPrefSettingCollection> fBlockLevel0Distance("fBlockLevel0Distance:TerrainManager", 14336.0f);
}   // namespace f4m_142bbef70

// @f4 0x142bbefb0
namespace f4m_142bbefb0 {
// src: PC_PDB_2019 0x142a67990: fBlockLevel1Distance. One definition, two functions: its dynamic initializer 0x142a67990 and its atexit
// destructor 0x142bbefb0.
SettingT<INIPrefSettingCollection> fBlockLevel1Distance("fBlockLevel1Distance:TerrainManager", 27876.0f);
}   // namespace f4m_142bbefb0

// @f4 0x142bbeff0
namespace f4m_142bbeff0 {
// src: PC_PDB_2019 0x142a67a00: fBlockLevel2Distance. One definition, two functions: its dynamic initializer 0x142a67a00 and its atexit
// destructor 0x142bbeff0.
SettingT<INIPrefSettingCollection> fBlockLevel2Distance("fBlockLevel2Distance:TerrainManager", 83232.0f);
}   // namespace f4m_142bbeff0
