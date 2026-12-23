// src/f4staging/f4blk_142a60000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a67220
namespace f4m_142a67220 {
// src: PC_PDB_2019 0x142a67220: uDistantTreeBlockCacheSizePerCell. One definition, two functions: its dynamic initializer 0x142a67220 and its atexit
// destructor 0x142bbe9c0.
SettingT<INISettingCollection> uDistantTreeBlockCacheSizePerCell("uDistantTreeBlockCacheSizePerCell:TerrainManager", 1u);
}   // namespace f4m_142a67220

// @f4 0x142a675c0
namespace f4m_142a675c0 {
// src: PC_PDB_2019 0x142a675c0: bShowLODInEditor. One definition, two functions: its dynamic initializer 0x142a675c0 and its atexit
// destructor 0x142bbedd0.
SettingT<INIPrefSettingCollection> bShowLODInEditor("bShowLODInEditor:TerrainManager", false);
}   // namespace f4m_142a675c0

// @f4 0x142a67620
namespace f4m_142a67620 {
// src: PC_PDB_2019 0x142a67620: bUseNewTerrainSystem. One definition, two functions: its dynamic initializer 0x142a67620 and its atexit
// destructor 0x142bbee10.
SettingT<INISettingCollection> bUseNewTerrainSystem("bUseNewTerrainSystem:TerrainManager", true);
}   // namespace f4m_142a67620

// @f4 0x142a67860
namespace f4m_142a67860 {
// src: PC_PDB_2019 0x142a67860: bEnableCrossfading. One definition, two functions: its dynamic initializer 0x142a67860 and its atexit
// destructor 0x142bbeef0.
SettingT<INISettingCollection> bEnableCrossfading("bEnableCrossfading:TerrainManager", true);
}   // namespace f4m_142a67860

// @f4 0x142a678c0
namespace f4m_142a678c0 {
// src: PC_PDB_2019 0x142a678c0: bKeepLowDetailTerrain. One definition, two functions: its dynamic initializer 0x142a678c0 and its atexit
// destructor 0x142bbef30.
SettingT<INISettingCollection> bKeepLowDetailTerrain("bKeepLowDetailTerrain:TerrainManager", true);
}   // namespace f4m_142a678c0

// @f4 0x142a67c30
namespace f4m_142a67c30 {
// src: PC_PDB_2019 0x142a67c30: uLockedObjectMapLOD. One definition, two functions: its dynamic initializer 0x142a67c30 and its atexit
// destructor 0x142bbf130.
SettingT<INISettingCollection> uLockedObjectMapLOD("uLockedObjectMapLOD:MapMenu", 16u);
}   // namespace f4m_142a67c30

// @f4 0x142a67c90
namespace f4m_142a67c90 {
// src: PC_PDB_2019 0x142a67c90: uLockedTerrainLOD. One definition, two functions: its dynamic initializer 0x142a67c90 and its atexit
// destructor 0x142bbf170.
SettingT<INISettingCollection> uLockedTerrainLOD("uLockedTerrainLOD:MapMenu", 32u);
}   // namespace f4m_142a67c90
