// src/f4staging/f4blk_142c00000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c04040
namespace f4m_142c04040 {
// src: PC_PDB_2019 0x142b40480: fDefaultTangentSmoothingFactorC. One definition, two functions: its dynamic initializer 0x142b40480 and its atexit
// destructor 0x142c04040.
SettingT<INISettingCollection> fDefaultTangentSmoothingFactorC("fDefaultTangentSmoothingFactor:Pathfinding", 1.0f);
}   // namespace f4m_142c04040
