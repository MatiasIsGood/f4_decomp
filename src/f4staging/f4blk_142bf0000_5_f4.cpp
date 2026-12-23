// src/f4staging/f4blk_142bf0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bf5090
namespace f4m_142bf5090 {
// src: PC_PDB_2019 0x142ace570: fFavoritesGamepadDelay. One definition, two functions: its dynamic initializer 0x142ace570 and its atexit
// destructor 0x142bf5090.
SettingT<INISettingCollection> fFavoritesGamepadDelay("fFavoritesGamepadDelay:Controls", 0.3f);
}   // namespace f4m_142bf5090

// @f4 0x142bf50d0
namespace f4m_142bf50d0 {
// src: PC_PDB_2019 0x142ace5e0: fKeyboardRepeatDelay_G. One definition, two functions: its dynamic initializer 0x142ace5e0 and its atexit
// destructor 0x142bf50d0.
SettingT<INISettingCollection> fKeyboardRepeatDelay_G("fKeyboardRepeatDelay:Controls", 0.3f);
}   // namespace f4m_142bf50d0

// @f4 0x142bf5110
namespace f4m_142bf5110 {
// src: PC_PDB_2019 0x142ace650: fKeyboardRepeatRate_G. One definition, two functions: its dynamic initializer 0x142ace650 and its atexit
// destructor 0x142bf5110.
SettingT<INISettingCollection> fKeyboardRepeatRate_G("fKeyboardRepeatRate:Controls", 0.05f);
}   // namespace f4m_142bf5110

// @f4 0x142bf5150
namespace f4m_142bf5150 {
// src: PC_PDB_2019 0x142ace700: fPermitPipboyInvocationTimer. One definition, two functions: its dynamic initializer 0x142ace700 and its atexit
// destructor 0x142bf5150.
SettingT<INISettingCollection> fPermitPipboyInvocationTimer("fPipboyZoomDelay:Controls", 0.18f);
}   // namespace f4m_142bf5150

// @f4 0x142bf5190
namespace f4m_142bf5190 {
// src: PC_PDB_2019 0x142ace770: fPipboyLightDelay. One definition, two functions: its dynamic initializer 0x142ace770 and its atexit
// destructor 0x142bf5190.
SettingT<INISettingCollection> fPipboyLightDelay("fPipboyLightDelay:Controls", 0.3f);
}   // namespace f4m_142bf5190

// @f4 0x142bf5500
namespace f4m_142bf5500 {
// src: PC_PDB_2019 0x142acee70: iDefaultWaitHours. One definition, two functions: its dynamic initializer 0x142acee70 and its atexit
// destructor 0x142bf5500.
SettingT<INISettingCollection> iDefaultWaitHours("iDefaultWaitHours:Interface", 1);
}   // namespace f4m_142bf5500

// @f4 0x142bf55e0
namespace f4m_142bf55e0 {
// src: PC_PDB_2019 0x142acf060: bDialogueSubtitles_G. One definition, two functions: its dynamic initializer 0x142acf060 and its atexit
// destructor 0x142bf55e0.
SettingT<INIPrefSettingCollection> bDialogueSubtitles_G("bDialogueSubtitles:Interface", false);
}   // namespace f4m_142bf55e0

// @f4 0x142bf5620
namespace f4m_142bf5620 {
// src: PC_PDB_2019 0x142acf0c0: bGeneralSubtitles_G. One definition, two functions: its dynamic initializer 0x142acf0c0 and its atexit
// destructor 0x142bf5620.
SettingT<INIPrefSettingCollection> bGeneralSubtitles_G("bGeneralSubtitles:Interface", false);
}   // namespace f4m_142bf5620

// @f4 0x142bf5660
namespace f4m_142bf5660 {
// src: PC_PDB_2019 0x142acf180: fMaxSubtitleDistance_G. One definition, two functions: its dynamic initializer 0x142acf180 and its atexit
// destructor 0x142bf5660.
SettingT<INISettingCollection> fMaxSubtitleDistance_G("fMaxSubtitleDistance:Interface", 1500.0f);
}   // namespace f4m_142bf5660

// @f4 0x142bf5780
namespace f4m_142bf5780 {
// src: PC_PDB_2019 0x142acf410: bShowTutorials. One definition, two functions: its dynamic initializer 0x142acf410 and its atexit
// destructor 0x142bf5780.
SettingT<INISettingCollection> bShowTutorials("bShowTutorials:Interface", true);
}   // namespace f4m_142bf5780

// @f4 0x142bf5bc0
namespace f4m_142bf5bc0 {
// src: PC_PDB_2019 0x142acfc00: fBackgroundScreenLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acfc00 and its atexit
// destructor 0x142bf5bc0.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorB("fBackgroundScreenLight2DiffuseColorB:Interface", 0.8f);
}   // namespace f4m_142bf5bc0

// @f4 0x142bf5c00
namespace f4m_142bf5c00 {
// src: PC_PDB_2019 0x142acfc70: fBackgroundScreenLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acfc70 and its atexit
// destructor 0x142bf5c00.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorG("fBackgroundScreenLight2DiffuseColorG:Interface", 0.81f);
}   // namespace f4m_142bf5c00

// @f4 0x142bf5c40
namespace f4m_142bf5c40 {
// src: PC_PDB_2019 0x142acfce0: fBackgroundScreenLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acfce0 and its atexit
// destructor 0x142bf5c40.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorR("fBackgroundScreenLight2DiffuseColorR:Interface", 0.7f);
}   // namespace f4m_142bf5c40

// @f4 0x142bf5c80
namespace f4m_142bf5c80 {
// src: PC_PDB_2019 0x142acfd50: fBackgroundScreenLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acfd50 and its atexit
// destructor 0x142bf5c80.
SettingT<INISettingCollection> fBackgroundScreenLight2DimmerValue("fBackgroundScreenLight2DimmerValue:Interface", 3.0f);
}   // namespace f4m_142bf5c80

