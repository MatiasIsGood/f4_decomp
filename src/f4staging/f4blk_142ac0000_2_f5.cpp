// src/f4staging/f4blk_142ac0000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac2710
namespace f4m_142ac2710 {
// src: PC_PDB_2019 0x142ac2710: fAutoVanityIncrement_G. One definition, two functions: its dynamic initializer 0x142ac2710 and its atexit
// destructor 0x142bee4e0.
SettingT<INISettingCollection> fAutoVanityIncrement_G("fAutoVanityIncrement:Camera", 0.3f);
}   // namespace f4m_142ac2710

// @f4 0x142ac27a0
namespace f4m_142ac27a0 {
// src: PC_PDB_2019 0x142ac27a0: fDefaultAutoVanityZoom_G. One definition, two functions: its dynamic initializer 0x142ac27a0 and its atexit
// destructor 0x142bee520.
SettingT<INISettingCollection> fDefaultAutoVanityZoom_G("fDefaultAutoVanityZoom:Camera", 300.0f);
}   // namespace f4m_142ac27a0

// @f4 0x142ac2cc0
namespace f4m_142ac2cc0 {
// src: PC_PDB_2019 0x142ac2cc0: f1st3rdSwitchDelay_G. One definition, two functions: its dynamic initializer 0x142ac2cc0 and its atexit
// destructor 0x142bee730.
SettingT<INISettingCollection> f1st3rdSwitchDelay_G("f1st3rdSwitchDelay:Camera", 0.25f);
}   // namespace f4m_142ac2cc0

// @f4 0x142ac2d30
namespace f4m_142ac2d30 {
// src: PC_PDB_2019 0x142ac2d30: f1stHorzDampeningSpringConstant_G. One definition, two functions: its dynamic initializer 0x142ac2d30 and its atexit
// destructor 0x142bee770.
SettingT<INISettingCollection> f1stHorzDampeningSpringConstant_G("f1stHorzDampeningSpringConstant:Camera", 0.0001f);
}   // namespace f4m_142ac2d30

// @f4 0x142ac2da0
namespace f4m_142ac2da0 {
// src: PC_PDB_2019 0x142ac2da0: f1stHorzDampeningVelocityDampening_G. One definition, two functions: its dynamic initializer 0x142ac2da0 and its atexit
// destructor 0x142bee7b0.
SettingT<INISettingCollection> f1stHorzDampeningVelocityDampening_G("f1stHorzDampeningVelocityDampening:Camera", 0.4f);
}   // namespace f4m_142ac2da0

// @f4 0x142ac2e10
namespace f4m_142ac2e10 {
// src: PC_PDB_2019 0x142ac2e10: f1stPitchOffsetMouseFollowSpeed. One definition, two functions: its dynamic initializer 0x142ac2e10 and its atexit
// destructor 0x142bee7f0.
SettingT<INISettingCollection> f1stPitchOffsetMouseFollowSpeed("f1stPitchOffsetMouseFollowSpeed:Camera", 15.0f);
}   // namespace f4m_142ac2e10

// @f4 0x142ac2e80
namespace f4m_142ac2e80 {
// src: PC_PDB_2019 0x142ac2e80: f1stPitchOffsetMouseMaxLag. One definition, two functions: its dynamic initializer 0x142ac2e80 and its atexit
// destructor 0x142bee830.
SettingT<INISettingCollection> f1stPitchOffsetMouseMaxLag("f1stPitchOffsetMouseMaxLag:Camera", 4.0f);
}   // namespace f4m_142ac2e80

// @f4 0x142ac2ef0
namespace f4m_142ac2ef0 {
// src: PC_PDB_2019 0x142ac2ef0: f1stPitchOffsetMultOffAccel_G. One definition, two functions: its dynamic initializer 0x142ac2ef0 and its atexit
// destructor 0x142bee870.
SettingT<INISettingCollection> f1stPitchOffsetMultOffAccel_G("f1stPitchOffsetMultOffAccel:Camera", 1.0f);
}   // namespace f4m_142ac2ef0

// @f4 0x142ac2f60
namespace f4m_142ac2f60 {
// src: PC_PDB_2019 0x142ac2f60: f1stPitchOffsetMultOffMaxSpeed_G. One definition, two functions: its dynamic initializer 0x142ac2f60 and its atexit
// destructor 0x142bee8b0.
SettingT<INISettingCollection> f1stPitchOffsetMultOffMaxSpeed_G("f1stPitchOffsetMultOffMaxSpeed:Camera", 1.0f);
}   // namespace f4m_142ac2f60

// @f4 0x142ac2fd0
namespace f4m_142ac2fd0 {
// src: PC_PDB_2019 0x142ac2fd0: f1stPitchOffsetMultOnAccel_G. One definition, two functions: its dynamic initializer 0x142ac2fd0 and its atexit
// destructor 0x142bee8f0.
SettingT<INISettingCollection> f1stPitchOffsetMultOnAccel_G("f1stPitchOffsetMultOnAccel:Camera", 0.5f);
}   // namespace f4m_142ac2fd0
