// src/f4staging/f4blk_1429f0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429fa000
namespace f4m_1429fa000 {
// src: PC_PDB_2019 0x1429fa000: fCombatCoverSearchCheckAngleOffset. One definition, two functions: its dynamic initializer 0x1429fa000 and its atexit
// destructor 0x142b82ed0.
SettingT<GameSettingCollection> fCombatCoverSearchCheckAngleOffset("fCombatCoverSearchCheckAngleOffset", 5.0f);
}   // namespace f4m_1429fa000

// @f4 0x1429fa070
namespace f4m_1429fa070 {
// src: PC_PDB_2019 0x1429fa070: fCombatCoverSearchDistanceMax. One definition, two functions: its dynamic initializer 0x1429fa070 and its atexit
// destructor 0x142b82f10.
SettingT<GameSettingCollection> fCombatCoverSearchDistanceMax("fCombatCoverSearchDistanceMax", 4096.0f);
}   // namespace f4m_1429fa070

// @f4 0x1429fa0e0
namespace f4m_1429fa0e0 {
// src: PC_PDB_2019 0x1429fa0e0: fCombatCoverSearchDistanceMin. One definition, two functions: its dynamic initializer 0x1429fa0e0 and its atexit
// destructor 0x142b82f50.
SettingT<GameSettingCollection> fCombatCoverSearchDistanceMin("fCombatCoverSearchDistanceMin", 128.0f);
}   // namespace f4m_1429fa0e0

// @f4 0x1429fa150
namespace f4m_1429fa150 {
// src: PC_PDB_2019 0x1429fa150: fCombatCoverSearchDistanceMult. One definition, two functions: its dynamic initializer 0x1429fa150 and its atexit
// destructor 0x142b82f90.
SettingT<GameSettingCollection> fCombatCoverSearchDistanceMult("fCombatCoverSearchDistanceMult", 1.5f);
}   // namespace f4m_1429fa150

// @f4 0x1429fa1c0
namespace f4m_1429fa1c0 {
// src: PC_PDB_2019 0x1429fa1c0: fCombatCoverSearchFailedDelayMax. One definition, two functions: its dynamic initializer 0x1429fa1c0 and its atexit
// destructor 0x142b82fd0.
SettingT<GameSettingCollection> fCombatCoverSearchFailedDelayMax("fCombatCoverSearchFailedDelayMax", 2.5f);
}   // namespace f4m_1429fa1c0

// @f4 0x1429fa230
namespace f4m_1429fa230 {
// src: PC_PDB_2019 0x1429fa230: fCombatCoverSearchFailedDelayMin. One definition, two functions: its dynamic initializer 0x1429fa230 and its atexit
// destructor 0x142b83010.
SettingT<GameSettingCollection> fCombatCoverSearchFailedDelayMin("fCombatCoverSearchFailedDelayMin", 1.0f);
}   // namespace f4m_1429fa230

// @f4 0x1429fa2a0
namespace f4m_1429fa2a0 {
// src: PC_PDB_2019 0x1429fa2a0: fCombatCoverSearchTargetNearDelay. One definition, two functions: its dynamic initializer 0x1429fa2a0 and its atexit
// destructor 0x142b83050.
SettingT<GameSettingCollection> fCombatCoverSearchTargetNearDelay("fCombatCoverSearchTargetNearDelay", 10.0f);
}   // namespace f4m_1429fa2a0

// @f4 0x1429fa3f0
namespace f4m_1429fa3f0 {
// src: PC_PDB_2019 0x1429fa3f0: fCombatCoverSecondaryThreatLastSeenTime. One definition, two functions: its dynamic initializer 0x1429fa3f0 and its atexit
// destructor 0x142b83110.
SettingT<GameSettingCollection> fCombatCoverSecondaryThreatLastSeenTime("fCombatCoverSecondaryThreatLastSeenTime", 5.0f);
}   // namespace f4m_1429fa3f0

// @f4 0x1429fa460
namespace f4m_1429fa460 {
// src: PC_PDB_2019 0x1429fa460: fCombatCoverSecondaryThreatMinDistance. One definition, two functions: its dynamic initializer 0x1429fa460 and its atexit
// destructor 0x142b83150.
SettingT<GameSettingCollection> fCombatCoverSecondaryThreatMinDistance("fCombatCoverSecondaryThreatMinDistance", 512.0f);
}   // namespace f4m_1429fa460

// @f4 0x1429fa540
namespace f4m_1429fa540 {
// src: PC_PDB_2019 0x1429fa540: fCombatCoverShuffleDistanceMin. One definition, two functions: its dynamic initializer 0x1429fa540 and its atexit
// destructor 0x142b831d0.
SettingT<GameSettingCollection> fCombatCoverShuffleDistanceMin("fCombatCoverShuffleDistanceMin", 2.0f);
}   // namespace f4m_1429fa540

// @f4 0x1429fa7e0
namespace f4m_1429fa7e0 {
// src: PC_PDB_2019 0x1429fa7e0: fCombatCoverSuppressiveFireSuppressorWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429fa7e0 and its atexit
// destructor 0x142b83350.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorWaitTimeMax("fCombatCoverSuppressiveFireSuppressorWaitTimeMax", 1.0f);
}   // namespace f4m_1429fa7e0

// @f4 0x1429fabd0
namespace f4m_1429fabd0 {
// src: PC_PDB_2019 0x1429fabd0: fCombatCoverWaitTimeAttackFailed. One definition, two functions: its dynamic initializer 0x1429fabd0 and its atexit
// destructor 0x142b83590.
SettingT<GameSettingCollection> fCombatCoverWaitTimeAttackFailed("fCombatCoverWaitTimeAttackFailed", 2.0f);
}   // namespace f4m_1429fabd0

// @f4 0x1429facb0
namespace f4m_1429facb0 {
// src: PC_PDB_2019 0x1429facb0: fCombatCoverWaitTimeMid. One definition, two functions: its dynamic initializer 0x1429facb0 and its atexit
// destructor 0x142b83610.
SettingT<GameSettingCollection> fCombatCoverWaitTimeMid("fCombatCoverWaitTimeMid", 3.5f);
}   // namespace f4m_1429facb0

// @f4 0x1429fad90
namespace f4m_1429fad90 {
// src: PC_PDB_2019 0x1429fad90: fCombatCoverWaitTimeShort. One definition, two functions: its dynamic initializer 0x1429fad90 and its atexit
// destructor 0x142b83690.
SettingT<GameSettingCollection> fCombatCoverWaitTimeShort("fCombatCoverWaitTimeShort", 0.5f);
}   // namespace f4m_1429fad90
