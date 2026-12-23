// src/f4staging/f4blk_142a40000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a49050
namespace f4m_142a49050 {
// src: PC_PDB_2019 0x142a49050: sMenuDispalyHours. One definition, two functions: its dynamic initializer 0x142a49050 and its atexit
// destructor 0x142bb05f0.
SettingT<GameSettingCollection> sMenuDispalyHours("sMenuDispalyHours", " hours");
}   // namespace f4m_142a49050

// @f4 0x142a490b0
namespace f4m_142a490b0 {
// src: PC_PDB_2019 0x142a490b0: sMenuDispalyMinuteAbbreviation. One definition, two functions: its dynamic initializer 0x142a490b0 and its atexit
// destructor 0x142bb0630.
SettingT<GameSettingCollection> sMenuDispalyMinuteAbbreviation("sMenuDispalyMinuteAbbreviation", "m");
}   // namespace f4m_142a490b0

// @f4 0x142a49110
namespace f4m_142a49110 {
// src: PC_PDB_2019 0x142a49110: sMenuDispalyMinutes. One definition, two functions: its dynamic initializer 0x142a49110 and its atexit
// destructor 0x142bb0670.
SettingT<GameSettingCollection> sMenuDispalyMinutes("sMenuDispalyMinutes", " minutes");
}   // namespace f4m_142a49110

// @f4 0x142a49170
namespace f4m_142a49170 {
// src: PC_PDB_2019 0x142a49170: sMenuDisplayAutosaveName. One definition, two functions: its dynamic initializer 0x142a49170 and its atexit
// destructor 0x142bb06b0.
SettingT<GameSettingCollection> sMenuDisplayAutosaveName("sMenuDisplayAutosaveName", "Autosave");
}   // namespace f4m_142a49170

// @f4 0x142a491d0
namespace f4m_142a491d0 {
// src: PC_PDB_2019 0x142a491d0: sMenuDisplayDayString. One definition, two functions: its dynamic initializer 0x142a491d0 and its atexit
// destructor 0x142bb06f0.
SettingT<GameSettingCollection> sMenuDisplayDayString("sMenuDisplayDayString", "Day");
}   // namespace f4m_142a491d0

// @f4 0x142a49230
namespace f4m_142a49230 {
// src: PC_PDB_2019 0x142a49230: sMenuDisplayExitsaveName. One definition, two functions: its dynamic initializer 0x142a49230 and its atexit
// destructor 0x142bb0730.
SettingT<GameSettingCollection> sMenuDisplayExitsaveName("sMenuDisplayExitsaveName", "Exitsave");
}   // namespace f4m_142a49230

// @f4 0x142a49290
namespace f4m_142a49290 {
// src: PC_PDB_2019 0x142a49290: sMenuDisplayLevelString. One definition, two functions: its dynamic initializer 0x142a49290 and its atexit
// destructor 0x142bb0770.
SettingT<GameSettingCollection> sMenuDisplayLevelString("sMenuDisplayLevelString", "Level");
}   // namespace f4m_142a49290

// @f4 0x142a492f0
namespace f4m_142a492f0 {
// src: PC_PDB_2019 0x142a492f0: sMenuDisplayNewSave. One definition, two functions: its dynamic initializer 0x142a492f0 and its atexit
// destructor 0x142bb07b0.
SettingT<GameSettingCollection> sMenuDisplayNewSave("sMenuDisplayNewSave", "New Save");
}   // namespace f4m_142a492f0

// @f4 0x142a49350
namespace f4m_142a49350 {
// src: PC_PDB_2019 0x142a49350: sMenuDisplayNoSaves. One definition, two functions: its dynamic initializer 0x142a49350 and its atexit
// destructor 0x142bb07f0.
SettingT<GameSettingCollection> sMenuDisplayNoSaves("sMenuDisplayNoSaves", "No saved games.");
}   // namespace f4m_142a49350

// @f4 0x142a493b0
namespace f4m_142a493b0 {
// src: PC_PDB_2019 0x142a493b0: sMenuDisplayPlayTime. One definition, two functions: its dynamic initializer 0x142a493b0 and its atexit
// destructor 0x142bb0830.
SettingT<GameSettingCollection> sMenuDisplayPlayTime("sMenuDisplayPlayTime", "Play Time");
}   // namespace f4m_142a493b0

