// src/f4staging/f4blk_142b50000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b5a930
namespace f4m_142b5a930 {
// src: PC_PDB_2019 0x1429b2190: bProgressiveCellAttach. One definition, two functions: its dynamic initializer 0x1429b2190 and its atexit
// destructor 0x142b5a930.
SettingT<INISettingCollection> bProgressiveCellAttach("bProgressiveCellAttach:General", false);
}   // namespace f4m_142b5a930

// @f4 0x142b5a970
namespace f4m_142b5a970 {
// src: PC_PDB_2019 0x1429b21f0: bProgressiveCellDetach. One definition, two functions: its dynamic initializer 0x1429b21f0 and its atexit
// destructor 0x142b5a970.
SettingT<INISettingCollection> bProgressiveCellDetach("bProgressiveCellDetach:General", false);
}   // namespace f4m_142b5a970

// @f4 0x142b5a9f0
namespace f4m_142b5a9f0 {
// src: PC_PDB_2019 0x1429b22d0: uGridsToLoad. One definition, two functions: its dynamic initializer 0x1429b22d0 and its atexit
// destructor 0x142b5a9f0.
SettingT<INIPrefSettingCollection> uGridsToLoad("uGridsToLoad:General", 5u);
}   // namespace f4m_142b5a9f0

// @f4 0x142b5aae0
namespace f4m_142b5aae0 {
// src: PC_PDB_2019 0x1429b24c0: bJetpackInitialThrustOnlyOnTakeoff. One definition, two functions: its dynamic initializer 0x1429b24c0 and its atexit
// destructor 0x142b5aae0.
SettingT<GameSettingCollection> bJetpackInitialThrustOnlyOnTakeoff("bJetpackInitialThrustOnlyOnTakeoff", true);
}   // namespace f4m_142b5aae0

// @f4 0x142b5ab20
namespace f4m_142b5ab20 {
// src: PC_PDB_2019 0x1429b2520: fJetpackDrainIntial. One definition, two functions: its dynamic initializer 0x1429b2520 and its atexit
// destructor 0x142b5ab20.
SettingT<GameSettingCollection> fJetpackDrainIntial("fJetpackDrainInital", 45.0f);
}   // namespace f4m_142b5ab20

// @f4 0x142b5ab60
namespace f4m_142b5ab60 {
// src: PC_PDB_2019 0x1429b2590: fJetpackDrainSustained. One definition, two functions: its dynamic initializer 0x1429b2590 and its atexit
// destructor 0x142b5ab60.
SettingT<GameSettingCollection> fJetpackDrainSustained("fJetpackDrainSustained", 16.0f);
}   // namespace f4m_142b5ab60

// @f4 0x142b5aba0
namespace f4m_142b5aba0 {
// src: PC_PDB_2019 0x1429b2600: fJetpackMinFuelRequired. One definition, two functions: its dynamic initializer 0x1429b2600 and its atexit
// destructor 0x142b5aba0.
SettingT<GameSettingCollection> fJetpackMinFuelRequired("fJetpackMinFuelRequired", 3.0f);
}   // namespace f4m_142b5aba0

// @f4 0x142b5abe0
namespace f4m_142b5abe0 {
// src: PC_PDB_2019 0x1429b2670: fJetpackThrustInital. One definition, two functions: its dynamic initializer 0x1429b2670 and its atexit
// destructor 0x142b5abe0.
SettingT<GameSettingCollection> fJetpackThrustInital("fJetpackThrustInitial", 350.0f);
}   // namespace f4m_142b5abe0

// @f4 0x142b5ac20
namespace f4m_142b5ac20 {
// src: PC_PDB_2019 0x1429b26e0: fJetpackThrustSustained. One definition, two functions: its dynamic initializer 0x1429b26e0 and its atexit
// destructor 0x142b5ac20.
SettingT<GameSettingCollection> fJetpackThrustSustained("fJetpackThrustSustained", 85.0f);
}   // namespace f4m_142b5ac20

// @f4 0x142b5ac60
namespace f4m_142b5ac60 {
// src: PC_PDB_2019 0x1429b2750: fJetpackTimeToSustained. One definition, two functions: its dynamic initializer 0x1429b2750 and its atexit
// destructor 0x142b5ac60.
SettingT<GameSettingCollection> fJetpackTimeToSustained("fJetpackTimeToSustained", 0.6f);
}   // namespace f4m_142b5ac60

// @f4 0x142b5aeb0
namespace f4m_142b5aeb0 {
// src: PC_PDB_2019 0x1429b2bd0: bCullLocalMap. One definition, two functions: its dynamic initializer 0x1429b2bd0 and its atexit
// destructor 0x142b5aeb0.
SettingT<INISettingCollection> bCullLocalMap("bCullLocalMap:MapMenu", true);
}   // namespace f4m_142b5aeb0

// @f4 0x142b5aef0
namespace f4m_142b5aef0 {
// src: PC_PDB_2019 0x1429b2c70: fMapLocalHeight_G. One definition, two functions: its dynamic initializer 0x1429b2c70 and its atexit
// destructor 0x142b5aef0.
SettingT<INISettingCollection> fMapLocalHeight_G("fMapLocalHeight:MapMenu", 15000.0f);
}   // namespace f4m_142b5aef0

// @f4 0x142b5af30
namespace f4m_142b5af30 {
// src: PC_PDB_2019 0x1429b2d40: uiCompanionLocalMapMaxCells. One definition, two functions: its dynamic initializer 0x1429b2d40 and its atexit
// destructor 0x142b5af30.
SettingT<INISettingCollection> uiCompanionLocalMapMaxCells("uiCompanionLocalMapMaxCells:MapMenu", 5u);
}   // namespace f4m_142b5af30
