// src/f4staging/f4blk_142bb0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bb0030
namespace f4m_142bb0030 {
// src: PC_PDB_2019 0x142a487b0: sLoadWhilePlaying. One definition, two functions: its dynamic initializer 0x142a487b0 and its atexit
// destructor 0x142bb0030.
SettingT<GameSettingCollection> sLoadWhilePlaying("sLoadWhilePlaying", "Are you sure you want to load this game?  All unsaved progress will be lost.");
}   // namespace f4m_142bb0030

// @f4 0x142bb0070
namespace f4m_142bb0070 {
// src: PC_PDB_2019 0x142a48810: sLoading. One definition, two functions: its dynamic initializer 0x142a48810 and its atexit
// destructor 0x142bb0070.
SettingT<GameSettingCollection> sLoading("sLoading", "Loading...");
}   // namespace f4m_142bb0070

// @f4 0x142bb00b0
namespace f4m_142bb00b0 {
// src: PC_PDB_2019 0x142a48870: sLoadingArea. One definition, two functions: its dynamic initializer 0x142a48870 and its atexit
// destructor 0x142bb00b0.
SettingT<GameSettingCollection> sLoadingArea("sLoadingArea", "Loading area...");
}   // namespace f4m_142bb00b0

// @f4 0x142bb00f0
namespace f4m_142bb00f0 {
// src: PC_PDB_2019 0x142a488d0: sLoadingContentMessage. One definition, two functions: its dynamic initializer 0x142a488d0 and its atexit
// destructor 0x142bb00f0.
SettingT<GameSettingCollection> sLoadingContentMessage("sLoadingContentMessage", "Loading extra content. Please wait.");
}   // namespace f4m_142bb00f0

// @f4 0x142bb0130
namespace f4m_142bb0130 {
// src: PC_PDB_2019 0x142a48930: sLockBroken. One definition, two functions: its dynamic initializer 0x142a48930 and its atexit
// destructor 0x142bb0130.
SettingT<GameSettingCollection> sLockBroken("sLockBroken", "The lock has been broken.");
}   // namespace f4m_142bb0130

// @f4 0x142bb0170
namespace f4m_142bb0170 {
// src: PC_PDB_2019 0x142a48990: sLocked. One definition, two functions: its dynamic initializer 0x142a48990 and its atexit
// destructor 0x142bb0170.
SettingT<GameSettingCollection> sLocked("sLocked", "Locked");
}   // namespace f4m_142bb0170

// @f4 0x142bb01b0
namespace f4m_142bb01b0 {
// src: PC_PDB_2019 0x142a489f0: sLockpickInsufficientPerks. One definition, two functions: its dynamic initializer 0x142a489f0 and its atexit
// destructor 0x142bb01b0.
SettingT<GameSettingCollection> sLockpickInsufficientPerks("sLockpickInsufficientPerks", "You lack the required perk to pick this lock.");
}   // namespace f4m_142bb01b0

// @f4 0x142bb01f0
namespace f4m_142bb01f0 {
// src: PC_PDB_2019 0x142a48a50: sLockpickingCaught. One definition, two functions: its dynamic initializer 0x142a48a50 and its atexit
// destructor 0x142bb01f0.
SettingT<GameSettingCollection> sLockpickingCaught("sLockpickingCaught", "You've been caught lockpicking. The owner is now hostile.");
}   // namespace f4m_142bb01f0

// @f4 0x142bb0230
namespace f4m_142bb0230 {
// src: PC_PDB_2019 0x142a48ab0: sLostController. One definition, two functions: its dynamic initializer 0x142a48ab0 and its atexit
// destructor 0x142bb0230.
SettingT<GameSettingCollection> sLostController("sLostController", "The controller has been disconnected. Click OK to use the Keyboard/Mouse, or reconnect the controller and press the A Button.");
}   // namespace f4m_142bb0230

