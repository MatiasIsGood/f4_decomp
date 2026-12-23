// src/f4staging/f4blk_142a00000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a020a0
namespace f4m_142a020a0 {
// src: PC_PDB_2019 0x142a020a0: fCombatHoverStrafeMinHoverTime. One definition, two functions: its dynamic initializer 0x142a020a0 and its atexit
// destructor 0x142b87850.
SettingT<GameSettingCollection> fCombatHoverStrafeMinHoverTime("fCombatHoverStrafeMinHoverTime", 0.0f);
}   // namespace f4m_142a020a0

// @f4 0x142a02960
namespace f4m_142a02960 {
// src: PC_PDB_2019 0x142a02960: fCombatInventoryMinEquipTimeStaff. One definition, two functions: its dynamic initializer 0x142a02960 and its atexit
// destructor 0x142b87d50.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeStaff("fCombatInventoryMinEquipTimeStaff", 5.0f);
}   // namespace f4m_142a02960

// @f4 0x142a02ff0
namespace f4m_142a02ff0 {
// src: PC_PDB_2019 0x142a02ff0: fCombatInventoryShieldEquipRange. One definition, two functions: its dynamic initializer 0x142a02ff0 and its atexit
// destructor 0x142b88110.
SettingT<GameSettingCollection> fCombatInventoryShieldEquipRange("fCombatInventoryShieldEquipRange", 256.0f);
}   // namespace f4m_142a02ff0
