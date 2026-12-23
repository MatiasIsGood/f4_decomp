// src/f4staging/f4blk_142a00000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a070b0
namespace f4m_142a070b0 {
// src: PC_PDB_2019 0x142a070b0: fCombatPathingSpeedValueSlowRun. One definition, two functions: its dynamic initializer 0x142a070b0 and its atexit
// destructor 0x142b8a610.
SettingT<GameSettingCollection> fCombatPathingSpeedValueSlowRun("fCombatPathingSpeedValueSlowRun", 1.66f);
}   // namespace f4m_142a070b0

// @f4 0x142a07120
namespace f4m_142a07120 {
// src: PC_PDB_2019 0x142a07120: fCombatPathingSpeedValueWalk. One definition, two functions: its dynamic initializer 0x142a07120 and its atexit
// destructor 0x142b8a650.
SettingT<GameSettingCollection> fCombatPathingSpeedValueWalk("fCombatPathingSpeedValueWalk", 1.0f);
}   // namespace f4m_142a07120

// @f4 0x142a07190
namespace f4m_142a07190 {
// src: PC_PDB_2019 0x142a07190: fCombatPathingStartRayCastPathDistance. One definition, two functions: its dynamic initializer 0x142a07190 and its atexit
// destructor 0x142b8a690.
SettingT<GameSettingCollection> fCombatPathingStartRayCastPathDistance("fCombatPathingStartRayCastPathDistance", 512.0f);
}   // namespace f4m_142a07190

// @f4 0x142a07350
namespace f4m_142a07350 {
// src: PC_PDB_2019 0x142a07350: fCombatPathingStraightPathIntervalDistance. One definition, two functions: its dynamic initializer 0x142a07350 and its atexit
// destructor 0x142b8a790.
SettingT<GameSettingCollection> fCombatPathingStraightPathIntervalDistance("fCombatPathingStraightPathIntervalDistance", 32.0f);
}   // namespace f4m_142a07350

// @f4 0x142a07eb0
namespace f4m_142a07eb0 {
// src: PC_PDB_2019 0x142a07eb0: fCombatPositionAngleBuffer. One definition, two functions: its dynamic initializer 0x142a07eb0 and its atexit
// destructor 0x142b8ae10.
SettingT<GameSettingCollection> fCombatPositionAngleBuffer("fCombatPositionAngleBuffer", 0.25f);
}   // namespace f4m_142a07eb0
