// src/f4staging/f4blk_142a10000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a1c100
namespace f4m_142a1c100 {
// src: PC_PDB_2019 0x142a1c100: fCombatSplashDamageMaxSpeed. One definition, two functions: its dynamic initializer 0x142a1c100 and its atexit
// destructor 0x142b964f0.
SettingT<GameSettingCollection> fCombatSplashDamageMaxSpeed("fCombatSplashDamageMaxSpeed", 3000.0f);
}   // namespace f4m_142a1c100

// @f4 0x142a1c330
namespace f4m_142a1c330 {
// src: PC_PDB_2019 0x142a1c330: fCombatTeammateFollowRadiusBase. One definition, two functions: its dynamic initializer 0x142a1c330 and its atexit
// destructor 0x142b96630.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusBase("fCombatTeammateFollowRadiusBase", 512.0f);
}   // namespace f4m_142a1c330

// @f4 0x142a1c790
namespace f4m_142a1c790 {
// src: PC_PDB_2019 0x142a1c790: fCoverWaitReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a1c790 and its atexit
// destructor 0x142b968b0.
SettingT<GameSettingCollection> fCoverWaitReloadClipPercent("fCoverWaitReloadClipPercent", 0.33f);
}   // namespace f4m_142a1c790

// @f4 0x142a1c800
namespace f4m_142a1c800 {
// src: PC_PDB_2019 0x142a1c800: fCoveredAdvanceMinAdvanceDistanceMax. One definition, two functions: its dynamic initializer 0x142a1c800 and its atexit
// destructor 0x142b968f0.
SettingT<GameSettingCollection> fCoveredAdvanceMinAdvanceDistanceMax("fCoveredAdvanceMinAdvanceDistanceMax", 512.0f);
}   // namespace f4m_142a1c800

// @f4 0x142a1c870
namespace f4m_142a1c870 {
// src: PC_PDB_2019 0x142a1c870: fCoveredAdvanceMinAdvanceDistanceMin. One definition, two functions: its dynamic initializer 0x142a1c870 and its atexit
// destructor 0x142b96930.
SettingT<GameSettingCollection> fCoveredAdvanceMinAdvanceDistanceMin("fCoveredAdvanceMinAdvanceDistanceMin", 256.0f);
}   // namespace f4m_142a1c870

// @f4 0x142a1c8e0
namespace f4m_142a1c8e0 {
// src: PC_PDB_2019 0x142a1c8e0: fCreatureDefaultTurningSpeed. One definition, two functions: its dynamic initializer 0x142a1c8e0 and its atexit
// destructor 0x142b96970.
SettingT<GameSettingCollection> fCreatureDefaultTurningSpeed("fCreatureDefaultTurningSpeed", 45.0f);
}   // namespace f4m_142a1c8e0

// @f4 0x142a1c950
namespace f4m_142a1c950 {
// src: PC_PDB_2019 0x142a1c950: fCritEffectOnDeathPercent. One definition, two functions: its dynamic initializer 0x142a1c950 and its atexit
// destructor 0x142b969b0.
SettingT<GameSettingCollection> fCritEffectOnDeathPercent("fCritEffectOnDeathPercent", 10.0f);
}   // namespace f4m_142a1c950

// @f4 0x142a1c9c0
namespace f4m_142a1c9c0 {
// src: PC_PDB_2019 0x142a1c9c0: fDamageArmConditionBase. One definition, two functions: its dynamic initializer 0x142a1c9c0 and its atexit
// destructor 0x142b969f0.
SettingT<GameSettingCollection> fDamageArmConditionBase("fDamageArmConditionBase", 0.2f);
}   // namespace f4m_142a1c9c0

// @f4 0x142a1ca30
namespace f4m_142a1ca30 {
// src: PC_PDB_2019 0x142a1ca30: fDamageArmConditionMult. One definition, two functions: its dynamic initializer 0x142a1ca30 and its atexit
// destructor 0x142b96a30.
SettingT<GameSettingCollection> fDamageArmConditionMult("fDamageArmConditionMult", 0.8f);
}   // namespace f4m_142a1ca30

