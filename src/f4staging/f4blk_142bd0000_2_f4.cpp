// src/f4staging/f4blk_142bd0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bd2030
namespace f4m_142bd2030 {
// src: PC_PDB_2019 0x142a8e050: fWorkshopDirectionalLightZAngle. One definition, two functions: its dynamic initializer 0x142a8e050 and its atexit
// destructor 0x142bd2030.
SettingT<INISettingCollection> fWorkshopDirectionalLightZAngle("fWorkshopDirectionalLightZAngle:Interface", -20.0f);
}   // namespace f4m_142bd2030

// @f4 0x142bd2070
namespace f4m_142bd2070 {
// src: PC_PDB_2019 0x142a8e0c0: fWorkshopFadeOut3DAlpha. One definition, two functions: its dynamic initializer 0x142a8e0c0 and its atexit
// destructor 0x142bd2070.
SettingT<INISettingCollection> fWorkshopFadeOut3DAlpha("fWorkshopFadeOut3DAlpha:Interface", 0.75f);
}   // namespace f4m_142bd2070

// @f4 0x142bd20b0
namespace f4m_142bd20b0 {
// src: PC_PDB_2019 0x142a8e130: fWorkshopMenuItem3DCameraFOV. One definition, two functions: its dynamic initializer 0x142a8e130 and its atexit
// destructor 0x142bd20b0.
SettingT<INISettingCollection> fWorkshopMenuItem3DCameraFOV("fWorkshopMenuItem3DCameraFOR:Interface", 53.0f);
}   // namespace f4m_142bd20b0

// @f4 0x142bd20f0
namespace f4m_142bd20f0 {
// src: PC_PDB_2019 0x142a8e1a0: fWorkshopMenuItem3DScale. One definition, two functions: its dynamic initializer 0x142a8e1a0 and its atexit
// destructor 0x142bd20f0.
SettingT<INISettingCollection> fWorkshopMenuItem3DScale("fWorkshopMenuItem3DScale:Interface", 6.0f);
}   // namespace f4m_142bd20f0

// @f4 0x142bd2130
namespace f4m_142bd2130 {
// src: PC_PDB_2019 0x142a8e210: fWorkshopMenuItemGlassPosition. One definition, two functions: its dynamic initializer 0x142a8e210 and its atexit
// destructor 0x142bd2130.
SettingT<INISettingCollection> fWorkshopMenuItemGlassPosition("fWorkshopMenuItemGlassPosition:Interface", 570.0f);
}   // namespace f4m_142bd2130

// @f4 0x142bd2170
namespace f4m_142bd2170 {
// src: PC_PDB_2019 0x142a8e280: fWorkshopReenterTime. One definition, two functions: its dynamic initializer 0x142a8e280 and its atexit
// destructor 0x142bd2170.
SettingT<INISettingCollection> fWorkshopReenterTime("fWorkshopReenterTime:Interface", 45.0f);
}   // namespace f4m_142bd2170

// @f4 0x142bd21b0
namespace f4m_142bd21b0 {
// src: PC_PDB_2019 0x142a8e2f0: fWorkshopRepeatTime. One definition, two functions: its dynamic initializer 0x142a8e2f0 and its atexit
// destructor 0x142bd21b0.
SettingT<INISettingCollection> fWorkshopRepeatTime("fWorkshopRepeatTime:Interface", 0.25f);
}   // namespace f4m_142bd21b0

// @f4 0x142bd21f0
namespace f4m_142bd21f0 {
// src: PC_PDB_2019 0x142a8e360: fWorkshopRotateSpeed. One definition, two functions: its dynamic initializer 0x142a8e360 and its atexit
// destructor 0x142bd21f0.
SettingT<INISettingCollection> fWorkshopRotateSpeed("fWorkshopRotateSpeed:Interface", 1.0f);
}   // namespace f4m_142bd21f0

// @f4 0x142bd2230
namespace f4m_142bd2230 {
// src: PC_PDB_2019 0x142a8e410: iWorkshopMenuBuildRequirementsFormat. One definition, two functions: its dynamic initializer 0x142a8e410 and its atexit
// destructor 0x142bd2230.
SettingT<INISettingCollection> iWorkshopMenuBuildRequirementsFormat("iWorkshopMenuBuildRequirementsFormat:Workshop", 0);
}   // namespace f4m_142bd2230

// @f4 0x142bd2930
namespace f4m_142bd2930 {
// src: PC_PDB_2019 0x142a8f7b0: fItemCompare_Better1Ratio. One definition, two functions: its dynamic initializer 0x142a8f7b0 and its atexit
// destructor 0x142bd2930.
SettingT<GameSettingCollection> fItemCompare_Better1Ratio("fItemCompare_Better1Ratio", 1.0f);
}   // namespace f4m_142bd2930

