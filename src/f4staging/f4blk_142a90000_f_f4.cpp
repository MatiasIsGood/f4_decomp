// src/f4staging/f4blk_142a90000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a9f730
namespace f4m_142a9f730 {
// src: PC_PDB_2019 0x142a9f730: bAllowMergeInstancing. One definition, two functions: its dynamic initializer 0x142a9f730 and its atexit
// destructor 0x142bd9a60.
SettingT<INISettingCollection> bAllowMergeInstancing("bAllowMergeInstancing:Display", true);
}   // namespace f4m_142a9f730

// @f4 0x142a9f790
namespace f4m_142a9f790 {
// src: PC_PDB_2019 0x142a9f790: bAllowTextureFallback. One definition, two functions: its dynamic initializer 0x142a9f790 and its atexit
// destructor 0x142bd9aa0.
SettingT<INISettingCollection> bAllowTextureFallback("bAllowTextureFallback:General", true);
}   // namespace f4m_142a9f790

// @f4 0x142a9f7f0
namespace f4m_142a9f7f0 {
// src: PC_PDB_2019 0x142a9f7f0: bAllowYesToAll. One definition, two functions: its dynamic initializer 0x142a9f7f0 and its atexit
// destructor 0x142bd9ae0.
SettingT<INISettingCollection> bAllowYesToAll("bAllowYesToAll:MESSAGES", true);
}   // namespace f4m_142a9f7f0

// @f4 0x142a9f850
namespace f4m_142a9f850 {
// src: PC_PDB_2019 0x142a9f850: bAlwaysActive. One definition, two functions: its dynamic initializer 0x142a9f850 and its atexit
// destructor 0x142bd9b20.
SettingT<INISettingCollection> bAlwaysActive("bAlwaysActive:General", false);
}   // namespace f4m_142a9f850

// @f4 0x142a9f8b0
namespace f4m_142a9f8b0 {
// src: PC_PDB_2019 0x142a9f8b0: bAutoloadDLC. One definition, two functions: its dynamic initializer 0x142a9f8b0 and its atexit
// destructor 0x142bd9b60.
SettingT<INISettingCollection> bAutoloadDLC("bAutoloadDLC:General", true);
}   // namespace f4m_142a9f8b0

// @f4 0x142a9f910
namespace f4m_142a9f910 {
// src: PC_PDB_2019 0x142a9f910: bBlockMessageBoxes. One definition, two functions: its dynamic initializer 0x142a9f910 and its atexit
// destructor 0x142bd9ba0.
SettingT<INISettingCollection> bBlockMessageBoxes("bBlockMessageBoxes:MESSAGES", true);
}   // namespace f4m_142a9f910

// @f4 0x142a9f970
namespace f4m_142a9f970 {
// src: PC_PDB_2019 0x142a9f970: bBuildPrimitives. One definition, two functions: its dynamic initializer 0x142a9f970 and its atexit
// destructor 0x142bd9be0.
SettingT<INISettingCollection> bBuildPrimitives("bBuildPrimitives:Display", false);
}   // namespace f4m_142a9f970

// @f4 0x142a9f9d0
namespace f4m_142a9f9d0 {
// src: PC_PDB_2019 0x142a9f9d0: bCRTMemoryChecks. One definition, two functions: its dynamic initializer 0x142a9f9d0 and its atexit
// destructor 0x142bd9c20.
SettingT<INISettingCollection> bCRTMemoryChecks("bCRTMemoryChecks:General", false);
}   // namespace f4m_142a9f9d0

// @f4 0x142a9fa30
namespace f4m_142a9fa30 {
// src: PC_PDB_2019 0x142a9fa30: bCameraPathRecord. One definition, two functions: its dynamic initializer 0x142a9fa30 and its atexit
// destructor 0x142bd9c60.
SettingT<INISettingCollection> bCameraPathRecord("bRecord:CameraPath", false);
}   // namespace f4m_142a9fa30

// @f4 0x142a9fa90
namespace f4m_142a9fa90 {
// src: PC_PDB_2019 0x142a9fa90: bCameraPathStart. One definition, two functions: its dynamic initializer 0x142a9fa90 and its atexit
// destructor 0x142bd9ca0.
SettingT<INISettingCollection> bCameraPathStart("bStart:CameraPath", false);
}   // namespace f4m_142a9fa90

// @f4 0x142a9faf0
namespace f4m_142a9faf0 {
// src: PC_PDB_2019 0x142a9faf0: bChangeTimeMultSlowly. One definition, two functions: its dynamic initializer 0x142a9faf0 and its atexit
// destructor 0x142bd9ce0.
SettingT<INISettingCollection> bChangeTimeMultSlowly("bChangeTimeMultSlowly:General", true);
}   // namespace f4m_142a9faf0

// @f4 0x142a9fb50
namespace f4m_142a9fb50 {
// src: PC_PDB_2019 0x142a9fb50: bCheckRuntimeCollisions. One definition, two functions: its dynamic initializer 0x142a9fb50 and its atexit
// destructor 0x142bd9d20.
SettingT<INISettingCollection> bCheckRuntimeCollisions("bCheckRuntimeCollisions:Archive", false);
}   // namespace f4m_142a9fb50

