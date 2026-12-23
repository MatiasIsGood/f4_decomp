// src/f4staging/f4blk_1429b0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b2190
namespace f4m_1429b2190 {
// src: PC_PDB_2019 0x1429b2190: bProgressiveCellAttach. One definition, two functions: its dynamic initializer 0x1429b2190 and its atexit
// destructor 0x142b5a930.
SettingT<INISettingCollection> bProgressiveCellAttach("bProgressiveCellAttach:General", false);
}   // namespace f4m_1429b2190

// @f4 0x1429b21f0
namespace f4m_1429b21f0 {
// src: PC_PDB_2019 0x1429b21f0: bProgressiveCellDetach. One definition, two functions: its dynamic initializer 0x1429b21f0 and its atexit
// destructor 0x142b5a970.
SettingT<INISettingCollection> bProgressiveCellDetach("bProgressiveCellDetach:General", false);
}   // namespace f4m_1429b21f0

// @f4 0x1429b22d0
namespace f4m_1429b22d0 {
// src: PC_PDB_2019 0x1429b22d0: uGridsToLoad. One definition, two functions: its dynamic initializer 0x1429b22d0 and its atexit
// destructor 0x142b5a9f0.
SettingT<INIPrefSettingCollection> uGridsToLoad("uGridsToLoad:General", 5u);
}   // namespace f4m_1429b22d0

// @f4 0x1429b24c0
namespace f4m_1429b24c0 {
// src: PC_PDB_2019 0x1429b24c0: bJetpackInitialThrustOnlyOnTakeoff. One definition, two functions: its dynamic initializer 0x1429b24c0 and its atexit
// destructor 0x142b5aae0.
SettingT<GameSettingCollection> bJetpackInitialThrustOnlyOnTakeoff("bJetpackInitialThrustOnlyOnTakeoff", true);
}   // namespace f4m_1429b24c0

// @f4 0x1429b2bd0
namespace f4m_1429b2bd0 {
// src: PC_PDB_2019 0x1429b2bd0: bCullLocalMap. One definition, two functions: its dynamic initializer 0x1429b2bd0 and its atexit
// destructor 0x142b5aeb0.
SettingT<INISettingCollection> bCullLocalMap("bCullLocalMap:MapMenu", true);
}   // namespace f4m_1429b2bd0

// @f4 0x1429b2c70
namespace f4m_1429b2c70 {
// src: PC_PDB_2019 0x1429b2c70: fMapLocalHeight_G. One definition, two functions: its dynamic initializer 0x1429b2c70 and its atexit
// destructor 0x142b5aef0.
SettingT<INISettingCollection> fMapLocalHeight_G("fMapLocalHeight:MapMenu", 15000.0f);
}   // namespace f4m_1429b2c70

// @f4 0x1429b2d40
namespace f4m_1429b2d40 {
// src: PC_PDB_2019 0x1429b2d40: uiCompanionLocalMapMaxCells. One definition, two functions: its dynamic initializer 0x1429b2d40 and its atexit
// destructor 0x142b5af30.
SettingT<INISettingCollection> uiCompanionLocalMapMaxCells("uiCompanionLocalMapMaxCells:MapMenu", 5u);
}   // namespace f4m_1429b2d40
