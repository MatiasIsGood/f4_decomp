// src/f4staging/f4blk_142ac0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac2870
namespace f4m_142ac2870 {
// src: PC_PDB_2019 0x142ac2870: fVertibirdAutoVanityZoom_G. One definition, two functions: its dynamic initializer 0x142ac2870 and its atexit
// destructor 0x142bee560.
SettingT<INISettingCollection> fVertibirdAutoVanityZoom_G("fVertibirdAutoVanityZoom:Camera", 975.0f);
}   // namespace f4m_142ac2870

// @f4 0x142ac2aa0
namespace f4m_142ac2aa0 {
// src: PC_PDB_2019 0x142ac2aa0: sDeathCameraEffect. One definition, two functions: its dynamic initializer 0x142ac2aa0 and its atexit
// destructor 0x142bee630.
SettingT<INISettingCollection> sDeathCameraEffect("sDeathCameraEffect:Audio", "MAGShoutSlowTimeActiveLP");
}   // namespace f4m_142ac2aa0
