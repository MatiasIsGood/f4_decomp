// src/f4staging/f4blk_142a80000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8a180
namespace f4m_142a8a180 {
// src: PC_PDB_2019 0x142a8a180: fPrompt_DurationSecs. One definition, two functions: its dynamic initializer 0x142a8a180 and its atexit
// destructor 0x142bcfc40.
SettingT<INISettingCollection> fPrompt_DurationSecs("fPrompt_DurationSecs:Interface", 20.0f);
}   // namespace f4m_142a8a180

// @f4 0x142a8a1f0
namespace f4m_142a8a1f0 {
// src: PC_PDB_2019 0x142a8a1f0: fPrompt_HoldDownSecs. One definition, two functions: its dynamic initializer 0x142a8a1f0 and its atexit
// destructor 0x142bcfc80.
SettingT<INISettingCollection> fPrompt_HoldDownSecs("fPrompt_HoldDownSecs:Interface", 0.3f);
}   // namespace f4m_142a8a1f0

// @f4 0x142a8ac20
namespace f4m_142a8ac20 {
// src: PC_PDB_2019 0x142a8ac20: sMenuCancelSoundFile. One definition, two functions: its dynamic initializer 0x142a8ac20 and its atexit
// destructor 0x142bd0140.
SettingT<INISettingCollection> sMenuCancelSoundFile("sMenuCancelSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_Cancel.wav");
}   // namespace f4m_142a8ac20

// @f4 0x142a8ac80
namespace f4m_142a8ac80 {
// src: PC_PDB_2019 0x142a8ac80: sMenuFocusSoundFile. One definition, two functions: its dynamic initializer 0x142a8ac80 and its atexit
// destructor 0x142bd0180.
SettingT<INISettingCollection> sMenuFocusSoundFile("sMenuFocusSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_Focus.wav");
}   // namespace f4m_142a8ac80

// @f4 0x142a8ace0
namespace f4m_142a8ace0 {
// src: PC_PDB_2019 0x142a8ace0: sMenuOKSoundFile. One definition, two functions: its dynamic initializer 0x142a8ace0 and its atexit
// destructor 0x142bd01c0.
SettingT<INISettingCollection> sMenuOKSoundFile("sMenuOKSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_OK.wav");
}   // namespace f4m_142a8ace0

// @f4 0x142a8ad40
namespace f4m_142a8ad40 {
// src: PC_PDB_2019 0x142a8ad40: uMenuPreESMAttenmB. One definition, two functions: its dynamic initializer 0x142a8ad40 and its atexit
// destructor 0x142bd0200.
SettingT<INISettingCollection> uMenuPreESMAttenmB("uMenuPreESMAttenmB:General", 1000u);
}   // namespace f4m_142a8ad40

// @f4 0x142a8ada0
namespace f4m_142a8ada0 {
// src: PC_PDB_2019 0x142a8ada0: uScreenshotFastDelayTimer. One definition, two functions: its dynamic initializer 0x142a8ada0 and its atexit
// destructor 0x142bd0240.
SettingT<INISettingCollection> uScreenshotFastDelayTimer("uScreenshotFastDelayTimer:General", 200u);
}   // namespace f4m_142a8ada0

// @f4 0x142a8ae00
namespace f4m_142a8ae00 {
// src: PC_PDB_2019 0x142a8ae00: uScreenshotSlowDelayTimer. One definition, two functions: its dynamic initializer 0x142a8ae00 and its atexit
// destructor 0x142bd0280.
SettingT<INISettingCollection> uScreenshotSlowDelayTimer("uScreenshotSlowDelayTimer:General", 5000u);
}   // namespace f4m_142a8ae00
