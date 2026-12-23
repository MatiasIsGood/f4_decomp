// src/f4staging/f4blk_142bf0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bf4010
namespace f4m_142bf4010 {
// src: PC_PDB_2019 0x142accd70: uLoadingModel_DelayBeforeAutoSpin. One definition, two functions: its dynamic initializer 0x142accd70 and its atexit
// destructor 0x142bf4010.
SettingT<INISettingCollection> uLoadingModel_DelayBeforeAutoSpin("uLoadingModel_DelayBeforeAutoSpin:Interface", 1000u);
}   // namespace f4m_142bf4010

// @f4 0x142bf4050
namespace f4m_142bf4050 {
// src: PC_PDB_2019 0x142accdd0: uLoadingModel_DelayBeforeSoundLoopEnds. One definition, two functions: its dynamic initializer 0x142accdd0 and its atexit
// destructor 0x142bf4050.
SettingT<INISettingCollection> uLoadingModel_DelayBeforeSoundLoopEnds("uLoadingModel_DelayBeforeSoundLoopEnds:Interface", 100u);
}   // namespace f4m_142bf4050

// @f4 0x142bf4240
namespace f4m_142bf4240 {
// src: PC_PDB_2019 0x142accff0: fLockCenterOffset. One definition, two functions: its dynamic initializer 0x142accff0 and its atexit
// destructor 0x142bf4240.
SettingT<INISettingCollection> fLockCenterOffset("fLockCenterOffset:Interface", 1.3f);
}   // namespace f4m_142bf4240

// @f4 0x142bf4280
namespace f4m_142bf4280 {
// src: PC_PDB_2019 0x142acd060: fLockMaxAngle. One definition, two functions: its dynamic initializer 0x142acd060 and its atexit
// destructor 0x142bf4280.
SettingT<INISettingCollection> fLockMaxAngle("fLockMaxAngle:Interface", 90.0f);
}   // namespace f4m_142bf4280

// @f4 0x142bf42c0
namespace f4m_142bf42c0 {
// src: PC_PDB_2019 0x142acd0d0: fLockPositionX. One definition, two functions: its dynamic initializer 0x142acd0d0 and its atexit
// destructor 0x142bf42c0.
SettingT<INISettingCollection> fLockPositionX("fLockPositionX:Interface", 0.0f);
}   // namespace f4m_142bf42c0

// @f4 0x142bf4300
namespace f4m_142bf4300 {
// src: PC_PDB_2019 0x142acd140: fLockPositionY. One definition, two functions: its dynamic initializer 0x142acd140 and its atexit
// destructor 0x142bf4300.
SettingT<INISettingCollection> fLockPositionY("fLockPositionY:Interface", -10.0f);
}   // namespace f4m_142bf4300

// @f4 0x142bf4340
namespace f4m_142bf4340 {
// src: PC_PDB_2019 0x142acd1b0: fLockPositionYWide. One definition, two functions: its dynamic initializer 0x142acd1b0 and its atexit
// destructor 0x142bf4340.
SettingT<INISettingCollection> fLockPositionYWide("fLockPositionYWide:Interface", 70.0f);
}   // namespace f4m_142bf4340

// @f4 0x142bf4380
namespace f4m_142bf4380 {
// src: PC_PDB_2019 0x142acd220: fLockPositionZ. One definition, two functions: its dynamic initializer 0x142acd220 and its atexit
// destructor 0x142bf4380.
SettingT<INISettingCollection> fLockPositionZ("fLockPositionZ:Interface", 1.0f);
}   // namespace f4m_142bf4380

// @f4 0x142bf43c0
namespace f4m_142bf43c0 {
// src: PC_PDB_2019 0x142acd290: fLockRotCenterOffsetX. One definition, two functions: its dynamic initializer 0x142acd290 and its atexit
// destructor 0x142bf43c0.
SettingT<INISettingCollection> fLockRotCenterOffsetX("fLockRotCenterOffsetX:Interface", -0.2f);
}   // namespace f4m_142bf43c0

