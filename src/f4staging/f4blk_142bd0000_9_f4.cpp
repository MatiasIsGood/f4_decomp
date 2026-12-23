// src/f4staging/f4blk_142bd0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bd9000
namespace f4m_142bd9000 {
// src: PC_PDB_2019 0x142a9e670: fCollisionSoundHeavyThreshold. One definition, two functions: its dynamic initializer 0x142a9e670 and its atexit
// destructor 0x142bd9000.
SettingT<INISettingCollection> fCollisionSoundHeavyThreshold("fCollisionSoundHeavyThreshold:Audio", 200.0f);
}   // namespace f4m_142bd9000

// @f4 0x142bd9040
namespace f4m_142bd9040 {
// src: PC_PDB_2019 0x142a9e740: iCollisionSoundTimeDelta. One definition, two functions: its dynamic initializer 0x142a9e740 and its atexit
// destructor 0x142bd9040.
SettingT<INISettingCollection> iCollisionSoundTimeDelta("iCollisionSoundTimeDelta:Audio", 100);
}   // namespace f4m_142bd9040

// @f4 0x142bd9140
namespace f4m_142bd9140 {
// src: PC_PDB_2019 0x142a9e930: uMovieFadeGameAudioMS. One definition, two functions: its dynamic initializer 0x142a9e930 and its atexit
// destructor 0x142bd9140.
SettingT<INISettingCollection> uMovieFadeGameAudioMS("uMovieFadeGameAudioMS:General", 4000u);
}   // namespace f4m_142bd9140

// @f4 0x142bd94a0
namespace f4m_142bd94a0 {
// src: PC_PDB_2019 0x142a9ec60: bChainExplosionDebug. One definition, two functions: its dynamic initializer 0x142a9ec60 and its atexit
// destructor 0x142bd94a0.
SettingT<INISettingCollection> bChainExplosionDebug("bChainExplosionDebug:Combat", false);
}   // namespace f4m_142bd94a0

// @f4 0x142bd9670
namespace f4m_142bd9670 {
// src: PC_PDB_2019 0x142a9f0f0: fDDUpdateBudgetMS. One definition, two functions: its dynamic initializer 0x142a9f0f0 and its atexit
// destructor 0x142bd9670.
SettingT<INISettingCollection> fDDUpdateBudgetMS("fUpdateBudgetMS:DeferredDeleter", 1.0f);
}   // namespace f4m_142bd9670

// @f4 0x142bd9a60
namespace f4m_142bd9a60 {
// src: PC_PDB_2019 0x142a9f730: bAllowMergeInstancing. One definition, two functions: its dynamic initializer 0x142a9f730 and its atexit
// destructor 0x142bd9a60.
SettingT<INISettingCollection> bAllowMergeInstancing("bAllowMergeInstancing:Display", true);
}   // namespace f4m_142bd9a60

// @f4 0x142bd9aa0
namespace f4m_142bd9aa0 {
// src: PC_PDB_2019 0x142a9f790: bAllowTextureFallback. One definition, two functions: its dynamic initializer 0x142a9f790 and its atexit
// destructor 0x142bd9aa0.
SettingT<INISettingCollection> bAllowTextureFallback("bAllowTextureFallback:General", true);
}   // namespace f4m_142bd9aa0

// @f4 0x142bd9ae0
namespace f4m_142bd9ae0 {
// src: PC_PDB_2019 0x142a9f7f0: bAllowYesToAll. One definition, two functions: its dynamic initializer 0x142a9f7f0 and its atexit
// destructor 0x142bd9ae0.
SettingT<INISettingCollection> bAllowYesToAll("bAllowYesToAll:MESSAGES", true);
}   // namespace f4m_142bd9ae0

// @f4 0x142bd9b20
namespace f4m_142bd9b20 {
// src: PC_PDB_2019 0x142a9f850: bAlwaysActive. One definition, two functions: its dynamic initializer 0x142a9f850 and its atexit
// destructor 0x142bd9b20.
SettingT<INISettingCollection> bAlwaysActive("bAlwaysActive:General", false);
}   // namespace f4m_142bd9b20

