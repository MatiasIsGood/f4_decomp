// src/f4staging/f4blk_142a40000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a48030
namespace f4m_142a48030 {
// src: PC_PDB_2019 0x142a48030: sJunk. One definition, two functions: its dynamic initializer 0x142a48030 and its atexit
// destructor 0x142bafb30.
SettingT<GameSettingCollection> sJunk("sJunk", "Junk");
}   // namespace f4m_142a48030

// @f4 0x142a48090
namespace f4m_142a48090 {
// src: PC_PDB_2019 0x142a48090: sKeys. One definition, two functions: its dynamic initializer 0x142a48090 and its atexit
// destructor 0x142bafb70.
SettingT<GameSettingCollection> sKeys("sKeys", "KEYS");
}   // namespace f4m_142a48090

// @f4 0x142a480f0
namespace f4m_142a480f0 {
// src: PC_PDB_2019 0x142a480f0: sKinectAllyTooFarToTrade. One definition, two functions: its dynamic initializer 0x142a480f0 and its atexit
// destructor 0x142bafbb0.
SettingT<GameSettingCollection> sKinectAllyTooFarToTrade("sKinectAllyTooFarToTrade", "Your follower is too far to trade with.");
}   // namespace f4m_142a480f0

// @f4 0x142a48150
namespace f4m_142a48150 {
// src: PC_PDB_2019 0x142a48150: sKinectCantInit. One definition, two functions: its dynamic initializer 0x142a48150 and its atexit
// destructor 0x142bafbf0.
SettingT<GameSettingCollection> sKinectCantInit("sKinectCantInit", "The Kinect Sensor has failed to initialize. Voice commands have been disabled. Ensure that your Kinect Sensor is connected and updated.");
}   // namespace f4m_142a48150

// @f4 0x142a481b0
namespace f4m_142a481b0 {
// src: PC_PDB_2019 0x142a481b0: sKinectNotCalibrated. One definition, two functions: its dynamic initializer 0x142a481b0 and its atexit
// destructor 0x142bafc30.
SettingT<GameSettingCollection> sKinectNotCalibrated("sKinectNotCalibrated", "Your Kinect Sensor has not been calibrated. Voice commands have been disabled. Please use the Kinect Tuner to calibrate your Kinect Sensor.");
}   // namespace f4m_142a481b0

// @f4 0x142a48210
namespace f4m_142a48210 {
// src: PC_PDB_2019 0x142a48210: sKnownEffects. One definition, two functions: its dynamic initializer 0x142a48210 and its atexit
// destructor 0x142bafc70.
SettingT<GameSettingCollection> sKnownEffects("sKnownEffects", "Known Effects");
}   // namespace f4m_142a48210

// @f4 0x142a48270
namespace f4m_142a48270 {
// src: PC_PDB_2019 0x142a48270: sLackRequiredPerkToImproveMagical. One definition, two functions: its dynamic initializer 0x142a48270 and its atexit
// destructor 0x142bafcb0.
SettingT<GameSettingCollection> sLackRequiredPerkToImproveMagical("sLackRequiredPerkToImproveMagical", "You lack the perk to improve magical items");
}   // namespace f4m_142a48270

// @f4 0x142a482d0
namespace f4m_142a482d0 {
// src: PC_PDB_2019 0x142a482d0: sLackRequiredPerksToImprove. One definition, two functions: its dynamic initializer 0x142a482d0 and its atexit
// destructor 0x142bafcf0.
SettingT<GameSettingCollection> sLackRequiredPerksToImprove("sLackRequiredPerksToImprove", "You lack the required perks to improve this item");
}   // namespace f4m_142a482d0

// @f4 0x142a48330
namespace f4m_142a48330 {
// src: PC_PDB_2019 0x142a48330: sLackRequiredSkillToImprove. One definition, two functions: its dynamic initializer 0x142a48330 and its atexit
// destructor 0x142bafd30.
SettingT<GameSettingCollection> sLackRequiredSkillToImprove("sLackRequiredSkillToImprove", "You lack the required skill to improve this item");
}   // namespace f4m_142a48330

// @f4 0x142a48390
namespace f4m_142a48390 {
// src: PC_PDB_2019 0x142a48390: sLackRequiredToCreate. One definition, two functions: its dynamic initializer 0x142a48390 and its atexit
// destructor 0x142bafd70.
SettingT<GameSettingCollection> sLackRequiredToCreate("sLackRequiredToCreate", "You lack the required components to create this item");
}   // namespace f4m_142a48390

