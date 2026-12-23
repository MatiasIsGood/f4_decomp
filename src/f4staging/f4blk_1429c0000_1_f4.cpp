// src/f4staging/f4blk_1429c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429c1060
namespace f4m_1429c1060 {
// src: PC_PDB_2019 0x1429c1060: fDefaultSplineColorR. One definition, two functions: its dynamic initializer 0x1429c1060 and its atexit
// destructor 0x142b628b0.
SettingT<INISettingCollection> fDefaultSplineColorR("fDefaultSplineColorR:General", 0.1f);
}   // namespace f4m_1429c1060

// @f4 0x1429c10d0
namespace f4m_1429c10d0 {
// src: PC_PDB_2019 0x1429c10d0: fDefaultSplineFlexibility. One definition, two functions: its dynamic initializer 0x1429c10d0 and its atexit
// destructor 0x142b628f0.
SettingT<INISettingCollection> fDefaultSplineFlexibility("fDefaultSplineFlexibility:General", 0.0f);
}   // namespace f4m_1429c10d0

// @f4 0x1429c1140
namespace f4m_1429c1140 {
// src: PC_PDB_2019 0x1429c1140: fDefaultSplineWindSensibility. One definition, two functions: its dynamic initializer 0x1429c1140 and its atexit
// destructor 0x142b62930.
SettingT<INISettingCollection> fDefaultSplineWindSensibility("fDefaultSplineWindSensibility:General", 0.0f);
}   // namespace f4m_1429c1140

// @f4 0x1429c1710
namespace f4m_1429c1710 {
// src: PC_PDB_2019 0x1429c1710: fHazardMinimumSpawnInterval. One definition, two functions: its dynamic initializer 0x1429c1710 and its atexit
// destructor 0x142b62ca0.
SettingT<GameSettingCollection> fHazardMinimumSpawnInterval("fHazardMinimumSpawnInterval", 0.1f);
}   // namespace f4m_1429c1710
