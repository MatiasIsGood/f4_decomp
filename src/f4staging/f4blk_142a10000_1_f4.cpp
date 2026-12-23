// src/f4staging/f4blk_142a10000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a11450
namespace f4m_142a11450 {
// src: PC_PDB_2019 0x142a11450: fCombatTargetSelectorScoreDistanceMax. One definition, two functions: its dynamic initializer 0x142a11450 and its atexit
// destructor 0x142b90390.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreDistanceMax("fCombatTargetSelectorScoreDistanceMax", 1000.0f);
}   // namespace f4m_142a11450

// @f4 0x142a114c0
namespace f4m_142a114c0 {
// src: PC_PDB_2019 0x142a114c0: fCombatTargetSelectorScoreDistanceMin. One definition, two functions: its dynamic initializer 0x142a114c0 and its atexit
// destructor 0x142b903d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreDistanceMin("fCombatTargetSelectorScoreDistanceMin", 1250.0f);
}   // namespace f4m_142a114c0

// @f4 0x142a11530
namespace f4m_142a11530 {
// src: PC_PDB_2019 0x142a11530: fCombatTargetSelectorScoreFocusTarget. One definition, two functions: its dynamic initializer 0x142a11530 and its atexit
// destructor 0x142b90410.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreFocusTarget("fCombatTargetSelectorScoreFocusTarget", -500.0f);
}   // namespace f4m_142a11530

// @f4 0x142a115a0
namespace f4m_142a115a0 {
// src: PC_PDB_2019 0x142a115a0: fCombatTargetSelectorScoreLastKnownTime. One definition, two functions: its dynamic initializer 0x142a115a0 and its atexit
// destructor 0x142b90450.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreLastKnownTime("fCombatTargetSelectorScoreLastKnownTime", -1.0f);
}   // namespace f4m_142a115a0

// @f4 0x142a11610
namespace f4m_142a11610 {
// src: PC_PDB_2019 0x142a11610: fCombatTargetSelectorScorePreferredTarget. One definition, two functions: its dynamic initializer 0x142a11610 and its atexit
// destructor 0x142b90490.
SettingT<GameSettingCollection> fCombatTargetSelectorScorePreferredTarget("fCombatTargetSelectorScorePreferredTarget", 10000.0f);
}   // namespace f4m_142a11610

// @f4 0x142a11680
namespace f4m_142a11680 {
// src: PC_PDB_2019 0x142a11680: fCombatTargetSelectorScoreTargetBehind. One definition, two functions: its dynamic initializer 0x142a11680 and its atexit
// destructor 0x142b904d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetBehind("fCombatTargetSelectorScoreTargetBehind ", 100.0f);
}   // namespace f4m_142a11680

// @f4 0x142a11760
namespace f4m_142a11760 {
// src: PC_PDB_2019 0x142a11760: fCombatTargetSelectorScoreTargetDirection. One definition, two functions: its dynamic initializer 0x142a11760 and its atexit
// destructor 0x142b90550.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetDirection("fCombatTargetSelectorScoreTargetDirection", 100.0f);
}   // namespace f4m_142a11760

// @f4 0x142a11840
namespace f4m_142a11840 {
// src: PC_PDB_2019 0x142a11840: fCombatTargetSelectorScoreTargetEngaged. One definition, two functions: its dynamic initializer 0x142a11840 and its atexit
// destructor 0x142b905d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetEngaged("fCombatTargetSelectorScoreTargetEngaged", 100.0f);
}   // namespace f4m_142a11840

// @f4 0x142a118b0
namespace f4m_142a118b0 {
// src: PC_PDB_2019 0x142a118b0: fCombatTargetSelectorScoreTargetFleeing. One definition, two functions: its dynamic initializer 0x142a118b0 and its atexit
// destructor 0x142b90610.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetFleeing("fCombatTargetSelectorScoreTargetFleeing", -500.0f);
}   // namespace f4m_142a118b0

// @f4 0x142a11920
namespace f4m_142a11920 {
// src: PC_PDB_2019 0x142a11920: fCombatTargetSelectorScoreTargetMountedMelee. One definition, two functions: its dynamic initializer 0x142a11920 and its atexit
// destructor 0x142b90650.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetMountedMelee("fCombatTargetSelectorScoreTargetMountedMelee", -1000.0f);
}   // namespace f4m_142a11920

// @f4 0x142a11990
namespace f4m_142a11990 {
// src: PC_PDB_2019 0x142a11990: fCombatTargetSelectorScoreTargetSharedBonus. One definition, two functions: its dynamic initializer 0x142a11990 and its atexit
// destructor 0x142b90690.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetSharedBonus("fCombatTargetSelectorScoreTargetSharedBonus", 50.0f);
}   // namespace f4m_142a11990

// @f4 0x142a11a00
namespace f4m_142a11a00 {
// src: PC_PDB_2019 0x142a11a00: fCombatTargetSelectorScoreTargetSharedPenalty. One definition, two functions: its dynamic initializer 0x142a11a00 and its atexit
// destructor 0x142b906d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetSharedPenalty("fCombatTargetSelectorScoreTargetSharedPenalty", -100.0f);
}   // namespace f4m_142a11a00

// @f4 0x142a11a70
namespace f4m_142a11a70 {
// src: PC_PDB_2019 0x142a11a70: fCombatTargetSelectorScoreTargetSpaceInvalid. One definition, two functions: its dynamic initializer 0x142a11a70 and its atexit
// destructor 0x142b90710.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetSpaceInvalid("fCombatTargetSelectorScoreTargetSpaceInvalid", -2500.0f);
}   // namespace f4m_142a11a70
