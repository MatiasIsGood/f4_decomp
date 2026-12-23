// src/f4staging/f4blk_142a60000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6c200
namespace f4m_142a6c200 {
// src: PC_PDB_2019 0x142a6c200: strPlayerCharacterBehavior1stPGraphName. One definition, two functions: its dynamic initializer 0x142a6c200 and its atexit
// destructor 0x142bc2710.
SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphName("strPlayerCharacterBehavior1stPGraphName:Animation", "FirstPersonBase.hkx");
}   // namespace f4m_142a6c200

// @f4 0x142a6c260
namespace f4m_142a6c260 {
// src: PC_PDB_2019 0x142a6c260: strPlayerCharacterBehavior1stPGraphPathAddition. One definition, two functions: its dynamic initializer 0x142a6c260 and its atexit
// destructor 0x142bc2750.
SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphPathAddition("strPlayerCharacterBehavior1stPGraphPathAddition:Animation", "_1stPerson\\");
}   // namespace f4m_142a6c260

// @f4 0x142a6c6c0
namespace f4m_142a6c6c0 {
// src: PC_PDB_2019 0x142a6c6c0: bDisplayMarkWarningS. One definition, two functions: its dynamic initializer 0x142a6c6c0 and its atexit
// destructor 0x142bc29c0.
SettingT<INISettingCollection> bDisplayMarkWarningS("bDisplayMarkWarning:Animation", false);
}   // namespace f4m_142a6c6c0