// @f4 0x142bb0270
namespace f4m_142bb0270 {
// src: PC_PDB_2019 0x142a48b10: sLow. One definition, two functions: its dynamic initializer 0x142a48b10 and its atexit
// destructor 0x142bb0270.
SettingT<GameSettingCollection> sLow("sLow", "Low");
}   // namespace f4m_142bb0270

// @f4 0x142bb02b0
namespace f4m_142bb02b0 {
// src: PC_PDB_2019 0x142a48b70: sMagicEffectNotApplied. One definition, two functions: its dynamic initializer 0x142a48b70 and its atexit
// destructor 0x142bb02b0.
SettingT<GameSettingCollection> sMagicEffectNotApplied("sMagicEffectNotApplied", "%s is immune to %s.");
}   // namespace f4m_142bb02b0

// @f4 0x142bb02f0
namespace f4m_142bb02f0 {
// src: PC_PDB_2019 0x142a48bd0: sMagicEffectResisted. One definition, two functions: its dynamic initializer 0x142a48bd0 and its atexit
// destructor 0x142bb02f0.
SettingT<GameSettingCollection> sMagicEffectResisted("sMagicEffectResisted", "%s is too powerful for %s.");
}   // namespace f4m_142bb02f0

// @f4 0x142bb0330
namespace f4m_142bb0330 {
// src: PC_PDB_2019 0x142a48c30: sMagicEnhanceWeaponNoWeapon. One definition, two functions: its dynamic initializer 0x142a48c30 and its atexit
// destructor 0x142bb0330.
SettingT<GameSettingCollection> sMagicEnhanceWeaponNoWeapon("sMagicEnhanceWeaponNoWeapon", "You must have a weapon drawn.");
}   // namespace f4m_142bb0330

// @f4 0x142bb0370
namespace f4m_142bb0370 {
// src: PC_PDB_2019 0x142a48c90: sMagicEnhanceWeaponWeaponEnchanted. One definition, two functions: its dynamic initializer 0x142a48c90 and its atexit
// destructor 0x142bb0370.
SettingT<GameSettingCollection> sMagicEnhanceWeaponWeaponEnchanted("sMagicEnhanceWeaponWeaponEnchanted", "Your current weapon is already enchanted.");
}   // namespace f4m_142bb0370

// @f4 0x142bb03b0
namespace f4m_142bb03b0 {
// src: PC_PDB_2019 0x142a48cf0: sMagnitudeIsLevelText. One definition, two functions: its dynamic initializer 0x142a48cf0 and its atexit
// destructor 0x142bb03b0.
SettingT<GameSettingCollection> sMagnitudeIsLevelText("sMagnitudeIsLevelText", "Target Level");
}   // namespace f4m_142bb03b0

// @f4 0x142bb03f0
namespace f4m_142bb03f0 {
// src: PC_PDB_2019 0x142a48d50: sMagnitudeText. One definition, two functions: its dynamic initializer 0x142a48d50 and its atexit
// destructor 0x142bb03f0.
SettingT<GameSettingCollection> sMagnitudeText("sMagnitudeText", "Magnitude");
}   // namespace f4m_142bb03f0

// @f4 0x142bb0430
namespace f4m_142bb0430 {
// src: PC_PDB_2019 0x142a48db0: sMapMarkerAdded. One definition, two functions: its dynamic initializer 0x142a48db0 and its atexit
// destructor 0x142bb0430.
SettingT<GameSettingCollection> sMapMarkerAdded("sMapMarkerAdded", "Map marker added.");
}   // namespace f4m_142bb0430

// @f4 0x142bb0470
namespace f4m_142bb0470 {
// src: PC_PDB_2019 0x142a48e10: sMaster. One definition, two functions: its dynamic initializer 0x142a48e10 and its atexit
// destructor 0x142bb0470.
SettingT<GameSettingCollection> sMaster("sMaster", "Master");
}   // namespace f4m_142bb0470

