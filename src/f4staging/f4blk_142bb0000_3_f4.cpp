// src/f4staging/f4blk_142bb0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bb3030
namespace f4m_142bb3030 {
// src: PC_PDB_2019 0x142a4cfb0: sRSMDirtColor. One definition, two functions: its dynamic initializer 0x142a4cfb0 and its atexit
// destructor 0x142bb3030.
SettingT<GameSettingCollection> sRSMDirtColor("sRSMDirtColor", "Dirt Color");
}   // namespace f4m_142bb3030

// @f4 0x142bb3070
namespace f4m_142bb3070 {
// src: PC_PDB_2019 0x142a4d010: sRSMEyeColor. One definition, two functions: its dynamic initializer 0x142a4d010 and its atexit
// destructor 0x142bb3070.
SettingT<GameSettingCollection> sRSMEyeColor("sRSMEyeColor", "Eye Color");
}   // namespace f4m_142bb3070

// @f4 0x142bb30b0
namespace f4m_142bb30b0 {
// src: PC_PDB_2019 0x142a4d070: sRSMEyeDepth. One definition, two functions: its dynamic initializer 0x142a4d070 and its atexit
// destructor 0x142bb30b0.
SettingT<GameSettingCollection> sRSMEyeDepth("sRSMEyeDepth", "Eye Depth");
}   // namespace f4m_142bb30b0

// @f4 0x142bb30f0
namespace f4m_142bb30f0 {
// src: PC_PDB_2019 0x142a4d0d0: sRSMEyeHeight. One definition, two functions: its dynamic initializer 0x142a4d0d0 and its atexit
// destructor 0x142bb30f0.
SettingT<GameSettingCollection> sRSMEyeHeight("sRSMEyeHeight", "Eye Height");
}   // namespace f4m_142bb30f0

// @f4 0x142bb3130
namespace f4m_142bb3130 {
// src: PC_PDB_2019 0x142a4d130: sRSMEyeSocketLowerColor. One definition, two functions: its dynamic initializer 0x142a4d130 and its atexit
// destructor 0x142bb3130.
SettingT<GameSettingCollection> sRSMEyeSocketLowerColor("sRSMEyeSocketLowerColor", "Eye Tint");
}   // namespace f4m_142bb3130

// @f4 0x142bb3170
namespace f4m_142bb3170 {
// src: PC_PDB_2019 0x142a4d190: sRSMEyeSocketUpperColor. One definition, two functions: its dynamic initializer 0x142a4d190 and its atexit
// destructor 0x142bb3170.
SettingT<GameSettingCollection> sRSMEyeSocketUpperColor("sRSMEyeSocketUpperColor", "Eye Shadow");
}   // namespace f4m_142bb3170

// @f4 0x142bb31b0
namespace f4m_142bb31b0 {
// src: PC_PDB_2019 0x142a4d1f0: sRSMEyeTypes. One definition, two functions: its dynamic initializer 0x142a4d1f0 and its atexit
// destructor 0x142bb31b0.
SettingT<GameSettingCollection> sRSMEyeTypes("sRSMEyeTypes", "Eye Shape");
}   // namespace f4m_142bb31b0

// @f4 0x142bb31f0
namespace f4m_142bb31f0 {
// src: PC_PDB_2019 0x142a4d250: sRSMEyeWidth. One definition, two functions: its dynamic initializer 0x142a4d250 and its atexit
// destructor 0x142bb31f0.
SettingT<GameSettingCollection> sRSMEyeWidth("sRSMEyeWidth", "Eye Width");
}   // namespace f4m_142bb31f0

// @f4 0x142bb3230
namespace f4m_142bb3230 {
// src: PC_PDB_2019 0x142a4d2b0: sRSMEyelinerColor. One definition, two functions: its dynamic initializer 0x142a4d2b0 and its atexit
// destructor 0x142bb3230.
SettingT<GameSettingCollection> sRSMEyelinerColor("sRSMEyelinerColor", "Eyeliner Color");
}   // namespace f4m_142bb3230

// @f4 0x142bb3270
namespace f4m_142bb3270 {
// src: PC_PDB_2019 0x142a4d310: sRSMEyes. One definition, two functions: its dynamic initializer 0x142a4d310 and its atexit
// destructor 0x142bb3270.
SettingT<GameSettingCollection> sRSMEyes("sRSMEyes", "Eyes");
}   // namespace f4m_142bb3270

