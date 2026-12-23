// src/f4staging/f4blk_142bc0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bcc080
namespace f4m_142bcc080 {
// src: PC_PDB_2019 0x142a83810: bShowAllModRanks. One definition, two functions: its dynamic initializer 0x142a83810 and its atexit
// destructor 0x142bcc080.
SettingT<INISettingCollection> bShowAllModRanks("bShowAllModRanks:Interface", false);
}   // namespace f4m_142bcc080

// @f4 0x142bcc0c0
namespace f4m_142bcc0c0 {
// src: PC_PDB_2019 0x142a83890: fInspect3DScreenPositionX. One definition, two functions: its dynamic initializer 0x142a83890 and its atexit
// destructor 0x142bcc0c0.
SettingT<INISettingCollection> fInspect3DScreenPositionX("fInspect3DScreenPositionX:Interface", 0.5f);
}   // namespace f4m_142bcc0c0

// @f4 0x142bcc100
namespace f4m_142bcc100 {
// src: PC_PDB_2019 0x142a83900: fInspect3DScreenPositionY. One definition, two functions: its dynamic initializer 0x142a83900 and its atexit
// destructor 0x142bcc100.
SettingT<INISettingCollection> fInspect3DScreenPositionY("fInspect3DScreenPositionY:Interface", 0.5f);
}   // namespace f4m_142bcc100

// @f4 0x142bcc140
namespace f4m_142bcc140 {
// src: PC_PDB_2019 0x142a83970: fInspectItemScreenScale. One definition, two functions: its dynamic initializer 0x142a83970 and its atexit
// destructor 0x142bcc140.
SettingT<INISettingCollection> fInspectItemScreenScale("fInspectItemScreenScale:Interface", 1.5f);
}   // namespace f4m_142bcc140

// @f4 0x142bcc180
namespace f4m_142bcc180 {
// src: PC_PDB_2019 0x142a839e0: fInspectModeMaxZoomDistance. One definition, two functions: its dynamic initializer 0x142a839e0 and its atexit
// destructor 0x142bcc180.
SettingT<INISettingCollection> fInspectModeMaxZoomDistance("fInspectModeMaxZoomDistance:Interface", 42.5f);
}   // namespace f4m_142bcc180

// @f4 0x142bcc1c0
namespace f4m_142bcc1c0 {
// src: PC_PDB_2019 0x142a83a50: fInspectModeMinZoomDistance. One definition, two functions: its dynamic initializer 0x142a83a50 and its atexit
// destructor 0x142bcc1c0.
SettingT<INISettingCollection> fInspectModeMinZoomDistance("fInspectModeMinZoomDistance:Interface", -42.5f);
}   // namespace f4m_142bcc1c0

// @f4 0x142bcc200
namespace f4m_142bcc200 {
// src: PC_PDB_2019 0x142a83ac0: fInspectModePCControlsZoomMultiplier. One definition, two functions: its dynamic initializer 0x142a83ac0 and its atexit
// destructor 0x142bcc200.
SettingT<INISettingCollection> fInspectModePCControlsZoomMultiplier("fInspectModePCControlsZoomMultiplier:Interface", 3.0f);
}   // namespace f4m_142bcc200

// @f4 0x142bcc240
namespace f4m_142bcc240 {
// src: PC_PDB_2019 0x142a83b30: fInspectModeThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142a83b30 and its atexit
// destructor 0x142bcc240.
SettingT<INISettingCollection> fInspectModeThumbstickAxisMin("fInspectModeThumbstickAxisMin:Interface", 0.35f);
}   // namespace f4m_142bcc240

// @f4 0x142bcc280
namespace f4m_142bcc280 {
// src: PC_PDB_2019 0x142a83ba0: fInspectModeThumbstickToPanSpeed. One definition, two functions: its dynamic initializer 0x142a83ba0 and its atexit
// destructor 0x142bcc280.
SettingT<INISettingCollection> fInspectModeThumbstickToPanSpeed("fInspectModeThumbstickToPanSpeed:Interface", 0.5f);
}   // namespace f4m_142bcc280