// @f4 0x142bb04b0
namespace f4m_142bb04b0 {
// src: PC_PDB_2019 0x142a48e70: sMasterDisplayName. One definition, two functions: its dynamic initializer 0x142a48e70 and its atexit
// destructor 0x142bb04b0.
SettingT<GameSettingCollection> sMasterDisplayName("sMasterDisplayName", "Master");
}   // namespace f4m_142bb04b0

// @f4 0x142bb04f0
namespace f4m_142bb04f0 {
// src: PC_PDB_2019 0x142a48ed0: sMedium. One definition, two functions: its dynamic initializer 0x142a48ed0 and its atexit
// destructor 0x142bb04f0.
SettingT<GameSettingCollection> sMedium("sMedium", "Medium");
}   // namespace f4m_142bb04f0

// @f4 0x142bb0530
namespace f4m_142bb0530 {
// src: PC_PDB_2019 0x142a48f30: sMenuDispalyDayAbbreviation. One definition, two functions: its dynamic initializer 0x142a48f30 and its atexit
// destructor 0x142bb0530.
SettingT<GameSettingCollection> sMenuDispalyDayAbbreviation("sMenuDispalyDayAbbreviation", "d");
}   // namespace f4m_142bb0530

// @f4 0x142bb0570
namespace f4m_142bb0570 {
// src: PC_PDB_2019 0x142a48f90: sMenuDispalyDays. One definition, two functions: its dynamic initializer 0x142a48f90 and its atexit
// destructor 0x142bb0570.
SettingT<GameSettingCollection> sMenuDispalyDays("sMenuDispalyDays", " days");
}   // namespace f4m_142bb0570

// @f4 0x142bb05b0
namespace f4m_142bb05b0 {
// src: PC_PDB_2019 0x142a48ff0: sMenuDispalyHourAbbreviation. One definition, two functions: its dynamic initializer 0x142a48ff0 and its atexit
// destructor 0x142bb05b0.
SettingT<GameSettingCollection> sMenuDispalyHourAbbreviation("sMenuDispalyHourAbbreviation", "h");
}   // namespace f4m_142bb05b0

// @f4 0x142bb05f0
namespace f4m_142bb05f0 {
// src: PC_PDB_2019 0x142a49050: sMenuDispalyHours. One definition, two functions: its dynamic initializer 0x142a49050 and its atexit
// destructor 0x142bb05f0.
SettingT<GameSettingCollection> sMenuDispalyHours("sMenuDispalyHours", " hours");
}   // namespace f4m_142bb05f0

// @f4 0x142bb0630
namespace f4m_142bb0630 {
// src: PC_PDB_2019 0x142a490b0: sMenuDispalyMinuteAbbreviation. One definition, two functions: its dynamic initializer 0x142a490b0 and its atexit
// destructor 0x142bb0630.
SettingT<GameSettingCollection> sMenuDispalyMinuteAbbreviation("sMenuDispalyMinuteAbbreviation", "m");
}   // namespace f4m_142bb0630

// @f4 0x142bb0670
namespace f4m_142bb0670 {
// src: PC_PDB_2019 0x142a49110: sMenuDispalyMinutes. One definition, two functions: its dynamic initializer 0x142a49110 and its atexit
// destructor 0x142bb0670.
SettingT<GameSettingCollection> sMenuDispalyMinutes("sMenuDispalyMinutes", " minutes");
}   // namespace f4m_142bb0670

// @f4 0x142bb06b0
namespace f4m_142bb06b0 {
// src: PC_PDB_2019 0x142a49170: sMenuDisplayAutosaveName. One definition, two functions: its dynamic initializer 0x142a49170 and its atexit
// destructor 0x142bb06b0.
SettingT<GameSettingCollection> sMenuDisplayAutosaveName("sMenuDisplayAutosaveName", "Autosave");
}   // namespace f4m_142bb06b0

// @f4 0x142bb06f0
namespace f4m_142bb06f0 {
// src: PC_PDB_2019 0x142a491d0: sMenuDisplayDayString. One definition, two functions: its dynamic initializer 0x142a491d0 and its atexit
// destructor 0x142bb06f0.
SettingT<GameSettingCollection> sMenuDisplayDayString("sMenuDisplayDayString", "Day");
}   // namespace f4m_142bb06f0