// @f4 0x142bb32b0
namespace f4m_142bb32b0 {
// src: PC_PDB_2019 0x142a4d370: sRSMFace. One definition, two functions: its dynamic initializer 0x142a4d370 and its atexit
// destructor 0x142bb32b0.
SettingT<GameSettingCollection> sRSMFace("sRSMFace", "Face");
}   // namespace f4m_142bb32b0

// @f4 0x142bb32f0
namespace f4m_142bb32f0 {
// src: PC_PDB_2019 0x142a4d3d0: sRSMFacialHairColorPresets. One definition, two functions: its dynamic initializer 0x142a4d3d0 and its atexit
// destructor 0x142bb32f0.
SettingT<GameSettingCollection> sRSMFacialHairColorPresets("sRSMFacialHairColorPresets", "Facial Hair Color");
}   // namespace f4m_142bb32f0

// @f4 0x142bb3330
namespace f4m_142bb3330 {
// src: PC_PDB_2019 0x142a4d430: sRSMFacialHairPresets. One definition, two functions: its dynamic initializer 0x142a4d430 and its atexit
// destructor 0x142bb3330.
SettingT<GameSettingCollection> sRSMFacialHairPresets("sRSMFacialHairPresets", "Facial Hair");
}   // namespace f4m_142bb3330

// @f4 0x142bb3370
namespace f4m_142bb3370 {
// src: PC_PDB_2019 0x142a4d490: sRSMForeheadColor. One definition, two functions: its dynamic initializer 0x142a4d490 and its atexit
// destructor 0x142bb3370.
SettingT<GameSettingCollection> sRSMForeheadColor("sRSMForeheadColor", "Forehead Color");
}   // namespace f4m_142bb3370

// @f4 0x142bb33b0
namespace f4m_142bb33b0 {
// src: PC_PDB_2019 0x142a4d4f0: sRSMHair. One definition, two functions: its dynamic initializer 0x142a4d4f0 and its atexit
// destructor 0x142bb33b0.
SettingT<GameSettingCollection> sRSMHair("sRSMHair", "Hair");
}   // namespace f4m_142bb33b0

// @f4 0x142bb33f0
namespace f4m_142bb33f0 {
// src: PC_PDB_2019 0x142a4d550: sRSMHairColorPresets. One definition, two functions: its dynamic initializer 0x142a4d550 and its atexit
// destructor 0x142bb33f0.
SettingT<GameSettingCollection> sRSMHairColorPresets("sRSMHairColorPresets", "Hair Color");
}   // namespace f4m_142bb33f0

// @f4 0x142bb3430
namespace f4m_142bb3430 {
// src: PC_PDB_2019 0x142a4d5b0: sRSMHairPresets. One definition, two functions: its dynamic initializer 0x142a4d5b0 and its atexit
// destructor 0x142bb3430.
SettingT<GameSettingCollection> sRSMHairPresets("sRSMHairPresets", "Hair");
}   // namespace f4m_142bb3430

// @f4 0x142bb3470
namespace f4m_142bb3470 {
// src: PC_PDB_2019 0x142a4d610: sRSMHead. One definition, two functions: its dynamic initializer 0x142a4d610 and its atexit
// destructor 0x142bb3470.
SettingT<GameSettingCollection> sRSMHead("sRSMHead", "Head");
}   // namespace f4m_142bb3470

// @f4 0x142bb34b0
namespace f4m_142bb34b0 {
// src: PC_PDB_2019 0x142a4d670: sRSMHeadPresets. One definition, two functions: its dynamic initializer 0x142a4d670 and its atexit
// destructor 0x142bb34b0.
SettingT<GameSettingCollection> sRSMHeadPresets("sRSMHeadPresets", "Presets");
}   // namespace f4m_142bb34b0

// @f4 0x142bb34f0
namespace f4m_142bb34f0 {
// src: PC_PDB_2019 0x142a4d6d0: sRSMJawForward. One definition, two functions: its dynamic initializer 0x142a4d6d0 and its atexit
// destructor 0x142bb34f0.
SettingT<GameSettingCollection> sRSMJawForward("sRSMJawForward", "Jaw Forward");
}   // namespace f4m_142bb34f0

// @f4 0x142bb3530
namespace f4m_142bb3530 {
// src: PC_PDB_2019 0x142a4d730: sRSMJawHeight. One definition, two functions: its dynamic initializer 0x142a4d730 and its atexit
// destructor 0x142bb3530.
SettingT<GameSettingCollection> sRSMJawHeight("sRSMJawHeight", "Jaw Height");
}   // namespace f4m_142bb3530

