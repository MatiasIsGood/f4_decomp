// src/f4staging/f4blk_1429c0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429cc4b0
namespace f4m_1429cc4b0 {
// src: PC_PDB_2019 0x1429cc4b0: bAllowPluginPreCalcDataWipe. One definition, two functions: its dynamic initializer 0x1429cc4b0 and its atexit
// destructor 0x142b69360.
SettingT<INISettingCollection> bAllowPluginPreCalcDataWipe("bAllowPluginPreCalcDataWipe:General", true);
}   // namespace f4m_1429cc4b0

// @f4 0x1429cc510
namespace f4m_1429cc510 {
// src: PC_PDB_2019 0x1429cc510: bDefaultCOCPlacement. One definition, two functions: its dynamic initializer 0x1429cc510 and its atexit
// destructor 0x142b693a0.
SettingT<INISettingCollection> bDefaultCOCPlacement("bDefaultCOCPlacement:General", false);
}   // namespace f4m_1429cc510

// @f4 0x1429cc570
namespace f4m_1429cc570 {
// src: PC_PDB_2019 0x1429cc570: bUseCombinedObjects. One definition, two functions: its dynamic initializer 0x1429cc570 and its atexit
// destructor 0x142b693e0.
SettingT<INISettingCollection> bUseCombinedObjects("bUseCombinedObjects:General", true);
}   // namespace f4m_1429cc570

// @f4 0x1429cc5d0
namespace f4m_1429cc5d0 {
// src: PC_PDB_2019 0x1429cc5d0: bUseMultibounds. One definition, two functions: its dynamic initializer 0x1429cc5d0 and its atexit
// destructor 0x142b69420.
SettingT<INISettingCollection> bUseMultibounds("bUseMultibounds:General", true);
}   // namespace f4m_1429cc5d0

// @f4 0x1429cc650
namespace f4m_1429cc650 {
// src: PC_PDB_2019 0x1429cc650: fFlickeringLightDistance. One definition, two functions: its dynamic initializer 0x1429cc650 and its atexit
// destructor 0x142b69500.
SettingT<INISettingCollection> fFlickeringLightDistance("fFlickeringLightDistance:General", 1024.0f);
}   // namespace f4m_1429cc650

// @f4 0x1429cc740
namespace f4m_1429cc740 {
// src: PC_PDB_2019 0x1429cc740: fSmallObjectSize. One definition, two functions: its dynamic initializer 0x1429cc740 and its atexit
// destructor 0x142b69540.
SettingT<INISettingCollection> fSmallObjectSize("fSmallObjectSize:General", 100.0f);
}   // namespace f4m_1429cc740

// @f4 0x1429cc7b0
namespace f4m_1429cc7b0 {
// src: PC_PDB_2019 0x1429cc7b0: iMaxAnimatedRefDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc7b0 and its atexit
// destructor 0x142b69580.
SettingT<INISettingCollection> iMaxAnimatedRefDelayFrames("iMaxAnimatedRefDelayFrames:Animation", 1);
}   // namespace f4m_1429cc7b0

// @f4 0x1429cc810
namespace f4m_1429cc810 {
// src: PC_PDB_2019 0x1429cc810: iMaxAnimatedRefPhysicsDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc810 and its atexit
// destructor 0x142b695c0.
SettingT<INISettingCollection> iMaxAnimatedRefPhysicsDelayFrames("iMaxAnimatedRefPhysicsDelayFrames:Animation", 1);
}   // namespace f4m_1429cc810

// @f4 0x1429cc870
namespace f4m_1429cc870 {
// src: PC_PDB_2019 0x1429cc870: iMinAnimatedRefDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc870 and its atexit
// destructor 0x142b69600.
SettingT<INISettingCollection> iMinAnimatedRefDelayFrames("iMinAnimatedRefDelayFrames:Animation", 1);
}   // namespace f4m_1429cc870

// @f4 0x1429cc8d0
namespace f4m_1429cc8d0 {
// src: PC_PDB_2019 0x1429cc8d0: iNumCellWorldExtents. One definition, two functions: its dynamic initializer 0x1429cc8d0 and its atexit
// destructor 0x142b69640.
SettingT<INISettingCollection> iNumCellWorldExtents("iNumCellWorldExtents:Havok", 128);
}   // namespace f4m_1429cc8d0

// @f4 0x1429cc9f0
namespace f4m_1429cc9f0 {
// src: PC_PDB_2019 0x1429cc9f0: uDefaultCombinedObjectLevelsXY. One definition, two functions: its dynamic initializer 0x1429cc9f0 and its atexit
// destructor 0x142b69700.
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsXY("uDefaultCombinedObjectLevelsXY:General", 2u);
}   // namespace f4m_1429cc9f0

// @f4 0x1429cca50
namespace f4m_1429cca50 {
// src: PC_PDB_2019 0x1429cca50: uDefaultCombinedObjectLevelsZ. One definition, two functions: its dynamic initializer 0x1429cca50 and its atexit
// destructor 0x142b69740.
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsZ("uDefaultCombinedObjectLevelsZ:General", 4u);
}   // namespace f4m_1429cca50

// @f4 0x1429ccab0
namespace f4m_1429ccab0 {
// src: PC_PDB_2019 0x1429ccab0: uDistantObjectExtraHideDelayMS. One definition, two functions: its dynamic initializer 0x1429ccab0 and its atexit
// destructor 0x142b69780.
SettingT<INISettingCollection> uDistantObjectExtraHideDelayMS("uDistantObjectExtraHideDelayMS:LOD", 0u);
}   // namespace f4m_1429ccab0
