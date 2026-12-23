// src/f4staging/f4blk_1429d0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429d45e0
namespace f4m_1429d45e0 {
// src: PC_PDB_2019 0x1429d45e0: uQuestTargetRepathInterval. One definition, two functions: its dynamic initializer 0x1429d45e0 and its atexit
// destructor 0x142b6da20.
SettingT<GameSettingCollection> uQuestTargetRepathInterval("uQuestTargetRepathInterval", 5u);
}   // namespace f4m_1429d45e0
