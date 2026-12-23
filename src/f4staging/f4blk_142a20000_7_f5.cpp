// src/f4staging/f4blk_142a20000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a27010
namespace f4m_142a27010 {
// src: PC_PDB_2019 0x142a27010: fWeaponConditionRateOfFire10. One definition, two functions: its dynamic initializer 0x142a27010 and its atexit
// destructor 0x142b9c8b0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire10("fWeaponConditionRateOfFire10", 1.0f);
}   // namespace f4m_142a27010

// @f4 0x142a270f0
namespace f4m_142a270f0 {
// src: PC_PDB_2019 0x142a270f0: fWeaponConditionRateOfFire2. One definition, two functions: its dynamic initializer 0x142a270f0 and its atexit
// destructor 0x142b9c930.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire2("fWeaponConditionRateOfFire2", 0.55f);
}   // namespace f4m_142a270f0

// @f4 0x142a27630
namespace f4m_142a27630 {
// src: PC_PDB_2019 0x142a27630: fWeaponConditionReloadJam4. One definition, two functions: its dynamic initializer 0x142a27630 and its atexit
// destructor 0x142b9cc30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam4("fWeaponConditionReloadJam4", 0.25f);
}   // namespace f4m_142a27630

// @f4 0x142a27940
namespace f4m_142a27940 {
// src: PC_PDB_2019 0x142a27940: fWeaponConditionSpread1. One definition, two functions: its dynamic initializer 0x142a27940 and its atexit
// destructor 0x142b9cdf0.
SettingT<GameSettingCollection> fWeaponConditionSpread1("fWeaponConditionSpread1", 1.0f);
}   // namespace f4m_142a27940

// @f4 0x142a279b0
namespace f4m_142a279b0 {
// src: PC_PDB_2019 0x142a279b0: fWeaponConditionSpread2. One definition, two functions: its dynamic initializer 0x142a279b0 and its atexit
// destructor 0x142b9ce30.
SettingT<GameSettingCollection> fWeaponConditionSpread2("fWeaponConditionSpread2", 0.8f);
}   // namespace f4m_142a279b0

// @f4 0x142a27a20
namespace f4m_142a27a20 {
// src: PC_PDB_2019 0x142a27a20: fWeaponConditionSpread3. One definition, two functions: its dynamic initializer 0x142a27a20 and its atexit
// destructor 0x142b9ce70.
SettingT<GameSettingCollection> fWeaponConditionSpread3("fWeaponConditionSpread3", 0.7f);
}   // namespace f4m_142a27a20

// @f4 0x142a27a90
namespace f4m_142a27a90 {
// src: PC_PDB_2019 0x142a27a90: fWeaponConditionSpread4. One definition, two functions: its dynamic initializer 0x142a27a90 and its atexit
// destructor 0x142b9ceb0.
SettingT<GameSettingCollection> fWeaponConditionSpread4("fWeaponConditionSpread4", 0.6f);
}   // namespace f4m_142a27a90

// @f4 0x142a27b70
namespace f4m_142a27b70 {
// src: PC_PDB_2019 0x142a27b70: fWeaponConditionSpread6. One definition, two functions: its dynamic initializer 0x142a27b70 and its atexit
// destructor 0x142b9cf30.
SettingT<GameSettingCollection> fWeaponConditionSpread6("fWeaponConditionSpread6", 0.4f);
}   // namespace f4m_142a27b70

// @f4 0x142a27cc0
namespace f4m_142a27cc0 {
// src: PC_PDB_2019 0x142a27cc0: fWeaponConditionSpread9. One definition, two functions: its dynamic initializer 0x142a27cc0 and its atexit
// destructor 0x142b9cff0.
SettingT<GameSettingCollection> fWeaponConditionSpread9("fWeaponConditionSpread9", 0.1f);
}   // namespace f4m_142a27cc0