// @f4 0x142a483f0
namespace f4m_142a483f0 {
// src: PC_PDB_2019 0x142a483f0: sLackRequiredToImprove. One definition, two functions: its dynamic initializer 0x142a483f0 and its atexit
// destructor 0x142bafdb0.
SettingT<GameSettingCollection> sLackRequiredToImprove("sLackRequiredToImprove", "You lack the required components to improve this item");
}   // namespace f4m_142a483f0

// @f4 0x142a48450
namespace f4m_142a48450 {
// src: PC_PDB_2019 0x142a48450: sLarge. One definition, two functions: its dynamic initializer 0x142a48450 and its atexit
// destructor 0x142bafdf0.
SettingT<GameSettingCollection> sLarge("sLarge", "Large");
}   // namespace f4m_142a48450

// @f4 0x142a484b0
namespace f4m_142a484b0 {
// src: PC_PDB_2019 0x142a484b0: sLearn. One definition, two functions: its dynamic initializer 0x142a484b0 and its atexit
// destructor 0x142bafe30.
SettingT<GameSettingCollection> sLearn("sLearn", "Learn");
}   // namespace f4m_142a484b0

// @f4 0x142a48510
namespace f4m_142a48510 {
// src: PC_PDB_2019 0x142a48510: sLearningEnchantments. One definition, two functions: its dynamic initializer 0x142a48510 and its atexit
// destructor 0x142bafe70.
SettingT<GameSettingCollection> sLearningEnchantments("sLearningEnchantments", "Learning Enchantments");
}   // namespace f4m_142a48510

// @f4 0x142a48570
namespace f4m_142a48570 {
// src: PC_PDB_2019 0x142a48570: sLeather. One definition, two functions: its dynamic initializer 0x142a48570 and its atexit
// destructor 0x142bafeb0.
SettingT<GameSettingCollection> sLeather("sLeather", "LEATHER");
}   // namespace f4m_142a48570

// @f4 0x142a485d0
namespace f4m_142a485d0 {
// src: PC_PDB_2019 0x142a485d0: sLevelAbbrev. One definition, two functions: its dynamic initializer 0x142a485d0 and its atexit
// destructor 0x142bafef0.
SettingT<GameSettingCollection> sLevelAbbrev("sLevelAbbrev", "Level");
}   // namespace f4m_142a485d0

// @f4 0x142a48630
namespace f4m_142a48630 {
// src: PC_PDB_2019 0x142a48630: sLevelProgress. One definition, two functions: its dynamic initializer 0x142a48630 and its atexit
// destructor 0x142baff30.
SettingT<GameSettingCollection> sLevelProgress("sLevelProgress", "Level Progress");
}   // namespace f4m_142a48630

// @f4 0x142a48690
namespace f4m_142a48690 {
// src: PC_PDB_2019 0x142a48690: sLevelUpAvailable. One definition, two functions: its dynamic initializer 0x142a48690 and its atexit
// destructor 0x142baff70.
SettingT<GameSettingCollection> sLevelUpAvailable("sLevelUpAvailable", "Open the Perks menu to level up.");
}   // namespace f4m_142a48690

// @f4 0x142a486f0
namespace f4m_142a486f0 {
// src: PC_PDB_2019 0x142a486f0: sLevelUpPromptText. One definition, two functions: its dynamic initializer 0x142a486f0 and its atexit
// destructor 0x142baffb0.
SettingT<GameSettingCollection> sLevelUpPromptText("sLevelUpPromptText", "Hold [Pipboy] to open Perks menu.");
}   // namespace f4m_142a486f0

// @f4 0x142a48750
namespace f4m_142a48750 {
// src: PC_PDB_2019 0x142a48750: sLoadFromMainMenu. One definition, two functions: its dynamic initializer 0x142a48750 and its atexit
// destructor 0x142bafff0.
SettingT<GameSettingCollection> sLoadFromMainMenu("sLoadFromMainMenu", "Are you sure you want to load this game?");
}   // namespace f4m_142a48750

// @f4 0x142a487b0
namespace f4m_142a487b0 {
// src: PC_PDB_2019 0x142a487b0: sLoadWhilePlaying. One definition, two functions: its dynamic initializer 0x142a487b0 and its atexit
// destructor 0x142bb0030.
SettingT<GameSettingCollection> sLoadWhilePlaying("sLoadWhilePlaying", "Are you sure you want to load this game?  All unsaved progress will be lost.");
}   // namespace f4m_142a487b0