// @f4 0x142bd2970
namespace f4m_142bd2970 {
// src: PC_PDB_2019 0x142a8f820: fItemCompare_Better2Ratio. One definition, two functions: its dynamic initializer 0x142a8f820 and its atexit
// destructor 0x142bd2970.
SettingT<GameSettingCollection> fItemCompare_Better2Ratio("fItemCompare_Better2Ratio", 1.2f);
}   // namespace f4m_142bd2970

// @f4 0x142bd29b0
namespace f4m_142bd29b0 {
// src: PC_PDB_2019 0x142a8f890: fItemCompare_Better3Ratio. One definition, two functions: its dynamic initializer 0x142a8f890 and its atexit
// destructor 0x142bd29b0.
SettingT<GameSettingCollection> fItemCompare_Better3Ratio("fItemCompare_Better3Ratio", 1.4f);
}   // namespace f4m_142bd29b0

// @f4 0x142bd29f0
namespace f4m_142bd29f0 {
// src: PC_PDB_2019 0x142a8f900: fItemCompare_Worse1Ratio. One definition, two functions: its dynamic initializer 0x142a8f900 and its atexit
// destructor 0x142bd29f0.
SettingT<GameSettingCollection> fItemCompare_Worse1Ratio("fItemCompare_Worse1Ratio", 1.0f);
}   // namespace f4m_142bd29f0

// @f4 0x142bd2a30
namespace f4m_142bd2a30 {
// src: PC_PDB_2019 0x142a8f970: fItemCompare_Worse2Ratio. One definition, two functions: its dynamic initializer 0x142a8f970 and its atexit
// destructor 0x142bd2a30.
SettingT<GameSettingCollection> fItemCompare_Worse2Ratio("fItemCompare_Worse2Ratio", 0.8f);
}   // namespace f4m_142bd2a30

// @f4 0x142bd2a70
namespace f4m_142bd2a70 {
// src: PC_PDB_2019 0x142a8f9e0: fItemCompare_Worse3Ratio. One definition, two functions: its dynamic initializer 0x142a8f9e0 and its atexit
// destructor 0x142bd2a70.
SettingT<GameSettingCollection> fItemCompare_Worse3Ratio("fItemCompare_Worse3Ratio", 0.6f);
}   // namespace f4m_142bd2a70

// @f4 0x142bd2ab0
namespace f4m_142bd2ab0 {
// src: PC_PDB_2019 0x142a8fab0: uAmmoWeightPrecision. One definition, two functions: its dynamic initializer 0x142a8fab0 and its atexit
// destructor 0x142bd2ab0.
SettingT<INISettingCollection> uAmmoWeightPrecision("uAmmoWeightPrecision:Interface", 3u);
}   // namespace f4m_142bd2ab0

// @f4 0x142bd2c20
namespace f4m_142bd2c20 {
// src: PC_PDB_2019 0x142a8fe50: bPipboyDisableFX. One definition, two functions: its dynamic initializer 0x142a8fe50 and its atexit
// destructor 0x142bd2c20.
SettingT<INISettingCollection> bPipboyDisableFX("bPipboyDisableFX:Pipboy", false);
}   // namespace f4m_142bd2c20

// @f4 0x142bd2c60
namespace f4m_142bd2c60 {
// src: PC_PDB_2019 0x142a8ff10: fPipboy3DItemPAScale. One definition, two functions: its dynamic initializer 0x142a8ff10 and its atexit
// destructor 0x142bd2c60.
SettingT<INISettingCollection> fPipboy3DItemPAScale("fPipboy3DItemScreenScale:Interface", 0.5f);
}   // namespace f4m_142bd2c60

// @f4 0x142bd2ca0
namespace f4m_142bd2ca0 {
// src: PC_PDB_2019 0x142a8ff80: fPipboy3DItemPAScreenPosX. One definition, two functions: its dynamic initializer 0x142a8ff80 and its atexit
// destructor 0x142bd2ca0.
SettingT<INISettingCollection> fPipboy3DItemPAScreenPosX("fPipboy3DItemScreenPosX:Interface", 0.7f);
}   // namespace f4m_142bd2ca0

// @f4 0x142bd2ce0
namespace f4m_142bd2ce0 {
// src: PC_PDB_2019 0x142a8fff0: fPipboy3DItemPAScreenPosY. One definition, two functions: its dynamic initializer 0x142a8fff0 and its atexit
// destructor 0x142bd2ce0.
SettingT<INISettingCollection> fPipboy3DItemPAScreenPosY("fPipboy3DItemScreenPosY:Interface", 0.4f);
}   // namespace f4m_142bd2ce0

// @f4 0x142bd2d20
namespace f4m_142bd2d20 {
// src: PC_PDB_2019 0x142a90060: fPipboy3DItemScale. One definition, two functions: its dynamic initializer 0x142a90060 and its atexit
// destructor 0x142bd2d20.
SettingT<INISettingCollection> fPipboy3DItemScale("fPipboy3DItemScreenScale:Interface", 0.6f);
}   // namespace f4m_142bd2d20

