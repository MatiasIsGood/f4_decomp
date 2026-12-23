// src/f4staging/f4blk_1429f0000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429f5060
namespace f4m_1429f5060 {
// src: PC_PDB_2019 0x1429f5060: fCombatClusterDistanceMultDefault. One definition, two functions: its dynamic initializer 0x1429f5060 and its atexit
// destructor 0x142b80150.
SettingT<GameSettingCollection> fCombatClusterDistanceMultDefault("fCombatClusterDistanceMultDefault", 1.0f);
}   // namespace f4m_1429f5060

// @f4 0x1429f50d0
namespace f4m_1429f50d0 {
// src: PC_PDB_2019 0x1429f50d0: fCombatClusterDistanceMultDoubleCluster. One definition, two functions: its dynamic initializer 0x1429f50d0 and its atexit
// destructor 0x142b80190.
SettingT<GameSettingCollection> fCombatClusterDistanceMultDoubleCluster("fCombatClusterDistanceMultDoubleCluster", 1.33f);
}   // namespace f4m_1429f50d0

// @f4 0x1429f5140
namespace f4m_1429f5140 {
// src: PC_PDB_2019 0x1429f5140: fCombatClusterDistanceMultSharedCluster. One definition, two functions: its dynamic initializer 0x1429f5140 and its atexit
// destructor 0x142b801d0.
SettingT<GameSettingCollection> fCombatClusterDistanceMultSharedCluster("fCombatClusterDistanceMultSharedCluster", 0.5f);
}   // namespace f4m_1429f5140

// @f4 0x1429f5220
namespace f4m_1429f5220 {
// src: PC_PDB_2019 0x1429f5220: fCombatClusterHeadingLookAtTargetWeight. One definition, two functions: its dynamic initializer 0x1429f5220 and its atexit
// destructor 0x142b80250.
SettingT<GameSettingCollection> fCombatClusterHeadingLookAtTargetWeight("fCombatClusterHeadingLookAtTargetWeight", 4.0f);
}   // namespace f4m_1429f5220

// @f4 0x1429f5290
namespace f4m_1429f5290 {
// src: PC_PDB_2019 0x1429f5290: fCombatClusterPreferredAreaOffset. One definition, two functions: its dynamic initializer 0x1429f5290 and its atexit
// destructor 0x142b80290.
SettingT<GameSettingCollection> fCombatClusterPreferredAreaOffset("fCombatClusterPreferredAreaOffset", 64.0f);
}   // namespace f4m_1429f5290

// @f4 0x1429f5300
namespace f4m_1429f5300 {
// src: PC_PDB_2019 0x1429f5300: fCombatContinousDamageTime. One definition, two functions: its dynamic initializer 0x1429f5300 and its atexit
// destructor 0x142b802d0.
SettingT<GameSettingCollection> fCombatContinousDamageTime("fCombatContinousDamageTime", 1.0f);
}   // namespace f4m_1429f5300

// @f4 0x1429f5450
namespace f4m_1429f5450 {
// src: PC_PDB_2019 0x1429f5450: fCombatContinuousAttackUpdateTime. One definition, two functions: its dynamic initializer 0x1429f5450 and its atexit
// destructor 0x142b80390.
SettingT<GameSettingCollection> fCombatContinuousAttackUpdateTime("fCombatContinuousAttackUpdateTime", 1.0f);
}   // namespace f4m_1429f5450

// @f4 0x1429f54c0
namespace f4m_1429f54c0 {
// src: PC_PDB_2019 0x1429f54c0: fCombatCoverActiveRangeMultMax. One definition, two functions: its dynamic initializer 0x1429f54c0 and its atexit
// destructor 0x142b803d0.
SettingT<GameSettingCollection> fCombatCoverActiveRangeMultMax("fCombatCoverActiveRangeMultMax", 1.0f);
}   // namespace f4m_1429f54c0

// @f4 0x1429f5530
namespace f4m_1429f5530 {
// src: PC_PDB_2019 0x1429f5530: fCombatCoverActiveRangeMultMin. One definition, two functions: its dynamic initializer 0x1429f5530 and its atexit
// destructor 0x142b80410.
SettingT<GameSettingCollection> fCombatCoverActiveRangeMultMin("fCombatCoverActiveRangeMultMin", 0.75f);
}   // namespace f4m_1429f5530

// @f4 0x1429f55a0
namespace f4m_1429f55a0 {
// src: PC_PDB_2019 0x1429f55a0: fCombatCoverActiveRangeOffsetMax. One definition, two functions: its dynamic initializer 0x1429f55a0 and its atexit
// destructor 0x142b80450.
SettingT<GameSettingCollection> fCombatCoverActiveRangeOffsetMax("fCombatCoverActiveRangeOffsetMax", 2048.0f);
}   // namespace f4m_1429f55a0