// @f4 0x142bb3570
namespace f4m_142bb3570 {
// src: PC_PDB_2019 0x142a4d790: sRSMJawWidth. One definition, two functions: its dynamic initializer 0x142a4d790 and its atexit
// destructor 0x142bb3570.
SettingT<GameSettingCollection> sRSMJawWidth("sRSMJawWidth", "Jaw Width");
}   // namespace f4m_142bb3570

// @f4 0x142bb35b0
namespace f4m_142bb35b0 {
// src: PC_PDB_2019 0x142a4d7f0: sRSMLaughLines. One definition, two functions: its dynamic initializer 0x142a4d7f0 and its atexit
// destructor 0x142bb35b0.
SettingT<GameSettingCollection> sRSMLaughLines("sRSMLaughLines", "Laugh Lines");
}   // namespace f4m_142bb35b0

// @f4 0x142bb35f0
namespace f4m_142bb35f0 {
// src: PC_PDB_2019 0x142a4d850: sRSMLipColor. One definition, two functions: its dynamic initializer 0x142a4d850 and its atexit
// destructor 0x142bb35f0.
SettingT<GameSettingCollection> sRSMLipColor("sRSMLipColor", "Lip Color");
}   // namespace f4m_142bb35f0

// @f4 0x142bb3630
namespace f4m_142bb3630 {
// src: PC_PDB_2019 0x142a4d8b0: sRSMMouth. One definition, two functions: its dynamic initializer 0x142a4d8b0 and its atexit
// destructor 0x142bb3630.
SettingT<GameSettingCollection> sRSMMouth("sRSMMouth", "Mouth");
}   // namespace f4m_142bb3630

// @f4 0x142bb3670
namespace f4m_142bb3670 {
// src: PC_PDB_2019 0x142a4d910: sRSMMouthForward. One definition, two functions: its dynamic initializer 0x142a4d910 and its atexit
// destructor 0x142bb3670.
SettingT<GameSettingCollection> sRSMMouthForward("sRSMMouthForward", "Mouth Forward");
}   // namespace f4m_142bb3670

// @f4 0x142bb36b0
namespace f4m_142bb36b0 {
// src: PC_PDB_2019 0x142a4d970: sRSMMouthHeight. One definition, two functions: its dynamic initializer 0x142a4d970 and its atexit
// destructor 0x142bb36b0.
SettingT<GameSettingCollection> sRSMMouthHeight("sRSMMouthHeight", "Mouth Height");
}   // namespace f4m_142bb36b0

// @f4 0x142bb36f0
namespace f4m_142bb36f0 {
// src: PC_PDB_2019 0x142a4d9d0: sRSMMouthTypes. One definition, two functions: its dynamic initializer 0x142a4d9d0 and its atexit
// destructor 0x142bb36f0.
SettingT<GameSettingCollection> sRSMMouthTypes("sRSMMouthTypes", "Mouth Shape");
}   // namespace f4m_142bb36f0

// @f4 0x142bb3730
namespace f4m_142bb3730 {
// src: PC_PDB_2019 0x142a4da30: sRSMName. One definition, two functions: its dynamic initializer 0x142a4da30 and its atexit
// destructor 0x142bb3730.
SettingT<GameSettingCollection> sRSMName("sRSMName", "Name");
}   // namespace f4m_142bb3730

// @f4 0x142bb3770
namespace f4m_142bb3770 {
// src: PC_PDB_2019 0x142a4da90: sRSMNameWarning. One definition, two functions: its dynamic initializer 0x142a4da90 and its atexit
// destructor 0x142bb3770.
SettingT<GameSettingCollection> sRSMNameWarning("sRSMNameWarning", "Rename character.");
}   // namespace f4m_142bb3770

// @f4 0x142bb37b0
namespace f4m_142bb37b0 {
// src: PC_PDB_2019 0x142a4daf0: sRSMNeckColor. One definition, two functions: its dynamic initializer 0x142a4daf0 and its atexit
// destructor 0x142bb37b0.
SettingT<GameSettingCollection> sRSMNeckColor("sRSMNeckColor", "Neck Color");
}   // namespace f4m_142bb37b0

// @f4 0x142bb37f0
namespace f4m_142bb37f0 {
// src: PC_PDB_2019 0x142a4db50: sRSMNoseColor. One definition, two functions: its dynamic initializer 0x142a4db50 and its atexit
// destructor 0x142bb37f0.
SettingT<GameSettingCollection> sRSMNoseColor("sRSMNoseColor", "Nose Color");
}   // namespace f4m_142bb37f0

