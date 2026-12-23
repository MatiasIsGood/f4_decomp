// src/f4staging/f4blk_142ba0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ba9020
namespace f4m_142ba9020 {
// src: PC_PDB_2019 0x142a3c3e0: iShockNumBolts. One definition, two functions: its dynamic initializer 0x142a3c3e0 and its atexit
// destructor 0x142ba9020.
SettingT<GameSettingCollection> iShockNumBolts("iShockNumBolts", 8);
}   // namespace f4m_142ba9020

// @f4 0x142ba9060
namespace f4m_142ba9060 {
// src: PC_PDB_2019 0x142a3c440: iShockSegmentsPerBolt. One definition, two functions: its dynamic initializer 0x142a3c440 and its atexit
// destructor 0x142ba9060.
SettingT<GameSettingCollection> iShockSegmentsPerBolt("iShockSegmentsPerBolt", 25);
}   // namespace f4m_142ba9060

// @f4 0x142ba90a0
namespace f4m_142ba90a0 {
// src: PC_PDB_2019 0x142a3c4a0: iShockSubSegments. One definition, two functions: its dynamic initializer 0x142a3c4a0 and its atexit
// destructor 0x142ba90a0.
SettingT<GameSettingCollection> iShockSubSegments("iShockSubSegments", 1);
}   // namespace f4m_142ba90a0

// @f4 0x142ba90e0
namespace f4m_142ba90e0 {
// src: PC_PDB_2019 0x142a3c500: sMagicGuideNoMarker. One definition, two functions: its dynamic initializer 0x142a3c500 and its atexit
// destructor 0x142ba90e0.
SettingT<GameSettingCollection> sMagicGuideNoMarker("sMagicGuideNoMarker", "You must have an active quest or have placed a marker on the map.");
}   // namespace f4m_142ba90e0

// @f4 0x142ba9120
namespace f4m_142ba9120 {
// src: PC_PDB_2019 0x142a3c560: sMagicGuideNoPath. One definition, two functions: its dynamic initializer 0x142a3c560 and its atexit
// destructor 0x142ba9120.
SettingT<GameSettingCollection> sMagicGuideNoPath("sMagicGuideNoPath", "There's no way to get to the nearest active quest location or map marker.");
}   // namespace f4m_142ba9120

// @f4 0x142ba9160
namespace f4m_142ba9160 {
// src: PC_PDB_2019 0x142a3c5c0: sMagicSlowTimeNoRecast. One definition, two functions: its dynamic initializer 0x142a3c5c0 and its atexit
// destructor 0x142ba9160.
SettingT<GameSettingCollection> sMagicSlowTimeNoRecast("sMagicSlowTimeNoRecast", "Time is already slowed.");
}   // namespace f4m_142ba9160

// @f4 0x142ba91a0
namespace f4m_142ba91a0 {
// src: PC_PDB_2019 0x142a3c620: sMagicTelekinesisNoRecast. One definition, two functions: its dynamic initializer 0x142a3c620 and its atexit
// destructor 0x142ba91a0.
SettingT<GameSettingCollection> sMagicTelekinesisNoRecast("sMagicTelekinesisNoRecast", "You're already holding something.");
}   // namespace f4m_142ba91a0

// @f4 0x142ba9b30
namespace f4m_142ba9b30 {
// src: PC_PDB_2019 0x142a3ec20: bEnableConsoleMenuDuringSurvival. One definition, two functions: its dynamic initializer 0x142a3ec20 and its atexit
// destructor 0x142ba9b30.
SettingT<GameSettingCollection> bEnableConsoleMenuDuringSurvival("bEnableConsoleMenuDuringSurvival", false);
}   // namespace f4m_142ba9b30

// @f4 0x142ba9b70
namespace f4m_142ba9b70 {
// src: PC_PDB_2019 0x142a3ec80: fArbUnits. One definition, two functions: its dynamic initializer 0x142a3ec80 and its atexit
// destructor 0x142ba9b70.
SettingT<GameSettingCollection> fArbUnits("fArbUnits", 100.0f);
}   // namespace f4m_142ba9b70