// @f4 0x142a48810
namespace f4m_142a48810 {
// src: PC_PDB_2019 0x142a48810: sLoading. One definition, two functions: its dynamic initializer 0x142a48810 and its atexit
// destructor 0x142bb0070.
SettingT<GameSettingCollection> sLoading("sLoading", "Loading...");
}   // namespace f4m_142a48810

// @f4 0x142a48870
namespace f4m_142a48870 {
// src: PC_PDB_2019 0x142a48870: sLoadingArea. One definition, two functions: its dynamic initializer 0x142a48870 and its atexit
// destructor 0x142bb00b0.
SettingT<GameSettingCollection> sLoadingArea("sLoadingArea", "Loading area...");
}   // namespace f4m_142a48870

// @f4 0x142a488d0
namespace f4m_142a488d0 {
// src: PC_PDB_2019 0x142a488d0: sLoadingContentMessage. One definition, two functions: its dynamic initializer 0x142a488d0 and its atexit
// destructor 0x142bb00f0.
SettingT<GameSettingCollection> sLoadingContentMessage("sLoadingContentMessage", "Loading extra content. Please wait.");
}   // namespace f4m_142a488d0

// @f4 0x142a48930
namespace f4m_142a48930 {
// src: PC_PDB_2019 0x142a48930: sLockBroken. One definition, two functions: its dynamic initializer 0x142a48930 and its atexit
// destructor 0x142bb0130.
SettingT<GameSettingCollection> sLockBroken("sLockBroken", "The lock has been broken.");
}   // namespace f4m_142a48930

// @f4 0x142a48990
namespace f4m_142a48990 {
// src: PC_PDB_2019 0x142a48990: sLocked. One definition, two functions: its dynamic initializer 0x142a48990 and its atexit
// destructor 0x142bb0170.
SettingT<GameSettingCollection> sLocked("sLocked", "Locked");
}   // namespace f4m_142a48990

// @f4 0x142a489f0
namespace f4m_142a489f0 {
// src: PC_PDB_2019 0x142a489f0: sLockpickInsufficientPerks. One definition, two functions: its dynamic initializer 0x142a489f0 and its atexit
// destructor 0x142bb01b0.
SettingT<GameSettingCollection> sLockpickInsufficientPerks("sLockpickInsufficientPerks", "You lack the required perk to pick this lock.");
}   // namespace f4m_142a489f0

// @f4 0x142a48a50
namespace f4m_142a48a50 {
// src: PC_PDB_2019 0x142a48a50: sLockpickingCaught. One definition, two functions: its dynamic initializer 0x142a48a50 and its atexit
// destructor 0x142bb01f0.
SettingT<GameSettingCollection> sLockpickingCaught("sLockpickingCaught", "You've been caught lockpicking. The owner is now hostile.");
}   // namespace f4m_142a48a50

// @f4 0x142a48ab0
namespace f4m_142a48ab0 {
// src: PC_PDB_2019 0x142a48ab0: sLostController. One definition, two functions: its dynamic initializer 0x142a48ab0 and its atexit
// destructor 0x142bb0230.
SettingT<GameSettingCollection> sLostController("sLostController", "The controller has been disconnected. Click OK to use the Keyboard/Mouse, or reconnect the controller and press the A Button.");
}   // namespace f4m_142a48ab0

// @f4 0x142a48b10
namespace f4m_142a48b10 {
// src: PC_PDB_2019 0x142a48b10: sLow. One definition, two functions: its dynamic initializer 0x142a48b10 and its atexit
// destructor 0x142bb0270.
SettingT<GameSettingCollection> sLow("sLow", "Low");
}   // namespace f4m_142a48b10

// @f4 0x142a48b70
namespace f4m_142a48b70 {
// src: PC_PDB_2019 0x142a48b70: sMagicEffectNotApplied. One definition, two functions: its dynamic initializer 0x142a48b70 and its atexit
// destructor 0x142bb02b0.
SettingT<GameSettingCollection> sMagicEffectNotApplied("sMagicEffectNotApplied", "%s is immune to %s.");
}   // namespace f4m_142a48b70

// @f4 0x142a48bd0
namespace f4m_142a48bd0 {
// src: PC_PDB_2019 0x142a48bd0: sMagicEffectResisted. One definition, two functions: its dynamic initializer 0x142a48bd0 and its atexit
// destructor 0x142bb02f0.
SettingT<GameSettingCollection> sMagicEffectResisted("sMagicEffectResisted", "%s is too powerful for %s.");
}   // namespace f4m_142a48bd0

