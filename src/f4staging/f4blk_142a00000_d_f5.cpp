// src/f4staging/f4blk_142a00000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a0d0f0
namespace f4m_142a0d0f0 {
// src: PC_PDB_2019 0x142a0d0f0: fCombatSearchFindPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0d0f0 and its atexit
// destructor 0x142b8dd10.
SettingT<GameSettingCollection> fCombatSearchFindPartnerDistance("fCombatSearchFindPartnerDistance", 384.0f);
}   // namespace f4m_142a0d0f0

// @f4 0x142a0d400
namespace f4m_142a0d400 {
// src: PC_PDB_2019 0x142a0d400: fCombatSearchLocationAttackHitRadius. One definition, two functions: its dynamic initializer 0x142a0d400 and its atexit
// destructor 0x142b8ded0.
SettingT<GameSettingCollection> fCombatSearchLocationAttackHitRadius("fCombatSearchLocationAttackHitRadius", 128.0f);
}   // namespace f4m_142a0d400

// @f4 0x142a0d550
namespace f4m_142a0d550 {
// src: PC_PDB_2019 0x142a0d550: fCombatSearchLocationAttackLocationScore. One definition, two functions: its dynamic initializer 0x142a0d550 and its atexit
// destructor 0x142b8df90.
SettingT<GameSettingCollection> fCombatSearchLocationAttackLocationScore("fCombatSearchLocationAttackLocationScore", 60.0f);
}   // namespace f4m_142a0d550

// @f4 0x142a0dc50
namespace f4m_142a0dc50 {
// src: PC_PDB_2019 0x142a0dc50: fCombatSearchLocationInvestigateDistance. One definition, two functions: its dynamic initializer 0x142a0dc50 and its atexit
// destructor 0x142b8e390.
SettingT<GameSettingCollection> fCombatSearchLocationInvestigateDistance("fCombatSearchLocationInvestigateDistance", 256.0f);
}   // namespace f4m_142a0dc50

// @f4 0x142a0dd30
namespace f4m_142a0dd30 {
// src: PC_PDB_2019 0x142a0dd30: fCombatSearchLocationLOSGoalHeuristic. One definition, two functions: its dynamic initializer 0x142a0dd30 and its atexit
// destructor 0x142b8e410.
SettingT<GameSettingCollection> fCombatSearchLocationLOSGoalHeuristic("fCombatSearchLocationLOSGoalHeuristic", 1536.0f);
}   // namespace f4m_142a0dd30

// @f4 0x142a0dda0
namespace f4m_142a0dda0 {
// src: PC_PDB_2019 0x142a0dda0: fCombatSearchLocationLostTargetScore. One definition, two functions: its dynamic initializer 0x142a0dda0 and its atexit
// destructor 0x142b8e450.
SettingT<GameSettingCollection> fCombatSearchLocationLostTargetScore("fCombatSearchLocationLostTargetScore", 45.0f);
}   // namespace f4m_142a0dda0

// @f4 0x142a0de80
namespace f4m_142a0de80 {
// src: PC_PDB_2019 0x142a0de80: fCombatSearchLocationRemoveScoreThreshold. One definition, two functions: its dynamic initializer 0x142a0de80 and its atexit
// destructor 0x142b8e4d0.
SettingT<GameSettingCollection> fCombatSearchLocationRemoveScoreThreshold("fCombatSearchLocationRemoveScoreThreshold", -30.0f);
}   // namespace f4m_142a0de80

// @f4 0x142a0def0
namespace f4m_142a0def0 {
// src: PC_PDB_2019 0x142a0def0: fCombatSearchLocationScoreMaxRadius. One definition, two functions: its dynamic initializer 0x142a0def0 and its atexit
// destructor 0x142b8e510.
SettingT<GameSettingCollection> fCombatSearchLocationScoreMaxRadius("fCombatSearchLocationScoreMaxRadius", 4096.0f);
}   // namespace f4m_142a0def0

// @f4 0x142a0df60
namespace f4m_142a0df60 {
// src: PC_PDB_2019 0x142a0df60: fCombatSearchLocationScoreRadius. One definition, two functions: its dynamic initializer 0x142a0df60 and its atexit
// destructor 0x142b8e550.
SettingT<GameSettingCollection> fCombatSearchLocationScoreRadius("fCombatSearchLocationScoreRadius", 600.0f);
}   // namespace f4m_142a0df60

// @f4 0x142a0dfd0
namespace f4m_142a0dfd0 {
// src: PC_PDB_2019 0x142a0dfd0: fCombatSearchLocationSearchCenterScore. One definition, two functions: its dynamic initializer 0x142a0dfd0 and its atexit
// destructor 0x142b8e590.
SettingT<GameSettingCollection> fCombatSearchLocationSearchCenterScore("fCombatSearchLocationSearchCenterScore", 20.0f);
}   // namespace f4m_142a0dfd0