// @f4 0x142ba9bb0
namespace f4m_142ba9bb0 {
// src: PC_PDB_2019 0x142a3ecf0: fCookingExpBase. One definition, two functions: its dynamic initializer 0x142a3ecf0 and its atexit
// destructor 0x142ba9bb0.
SettingT<GameSettingCollection> fCookingExpBase("fCookingExpBase", 0.0f);
}   // namespace f4m_142ba9bb0

// @f4 0x142ba9bf0
namespace f4m_142ba9bf0 {
// src: PC_PDB_2019 0x142a3ed60: fCookingExpMax. One definition, two functions: its dynamic initializer 0x142a3ed60 and its atexit
// destructor 0x142ba9bf0.
SettingT<GameSettingCollection> fCookingExpMax("fCookingExpMax", 200.0f);
}   // namespace f4m_142ba9bf0

// @f4 0x142ba9c30
namespace f4m_142ba9c30 {
// src: PC_PDB_2019 0x142a3edd0: fCookingExpMult. One definition, two functions: its dynamic initializer 0x142a3edd0 and its atexit
// destructor 0x142ba9c30.
SettingT<GameSettingCollection> fCookingExpMult("fCookingExpMult", 0.5f);
}   // namespace f4m_142ba9c30

// @f4 0x142ba9c70
namespace f4m_142ba9c70 {
// src: PC_PDB_2019 0x142a3ee40: fCreditsScrollSpeed. One definition, two functions: its dynamic initializer 0x142a3ee40 and its atexit
// destructor 0x142ba9c70.
SettingT<GameSettingCollection> fCreditsScrollSpeed("fCreditsScrollSpeed", 1.0f);
}   // namespace f4m_142ba9c70

// @f4 0x142ba9cb0
namespace f4m_142ba9cb0 {
// src: PC_PDB_2019 0x142a3eeb0: fDialogFocalDepthRange. One definition, two functions: its dynamic initializer 0x142a3eeb0 and its atexit
// destructor 0x142ba9cb0.
SettingT<GameSettingCollection> fDialogFocalDepthRange("fDialogFocalDepthRange", 300.0f);
}   // namespace f4m_142ba9cb0

// @f4 0x142ba9cf0
namespace f4m_142ba9cf0 {
// src: PC_PDB_2019 0x142a3ef20: fDialogFocalDepthStrength. One definition, two functions: its dynamic initializer 0x142a3ef20 and its atexit
// destructor 0x142ba9cf0.
SettingT<GameSettingCollection> fDialogFocalDepthStrength("fDialogFocalDepthStrength", 0.65f);
}   // namespace f4m_142ba9cf0

// @f4 0x142ba9d30
namespace f4m_142ba9d30 {
// src: PC_PDB_2019 0x142a3ef90: fDialogSpeechDelaySeconds. One definition, two functions: its dynamic initializer 0x142a3ef90 and its atexit
// destructor 0x142ba9d30.
SettingT<GameSettingCollection> fDialogSpeechDelaySeconds("fDialogSpeechDelaySeconds", 2.0f);
}   // namespace f4m_142ba9d30

// @f4 0x142ba9d70
namespace f4m_142ba9d70 {
// src: PC_PDB_2019 0x142a3f000: fDialogZoomInSeconds. One definition, two functions: its dynamic initializer 0x142a3f000 and its atexit
// destructor 0x142ba9d70.
SettingT<GameSettingCollection> fDialogZoomInSeconds("fDialogZoomInSeconds", 1.5f);
}   // namespace f4m_142ba9d70

// @f4 0x142ba9db0
namespace f4m_142ba9db0 {
// src: PC_PDB_2019 0x142a3f070: fDialogZoomOutSeconds. One definition, two functions: its dynamic initializer 0x142a3f070 and its atexit
// destructor 0x142ba9db0.
SettingT<GameSettingCollection> fDialogZoomOutSeconds("fDialogZoomOutSeconds", 0.5f);
}   // namespace f4m_142ba9db0

