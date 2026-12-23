// src/f4staging/f4blk_142be0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142be01c0
namespace f4m_142be01c0 {
// src: PC_PDB_2019 0x142aa9930: fHorseControlsDampenTimeMultiplierS. One definition, two functions: its dynamic initializer 0x142aa9930 and its atexit
// destructor 0x142be01c0.
SettingT<INISettingCollection> fHorseControlsDampenTimeMultiplierS("fHorseControlsDampenTimeMultiplier:Controls", 10.0f);
}   // namespace f4m_142be01c0

// @f4 0x142be03c0
namespace f4m_142be03c0 {
// src: PC_PDB_2019 0x142aa9e20: bAllowFlyMountedLiveFastTravel. One definition, two functions: its dynamic initializer 0x142aa9e20 and its atexit
// destructor 0x142be03c0.
SettingT<INISettingCollection> bAllowFlyMountedLiveFastTravel("bAllowFlyMountedLiveFastTravel:GamePlay", true);
}   // namespace f4m_142be03c0

// @f4 0x142be0400
namespace f4m_142be0400 {
// src: PC_PDB_2019 0x142aa9e80: bAllowHavokGrabTheLiving. One definition, two functions: its dynamic initializer 0x142aa9e80 and its atexit
// destructor 0x142be0400.
SettingT<INISettingCollection> bAllowHavokGrabTheLiving("bAllowHavokGrabTheLiving:GamePlay", false);
}   // namespace f4m_142be0400

// @f4 0x142be0440
namespace f4m_142be0440 {
// src: PC_PDB_2019 0x142aa9ee0: bDampenFirstPlayerControlsSC. One definition, two functions: its dynamic initializer 0x142aa9ee0 and its atexit
// destructor 0x142be0440.
SettingT<INISettingCollection> bDampenFirstPlayerControlsSC("bDampenFirstPlayerControls:Controls", true);
}   // namespace f4m_142be0440

// @f4 0x142be0480
namespace f4m_142be0480 {
// src: PC_PDB_2019 0x142aa9f40: bDampenThirdPlayerControlsSC. One definition, two functions: its dynamic initializer 0x142aa9f40 and its atexit
// destructor 0x142be0480.
SettingT<INISettingCollection> bDampenThirdPlayerControlsSC("bDampenThirdPlayerControls:Controls", true);
}   // namespace f4m_142be0480

// @f4 0x142be0500
namespace f4m_142be0500 {
// src: PC_PDB_2019 0x142aaa000: bDialogueCameraEnable. One definition, two functions: its dynamic initializer 0x142aaa000 and its atexit
// destructor 0x142be0500.
SettingT<INIPrefSettingCollection> bDialogueCameraEnable("bDialogueCameraEnable:Interface", true);
}   // namespace f4m_142be0500

// @f4 0x142be0540
namespace f4m_142be0540 {
// src: PC_PDB_2019 0x142aaa060: bDisablePlayerCollision. One definition, two functions: its dynamic initializer 0x142aaa060 and its atexit
// destructor 0x142be0540.
SettingT<INISettingCollection> bDisablePlayerCollision("bDisablePlayerCollision:HAVOK", false);
}   // namespace f4m_142be0540

// @f4 0x142be0580
namespace f4m_142be0580 {
// src: PC_PDB_2019 0x142aaa0c0: bDisplayAutoLockpickHackingOdds. One definition, two functions: its dynamic initializer 0x142aaa0c0 and its atexit
// destructor 0x142be0580.
SettingT<INISettingCollection> bDisplayAutoLockpickHackingOdds("bDisplayAutoLockpickHackingOdds:Debug", true);
}   // namespace f4m_142be0580

// @f4 0x142be05c0
namespace f4m_142be05c0 {
// src: PC_PDB_2019 0x142aaa120: bEnableBorderRegion. One definition, two functions: its dynamic initializer 0x142aaa120 and its atexit
// destructor 0x142be05c0.
SettingT<INISettingCollection> bEnableBorderRegion("bBorderRegionsEnabled:General", true);
}   // namespace f4m_142be05c0