// @f4 0x1429f5610
namespace f4m_1429f5610 {
// src: PC_PDB_2019 0x1429f5610: fCombatCoverActiveRangeOffsetMin. One definition, two functions: its dynamic initializer 0x1429f5610 and its atexit
// destructor 0x142b80490.
SettingT<GameSettingCollection> fCombatCoverActiveRangeOffsetMin("fCombatCoverActiveRangeOffsetMin", 0.0f);
}   // namespace f4m_1429f5610

// @f4 0x1429f56f0
namespace f4m_1429f56f0 {
// src: PC_PDB_2019 0x1429f56f0: fCombatCoverAdvanceChanceMid. One definition, two functions: its dynamic initializer 0x1429f56f0 and its atexit
// destructor 0x142b80510.
SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMid("fCombatCoverAdvanceChanceMid", 0.5f);
}   // namespace f4m_1429f56f0

// @f4 0x1429f5760
namespace f4m_1429f5760 {
// src: PC_PDB_2019 0x1429f5760: fCombatCoverAdvanceChanceMin. One definition, two functions: its dynamic initializer 0x1429f5760 and its atexit
// destructor 0x142b80550.
SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMin("fCombatCoverAdvanceChanceMin", 0.1f);
}   // namespace f4m_1429f5760

// @f4 0x1429f57d0
namespace f4m_1429f57d0 {
// src: PC_PDB_2019 0x1429f57d0: fCombatCoverAdvanceInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f57d0 and its atexit
// destructor 0x142b80590.
SettingT<GameSettingCollection> fCombatCoverAdvanceInvalidAttackFailedBonus("fCombatCoverAdvanceInvalidAttackFailedBonus", 1.0f);
}   // namespace f4m_1429f57d0

// @f4 0x1429f5840
namespace f4m_1429f5840 {
// src: PC_PDB_2019 0x1429f5840: fCombatCoverAdvanceMinAdvanceDistanceMax. One definition, two functions: its dynamic initializer 0x1429f5840 and its atexit
// destructor 0x142b805d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceMinAdvanceDistanceMax("fCombatCoverAdvanceMinAdvanceDistanceMax", 256.0f);
}   // namespace f4m_1429f5840

// @f4 0x1429f58b0
namespace f4m_1429f58b0 {
// src: PC_PDB_2019 0x1429f58b0: fCombatCoverAdvanceMinAdvanceDistanceMin. One definition, two functions: its dynamic initializer 0x1429f58b0 and its atexit
// destructor 0x142b80610.
SettingT<GameSettingCollection> fCombatCoverAdvanceMinAdvanceDistanceMin("fCombatCoverAdvanceMinAdvanceDistanceMin", 128.0f);
}   // namespace f4m_1429f58b0

// @f4 0x1429f5920
namespace f4m_1429f5920 {
// src: PC_PDB_2019 0x1429f5920: fCombatCoverAdvanceOptimalRangeChanceMax. One definition, two functions: its dynamic initializer 0x1429f5920 and its atexit
// destructor 0x142b80650.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeChanceMax("fCombatCoverAdvanceOptimalRangeChanceMax", 2.0f);
}   // namespace f4m_1429f5920

// @f4 0x1429f5a70
namespace f4m_1429f5a70 {
// src: PC_PDB_2019 0x1429f5a70: fCombatCoverAdvanceOptimalRangeMultMax. One definition, two functions: its dynamic initializer 0x1429f5a70 and its atexit
// destructor 0x142b80710.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMultMax("fCombatCoverAdvanceOptimalRangeMultMax", 2.0f);
}   // namespace f4m_1429f5a70

// @f4 0x1429f5ae0
namespace f4m_1429f5ae0 {
// src: PC_PDB_2019 0x1429f5ae0: fCombatCoverAdvanceOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x1429f5ae0 and its atexit
// destructor 0x142b80750.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMultMin("fCombatCoverAdvanceOptimalRangeMultMin", 1.0f);
}   // namespace f4m_1429f5ae0

// @f4 0x1429f5b50
namespace f4m_1429f5b50 {
// src: PC_PDB_2019 0x1429f5b50: fCombatCoverAdvanceSearchCenterOffset. One definition, two functions: its dynamic initializer 0x1429f5b50 and its atexit
// destructor 0x142b80790.
SettingT<GameSettingCollection> fCombatCoverAdvanceSearchCenterOffset("fCombatCoverAdvanceSearchCenterOffset", 512.0f);
}   // namespace f4m_1429f5b50

// @f4 0x1429f5bc0
namespace f4m_1429f5bc0 {
// src: PC_PDB_2019 0x1429f5bc0: fCombatCoverAdvanceSearchDistanceOffset. One definition, two functions: its dynamic initializer 0x1429f5bc0 and its atexit
// destructor 0x142b807d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceSearchDistanceOffset("fCombatCoverAdvanceSearchDistanceOffset", 1024.0f);
}   // namespace f4m_1429f5bc0
