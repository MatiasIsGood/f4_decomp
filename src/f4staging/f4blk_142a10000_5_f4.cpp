// src/f4staging/f4blk_142a10000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a15160
namespace f4m_142a15160 {
// src: PC_PDB_2019 0x142a15160: bAutoAimBasedOnDistance. One definition, two functions: its dynamic initializer 0x142a15160 and its atexit
// destructor 0x142b92530.
SettingT<GameSettingCollection> bAutoAimBasedOnDistance("bAutoAimBasedOnDistance", false);
}   // namespace f4m_142a15160

// @f4 0x142a15230
namespace f4m_142a15230 {
// src: PC_PDB_2019 0x142a15230: fAICombatNoAreaEffectAllyDistance. One definition, two functions: its dynamic initializer 0x142a15230 and its atexit
// destructor 0x142b925b0.
SettingT<GameSettingCollection> fAICombatNoAreaEffectAllyDistance("fAICombatNoAreaEffectAllyDistance", 350.0f);
}   // namespace f4m_142a15230

// @f4 0x142a15380
namespace f4m_142a15380 {
// src: PC_PDB_2019 0x142a15380: fAICombatTargetUnreachablePriorityMult. One definition, two functions: its dynamic initializer 0x142a15380 and its atexit
// destructor 0x142b92670.
SettingT<GameSettingCollection> fAICombatTargetUnreachablePriorityMult("fAICombatTargetUnreachablePriorityMult", 0.25f);
}   // namespace f4m_142a15380

// @f4 0x142a153f0
namespace f4m_142a153f0 {
// src: PC_PDB_2019 0x142a153f0: fAICombatUnreachableTargetPriorityMult. One definition, two functions: its dynamic initializer 0x142a153f0 and its atexit
// destructor 0x142b926b0.
SettingT<GameSettingCollection> fAICombatUnreachableTargetPriorityMult("fAICombatUnreachableTargetPriorityMult", 0.9f);
}   // namespace f4m_142a153f0

// @f4 0x142a15460
namespace f4m_142a15460 {
// src: PC_PDB_2019 0x142a15460: fAIDodgeDecisionBase. One definition, two functions: its dynamic initializer 0x142a15460 and its atexit
// destructor 0x142b926f0.
SettingT<GameSettingCollection> fAIDodgeDecisionBase("fAIDodgeDecisionBase", 10.0f);
}   // namespace f4m_142a15460

// @f4 0x142a154d0
namespace f4m_142a154d0 {
// src: PC_PDB_2019 0x142a154d0: fAIDodgeFavorLeftRightMult. One definition, two functions: its dynamic initializer 0x142a154d0 and its atexit
// destructor 0x142b92730.
SettingT<GameSettingCollection> fAIDodgeFavorLeftRightMult("fAIDodgeFavorLeftRightMult", 2.0f);
}   // namespace f4m_142a154d0

// @f4 0x142a15700
namespace f4m_142a15700 {
// src: PC_PDB_2019 0x142a15700: fAIFaceTargetAnimationAngle. One definition, two functions: its dynamic initializer 0x142a15700 and its atexit
// destructor 0x142b92870.
SettingT<GameSettingCollection> fAIFaceTargetAnimationAngle("fAIFaceTargetAnimationAngle", 35.0f);
}   // namespace f4m_142a15700

// @f4 0x142a15770
namespace f4m_142a15770 {
// src: PC_PDB_2019 0x142a15770: fAIFleeConfBase. One definition, two functions: its dynamic initializer 0x142a15770 and its atexit
// destructor 0x142b928b0.
SettingT<GameSettingCollection> fAIFleeConfBase("fAIFleeConfBase", 40.0f);
}   // namespace f4m_142a15770

// @f4 0x142a157e0
namespace f4m_142a157e0 {
// src: PC_PDB_2019 0x142a157e0: fAIFleeConfMult. One definition, two functions: its dynamic initializer 0x142a157e0 and its atexit
// destructor 0x142b928f0.
SettingT<GameSettingCollection> fAIFleeConfMult("fAIFleeConfMult", -0.5f);
}   // namespace f4m_142a157e0

// @f4 0x142a15850
namespace f4m_142a15850 {
// src: PC_PDB_2019 0x142a15850: fAIFleeHealthMult. One definition, two functions: its dynamic initializer 0x142a15850 and its atexit
// destructor 0x142b92930.
SettingT<GameSettingCollection> fAIFleeHealthMult("fAIFleeHealthMult", 20.0f);
}   // namespace f4m_142a15850