// @f4 0x142bb0730
namespace f4m_142bb0730 {
// src: PC_PDB_2019 0x142a49230: sMenuDisplayExitsaveName. One definition, two functions: its dynamic initializer 0x142a49230 and its atexit
// destructor 0x142bb0730.
SettingT<GameSettingCollection> sMenuDisplayExitsaveName("sMenuDisplayExitsaveName", "Exitsave");
}   // namespace f4m_142bb0730

// @f4 0x142bb0770
namespace f4m_142bb0770 {
// src: PC_PDB_2019 0x142a49290: sMenuDisplayLevelString. One definition, two functions: its dynamic initializer 0x142a49290 and its atexit
// destructor 0x142bb0770.
SettingT<GameSettingCollection> sMenuDisplayLevelString("sMenuDisplayLevelString", "Level");
}   // namespace f4m_142bb0770

// @f4 0x142bb07b0
namespace f4m_142bb07b0 {
// src: PC_PDB_2019 0x142a492f0: sMenuDisplayNewSave. One definition, two functions: its dynamic initializer 0x142a492f0 and its atexit
// destructor 0x142bb07b0.
SettingT<GameSettingCollection> sMenuDisplayNewSave("sMenuDisplayNewSave", "New Save");
}   // namespace f4m_142bb07b0

// @f4 0x142bb07f0
namespace f4m_142bb07f0 {
// src: PC_PDB_2019 0x142a49350: sMenuDisplayNoSaves. One definition, two functions: its dynamic initializer 0x142a49350 and its atexit
// destructor 0x142bb07f0.
SettingT<GameSettingCollection> sMenuDisplayNoSaves("sMenuDisplayNoSaves", "No saved games.");
}   // namespace f4m_142bb07f0

// @f4 0x142bb0830
namespace f4m_142bb0830 {
// src: PC_PDB_2019 0x142a493b0: sMenuDisplayPlayTime. One definition, two functions: its dynamic initializer 0x142a493b0 and its atexit
// destructor 0x142bb0830.
SettingT<GameSettingCollection> sMenuDisplayPlayTime("sMenuDisplayPlayTime", "Play Time");
}   // namespace f4m_142bb0830

// @f4 0x142bb0870
namespace f4m_142bb0870 {
// src: PC_PDB_2019 0x142a49410: sMenuDisplayQuicksaveName. One definition, two functions: its dynamic initializer 0x142a49410 and its atexit
// destructor 0x142bb0870.
SettingT<GameSettingCollection> sMenuDisplayQuicksaveName("sMenuDisplayQuicksaveName", "Quicksave");
}   // namespace f4m_142bb0870

// @f4 0x142bb08b0
namespace f4m_142bb08b0 {
// src: PC_PDB_2019 0x142a49470: sMenuDisplaySave. One definition, two functions: its dynamic initializer 0x142a49470 and its atexit
// destructor 0x142bb08b0.
SettingT<GameSettingCollection> sMenuDisplaySave("sMenuDisplaySave", "Save");
}   // namespace f4m_142bb08b0

// @f4 0x142bb08f0
namespace f4m_142bb08f0 {
// src: PC_PDB_2019 0x142a494d0: sMenuDisplayShortXBoxSaveMessage. One definition, two functions: its dynamic initializer 0x142a494d0 and its atexit
// destructor 0x142bb08f0.
SettingT<GameSettingCollection> sMenuDisplayShortXBoxSaveMessage("sMenuDisplayShortXBoxSaveMessage", "Saving...");
}   // namespace f4m_142bb08f0

// @f4 0x142bb0930
namespace f4m_142bb0930 {
// src: PC_PDB_2019 0x142a49530: sMenuDisplayUnknownLocationString. One definition, two functions: its dynamic initializer 0x142a49530 and its atexit
// destructor 0x142bb0930.
SettingT<GameSettingCollection> sMenuDisplayUnknownLocationString("sMenuDisplayUnknownLocationString", "Unknown Location");
}   // namespace f4m_142bb0930

