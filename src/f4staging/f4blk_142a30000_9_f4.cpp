// src/f4staging/f4blk_142a30000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a39100
namespace f4m_142a39100 {
// src: PC_PDB_2019 0x142a39100: fMagicDualCastingTimeBase. One definition, two functions: its dynamic initializer 0x142a39100 and its atexit
// destructor 0x142ba72e0.
SettingT<GameSettingCollection> fMagicDualCastingTimeBase("fMagicDualCastingTimeBase", 0.0f);
}   // namespace f4m_142a39100

// @f4 0x142a396b0
namespace f4m_142a396b0 {
// src: PC_PDB_2019 0x142a396b0: fMagicExplosionPowerMin. One definition, two functions: its dynamic initializer 0x142a396b0 and its atexit
// destructor 0x142ba7620.
SettingT<GameSettingCollection> fMagicExplosionPowerMin("fMagicExplosionPowerMin", 0.0f);
}   // namespace f4m_142a396b0

// @f4 0x142a39720
namespace f4m_142a39720 {
// src: PC_PDB_2019 0x142a39720: fMagicExplosionPowerMult. One definition, two functions: its dynamic initializer 0x142a39720 and its atexit
// destructor 0x142ba7660.
SettingT<GameSettingCollection> fMagicExplosionPowerMult("fMagicExplosionPowerMult", 0.4f);
}   // namespace f4m_142a39720

// @f4 0x142a39800
namespace f4m_142a39800 {
// src: PC_PDB_2019 0x142a39800: fMagicLesserPowerCooldownTimer. One definition, two functions: its dynamic initializer 0x142a39800 and its atexit
// destructor 0x142ba76e0.
SettingT<GameSettingCollection> fMagicLesserPowerCooldownTimer("fMagicLesserPowerCooldownTimer", 3.0f);
}   // namespace f4m_142a39800

// @f4 0x142a398e0
namespace f4m_142a398e0 {
// src: PC_PDB_2019 0x142a398e0: fMagicLightHeightOffset. One definition, two functions: its dynamic initializer 0x142a398e0 and its atexit
// destructor 0x142ba7760.
SettingT<GameSettingCollection> fMagicLightHeightOffset("fMagicLightHeightOffset", 10.0f);
}   // namespace f4m_142a398e0

// @f4 0x142a39950
namespace f4m_142a39950 {
// src: PC_PDB_2019 0x142a39950: fMagicLightRadiusBase. One definition, two functions: its dynamic initializer 0x142a39950 and its atexit
// destructor 0x142ba77a0.
SettingT<GameSettingCollection> fMagicLightRadiusBase("fMagicLightRadiusBase", 0.0f);
}   // namespace f4m_142a39950

// @f4 0x142a399c0
namespace f4m_142a399c0 {
// src: PC_PDB_2019 0x142a399c0: fMagicLightSideOffset. One definition, two functions: its dynamic initializer 0x142a399c0 and its atexit
// destructor 0x142ba77e0.
SettingT<GameSettingCollection> fMagicLightSideOffset("fMagicLightSideOffset", 0.0f);
}   // namespace f4m_142a399c0

// @f4 0x142a39bf0
namespace f4m_142a39bf0 {
// src: PC_PDB_2019 0x142a39bf0: fMagicProjectileMaxDistance. One definition, two functions: its dynamic initializer 0x142a39bf0 and its atexit
// destructor 0x142ba7920.
SettingT<GameSettingCollection> fMagicProjectileMaxDistance("fMagicProjectileMaxDistance", 10000.0f);
}   // namespace f4m_142a39bf0