// @f4 0x142bf4400
namespace f4m_142bf4400 {
// src: PC_PDB_2019 0x142acd300: fLockRotCenterOffsetZ. One definition, two functions: its dynamic initializer 0x142acd300 and its atexit
// destructor 0x142bf4400.
SettingT<INISettingCollection> fLockRotCenterOffsetZ("fLockRotCenterOffsetZ:Interface", 1.4f);
}   // namespace f4m_142bf4400

// @f4 0x142bf4440
namespace f4m_142bf4440 {
// src: PC_PDB_2019 0x142acd370: fLockRotationSpeed. One definition, two functions: its dynamic initializer 0x142acd370 and its atexit
// destructor 0x142bf4440.
SettingT<INISettingCollection> fLockRotationSpeed("fLockRotationSpeed:Interface", 80.0f);
}   // namespace f4m_142bf4440

// @f4 0x142bf4480
namespace f4m_142bf4480 {
// src: PC_PDB_2019 0x142acd3e0: fLockpickMenuLightDiffuseX. One definition, two functions: its dynamic initializer 0x142acd3e0 and its atexit
// destructor 0x142bf4480.
SettingT<INISettingCollection> fLockpickMenuLightDiffuseX("fLockpickMenuLightDiffuseX:Interface", 0.95f);
}   // namespace f4m_142bf4480

// @f4 0x142bf44c0
namespace f4m_142bf44c0 {
// src: PC_PDB_2019 0x142acd450: fLockpickMenuLightDiffuseY. One definition, two functions: its dynamic initializer 0x142acd450 and its atexit
// destructor 0x142bf44c0.
SettingT<INISettingCollection> fLockpickMenuLightDiffuseY("fLockpickMenuLightDiffuseY:Interface", 0.984f);
}   // namespace f4m_142bf44c0

// @f4 0x142bf4500
namespace f4m_142bf4500 {
// src: PC_PDB_2019 0x142acd4c0: fLockpickMenuLightDiffuseZ. One definition, two functions: its dynamic initializer 0x142acd4c0 and its atexit
// destructor 0x142bf4500.
SettingT<INISettingCollection> fLockpickMenuLightDiffuseZ("fLockpickMenuLightDiffuseZ:Interface", 0.9f);
}   // namespace f4m_142bf4500

// @f4 0x142bf4540
namespace f4m_142bf4540 {
// src: PC_PDB_2019 0x142acd530: fLockpickMenuLightPosX. One definition, two functions: its dynamic initializer 0x142acd530 and its atexit
// destructor 0x142bf4540.
SettingT<INISettingCollection> fLockpickMenuLightPosX("fLockpickMenuLightPosX:Interface", 30.0f);
}   // namespace f4m_142bf4540

// @f4 0x142bf4580
namespace f4m_142bf4580 {
// src: PC_PDB_2019 0x142acd5a0: fLockpickMenuLightPosY. One definition, two functions: its dynamic initializer 0x142acd5a0 and its atexit
// destructor 0x142bf4580.
SettingT<INISettingCollection> fLockpickMenuLightPosY("fLockpickMenuLightPosY:Interface", -25.0f);
}   // namespace f4m_142bf4580

// @f4 0x142bf45c0
namespace f4m_142bf45c0 {
// src: PC_PDB_2019 0x142acd610: fLockpickMenuLightPosZ. One definition, two functions: its dynamic initializer 0x142acd610 and its atexit
// destructor 0x142bf45c0.
SettingT<INISettingCollection> fLockpickMenuLightPosZ("fLockpickMenuLightPosZ:Interface", 100.0f);
}   // namespace f4m_142bf45c0

// @f4 0x142bf4600
namespace f4m_142bf4600 {
// src: PC_PDB_2019 0x142acd680: fLockpickMenuLightRadius. One definition, two functions: its dynamic initializer 0x142acd680 and its atexit
// destructor 0x142bf4600.
SettingT<INISettingCollection> fLockpickMenuLightRadius("fLockpickMenuLightRadius:Interface", 480.0f);
}   // namespace f4m_142bf4600

