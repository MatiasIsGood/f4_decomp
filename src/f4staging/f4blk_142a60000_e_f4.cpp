// src/f4staging/f4blk_142a60000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6e770
namespace f4m_142a6e770 {
// src: PC_PDB_2019 0x142a6e770: bUseCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e770 and its atexit
// destructor 0x142bc3800.
SettingT<INISettingCollection> bUseCompanionWarping("bUseCompanionWarping:Pathfinding", true);
}   // namespace f4m_142a6e770

// @f4 0x142a6e7d0
namespace f4m_142a6e7d0 {
// src: PC_PDB_2019 0x142a6e7d0: bUsePathDerivedCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e7d0 and its atexit
// destructor 0x142bc3840.
SettingT<INISettingCollection> bUsePathDerivedCompanionWarping("bUsePathDerivedCompanionWarping:Pathfinding", true);
}   // namespace f4m_142a6e7d0

// @f4 0x142a6e850
namespace f4m_142a6e850 {
// src: PC_PDB_2019 0x142a6e850: fCriticalPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e850 and its atexit
// destructor 0x142bc3880.
SettingT<INISettingCollection> fCriticalPathDistanceForCompanionWarping("fCriticalPathDistanceForCompanionWarping:Pathfinding", 6000.0f);
}   // namespace f4m_142a6e850

// @f4 0x142a6ec80
namespace f4m_142a6ec80 {
// src: PC_PDB_2019 0x142a6ec80: bDialgoueCameraPlayShootCameras. One definition, two functions: its dynamic initializer 0x142a6ec80 and its atexit
// destructor 0x142bc3af0.
SettingT<INISettingCollection> bDialgoueCameraPlayShootCameras("bDialogueCaemraPlayerShootCameras:Dialogue", false);
}   // namespace f4m_142a6ec80

// @f4 0x142a6ece0
namespace f4m_142a6ece0 {
// src: PC_PDB_2019 0x142a6ece0: bDialogueCameraPlayerTooClose2ndWay. One definition, two functions: its dynamic initializer 0x142a6ece0 and its atexit
// destructor 0x142bc3b30.
SettingT<INISettingCollection> bDialogueCameraPlayerTooClose2ndWay("bDialogueCameraPlayerTooClose2ndWay:Dialogue", true);
}   // namespace f4m_142a6ece0

// @f4 0x142a6ed40
namespace f4m_142a6ed40 {
// src: PC_PDB_2019 0x142a6ed40: bDialogueCameraSkipNPCtoNPCCamera. One definition, two functions: its dynamic initializer 0x142a6ed40 and its atexit
// destructor 0x142bc3b70.
SettingT<INISettingCollection> bDialogueCameraSkipNPCtoNPCCamera("bDialogueCameraSkipNPCtoNPCCamera:Dialogue", false);
}   // namespace f4m_142a6ed40

// @f4 0x142a6eda0
namespace f4m_142a6eda0 {
// src: PC_PDB_2019 0x142a6eda0: bDialogueCameraSkipShortLineResetTimer. One definition, two functions: its dynamic initializer 0x142a6eda0 and its atexit
// destructor 0x142bc3bb0.
SettingT<INISettingCollection> bDialogueCameraSkipShortLineResetTimer("bDialogueCameraSkipShortLineResetTimer:Dialogue", false);
}   // namespace f4m_142a6eda0
