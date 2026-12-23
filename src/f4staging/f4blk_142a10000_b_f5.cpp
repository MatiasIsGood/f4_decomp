// src/f4staging/f4blk_142a10000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a1b060
namespace f4m_142a1b060 {
// src: PC_PDB_2019 0x142a1b060: fCombatLowMaxAttackDistance. One definition, two functions: its dynamic initializer 0x142a1b060 and its atexit
// destructor 0x142b95b70.
SettingT<GameSettingCollection> fCombatLowMaxAttackDistance("fCombatLowMaxAttackDistance", 2048.0f);
}   // namespace f4m_142a1b060

// @f4 0x142a1b0d0
namespace f4m_142a1b0d0 {
// src: PC_PDB_2019 0x142a1b0d0: fCombatLowTargetHitPercent. One definition, two functions: its dynamic initializer 0x142a1b0d0 and its atexit
// destructor 0x142b95bb0.
SettingT<GameSettingCollection> fCombatLowTargetHitPercent("fCombatLowTargetHitPercent", 0.5f);
}   // namespace f4m_142a1b0d0

// @f4 0x142a1b140
namespace f4m_142a1b140 {
// src: PC_PDB_2019 0x142a1b140: fCombatMaxHoldScore. One definition, two functions: its dynamic initializer 0x142a1b140 and its atexit
// destructor 0x142b95bf0.
SettingT<GameSettingCollection> fCombatMaxHoldScore("fCombatMaxHoldScore", 30.0f);
}   // namespace f4m_142a1b140

// @f4 0x142a1b1b0
namespace f4m_142a1b1b0 {
// src: PC_PDB_2019 0x142a1b1b0: fCombatMeleeStrikeAngleDeadPenalty. One definition, two functions: its dynamic initializer 0x142a1b1b0 and its atexit
// destructor 0x142b95c30.
SettingT<GameSettingCollection> fCombatMeleeStrikeAngleDeadPenalty("fCombatMeleeStrikeAngleDeadPenalty", 30.0f);
}   // namespace f4m_142a1b1b0

// @f4 0x142a1b220
namespace f4m_142a1b220 {
// src: PC_PDB_2019 0x142a1b220: fCombatMeleeStrikeAngleNonHostilePenalty. One definition, two functions: its dynamic initializer 0x142a1b220 and its atexit
// destructor 0x142b95c70.
SettingT<GameSettingCollection> fCombatMeleeStrikeAngleNonHostilePenalty("fCombatMeleeStrikeAngleNonHostilePenalty", 15.0f);
}   // namespace f4m_142a1b220

// @f4 0x142a1b290
namespace f4m_142a1b290 {
// src: PC_PDB_2019 0x142a1b290: fCombatMinEngageDistance. One definition, two functions: its dynamic initializer 0x142a1b290 and its atexit
// destructor 0x142b95cb0.
SettingT<GameSettingCollection> fCombatMinEngageDistance("fCombatMinEngageDistance", 64.0f);
}   // namespace f4m_142a1b290

// @f4 0x142a1b300
namespace f4m_142a1b300 {
// src: PC_PDB_2019 0x142a1b300: fCombatMissileImpaleDepth. One definition, two functions: its dynamic initializer 0x142a1b300 and its atexit
// destructor 0x142b95cf0.
SettingT<GameSettingCollection> fCombatMissileImpaleDepth("fCombatMissileImpaleDepth", -4.0f);
}   // namespace f4m_142a1b300

// @f4 0x142a1b370
namespace f4m_142a1b370 {
// src: PC_PDB_2019 0x142a1b370: fCombatMissileLimbOffset. One definition, two functions: its dynamic initializer 0x142a1b370 and its atexit
// destructor 0x142b95d30.
SettingT<GameSettingCollection> fCombatMissileLimbOffset("fCombatMissileLimbOffset", 4.0f);
}   // namespace f4m_142a1b370

// @f4 0x142a1b3e0
namespace f4m_142a1b3e0 {
// src: PC_PDB_2019 0x142a1b3e0: fCombatMissileStickDepth. One definition, two functions: its dynamic initializer 0x142a1b3e0 and its atexit
// destructor 0x142b95d70.
SettingT<GameSettingCollection> fCombatMissileStickDepth("fCombatMissileStickDepth", 2.0f);
}   // namespace f4m_142a1b3e0

// @f4 0x142a1b450
namespace f4m_142a1b450 {
// src: PC_PDB_2019 0x142a1b450: fCombatMonitorBuffsTimer. One definition, two functions: its dynamic initializer 0x142a1b450 and its atexit
// destructor 0x142b95db0.
SettingT<GameSettingCollection> fCombatMonitorBuffsTimer("fCombatMonitorBuffsTimer", 3.0f);
}   // namespace f4m_142a1b450

// @f4 0x142a1b4c0
namespace f4m_142a1b4c0 {
// src: PC_PDB_2019 0x142a1b4c0: fCombatMoveToActorBufferDistance. One definition, two functions: its dynamic initializer 0x142a1b4c0 and its atexit
// destructor 0x142b95df0.
SettingT<GameSettingCollection> fCombatMoveToActorBufferDistance("fCombatMoveToActorBufferDistance", 64.0f);
}   // namespace f4m_142a1b4c0

// @f4 0x142a1b530
namespace f4m_142a1b530 {
// src: PC_PDB_2019 0x142a1b530: fCombatMusicGroupThreatRatioMax. One definition, two functions: its dynamic initializer 0x142a1b530 and its atexit
// destructor 0x142b95e30.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMax("fCombatMusicGroupThreatRatioMax", 2.0f);
}   // namespace f4m_142a1b530

// @f4 0x142a1b840
namespace f4m_142a1b840 {
// src: PC_PDB_2019 0x142a1b840: fCombatMusicPlayerTargetedThreatRatio. One definition, two functions: its dynamic initializer 0x142a1b840 and its atexit
// destructor 0x142b95ff0.
SettingT<GameSettingCollection> fCombatMusicPlayerTargetedThreatRatio("fCombatMusicPlayerTargetedThreatRatio", 2.0f);
}   // namespace f4m_142a1b840

// @f4 0x142a1ba70
namespace f4m_142a1ba70 {
// src: PC_PDB_2019 0x142a1ba70: fCombatPlayerBodyPartDamageMult. One definition, two functions: its dynamic initializer 0x142a1ba70 and its atexit
// destructor 0x142b96130.
SettingT<GameSettingCollection> fCombatPlayerBodyPartDamageMult("fCombatPlayerBodyPartDamageMult", 1.0f);
}   // namespace f4m_142a1ba70

// @f4 0x142a1bae0
namespace f4m_142a1bae0 {
// src: PC_PDB_2019 0x142a1bae0: fCombatPlayerLimbDamageMult. One definition, two functions: its dynamic initializer 0x142a1bae0 and its atexit
// destructor 0x142b96170.
SettingT<GameSettingCollection> fCombatPlayerLimbDamageMult("fCombatPlayerLimbDamageMult", 1.0f);
}   // namespace f4m_142a1bae0

// @f4 0x142a1be60
namespace f4m_142a1be60 {
// src: PC_PDB_2019 0x142a1be60: fCombatSneakAttackCombatTimeThreshold. One definition, two functions: its dynamic initializer 0x142a1be60 and its atexit
// destructor 0x142b96370.
SettingT<GameSettingCollection> fCombatSneakAttackCombatTimeThreshold("fCombatSneakAttackCombatTimeThreshold", 0.25f);
}   // namespace f4m_142a1be60
