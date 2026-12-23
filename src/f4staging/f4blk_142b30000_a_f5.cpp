// src/f4staging/f4blk_142b30000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3a500
namespace f4m_142b3a500 {
// src: PC_PDB_2019 0x142b3a500: fTweenerAnimDurationOffsetS. One definition, two functions: its dynamic initializer 0x142b3a500 and its atexit
// destructor 0x142c02670.
SettingT<INISettingCollection> fTweenerAnimDurationOffsetS("fTweenerAnimDurationOffset:Pathfinding", 0.1f);
}   // namespace f4m_142b3a500

// @f4 0x142b3a770
namespace f4m_142b3a770 {
// src: PC_PDB_2019 0x142b3a770: fMinimalUsePathingCostSC. One definition, two functions: its dynamic initializer 0x142b3a770 and its atexit
// destructor 0x142c02700.
SettingT<INISettingCollection> fMinimalUsePathingCostSC("fMinimalUsePathingCost:Pathfinding", 409600.0f);
}   // namespace f4m_142b3a770

// @f4 0x142b3ac30
namespace f4m_142b3ac30 {
// src: PC_PDB_2019 0x142b3ac30: fBackPedalAngle. One definition, two functions: its dynamic initializer 0x142b3ac30 and its atexit
// destructor 0x142c027d0.
SettingT<INISettingCollection> fBackPedalAngle("fBackPedalAngle:Pathfinding", 160.0f);
}   // namespace f4m_142b3ac30