// @f4 0x142bb3830
namespace f4m_142bb3830 {
// src: PC_PDB_2019 0x142a4dbb0: sRSMNoseHeight. One definition, two functions: its dynamic initializer 0x142a4dbb0 and its atexit
// destructor 0x142bb3830.
SettingT<GameSettingCollection> sRSMNoseHeight("sRSMNoseHeight", "Nose Height");
}   // namespace f4m_142bb3830

// @f4 0x142bb3870
namespace f4m_142bb3870 {
// src: PC_PDB_2019 0x142a4dc10: sRSMNoseLength. One definition, two functions: its dynamic initializer 0x142a4dc10 and its atexit
// destructor 0x142bb3870.
SettingT<GameSettingCollection> sRSMNoseLength("sRSMNoseLength", "Nose Length");
}   // namespace f4m_142bb3870

// @f4 0x142bb38b0
namespace f4m_142bb38b0 {
// src: PC_PDB_2019 0x142a4dc70: sRSMNoseTypes. One definition, two functions: its dynamic initializer 0x142a4dc70 and its atexit
// destructor 0x142bb38b0.
SettingT<GameSettingCollection> sRSMNoseTypes("sRSMNoseTypes", "Nose Type");
}   // namespace f4m_142bb38b0

// @f4 0x142bb38f0
namespace f4m_142bb38f0 {
// src: PC_PDB_2019 0x142a4dcd0: sRSMPaint. One definition, two functions: its dynamic initializer 0x142a4dcd0 and its atexit
// destructor 0x142bb38f0.
SettingT<GameSettingCollection> sRSMPaint("sRSMPaint", "War Paint");
}   // namespace f4m_142bb38f0

// @f4 0x142bb3930
namespace f4m_142bb3930 {
// src: PC_PDB_2019 0x142a4dd30: sRSMPaintColor. One definition, two functions: its dynamic initializer 0x142a4dd30 and its atexit
// destructor 0x142bb3930.
SettingT<GameSettingCollection> sRSMPaintColor("sRSMPaintColor", "War Paint Color");
}   // namespace f4m_142bb3930

// @f4 0x142bb3970
namespace f4m_142bb3970 {
// src: PC_PDB_2019 0x142a4dd90: sRSMRace. One definition, two functions: its dynamic initializer 0x142a4dd90 and its atexit
// destructor 0x142bb3970.
SettingT<GameSettingCollection> sRSMRace("sRSMRace", "Race");
}   // namespace f4m_142bb3970

// @f4 0x142bb39b0
namespace f4m_142bb39b0 {
// src: PC_PDB_2019 0x142a4ddf0: sRSMScars. One definition, two functions: its dynamic initializer 0x142a4ddf0 and its atexit
// destructor 0x142bb39b0.
SettingT<GameSettingCollection> sRSMScars("sRSMScars", "Scars");
}   // namespace f4m_142bb39b0

// @f4 0x142bb39f0
namespace f4m_142bb39f0 {
// src: PC_PDB_2019 0x142a4de50: sRSMSex. One definition, two functions: its dynamic initializer 0x142a4de50 and its atexit
// destructor 0x142bb39f0.
SettingT<GameSettingCollection> sRSMSex("sRSMSex", "Sex");
}   // namespace f4m_142bb39f0

// @f4 0x142bb3a30
namespace f4m_142bb3a30 {
// src: PC_PDB_2019 0x142a4deb0: sRSMSkinColor. One definition, two functions: its dynamic initializer 0x142a4deb0 and its atexit
// destructor 0x142bb3a30.
SettingT<GameSettingCollection> sRSMSkinColor("sRSMSkinColor", "Skin Tone");
}   // namespace f4m_142bb3a30

// @f4 0x142bb3a70
namespace f4m_142bb3a70 {
// src: PC_PDB_2019 0x142a4df10: sRSMTone. One definition, two functions: its dynamic initializer 0x142a4df10 and its atexit
// destructor 0x142bb3a70.
SettingT<GameSettingCollection> sRSMTone("sRSMTone", "Skin Tone");
}   // namespace f4m_142bb3a70

// @f4 0x142bb3ab0
namespace f4m_142bb3ab0 {
// src: PC_PDB_2019 0x142a4df70: sRSMWeight. One definition, two functions: its dynamic initializer 0x142a4df70 and its atexit
// destructor 0x142bb3ab0.
SettingT<GameSettingCollection> sRSMWeight("sRSMWeight", "Weight");
}   // namespace f4m_142bb3ab0

