// src/f4staging/f4blk_142a60000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a62330
namespace f4m_142a62330 {
// src: PC_PDB_2019 0x142a62330: iFramesBetweenClosePointRequests. One definition, two functions: its dynamic initializer 0x142a62330 and its atexit
// destructor 0x142bbc6e0.
SettingT<INISettingCollection> iFramesBetweenClosePointRequests("iFramesBetweenClosePointRequests:AI", 10);
}   // namespace f4m_142a62330

// @f4 0x142a62a70
namespace f4m_142a62a70 {
// src: PC_PDB_2019 0x142a62a70: sCrimeTypeAttack. One definition, two functions: its dynamic initializer 0x142a62a70 and its atexit
// destructor 0x142bbc980.
SettingT<GameSettingCollection> sCrimeTypeAttack("sCrimeTypeAttack", "Attack");
}   // namespace f4m_142a62a70

// @f4 0x142a62ad0
namespace f4m_142a62ad0 {
// src: PC_PDB_2019 0x142a62ad0: sCrimeTypeEscape. One definition, two functions: its dynamic initializer 0x142a62ad0 and its atexit
// destructor 0x142bbc9c0.
SettingT<GameSettingCollection> sCrimeTypeEscape("sCrimeTypeEscape", "Escape Jail");
}   // namespace f4m_142a62ad0

// @f4 0x142a62b30
namespace f4m_142a62b30 {
// src: PC_PDB_2019 0x142a62b30: sCrimeTypeMurder. One definition, two functions: its dynamic initializer 0x142a62b30 and its atexit
// destructor 0x142bbca00.
SettingT<GameSettingCollection> sCrimeTypeMurder("sCrimeTypeMurder", "Murder");
}   // namespace f4m_142a62b30

// @f4 0x142a62b90
namespace f4m_142a62b90 {
// src: PC_PDB_2019 0x142a62b90: sCrimeTypePickpocket. One definition, two functions: its dynamic initializer 0x142a62b90 and its atexit
// destructor 0x142bbca40.
SettingT<GameSettingCollection> sCrimeTypePickpocket("sCrimeTypePickpocket", "Pickpocket");
}   // namespace f4m_142a62b90

// @f4 0x142a62bf0
namespace f4m_142a62bf0 {
// src: PC_PDB_2019 0x142a62bf0: sCrimeTypeSteal. One definition, two functions: its dynamic initializer 0x142a62bf0 and its atexit
// destructor 0x142bbca80.
SettingT<GameSettingCollection> sCrimeTypeSteal("sCrimeTypeSteal", "Steal");
}   // namespace f4m_142a62bf0

// @f4 0x142a62c50
namespace f4m_142a62c50 {
// src: PC_PDB_2019 0x142a62c50: sCrimeTypeTrespass. One definition, two functions: its dynamic initializer 0x142a62c50 and its atexit
// destructor 0x142bbcac0.
SettingT<GameSettingCollection> sCrimeTypeTrespass("sCrimeTypeTrespass", "Trespass");
}   // namespace f4m_142a62c50
