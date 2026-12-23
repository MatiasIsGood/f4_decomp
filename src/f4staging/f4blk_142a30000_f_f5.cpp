// src/f4staging/f4blk_142a30000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a3f000
namespace f4m_142a3f000 {
// src: PC_PDB_2019 0x142a3f000: fDialogZoomInSeconds. One definition, two functions: its dynamic initializer 0x142a3f000 and its atexit
// destructor 0x142ba9d70.
SettingT<GameSettingCollection> fDialogZoomInSeconds("fDialogZoomInSeconds", 1.5f);
}   // namespace f4m_142a3f000

// @f4 0x142a3f070
namespace f4m_142a3f070 {
// src: PC_PDB_2019 0x142a3f070: fDialogZoomOutSeconds. One definition, two functions: its dynamic initializer 0x142a3f070 and its atexit
// destructor 0x142ba9db0.
SettingT<GameSettingCollection> fDialogZoomOutSeconds("fDialogZoomOutSeconds", 0.5f);
}   // namespace f4m_142a3f070

// @f4 0x142a3f0e0
namespace f4m_142a3f0e0 {
// src: PC_PDB_2019 0x142a3f0e0: fDoorMarkerDisplayHeight. One definition, two functions: its dynamic initializer 0x142a3f0e0 and its atexit
// destructor 0x142ba9df0.
SettingT<GameSettingCollection> fDoorMarkerDisplayHeight("fDoorMarkerDisplayHeight:Interface", 64.0f);
}   // namespace f4m_142a3f0e0

// @f4 0x142a3f150
namespace f4m_142a3f150 {
// src: PC_PDB_2019 0x142a3f150: fDoorMarkerHeightDiffLimit. One definition, two functions: its dynamic initializer 0x142a3f150 and its atexit
// destructor 0x142ba9e30.
SettingT<GameSettingCollection> fDoorMarkerHeightDiffLimit("fDoorMarkerHeightDiffLimit:Interface", 1024.0f);
}   // namespace f4m_142a3f150

// @f4 0x142a3f1c0
namespace f4m_142a3f1c0 {
// src: PC_PDB_2019 0x142a3f1c0: fFloatQuestMarkerFloatHeight. One definition, two functions: its dynamic initializer 0x142a3f1c0 and its atexit
// destructor 0x142ba9e70.
SettingT<GameSettingCollection> fFloatQuestMarkerFloatHeight("fFloatQuestMarkerFloatHeight", 20.0f);
}   // namespace f4m_142a3f1c0

// @f4 0x142a3f230
namespace f4m_142a3f230 {
// src: PC_PDB_2019 0x142a3f230: fFloatQuestMarkerMaxDistance. One definition, two functions: its dynamic initializer 0x142a3f230 and its atexit
// destructor 0x142ba9eb0.
SettingT<GameSettingCollection> fFloatQuestMarkerMaxDistance("fFloatQuestMarkerMaxDistance", 2000.0f);
}   // namespace f4m_142a3f230

// @f4 0x142a3f2a0
namespace f4m_142a3f2a0 {
// src: PC_PDB_2019 0x142a3f2a0: fFloatQuestMarkerMinDistance. One definition, two functions: its dynamic initializer 0x142a3f2a0 and its atexit
// destructor 0x142ba9ef0.
SettingT<GameSettingCollection> fFloatQuestMarkerMinDistance("fFloatQuestMarkerMinDistance", 1000.0f);
}   // namespace f4m_142a3f2a0

// @f4 0x142a3f310
namespace f4m_142a3f310 {
// src: PC_PDB_2019 0x142a3f310: fHUDCompassLocationMaxDist. One definition, two functions: its dynamic initializer 0x142a3f310 and its atexit
// destructor 0x142ba9f30.
SettingT<GameSettingCollection> fHUDCompassLocationMaxDist("fHUDCompassLocationMaxDist", 8000.0f);
}   // namespace f4m_142a3f310

