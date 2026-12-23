// src/f4staging/f4blk_1429e0000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ea040
namespace f4m_1429ea040 {
// src: PC_PDB_2019 0x1429ea040: fTimeBetweenIdleChatter. One definition, two functions: its dynamic initializer 0x1429ea040 and its atexit
// destructor 0x142b79a10.
SettingT<GameSettingCollection> fTimeBetweenIdleChatter("fTimeBetweenIdleChatter", 4.0f);
}   // namespace f4m_1429ea040

// @f4 0x1429ea0b0
namespace f4m_1429ea0b0 {
// src: PC_PDB_2019 0x1429ea0b0: fTriggerAvoidPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ea0b0 and its atexit
// destructor 0x142b79a50.
SettingT<GameSettingCollection> fTriggerAvoidPlayerDistance("fTriggerAvoidPlayerDistance", 400.0f);
}   // namespace f4m_1429ea0b0

// @f4 0x1429ea120
namespace f4m_1429ea120 {
// src: PC_PDB_2019 0x1429ea120: fVoiceRateBase. One definition, two functions: its dynamic initializer 0x1429ea120 and its atexit
// destructor 0x142b79a90.
SettingT<GameSettingCollection> fVoiceRateBase("fVoiceRateBase", 5.0f);
}   // namespace f4m_1429ea120

// @f4 0x1429ea190
namespace f4m_1429ea190 {
// src: PC_PDB_2019 0x1429ea190: fWarningTimer. One definition, two functions: its dynamic initializer 0x1429ea190 and its atexit
// destructor 0x142b79ad0.
SettingT<GameSettingCollection> fWarningTimer("fWarningTimer", 5.0f);
}   // namespace f4m_1429ea190

// @f4 0x1429ea200
namespace f4m_1429ea200 {
// src: PC_PDB_2019 0x1429ea200: fWarningWarnTimer. One definition, two functions: its dynamic initializer 0x1429ea200 and its atexit
// destructor 0x142b79b10.
SettingT<GameSettingCollection> fWarningWarnTimer("fWarningWarnTimer", 1.0f);
}   // namespace f4m_1429ea200

// @f4 0x1429ea270
namespace f4m_1429ea270 {
// src: PC_PDB_2019 0x1429ea270: fWaterKnockdownSizeLarge. One definition, two functions: its dynamic initializer 0x1429ea270 and its atexit
// destructor 0x142b79b50.
SettingT<GameSettingCollection> fWaterKnockdownSizeLarge("fWaterKnockdownSizeLarge", 0.75f);
}   // namespace f4m_1429ea270

// @f4 0x1429ea2e0
namespace f4m_1429ea2e0 {
// src: PC_PDB_2019 0x1429ea2e0: fWaterKnockdownSizeNormal. One definition, two functions: its dynamic initializer 0x1429ea2e0 and its atexit
// destructor 0x142b79b90.
SettingT<GameSettingCollection> fWaterKnockdownSizeNormal("fWaterKnockdownSizeNormal", 0.5f);
}   // namespace f4m_1429ea2e0

// @f4 0x1429ea350
namespace f4m_1429ea350 {
// src: PC_PDB_2019 0x1429ea350: fWaterKnockdownSizeSmall. One definition, two functions: its dynamic initializer 0x1429ea350 and its atexit
// destructor 0x142b79bd0.
SettingT<GameSettingCollection> fWaterKnockdownSizeSmall("fWaterKnockdownSizeSmall", 0.25f);
}   // namespace f4m_1429ea350

// @f4 0x1429ea3c0
namespace f4m_1429ea3c0 {
// src: PC_PDB_2019 0x1429ea3c0: fWaterKnockdownSizeVeryLarge. One definition, two functions: its dynamic initializer 0x1429ea3c0 and its atexit
// destructor 0x142b79c10.
SettingT<GameSettingCollection> fWaterKnockdownSizeVeryLarge("fWaterKnockdownSizeVeryLarge", 1.0f);
}   // namespace f4m_1429ea3c0

// @f4 0x1429ea430
namespace f4m_1429ea430 {
// src: PC_PDB_2019 0x1429ea430: fWaterKnockdownVelocity. One definition, two functions: its dynamic initializer 0x1429ea430 and its atexit
// destructor 0x142b79c50.
SettingT<GameSettingCollection> fWaterKnockdownVelocity("fWaterKnockdownVelocity", 10.0f);
}   // namespace f4m_1429ea430

// @f4 0x1429ea4a0
namespace f4m_1429ea4a0 {
// src: PC_PDB_2019 0x1429ea4a0: fXPModBase. One definition, two functions: its dynamic initializer 0x1429ea4a0 and its atexit
// destructor 0x142b79c90.
SettingT<GameSettingCollection> fXPModBase("fXPModBase", 0.5f);
}   // namespace f4m_1429ea4a0

// @f4 0x1429ea510
namespace f4m_1429ea510 {
// src: PC_PDB_2019 0x1429ea510: fXPModMult. One definition, two functions: its dynamic initializer 0x1429ea510 and its atexit
// destructor 0x142b79cd0.
SettingT<GameSettingCollection> fXPModMult("fXPModMult", 0.1f);
}   // namespace f4m_1429ea510