// @f4 0x142bcc2c0
namespace f4m_142bcc2c0 {
// src: PC_PDB_2019 0x142a83c10: fInspectModeTriggerRepeatRate. One definition, two functions: its dynamic initializer 0x142a83c10 and its atexit
// destructor 0x142bcc2c0.
SettingT<INISettingCollection> fInspectModeTriggerRepeatRate("fInspectModeTriggerRepeatRate:Interface", 0.016666f);
}   // namespace f4m_142bcc2c0

// @f4 0x142bcc300
namespace f4m_142bcc300 {
// src: PC_PDB_2019 0x142a83c80: fInspectModeZoomDelta. One definition, two functions: its dynamic initializer 0x142a83c80 and its atexit
// destructor 0x142bcc300.
SettingT<INISettingCollection> fInspectModeZoomDelta("fInspectModeZoomDelta:Interface", 20.0f);
}   // namespace f4m_142bcc300

// @f4 0x142bcc340
namespace f4m_142bcc340 {
// src: PC_PDB_2019 0x142a83e40: bShowShaderQuads. One definition, two functions: its dynamic initializer 0x142a83e40 and its atexit
// destructor 0x142bcc340.
SettingT<INISettingCollection> bShowShaderQuads("bShowShaderQuads:Interface", false);
}   // namespace f4m_142bcc340

// @f4 0x142bcc5d0
namespace f4m_142bcc5d0 {
// src: PC_PDB_2019 0x142a84390: uVaultBoyConditionDisplayTime. One definition, two functions: its dynamic initializer 0x142a84390 and its atexit
// destructor 0x142bcc5d0.
SettingT<INISettingCollection> uVaultBoyConditionDisplayTime("uVaultBoyConditionDisplayTime:Interface", 5000u);
}   // namespace f4m_142bcc5d0

// @f4 0x142bcc810
namespace f4m_142bcc810 {
// src: PC_PDB_2019 0x142a84880: bTEMPGridRowsByLevel. One definition, two functions: its dynamic initializer 0x142a84880 and its atexit
// destructor 0x142bcc810.
SettingT<INISettingCollection> bTEMPGridRowsByLevel("bTEMPGridRowsByLevel:Pipboy", false);
}   // namespace f4m_142bcc810

// @f4 0x142bcc860
namespace f4m_142bcc860 {
// src: PC_PDB_2019 0x142a84920: fPipboyGridMoveSpeed. One definition, two functions: its dynamic initializer 0x142a84920 and its atexit
// destructor 0x142bcc860.
SettingT<INISettingCollection> fPipboyGridMoveSpeed("fPipboyGridMoveSpeed:Pipboy", 600.0f);
}   // namespace f4m_142bcc860

// @f4 0x142bcc8a0
namespace f4m_142bcc8a0 {
// src: PC_PDB_2019 0x142a84990: fPipboyGridZoomSpeed. One definition, two functions: its dynamic initializer 0x142a84990 and its atexit
// destructor 0x142bcc8a0.
SettingT<INISettingCollection> fPipboyGridZoomSpeed("fPipboyGridZoomSpeed:Pipboy", 2.0f);
}   // namespace f4m_142bcc8a0

// @f4 0x142bcc8e0
namespace f4m_142bcc8e0 {
// src: PC_PDB_2019 0x142a84a00: fPipboyGridZoomWheelSpeed. One definition, two functions: its dynamic initializer 0x142a84a00 and its atexit
// destructor 0x142bcc8e0.
SettingT<INISettingCollection> fPipboyGridZoomWheelSpeed("fPipboyGridZoomWheelSpeed:Pipboy", 2.0f);
}   // namespace f4m_142bcc8e0

// @f4 0x142bccb30
namespace f4m_142bccb30 {
// src: PC_PDB_2019 0x142a84d80: fGamepadCursorSpeedLooksMenu_G. One definition, two functions: its dynamic initializer 0x142a84d80 and its atexit
// destructor 0x142bccb30.
SettingT<INISettingCollection> fGamepadCursorSpeedLooksMenu_G("fGamepadCursorSpeedLooksMenu_G:Interface", 650.0f);
}   // namespace f4m_142bccb30

