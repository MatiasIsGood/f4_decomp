// src/f4staging/f4blk_142ac0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ace000
namespace f4m_142ace000 {
// src: PC_PDB_2019 0x142ace000: sCharGenQuest_G. One definition, two functions: its dynamic initializer 0x142ace000 and its atexit
// destructor 0x142bf4b50.
SettingT<INISettingCollection> sCharGenQuest_G("sCharGenQuest:General", "0001ED86");
}   // namespace f4m_142ace000

// @f4 0x142ace060
namespace f4m_142ace060 {
// src: PC_PDB_2019 0x142ace060: sGamerIconTextureName. One definition, two functions: its dynamic initializer 0x142ace060 and its atexit
// destructor 0x142bf4b90.
SettingT<INISettingCollection> sGamerIconTextureName("sGamerIconTextureName:General", "BGSUserIcon");
}   // namespace f4m_142ace060

// @f4 0x142ace0c0
namespace f4m_142ace0c0 {
// src: PC_PDB_2019 0x142ace0c0: sMainMenuMusic. One definition, two functions: its dynamic initializer 0x142ace0c0 and its atexit
// destructor 0x142bf4bd0.
SettingT<INISettingCollection> sMainMenuMusic("sMainMenuMusic:General", "\\Data\\Music\\Special\\MUS_MainTheme.xwm");
}   // namespace f4m_142ace0c0

// @f4 0x142ace120
namespace f4m_142ace120 {
// src: PC_PDB_2019 0x142ace120: sMenuNewGameSoundFile. One definition, two functions: its dynamic initializer 0x142ace120 and its atexit
// destructor 0x142bf4c10.
SettingT<INISettingCollection> sMenuNewGameSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_NewGame_01.wav");
}   // namespace f4m_142ace120

// @f4 0x142ace180
namespace f4m_142ace180 {
// src: PC_PDB_2019 0x142ace180: sMenuStartSoundFile. One definition, two functions: its dynamic initializer 0x142ace180 and its atexit
// destructor 0x142bf4c50.
SettingT<INISettingCollection> sMenuStartSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_01.wav");
}   // namespace f4m_142ace180

// @f4 0x142ace230
namespace f4m_142ace230 {
// src: PC_PDB_2019 0x142ace230: uMainMenuDelayBeforeAllowSkip. One definition, two functions: its dynamic initializer 0x142ace230 and its atexit
// destructor 0x142bf4e20.
SettingT<INISettingCollection> uMainMenuDelayBeforeAllowSkip("uMainMenuDelayBeforeAllowSkip:General", 5000u);
}   // namespace f4m_142ace230

// @f4 0x142ace290
namespace f4m_142ace290 {
// src: PC_PDB_2019 0x142ace290: uMainMenuMusicAttnmB. One definition, two functions: its dynamic initializer 0x142ace290 and its atexit
// destructor 0x142bf4e60.
SettingT<INISettingCollection> uMainMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 300u);
}   // namespace f4m_142ace290

// @f4 0x142ace2f0
namespace f4m_142ace2f0 {
// src: PC_PDB_2019 0x142ace2f0: uMainMenuMusicFadeTimeMS. One definition, two functions: its dynamic initializer 0x142ace2f0 and its atexit
// destructor 0x142bf4ea0.
SettingT<INISettingCollection> uMainMenuMusicFadeTimeMS("uMainMenuMusicFadeTimeMS:General", 1500u);
}   // namespace f4m_142ace2f0

// @f4 0x142ace350
namespace f4m_142ace350 {
// src: PC_PDB_2019 0x142ace350: uModMenuMusicAttnmB. One definition, two functions: its dynamic initializer 0x142ace350 and its atexit
// destructor 0x142bf4ee0.
SettingT<INISettingCollection> uModMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 2000u);
}   // namespace f4m_142ace350

// @f4 0x142acee70
namespace f4m_142acee70 {
// src: PC_PDB_2019 0x142acee70: iDefaultWaitHours. One definition, two functions: its dynamic initializer 0x142acee70 and its atexit
// destructor 0x142bf5500.
SettingT<INISettingCollection> iDefaultWaitHours("iDefaultWaitHours:Interface", 1);
}   // namespace f4m_142acee70
