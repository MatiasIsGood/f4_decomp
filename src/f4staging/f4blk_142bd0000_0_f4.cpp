// src/f4staging/f4blk_142bd0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bd0140
namespace f4m_142bd0140 {
// src: PC_PDB_2019 0x142a8ac20: sMenuCancelSoundFile. One definition, two functions: its dynamic initializer 0x142a8ac20 and its atexit
// destructor 0x142bd0140.
SettingT<INISettingCollection> sMenuCancelSoundFile("sMenuCancelSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_Cancel.wav");
}   // namespace f4m_142bd0140

// @f4 0x142bd0180
namespace f4m_142bd0180 {
// src: PC_PDB_2019 0x142a8ac80: sMenuFocusSoundFile. One definition, two functions: its dynamic initializer 0x142a8ac80 and its atexit
// destructor 0x142bd0180.
SettingT<INISettingCollection> sMenuFocusSoundFile("sMenuFocusSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_Focus.wav");
}   // namespace f4m_142bd0180

// @f4 0x142bd01c0
namespace f4m_142bd01c0 {
// src: PC_PDB_2019 0x142a8ace0: sMenuOKSoundFile. One definition, two functions: its dynamic initializer 0x142a8ace0 and its atexit
// destructor 0x142bd01c0.
SettingT<INISettingCollection> sMenuOKSoundFile("sMenuOKSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_OK.wav");
}   // namespace f4m_142bd01c0

// @f4 0x142bd0200
namespace f4m_142bd0200 {
// src: PC_PDB_2019 0x142a8ad40: uMenuPreESMAttenmB. One definition, two functions: its dynamic initializer 0x142a8ad40 and its atexit
// destructor 0x142bd0200.
SettingT<INISettingCollection> uMenuPreESMAttenmB("uMenuPreESMAttenmB:General", 1000u);
}   // namespace f4m_142bd0200

// @f4 0x142bd0240
namespace f4m_142bd0240 {
// src: PC_PDB_2019 0x142a8ada0: uScreenshotFastDelayTimer. One definition, two functions: its dynamic initializer 0x142a8ada0 and its atexit
// destructor 0x142bd0240.
SettingT<INISettingCollection> uScreenshotFastDelayTimer("uScreenshotFastDelayTimer:General", 200u);
}   // namespace f4m_142bd0240

// @f4 0x142bd0280
namespace f4m_142bd0280 {
// src: PC_PDB_2019 0x142a8ae00: uScreenshotSlowDelayTimer. One definition, two functions: its dynamic initializer 0x142a8ae00 and its atexit
// destructor 0x142bd0280.
SettingT<INISettingCollection> uScreenshotSlowDelayTimer("uScreenshotSlowDelayTimer:General", 5000u);
}   // namespace f4m_142bd0280

// @f4 0x142bd04b0
namespace f4m_142bd04b0 {
// src: PC_PDB_2019 0x142a8b110: bInvertMovementThumbstick. One definition, two functions: its dynamic initializer 0x142a8b110 and its atexit
// destructor 0x142bd04b0.
SettingT<INISettingCollection> bInvertMovementThumbstick("bInvertMovementThumbstick:Controls", false);
}   // namespace f4m_142bd04b0

// @f4 0x142bd04f0
namespace f4m_142bd04f0 {
// src: PC_PDB_2019 0x142a8b170: bSaveOnPause. One definition, two functions: its dynamic initializer 0x142a8b170 and its atexit
// destructor 0x142bd04f0.
SettingT<INIPrefSettingCollection> bSaveOnPause("bSaveOnPause", true);
}   // namespace f4m_142bd04f0

// @f4 0x142bd0530
namespace f4m_142bd0530 {
// src: PC_PDB_2019 0x142a8b1d0: bSaveOnRest. One definition, two functions: its dynamic initializer 0x142a8b1d0 and its atexit
// destructor 0x142bd0530.
SettingT<INIPrefSettingCollection> bSaveOnRest("bSaveOnRest", true);
}   // namespace f4m_142bd0530

// @f4 0x142bd0570
namespace f4m_142bd0570 {
// src: PC_PDB_2019 0x142a8b230: bSaveOnTravel. One definition, two functions: its dynamic initializer 0x142a8b230 and its atexit
// destructor 0x142bd0570.
SettingT<INIPrefSettingCollection> bSaveOnTravel("bSaveOnTravel", true);
}   // namespace f4m_142bd0570

// @f4 0x142bd05b0
namespace f4m_142bd05b0 {
// src: PC_PDB_2019 0x142a8b290: bSaveOnWait. One definition, two functions: its dynamic initializer 0x142a8b290 and its atexit
// destructor 0x142bd05b0.
SettingT<INIPrefSettingCollection> bSaveOnWait("bSaveOnWait", true);
}   // namespace f4m_142bd05b0