// @f4 0x142bd9b60
namespace f4m_142bd9b60 {
// src: PC_PDB_2019 0x142a9f8b0: bAutoloadDLC. One definition, two functions: its dynamic initializer 0x142a9f8b0 and its atexit
// destructor 0x142bd9b60.
SettingT<INISettingCollection> bAutoloadDLC("bAutoloadDLC:General", true);
}   // namespace f4m_142bd9b60

// @f4 0x142bd9ba0
namespace f4m_142bd9ba0 {
// src: PC_PDB_2019 0x142a9f910: bBlockMessageBoxes. One definition, two functions: its dynamic initializer 0x142a9f910 and its atexit
// destructor 0x142bd9ba0.
SettingT<INISettingCollection> bBlockMessageBoxes("bBlockMessageBoxes:MESSAGES", true);
}   // namespace f4m_142bd9ba0

// @f4 0x142bd9be0
namespace f4m_142bd9be0 {
// src: PC_PDB_2019 0x142a9f970: bBuildPrimitives. One definition, two functions: its dynamic initializer 0x142a9f970 and its atexit
// destructor 0x142bd9be0.
SettingT<INISettingCollection> bBuildPrimitives("bBuildPrimitives:Display", false);
}   // namespace f4m_142bd9be0

// @f4 0x142bd9c20
namespace f4m_142bd9c20 {
// src: PC_PDB_2019 0x142a9f9d0: bCRTMemoryChecks. One definition, two functions: its dynamic initializer 0x142a9f9d0 and its atexit
// destructor 0x142bd9c20.
SettingT<INISettingCollection> bCRTMemoryChecks("bCRTMemoryChecks:General", false);
}   // namespace f4m_142bd9c20

// @f4 0x142bd9c60
namespace f4m_142bd9c60 {
// src: PC_PDB_2019 0x142a9fa30: bCameraPathRecord. One definition, two functions: its dynamic initializer 0x142a9fa30 and its atexit
// destructor 0x142bd9c60.
SettingT<INISettingCollection> bCameraPathRecord("bRecord:CameraPath", false);
}   // namespace f4m_142bd9c60

// @f4 0x142bd9ca0
namespace f4m_142bd9ca0 {
// src: PC_PDB_2019 0x142a9fa90: bCameraPathStart. One definition, two functions: its dynamic initializer 0x142a9fa90 and its atexit
// destructor 0x142bd9ca0.
SettingT<INISettingCollection> bCameraPathStart("bStart:CameraPath", false);
}   // namespace f4m_142bd9ca0

// @f4 0x142bd9ce0
namespace f4m_142bd9ce0 {
// src: PC_PDB_2019 0x142a9faf0: bChangeTimeMultSlowly. One definition, two functions: its dynamic initializer 0x142a9faf0 and its atexit
// destructor 0x142bd9ce0.
SettingT<INISettingCollection> bChangeTimeMultSlowly("bChangeTimeMultSlowly:General", true);
}   // namespace f4m_142bd9ce0

// @f4 0x142bd9d20
namespace f4m_142bd9d20 {
// src: PC_PDB_2019 0x142a9fb50: bCheckRuntimeCollisions. One definition, two functions: its dynamic initializer 0x142a9fb50 and its atexit
// destructor 0x142bd9d20.
SettingT<INISettingCollection> bCheckRuntimeCollisions("bCheckRuntimeCollisions:Archive", false);
}   // namespace f4m_142bd9d20

// @f4 0x142bd9d60
namespace f4m_142bd9d60 {
// src: PC_PDB_2019 0x142a9fbb0: bDisableAssertQueuing. One definition, two functions: its dynamic initializer 0x142a9fbb0 and its atexit
// destructor 0x142bd9d60.
SettingT<INISettingCollection> bDisableAssertQueuing("bDisableAssertQueuing:MESSAGES", true);
}   // namespace f4m_142bd9d60

// @f4 0x142bd9da0
namespace f4m_142bd9da0 {
// src: PC_PDB_2019 0x142a9fc10: bDisplayBoundingVolumes. One definition, two functions: its dynamic initializer 0x142a9fc10 and its atexit
// destructor 0x142bd9da0.
SettingT<INISettingCollection> bDisplayBoundingVolumes("bDisplayBoundingVolumes:General", false);
}   // namespace f4m_142bd9da0

