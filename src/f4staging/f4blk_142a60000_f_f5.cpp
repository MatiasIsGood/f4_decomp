// src/f4staging/f4blk_142a60000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6f050
namespace f4m_142a6f050 {
// src: PC_PDB_2019 0x142a6f050: fDialogueCameraOffscreenSpring. One definition, two functions: its dynamic initializer 0x142a6f050 and its atexit
// destructor 0x142bc3d30.
SettingT<INISettingCollection> fDialogueCameraOffscreenSpring("fDialogueCameraOffscreenSpring:Dialogue", 1.0f);
}   // namespace f4m_142a6f050

// @f4 0x142a6f130
namespace f4m_142a6f130 {
// src: PC_PDB_2019 0x142a6f130: fDialogueCameraPlayerControlsRightStickTimer. One definition, two functions: its dynamic initializer 0x142a6f130 and its atexit
// destructor 0x142bc3db0.
SettingT<INISettingCollection> fDialogueCameraPlayerControlsRightStickTimer("fDialogueCameraPlayerControlsRightStickTimer:Dialogue", 1.5f);
}   // namespace f4m_142a6f130

// @f4 0x142a6f1a0
namespace f4m_142a6f1a0 {
// src: PC_PDB_2019 0x142a6f1a0: fDialogueCameraPlayerControlsTimer. One definition, two functions: its dynamic initializer 0x142a6f1a0 and its atexit
// destructor 0x142bc3df0.
SettingT<INISettingCollection> fDialogueCameraPlayerControlsTimer("fDialogueCameraPlayerControlsTimer:Dialogue", 0.6f);
}   // namespace f4m_142a6f1a0

// @f4 0x142a6f210
namespace f4m_142a6f210 {
// src: PC_PDB_2019 0x142a6f210: fDialogueCameraPlayerDesiredDist2ndWay. One definition, two functions: its dynamic initializer 0x142a6f210 and its atexit
// destructor 0x142bc3e30.
SettingT<INISettingCollection> fDialogueCameraPlayerDesiredDist2ndWay("fDialogueCameraPlayerDesiredDist2ndWay:Dialogue", 50.0f);
}   // namespace f4m_142a6f210

// @f4 0x142a6f280
namespace f4m_142a6f280 {
// src: PC_PDB_2019 0x142a6f280: fDialogueCameraPlayerDesiredDist. One definition, two functions: its dynamic initializer 0x142a6f280 and its atexit
// destructor 0x142bc3e70.
SettingT<INISettingCollection> fDialogueCameraPlayerDesiredDist("fDialogueCameraPlayerDesiredDist:Dialogue", 80.0f);
}   // namespace f4m_142a6f280

// @f4 0x142a6f2f0
namespace f4m_142a6f2f0 {
// src: PC_PDB_2019 0x142a6f2f0: fDialogueCameraPlayerForceResponseDelay. One definition, two functions: its dynamic initializer 0x142a6f2f0 and its atexit
// destructor 0x142bc3eb0.
SettingT<INISettingCollection> fDialogueCameraPlayerForceResponseDelay("fDialogueCameraPlayerForceResponseDelay:Dialogue", 1.0f);
}   // namespace f4m_142a6f2f0

// @f4 0x142a6f360
namespace f4m_142a6f360 {
// src: PC_PDB_2019 0x142a6f360: fDialogueCameraPlayerPosDeltaExit. One definition, two functions: its dynamic initializer 0x142a6f360 and its atexit
// destructor 0x142bc3ef0.
SettingT<INISettingCollection> fDialogueCameraPlayerPosDeltaExit("fDialogueCameraPlayerPosDeltaExit:Dialogue", 60.0f);
}   // namespace f4m_142a6f360