// @f4 0x142a3f380
namespace f4m_142a3f380 {
// src: PC_PDB_2019 0x142a3f380: fLoadingWheelScale. One definition, two functions: its dynamic initializer 0x142a3f380 and its atexit
// destructor 0x142ba9f70.
SettingT<GameSettingCollection> fLoadingWheelScale("fLoadingWheelScale", 2.0f);
}   // namespace f4m_142a3f380

// @f4 0x142a3f3f0
namespace f4m_142a3f3f0 {
// src: PC_PDB_2019 0x142a3f3f0: fMapMarkerMaxPercentSize. One definition, two functions: its dynamic initializer 0x142a3f3f0 and its atexit
// destructor 0x142ba9fb0.
SettingT<GameSettingCollection> fMapMarkerMaxPercentSize("fMapMarkerMaxPercentSize", 130.0f);
}   // namespace f4m_142a3f3f0

// @f4 0x142a3f460
namespace f4m_142a3f460 {
// src: PC_PDB_2019 0x142a3f460: fMapMarkerMinFadeAlpha. One definition, two functions: its dynamic initializer 0x142a3f460 and its atexit
// destructor 0x142ba9ff0.
SettingT<GameSettingCollection> fMapMarkerMinFadeAlpha("fMapMarkerMinFadeAlpha", 40.0f);
}   // namespace f4m_142a3f460

// @f4 0x142a3f4d0
namespace f4m_142a3f4d0 {
// src: PC_PDB_2019 0x142a3f4d0: fMapMarkerMinPercentSize. One definition, two functions: its dynamic initializer 0x142a3f4d0 and its atexit
// destructor 0x142baa030.
SettingT<GameSettingCollection> fMapMarkerMinPercentSize("fMapMarkerMinPercentSize", 90.0f);
}   // namespace f4m_142a3f4d0

// @f4 0x142a3f540
namespace f4m_142a3f540 {
// src: PC_PDB_2019 0x142a3f540: fMaxSellMult. One definition, two functions: its dynamic initializer 0x142a3f540 and its atexit
// destructor 0x142baa070.
SettingT<GameSettingCollection> fMaxSellMult("fMaxSellMult", 1.0f);
}   // namespace f4m_142a3f540

// @f4 0x142a3f5b0
namespace f4m_142a3f5b0 {
// src: PC_PDB_2019 0x142a3f5b0: fMinBuyMult. One definition, two functions: its dynamic initializer 0x142a3f5b0 and its atexit
// destructor 0x142baa0b0.
SettingT<GameSettingCollection> fMinBuyMult("fMinBuyMult", 1.0f);
}   // namespace f4m_142a3f5b0

// @f4 0x142a3f620
namespace f4m_142a3f620 {
// src: PC_PDB_2019 0x142a3f620: fPerceptionCompassBase. One definition, two functions: its dynamic initializer 0x142a3f620 and its atexit
// destructor 0x142baa0f0.
SettingT<GameSettingCollection> fPerceptionCompassBase("fPerceptionCompassBase", 768.0f);
}   // namespace f4m_142a3f620

// @f4 0x142a3f690
namespace f4m_142a3f690 {
// src: PC_PDB_2019 0x142a3f690: fPerceptionCompassMult. One definition, two functions: its dynamic initializer 0x142a3f690 and its atexit
// destructor 0x142baa130.
SettingT<GameSettingCollection> fPerceptionCompassMult("fPerceptionCompassMult", 128.0f);
}   // namespace f4m_142a3f690

// @f4 0x142a3f700
namespace f4m_142a3f700 {
// src: PC_PDB_2019 0x142a3f700: fPipboyRotationInputScalar. One definition, two functions: its dynamic initializer 0x142a3f700 and its atexit
// destructor 0x142baa170.
SettingT<GameSettingCollection> fPipboyRotationInputScalar("fPipboyRoationInputScalar", 2.5f);
}   // namespace f4m_142a3f700

// @f4 0x142a3f770
namespace f4m_142a3f770 {
// src: PC_PDB_2019 0x142a3f770: fPotentialVassalDistance. One definition, two functions: its dynamic initializer 0x142a3f770 and its atexit
// destructor 0x142baa1b0.
SettingT<GameSettingCollection> fPotentialVassalDistance("fPotentialVassalDistance", 50000.0f);
}   // namespace f4m_142a3f770

