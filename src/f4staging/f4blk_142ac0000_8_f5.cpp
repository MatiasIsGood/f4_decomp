// src/f4staging/f4blk_142ac0000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac8030
namespace f4m_142ac8030 {
// src: PC_PDB_2019 0x142ac8030: fDialogueScreenDivider. One definition, two functions: its dynamic initializer 0x142ac8030 and its atexit
// destructor 0x142bf12d0.
SettingT<INISettingCollection> fDialogueScreenDivider("fDialogueScreenDivider:Dialogue", 0.2f);
}   // namespace f4m_142ac8030

// @f4 0x142ac8fa0
namespace f4m_142ac8fa0 {
// src: PC_PDB_2019 0x142ac8fa0: fPAEmergencyLightBlinkPercent. One definition, two functions: its dynamic initializer 0x142ac8fa0 and its atexit
// destructor 0x142bf1f90.
SettingT<INISettingCollection> fPAEmergencyLightBlinkPercent("fPAEmergencyLightBlinkPercent:Interface", 0.15f);
}   // namespace f4m_142ac8fa0