// @f4 0x142bb0970
namespace f4m_142bb0970 {
// src: PC_PDB_2019 0x142a49590: sMenuDisplayXBoxSaveMessage. One definition, two functions: its dynamic initializer 0x142a49590 and its atexit
// destructor 0x142bb0970.
SettingT<GameSettingCollection> sMenuDisplayXBoxSaveMessage("sMenuDisplayXBoxSaveMessage", "Saving content. Please don't turn off your console.");
}   // namespace f4m_142bb0970

// @f4 0x142bb09b0
namespace f4m_142bb09b0 {
// src: PC_PDB_2019 0x142a495f0: sMisc. One definition, two functions: its dynamic initializer 0x142a495f0 and its atexit
// destructor 0x142bb09b0.
SettingT<GameSettingCollection> sMisc("sMisc", "MISC");
}   // namespace f4m_142bb09b0

// @f4 0x142bb09f0
namespace f4m_142bb09f0 {
// src: PC_PDB_2019 0x142a49650: sMiscConstantEffect. One definition, two functions: its dynamic initializer 0x142a49650 and its atexit
// destructor 0x142bb09f0.
SettingT<GameSettingCollection> sMiscConstantEffect("sMiscConstantEffect", "Constant Effect");
}   // namespace f4m_142bb09f0

// @f4 0x142bb0a30
namespace f4m_142bb0a30 {
// src: PC_PDB_2019 0x142a496b0: sMiscPlayerDeadLoadOption. One definition, two functions: its dynamic initializer 0x142a496b0 and its atexit
// destructor 0x142bb0a30.
SettingT<GameSettingCollection> sMiscPlayerDeadLoadOption("sMiscPlayerDeadLoadOption", "Reload");
}   // namespace f4m_142bb0a30

// @f4 0x142bb0a70
namespace f4m_142bb0a70 {
// src: PC_PDB_2019 0x142a49710: sMiscPlayerDeadMenuOption. One definition, two functions: its dynamic initializer 0x142a49710 and its atexit
// destructor 0x142bb0a70.
SettingT<GameSettingCollection> sMiscPlayerDeadMenuOption("sMiscPlayerDeadMenuOption", "Main Menu");
}   // namespace f4m_142bb0a70

// @f4 0x142bb0ab0
namespace f4m_142bb0ab0 {
// src: PC_PDB_2019 0x142a49770: sMiscPlayerDeadMessage. One definition, two functions: its dynamic initializer 0x142a49770 and its atexit
// destructor 0x142bb0ab0.
SettingT<GameSettingCollection> sMiscPlayerDeadMessage("sMiscPlayerDeadMessage", "Reloading the most recent save game");
}   // namespace f4m_142bb0ab0

// @f4 0x142bb0af0
namespace f4m_142bb0af0 {
// src: PC_PDB_2019 0x142a497d0: sMiscQuestDescription. One definition, two functions: its dynamic initializer 0x142a497d0 and its atexit
// destructor 0x142bb0af0.
SettingT<GameSettingCollection> sMiscQuestDescription("sMiscQuestDescription", "Miscellaneous quests!");
}   // namespace f4m_142bb0af0

// @f4 0x142bb0b30
namespace f4m_142bb0b30 {
// src: PC_PDB_2019 0x142a49830: sMiscQuestName. One definition, two functions: its dynamic initializer 0x142a49830 and its atexit
// destructor 0x142bb0b30.
SettingT<GameSettingCollection> sMiscQuestName("sMiscQuestName", "Miscellaneous");
}   // namespace f4m_142bb0b30

