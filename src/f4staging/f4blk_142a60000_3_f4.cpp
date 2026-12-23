// src/f4staging/f4blk_142a60000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a63f90
namespace f4m_142a63f90 {
// src: PC_PDB_2019 0x142a63f90: bBackgroundInitializeGeometryDecals. One definition, two functions: its dynamic initializer 0x142a63f90 and its atexit
// destructor 0x142bbd430.
SettingT<INISettingCollection> bBackgroundInitializeGeometryDecals("bBackgroundInitializeGeometryDecals:Decals", true);
}   // namespace f4m_142a63f90
