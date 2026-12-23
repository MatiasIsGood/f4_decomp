// src/f4staging/f4blk_142bc0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bc0040
namespace f4m_142bc0040 {
// src: PC_PDB_2019 0x142a694b0: fRefractionWaterPlaneBias. One definition, two functions: its dynamic initializer 0x142a694b0 and its atexit
// destructor 0x142bc0040.
SettingT<INISettingCollection> fRefractionWaterPlaneBias("fRefractionWaterPlaneBias:Water", 3.0f);
}   // namespace f4m_142bc0040

// @f4 0x142bc0080
namespace f4m_142bc0080 {
// src: PC_PDB_2019 0x142a69560: sSurfaceTexture. One definition, two functions: its dynamic initializer 0x142a69560 and its atexit
// destructor 0x142bc0080.
SettingT<INISettingCollection> sSurfaceTexture("sSurfaceTexture:Water", "water");
}   // namespace f4m_142bc0080
