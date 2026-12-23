// src/f4staging/f4blk_142a20000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a29a70
namespace f4m_142a29a70 {
// src: PC_PDB_2019 0x142a29a70: fActorArmorDesirabilitySkillMult. One definition, two functions: its dynamic initializer 0x142a29a70 and its atexit
// destructor 0x142b9e330.
SettingT<GameSettingCollection> fActorArmorDesirabilitySkillMult("fActorArmorDesirabilitySkillMult", 10.0f);
}   // namespace f4m_142a29a70

// @f4 0x142a29b50
namespace f4m_142a29b50 {
// src: PC_PDB_2019 0x142a29b50: fActorLuckSkillMult. One definition, two functions: its dynamic initializer 0x142a29b50 and its atexit
// destructor 0x142b9e3b0.
SettingT<GameSettingCollection> fActorLuckSkillMult("fActorLuckSkillMult", 0.4f);
}   // namespace f4m_142a29b50

// @f4 0x142a29c30
namespace f4m_142a29c30 {
// src: PC_PDB_2019 0x142a29c30: fActorSwimBreathDamage. One definition, two functions: its dynamic initializer 0x142a29c30 and its atexit
// destructor 0x142b9e430.
SettingT<GameSettingCollection> fActorSwimBreathDamage("fActorSwimBreathDamage", 0.2f);
}   // namespace f4m_142a29c30

// @f4 0x142a29d10
namespace f4m_142a29d10 {
// src: PC_PDB_2019 0x142a29d10: fActorWeaponDesirabilityDamageMult. One definition, two functions: its dynamic initializer 0x142a29d10 and its atexit
// destructor 0x142b9e4b0.
SettingT<GameSettingCollection> fActorWeaponDesirabilityDamageMult("fActorWeaponDesirabilityDamageMult", 0.5f);
}   // namespace f4m_142a29d10

// @f4 0x142a29d80
namespace f4m_142a29d80 {
// src: PC_PDB_2019 0x142a29d80: fActorWeaponDesirabilitySkillMult. One definition, two functions: its dynamic initializer 0x142a29d80 and its atexit
// destructor 0x142b9e4f0.
SettingT<GameSettingCollection> fActorWeaponDesirabilitySkillMult("fActorWeaponDesirabilitySkillMult", 10.0f);
}   // namespace f4m_142a29d80

// @f4 0x142a29e60
namespace f4m_142a29e60 {
// src: PC_PDB_2019 0x142a29e60: fAlchemySkillFactor. One definition, two functions: its dynamic initializer 0x142a29e60 and its atexit
// destructor 0x142b9e570.
SettingT<GameSettingCollection> fAlchemySkillFactor("fAlchemySkillFactor", 2.0f);
}   // namespace f4m_142a29e60

// @f4 0x142a29fd0
namespace f4m_142a29fd0 {
// src: PC_PDB_2019 0x142a29fd0: fBowZoomActionPointsDrainMult. One definition, two functions: its dynamic initializer 0x142a29fd0 and its atexit
// destructor 0x142b9e630.
SettingT<GameSettingCollection> fBowZoomActionPointsDrainMult("fBowZoomActionPointsDrainMult", 15.0f);
}   // namespace f4m_142a29fd0
