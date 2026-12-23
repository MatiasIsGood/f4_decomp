// src/f4staging/f4blk_142b40000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b49cd0
namespace f4m_142b49cd0 {
// src: PC_PDB_2019 0x142b49cd0: bScreenSpaceReflections. One definition, two functions: its dynamic initializer 0x142b49cd0 and its atexit
// destructor 0x142c08070.
SettingT<INIPrefSettingCollection> bScreenSpaceReflections("bScreenSpaceReflections:LightingShader", true);
}   // namespace f4m_142b49cd0

// @f4 0x142b49d30
namespace f4m_142b49d30 {
// src: PC_PDB_2019 0x142b49d30: bScreenSpaceSubsurfaceScattering. One definition, two functions: its dynamic initializer 0x142b49d30 and its atexit
// destructor 0x142c080b0.
SettingT<INIPrefSettingCollection> bScreenSpaceSubsurfaceScattering("bScreenSpaceSubsurfaceScattering:LightingShader", true);
}   // namespace f4m_142b49d30
