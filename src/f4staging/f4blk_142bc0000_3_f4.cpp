// src/f4staging/f4blk_142bc0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bc3800
namespace f4m_142bc3800 {
// src: PC_PDB_2019 0x142a6e770: bUseCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e770 and its atexit
// destructor 0x142bc3800.
SettingT<INISettingCollection> bUseCompanionWarping("bUseCompanionWarping:Pathfinding", true);
}   // namespace f4m_142bc3800

// @f4 0x142bc3840
namespace f4m_142bc3840 {
// src: PC_PDB_2019 0x142a6e7d0: bUsePathDerivedCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e7d0 and its atexit
// destructor 0x142bc3840.
SettingT<INISettingCollection> bUsePathDerivedCompanionWarping("bUsePathDerivedCompanionWarping:Pathfinding", true);
}   // namespace f4m_142bc3840

// @f4 0x142bc3880
namespace f4m_142bc3880 {
// src: PC_PDB_2019 0x142a6e850: fCriticalPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e850 and its atexit
// destructor 0x142bc3880.
SettingT<INISettingCollection> fCriticalPathDistanceForCompanionWarping("fCriticalPathDistanceForCompanionWarping:Pathfinding", 6000.0f);
}   // namespace f4m_142bc3880

// @f4 0x142bc38c0
namespace f4m_142bc38c0 {
// src: PC_PDB_2019 0x142a6e8c0: fDistanceModForInteriorCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e8c0 and its atexit
// destructor 0x142bc38c0.
SettingT<INISettingCollection> fDistanceModForInteriorCompanionWarping("fDistanceModForInteriorCompanionWarping:Pathfinding", 0.7f);
}   // namespace f4m_142bc38c0

// @f4 0x142bc3900
namespace f4m_142bc3900 {
// src: PC_PDB_2019 0x142a6e950: fMaxPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e950 and its atexit
// destructor 0x142bc3900.
SettingT<INISettingCollection> fMaxPathDistanceForCompanionWarping("fMaxPathDistanceForCompanionWarping:Pathfinding", 4000.0f);
}   // namespace f4m_142bc3900

// @f4 0x142bc3940
namespace f4m_142bc3940 {
// src: PC_PDB_2019 0x142a6e9c0: fMinPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e9c0 and its atexit
// destructor 0x142bc3940.
SettingT<INISettingCollection> fMinPathDistanceForCompanionWarping("fMinPathDistanceForCompanionWarping:Pathfinding", 2000.0f);
}   // namespace f4m_142bc3940

// @f4 0x142bc3980
namespace f4m_142bc3980 {
// src: PC_PDB_2019 0x142a6ea30: fPercentOfPathToJumpForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6ea30 and its atexit
// destructor 0x142bc3980.
SettingT<INISettingCollection> fPercentOfPathToJumpForCompanionWarping("fPercentOfPathToJumpForCompanionWarping:Pathfinding", 0.7f);
}   // namespace f4m_142bc3980

// @f4 0x142bc3af0
namespace f4m_142bc3af0 {
// src: PC_PDB_2019 0x142a6ec80: bDialgoueCameraPlayShootCameras. One definition, two functions: its dynamic initializer 0x142a6ec80 and its atexit
// destructor 0x142bc3af0.
SettingT<INISettingCollection> bDialgoueCameraPlayShootCameras("bDialogueCaemraPlayerShootCameras:Dialogue", false);
}   // namespace f4m_142bc3af0

// @f4 0x142bc3b30
namespace f4m_142bc3b30 {
// src: PC_PDB_2019 0x142a6ece0: bDialogueCameraPlayerTooClose2ndWay. One definition, two functions: its dynamic initializer 0x142a6ece0 and its atexit
// destructor 0x142bc3b30.
SettingT<INISettingCollection> bDialogueCameraPlayerTooClose2ndWay("bDialogueCameraPlayerTooClose2ndWay:Dialogue", true);
}   // namespace f4m_142bc3b30

// @f4 0x142bc3b70
namespace f4m_142bc3b70 {
// src: PC_PDB_2019 0x142a6ed40: bDialogueCameraSkipNPCtoNPCCamera. One definition, two functions: its dynamic initializer 0x142a6ed40 and its atexit
// destructor 0x142bc3b70.
SettingT<INISettingCollection> bDialogueCameraSkipNPCtoNPCCamera("bDialogueCameraSkipNPCtoNPCCamera:Dialogue", false);
}   // namespace f4m_142bc3b70

