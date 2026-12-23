// src/f4staging/f4blk_142a90000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a96aa0
namespace f4m_142a96aa0 {
// src: PC_PDB_2019 0x142a96aa0: bMagicDebug. One definition, two functions: its dynamic initializer 0x142a96aa0 and its atexit
// destructor 0x142bd5530.
SettingT<INISettingCollection> bMagicDebug("bMagicDebug:Combat", false);
}   // namespace f4m_142a96aa0

// @f4 0x142a96b90
namespace f4m_142a96b90 {
// src: PC_PDB_2019 0x142a96b90: fMagicTargetLocationNormalActorRadius. One definition, two functions: its dynamic initializer 0x142a96b90 and its atexit
// destructor 0x142bd55b0.
SettingT<INISettingCollection> fMagicTargetLocationNormalActorRadius("fMagicTargetLocationNormalActorRadius:Gameplay", 32.0f);
}   // namespace f4m_142a96b90
