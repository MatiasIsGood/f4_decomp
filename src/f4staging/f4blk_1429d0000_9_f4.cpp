// src/f4staging/f4blk_1429d0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429d90f0
namespace f4m_1429d90f0 {
// src: PC_PDB_2019 0x1429d90f0: fMinSoundVel. One definition, two functions: its dynamic initializer 0x1429d90f0 and its atexit
// destructor 0x142b70150.
SettingT<INISettingCollection> fMinSoundVel("fMinSoundVel:Audio", 30.0f);
}   // namespace f4m_1429d90f0

// @f4 0x1429d94e0
namespace f4m_1429d94e0 {
// src: PC_PDB_2019 0x1429d94e0: bDisableHavokAsserts. One definition, two functions: its dynamic initializer 0x1429d94e0 and its atexit
// destructor 0x142b70310.
SettingT<INISettingCollection> bDisableHavokAsserts("bDisableHavokAsserts:HAVOK", false);
}   // namespace f4m_1429d94e0

// @f4 0x1429d9630
namespace f4m_1429d9630 {
// src: PC_PDB_2019 0x1429d9630: fHitCasterSizeLarge. One definition, two functions: its dynamic initializer 0x1429d9630 and its atexit
// destructor 0x142b70370.
SettingT<GameSettingCollection> fHitCasterSizeLarge("fHitCasterSizeLarge", 24.0f);
}   // namespace f4m_1429d9630

// @f4 0x1429d96a0
namespace f4m_1429d96a0 {
// src: PC_PDB_2019 0x1429d96a0: fHitCasterSizeSmall. One definition, two functions: its dynamic initializer 0x1429d96a0 and its atexit
// destructor 0x142b703b0.
SettingT<GameSettingCollection> fHitCasterSizeSmall("fHitCasterSizeSmall", 12.0f);
}   // namespace f4m_1429d96a0

// @f4 0x1429d9f30
namespace f4m_1429d9f30 {
// src: PC_PDB_2019 0x1429d9f30: fTrapHitEventDelayMS. One definition, two functions: its dynamic initializer 0x1429d9f30 and its atexit
// destructor 0x142b70760.
SettingT<INISettingCollection> fTrapHitEventDelayMS("fTrapHitEventDelayMS:Havok", 500.0f);
}   // namespace f4m_1429d9f30

// @f4 0x1429d9fa0
namespace f4m_1429d9fa0 {
// src: PC_PDB_2019 0x1429d9fa0: fTriggerEventDelayMS. One definition, two functions: its dynamic initializer 0x1429d9fa0 and its atexit
// destructor 0x142b707a0.
SettingT<INISettingCollection> fTriggerEventDelayMS("fTriggerEventDelayMS:Havok", 500.0f);
}   // namespace f4m_1429d9fa0
