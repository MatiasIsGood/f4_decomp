// src/f4staging/f4blk_142a00000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a0f3f0
namespace f4m_142a0f3f0 {
// src: PC_PDB_2019 0x142a0f3f0: fCombatStealthPointMax. One definition, two functions: its dynamic initializer 0x142a0f3f0 and its atexit
// destructor 0x142b8f110.
SettingT<GameSettingCollection> fCombatStealthPointMax("fCombatStealthPointMax", 100.0f);
}   // namespace f4m_142a0f3f0

// @f4 0x142a0f770
namespace f4m_142a0f770 {
// src: PC_PDB_2019 0x142a0f770: fCombatStealthPointRegenMin. One definition, two functions: its dynamic initializer 0x142a0f770 and its atexit
// destructor 0x142b8f310.
SettingT<GameSettingCollection> fCombatStealthPointRegenMin("fCombatStealthPointRegenMin", 1.0f);
}   // namespace f4m_142a0f770

// @f4 0x142a0fa80
namespace f4m_142a0fa80 {
// src: PC_PDB_2019 0x142a0fa80: fCombatStrafeCrouchChance. One definition, two functions: its dynamic initializer 0x142a0fa80 and its atexit
// destructor 0x142b8f4d0.
SettingT<GameSettingCollection> fCombatStrafeCrouchChance("fCombatStrafeCrouchChance", 0.75f);
}   // namespace f4m_142a0fa80

// @f4 0x142a0fb60
namespace f4m_142a0fb60 {
// src: PC_PDB_2019 0x142a0fb60: fCombatStrafeDelayTimeMax. One definition, two functions: its dynamic initializer 0x142a0fb60 and its atexit
// destructor 0x142b8f550.
SettingT<GameSettingCollection> fCombatStrafeDelayTimeMax("fCombatStrafeDelayTimeMax", 5.0f);
}   // namespace f4m_142a0fb60

// @f4 0x142a0fd20
namespace f4m_142a0fd20 {
// src: PC_PDB_2019 0x142a0fd20: fCombatStrafeMaxAngle. One definition, two functions: its dynamic initializer 0x142a0fd20 and its atexit
// destructor 0x142b8f650.
SettingT<GameSettingCollection> fCombatStrafeMaxAngle("fCombatStrafeMaxAngle", 45.0f);
}   // namespace f4m_142a0fd20

// @f4 0x142a0fe00
namespace f4m_142a0fe00 {
// src: PC_PDB_2019 0x142a0fe00: fCombatStrafeOffsetMult. One definition, two functions: its dynamic initializer 0x142a0fe00 and its atexit
// destructor 0x142b8f6d0.
SettingT<GameSettingCollection> fCombatStrafeOffsetMult("fCombatStrafeOffsetMult", 0.25f);
}   // namespace f4m_142a0fe00

// @f4 0x142a0fe70
namespace f4m_142a0fe70 {
// src: PC_PDB_2019 0x142a0fe70: fCombatStrafeShuffleChance. One definition, two functions: its dynamic initializer 0x142a0fe70 and its atexit
// destructor 0x142b8f710.
SettingT<GameSettingCollection> fCombatStrafeShuffleChance("fCombatStrafeShuffleChance", 1.0f);
}   // namespace f4m_142a0fe70

// @f4 0x142a0fee0
namespace f4m_142a0fee0 {
// src: PC_PDB_2019 0x142a0fee0: fCombatStrafeShuffleDistanceMult. One definition, two functions: its dynamic initializer 0x142a0fee0 and its atexit
// destructor 0x142b8f750.
SettingT<GameSettingCollection> fCombatStrafeShuffleDistanceMult("fCombatStrafeShuffleDistanceMult", 0.67f);
}   // namespace f4m_142a0fee0

// @f4 0x142a0ff50
namespace f4m_142a0ff50 {
// src: PC_PDB_2019 0x142a0ff50: fCombatStrafeShuffleDistanceOffset. One definition, two functions: its dynamic initializer 0x142a0ff50 and its atexit
// destructor 0x142b8f790.
SettingT<GameSettingCollection> fCombatStrafeShuffleDistanceOffset("fCombatStrafeShuffleDistanceOffset", 192.0f);
}   // namespace f4m_142a0ff50

// @f4 0x142a0ffc0
namespace f4m_142a0ffc0 {
// src: PC_PDB_2019 0x142a0ffc0: fCombatSuppressiveFireAdvanceDistance. One definition, two functions: its dynamic initializer 0x142a0ffc0 and its atexit
// destructor 0x142b8f7d0.
SettingT<GameSettingCollection> fCombatSuppressiveFireAdvanceDistance("fCombatSuppressiveFireAdvanceDistance", 128.0f);
}   // namespace f4m_142a0ffc0