// @f4 0x142bccb70
namespace f4m_142bccb70 {
// src: PC_PDB_2019 0x142a84df0: fLooksMenuBodyMouseScale. One definition, two functions: its dynamic initializer 0x142a84df0 and its atexit
// destructor 0x142bccb70.
SettingT<INISettingCollection> fLooksMenuBodyMouseScale("fLooksMenuBodyMouseScale:Interface", 0.001f);
}   // namespace f4m_142bccb70

// @f4 0x142bccbb0
namespace f4m_142bccbb0 {
// src: PC_PDB_2019 0x142a84e60: fLooksMenuBoneTintColorB. One definition, two functions: its dynamic initializer 0x142a84e60 and its atexit
// destructor 0x142bccbb0.
SettingT<INISettingCollection> fLooksMenuBoneTintColorB("fLooksMenuBoneTintColorB:Interface", 0.0f);
}   // namespace f4m_142bccbb0

// @f4 0x142bccbf0
namespace f4m_142bccbf0 {
// src: PC_PDB_2019 0x142a84ed0: fLooksMenuBoneTintColorG. One definition, two functions: its dynamic initializer 0x142a84ed0 and its atexit
// destructor 0x142bccbf0.
SettingT<INISettingCollection> fLooksMenuBoneTintColorG("fLooksMenuBoneTintColorG:Interface", 1.0f);
}   // namespace f4m_142bccbf0

// @f4 0x142bccc30
namespace f4m_142bccc30 {
// src: PC_PDB_2019 0x142a84f40: fLooksMenuBoneTintColorR. One definition, two functions: its dynamic initializer 0x142a84f40 and its atexit
// destructor 0x142bccc30.
SettingT<INISettingCollection> fLooksMenuBoneTintColorR("fLooksMenuBoneTintColorR:Interface", 0.0f);
}   // namespace f4m_142bccc30

// @f4 0x142bccc70
namespace f4m_142bccc70 {
// src: PC_PDB_2019 0x142a84fb0: fLooksMenuBoneTintPulseRate. One definition, two functions: its dynamic initializer 0x142a84fb0 and its atexit
// destructor 0x142bccc70.
SettingT<INISettingCollection> fLooksMenuBoneTintPulseRate("fLooksMenuBoneTintPulseRate:Interface", 0.005f);
}   // namespace f4m_142bccc70

// @f4 0x142bcccb0
namespace f4m_142bcccb0 {
// src: PC_PDB_2019 0x142a85020: fLooksMenuDirectionRepeatRateLong. One definition, two functions: its dynamic initializer 0x142a85020 and its atexit
// destructor 0x142bcccb0.
SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateLong("fLooksMenuDirectionRepeatRateLong:Interface", 0.2f);
}   // namespace f4m_142bcccb0

// @f4 0x142bcccf0
namespace f4m_142bcccf0 {
// src: PC_PDB_2019 0x142a85090: fLooksMenuDirectionRepeatRateShort. One definition, two functions: its dynamic initializer 0x142a85090 and its atexit
// destructor 0x142bcccf0.
SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateShort("fLooksMenuDirectionRepeatRateShort:Interface", 0.05f);
}   // namespace f4m_142bcccf0

// @f4 0x142bccd30
namespace f4m_142bccd30 {
// src: PC_PDB_2019 0x142a85100: fLooksMenuHeadMousePitchScale. One definition, two functions: its dynamic initializer 0x142a85100 and its atexit
// destructor 0x142bccd30.
SettingT<INISettingCollection> fLooksMenuHeadMousePitchScale("fLooksMenuHeadMousePitchScale:Interface", 0.11f);
}   // namespace f4m_142bccd30

// @f4 0x142bccd70
namespace f4m_142bccd70 {
// src: PC_PDB_2019 0x142a85170: fLooksMenuHeadMouseSculptScale. One definition, two functions: its dynamic initializer 0x142a85170 and its atexit
// destructor 0x142bccd70.
SettingT<INISettingCollection> fLooksMenuHeadMouseSculptScale("fLooksMenuHeadMouseSculptScale:Interface", 0.1f);
}   // namespace f4m_142bccd70

