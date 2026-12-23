// src/f4staging/f4blk_142a10000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a1c020
namespace f4m_142a1c020 {
// src: PC_PDB_2019 0x142a1c020: fCombatSpeakPowerAttackChance. One definition, two functions: its dynamic initializer 0x142a1c020 and its atexit
// destructor 0x142b96470.
SettingT<GameSettingCollection> fCombatSpeakPowerAttackChance("fCombatSpeakPowerAttackChance", 0.5f);
}   // namespace f4m_142a1c020

// @f4 0x142a1c090
namespace f4m_142a1c090 {
// src: PC_PDB_2019 0x142a1c090: fCombatSpeakTauntChance. One definition, two functions: its dynamic initializer 0x142a1c090 and its atexit
// destructor 0x142b964b0.
SettingT<GameSettingCollection> fCombatSpeakTauntChance("fCombatSpeakTauntChance", 0.01f);
}   // namespace f4m_142a1c090

// @f4 0x142a1c170
namespace f4m_142a1c170 {
// src: PC_PDB_2019 0x142a1c170: fCombatSplashDamageMinDamage. One definition, two functions: its dynamic initializer 0x142a1c170 and its atexit
// destructor 0x142b96530.
SettingT<GameSettingCollection> fCombatSplashDamageMinDamage("fCombatSplashDamageMinDamage", 20.0f);
}   // namespace f4m_142a1c170

// @f4 0x142a1c1e0
namespace f4m_142a1c1e0 {
// src: PC_PDB_2019 0x142a1c1e0: fCombatSplashDamageMinRadius. One definition, two functions: its dynamic initializer 0x142a1c1e0 and its atexit
// destructor 0x142b96570.
SettingT<GameSettingCollection> fCombatSplashDamageMinRadius("fCombatSplashDamageMinRadius", 128.0f);
}   // namespace f4m_142a1c1e0

// @f4 0x142a1c250
namespace f4m_142a1c250 {
// src: PC_PDB_2019 0x142a1c250: fCombatStaffTimer. One definition, two functions: its dynamic initializer 0x142a1c250 and its atexit
// destructor 0x142b965b0.
SettingT<GameSettingCollection> fCombatStaffTimer("fCombatStaffTimer", 2.0f);
}   // namespace f4m_142a1c250

// @f4 0x142a1c2c0
namespace f4m_142a1c2c0 {
// src: PC_PDB_2019 0x142a1c2c0: fCombatStepAdvanceDistance. One definition, two functions: its dynamic initializer 0x142a1c2c0 and its atexit
// destructor 0x142b965f0.
SettingT<GameSettingCollection> fCombatStepAdvanceDistance("fCombatStepAdvanceDistance", 128.0f);
}   // namespace f4m_142a1c2c0

// @f4 0x142a1c3a0
namespace f4m_142a1c3a0 {
// src: PC_PDB_2019 0x142a1c3a0: fCombatTeammateFollowRadiusMin. One definition, two functions: its dynamic initializer 0x142a1c3a0 and its atexit
// destructor 0x142b96670.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusMin("fCombatTeammateFollowRadiusMin", 512.0f);
}   // namespace f4m_142a1c3a0

// @f4 0x142a1c410
namespace f4m_142a1c410 {
// src: PC_PDB_2019 0x142a1c410: fCombatTeammateFollowRadiusMult. One definition, two functions: its dynamic initializer 0x142a1c410 and its atexit
// destructor 0x142b966b0.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusMult("fCombatTeammateFollowRadiusMult", 3.0f);
}   // namespace f4m_142a1c410

// @f4 0x142a1c480
namespace f4m_142a1c480 {
// src: PC_PDB_2019 0x142a1c480: fCombatThreatRatioUpdateTime. One definition, two functions: its dynamic initializer 0x142a1c480 and its atexit
// destructor 0x142b966f0.
SettingT<GameSettingCollection> fCombatThreatRatioUpdateTime("fCombatThreatRatioUpdateTime", 5.0f);
}   // namespace f4m_142a1c480

