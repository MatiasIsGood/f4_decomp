// src/f4staging/f4blk_142b40000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4b010
namespace f4m_142b4b010 {
// src: PC_PDB_2019 0x142b4b010: bImageSpace. One definition, two functions: its dynamic initializer 0x142b4b010 and its atexit
// destructor 0x142c08c60.
SettingT<INISettingCollection> bImageSpace("bImageSpaceEffects:Display", true);
}   // namespace f4m_142b4b010

// @f4 0x142b4b220
namespace f4m_142b4b220 {
// src: PC_PDB_2019 0x142b4b220: sAntiAliasing. One definition, two functions: its dynamic initializer 0x142b4b220 and its atexit
// destructor 0x142c08da0.
SettingT<INIPrefSettingCollection> sAntiAliasing("sAntiAliasing:Display", "TAA");
}   // namespace f4m_142b4b220

// @f4 0x142b4b5c0
namespace f4m_142b4b5c0 {
// src: PC_PDB_2019 0x142b4b5c0: bEnableWetnessMaterials. One definition, two functions: its dynamic initializer 0x142b4b5c0 and its atexit
// destructor 0x142c08fb0.
SettingT<INIPrefSettingCollection> bEnableWetnessMaterials("bEnableWetnessMaterials:Display", true);
}   // namespace f4m_142b4b5c0

// @f4 0x142b4b8a0
namespace f4m_142b4b8a0 {
// src: PC_PDB_2019 0x142b4b8a0: bDefaultLandscape_WetnessControl_UseScreenSpaceReflections. One definition, two functions: its dynamic initializer 0x142b4b8a0 and its atexit
// destructor 0x142c091d0.
SettingT<INISettingCollection> bDefaultLandscape_WetnessControl_UseScreenSpaceReflections("bDefaultLandscape_WetnessControl_UseScreenSpaceReflections", true);
}   // namespace f4m_142b4b8a0

// @f4 0x142b4bec0
namespace f4m_142b4bec0 {
// src: PC_PDB_2019 0x142b4bec0: bMeshCombinerMaterialComparison. One definition, two functions: its dynamic initializer 0x142b4bec0 and its atexit
// destructor 0x142c094f0.
SettingT<INISettingCollection> bMeshCombinerMaterialComparison("bMeshCombinerMaterialComparison:Display", false);
}   // namespace f4m_142b4bec0