// @f4 0x142bccdb0
namespace f4m_142bccdb0 {
// src: PC_PDB_2019 0x142a851e0: fLooksMenuHeadMouseYawScale. One definition, two functions: its dynamic initializer 0x142a851e0 and its atexit
// destructor 0x142bccdb0.
SettingT<INISettingCollection> fLooksMenuHeadMouseYawScale("fLooksMenuHeadMouseYawScale:Interface", 0.11f);
}   // namespace f4m_142bccdb0

// @f4 0x142bccdf0
namespace f4m_142bccdf0 {
// src: PC_PDB_2019 0x142a85250: fLooksMenuHeadTrackPitchMax. One definition, two functions: its dynamic initializer 0x142a85250 and its atexit
// destructor 0x142bccdf0.
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMax("fLooksMenuHeadTrackPitchMax:Interface", 30.0f);
}   // namespace f4m_142bccdf0

// @f4 0x142bcce30
namespace f4m_142bcce30 {
// src: PC_PDB_2019 0x142a852c0: fLooksMenuHeadTrackPitchMin. One definition, two functions: its dynamic initializer 0x142a852c0 and its atexit
// destructor 0x142bcce30.
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMin("fLooksMenuHeadTrackPitchMin:Interface", -30.0f);
}   // namespace f4m_142bcce30

// @f4 0x142bcce70
namespace f4m_142bcce70 {
// src: PC_PDB_2019 0x142a85330: fLooksMenuHeadTrackPitchScale. One definition, two functions: its dynamic initializer 0x142a85330 and its atexit
// destructor 0x142bcce70.
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchScale("fLooksMenuHeadTrackPitchScale:Interface", 70.0f);
}   // namespace f4m_142bcce70

// @f4 0x142bcceb0
namespace f4m_142bcceb0 {
// src: PC_PDB_2019 0x142a853a0: fLooksMenuHeadTrackYawMax. One definition, two functions: its dynamic initializer 0x142a853a0 and its atexit
// destructor 0x142bcceb0.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMax("fLooksMenuHeadTrackYawMax:Interface", 60.0f);
}   // namespace f4m_142bcceb0

// @f4 0x142bccef0
namespace f4m_142bccef0 {
// src: PC_PDB_2019 0x142a85410: fLooksMenuHeadTrackYawMin. One definition, two functions: its dynamic initializer 0x142a85410 and its atexit
// destructor 0x142bccef0.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMin("fLooksMenuHeadTrackYawMin:Interface", -60.0f);
}   // namespace f4m_142bccef0

// @f4 0x142bccf30
namespace f4m_142bccf30 {
// src: PC_PDB_2019 0x142a85480: fLooksMenuHeadTrackYawScale. One definition, two functions: its dynamic initializer 0x142a85480 and its atexit
// destructor 0x142bccf30.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawScale("fLooksMenuHeadTrackYawScale:Interface", 70.0f);
}   // namespace f4m_142bccf30

// @f4 0x142bccf70
namespace f4m_142bccf70 {
// src: PC_PDB_2019 0x142a854f0: fLooksMenuLookAtHeadOnGain. One definition, two functions: its dynamic initializer 0x142a854f0 and its atexit
// destructor 0x142bccf70.
SettingT<INISettingCollection> fLooksMenuLookAtHeadOnGain("fLooksMenuLookAtHeadOnGain:Interface", 0.1f);
}   // namespace f4m_142bccf70

// @f4 0x142bccfd0
namespace f4m_142bccfd0 {
// src: PC_PDB_2019 0x142a85680: sFaceRegionMaskFemale. One definition, two functions: its dynamic initializer 0x142a85680 and its atexit
// destructor 0x142bccfd0.
SettingT<GameSettingCollection> sFaceRegionMaskFemale("sFaceRegionMaskFemale", "Interface\\CharacterGen\\FemaleHeadMask.dds");
}   // namespace f4m_142bccfd0