// @f4 0x142a3f7e0
namespace f4m_142a3f7e0 {
// src: PC_PDB_2019 0x142a3f7e0: fQuestCinematicCharacterFadeIn. One definition, two functions: its dynamic initializer 0x142a3f7e0 and its atexit
// destructor 0x142baa1f0.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeIn("fQuestCinematicCharacterFadeIn", 2.0f);
}   // namespace f4m_142a3f7e0

// @f4 0x142a3f850
namespace f4m_142a3f850 {
// src: PC_PDB_2019 0x142a3f850: fQuestCinematicCharacterFadeInDelay. One definition, two functions: its dynamic initializer 0x142a3f850 and its atexit
// destructor 0x142baa230.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeInDelay("fQuestCinematicCharacterFadeInDelay", 0.1f);
}   // namespace f4m_142a3f850

// @f4 0x142a3f8c0
namespace f4m_142a3f8c0 {
// src: PC_PDB_2019 0x142a3f8c0: fQuestCinematicCharacterFadeOut. One definition, two functions: its dynamic initializer 0x142a3f8c0 and its atexit
// destructor 0x142baa270.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeOut("fQuestCinematicCharacterFadeOut", 2.0f);
}   // namespace f4m_142a3f8c0

// @f4 0x142a3f930
namespace f4m_142a3f930 {
// src: PC_PDB_2019 0x142a3f930: fQuestCinematicCharacterRemain. One definition, two functions: its dynamic initializer 0x142a3f930 and its atexit
// destructor 0x142baa2b0.
SettingT<GameSettingCollection> fQuestCinematicCharacterRemain("fQuestCinematicCharacterRemain", 4.0f);
}   // namespace f4m_142a3f930

// @f4 0x142a3f9a0
namespace f4m_142a3f9a0 {
// src: PC_PDB_2019 0x142a3f9a0: fQuestCinematicObjectiveFadeIn. One definition, two functions: its dynamic initializer 0x142a3f9a0 and its atexit
// destructor 0x142baa2f0.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeIn("fQuestCinematicObjectiveFadeIn", 0.5f);
}   // namespace f4m_142a3f9a0

// @f4 0x142a3fa10
namespace f4m_142a3fa10 {
// src: PC_PDB_2019 0x142a3fa10: fQuestCinematicObjectiveFadeInDelay. One definition, two functions: its dynamic initializer 0x142a3fa10 and its atexit
// destructor 0x142baa330.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeInDelay("fQuestCinematicObjectiveFadeInDelay", 1.0f);
}   // namespace f4m_142a3fa10

// @f4 0x142a3fa80
namespace f4m_142a3fa80 {
// src: PC_PDB_2019 0x142a3fa80: fQuestCinematicObjectiveFadeOut. One definition, two functions: its dynamic initializer 0x142a3fa80 and its atexit
// destructor 0x142baa370.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeOut("fQuestCinematicObjectiveFadeOut", 0.5f);
}   // namespace f4m_142a3fa80

// @f4 0x142a3faf0
namespace f4m_142a3faf0 {
// src: PC_PDB_2019 0x142a3faf0: fQuestCinematicObjectivePauseTime. One definition, two functions: its dynamic initializer 0x142a3faf0 and its atexit
// destructor 0x142baa3b0.
SettingT<GameSettingCollection> fQuestCinematicObjectivePauseTime("fQuestCinematicObjectivePauseTime", 3.0f);
}   // namespace f4m_142a3faf0

// @f4 0x142a3fb60
namespace f4m_142a3fb60 {
// src: PC_PDB_2019 0x142a3fb60: fQuestCinematicObjectiveScrollTime. One definition, two functions: its dynamic initializer 0x142a3fb60 and its atexit
// destructor 0x142baa3f0.
SettingT<GameSettingCollection> fQuestCinematicObjectiveScrollTime("fQuestCinematicObjectiveScrollTime", 0.5f);
}   // namespace f4m_142a3fb60