// @f4 0x142a48c30
namespace f4m_142a48c30 {
// src: PC_PDB_2019 0x142a48c30: sMagicEnhanceWeaponNoWeapon. One definition, two functions: its dynamic initializer 0x142a48c30 and its atexit
// destructor 0x142bb0330.
SettingT<GameSettingCollection> sMagicEnhanceWeaponNoWeapon("sMagicEnhanceWeaponNoWeapon", "You must have a weapon drawn.");
}   // namespace f4m_142a48c30

// @f4 0x142a48c90
namespace f4m_142a48c90 {
// src: PC_PDB_2019 0x142a48c90: sMagicEnhanceWeaponWeaponEnchanted. One definition, two functions: its dynamic initializer 0x142a48c90 and its atexit
// destructor 0x142bb0370.
SettingT<GameSettingCollection> sMagicEnhanceWeaponWeaponEnchanted("sMagicEnhanceWeaponWeaponEnchanted", "Your current weapon is already enchanted.");
}   // namespace f4m_142a48c90

// @f4 0x142a48cf0
namespace f4m_142a48cf0 {
// src: PC_PDB_2019 0x142a48cf0: sMagnitudeIsLevelText. One definition, two functions: its dynamic initializer 0x142a48cf0 and its atexit
// destructor 0x142bb03b0.
SettingT<GameSettingCollection> sMagnitudeIsLevelText("sMagnitudeIsLevelText", "Target Level");
}   // namespace f4m_142a48cf0

// @f4 0x142a48d50
namespace f4m_142a48d50 {
// src: PC_PDB_2019 0x142a48d50: sMagnitudeText. One definition, two functions: its dynamic initializer 0x142a48d50 and its atexit
// destructor 0x142bb03f0.
SettingT<GameSettingCollection> sMagnitudeText("sMagnitudeText", "Magnitude");
}   // namespace f4m_142a48d50

// @f4 0x142a48db0
namespace f4m_142a48db0 {
// src: PC_PDB_2019 0x142a48db0: sMapMarkerAdded. One definition, two functions: its dynamic initializer 0x142a48db0 and its atexit
// destructor 0x142bb0430.
SettingT<GameSettingCollection> sMapMarkerAdded("sMapMarkerAdded", "Map marker added.");
}   // namespace f4m_142a48db0

// @f4 0x142a48e10
namespace f4m_142a48e10 {
// src: PC_PDB_2019 0x142a48e10: sMaster. One definition, two functions: its dynamic initializer 0x142a48e10 and its atexit
// destructor 0x142bb0470.
SettingT<GameSettingCollection> sMaster("sMaster", "Master");
}   // namespace f4m_142a48e10

// @f4 0x142a48e70
namespace f4m_142a48e70 {
// src: PC_PDB_2019 0x142a48e70: sMasterDisplayName. One definition, two functions: its dynamic initializer 0x142a48e70 and its atexit
// destructor 0x142bb04b0.
SettingT<GameSettingCollection> sMasterDisplayName("sMasterDisplayName", "Master");
}   // namespace f4m_142a48e70

// @f4 0x142a48ed0
namespace f4m_142a48ed0 {
// src: PC_PDB_2019 0x142a48ed0: sMedium. One definition, two functions: its dynamic initializer 0x142a48ed0 and its atexit
// destructor 0x142bb04f0.
SettingT<GameSettingCollection> sMedium("sMedium", "Medium");
}   // namespace f4m_142a48ed0

// @f4 0x142a48f30
namespace f4m_142a48f30 {
// src: PC_PDB_2019 0x142a48f30: sMenuDispalyDayAbbreviation. One definition, two functions: its dynamic initializer 0x142a48f30 and its atexit
// destructor 0x142bb0530.
SettingT<GameSettingCollection> sMenuDispalyDayAbbreviation("sMenuDispalyDayAbbreviation", "d");
}   // namespace f4m_142a48f30

// @f4 0x142a48f90
namespace f4m_142a48f90 {
// src: PC_PDB_2019 0x142a48f90: sMenuDispalyDays. One definition, two functions: its dynamic initializer 0x142a48f90 and its atexit
// destructor 0x142bb0570.
SettingT<GameSettingCollection> sMenuDispalyDays("sMenuDispalyDays", " days");
}   // namespace f4m_142a48f90

// @f4 0x142a48ff0
namespace f4m_142a48ff0 {
// src: PC_PDB_2019 0x142a48ff0: sMenuDispalyHourAbbreviation. One definition, two functions: its dynamic initializer 0x142a48ff0 and its atexit
// destructor 0x142bb05b0.
SettingT<GameSettingCollection> sMenuDispalyHourAbbreviation("sMenuDispalyHourAbbreviation", "h");
}   // namespace f4m_142a48ff0
