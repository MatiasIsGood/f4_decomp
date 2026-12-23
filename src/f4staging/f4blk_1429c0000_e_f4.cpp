// src/f4staging/f4blk_1429c0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ce110
namespace f4m_1429ce110 {
// src: PC_PDB_2019 0x1429ce110: bFileControllerOnRoot. One definition, two functions: its dynamic initializer 0x1429ce110 and its atexit
// destructor 0x142b6a400.
SettingT<INISettingCollection> bFileControllerOnRoot("bFileControllerOnRoot:TestAllCells", true);
}   // namespace f4m_1429ce110

// @f4 0x1429ce550
namespace f4m_1429ce550 {
// src: PC_PDB_2019 0x1429ce550: iCalcLevelAdjustDown. One definition, two functions: its dynamic initializer 0x1429ce550 and its atexit
// destructor 0x142b6aae0.
SettingT<GameSettingCollection> iCalcLevelAdjustDown("iCalcLevelAdjustDown", 1);
}   // namespace f4m_1429ce550

// @f4 0x1429ce5b0
namespace f4m_1429ce5b0 {
// src: PC_PDB_2019 0x1429ce5b0: iCalcLevelAdjustUp. One definition, two functions: its dynamic initializer 0x1429ce5b0 and its atexit
// destructor 0x142b6ab20.
SettingT<GameSettingCollection> iCalcLevelAdjustUp("iCalcLevelAdjustUp", 1);
}   // namespace f4m_1429ce5b0

// @f4 0x1429cecc0
namespace f4m_1429cecc0 {
// src: PC_PDB_2019 0x1429cecc0: fDragonLandingZoneClearRadius. One definition, two functions: its dynamic initializer 0x1429cecc0 and its atexit
// destructor 0x142b6af50.
SettingT<GameSettingCollection> fDragonLandingZoneClearRadius("fDragonLandingZoneClearRadius", 256.0f);
}   // namespace f4m_1429cecc0

// @f4 0x1429ced90
namespace f4m_1429ced90 {
// src: PC_PDB_2019 0x1429ced90: iPrefetchCellBufferSize. One definition, two functions: its dynamic initializer 0x1429ced90 and its atexit
// destructor 0x142b6af90.
SettingT<INISettingCollection> iPrefetchCellBufferSize("iPrefetchCellBufferSize:General", 65536);
}   // namespace f4m_1429ced90