// @f4 0x142bd05f0
namespace f4m_142bd05f0 {
// src: PC_PDB_2019 0x142a8b2f0: bShowFloatingQuestMarkers. One definition, two functions: its dynamic initializer 0x142a8b2f0 and its atexit
// destructor 0x142bd05f0.
SettingT<INIPrefSettingCollection> bShowFloatingQuestMarkers("bShowFloatingQuestMarkers:GamePlay", true);
}   // namespace f4m_142bd05f0

// @f4 0x142bd0630
namespace f4m_142bd0630 {
// src: PC_PDB_2019 0x142a8b350: bShowQuestMarkers. One definition, two functions: its dynamic initializer 0x142a8b350 and its atexit
// destructor 0x142bd0630.
SettingT<INIPrefSettingCollection> bShowQuestMarkers("bShowQuestMarkers:GamePlay", true);
}   // namespace f4m_142bd0630

// @f4 0x142bd0670
namespace f4m_142bd0670 {
// src: PC_PDB_2019 0x142a8b3b0: fActorLODMax. One definition, two functions: its dynamic initializer 0x142a8b3b0 and its atexit
// destructor 0x142bd0670.
SettingT<INISettingCollection> fActorLODMax("fActorLODMax:LOD", 15.0f);
}   // namespace f4m_142bd0670

// @f4 0x142bd06b0
namespace f4m_142bd06b0 {
// src: PC_PDB_2019 0x142a8b420: fActorLODMin. One definition, two functions: its dynamic initializer 0x142a8b420 and its atexit
// destructor 0x142bd06b0.
SettingT<INISettingCollection> fActorLODMin("fActorLODMin:LOD", 5.0f);
}   // namespace f4m_142bd06b0

// @f4 0x142bd06f0
namespace f4m_142bd06f0 {
// src: PC_PDB_2019 0x142a8b4b0: fGamepadHeadingSensitivityMax. One definition, two functions: its dynamic initializer 0x142a8b4b0 and its atexit
// destructor 0x142bd06f0.
SettingT<INISettingCollection> fGamepadHeadingSensitivityMax("fGamepadHeadingSensitivityMax:Controls", 1.5556f);
}   // namespace f4m_142bd06f0

// @f4 0x142bd0730
namespace f4m_142bd0730 {
// src: PC_PDB_2019 0x142a8b520: fGamepadHeadingSensitivityMin. One definition, two functions: its dynamic initializer 0x142a8b520 and its atexit
// destructor 0x142bd0730.
SettingT<INISettingCollection> fGamepadHeadingSensitivityMin("fGamepadHeadingSensitivityMin:Controls", 0.4445f);
}   // namespace f4m_142bd0730

// @f4 0x142bd07b0
namespace f4m_142bd07b0 {
// src: PC_PDB_2019 0x142a8b600: fItemLODMax. One definition, two functions: its dynamic initializer 0x142a8b600 and its atexit
// destructor 0x142bd07b0.
SettingT<INISettingCollection> fItemLODMax("fItemLODMax:LOD", 10.0f);
}   // namespace f4m_142bd07b0

// @f4 0x142bd07f0
namespace f4m_142bd07f0 {
// src: PC_PDB_2019 0x142a8b670: fItemLODMin. One definition, two functions: its dynamic initializer 0x142a8b670 and its atexit
// destructor 0x142bd07f0.
SettingT<INISettingCollection> fItemLODMin("fItemLODMin:LOD", 1.5f);
}   // namespace f4m_142bd07f0

// @f4 0x142bd0830
namespace f4m_142bd0830 {
// src: PC_PDB_2019 0x142a8b6e0: fLightLODFadeMax. One definition, two functions: its dynamic initializer 0x142a8b6e0 and its atexit
// destructor 0x142bd0830.
SettingT<INISettingCollection> fLightLODFadeMax("fLightLODFadeMax:LOD", 3000.0f);
}   // namespace f4m_142bd0830

// @f4 0x142bd0870
namespace f4m_142bd0870 {
// src: PC_PDB_2019 0x142a8b750: fLightLODFadeMin. One definition, two functions: its dynamic initializer 0x142a8b750 and its atexit
// destructor 0x142bd0870.
SettingT<INISettingCollection> fLightLODFadeMin("fLightLODFadeMin:LOD", 0.0f);
}   // namespace f4m_142bd0870

// @f4 0x142bd08b0
namespace f4m_142bd08b0 {
// src: PC_PDB_2019 0x142a8b7e0: fMeshLODFadeScalarMax. One definition, two functions: its dynamic initializer 0x142a8b7e0 and its atexit
// destructor 0x142bd08b0.
SettingT<INISettingCollection> fMeshLODFadeScalarMax("fMeshLODFadeScalarMax:LOD", 3.0f);
}   // namespace f4m_142bd08b0