// @f4 0x142a158c0
namespace f4m_142a158c0 {
// src: PC_PDB_2019 0x142a158c0: fAIFleeSuccessTimeout. One definition, two functions: its dynamic initializer 0x142a158c0 and its atexit
// destructor 0x142b92970.
SettingT<GameSettingCollection> fAIFleeSuccessTimeout("fAIFleeSuccessTimeout", 120.0f);
}   // namespace f4m_142a158c0

// @f4 0x142a15930
namespace f4m_142a15930 {
// src: PC_PDB_2019 0x142a15930: fAIMagicSpellMult. One definition, two functions: its dynamic initializer 0x142a15930 and its atexit
// destructor 0x142b929b0.
SettingT<GameSettingCollection> fAIMagicSpellMult("fAIMagicSpellMult", 3.0f);
}   // namespace f4m_142a15930

// @f4 0x142a159a0
namespace f4m_142a159a0 {
// src: PC_PDB_2019 0x142a159a0: fAIMagicTimer. One definition, two functions: its dynamic initializer 0x142a159a0 and its atexit
// destructor 0x142b929f0.
SettingT<GameSettingCollection> fAIMagicTimer("fAIMagicTimer", 3.0f);
}   // namespace f4m_142a159a0

// @f4 0x142a15af0
namespace f4m_142a15af0 {
// src: PC_PDB_2019 0x142a15af0: fAIMeleeWeaponMult. One definition, two functions: its dynamic initializer 0x142a15af0 and its atexit
// destructor 0x142b92ab0.
SettingT<GameSettingCollection> fAIMeleeWeaponMult("fAIMeleeWeaponMult", 2.0f);
}   // namespace f4m_142a15af0

// @f4 0x142a15b60
namespace f4m_142a15b60 {
// src: PC_PDB_2019 0x142a15b60: fAIPowerAttackCreatureChance. One definition, two functions: its dynamic initializer 0x142a15b60 and its atexit
// destructor 0x142b92af0.
SettingT<GameSettingCollection> fAIPowerAttackCreatureChance("fAIPowerAttackCreatureChance", 75.0f);
}   // namespace f4m_142a15b60

// @f4 0x142a15bd0
namespace f4m_142a15bd0 {
// src: PC_PDB_2019 0x142a15bd0: fAIPowerAttackKnockdownBonus. One definition, two functions: its dynamic initializer 0x142a15bd0 and its atexit
// destructor 0x142b92b30.
SettingT<GameSettingCollection> fAIPowerAttackKnockdownBonus("fAIPowerAttackKnockdownBonus", 15.0f);
}   // namespace f4m_142a15bd0

// @f4 0x142a15c40
namespace f4m_142a15c40 {
// src: PC_PDB_2019 0x142a15c40: fAIPowerAttackNPCChance. One definition, two functions: its dynamic initializer 0x142a15c40 and its atexit
// destructor 0x142b92b70.
SettingT<GameSettingCollection> fAIPowerAttackNPCChance("fAIPowerAttackNPCChance", 20.0f);
}   // namespace f4m_142a15c40

// @f4 0x142a15cb0
namespace f4m_142a15cb0 {
// src: PC_PDB_2019 0x142a15cb0: fAIPowerAttackRecoilBonus. One definition, two functions: its dynamic initializer 0x142a15cb0 and its atexit
// destructor 0x142b92bb0.
SettingT<GameSettingCollection> fAIPowerAttackRecoilBonus("fAIPowerAttackRecoilBonus", 10.0f);
}   // namespace f4m_142a15cb0

// @f4 0x142a15d90
namespace f4m_142a15d90 {
// src: PC_PDB_2019 0x142a15d90: fAIRangedWeaponMult. One definition, two functions: its dynamic initializer 0x142a15d90 and its atexit
// destructor 0x142b92c30.
SettingT<GameSettingCollection> fAIRangedWeaponMult("fAIRangedWeaponMult", 5.0f);
}   // namespace f4m_142a15d90

// @f4 0x142a15e70
namespace f4m_142a15e70 {
// src: PC_PDB_2019 0x142a15e70: fActionPointsAttackWeaponBase. One definition, two functions: its dynamic initializer 0x142a15e70 and its atexit
// destructor 0x142b92cb0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponBase("fActionPointsAttackWeaponBase", 7.0f);
}   // namespace f4m_142a15e70

// @f4 0x142a15ee0
namespace f4m_142a15ee0 {
// src: PC_PDB_2019 0x142a15ee0: fActionPointsAttackWeaponMult. One definition, two functions: its dynamic initializer 0x142a15ee0 and its atexit
// destructor 0x142b92cf0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponMult("fActionPointsAttackWeaponMult", 0.1f);
}   // namespace f4m_142a15ee0