// @f4 0x142ba9df0
namespace f4m_142ba9df0 {
// src: PC_PDB_2019 0x142a3f0e0: fDoorMarkerDisplayHeight. One definition, two functions: its dynamic initializer 0x142a3f0e0 and its atexit
// destructor 0x142ba9df0.
SettingT<GameSettingCollection> fDoorMarkerDisplayHeight("fDoorMarkerDisplayHeight:Interface", 64.0f);
}   // namespace f4m_142ba9df0

// @f4 0x142ba9e30
namespace f4m_142ba9e30 {
// src: PC_PDB_2019 0x142a3f150: fDoorMarkerHeightDiffLimit. One definition, two functions: its dynamic initializer 0x142a3f150 and its atexit
// destructor 0x142ba9e30.
SettingT<GameSettingCollection> fDoorMarkerHeightDiffLimit("fDoorMarkerHeightDiffLimit:Interface", 1024.0f);
}   // namespace f4m_142ba9e30

// @f4 0x142ba9e70
namespace f4m_142ba9e70 {
// src: PC_PDB_2019 0x142a3f1c0: fFloatQuestMarkerFloatHeight. One definition, two functions: its dynamic initializer 0x142a3f1c0 and its atexit
// destructor 0x142ba9e70.
SettingT<GameSettingCollection> fFloatQuestMarkerFloatHeight("fFloatQuestMarkerFloatHeight", 20.0f);
}   // namespace f4m_142ba9e70

// @f4 0x142ba9eb0
namespace f4m_142ba9eb0 {
// src: PC_PDB_2019 0x142a3f230: fFloatQuestMarkerMaxDistance. One definition, two functions: its dynamic initializer 0x142a3f230 and its atexit
// destructor 0x142ba9eb0.
SettingT<GameSettingCollection> fFloatQuestMarkerMaxDistance("fFloatQuestMarkerMaxDistance", 2000.0f);
}   // namespace f4m_142ba9eb0

// @f4 0x142ba9ef0
namespace f4m_142ba9ef0 {
// src: PC_PDB_2019 0x142a3f2a0: fFloatQuestMarkerMinDistance. One definition, two functions: its dynamic initializer 0x142a3f2a0 and its atexit
// destructor 0x142ba9ef0.
SettingT<GameSettingCollection> fFloatQuestMarkerMinDistance("fFloatQuestMarkerMinDistance", 1000.0f);
}   // namespace f4m_142ba9ef0

// @f4 0x142ba9f30
namespace f4m_142ba9f30 {
// src: PC_PDB_2019 0x142a3f310: fHUDCompassLocationMaxDist. One definition, two functions: its dynamic initializer 0x142a3f310 and its atexit
// destructor 0x142ba9f30.
SettingT<GameSettingCollection> fHUDCompassLocationMaxDist("fHUDCompassLocationMaxDist", 8000.0f);
}   // namespace f4m_142ba9f30

// @f4 0x142ba9f70
namespace f4m_142ba9f70 {
// src: PC_PDB_2019 0x142a3f380: fLoadingWheelScale. One definition, two functions: its dynamic initializer 0x142a3f380 and its atexit
// destructor 0x142ba9f70.
SettingT<GameSettingCollection> fLoadingWheelScale("fLoadingWheelScale", 2.0f);
}   // namespace f4m_142ba9f70

// @f4 0x142ba9fb0
namespace f4m_142ba9fb0 {
// src: PC_PDB_2019 0x142a3f3f0: fMapMarkerMaxPercentSize. One definition, two functions: its dynamic initializer 0x142a3f3f0 and its atexit
// destructor 0x142ba9fb0.
SettingT<GameSettingCollection> fMapMarkerMaxPercentSize("fMapMarkerMaxPercentSize", 130.0f);
}   // namespace f4m_142ba9fb0

// @f4 0x142ba9ff0
namespace f4m_142ba9ff0 {
// src: PC_PDB_2019 0x142a3f460: fMapMarkerMinFadeAlpha. One definition, two functions: its dynamic initializer 0x142a3f460 and its atexit
// destructor 0x142ba9ff0.
SettingT<GameSettingCollection> fMapMarkerMinFadeAlpha("fMapMarkerMinFadeAlpha", 40.0f);
}   // namespace f4m_142ba9ff0
