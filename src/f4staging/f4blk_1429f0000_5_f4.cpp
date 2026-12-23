// src/f4staging/f4blk_1429f0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429f51b0
namespace f4m_1429f51b0 {
// src: PC_PDB_2019 0x1429f51b0: fCombatClusterDistanceMultSingleCluster. One definition, two functions: its dynamic initializer 0x1429f51b0 and its atexit
// destructor 0x142b80210.
SettingT<GameSettingCollection> fCombatClusterDistanceMultSingleCluster("fCombatClusterDistanceMultSingleCluster", 0.75f);
}   // namespace f4m_1429f51b0

// @f4 0x1429f5370
namespace f4m_1429f5370 {
// src: PC_PDB_2019 0x1429f5370: fCombatContinuousAttackInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f5370 and its atexit
// destructor 0x142b80310.
SettingT<GameSettingCollection> fCombatContinuousAttackInitialUpdateTime("fCombatContinuousAttackInitialUpdateTime", 2.0f);
}   // namespace f4m_1429f5370

// @f4 0x1429f53e0
namespace f4m_1429f53e0 {
// src: PC_PDB_2019 0x1429f53e0: fCombatContinuousAttackTime. One definition, two functions: its dynamic initializer 0x1429f53e0 and its atexit
// destructor 0x142b80350.
SettingT<GameSettingCollection> fCombatContinuousAttackTime("fCombatContinuousAttackTime", 1.5f);
}   // namespace f4m_1429f53e0

// @f4 0x1429f5680
namespace f4m_1429f5680 {
// src: PC_PDB_2019 0x1429f5680: fCombatCoverAdvanceChanceMax. One definition, two functions: its dynamic initializer 0x1429f5680 and its atexit
// destructor 0x142b804d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMax("fCombatCoverAdvanceChanceMax", 0.75f);
}   // namespace f4m_1429f5680

// @f4 0x1429f5990
namespace f4m_1429f5990 {
// src: PC_PDB_2019 0x1429f5990: fCombatCoverAdvanceOptimalRangeChanceMin. One definition, two functions: its dynamic initializer 0x1429f5990 and its atexit
// destructor 0x142b80690.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeChanceMin("fCombatCoverAdvanceOptimalRangeChanceMin", 1.0f);
}   // namespace f4m_1429f5990

// @f4 0x1429f5a00
namespace f4m_1429f5a00 {
// src: PC_PDB_2019 0x1429f5a00: fCombatCoverAdvanceOptimalRangeMult. One definition, two functions: its dynamic initializer 0x1429f5a00 and its atexit
// destructor 0x142b806d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMult("fCombatCoverAdvanceOptimalRangeMult", 0.75f);
}   // namespace f4m_1429f5a00

// @f4 0x1429f5c30
namespace f4m_1429f5c30 {
// src: PC_PDB_2019 0x1429f5c30: fCombatCoverAdvanceSearchRadiusOffset. One definition, two functions: its dynamic initializer 0x1429f5c30 and its atexit
// destructor 0x142b80810.
SettingT<GameSettingCollection> fCombatCoverAdvanceSearchRadiusOffset("fCombatCoverAdvanceSearchRadiusOffset", 256.0f);
}   // namespace f4m_1429f5c30

// @f4 0x1429f5ca0
namespace f4m_1429f5ca0 {
// src: PC_PDB_2019 0x1429f5ca0: fCombatCoverAdvanceTargetAimAngle. One definition, two functions: its dynamic initializer 0x1429f5ca0 and its atexit
// destructor 0x142b80850.
SettingT<GameSettingCollection> fCombatCoverAdvanceTargetAimAngle("fCombatCoverAdvanceTargetAimAngle", 30.0f);
}   // namespace f4m_1429f5ca0

// @f4 0x1429f5d10
namespace f4m_1429f5d10 {
// src: PC_PDB_2019 0x1429f5d10: fCombatCoverAdvanceThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f5d10 and its atexit
// destructor 0x142b80890.
SettingT<GameSettingCollection> fCombatCoverAdvanceThreatenedBonus("fCombatCoverAdvanceThreatenedBonus", 0.33f);
}   // namespace f4m_1429f5d10

// @f4 0x1429f5d80
namespace f4m_1429f5d80 {
// src: PC_PDB_2019 0x1429f5d80: fCombatCoverAimHeadingAngle. One definition, two functions: its dynamic initializer 0x1429f5d80 and its atexit
// destructor 0x142b808d0.
SettingT<GameSettingCollection> fCombatCoverAimHeadingAngle("fCombatCoverAimHeadingAngle", 65.0f);
}   // namespace f4m_1429f5d80

// @f4 0x1429f5df0
namespace f4m_1429f5df0 {
// src: PC_PDB_2019 0x1429f5df0: fCombatCoverAttackCheckAttackTime. One definition, two functions: its dynamic initializer 0x1429f5df0 and its atexit
// destructor 0x142b80910.
SettingT<GameSettingCollection> fCombatCoverAttackCheckAttackTime("fCombatCoverAttackCheckAttackTime", 0.25f);
}   // namespace f4m_1429f5df0

// @f4 0x1429f5e60
namespace f4m_1429f5e60 {
// src: PC_PDB_2019 0x1429f5e60: fCombatCoverAttackFailedMaxWaitTime. One definition, two functions: its dynamic initializer 0x1429f5e60 and its atexit
// destructor 0x142b80950.
SettingT<GameSettingCollection> fCombatCoverAttackFailedMaxWaitTime("fCombatCoverAttackFailedMaxWaitTime", 2.5f);
}   // namespace f4m_1429f5e60

// @f4 0x1429f5ed0
namespace f4m_1429f5ed0 {
// src: PC_PDB_2019 0x1429f5ed0: fCombatCoverAttackLocationInvalidAngleOffset. One definition, two functions: its dynamic initializer 0x1429f5ed0 and its atexit
// destructor 0x142b80990.
SettingT<GameSettingCollection> fCombatCoverAttackLocationInvalidAngleOffset("fCombatCoverAttackLocationInvalidAngleOffset", 10.0f);
}   // namespace f4m_1429f5ed0

// @f4 0x1429f5f40
namespace f4m_1429f5f40 {
// src: PC_PDB_2019 0x1429f5f40: fCombatCoverAttackLocationThreatenedAimAngle. One definition, two functions: its dynamic initializer 0x1429f5f40 and its atexit
// destructor 0x142b809d0.
SettingT<GameSettingCollection> fCombatCoverAttackLocationThreatenedAimAngle("fCombatCoverAttackLocationThreatenedAimAngle", 2.0f);
}   // namespace f4m_1429f5f40

// @f4 0x1429f5fb0
namespace f4m_1429f5fb0 {
// src: PC_PDB_2019 0x1429f5fb0: fCombatCoverAttackLocationThreatenedLastAttackTime. One definition, two functions: its dynamic initializer 0x1429f5fb0 and its atexit
// destructor 0x142b80a10.
SettingT<GameSettingCollection> fCombatCoverAttackLocationThreatenedLastAttackTime("fCombatCoverAttackLocationThreatenedLastAttackTime", 5.0f);
}   // namespace f4m_1429f5fb0