// @f4 0x142bf4680
namespace f4m_142bf4680 {
// src: PC_PDB_2019 0x142acd780: fPickMaxAngle. One definition, two functions: its dynamic initializer 0x142acd780 and its atexit
// destructor 0x142bf4680.
SettingT<GameSettingCollection> fPickMaxAngle("fPickMaxAngle", 90.0f);
}   // namespace f4m_142bf4680

// @f4 0x142bf46c0
namespace f4m_142bf46c0 {
// src: PC_PDB_2019 0x142acd7f0: fPickMouseRotationSpeed. One definition, two functions: its dynamic initializer 0x142acd7f0 and its atexit
// destructor 0x142bf46c0.
SettingT<INISettingCollection> fPickMouseRotationSpeed("fPickMouseRotationSpeed:Interface", 15.0f);
}   // namespace f4m_142bf46c0

// @f4 0x142bf4700
namespace f4m_142bf4700 {
// src: PC_PDB_2019 0x142acd860: fPickRotationSpeed. One definition, two functions: its dynamic initializer 0x142acd860 and its atexit
// destructor 0x142bf4700.
SettingT<INISettingCollection> fPickRotationSpeed("fPickRotationSpeed:Interface", 400.0f);
}   // namespace f4m_142bf4700

// @f4 0x142bf4740
namespace f4m_142bf4740 {
// src: PC_PDB_2019 0x142acd910: fUnlockDoorDelay. One definition, two functions: its dynamic initializer 0x142acd910 and its atexit
// destructor 0x142bf4740.
SettingT<INISettingCollection> fUnlockDoorDelay("fUnlockDoorDelay:Interface", 1.5f);
}   // namespace f4m_142bf4740

// @f4 0x142bf4a10
namespace f4m_142bf4a10 {
// src: PC_PDB_2019 0x142acdd60: bAutoSkipMainMenuLogin. One definition, two functions: its dynamic initializer 0x142acdd60 and its atexit
// destructor 0x142bf4a10.
SettingT<INISettingCollection> bAutoSkipMainMenuLogin("bAutoSkipMainMenuLogin:Bethesda.net", true);
}   // namespace f4m_142bf4a10

// @f4 0x142bf4a50
namespace f4m_142bf4a50 {
// src: PC_PDB_2019 0x142acddc0: bPlayMainMenuMusic. One definition, two functions: its dynamic initializer 0x142acddc0 and its atexit
// destructor 0x142bf4a50.
SettingT<INISettingCollection> bPlayMainMenuMusic("bPlayMainMenuMusic:General", true);
}   // namespace f4m_142bf4a50

// @f4 0x142bf4a90
namespace f4m_142bf4a90 {
// src: PC_PDB_2019 0x142acde20: bShowCrewOnMainMenu. One definition, two functions: its dynamic initializer 0x142acde20 and its atexit
// destructor 0x142bf4a90.
SettingT<INISettingCollection> bShowCrewOnMainMenu("bShowCrewOnMainMenu", true);
}   // namespace f4m_142bf4a90

// @f4 0x142bf4ad0
namespace f4m_142bf4ad0 {
// src: PC_PDB_2019 0x142acde80: bTEMPEnableMainMenuBink. One definition, two functions: its dynamic initializer 0x142acde80 and its atexit
// destructor 0x142bf4ad0.
SettingT<INISettingCollection> bTEMPEnableMainMenuBink("bEnableMainMenuBink:General", true);
}   // namespace f4m_142bf4ad0

// @f4 0x142bf4b10
namespace f4m_142bf4b10 {
// src: PC_PDB_2019 0x142acdfa0: sBNetDeveloperEmail. One definition, two functions: its dynamic initializer 0x142acdfa0 and its atexit
// destructor 0x142bf4b10.
SettingT<INISettingCollection> sBNetDeveloperEmail("sDeveloperEmail:Bethesda.net", "");
}   // namespace f4m_142bf4b10

