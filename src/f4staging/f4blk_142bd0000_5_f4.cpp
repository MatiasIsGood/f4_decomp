// src/f4staging/f4blk_142bd0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bd5530
namespace f4m_142bd5530 {
// src: PC_PDB_2019 0x142a96aa0: bMagicDebug. One definition, two functions: its dynamic initializer 0x142a96aa0 and its atexit
// destructor 0x142bd5530.
SettingT<INISettingCollection> bMagicDebug("bMagicDebug:Combat", false);
}   // namespace f4m_142bd5530

// @f4 0x142bd5570
namespace f4m_142bd5570 {
// src: PC_PDB_2019 0x142a96b20: fMagicTargetLocationExtraLargeActorRadius. One definition, two functions: its dynamic initializer 0x142a96b20 and its atexit
// destructor 0x142bd5570.
SettingT<INISettingCollection> fMagicTargetLocationExtraLargeActorRadius("fMagicTargetLocationExtraLargeActorRadius:Gameplay", 256.0f);
}   // namespace f4m_142bd5570

// @f4 0x142bd55b0
namespace f4m_142bd55b0 {
// src: PC_PDB_2019 0x142a96b90: fMagicTargetLocationNormalActorRadius. One definition, two functions: its dynamic initializer 0x142a96b90 and its atexit
// destructor 0x142bd55b0.
SettingT<INISettingCollection> fMagicTargetLocationNormalActorRadius("fMagicTargetLocationNormalActorRadius:Gameplay", 32.0f);
}   // namespace f4m_142bd55b0