// @f4 0x142bd2d60
namespace f4m_142bd2d60 {
// src: PC_PDB_2019 0x142a900d0: fPipboy3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142a900d0 and its atexit
// destructor 0x142bd2d60.
SettingT<INISettingCollection> fPipboy3DItemScreenPosX("fPipboy3DItemScreenPosX:Interface", 0.72f);
}   // namespace f4m_142bd2d60

// @f4 0x142bd2da0
namespace f4m_142bd2da0 {
// src: PC_PDB_2019 0x142a90140: fPipboy3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142a90140 and its atexit
// destructor 0x142bd2da0.
SettingT<INISettingCollection> fPipboy3DItemScreenPosY("fPipboy3DItemScreenPosY:Interface", 0.35f);
}   // namespace f4m_142bd2da0

// @f4 0x142bd2de0
namespace f4m_142bd2de0 {
// src: PC_PDB_2019 0x142a901b0: fPipboyFlickerBrightness. One definition, two functions: its dynamic initializer 0x142a901b0 and its atexit
// destructor 0x142bd2de0.
SettingT<INISettingCollection> fPipboyFlickerBrightness("fPipboyFlickerBrightness:Pipboy", -0.1f);
}   // namespace f4m_142bd2de0

// @f4 0x142bd2e20
namespace f4m_142bd2e20 {
// src: PC_PDB_2019 0x142a90220: fPipboyFlickerDelayMax. One definition, two functions: its dynamic initializer 0x142a90220 and its atexit
// destructor 0x142bd2e20.
SettingT<INISettingCollection> fPipboyFlickerDelayMax("fPipboyFlickerDelayMax:Pipboy", 25.0f);
}   // namespace f4m_142bd2e20

// @f4 0x142bd2e60
namespace f4m_142bd2e60 {
// src: PC_PDB_2019 0x142a90290: fPipboyFlickerDelayMin. One definition, two functions: its dynamic initializer 0x142a90290 and its atexit
// destructor 0x142bd2e60.
SettingT<INISettingCollection> fPipboyFlickerDelayMin("fPipboyFlickerDelayMin:Pipboy", 15.0f);
}   // namespace f4m_142bd2e60

// @f4 0x142bd2ea0
namespace f4m_142bd2ea0 {
// src: PC_PDB_2019 0x142a90300: fPipboyFlickerDurationMax. One definition, two functions: its dynamic initializer 0x142a90300 and its atexit
// destructor 0x142bd2ea0.
SettingT<INISettingCollection> fPipboyFlickerDurationMax("fPipboyFlickerDurationMax:Pipboy", 0.6f);
}   // namespace f4m_142bd2ea0

// @f4 0x142bd2ee0
namespace f4m_142bd2ee0 {
// src: PC_PDB_2019 0x142a90370: fPipboyFlickerDurationMin. One definition, two functions: its dynamic initializer 0x142a90370 and its atexit
// destructor 0x142bd2ee0.
SettingT<INISettingCollection> fPipboyFlickerDurationMin("fPipboyFlickerDurationMin:Pipboy", 0.1f);
}   // namespace f4m_142bd2ee0

// @f4 0x142bd2f20
namespace f4m_142bd2f20 {
// src: PC_PDB_2019 0x142a903e0: fPipboyFlickerFrequency. One definition, two functions: its dynamic initializer 0x142a903e0 and its atexit
// destructor 0x142bd2f20.
SettingT<INISettingCollection> fPipboyFlickerFrequency("fPipboyFlickerFrequency:Pipboy", 22.0f);
}   // namespace f4m_142bd2f20

// @f4 0x142bd2f60
namespace f4m_142bd2f60 {
// src: PC_PDB_2019 0x142a90450: fPipboyLargeBurstFadeRate. One definition, two functions: its dynamic initializer 0x142a90450 and its atexit
// destructor 0x142bd2f60.
SettingT<INISettingCollection> fPipboyLargeBurstFadeRate("fPipboyLargeBurstFadeRate:Pipboy", 4.0f);
}   // namespace f4m_142bd2f60

// @f4 0x142bd2fa0
namespace f4m_142bd2fa0 {
// src: PC_PDB_2019 0x142a904c0: fPipboyLargeBurstIntensity. One definition, two functions: its dynamic initializer 0x142a904c0 and its atexit
// destructor 0x142bd2fa0.
SettingT<INISettingCollection> fPipboyLargeBurstIntensity("fPipboyLargeBurstIntensity:Pipboy", 1.0f);
}   // namespace f4m_142bd2fa0

// @f4 0x142bd2fe0
namespace f4m_142bd2fe0 {
// src: PC_PDB_2019 0x142a90530: fPipboyLoopFadeTimeSeconds. One definition, two functions: its dynamic initializer 0x142a90530 and its atexit
// destructor 0x142bd2fe0.
SettingT<INISettingCollection> fPipboyLoopFadeTimeSeconds("fPipboyLoopFadeTimeSeconds:Pipboy", 0.5f);
}   // namespace f4m_142bd2fe0