// @f4 0x142bc3bb0
namespace f4m_142bc3bb0 {
// src: PC_PDB_2019 0x142a6eda0: bDialogueCameraSkipShortLineResetTimer. One definition, two functions: its dynamic initializer 0x142a6eda0 and its atexit
// destructor 0x142bc3bb0.
SettingT<INISettingCollection> bDialogueCameraSkipShortLineResetTimer("bDialogueCameraSkipShortLineResetTimer:Dialogue", false);
}   // namespace f4m_142bc3bb0

// @f4 0x142bc3bf0
namespace f4m_142bc3bf0 {
// src: PC_PDB_2019 0x142a6ee20: fDialogueCameraCutVoiceLength. One definition, two functions: its dynamic initializer 0x142a6ee20 and its atexit
// destructor 0x142bc3bf0.
SettingT<INISettingCollection> fDialogueCameraCutVoiceLength("fDialogueCameraCutVoiceLength:Dialogue", 1.2f);
}   // namespace f4m_142bc3bf0

// @f4 0x142bc3c30
namespace f4m_142bc3c30 {
// src: PC_PDB_2019 0x142a6ee90: fDialogueCameraLeftThumbstickExit. One definition, two functions: its dynamic initializer 0x142a6ee90 and its atexit
// destructor 0x142bc3c30.
SettingT<INISettingCollection> fDialogueCameraLeftThumbstickExit("fDialogueCameraLeftThumbstickExit:Dialogue", 0.5f);
}   // namespace f4m_142bc3c30

// @f4 0x142bc3c70
namespace f4m_142bc3c70 {
// src: PC_PDB_2019 0x142a6ef00: fDialogueCameraMouseMoveExit. One definition, two functions: its dynamic initializer 0x142a6ef00 and its atexit
// destructor 0x142bc3c70.
SettingT<INISettingCollection> fDialogueCameraMouseMoveExit("fDialogueCameraMouseMoveExit:Dialogue", 80.0f);
}   // namespace f4m_142bc3c70

// @f4 0x142bc3cb0
namespace f4m_142bc3cb0 {
// src: PC_PDB_2019 0x142a6ef70: fDialogueCameraNextSceneDelay. One definition, two functions: its dynamic initializer 0x142a6ef70 and its atexit
// destructor 0x142bc3cb0.
SettingT<INISettingCollection> fDialogueCameraNextSceneDelay("fDialogueCameraNextSceneDelay:Dialogue", 0.75f);
}   // namespace f4m_142bc3cb0

// @f4 0x142bc3cf0
namespace f4m_142bc3cf0 {
// src: PC_PDB_2019 0x142a6efe0: fDialogueCameraOffscreenBorder. One definition, two functions: its dynamic initializer 0x142a6efe0 and its atexit
// destructor 0x142bc3cf0.
SettingT<INISettingCollection> fDialogueCameraOffscreenBorder("fDialogueCameraOffscreenBorder:Dialogue", 0.1f);
}   // namespace f4m_142bc3cf0

// @f4 0x142bc3d30
namespace f4m_142bc3d30 {
// src: PC_PDB_2019 0x142a6f050: fDialogueCameraOffscreenSpring. One definition, two functions: its dynamic initializer 0x142a6f050 and its atexit
// destructor 0x142bc3d30.
SettingT<INISettingCollection> fDialogueCameraOffscreenSpring("fDialogueCameraOffscreenSpring:Dialogue", 1.0f);
}   // namespace f4m_142bc3d30

// @f4 0x142bc3d70
namespace f4m_142bc3d70 {
// src: PC_PDB_2019 0x142a6f0c0: fDialogueCameraPlayerControlsDelay. One definition, two functions: its dynamic initializer 0x142a6f0c0 and its atexit
// destructor 0x142bc3d70.
SettingT<INISettingCollection> fDialogueCameraPlayerControlsDelay("fDialogueCameraPlayerControlsDelay:Dialogue", 0.13333334f);
}   // namespace f4m_142bc3d70

// @f4 0x142bc3db0
namespace f4m_142bc3db0 {
// src: PC_PDB_2019 0x142a6f130: fDialogueCameraPlayerControlsRightStickTimer. One definition, two functions: its dynamic initializer 0x142a6f130 and its atexit
// destructor 0x142bc3db0.
SettingT<INISettingCollection> fDialogueCameraPlayerControlsRightStickTimer("fDialogueCameraPlayerControlsRightStickTimer:Dialogue", 1.5f);
}   // namespace f4m_142bc3db0

