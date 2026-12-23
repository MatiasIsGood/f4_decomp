// src/f4staging/f4blk_1429f0000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ff0f0
namespace f4m_1429ff0f0 {
// src: PC_PDB_2019 0x1429ff0f0: fCombatFlankingDistractChanceMin. One definition, two functions: its dynamic initializer 0x1429ff0f0 and its atexit
// destructor 0x142b85d10.
SettingT<GameSettingCollection> fCombatFlankingDistractChanceMin("fCombatFlankingDistractChanceMin", 0.33f);
}   // namespace f4m_1429ff0f0

// @f4 0x1429ff160
namespace f4m_1429ff160 {
// src: PC_PDB_2019 0x1429ff160: fCombatFlankingDistractDistanceMax. One definition, two functions: its dynamic initializer 0x1429ff160 and its atexit
// destructor 0x142b85d50.
SettingT<GameSettingCollection> fCombatFlankingDistractDistanceMax("fCombatFlankingDistractDistanceMax", 512.0f);
}   // namespace f4m_1429ff160

// @f4 0x1429ffda0
namespace f4m_1429ffda0 {
// src: PC_PDB_2019 0x1429ffda0: fCombatFlankingStepDistanceGoalMultMin. One definition, two functions: its dynamic initializer 0x1429ffda0 and its atexit
// destructor 0x142b86450.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceGoalMultMin("fCombatFlankingStepDistanceGoalMultMin", 0.1f);
}   // namespace f4m_1429ffda0