// @f4 0x142bb3af0
namespace f4m_142bb3af0 {
// src: PC_PDB_2019 0x142a4dfd0: sRadSoundTierThresholds. One definition, two functions: its dynamic initializer 0x142a4dfd0 and its atexit
// destructor 0x142bb3af0.
SettingT<GameSettingCollection> sRadSoundTierThresholds("sRadSoundTierThresholds", "1,5,10,17,25,35");
}   // namespace f4m_142bb3af0

// @f4 0x142bb3b30
namespace f4m_142bb3b30 {
// src: PC_PDB_2019 0x142a4e030: sRadioSignalLost. One definition, two functions: its dynamic initializer 0x142a4e030 and its atexit
// destructor 0x142bb3b30.
SettingT<GameSettingCollection> sRadioSignalLost("sRadioSignalLost", "%s signal lost.");
}   // namespace f4m_142bb3b30

// @f4 0x142bb3b70
namespace f4m_142bb3b70 {
// src: PC_PDB_2019 0x142a4e090: sRadioStationDefaultName. One definition, two functions: its dynamic initializer 0x142a4e090 and its atexit
// destructor 0x142bb3b70.
SettingT<GameSettingCollection> sRadioStationDefaultName("sRadioStationDefaultName", "Radio");
}   // namespace f4m_142bb3b70

// @f4 0x142bb3bb0
namespace f4m_142bb3bb0 {
// src: PC_PDB_2019 0x142a4e0f0: sRadioStationDiscovered. One definition, two functions: its dynamic initializer 0x142a4e0f0 and its atexit
// destructor 0x142bb3bb0.
SettingT<GameSettingCollection> sRadioStationDiscovered("sRadioStationDiscovered", "%s signal found.");
}   // namespace f4m_142bb3bb0

// @f4 0x142bb3bf0
namespace f4m_142bb3bf0 {
// src: PC_PDB_2019 0x142a4e150: sRangeText. One definition, two functions: its dynamic initializer 0x142a4e150 and its atexit
// destructor 0x142bb3bf0.
SettingT<GameSettingCollection> sRangeText("sRangeText", "Range");
}   // namespace f4m_142bb3bf0

// @f4 0x142bb3c30
namespace f4m_142bb3c30 {
// src: PC_PDB_2019 0x142a4e1b0: sRanksText. One definition, two functions: its dynamic initializer 0x142a4e1b0 and its atexit
// destructor 0x142bb3c30.
SettingT<GameSettingCollection> sRanksText("sRanksText", "Ranks");
}   // namespace f4m_142bb3c30

// @f4 0x142bb3c70
namespace f4m_142bb3c70 {
// src: PC_PDB_2019 0x142a4e210: sRead. One definition, two functions: its dynamic initializer 0x142a4e210 and its atexit
// destructor 0x142bb3c70.
SettingT<GameSettingCollection> sRead("sRead", "Read");
}   // namespace f4m_142bb3c70

// @f4 0x142bb3cb0
namespace f4m_142bb3cb0 {
// src: PC_PDB_2019 0x142a4e270: sRemoteActivation. One definition, two functions: its dynamic initializer 0x142a4e270 and its atexit
// destructor 0x142bb3cb0.
SettingT<GameSettingCollection> sRemoteActivation("sRemoteActivation", "This object is activated from somewhere else.");
}   // namespace f4m_142bb3cb0

// @f4 0x142bb3cf0
namespace f4m_142bb3cf0 {
// src: PC_PDB_2019 0x142a4e2d0: sRemove. One definition, two functions: its dynamic initializer 0x142a4e2d0 and its atexit
// destructor 0x142bb3cf0.
SettingT<GameSettingCollection> sRemove("sRemove", "Remove");
}   // namespace f4m_142bb3cf0

// @f4 0x142bb3d30
namespace f4m_142bb3d30 {
// src: PC_PDB_2019 0x142a4e330: sRemoveCrimeGold. One definition, two functions: its dynamic initializer 0x142a4e330 and its atexit
// destructor 0x142bb3d30.
SettingT<GameSettingCollection> sRemoveCrimeGold("sRemoveCrimeGold", "crimegold removed from");
}   // namespace f4m_142bb3d30