// @f4 0x142a3fbd0
namespace f4m_142a3fbd0 {
// src: PC_PDB_2019 0x142a3fbd0: fQuestMarkerFullSizeDistance. One definition, two functions: its dynamic initializer 0x142a3fbd0 and its atexit
// destructor 0x142baa430.
SettingT<GameSettingCollection> fQuestMarkerFullSizeDistance("fQuestMarkerFullSizeDistance", 100.0f);
}   // namespace f4m_142a3fbd0

// @f4 0x142a3fc40
namespace f4m_142a3fc40 {
// src: PC_PDB_2019 0x142a3fc40: fQuestMarkerMaxPercentSize. One definition, two functions: its dynamic initializer 0x142a3fc40 and its atexit
// destructor 0x142baa470.
SettingT<GameSettingCollection> fQuestMarkerMaxPercentSize("fMapQuestMarkerMaxPercentSize", 100.0f);
}   // namespace f4m_142a3fc40

// @f4 0x142a3fcb0
namespace f4m_142a3fcb0 {
// src: PC_PDB_2019 0x142a3fcb0: fQuestMarkerMinFadeAlpha. One definition, two functions: its dynamic initializer 0x142a3fcb0 and its atexit
// destructor 0x142baa4b0.
SettingT<GameSettingCollection> fQuestMarkerMinFadeAlpha("fQuestMarkerMinFadeAlpha", 90.0f);
}   // namespace f4m_142a3fcb0

// @f4 0x142a3fd20
namespace f4m_142a3fd20 {
// src: PC_PDB_2019 0x142a3fd20: fQuestMarkerMinPercentSize. One definition, two functions: its dynamic initializer 0x142a3fd20 and its atexit
// destructor 0x142baa4f0.
SettingT<GameSettingCollection> fQuestMarkerMinPercentSize("fQuestMarkerMinPercentSize", 67.0f);
}   // namespace f4m_142a3fd20

// @f4 0x142a3fd90
namespace f4m_142a3fd90 {
// src: PC_PDB_2019 0x142a3fd90: fQuestMarkerMinSizeDistance. One definition, two functions: its dynamic initializer 0x142a3fd90 and its atexit
// destructor 0x142baa530.
SettingT<GameSettingCollection> fQuestMarkerMinSizeDistance("fQuestMarkerMinSizeDistance", 150.0f);
}   // namespace f4m_142a3fd90

// @f4 0x142a3fe00
namespace f4m_142a3fe00 {
// src: PC_PDB_2019 0x142a3fe00: fQuestMarkerZDiffThreshold. One definition, two functions: its dynamic initializer 0x142a3fe00 and its atexit
// destructor 0x142baa570.
SettingT<GameSettingCollection> fQuestMarkerZDiffThreshold("fQuestMarkerZDiffThreshold:Interface", 250.0f);
}   // namespace f4m_142a3fe00

// @f4 0x142a3fe70
namespace f4m_142a3fe70 {
// src: PC_PDB_2019 0x142a3fe70: fRobotExpBase. One definition, two functions: its dynamic initializer 0x142a3fe70 and its atexit
// destructor 0x142baa5b0.
SettingT<GameSettingCollection> fRobotExpBase("fRobotExpBase", 0.0f);
}   // namespace f4m_142a3fe70

// @f4 0x142a3fee0
namespace f4m_142a3fee0 {
// src: PC_PDB_2019 0x142a3fee0: fRobotExpMax. One definition, two functions: its dynamic initializer 0x142a3fee0 and its atexit
// destructor 0x142baa5f0.
SettingT<GameSettingCollection> fRobotExpMax("fRobotExpMax", 200.0f);
}   // namespace f4m_142a3fee0

// @f4 0x142a3ff50
namespace f4m_142a3ff50 {
// src: PC_PDB_2019 0x142a3ff50: fRobotExpMult. One definition, two functions: its dynamic initializer 0x142a3ff50 and its atexit
// destructor 0x142baa630.
SettingT<GameSettingCollection> fRobotExpMult("fRobotExpMult", 0.5f);
}   // namespace f4m_142a3ff50