// @f4 0x142a6f3d0
namespace f4m_142a6f3d0 {
// src: PC_PDB_2019 0x142a6f3d0: fDialogueCameraPlayerRotBlendOutTime. One definition, two functions: its dynamic initializer 0x142a6f3d0 and its atexit
// destructor 0x142bc3f30.
SettingT<INISettingCollection> fDialogueCameraPlayerRotBlendOutTime("fDialogueCameraPlayerRotBlendOutTime:Dialogue", 70.0f);
}   // namespace f4m_142a6f3d0

// @f4 0x142a6f440
namespace f4m_142a6f440 {
// src: PC_PDB_2019 0x142a6f440: fDialogueCameraPlayerRotDeltaExit. One definition, two functions: its dynamic initializer 0x142a6f440 and its atexit
// destructor 0x142bc3f70.
SettingT<INISettingCollection> fDialogueCameraPlayerRotDeltaExit("fDialogueCameraPlayerRotDeltaExit:Dialogue", 8.0f);
}   // namespace f4m_142a6f440

// @f4 0x142a6f4b0
namespace f4m_142a6f4b0 {
// src: PC_PDB_2019 0x142a6f4b0: fDialogueCameraPlayerTooCloseDist. One definition, two functions: its dynamic initializer 0x142a6f4b0 and its atexit
// destructor 0x142bc3fb0.
SettingT<INISettingCollection> fDialogueCameraPlayerTooCloseDist("fDialogueCameraPlayerTooCloseDist:Dialogue", 65.0f);
}   // namespace f4m_142a6f4b0

// @f4 0x142a6f520
namespace f4m_142a6f520 {
// src: PC_PDB_2019 0x142a6f520: fDialogueCameraSkipShortLineCameraTimer. One definition, two functions: its dynamic initializer 0x142a6f520 and its atexit
// destructor 0x142bc3ff0.
SettingT<INISettingCollection> fDialogueCameraSkipShortLineCameraTimer("fDialogueCameraSkipShortLineCameraTimer:Dialogue", 7.0f);
}   // namespace f4m_142a6f520

// @f4 0x142a6f890
namespace f4m_142a6f890 {
// src: PC_PDB_2019 0x142a6f890: fVATSFOVSpring. One definition, two functions: its dynamic initializer 0x142a6f890 and its atexit
// destructor 0x142bc4130.
SettingT<INISettingCollection> fVATSFOVSpring("fVATSFOVSpring:VATS", 50.0f);
}   // namespace f4m_142a6f890

// @f4 0x142a6f900
namespace f4m_142a6f900 {
// src: PC_PDB_2019 0x142a6f900: fVATSLookAtExtentSpring. One definition, two functions: its dynamic initializer 0x142a6f900 and its atexit
// destructor 0x142bc4170.
SettingT<INISettingCollection> fVATSLookAtExtentSpring("fVATSLookAtExtentSpring:VATS", 10.0f);
}   // namespace f4m_142a6f900

// @f4 0x142a6f970
namespace f4m_142a6f970 {
// src: PC_PDB_2019 0x142a6f970: fVATSLookAtPositionSpring. One definition, two functions: its dynamic initializer 0x142a6f970 and its atexit
// destructor 0x142bc41b0.
SettingT<INISettingCollection> fVATSLookAtPositionSpring("fVATSLookAtPositionSpring:VATS", 10.0f);
}   // namespace f4m_142a6f970

// @f4 0x142a6f9e0
namespace f4m_142a6f9e0 {
// src: PC_PDB_2019 0x142a6f9e0: fVATSRotationSpring. One definition, two functions: its dynamic initializer 0x142a6f9e0 and its atexit
// destructor 0x142bc41f0.
SettingT<INISettingCollection> fVATSRotationSpring("fVATSRotationSpring:VATS", 120.0f);
}   // namespace f4m_142a6f9e0

// @f4 0x142a6fa50
namespace f4m_142a6fa50 {
// src: PC_PDB_2019 0x142a6fa50: fVATSTargetSelectBorder. One definition, two functions: its dynamic initializer 0x142a6fa50 and its atexit
// destructor 0x142bc4230.
SettingT<INISettingCollection> fVATSTargetSelectBorder("fVATSTargetSelectBorder:VATS", 30.0f);
}   // namespace f4m_142a6fa50