// @f4 0x142bb3d70
namespace f4m_142bb3d70 {
// src: PC_PDB_2019 0x142a4e390: sRemoveItemfromInventory. One definition, two functions: its dynamic initializer 0x142a4e390 and its atexit
// destructor 0x142bb3d70.
SettingT<GameSettingCollection> sRemoveItemfromInventory("sRemoveItemfromInventory", "Removed");
}   // namespace f4m_142bb3d70

// @f4 0x142bb3db0
namespace f4m_142bb3db0 {
// src: PC_PDB_2019 0x142a4e3f0: sRenameItem. One definition, two functions: its dynamic initializer 0x142a4e3f0 and its atexit
// destructor 0x142bb3db0.
SettingT<GameSettingCollection> sRenameItem("sRenameItem", "Rename Item");
}   // namespace f4m_142bb3db0

// @f4 0x142bb3df0
namespace f4m_142bb3df0 {
// src: PC_PDB_2019 0x142a4e450: sRepair. One definition, two functions: its dynamic initializer 0x142a4e450 and its atexit
// destructor 0x142bb3df0.
SettingT<GameSettingCollection> sRepair("sRepair", "REPAIR");
}   // namespace f4m_142bb3df0

// @f4 0x142bb3e30
namespace f4m_142bb3e30 {
// src: PC_PDB_2019 0x142a4e4b0: sRepairAllItems. One definition, two functions: its dynamic initializer 0x142a4e4b0 and its atexit
// destructor 0x142bb3e30.
SettingT<GameSettingCollection> sRepairAllItems("sRepairAllItems", "Repair All (%d)");
}   // namespace f4m_142bb3e30

// @f4 0x142bb3e70
namespace f4m_142bb3e70 {
// src: PC_PDB_2019 0x142a4e510: sRepairCost. One definition, two functions: its dynamic initializer 0x142a4e510 and its atexit
// destructor 0x142bb3e70.
SettingT<GameSettingCollection> sRepairCost("sRepairCost", "Cost: %d caps");
}   // namespace f4m_142bb3e70

// @f4 0x142bb3eb0
namespace f4m_142bb3eb0 {
// src: PC_PDB_2019 0x142a4e570: sRepairItem. One definition, two functions: its dynamic initializer 0x142a4e570 and its atexit
// destructor 0x142bb3eb0.
SettingT<GameSettingCollection> sRepairItem("sRepairItem", "Repair");
}   // namespace f4m_142bb3eb0

// @f4 0x142bb3ef0
namespace f4m_142bb3ef0 {
// src: PC_PDB_2019 0x142a4e5d0: sRepairServicesTitle. One definition, two functions: its dynamic initializer 0x142a4e5d0 and its atexit
// destructor 0x142bb3ef0.
SettingT<GameSettingCollection> sRepairServicesTitle("sRepairServicesTitle", "Repair Services");
}   // namespace f4m_142bb3ef0

// @f4 0x142bb3f30
namespace f4m_142bb3f30 {
// src: PC_PDB_2019 0x142a4e630: sRepairSkill. One definition, two functions: its dynamic initializer 0x142a4e630 and its atexit
// destructor 0x142bb3f30.
SettingT<GameSettingCollection> sRepairSkill("sRepairSkill", "Repair Skill");
}   // namespace f4m_142bb3f30

// @f4 0x142bb3f70
namespace f4m_142bb3f70 {
// src: PC_PDB_2019 0x142a4e690: sRepairSkillTooLow. One definition, two functions: its dynamic initializer 0x142a4e690 and its atexit
// destructor 0x142bb3f70.
SettingT<GameSettingCollection> sRepairSkillTooLow("sRepairSkillTooLow", "%d%s REPAIR SKILL NEEDED");
}   // namespace f4m_142bb3f70

// @f4 0x142bb3fb0
namespace f4m_142bb3fb0 {
// src: PC_PDB_2019 0x142a4e6f0: sRequiredComponents. One definition, two functions: its dynamic initializer 0x142a4e6f0 and its atexit
// destructor 0x142bb3fb0.
SettingT<GameSettingCollection> sRequiredComponents("sRequiredComponents", "Required Components");
}   // namespace f4m_142bb3fb0

// @f4 0x142bb3ff0
namespace f4m_142bb3ff0 {
// src: PC_PDB_2019 0x142a4e750: sRequirements. One definition, two functions: its dynamic initializer 0x142a4e750 and its atexit
// destructor 0x142bb3ff0.
SettingT<GameSettingCollection> sRequirements("sRequirements", "Requirements");
}   // namespace f4m_142bb3ff0
