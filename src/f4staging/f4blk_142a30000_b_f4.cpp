// src/f4staging/f4blk_142a30000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a3b490
namespace f4m_142a3b490 {
// src: PC_PDB_2019 0x142a3b490: fShockCastVOffset. One definition, two functions: its dynamic initializer 0x142a3b490 and its atexit
// destructor 0x142ba8720.
SettingT<GameSettingCollection> fShockCastVOffset("fShockCastVOffset", -5.0f);
}   // namespace f4m_142a3b490

// @f4 0x142a3bfc0
namespace f4m_142a3bfc0 {
// src: PC_PDB_2019 0x142a3bfc0: iCommonSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3bfc0 and its atexit
// destructor 0x142ba8d60.
SettingT<GameSettingCollection> iCommonSoulActorLevel("iCommonSoulActorLevel", 8);
}   // namespace f4m_142a3bfc0
