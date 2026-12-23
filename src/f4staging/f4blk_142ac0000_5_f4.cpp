// src/f4staging/f4blk_142ac0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac5010
namespace f4m_142ac5010 {
// src: PC_PDB_2019 0x142ac5010: bApplyCameraNodeAnimations_G. One definition, two functions: its dynamic initializer 0x142ac5010 and its atexit
// destructor 0x142bef8d0.
SettingT<INISettingCollection> bApplyCameraNodeAnimations_G("bApplyCameraNodeAnimations:Camera", true);
}   // namespace f4m_142ac5010

// @f4 0x142ac5070
namespace f4m_142ac5070 {
// src: PC_PDB_2019 0x142ac5070: bReturnTo1stPersonFromVanity. One definition, two functions: its dynamic initializer 0x142ac5070 and its atexit
// destructor 0x142bef910.
SettingT<INISettingCollection> bReturnTo1stPersonFromVanity("bReturnTo1stPersonFromVanity:Camera", false);
}   // namespace f4m_142ac5070

// @f4 0x142ac5cd0
namespace f4m_142ac5cd0 {
// src: PC_PDB_2019 0x142ac5cd0: fThumbstickZoomSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5cd0 and its atexit
// destructor 0x142beffe0.
SettingT<INISettingCollection> fThumbstickZoomSpeed_G("fThumbstickZoomSpeed:Camera", 0.05f);
}   // namespace f4m_142ac5cd0

// @f4 0x142ac5e20
namespace f4m_142ac5e20 {
// src: PC_PDB_2019 0x142ac5e20: fVertibirdVanityModeMaxDist_G. One definition, two functions: its dynamic initializer 0x142ac5e20 and its atexit
// destructor 0x142bf00a0.
SettingT<INISettingCollection> fVertibirdVanityModeMaxDist_G("fVertibirdVanityModeMaxDist:Camera", 2000.0f);
}   // namespace f4m_142ac5e20
