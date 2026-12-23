// src/f4staging/f4blk_142a20000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a20230
namespace f4m_142a20230 {
// src: PC_PDB_2019 0x142a20230: fKnockbackTime. One definition, two functions: its dynamic initializer 0x142a20230 and its atexit
// destructor 0x142b98a30.
SettingT<GameSettingCollection> fKnockbackTime("fKnockbackTime", 1.0f);
}   // namespace f4m_142a20230

// @f4 0x142a20dd0
namespace f4m_142a20dd0 {
// src: PC_PDB_2019 0x142a20dd0: fMinesDelayMin. One definition, two functions: its dynamic initializer 0x142a20dd0 and its atexit
// destructor 0x142b990b0.
SettingT<GameSettingCollection> fMinesDelayMin("fMinesDelayMin", 0.1f);
}   // namespace f4m_142a20dd0