// @f4 0x142a9fbb0
namespace f4m_142a9fbb0 {
// src: PC_PDB_2019 0x142a9fbb0: bDisableAssertQueuing. One definition, two functions: its dynamic initializer 0x142a9fbb0 and its atexit
// destructor 0x142bd9d60.
SettingT<INISettingCollection> bDisableAssertQueuing("bDisableAssertQueuing:MESSAGES", true);
}   // namespace f4m_142a9fbb0

// @f4 0x142a9fc10
namespace f4m_142a9fc10 {
// src: PC_PDB_2019 0x142a9fc10: bDisplayBoundingVolumes. One definition, two functions: its dynamic initializer 0x142a9fc10 and its atexit
// destructor 0x142bd9da0.
SettingT<INISettingCollection> bDisplayBoundingVolumes("bDisplayBoundingVolumes:General", false);
}   // namespace f4m_142a9fc10

// @f4 0x142a9fc70
namespace f4m_142a9fc70 {
// src: PC_PDB_2019 0x142a9fc70: bDisplayLODLandINI. One definition, two functions: its dynamic initializer 0x142a9fc70 and its atexit
// destructor 0x142bd9de0.
SettingT<INISettingCollection> bDisplayLODLandINI("bDisplayLODLand:LOD", true);
}   // namespace f4m_142a9fc70

// @f4 0x142a9fcd0
namespace f4m_142a9fcd0 {
// src: PC_PDB_2019 0x142a9fcd0: bDynamicObjectQueryManager. One definition, two functions: its dynamic initializer 0x142a9fcd0 and its atexit
// destructor 0x142bd9e20.
SettingT<INISettingCollection> bDynamicObjectQueryManager("bDynamicObjectQueryManager:Display", true);
}   // namespace f4m_142a9fcd0

// @f4 0x142a9fd30
namespace f4m_142a9fd30 {
// src: PC_PDB_2019 0x142a9fd30: bEnableAsyncLoads. One definition, two functions: its dynamic initializer 0x142a9fd30 and its atexit
// destructor 0x142bd9e60.
SettingT<INISettingCollection> bEnableAsyncLoads("bEnableAsyncLoads:Audio", true);
}   // namespace f4m_142a9fd30

// @f4 0x142a9fd90
namespace f4m_142a9fd90 {
// src: PC_PDB_2019 0x142a9fd90: bEnableAudio. One definition, two functions: its dynamic initializer 0x142a9fd90 and its atexit
// destructor 0x142bd9ea0.
SettingT<INISettingCollection> bEnableAudio("bEnableAudio:Audio", true);
}   // namespace f4m_142a9fd90

// @f4 0x142a9fdf0
namespace f4m_142a9fdf0 {
// src: PC_PDB_2019 0x142a9fdf0: bEnableBoundingVolumeOcclusion. One definition, two functions: its dynamic initializer 0x142a9fdf0 and its atexit
// destructor 0x142bd9ee0.
SettingT<INISettingCollection> bEnableBoundingVolumeOcclusion("bEnableBoundingVolumeOcclusion:General", true);
}   // namespace f4m_142a9fdf0

// @f4 0x142a9fe50
namespace f4m_142a9fe50 {
// src: PC_PDB_2019 0x142a9fe50: bEnableFileCaching. One definition, two functions: its dynamic initializer 0x142a9fe50 and its atexit
// destructor 0x142bd9f20.
SettingT<INISettingCollection> bEnableFileCaching("bEnableFileCaching:General", false);
}   // namespace f4m_142a9fe50

// @f4 0x142a9feb0
namespace f4m_142a9feb0 {
// src: PC_PDB_2019 0x142a9feb0: bEnableFileStreamer. One definition, two functions: its dynamic initializer 0x142a9feb0 and its atexit
// destructor 0x142bd9f60.
SettingT<INISettingCollection> bEnableFileStreamer("bEnableFileStreamer:General", true);
}   // namespace f4m_142a9feb0

// @f4 0x142a9ff10
namespace f4m_142a9ff10 {
// src: PC_PDB_2019 0x142a9ff10: bEnableLayerDebugging. One definition, two functions: its dynamic initializer 0x142a9ff10 and its atexit
// destructor 0x142bd9fa0.
SettingT<INISettingCollection> bEnableLayerDebugging("bEnableLayerDebugging:Controls", true);
}   // namespace f4m_142a9ff10

// @f4 0x142a9ff70
namespace f4m_142a9ff70 {
// src: PC_PDB_2019 0x142a9ff70: bInvalidateOlderFiles. One definition, two functions: its dynamic initializer 0x142a9ff70 and its atexit
// destructor 0x142bd9fe0.
SettingT<INISettingCollection> bInvalidateOlderFiles("bInvalidateOlderFiles:Archive", false);
}   // namespace f4m_142a9ff70

// @f4 0x142a9ffd0
namespace f4m_142a9ffd0 {
// src: PC_PDB_2019 0x142a9ffd0: bLaunchVisibilityQueriesInPlayerUpdate. One definition, two functions: its dynamic initializer 0x142a9ffd0 and its atexit
// destructor 0x142bda020.
SettingT<INISettingCollection> bLaunchVisibilityQueriesInPlayerUpdate("bLaunchVisibilityQueriesInPlayerUpdate:General", true);
}   // namespace f4m_142a9ffd0