// @f4 0x142be0600
namespace f4m_142be0600 {
// src: PC_PDB_2019 0x142aaa180: bEssentialTakeNoDamage. One definition, two functions: its dynamic initializer 0x142aaa180 and its atexit
// destructor 0x142be0600.
SettingT<INISettingCollection> bEssentialTakeNoDamage("bEssentialTakeNoDamage:GamePlay", true);
}   // namespace f4m_142be0600

// @f4 0x142be0640
namespace f4m_142be0640 {
// src: PC_PDB_2019 0x142aaa1e0: bHealthBarShowing. One definition, two functions: its dynamic initializer 0x142aaa1e0 and its atexit
// destructor 0x142be0640.
SettingT<INISettingCollection> bHealthBarShowing("bHealthBarShowing:GamePlay", false);
}   // namespace f4m_142be0640

// @f4 0x142be0680
namespace f4m_142be0680 {
// src: PC_PDB_2019 0x142aaa240: bInstantLevelUp. One definition, two functions: its dynamic initializer 0x142aaa240 and its atexit
// destructor 0x142be0680.
SettingT<INISettingCollection> bInstantLevelUp("bInstantLevelUp:GamePlay", false);
}   // namespace f4m_142be0680

// @f4 0x142be0700
namespace f4m_142be0700 {
// src: PC_PDB_2019 0x142aaa300: bPipboyEffectColorOnLight. One definition, two functions: its dynamic initializer 0x142aaa300 and its atexit
// destructor 0x142be0700.
SettingT<INISettingCollection> bPipboyEffectColorOnLight("bPipboyEffectColorOnLight:Pipboy", true);
}   // namespace f4m_142be0700

// @f4 0x142be07c0
namespace f4m_142be07c0 {
// src: PC_PDB_2019 0x142aaa420: bPlayerGraphFeedback. One definition, two functions: its dynamic initializer 0x142aaa420 and its atexit
// destructor 0x142be07c0.
SettingT<INISettingCollection> bPlayerGraphFeedback("bPlayerGraphFeedback:Controls", false);
}   // namespace f4m_142be07c0

// @f4 0x142be0800
namespace f4m_142be0800 {
// src: PC_PDB_2019 0x142aaa480: bPreloadLinkedAreas. One definition, two functions: its dynamic initializer 0x142aaa480 and its atexit
// destructor 0x142be0800.
SettingT<INISettingCollection> bPreloadLinkedAreas("bPreloadLinkedAreas:General", false);
}   // namespace f4m_142be0800

// @f4 0x142be0840
namespace f4m_142be0840 {
// src: PC_PDB_2019 0x142aaa4e0: bStroud. One definition, two functions: its dynamic initializer 0x142aaa4e0 and its atexit
// destructor 0x142be0840.
SettingT<INISettingCollection> bStroud("bStroud:Gameplay", true);
}   // namespace f4m_142be0840

// @f4 0x142be0880
namespace f4m_142be0880 {
// src: PC_PDB_2019 0x142aaa540: bTrackProgress. One definition, two functions: its dynamic initializer 0x142aaa540 and its atexit
// destructor 0x142be0880.
SettingT<INISettingCollection> bTrackProgress("bTrackProgress:GamePlay", false);
}   // namespace f4m_142be0880

// @f4 0x142be08c0
namespace f4m_142be08c0 {
// src: PC_PDB_2019 0x142aaa5a0: bUseCyclicControlInFirstPersonSC. One definition, two functions: its dynamic initializer 0x142aaa5a0 and its atexit
// destructor 0x142be08c0.
SettingT<INISettingCollection> bUseCyclicControlInFirstPersonSC("bUseCyclicControlInFirstPerson:Controls", false);
}   // namespace f4m_142be08c0

// @f4 0x142be0900
namespace f4m_142be0900 {
// src: PC_PDB_2019 0x142aaa600: bValidateTravelCommand. One definition, two functions: its dynamic initializer 0x142aaa600 and its atexit
// destructor 0x142be0900.
SettingT<INISettingCollection> bValidateTravelCommand("bValidateTravelCommand:Pathing", true);
}   // namespace f4m_142be0900