// @f4 0x142bf4b50
namespace f4m_142bf4b50 {
// src: PC_PDB_2019 0x142ace000: sCharGenQuest_G. One definition, two functions: its dynamic initializer 0x142ace000 and its atexit
// destructor 0x142bf4b50.
SettingT<INISettingCollection> sCharGenQuest_G("sCharGenQuest:General", "0001ED86");
}   // namespace f4m_142bf4b50

// @f4 0x142bf4b90
namespace f4m_142bf4b90 {
// src: PC_PDB_2019 0x142ace060: sGamerIconTextureName. One definition, two functions: its dynamic initializer 0x142ace060 and its atexit
// destructor 0x142bf4b90.
SettingT<INISettingCollection> sGamerIconTextureName("sGamerIconTextureName:General", "BGSUserIcon");
}   // namespace f4m_142bf4b90

// @f4 0x142bf4bd0
namespace f4m_142bf4bd0 {
// src: PC_PDB_2019 0x142ace0c0: sMainMenuMusic. One definition, two functions: its dynamic initializer 0x142ace0c0 and its atexit
// destructor 0x142bf4bd0.
SettingT<INISettingCollection> sMainMenuMusic("sMainMenuMusic:General", "\\Data\\Music\\Special\\MUS_MainTheme.xwm");
}   // namespace f4m_142bf4bd0

// @f4 0x142bf4c10
namespace f4m_142bf4c10 {
// src: PC_PDB_2019 0x142ace120: sMenuNewGameSoundFile. One definition, two functions: its dynamic initializer 0x142ace120 and its atexit
// destructor 0x142bf4c10.
SettingT<INISettingCollection> sMenuNewGameSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_NewGame_01.wav");
}   // namespace f4m_142bf4c10

// @f4 0x142bf4c50
namespace f4m_142bf4c50 {
// src: PC_PDB_2019 0x142ace180: sMenuStartSoundFile. One definition, two functions: its dynamic initializer 0x142ace180 and its atexit
// destructor 0x142bf4c50.
SettingT<INISettingCollection> sMenuStartSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_01.wav");
}   // namespace f4m_142bf4c50

// @f4 0x142bf4e20
namespace f4m_142bf4e20 {
// src: PC_PDB_2019 0x142ace230: uMainMenuDelayBeforeAllowSkip. One definition, two functions: its dynamic initializer 0x142ace230 and its atexit
// destructor 0x142bf4e20.
SettingT<INISettingCollection> uMainMenuDelayBeforeAllowSkip("uMainMenuDelayBeforeAllowSkip:General", 5000u);
}   // namespace f4m_142bf4e20

// @f4 0x142bf4e60
namespace f4m_142bf4e60 {
// src: PC_PDB_2019 0x142ace290: uMainMenuMusicAttnmB. One definition, two functions: its dynamic initializer 0x142ace290 and its atexit
// destructor 0x142bf4e60.
SettingT<INISettingCollection> uMainMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 300u);
}   // namespace f4m_142bf4e60

// @f4 0x142bf4ea0
namespace f4m_142bf4ea0 {
// src: PC_PDB_2019 0x142ace2f0: uMainMenuMusicFadeTimeMS. One definition, two functions: its dynamic initializer 0x142ace2f0 and its atexit
// destructor 0x142bf4ea0.
SettingT<INISettingCollection> uMainMenuMusicFadeTimeMS("uMainMenuMusicFadeTimeMS:General", 1500u);
}   // namespace f4m_142bf4ea0

// @f4 0x142bf4ee0
namespace f4m_142bf4ee0 {
// src: PC_PDB_2019 0x142ace350: uModMenuMusicAttnmB. One definition, two functions: its dynamic initializer 0x142ace350 and its atexit
// destructor 0x142bf4ee0.
SettingT<INISettingCollection> uModMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 2000u);
}   // namespace f4m_142bf4ee0