// @f4 0x142bd08f0
namespace f4m_142bd08f0 {
// src: PC_PDB_2019 0x142a8b850: fMeshLODFadeScalarMin. One definition, two functions: its dynamic initializer 0x142a8b850 and its atexit
// destructor 0x142bd08f0.
SettingT<INISettingCollection> fMeshLODFadeScalarMin("fMeshLODFadeScalarMin:LOD", 1.0f);
}   // namespace f4m_142bd08f0

// @f4 0x142bd0930
namespace f4m_142bd0930 {
// src: PC_PDB_2019 0x142a8b8c0: fMouseHeadingSensitivityMax. One definition, two functions: its dynamic initializer 0x142a8b8c0 and its atexit
// destructor 0x142bd0930.
SettingT<INISettingCollection> fMouseHeadingSensitivityMax("fMouseHeadingSensitivityMax:Controls", 0.06f);
}   // namespace f4m_142bd0930

// @f4 0x142bd0970
namespace f4m_142bd0970 {
// src: PC_PDB_2019 0x142a8b930: fMouseHeadingSensitivityMin. One definition, two functions: its dynamic initializer 0x142a8b930 and its atexit
// destructor 0x142bd0970.
SettingT<INISettingCollection> fMouseHeadingSensitivityMin("fMouseHeadingSensitivityMin:Controls", 0.01f);
}   // namespace f4m_142bd0970

// @f4 0x142bd09b0
namespace f4m_142bd09b0 {
// src: PC_PDB_2019 0x142a8b9a0: fObjectLODMax. One definition, two functions: its dynamic initializer 0x142a8b9a0 and its atexit
// destructor 0x142bd09b0.
SettingT<INISettingCollection> fObjectLODMax("fObjectLODMax:LOD", 30.0f);
}   // namespace f4m_142bd09b0

// @f4 0x142bd09f0
namespace f4m_142bd09f0 {
// src: PC_PDB_2019 0x142a8ba10: fObjectLODMin. One definition, two functions: its dynamic initializer 0x142a8ba10 and its atexit
// destructor 0x142bd09f0.
SettingT<INISettingCollection> fObjectLODMin("fObjectLODMin:LOD", 5.0f);
}   // namespace f4m_142bd09f0

// @f4 0x142bd0a30
namespace f4m_142bd0a30 {
// src: PC_PDB_2019 0x142a8bac0: fSpecularLODFadeMax. One definition, two functions: its dynamic initializer 0x142a8bac0 and its atexit
// destructor 0x142bd0a30.
SettingT<INISettingCollection> fSpecularLODFadeMax("fSpecularLODFadeMax:LOD", 0.2f);
}   // namespace f4m_142bd0a30

// @f4 0x142bd0a70
namespace f4m_142bd0a70 {
// src: PC_PDB_2019 0x142a8bb30: fSpecularLODFadeMin. One definition, two functions: its dynamic initializer 0x142a8bb30 and its atexit
// destructor 0x142bd0a70.
SettingT<INISettingCollection> fSpecularLODFadeMin("fSpecularLODFadeMin:LOD", 0.0f);
}   // namespace f4m_142bd0a70

// @f4 0x142bd0ca0
namespace f4m_142bd0ca0 {
// src: PC_PDB_2019 0x142a8bf50: bLoadVideoAsync. One definition, two functions: its dynamic initializer 0x142a8bf50 and its atexit
// destructor 0x142bd0ca0.
SettingT<INISettingCollection> bLoadVideoAsync("bInstallMenuLoadVideoAsync:General", false);
}   // namespace f4m_142bd0ca0

// @f4 0x142bd0ce0
namespace f4m_142bd0ce0 {
// src: PC_PDB_2019 0x142a8bff0: sStreamInstallVideoPlayList. One definition, two functions: its dynamic initializer 0x142a8bff0 and its atexit
// destructor 0x142bd0ce0.
SettingT<INISettingCollection> sStreamInstallVideoPlayList("sStreamInstallVideoPlayList:General", "STRENGTH.bk2;PERCEPTION.bk2;ENDURANCE.bk2;CHARISMA.bk2;INTELLIGENCE.bk2;AGILITY.bk2;LUCK.bk2");
}   // namespace f4m_142bd0ce0

// @f4 0x142bd0d20
namespace f4m_142bd0d20 {
// src: PC_PDB_2019 0x142a8c050: uPlayVideoDelay. One definition, two functions: its dynamic initializer 0x142a8c050 and its atexit
// destructor 0x142bd0d20.
SettingT<INISettingCollection> uPlayVideoDelay("uInstallMenuPlayVideoDelay:General", 30u);
}   // namespace f4m_142bd0d20
