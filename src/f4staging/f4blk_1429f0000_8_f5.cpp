// src/f4staging/f4blk_1429f0000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429f84e0
namespace f4m_1429f84e0 {
// src: PC_PDB_2019 0x1429f84e0: fCombatCoverFlankRestrictionTime. One definition, two functions: its dynamic initializer 0x1429f84e0 and its atexit
// destructor 0x142b81f50.
SettingT<GameSettingCollection> fCombatCoverFlankRestrictionTime("fCombatCoverFlankRestrictionTime", 15.0f);
}   // namespace f4m_1429f84e0

// @f4 0x1429f87f0
namespace f4m_1429f87f0 {
// src: PC_PDB_2019 0x1429f87f0: fCombatCoverFlankThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f87f0 and its atexit
// destructor 0x142b82110.
SettingT<GameSettingCollection> fCombatCoverFlankThreatenedBonus("fCombatCoverFlankThreatenedBonus", 0.33f);
}   // namespace f4m_1429f87f0

// @f4 0x1429f8860
namespace f4m_1429f8860 {
// src: PC_PDB_2019 0x1429f8860: fCombatCoverGoalHeuristicCoverRankMult. One definition, two functions: its dynamic initializer 0x1429f8860 and its atexit
// destructor 0x142b82150.
SettingT<GameSettingCollection> fCombatCoverGoalHeuristicCoverRankMult("fCombatCoverGoalHeuristicCoverRankMult", 32.0f);
}   // namespace f4m_1429f8860
