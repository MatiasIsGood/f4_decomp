// src/f4staging/f4blk_142bb0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bbf030
namespace f4m_142bbf030 {
// src: PC_PDB_2019 0x142a67a70: fBlockMaximumDistance. One definition, two functions: its dynamic initializer 0x142a67a70 and its atexit
// destructor 0x142bbf030.
SettingT<INIPrefSettingCollection> fBlockMaximumDistance("fBlockMaximumDistance:TerrainManager", 161232.0f);
}   // namespace f4m_142bbf030

// @f4 0x142bbf0b0
namespace f4m_142bbf0b0 {
// src: PC_PDB_2019 0x142a67b50: fSplitDistanceMult. One definition, two functions: its dynamic initializer 0x142a67b50 and its atexit
// destructor 0x142bbf0b0.
SettingT<INIPrefSettingCollection> fSplitDistanceMult("fSplitDistanceMult:TerrainManager", 0.75f);
}   // namespace f4m_142bbf0b0

// @f4 0x142bbf130
namespace f4m_142bbf130 {
// src: PC_PDB_2019 0x142a67c30: uLockedObjectMapLOD. One definition, two functions: its dynamic initializer 0x142a67c30 and its atexit
// destructor 0x142bbf130.
SettingT<INISettingCollection> uLockedObjectMapLOD("uLockedObjectMapLOD:MapMenu", 16u);
}   // namespace f4m_142bbf130

// @f4 0x142bbf170
namespace f4m_142bbf170 {
// src: PC_PDB_2019 0x142a67c90: uLockedTerrainLOD. One definition, two functions: its dynamic initializer 0x142a67c90 and its atexit
// destructor 0x142bbf170.
SettingT<INISettingCollection> uLockedTerrainLOD("uLockedTerrainLOD:MapMenu", 32u);
}   // namespace f4m_142bbf170

// @f4 0x142bbf5b0
namespace f4m_142bbf5b0 {
// src: PC_PDB_2019 0x142a682f0: fFloatingObjectBobbingForceMultiplier. One definition, two functions: its dynamic initializer 0x142a682f0 and its atexit
// destructor 0x142bbf5b0.
SettingT<INISettingCollection> fFloatingObjectBobbingForceMultiplier("fFloatingObjectBobbingForceMultiplier:Havok", 0.1f);
}   // namespace f4m_142bbf5b0

// @f4 0x142bbf5f0
namespace f4m_142bbf5f0 {
// src: PC_PDB_2019 0x142a68360: fFloatingObjectClampOffsetForceDistanceFromCenter. One definition, two functions: its dynamic initializer 0x142a68360 and its atexit
// destructor 0x142bbf5f0.
SettingT<INISettingCollection> fFloatingObjectClampOffsetForceDistanceFromCenter("fFloatingObjectClampOffsetForceDistanceFromCenter:Havok", 0.1f);
}   // namespace f4m_142bbf5f0

// @f4 0x142bbf630
namespace f4m_142bbf630 {
// src: PC_PDB_2019 0x142a683d0: fFloatingObjectFlattenedPrecisionMod. One definition, two functions: its dynamic initializer 0x142a683d0 and its atexit
// destructor 0x142bbf630.
SettingT<INISettingCollection> fFloatingObjectFlattenedPrecisionMod("fFloatingObjectFlattenedPrecisionMod:Havok", 0.01f);
}   // namespace f4m_142bbf630

// @f4 0x142bbf670
namespace f4m_142bbf670 {
// src: PC_PDB_2019 0x142a68440: fFloatingObjectStartBobAtSubmergedPercent. One definition, two functions: its dynamic initializer 0x142a68440 and its atexit
// destructor 0x142bbf670.
SettingT<INISettingCollection> fFloatingObjectStartBobAtSubmergedPercent("fFloatingObjectStartBobAtSubmergedPercent:Havok", 0.25f);
}   // namespace f4m_142bbf670

// @f4 0x142bbf6b0
namespace f4m_142bbf6b0 {
// src: PC_PDB_2019 0x142a68510: fWaterGravityFactor. One definition, two functions: its dynamic initializer 0x142a68510 and its atexit
// destructor 0x142bbf6b0.
SettingT<INISettingCollection> fWaterGravityFactor("fWaterGravityFactor:Havok", 0.1f);
}   // namespace f4m_142bbf6b0
