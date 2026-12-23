// src/f4staging/f4blk_142ac0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142acd060
namespace f4m_142acd060 {
// src: PC_PDB_2019 0x142acd060: fLockMaxAngle. One definition, two functions: its dynamic initializer 0x142acd060 and its atexit
// destructor 0x142bf4280.
SettingT<INISettingCollection> fLockMaxAngle("fLockMaxAngle:Interface", 90.0f);
}   // namespace f4m_142acd060

// @f4 0x142acd7f0
namespace f4m_142acd7f0 {
// src: PC_PDB_2019 0x142acd7f0: fPickMouseRotationSpeed. One definition, two functions: its dynamic initializer 0x142acd7f0 and its atexit
// destructor 0x142bf46c0.
SettingT<INISettingCollection> fPickMouseRotationSpeed("fPickMouseRotationSpeed:Interface", 15.0f);
}   // namespace f4m_142acd7f0

// @f4 0x142acdd60
namespace f4m_142acdd60 {
// src: PC_PDB_2019 0x142acdd60: bAutoSkipMainMenuLogin. One definition, two functions: its dynamic initializer 0x142acdd60 and its atexit
// destructor 0x142bf4a10.
SettingT<INISettingCollection> bAutoSkipMainMenuLogin("bAutoSkipMainMenuLogin:Bethesda.net", true);
}   // namespace f4m_142acdd60

// @f4 0x142acddc0
namespace f4m_142acddc0 {
// src: PC_PDB_2019 0x142acddc0: bPlayMainMenuMusic. One definition, two functions: its dynamic initializer 0x142acddc0 and its atexit
// destructor 0x142bf4a50.
SettingT<INISettingCollection> bPlayMainMenuMusic("bPlayMainMenuMusic:General", true);
}   // namespace f4m_142acddc0

// @f4 0x142acde20
namespace f4m_142acde20 {
// src: PC_PDB_2019 0x142acde20: bShowCrewOnMainMenu. One definition, two functions: its dynamic initializer 0x142acde20 and its atexit
// destructor 0x142bf4a90.
SettingT<INISettingCollection> bShowCrewOnMainMenu("bShowCrewOnMainMenu", true);
}   // namespace f4m_142acde20

// @f4 0x142acde80
namespace f4m_142acde80 {
// src: PC_PDB_2019 0x142acde80: bTEMPEnableMainMenuBink. One definition, two functions: its dynamic initializer 0x142acde80 and its atexit
// destructor 0x142bf4ad0.
SettingT<INISettingCollection> bTEMPEnableMainMenuBink("bEnableMainMenuBink:General", true);
}   // namespace f4m_142acde80

// @f4 0x142acdfa0
namespace f4m_142acdfa0 {
// src: PC_PDB_2019 0x142acdfa0: sBNetDeveloperEmail. One definition, two functions: its dynamic initializer 0x142acdfa0 and its atexit
// destructor 0x142bf4b10.
SettingT<INISettingCollection> sBNetDeveloperEmail("sDeveloperEmail:Bethesda.net", "");
}   // namespace f4m_142acdfa0