// @f4 0x142bb0b70
namespace f4m_142bb0b70 {
// src: PC_PDB_2019 0x142a49890: sMiscUnknownEffect. One definition, two functions: its dynamic initializer 0x142a49890 and its atexit
// destructor 0x142bb0b70.
SettingT<GameSettingCollection> sMiscUnknownEffect("sMiscUnknownEffect", "(Unknown Effect)");
}   // namespace f4m_142bb0b70

// @f4 0x142bb0bb0
namespace f4m_142bb0bb0 {
// src: PC_PDB_2019 0x142a498f0: sMissingImage. One definition, two functions: its dynamic initializer 0x142a498f0 and its atexit
// destructor 0x142bb0bb0.
SettingT<GameSettingCollection> sMissingImage("sMissingImage", "Data\\Textures\\Interface\\Shared\\missing_image.dds");
}   // namespace f4m_142bb0bb0

// @f4 0x142bb0bf0
namespace f4m_142bb0bf0 {
// src: PC_PDB_2019 0x142a49950: sMissingName. One definition, two functions: its dynamic initializer 0x142a49950 and its atexit
// destructor 0x142bb0bf0.
SettingT<GameSettingCollection> sMissingName("sMissingName", "[Missing Name]");
}   // namespace f4m_142bb0bf0

// @f4 0x142bb0c30
namespace f4m_142bb0c30 {
// src: PC_PDB_2019 0x142a499b0: sModMenuCannotBuild. One definition, two functions: its dynamic initializer 0x142a499b0 and its atexit
// destructor 0x142bb0c30.
SettingT<GameSettingCollection> sModMenuCannotBuild("sModMenuCannotBuild", "Requirements not met.");
}   // namespace f4m_142bb0c30

// @f4 0x142bb0c70
namespace f4m_142bb0c70 {
// src: PC_PDB_2019 0x142a49a10: sModMenuCannotDetach. One definition, two functions: its dynamic initializer 0x142a49a10 and its atexit
// destructor 0x142bb0c70.
SettingT<GameSettingCollection> sModMenuCannotDetach("sModMenuCannotDetach", "Mod cannot be detached.");
}   // namespace f4m_142bb0c70

// @f4 0x142bb0cb0
namespace f4m_142bb0cb0 {
// src: PC_PDB_2019 0x142a49a70: sModMenuNoArmorToMod. One definition, two functions: its dynamic initializer 0x142a49a70 and its atexit
// destructor 0x142bb0cb0.
SettingT<GameSettingCollection> sModMenuNoArmorToMod("sModMenuNoArmorToMod", "You have no armor to modify.");
}   // namespace f4m_142bb0cb0

// @f4 0x142bb0cf0
namespace f4m_142bb0cf0 {
// src: PC_PDB_2019 0x142a49ad0: sModMenuNoPowerArmorToMod. One definition, two functions: its dynamic initializer 0x142a49ad0 and its atexit
// destructor 0x142bb0cf0.
SettingT<GameSettingCollection> sModMenuNoPowerArmorToMod("sModMenuNoPowerArmorToMod", "No pieces equipped on Power Armor to modify.");
}   // namespace f4m_142bb0cf0

// @f4 0x142bb0d30
namespace f4m_142bb0d30 {
// src: PC_PDB_2019 0x142a49b30: sModMenuNoWeaponsToMod. One definition, two functions: its dynamic initializer 0x142a49b30 and its atexit
// destructor 0x142bb0d30.
SettingT<GameSettingCollection> sModMenuNoWeaponsToMod("sModMenuNoWeaponsToMod", "You have no weapons to modify.");
}   // namespace f4m_142bb0d30

// @f4 0x142bb0d70
namespace f4m_142bb0d70 {
// src: PC_PDB_2019 0x142a49b90: sModMenuNone. One definition, two functions: its dynamic initializer 0x142a49b90 and its atexit
// destructor 0x142bb0d70.
SettingT<GameSettingCollection> sModMenuNone("sModMenuNone", "None");
}   // namespace f4m_142bb0d70

