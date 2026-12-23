// src/f4staging/f4blk_142aa0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aaa000
namespace f4m_142aaa000 {
// src: PC_PDB_2019 0x142aaa000: bDialogueCameraEnable. One definition, two functions: its dynamic initializer 0x142aaa000 and its atexit
// destructor 0x142be0500.
SettingT<INIPrefSettingCollection> bDialogueCameraEnable("bDialogueCameraEnable:Interface", true);
}   // namespace f4m_142aaa000

// @f4 0x142aaa060
namespace f4m_142aaa060 {
// src: PC_PDB_2019 0x142aaa060: bDisablePlayerCollision. One definition, two functions: its dynamic initializer 0x142aaa060 and its atexit
// destructor 0x142be0540.
SettingT<INISettingCollection> bDisablePlayerCollision("bDisablePlayerCollision:HAVOK", false);
}   // namespace f4m_142aaa060

// @f4 0x142aaa0c0
namespace f4m_142aaa0c0 {
// src: PC_PDB_2019 0x142aaa0c0: bDisplayAutoLockpickHackingOdds. One definition, two functions: its dynamic initializer 0x142aaa0c0 and its atexit
// destructor 0x142be0580.
SettingT<INISettingCollection> bDisplayAutoLockpickHackingOdds("bDisplayAutoLockpickHackingOdds:Debug", true);
}   // namespace f4m_142aaa0c0

// @f4 0x142aaa120
namespace f4m_142aaa120 {
// src: PC_PDB_2019 0x142aaa120: bEnableBorderRegion. One definition, two functions: its dynamic initializer 0x142aaa120 and its atexit
// destructor 0x142be05c0.
SettingT<INISettingCollection> bEnableBorderRegion("bBorderRegionsEnabled:General", true);
}   // namespace f4m_142aaa120

// @f4 0x142aaa180
namespace f4m_142aaa180 {
// src: PC_PDB_2019 0x142aaa180: bEssentialTakeNoDamage. One definition, two functions: its dynamic initializer 0x142aaa180 and its atexit
// destructor 0x142be0600.
SettingT<INISettingCollection> bEssentialTakeNoDamage("bEssentialTakeNoDamage:GamePlay", true);
}   // namespace f4m_142aaa180

// @f4 0x142aaa1e0
namespace f4m_142aaa1e0 {
// src: PC_PDB_2019 0x142aaa1e0: bHealthBarShowing. One definition, two functions: its dynamic initializer 0x142aaa1e0 and its atexit
// destructor 0x142be0640.
SettingT<INISettingCollection> bHealthBarShowing("bHealthBarShowing:GamePlay", false);
}   // namespace f4m_142aaa1e0

// @f4 0x142aaa240
namespace f4m_142aaa240 {
// src: PC_PDB_2019 0x142aaa240: bInstantLevelUp. One definition, two functions: its dynamic initializer 0x142aaa240 and its atexit
// destructor 0x142be0680.
SettingT<INISettingCollection> bInstantLevelUp("bInstantLevelUp:GamePlay", false);
}   // namespace f4m_142aaa240

// @f4 0x142aaa300
namespace f4m_142aaa300 {
// src: PC_PDB_2019 0x142aaa300: bPipboyEffectColorOnLight. One definition, two functions: its dynamic initializer 0x142aaa300 and its atexit
// destructor 0x142be0700.
SettingT<INISettingCollection> bPipboyEffectColorOnLight("bPipboyEffectColorOnLight:Pipboy", true);
}   // namespace f4m_142aaa300

// @f4 0x142aaa420
namespace f4m_142aaa420 {
// src: PC_PDB_2019 0x142aaa420: bPlayerGraphFeedback. One definition, two functions: its dynamic initializer 0x142aaa420 and its atexit
// destructor 0x142be07c0.
SettingT<INISettingCollection> bPlayerGraphFeedback("bPlayerGraphFeedback:Controls", false);
}   // namespace f4m_142aaa420

// @f4 0x142aaa480
namespace f4m_142aaa480 {
// src: PC_PDB_2019 0x142aaa480: bPreloadLinkedAreas. One definition, two functions: its dynamic initializer 0x142aaa480 and its atexit
// destructor 0x142be0800.
SettingT<INISettingCollection> bPreloadLinkedAreas("bPreloadLinkedAreas:General", false);
}   // namespace f4m_142aaa480

// @f4 0x142aaa4e0
namespace f4m_142aaa4e0 {
// src: PC_PDB_2019 0x142aaa4e0: bStroud. One definition, two functions: its dynamic initializer 0x142aaa4e0 and its atexit
// destructor 0x142be0840.
SettingT<INISettingCollection> bStroud("bStroud:Gameplay", true);
}   // namespace f4m_142aaa4e0

// @f4 0x142aaa540
namespace f4m_142aaa540 {
// src: PC_PDB_2019 0x142aaa540: bTrackProgress. One definition, two functions: its dynamic initializer 0x142aaa540 and its atexit
// destructor 0x142be0880.
SettingT<INISettingCollection> bTrackProgress("bTrackProgress:GamePlay", false);
}   // namespace f4m_142aaa540

// @f4 0x142aaa5a0
namespace f4m_142aaa5a0 {
// src: PC_PDB_2019 0x142aaa5a0: bUseCyclicControlInFirstPersonSC. One definition, two functions: its dynamic initializer 0x142aaa5a0 and its atexit
// destructor 0x142be08c0.
SettingT<INISettingCollection> bUseCyclicControlInFirstPersonSC("bUseCyclicControlInFirstPerson:Controls", false);
}   // namespace f4m_142aaa5a0

// @f4 0x142aaa600
namespace f4m_142aaa600 {
// src: PC_PDB_2019 0x142aaa600: bValidateTravelCommand. One definition, two functions: its dynamic initializer 0x142aaa600 and its atexit
// destructor 0x142be0900.
SettingT<INISettingCollection> bValidateTravelCommand("bValidateTravelCommand:Pathing", true);
}   // namespace f4m_142aaa600

// @f4 0x142aaae30
namespace f4m_142aaae30 {
// src: PC_PDB_2019 0x142aaae30: fPipboyEffectColorSaturationOnLight. One definition, two functions: its dynamic initializer 0x142aaae30 and its atexit
// destructor 0x142be3120.
SettingT<INISettingCollection> fPipboyEffectColorSaturationOnLight("fPipboyEffectColorSaturationOnLight:Pipboy", 0.39f);
}   // namespace f4m_142aaae30