// @f4 0x142a49410
namespace f4m_142a49410 {
// src: PC_PDB_2019 0x142a49410: sMenuDisplayQuicksaveName. One definition, two functions: its dynamic initializer 0x142a49410 and its atexit
// destructor 0x142bb0870.
SettingT<GameSettingCollection> sMenuDisplayQuicksaveName("sMenuDisplayQuicksaveName", "Quicksave");
}   // namespace f4m_142a49410

// @f4 0x142a49470
namespace f4m_142a49470 {
// src: PC_PDB_2019 0x142a49470: sMenuDisplaySave. One definition, two functions: its dynamic initializer 0x142a49470 and its atexit
// destructor 0x142bb08b0.
SettingT<GameSettingCollection> sMenuDisplaySave("sMenuDisplaySave", "Save");
}   // namespace f4m_142a49470

// @f4 0x142a494d0
namespace f4m_142a494d0 {
// src: PC_PDB_2019 0x142a494d0: sMenuDisplayShortXBoxSaveMessage. One definition, two functions: its dynamic initializer 0x142a494d0 and its atexit
// destructor 0x142bb08f0.
SettingT<GameSettingCollection> sMenuDisplayShortXBoxSaveMessage("sMenuDisplayShortXBoxSaveMessage", "Saving...");
}   // namespace f4m_142a494d0

// @f4 0x142a49530
namespace f4m_142a49530 {
// src: PC_PDB_2019 0x142a49530: sMenuDisplayUnknownLocationString. One definition, two functions: its dynamic initializer 0x142a49530 and its atexit
// destructor 0x142bb0930.
SettingT<GameSettingCollection> sMenuDisplayUnknownLocationString("sMenuDisplayUnknownLocationString", "Unknown Location");
}   // namespace f4m_142a49530

// @f4 0x142a49590
namespace f4m_142a49590 {
// src: PC_PDB_2019 0x142a49590: sMenuDisplayXBoxSaveMessage. One definition, two functions: its dynamic initializer 0x142a49590 and its atexit
// destructor 0x142bb0970.
SettingT<GameSettingCollection> sMenuDisplayXBoxSaveMessage("sMenuDisplayXBoxSaveMessage", "Saving content. Please don't turn off your console.");
}   // namespace f4m_142a49590

// @f4 0x142a495f0
namespace f4m_142a495f0 {
// src: PC_PDB_2019 0x142a495f0: sMisc. One definition, two functions: its dynamic initializer 0x142a495f0 and its atexit
// destructor 0x142bb09b0.
SettingT<GameSettingCollection> sMisc("sMisc", "MISC");
}   // namespace f4m_142a495f0

// @f4 0x142a49650
namespace f4m_142a49650 {
// src: PC_PDB_2019 0x142a49650: sMiscConstantEffect. One definition, two functions: its dynamic initializer 0x142a49650 and its atexit
// destructor 0x142bb09f0.
SettingT<GameSettingCollection> sMiscConstantEffect("sMiscConstantEffect", "Constant Effect");
}   // namespace f4m_142a49650

// @f4 0x142a496b0
namespace f4m_142a496b0 {
// src: PC_PDB_2019 0x142a496b0: sMiscPlayerDeadLoadOption. One definition, two functions: its dynamic initializer 0x142a496b0 and its atexit
// destructor 0x142bb0a30.
SettingT<GameSettingCollection> sMiscPlayerDeadLoadOption("sMiscPlayerDeadLoadOption", "Reload");
}   // namespace f4m_142a496b0

// @f4 0x142a49710
namespace f4m_142a49710 {
// src: PC_PDB_2019 0x142a49710: sMiscPlayerDeadMenuOption. One definition, two functions: its dynamic initializer 0x142a49710 and its atexit
// destructor 0x142bb0a70.
SettingT<GameSettingCollection> sMiscPlayerDeadMenuOption("sMiscPlayerDeadMenuOption", "Main Menu");
}   // namespace f4m_142a49710

// @f4 0x142a49770
namespace f4m_142a49770 {
// src: PC_PDB_2019 0x142a49770: sMiscPlayerDeadMessage. One definition, two functions: its dynamic initializer 0x142a49770 and its atexit
// destructor 0x142bb0ab0.
SettingT<GameSettingCollection> sMiscPlayerDeadMessage("sMiscPlayerDeadMessage", "Reloading the most recent save game");
}   // namespace f4m_142a49770

// @f4 0x142a497d0
namespace f4m_142a497d0 {
// src: PC_PDB_2019 0x142a497d0: sMiscQuestDescription. One definition, two functions: its dynamic initializer 0x142a497d0 and its atexit
// destructor 0x142bb0af0.
SettingT<GameSettingCollection> sMiscQuestDescription("sMiscQuestDescription", "Miscellaneous quests!");
}   // namespace f4m_142a497d0

