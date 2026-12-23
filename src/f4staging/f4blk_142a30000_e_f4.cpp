// src/f4staging/f4blk_142a30000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a3ec20
namespace f4m_142a3ec20 {
// src: PC_PDB_2019 0x142a3ec20: bEnableConsoleMenuDuringSurvival. One definition, two functions: its dynamic initializer 0x142a3ec20 and its atexit
// destructor 0x142ba9b30.
SettingT<GameSettingCollection> bEnableConsoleMenuDuringSurvival("bEnableConsoleMenuDuringSurvival", false);
}   // namespace f4m_142a3ec20

// @f4 0x142a3ee40
namespace f4m_142a3ee40 {
// src: PC_PDB_2019 0x142a3ee40: fCreditsScrollSpeed. One definition, two functions: its dynamic initializer 0x142a3ee40 and its atexit
// destructor 0x142ba9c70.
SettingT<GameSettingCollection> fCreditsScrollSpeed("fCreditsScrollSpeed", 1.0f);
}   // namespace f4m_142a3ee40