// @f4 0x142bd9de0
namespace f4m_142bd9de0 {
// src: PC_PDB_2019 0x142a9fc70: bDisplayLODLandINI. One definition, two functions: its dynamic initializer 0x142a9fc70 and its atexit
// destructor 0x142bd9de0.
SettingT<INISettingCollection> bDisplayLODLandINI("bDisplayLODLand:LOD", true);
}   // namespace f4m_142bd9de0

// @f4 0x142bd9e20
namespace f4m_142bd9e20 {
// src: PC_PDB_2019 0x142a9fcd0: bDynamicObjectQueryManager. One definition, two functions: its dynamic initializer 0x142a9fcd0 and its atexit
// destructor 0x142bd9e20.
SettingT<INISettingCollection> bDynamicObjectQueryManager("bDynamicObjectQueryManager:Display", true);
}   // namespace f4m_142bd9e20

// @f4 0x142bd9e60
namespace f4m_142bd9e60 {
// src: PC_PDB_2019 0x142a9fd30: bEnableAsyncLoads. One definition, two functions: its dynamic initializer 0x142a9fd30 and its atexit
// destructor 0x142bd9e60.
SettingT<INISettingCollection> bEnableAsyncLoads("bEnableAsyncLoads:Audio", true);
}   // namespace f4m_142bd9e60

// @f4 0x142bd9ea0
namespace f4m_142bd9ea0 {
// src: PC_PDB_2019 0x142a9fd90: bEnableAudio. One definition, two functions: its dynamic initializer 0x142a9fd90 and its atexit
// destructor 0x142bd9ea0.
SettingT<INISettingCollection> bEnableAudio("bEnableAudio:Audio", true);
}   // namespace f4m_142bd9ea0

// @f4 0x142bd9ee0
namespace f4m_142bd9ee0 {
// src: PC_PDB_2019 0x142a9fdf0: bEnableBoundingVolumeOcclusion. One definition, two functions: its dynamic initializer 0x142a9fdf0 and its atexit
// destructor 0x142bd9ee0.
SettingT<INISettingCollection> bEnableBoundingVolumeOcclusion("bEnableBoundingVolumeOcclusion:General", true);
}   // namespace f4m_142bd9ee0

// @f4 0x142bd9f20
namespace f4m_142bd9f20 {
// src: PC_PDB_2019 0x142a9fe50: bEnableFileCaching. One definition, two functions: its dynamic initializer 0x142a9fe50 and its atexit
// destructor 0x142bd9f20.
SettingT<INISettingCollection> bEnableFileCaching("bEnableFileCaching:General", false);
}   // namespace f4m_142bd9f20

// @f4 0x142bd9f60
namespace f4m_142bd9f60 {
// src: PC_PDB_2019 0x142a9feb0: bEnableFileStreamer. One definition, two functions: its dynamic initializer 0x142a9feb0 and its atexit
// destructor 0x142bd9f60.
SettingT<INISettingCollection> bEnableFileStreamer("bEnableFileStreamer:General", true);
}   // namespace f4m_142bd9f60

// @f4 0x142bd9fa0
namespace f4m_142bd9fa0 {
// src: PC_PDB_2019 0x142a9ff10: bEnableLayerDebugging. One definition, two functions: its dynamic initializer 0x142a9ff10 and its atexit
// destructor 0x142bd9fa0.
SettingT<INISettingCollection> bEnableLayerDebugging("bEnableLayerDebugging:Controls", true);
}   // namespace f4m_142bd9fa0

// @f4 0x142bd9fe0
namespace f4m_142bd9fe0 {
// src: PC_PDB_2019 0x142a9ff70: bInvalidateOlderFiles. One definition, two functions: its dynamic initializer 0x142a9ff70 and its atexit
// destructor 0x142bd9fe0.
SettingT<INISettingCollection> bInvalidateOlderFiles("bInvalidateOlderFiles:Archive", false);
}   // namespace f4m_142bd9fe0