// @f4 0x142a1c4f0
namespace f4m_142a1c4f0 {
// src: PC_PDB_2019 0x142a1c4f0: fCombatVulnerabilityMod. One definition, two functions: its dynamic initializer 0x142a1c4f0 and its atexit
// destructor 0x142b96730.
SettingT<GameSettingCollection> fCombatVulnerabilityMod("fCombatVulnerabilityMod", 0.1f);
}   // namespace f4m_142a1c4f0

// @f4 0x142a1c560
namespace f4m_142a1c560 {
// src: PC_PDB_2019 0x142a1c560: fCombatYieldRetryTime. One definition, two functions: its dynamic initializer 0x142a1c560 and its atexit
// destructor 0x142b96770.
SettingT<GameSettingCollection> fCombatYieldRetryTime("fCombatYieldRetryTime", 600.0f);
}   // namespace f4m_142a1c560

// @f4 0x142a1c5d0
namespace f4m_142a1c5d0 {
// src: PC_PDB_2019 0x142a1c5d0: fCombatYieldTime. One definition, two functions: its dynamic initializer 0x142a1c5d0 and its atexit
// destructor 0x142b967b0.
SettingT<GameSettingCollection> fCombatYieldTime("fCombatYieldTime", 10.0f);
}   // namespace f4m_142a1c5d0

// @f4 0x142a1c640
namespace f4m_142a1c640 {
// src: PC_PDB_2019 0x142a1c640: fCoverEvaluationLastSeenExpireTime. One definition, two functions: its dynamic initializer 0x142a1c640 and its atexit
// destructor 0x142b967f0.
SettingT<GameSettingCollection> fCoverEvaluationLastSeenExpireTime("fCoverEvaluationLastSeenExpireTime", 5.0f);
}   // namespace f4m_142a1c640

// @f4 0x142a1c6b0
namespace f4m_142a1c6b0 {
// src: PC_PDB_2019 0x142a1c6b0: fCoverFiredProjectileExpireTime. One definition, two functions: its dynamic initializer 0x142a1c6b0 and its atexit
// destructor 0x142b96830.
SettingT<GameSettingCollection> fCoverFiredProjectileExpireTime("fCoverFiredProjectileExpireTime", 5.0f);
}   // namespace f4m_142a1c6b0

// @f4 0x142a1c720
namespace f4m_142a1c720 {
// src: PC_PDB_2019 0x142a1c720: fCoverFiringReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a1c720 and its atexit
// destructor 0x142b96870.
SettingT<GameSettingCollection> fCoverFiringReloadClipPercent("fCoverFiringReloadClipPercent", 0.25f);
}   // namespace f4m_142a1c720

// @f4 0x142a1cc60
namespace f4m_142a1cc60 {
// src: PC_PDB_2019 0x142a1cc60: fDamagePCSkillMax. One definition, two functions: its dynamic initializer 0x142a1cc60 and its atexit
// destructor 0x142b96b70.
SettingT<GameSettingCollection> fDamagePCSkillMax("fDamagePCSkillMax", 3.0f);
}   // namespace f4m_142a1cc60

// @f4 0x142a1ccd0
namespace f4m_142a1ccd0 {
// src: PC_PDB_2019 0x142a1ccd0: fDamagePCSkillMin. One definition, two functions: its dynamic initializer 0x142a1ccd0 and its atexit
// destructor 0x142b96bb0.
SettingT<GameSettingCollection> fDamagePCSkillMin("fDamagePCSkillMin", 1.0f);
}   // namespace f4m_142a1ccd0

// @f4 0x142a1ce20
namespace f4m_142a1ce20 {
// src: PC_PDB_2019 0x142a1ce20: fDamageSneakAttackMult. One definition, two functions: its dynamic initializer 0x142a1ce20 and its atexit
// destructor 0x142b96c70.
SettingT<GameSettingCollection> fDamageSneakAttackMult("fDamageSneakAttackMult", 4.0f);
}   // namespace f4m_142a1ce20

// @f4 0x142a1cfe0
namespace f4m_142a1cfe0 {
// src: PC_PDB_2019 0x142a1cfe0: fDamageUnarmedPenalty. One definition, two functions: its dynamic initializer 0x142a1cfe0 and its atexit
// destructor 0x142b96d70.
SettingT<GameSettingCollection> fDamageUnarmedPenalty("fDamageUnarmedPenalty", 0.2f);
}   // namespace f4m_142a1cfe0