// @f4 0x142a1caa0
namespace f4m_142a1caa0 {
// src: PC_PDB_2019 0x142a1caa0: fDamageGunWeapCondBase. One definition, two functions: its dynamic initializer 0x142a1caa0 and its atexit
// destructor 0x142b96a70.
SettingT<GameSettingCollection> fDamageGunWeapCondBase("fDamageGunWeapCondBase", 0.0f);
}   // namespace f4m_142a1caa0

// @f4 0x142a1cb10
namespace f4m_142a1cb10 {
// src: PC_PDB_2019 0x142a1cb10: fDamageGunWeapCondMult. One definition, two functions: its dynamic initializer 0x142a1cb10 and its atexit
// destructor 0x142b96ab0.
SettingT<GameSettingCollection> fDamageGunWeapCondMult("fDamageGunWeapCondMult", 1.0f);
}   // namespace f4m_142a1cb10

// @f4 0x142a1cb80
namespace f4m_142a1cb80 {
// src: PC_PDB_2019 0x142a1cb80: fDamageMeleeWeapCondBase. One definition, two functions: its dynamic initializer 0x142a1cb80 and its atexit
// destructor 0x142b96af0.
SettingT<GameSettingCollection> fDamageMeleeWeapCondBase("fDamageMeleeWeapCondBase", 0.0f);
}   // namespace f4m_142a1cb80

// @f4 0x142a1cbf0
namespace f4m_142a1cbf0 {
// src: PC_PDB_2019 0x142a1cbf0: fDamageMeleeWeapCondMult. One definition, two functions: its dynamic initializer 0x142a1cbf0 and its atexit
// destructor 0x142b96b30.
SettingT<GameSettingCollection> fDamageMeleeWeapCondMult("fDamageMeleeWeapCondMult", 1.0f);
}   // namespace f4m_142a1cbf0

// @f4 0x142a1cd40
namespace f4m_142a1cd40 {
// src: PC_PDB_2019 0x142a1cd40: fDamageSkillMax. One definition, two functions: its dynamic initializer 0x142a1cd40 and its atexit
// destructor 0x142b96bf0.
SettingT<GameSettingCollection> fDamageSkillMax("fDamageSkillMax", 3.0f);
}   // namespace f4m_142a1cd40

// @f4 0x142a1cdb0
namespace f4m_142a1cdb0 {
// src: PC_PDB_2019 0x142a1cdb0: fDamageSkillMin. One definition, two functions: its dynamic initializer 0x142a1cdb0 and its atexit
// destructor 0x142b96c30.
SettingT<GameSettingCollection> fDamageSkillMin("fDamageSkillMin", 1.0f);
}   // namespace f4m_142a1cdb0

// @f4 0x142a1ce90
namespace f4m_142a1ce90 {
// src: PC_PDB_2019 0x142a1ce90: fDamageStrengthBase. One definition, two functions: its dynamic initializer 0x142a1ce90 and its atexit
// destructor 0x142b96cb0.
SettingT<GameSettingCollection> fDamageStrengthBase("fDamageStrengthBase", 1.0f);
}   // namespace f4m_142a1ce90

// @f4 0x142a1cf00
namespace f4m_142a1cf00 {
// src: PC_PDB_2019 0x142a1cf00: fDamageStrengthMult. One definition, two functions: its dynamic initializer 0x142a1cf00 and its atexit
// destructor 0x142b96cf0.
SettingT<GameSettingCollection> fDamageStrengthMult("fDamageStrengthMult", 1.0f);
}   // namespace f4m_142a1cf00

// @f4 0x142a1cf70
namespace f4m_142a1cf70 {
// src: PC_PDB_2019 0x142a1cf70: fDamageToArmorPercentage. One definition, two functions: its dynamic initializer 0x142a1cf70 and its atexit
// destructor 0x142b96d30.
SettingT<GameSettingCollection> fDamageToArmorPercentage("fDamageToArmorPercentage", 0.5f);
}   // namespace f4m_142a1cf70
