// src/f4staging/f4blk_142a60000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a66be0
namespace f4m_142a66be0 {
// src: PC_PDB_2019 0x142a66be0: fFlightLandingSearchRadiusBaseDefault. One definition, two functions: its dynamic initializer 0x142a66be0 and its atexit
// destructor 0x142bbe7a0.
SettingT<INISettingCollection> fFlightLandingSearchRadiusBaseDefault("fFlightLandingSearchRadiusBaseDefault:Pathfinding", 550.0f);
}   // namespace f4m_142a66be0