// @f4 0x142a49830
namespace f4m_142a49830 {
// src: PC_PDB_2019 0x142a49830: sMiscQuestName. One definition, two functions: its dynamic initializer 0x142a49830 and its atexit
// destructor 0x142bb0b30.
SettingT<GameSettingCollection> sMiscQuestName("sMiscQuestName", "Miscellaneous");
}   // namespace f4m_142a49830

// @f4 0x142a49890
namespace f4m_142a49890 {
// src: PC_PDB_2019 0x142a49890: sMiscUnknownEffect. One definition, two functions: its dynamic initializer 0x142a49890 and its atexit
// destructor 0x142bb0b70.
SettingT<GameSettingCollection> sMiscUnknownEffect("sMiscUnknownEffect", "(Unknown Effect)");
}   // namespace f4m_142a49890

// @f4 0x142a498f0
namespace f4m_142a498f0 {
// src: PC_PDB_2019 0x142a498f0: sMissingImage. One definition, two functions: its dynamic initializer 0x142a498f0 and its atexit
// destructor 0x142bb0bb0.
SettingT<GameSettingCollection> sMissingImage("sMissingImage", "Data\\Textures\\Interface\\Shared\\missing_image.dds");
}   // namespace f4m_142a498f0

// @f4 0x142a49950
namespace f4m_142a49950 {
// src: PC_PDB_2019 0x142a49950: sMissingName. One definition, two functions: its dynamic initializer 0x142a49950 and its atexit
// destructor 0x142bb0bf0.
SettingT<GameSettingCollection> sMissingName("sMissingName", "[Missing Name]");
}   // namespace f4m_142a49950

// @f4 0x142a499b0
namespace f4m_142a499b0 {
// src: PC_PDB_2019 0x142a499b0: sModMenuCannotBuild. One definition, two functions: its dynamic initializer 0x142a499b0 and its atexit
// destructor 0x142bb0c30.
SettingT<GameSettingCollection> sModMenuCannotBuild("sModMenuCannotBuild", "Requirements not met.");
}   // namespace f4m_142a499b0

// @f4 0x142a49a10
namespace f4m_142a49a10 {
// src: PC_PDB_2019 0x142a49a10: sModMenuCannotDetach. One definition, two functions: its dynamic initializer 0x142a49a10 and its atexit
// destructor 0x142bb0c70.
SettingT<GameSettingCollection> sModMenuCannotDetach("sModMenuCannotDetach", "Mod cannot be detached.");
}   // namespace f4m_142a49a10

// @f4 0x142a49a70
namespace f4m_142a49a70 {
// src: PC_PDB_2019 0x142a49a70: sModMenuNoArmorToMod. One definition, two functions: its dynamic initializer 0x142a49a70 and its atexit
// destructor 0x142bb0cb0.
SettingT<GameSettingCollection> sModMenuNoArmorToMod("sModMenuNoArmorToMod", "You have no armor to modify.");
}   // namespace f4m_142a49a70

// @f4 0x142a49ad0
namespace f4m_142a49ad0 {
// src: PC_PDB_2019 0x142a49ad0: sModMenuNoPowerArmorToMod. One definition, two functions: its dynamic initializer 0x142a49ad0 and its atexit
// destructor 0x142bb0cf0.
SettingT<GameSettingCollection> sModMenuNoPowerArmorToMod("sModMenuNoPowerArmorToMod", "No pieces equipped on Power Armor to modify.");
}   // namespace f4m_142a49ad0

// @f4 0x142a49b30
namespace f4m_142a49b30 {
// src: PC_PDB_2019 0x142a49b30: sModMenuNoWeaponsToMod. One definition, two functions: its dynamic initializer 0x142a49b30 and its atexit
// destructor 0x142bb0d30.
SettingT<GameSettingCollection> sModMenuNoWeaponsToMod("sModMenuNoWeaponsToMod", "You have no weapons to modify.");
}   // namespace f4m_142a49b30

// @f4 0x142a49b90
namespace f4m_142a49b90 {
// src: PC_PDB_2019 0x142a49b90: sModMenuNone. One definition, two functions: its dynamic initializer 0x142a49b90 and its atexit
// destructor 0x142bb0d70.
SettingT<GameSettingCollection> sModMenuNone("sModMenuNone", "None");
}   // namespace f4m_142a49b90

