// src/f4staging/f4blk_1429e0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ec020
namespace f4m_1429ec020 {
// src: PC_PDB_2019 0x1429ec020: iSoundLevelQuiet. One definition, two functions: its dynamic initializer 0x1429ec020 and its atexit
// destructor 0x142b7aed0.
SettingT<GameSettingCollection> iSoundLevelQuiet("iSoundLevelQuiet", 25);
}   // namespace f4m_1429ec020

// @f4 0x1429ec080
namespace f4m_1429ec080 {
// src: PC_PDB_2019 0x1429ec080: iSoundLevelSilent. One definition, two functions: its dynamic initializer 0x1429ec080 and its atexit
// destructor 0x142b7af10.
SettingT<GameSettingCollection> iSoundLevelSilent("iSoundLevelSilent", 10);
}   // namespace f4m_1429ec080

// @f4 0x1429ec0e0
namespace f4m_1429ec0e0 {
// src: PC_PDB_2019 0x1429ec0e0: iSoundLevelVeryLoud. One definition, two functions: its dynamic initializer 0x1429ec0e0 and its atexit
// destructor 0x142b7af50.
SettingT<GameSettingCollection> iSoundLevelVeryLoud("iSoundLevelVeryLoud", 200);
}   // namespace f4m_1429ec0e0

// @f4 0x1429ec140
namespace f4m_1429ec140 {
// src: PC_PDB_2019 0x1429ec140: iStealWarnings. One definition, two functions: its dynamic initializer 0x1429ec140 and its atexit
// destructor 0x142b7af90.
SettingT<GameSettingCollection> iStealWarnings("iStealWarnings", 2);
}   // namespace f4m_1429ec140

// @f4 0x1429ec1a0
namespace f4m_1429ec1a0 {
// src: PC_PDB_2019 0x1429ec1a0: iTrespassWarnings. One definition, two functions: its dynamic initializer 0x1429ec1a0 and its atexit
// destructor 0x142b7afd0.
SettingT<GameSettingCollection> iTrespassWarnings("iTrespassWarnings", 2);
}   // namespace f4m_1429ec1a0

// @f4 0x1429ec200
namespace f4m_1429ec200 {
// src: PC_PDB_2019 0x1429ec200: iVoicePointsDefault. One definition, two functions: its dynamic initializer 0x1429ec200 and its atexit
// destructor 0x142b7b010.
SettingT<GameSettingCollection> iVoicePointsDefault("iVoicePointsDefault", 50);
}   // namespace f4m_1429ec200

// @f4 0x1429ec2c0
namespace f4m_1429ec2c0 {
// src: PC_PDB_2019 0x1429ec2c0: bCombatChargingAimPowerAttacks. One definition, two functions: its dynamic initializer 0x1429ec2c0 and its atexit
// destructor 0x142b7b050.
SettingT<GameSettingCollection> bCombatChargingAimPowerAttacks("bCombatChargingAimPowerAttacks", true);
}   // namespace f4m_1429ec2c0

// @f4 0x1429ec320
namespace f4m_1429ec320 {
// src: PC_PDB_2019 0x1429ec320: bCombatFurnitureShouldReload. One definition, two functions: its dynamic initializer 0x1429ec320 and its atexit
// destructor 0x142b7b090.
SettingT<GameSettingCollection> bCombatFurnitureShouldReload("bCombatFurnitureShouldReload", false);
}   // namespace f4m_1429ec320

// @f4 0x1429ec380
namespace f4m_1429ec380 {
// src: PC_PDB_2019 0x1429ec380: fCombatAcquireArmorFindBatteryDistance. One definition, two functions: its dynamic initializer 0x1429ec380 and its atexit
// destructor 0x142b7b0d0.
SettingT<GameSettingCollection> fCombatAcquireArmorFindBatteryDistance("fCombatAcquireArmorFindBatteryDistance", 384.0f);
}   // namespace f4m_1429ec380

// @f4 0x1429ec3f0
namespace f4m_1429ec3f0 {
// src: PC_PDB_2019 0x1429ec3f0: fCombatAcquireItemPickupAnimationDelay. One definition, two functions: its dynamic initializer 0x1429ec3f0 and its atexit
// destructor 0x142b7b110.
SettingT<GameSettingCollection> fCombatAcquireItemPickupAnimationDelay("fCombatAcquireItemPickupAnimationDelay", 0.0f);
}   // namespace f4m_1429ec3f0

// @f4 0x1429eca10
namespace f4m_1429eca10 {
// src: PC_PDB_2019 0x1429eca10: fCombatAcquireObjectOptimalRangeOffset. One definition, two functions: its dynamic initializer 0x1429eca10 and its atexit
// destructor 0x142b7b490.
SettingT<GameSettingCollection> fCombatAcquireObjectOptimalRangeOffset("fCombatAcquireObjectOptimalRangeOffset", 384.0f);
}   // namespace f4m_1429eca10