// @f4 0x142a6fac0
namespace f4m_142a6fac0 {
// src: PC_PDB_2019 0x142a6fac0: fVATSTargetSelectMinFOVDegrees. One definition, two functions: its dynamic initializer 0x142a6fac0 and its atexit
// destructor 0x142bc4270.
SettingT<INISettingCollection> fVATSTargetSelectMinFOVDegrees("fVATSTargetSelectMinFOVDegrees:VATS", 5.0f);
}   // namespace f4m_142a6fac0

// @f4 0x142a6fd00
namespace f4m_142a6fd00 {
// src: PC_PDB_2019 0x142a6fd00: fOverlayNormalSnowStrength. One definition, two functions: its dynamic initializer 0x142a6fd00 and its atexit
// destructor 0x142bc43b0.
SettingT<INISettingCollection> fOverlayNormalSnowStrength("fOverlayNormalSnowStrength:Camera", 0.4f);
}   // namespace f4m_142a6fd00

// @f4 0x142a6fd70
namespace f4m_142a6fd70 {
// src: PC_PDB_2019 0x142a6fd70: fOverlayNormalStrength. One definition, two functions: its dynamic initializer 0x142a6fd70 and its atexit
// destructor 0x142bc43f0.
SettingT<INISettingCollection> fOverlayNormalStrength("fOverlayNormalStrength:Camera", 1.1f);
}   // namespace f4m_142a6fd70

// @f4 0x142a6fde0
namespace f4m_142a6fde0 {
// src: PC_PDB_2019 0x142a6fde0: fOverlayScale. One definition, two functions: its dynamic initializer 0x142a6fde0 and its atexit
// destructor 0x142bc4430.
SettingT<INISettingCollection> fOverlayScale("fOverlayScale:Camera", 3.5e-05f);
}   // namespace f4m_142a6fde0

// @f4 0x142a6fe50
namespace f4m_142a6fe50 {
// src: PC_PDB_2019 0x142a6fe50: fOverlaySnowScale. One definition, two functions: its dynamic initializer 0x142a6fe50 and its atexit
// destructor 0x142bc4470.
SettingT<INISettingCollection> fOverlaySnowScale("fOverlaySnowScale:Camera", 4.5e-05f);
}   // namespace f4m_142a6fe50

// @f4 0x142a6ff00
namespace f4m_142a6ff00 {
// src: PC_PDB_2019 0x142a6ff00: fWorldCameraDepthBlurScale. One definition, two functions: its dynamic initializer 0x142a6ff00 and its atexit
// destructor 0x142bc44b0.
SettingT<INISettingCollection> fWorldCameraDepthBlurScale("fWorldCameraDepthBlurScale:Camera", 0.3f);
}   // namespace f4m_142a6ff00

// @f4 0x142a6ff70
namespace f4m_142a6ff70 {
// src: PC_PDB_2019 0x142a6ff70: fWorldCameraFocalDepth. One definition, two functions: its dynamic initializer 0x142a6ff70 and its atexit
// destructor 0x142bc44f0.
SettingT<INISettingCollection> fWorldCameraFocalDepth("fWorldCameraFocalDepth:Camera", 45000.0f);
}   // namespace f4m_142a6ff70

// @f4 0x142a6ffe0
namespace f4m_142a6ffe0 {
// src: PC_PDB_2019 0x142a6ffe0: fWorldCameraMaximumDepthBlur. One definition, two functions: its dynamic initializer 0x142a6ffe0 and its atexit
// destructor 0x142bc4530.
SettingT<INISettingCollection> fWorldCameraMaximumDepthBlur("fWorldCameraMaximumDepthBlur:Camera", 0.45f);
}   // namespace f4m_142a6ffe0
