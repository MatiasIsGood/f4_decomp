// src/f4staging/f4blk_142ac0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac4640
namespace f4m_142ac4640 {
// src: PC_PDB_2019 0x142ac4640: bDisableAutoVanityMode_G. One definition, two functions: its dynamic initializer 0x142ac4640 and its atexit
// destructor 0x142bef390.
SettingT<INISettingCollection> bDisableAutoVanityMode_G("bDisableAutoVanityMode:Camera", false);
}   // namespace f4m_142ac4640

// @f4 0x142ac46a0
namespace f4m_142ac46a0 {
// src: PC_PDB_2019 0x142ac46a0: bForceAutoVanityMode_G. One definition, two functions: its dynamic initializer 0x142ac46a0 and its atexit
// destructor 0x142bef3d0.
SettingT<INISettingCollection> bForceAutoVanityMode_G("bForceAutoVanityMode:Camera", false);
}   // namespace f4m_142ac46a0

// @f4 0x142ac4b10
namespace f4m_142ac4b10 {
// src: PC_PDB_2019 0x142ac4b10: fLookingSpeed_G. One definition, two functions: its dynamic initializer 0x142ac4b10 and its atexit
// destructor 0x142bef650.
SettingT<INISettingCollection> fLookingSpeed_G("fLookingSpeed:Camera", 0.1f);
}   // namespace f4m_142ac4b10

// @f4 0x142ac4ce0
namespace f4m_142ac4ce0 {
// src: PC_PDB_2019 0x142ac4ce0: iAnimatedTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4ce0 and its atexit
// destructor 0x142bef710.
SettingT<INISettingCollection> iAnimatedTransitionMillis_G("iAnimatedTransitionMillis:Camera", 1000);
}   // namespace f4m_142ac4ce0

// @f4 0x142ac4d40
namespace f4m_142ac4d40 {
// src: PC_PDB_2019 0x142ac4d40: iBleedoutTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4d40 and its atexit
// destructor 0x142bef750.
SettingT<INISettingCollection> iBleedoutTransitionMillis_G("iBleedoutTransitionMillis:Camera", 500);
}   // namespace f4m_142ac4d40

// @f4 0x142ac4da0
namespace f4m_142ac4da0 {
// src: PC_PDB_2019 0x142ac4da0: iDialogueTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4da0 and its atexit
// destructor 0x142bef790.
SettingT<INISettingCollection> iDialogueTransitionMillis_G("iDialogueTransitionMillis:Camera", 500);
}   // namespace f4m_142ac4da0

// @f4 0x142ac4e00
namespace f4m_142ac4e00 {
// src: PC_PDB_2019 0x142ac4e00: iHorseTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4e00 and its atexit
// destructor 0x142bef7d0.
SettingT<INISettingCollection> iHorseTransitionMillis_G("iHorseTransitionMillis:Camera", 500);
}   // namespace f4m_142ac4e00
