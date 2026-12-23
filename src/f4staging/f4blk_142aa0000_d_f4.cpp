// src/f4staging/f4blk_142aa0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aad420
namespace f4m_142aad420 {
// src: PC_PDB_2019 0x142aad420: bAnimateClothOnDead. One definition, two functions: its dynamic initializer 0x142aad420 and its atexit
// destructor 0x142be4770.
SettingT<INISettingCollection> bAnimateClothOnDead("bAnimateClothOnDead:Cloth", false);
}   // namespace f4m_142aad420

// @f4 0x142aad480
namespace f4m_142aad480 {
// src: PC_PDB_2019 0x142aad480: bAnimateClothOnDown. One definition, two functions: its dynamic initializer 0x142aad480 and its atexit
// destructor 0x142be47b0.
SettingT<INISettingCollection> bAnimateClothOnDown("bAnimateClothOnDown:Cloth", true);
}   // namespace f4m_142aad480

// @f4 0x142aad4e0
namespace f4m_142aad4e0 {
// src: PC_PDB_2019 0x142aad4e0: bAnimateClothOnSitSleep. One definition, two functions: its dynamic initializer 0x142aad4e0 and its atexit
// destructor 0x142be47f0.
SettingT<INISettingCollection> bAnimateClothOnSitSleep("bAnimateClothOnSitSleep:Cloth", true);
}   // namespace f4m_142aad4e0

// @f4 0x142aad540
namespace f4m_142aad540 {
// src: PC_PDB_2019 0x142aad540: bAnimateClothOnSwim. One definition, two functions: its dynamic initializer 0x142aad540 and its atexit
// destructor 0x142be4830.
SettingT<INISettingCollection> bAnimateClothOnSwim("bAnimateClothOnSwim:Cloth", true);
}   // namespace f4m_142aad540

// @f4 0x142aad5a0
namespace f4m_142aad5a0 {
// src: PC_PDB_2019 0x142aad5a0: bConstantlySwitchClothLOD. One definition, two functions: its dynamic initializer 0x142aad5a0 and its atexit
// destructor 0x142be4870.
SettingT<INISettingCollection> bConstantlySwitchClothLOD("bConstantlySwitchClothLOD:Cloth", false);
}   // namespace f4m_142aad5a0

// @f4 0x142aad600
namespace f4m_142aad600 {
// src: PC_PDB_2019 0x142aad600: bParallelAnimUpdateS. One definition, two functions: its dynamic initializer 0x142aad600 and its atexit
// destructor 0x142be48b0.
SettingT<INISettingCollection> bParallelAnimUpdateS("bParallelAnimUpdate:General", false);
}   // namespace f4m_142aad600

// @f4 0x142aad660
namespace f4m_142aad660 {
// src: PC_PDB_2019 0x142aad660: bRunMiddleLowLevelProcess. One definition, two functions: its dynamic initializer 0x142aad660 and its atexit
// destructor 0x142be48f0.
SettingT<INISettingCollection> bRunMiddleLowLevelProcess("bRunMiddleLowLevelProcess:General", true);
}   // namespace f4m_142aad660

// @f4 0x142aad6c0
namespace f4m_142aad6c0 {
// src: PC_PDB_2019 0x142aad6c0: bSimulateClothDisable. One definition, two functions: its dynamic initializer 0x142aad6c0 and its atexit
// destructor 0x142be4930.
SettingT<INISettingCollection> bSimulateClothDisable("bSimulateClothDisable:Cloth", false);
}   // namespace f4m_142aad6c0

// @f4 0x142aadac0
namespace f4m_142aadac0 {
// src: PC_PDB_2019 0x142aadac0: iLowProcessingMilliseconds. One definition, two functions: its dynamic initializer 0x142aadac0 and its atexit
// destructor 0x142be4b30.
SettingT<INISettingCollection> iLowProcessingMilliseconds("iLowProcessingMilliseconds:General", 2);
}   // namespace f4m_142aadac0
