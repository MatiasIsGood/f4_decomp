// src/f4staging/f4blk_142aa0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aab6f0
namespace f4m_142aab6f0 {
// src: PC_PDB_2019 0x142aab6f0: fPlayerVelocitySampleTime. One definition, two functions: its dynamic initializer 0x142aab6f0 and its atexit
// destructor 0x142be3620.
SettingT<GameSettingCollection> fPlayerVelocitySampleTime("fPlayerVelocitySampleTime", 1.0f);
}   // namespace f4m_142aab6f0

// @f4 0x142aaba50
namespace f4m_142aaba50 {
// src: PC_PDB_2019 0x142aaba50: iDifficultySetting_G. One definition, two functions: its dynamic initializer 0x142aaba50 and its atexit
// destructor 0x142be3840.
SettingT<INIPrefSettingCollection> iDifficultySetting_G("iDifficulty:GamePlay", 2);
}   // namespace f4m_142aaba50

// @f4 0x142aabab0
namespace f4m_142aabab0 {
// src: PC_PDB_2019 0x142aabab0: iMaxQuestObjectives. One definition, two functions: its dynamic initializer 0x142aabab0 and its atexit
// destructor 0x142be3880.
SettingT<INISettingCollection> iMaxQuestObjectives("iMaxQuestObjectives", 3000);
}   // namespace f4m_142aabab0

// @f4 0x142aabb10
namespace f4m_142aabb10 {
// src: PC_PDB_2019 0x142aabb10: iPlayerCharacterImagespaceModifierAnimCount. One definition, two functions: its dynamic initializer 0x142aabb10 and its atexit
// destructor 0x142be38c0.
SettingT<INISettingCollection> iPlayerCharacterImagespaceModifierAnimCount("iPlayerCharacterImagespaceModifierAnimCount:Animation", 2);
}   // namespace f4m_142aabb10

// @f4 0x142aabb70
namespace f4m_142aabb70 {
// src: PC_PDB_2019 0x142aabb70: iTerminalLockoutTime. One definition, two functions: its dynamic initializer 0x142aabb70 and its atexit
// destructor 0x142be3900.
SettingT<INISettingCollection> iTerminalLockoutTime("iTerminalLockoutTime:Gameplay", 10);
}   // namespace f4m_142aabb70

// @f4 0x142aabbd0
namespace f4m_142aabbd0 {
// src: PC_PDB_2019 0x142aabbd0: sTrackProgressPath. One definition, two functions: its dynamic initializer 0x142aabbd0 and its atexit
// destructor 0x142be3940.
SettingT<INISettingCollection> sTrackProgressPath("sTrackProgressPath:GamePlay", "\\\\bgs\\Fallout\\LevelData\\");
}   // namespace f4m_142aabbd0

// @f4 0x142aabc80
namespace f4m_142aabc80 {
// src: PC_PDB_2019 0x142aabc80: strPipboyScreenGlowEffect. One definition, two functions: its dynamic initializer 0x142aabc80 and its atexit
// destructor 0x142be39f0.
SettingT<INISettingCollection> strPipboyScreenGlowEffect("strPipboyScreenGlowEffect:GamePlay", "ScreenGlowEffect01");
}   // namespace f4m_142aabc80

// @f4 0x142aabec0
namespace f4m_142aabec0 {
// src: PC_PDB_2019 0x142aabec0: bIronSightsZoomEnable. One definition, two functions: its dynamic initializer 0x142aabec0 and its atexit
// destructor 0x142be3b00.
SettingT<INISettingCollection> bIronSightsZoomEnable("bIronSightsZoomEnable:Combat", true);
}   // namespace f4m_142aabec0

// @f4 0x142aabf20
namespace f4m_142aabf20 {
// src: PC_PDB_2019 0x142aabf20: bShowGunTarget. One definition, two functions: its dynamic initializer 0x142aabf20 and its atexit
// destructor 0x142be3b40.
SettingT<INISettingCollection> bShowGunTarget("bShowGunTarget:General", false);
}   // namespace f4m_142aabf20