// @f4 0x142a49bf0
namespace f4m_142a49bf0 {
// src: PC_PDB_2019 0x142a49bf0: sModdedString. One definition, two functions: its dynamic initializer 0x142a49bf0 and its atexit
// destructor 0x142bb0db0.
SettingT<GameSettingCollection> sModdedString("sModdedString", "Modded");
}   // namespace f4m_142a49bf0

// @f4 0x142a49c50
namespace f4m_142a49c50 {
// src: PC_PDB_2019 0x142a49c50: sMustBuildBaseBot. One definition, two functions: its dynamic initializer 0x142a49c50 and its atexit
// destructor 0x142bb0df0.
SettingT<GameSettingCollection> sMustBuildBaseBot("sMustBuildBaseBot", "You must build the base bot first");
}   // namespace f4m_142a49c50

// @f4 0x142a49cb0
namespace f4m_142a49cb0 {
// src: PC_PDB_2019 0x142a49cb0: sName. One definition, two functions: its dynamic initializer 0x142a49cb0 and its atexit
// destructor 0x142bb0e30.
SettingT<GameSettingCollection> sName("sName", "Name");
}   // namespace f4m_142a49cb0

// @f4 0x142a49d10
namespace f4m_142a49d10 {
// src: PC_PDB_2019 0x142a49d10: sNext. One definition, two functions: its dynamic initializer 0x142a49d10 and its atexit
// destructor 0x142bb0e70.
SettingT<GameSettingCollection> sNext("sNext", "Next");
}   // namespace f4m_142a49d10

// @f4 0x142a49d70
namespace f4m_142a49d70 {
// src: PC_PDB_2019 0x142a49d70: sNextRankAvailableText. One definition, two functions: its dynamic initializer 0x142a49d70 and its atexit
// destructor 0x142bb0eb0.
SettingT<GameSettingCollection> sNextRankAvailableText("sNextRankAvailableText", "NEXT RANK AVAILABLE!");
}   // namespace f4m_142a49d70

// @f4 0x142a49dd0
namespace f4m_142a49dd0 {
// src: PC_PDB_2019 0x142a49dd0: sNo. One definition, two functions: its dynamic initializer 0x142a49dd0 and its atexit
// destructor 0x142bb0ef0.
SettingT<GameSettingCollection> sNo("sNo", "No");
}   // namespace f4m_142a49dd0

// @f4 0x142a49e30
namespace f4m_142a49e30 {
// src: PC_PDB_2019 0x142a49e30: sNoAmmo. One definition, two functions: its dynamic initializer 0x142a49e30 and its atexit
// destructor 0x142bb0f30.
SettingT<GameSettingCollection> sNoAmmo("sNoAmmo", "Missing required ammo.");
}   // namespace f4m_142a49e30

// @f4 0x142a49e90
namespace f4m_142a49e90 {
// src: PC_PDB_2019 0x142a49e90: sNoChildUse. One definition, two functions: its dynamic initializer 0x142a49e90 and its atexit
// destructor 0x142bb0f70.
SettingT<GameSettingCollection> sNoChildUse("sNoChildUse", "Children cannot use that.");
}   // namespace f4m_142a49e90

// @f4 0x142a49ef0
namespace f4m_142a49ef0 {
// src: PC_PDB_2019 0x142a49ef0: sNoEatItem. One definition, two functions: its dynamic initializer 0x142a49ef0 and its atexit
// destructor 0x142bb0fb0.
SettingT<GameSettingCollection> sNoEatItem("sNoEatItem", "You shouldn't eat that.");
}   // namespace f4m_142a49ef0

// @f4 0x142a49f50
namespace f4m_142a49f50 {
// src: PC_PDB_2019 0x142a49f50: sNoEatQuestItem. One definition, two functions: its dynamic initializer 0x142a49f50 and its atexit
// destructor 0x142bb0ff0.
SettingT<GameSettingCollection> sNoEatQuestItem("sNoEatQuestItem", "You can not eat quest items.");
}   // namespace f4m_142a49f50

// @f4 0x142a49fb0
namespace f4m_142a49fb0 {
// src: PC_PDB_2019 0x142a49fb0: sNoFastTravelAlarm. One definition, two functions: its dynamic initializer 0x142a49fb0 and its atexit
// destructor 0x142bb1030.
SettingT<GameSettingCollection> sNoFastTravelAlarm("sNoFastTravelAlarm", "You cannot fast travel while guards are pursuing you.");
}   // namespace f4m_142a49fb0