// @f4 0x142bb0db0
namespace f4m_142bb0db0 {
// src: PC_PDB_2019 0x142a49bf0: sModdedString. One definition, two functions: its dynamic initializer 0x142a49bf0 and its atexit
// destructor 0x142bb0db0.
SettingT<GameSettingCollection> sModdedString("sModdedString", "Modded");
}   // namespace f4m_142bb0db0

// @f4 0x142bb0df0
namespace f4m_142bb0df0 {
// src: PC_PDB_2019 0x142a49c50: sMustBuildBaseBot. One definition, two functions: its dynamic initializer 0x142a49c50 and its atexit
// destructor 0x142bb0df0.
SettingT<GameSettingCollection> sMustBuildBaseBot("sMustBuildBaseBot", "You must build the base bot first");
}   // namespace f4m_142bb0df0

// @f4 0x142bb0e30
namespace f4m_142bb0e30 {
// src: PC_PDB_2019 0x142a49cb0: sName. One definition, two functions: its dynamic initializer 0x142a49cb0 and its atexit
// destructor 0x142bb0e30.
SettingT<GameSettingCollection> sName("sName", "Name");
}   // namespace f4m_142bb0e30

// @f4 0x142bb0e70
namespace f4m_142bb0e70 {
// src: PC_PDB_2019 0x142a49d10: sNext. One definition, two functions: its dynamic initializer 0x142a49d10 and its atexit
// destructor 0x142bb0e70.
SettingT<GameSettingCollection> sNext("sNext", "Next");
}   // namespace f4m_142bb0e70

// @f4 0x142bb0eb0
namespace f4m_142bb0eb0 {
// src: PC_PDB_2019 0x142a49d70: sNextRankAvailableText. One definition, two functions: its dynamic initializer 0x142a49d70 and its atexit
// destructor 0x142bb0eb0.
SettingT<GameSettingCollection> sNextRankAvailableText("sNextRankAvailableText", "NEXT RANK AVAILABLE!");
}   // namespace f4m_142bb0eb0

// @f4 0x142bb0ef0
namespace f4m_142bb0ef0 {
// src: PC_PDB_2019 0x142a49dd0: sNo. One definition, two functions: its dynamic initializer 0x142a49dd0 and its atexit
// destructor 0x142bb0ef0.
SettingT<GameSettingCollection> sNo("sNo", "No");
}   // namespace f4m_142bb0ef0

// @f4 0x142bb0f30
namespace f4m_142bb0f30 {
// src: PC_PDB_2019 0x142a49e30: sNoAmmo. One definition, two functions: its dynamic initializer 0x142a49e30 and its atexit
// destructor 0x142bb0f30.
SettingT<GameSettingCollection> sNoAmmo("sNoAmmo", "Missing required ammo.");
}   // namespace f4m_142bb0f30

// @f4 0x142bb0f70
namespace f4m_142bb0f70 {
// src: PC_PDB_2019 0x142a49e90: sNoChildUse. One definition, two functions: its dynamic initializer 0x142a49e90 and its atexit
// destructor 0x142bb0f70.
SettingT<GameSettingCollection> sNoChildUse("sNoChildUse", "Children cannot use that.");
}   // namespace f4m_142bb0f70

// @f4 0x142bb0fb0
namespace f4m_142bb0fb0 {
// src: PC_PDB_2019 0x142a49ef0: sNoEatItem. One definition, two functions: its dynamic initializer 0x142a49ef0 and its atexit
// destructor 0x142bb0fb0.
SettingT<GameSettingCollection> sNoEatItem("sNoEatItem", "You shouldn't eat that.");
}   // namespace f4m_142bb0fb0

// @f4 0x142bb0ff0
namespace f4m_142bb0ff0 {
// src: PC_PDB_2019 0x142a49f50: sNoEatQuestItem. One definition, two functions: its dynamic initializer 0x142a49f50 and its atexit
// destructor 0x142bb0ff0.
SettingT<GameSettingCollection> sNoEatQuestItem("sNoEatQuestItem", "You can not eat quest items.");
}   // namespace f4m_142bb0ff0
