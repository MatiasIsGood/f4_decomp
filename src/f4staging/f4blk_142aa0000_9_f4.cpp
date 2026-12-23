// src/f4staging/f4blk_142aa0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa9e20
namespace f4m_142aa9e20 {
// src: PC_PDB_2019 0x142aa9e20: bAllowFlyMountedLiveFastTravel. One definition, two functions: its dynamic initializer 0x142aa9e20 and its atexit
// destructor 0x142be03c0.
SettingT<INISettingCollection> bAllowFlyMountedLiveFastTravel("bAllowFlyMountedLiveFastTravel:GamePlay", true);
}   // namespace f4m_142aa9e20

// @f4 0x142aa9e80
namespace f4m_142aa9e80 {
// src: PC_PDB_2019 0x142aa9e80: bAllowHavokGrabTheLiving. One definition, two functions: its dynamic initializer 0x142aa9e80 and its atexit
// destructor 0x142be0400.
SettingT<INISettingCollection> bAllowHavokGrabTheLiving("bAllowHavokGrabTheLiving:GamePlay", false);
}   // namespace f4m_142aa9e80

// @f4 0x142aa9ee0
namespace f4m_142aa9ee0 {
// src: PC_PDB_2019 0x142aa9ee0: bDampenFirstPlayerControlsSC. One definition, two functions: its dynamic initializer 0x142aa9ee0 and its atexit
// destructor 0x142be0440.
SettingT<INISettingCollection> bDampenFirstPlayerControlsSC("bDampenFirstPlayerControls:Controls", true);
}   // namespace f4m_142aa9ee0

// @f4 0x142aa9f40
namespace f4m_142aa9f40 {
// src: PC_PDB_2019 0x142aa9f40: bDampenThirdPlayerControlsSC. One definition, two functions: its dynamic initializer 0x142aa9f40 and its atexit
// destructor 0x142be0480.
SettingT<INISettingCollection> bDampenThirdPlayerControlsSC("bDampenThirdPlayerControls:Controls", true);
}   // namespace f4m_142aa9f40