// @f4 0x142bc3df0
namespace f4m_142bc3df0 {
// src: PC_PDB_2019 0x142a6f1a0: fDialogueCameraPlayerControlsTimer. One definition, two functions: its dynamic initializer 0x142a6f1a0 and its atexit
// destructor 0x142bc3df0.
SettingT<INISettingCollection> fDialogueCameraPlayerControlsTimer("fDialogueCameraPlayerControlsTimer:Dialogue", 0.6f);
}   // namespace f4m_142bc3df0

// @f4 0x142bc3e30
namespace f4m_142bc3e30 {
// src: PC_PDB_2019 0x142a6f210: fDialogueCameraPlayerDesiredDist2ndWay. One definition, two functions: its dynamic initializer 0x142a6f210 and its atexit
// destructor 0x142bc3e30.
SettingT<INISettingCollection> fDialogueCameraPlayerDesiredDist2ndWay("fDialogueCameraPlayerDesiredDist2ndWay:Dialogue", 50.0f);
}   // namespace f4m_142bc3e30

// @f4 0x142bc3e70
namespace f4m_142bc3e70 {
// src: PC_PDB_2019 0x142a6f280: fDialogueCameraPlayerDesiredDist. One definition, two functions: its dynamic initializer 0x142a6f280 and its atexit
// destructor 0x142bc3e70.
SettingT<INISettingCollection> fDialogueCameraPlayerDesiredDist("fDialogueCameraPlayerDesiredDist:Dialogue", 80.0f);
}   // namespace f4m_142bc3e70

// @f4 0x142bc3eb0
namespace f4m_142bc3eb0 {
// src: PC_PDB_2019 0x142a6f2f0: fDialogueCameraPlayerForceResponseDelay. One definition, two functions: its dynamic initializer 0x142a6f2f0 and its atexit
// destructor 0x142bc3eb0.
SettingT<INISettingCollection> fDialogueCameraPlayerForceResponseDelay("fDialogueCameraPlayerForceResponseDelay:Dialogue", 1.0f);
}   // namespace f4m_142bc3eb0

// @f4 0x142bc3ef0
namespace f4m_142bc3ef0 {
// src: PC_PDB_2019 0x142a6f360: fDialogueCameraPlayerPosDeltaExit. One definition, two functions: its dynamic initializer 0x142a6f360 and its atexit
// destructor 0x142bc3ef0.
SettingT<INISettingCollection> fDialogueCameraPlayerPosDeltaExit("fDialogueCameraPlayerPosDeltaExit:Dialogue", 60.0f);
}   // namespace f4m_142bc3ef0

// @f4 0x142bc3f30
namespace f4m_142bc3f30 {
// src: PC_PDB_2019 0x142a6f3d0: fDialogueCameraPlayerRotBlendOutTime. One definition, two functions: its dynamic initializer 0x142a6f3d0 and its atexit
// destructor 0x142bc3f30.
SettingT<INISettingCollection> fDialogueCameraPlayerRotBlendOutTime("fDialogueCameraPlayerRotBlendOutTime:Dialogue", 70.0f);
}   // namespace f4m_142bc3f30

// @f4 0x142bc3f70
namespace f4m_142bc3f70 {
// src: PC_PDB_2019 0x142a6f440: fDialogueCameraPlayerRotDeltaExit. One definition, two functions: its dynamic initializer 0x142a6f440 and its atexit
// destructor 0x142bc3f70.
SettingT<INISettingCollection> fDialogueCameraPlayerRotDeltaExit("fDialogueCameraPlayerRotDeltaExit:Dialogue", 8.0f);
}   // namespace f4m_142bc3f70

// @f4 0x142bc3fb0
namespace f4m_142bc3fb0 {
// src: PC_PDB_2019 0x142a6f4b0: fDialogueCameraPlayerTooCloseDist. One definition, two functions: its dynamic initializer 0x142a6f4b0 and its atexit
// destructor 0x142bc3fb0.
SettingT<INISettingCollection> fDialogueCameraPlayerTooCloseDist("fDialogueCameraPlayerTooCloseDist:Dialogue", 65.0f);
}   // namespace f4m_142bc3fb0

// @f4 0x142bc3ff0
namespace f4m_142bc3ff0 {
// src: PC_PDB_2019 0x142a6f520: fDialogueCameraSkipShortLineCameraTimer. One definition, two functions: its dynamic initializer 0x142a6f520 and its atexit
// destructor 0x142bc3ff0.
SettingT<INISettingCollection> fDialogueCameraSkipShortLineCameraTimer("fDialogueCameraSkipShortLineCameraTimer:Dialogue", 7.0f);
}   // namespace f4m_142bc3ff0
