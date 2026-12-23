// src/f4staging/f4blk_1429f0000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429fe830
namespace f4m_1429fe830 {
// src: PC_PDB_2019 0x1429fe830: fCombatFindPartnerPathingScoreMult. One definition, two functions: its dynamic initializer 0x1429fe830 and its atexit
// destructor 0x142b85810.
SettingT<GameSettingCollection> fCombatFindPartnerPathingScoreMult("fCombatFindPartnerPathingScoreMult", 0.25f);
}   // namespace f4m_1429fe830