// @f4 0x142bf5cc0
namespace f4m_142bf5cc0 {
// src: PC_PDB_2019 0x142acfdc0: fBackgroundScreenLight2Radius. One definition, two functions: its dynamic initializer 0x142acfdc0 and its atexit
// destructor 0x142bf5cc0.
SettingT<INISettingCollection> fBackgroundScreenLight2Radius("fBackgroundScreenLight2Radius:Interface", 1024.0f);
}   // namespace f4m_142bf5cc0

// @f4 0x142bf5d00
namespace f4m_142bf5d00 {
// src: PC_PDB_2019 0x142acfe30: fBackgroundScreenLight2X. One definition, two functions: its dynamic initializer 0x142acfe30 and its atexit
// destructor 0x142bf5d00.
SettingT<INISettingCollection> fBackgroundScreenLight2X("fBackgroundScreenLight2X:Interface", 160.0f);
}   // namespace f4m_142bf5d00

// @f4 0x142bf5d40
namespace f4m_142bf5d40 {
// src: PC_PDB_2019 0x142acfea0: fBackgroundScreenLight2Y. One definition, two functions: its dynamic initializer 0x142acfea0 and its atexit
// destructor 0x142bf5d40.
SettingT<INISettingCollection> fBackgroundScreenLight2Y("fBackgroundScreenLight2Y:Interface", 96.0f);
}   // namespace f4m_142bf5d40

// @f4 0x142bf5d80
namespace f4m_142bf5d80 {
// src: PC_PDB_2019 0x142acff10: fBackgroundScreenLight2Z. One definition, two functions: its dynamic initializer 0x142acff10 and its atexit
// destructor 0x142bf5d80.
SettingT<INISettingCollection> fBackgroundScreenLight2Z("fBackgroundScreenLight2Z:Interface", 160.0f);
}   // namespace f4m_142bf5d80

// @f4 0x142bf5dc0
namespace f4m_142bf5dc0 {
// src: PC_PDB_2019 0x142acff80: fBackgroundScreenLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acff80 and its atexit
// destructor 0x142bf5dc0.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorB("fBackgroundScreenLight3DiffuseColorB:Interface", 1.0f);
}   // namespace f4m_142bf5dc0

// @f4 0x142bf5e00
namespace f4m_142bf5e00 {
// src: PC_PDB_2019 0x142acfff0: fBackgroundScreenLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acfff0 and its atexit
// destructor 0x142bf5e00.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorG("fBackgroundScreenLight3DiffuseColorG:Interface", 1.0f);
}   // namespace f4m_142bf5e00

// @f4 0x142bf5e40
namespace f4m_142bf5e40 {
// src: PC_PDB_2019 0x142ad0060: fBackgroundScreenLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0060 and its atexit
// destructor 0x142bf5e40.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorR("fBackgroundScreenLight3DiffuseColorR:Interface", 1.0f);
}   // namespace f4m_142bf5e40

// @f4 0x142bf5e80
namespace f4m_142bf5e80 {
// src: PC_PDB_2019 0x142ad00d0: fBackgroundScreenLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142ad00d0 and its atexit
// destructor 0x142bf5e80.
SettingT<INISettingCollection> fBackgroundScreenLight3DimmerValue("fBackgroundScreenLight3DimmerValue:Interface", 0.1f);
}   // namespace f4m_142bf5e80

// @f4 0x142bf5ec0
namespace f4m_142bf5ec0 {
// src: PC_PDB_2019 0x142ad0140: fBackgroundScreenLight3Radius. One definition, two functions: its dynamic initializer 0x142ad0140 and its atexit
// destructor 0x142bf5ec0.
SettingT<INISettingCollection> fBackgroundScreenLight3Radius("fBackgroundScreenLight3Radius:Interface", 1024.0f);
}   // namespace f4m_142bf5ec0

// @f4 0x142bf5f00
namespace f4m_142bf5f00 {
// src: PC_PDB_2019 0x142ad01b0: fBackgroundScreenLight3X. One definition, two functions: its dynamic initializer 0x142ad01b0 and its atexit
// destructor 0x142bf5f00.
SettingT<INISettingCollection> fBackgroundScreenLight3X("fBackgroundScreenLight3X:Interface", 128.0f);
}   // namespace f4m_142bf5f00

// @f4 0x142bf5f40
namespace f4m_142bf5f40 {
// src: PC_PDB_2019 0x142ad0220: fBackgroundScreenLight3Y. One definition, two functions: its dynamic initializer 0x142ad0220 and its atexit
// destructor 0x142bf5f40.
SettingT<INISettingCollection> fBackgroundScreenLight3Y("fBackgroundScreenLight3Y:Interface", -160.0f);
}   // namespace f4m_142bf5f40

// @f4 0x142bf5f80
namespace f4m_142bf5f80 {
// src: PC_PDB_2019 0x142ad0290: fBackgroundScreenLight3Z. One definition, two functions: its dynamic initializer 0x142ad0290 and its atexit
// destructor 0x142bf5f80.
SettingT<INISettingCollection> fBackgroundScreenLight3Z("fBackgroundScreenLight3Z:Interface", -96.0f);
}   // namespace f4m_142bf5f80

// @f4 0x142bf5fc0
namespace f4m_142bf5fc0 {
// src: PC_PDB_2019 0x142ad0300: fBackgroundScreenLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0300 and its atexit
// destructor 0x142bf5fc0.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorB("fBackgroundScreenLightDiffuseColorB:Interface", 0.82f);
}   // namespace f4m_142bf5fc0
