// src/f4staging/f4blk_142ba0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bad030
namespace f4m_142bad030 {
// src: PC_PDB_2019 0x142a43fb0: sCurrentLocation. One definition, two functions: its dynamic initializer 0x142a43fb0 and its atexit
// destructor 0x142bad030.
SettingT<GameSettingCollection> sCurrentLocation("sCurrentLocation", "Current Location");
}   // namespace f4m_142bad030

// @f4 0x142bad070
namespace f4m_142bad070 {
// src: PC_PDB_2019 0x142a44010: sCurrentObjective. One definition, two functions: its dynamic initializer 0x142a44010 and its atexit
// destructor 0x142bad070.
SettingT<GameSettingCollection> sCurrentObjective("sCurrentObjective", "CURRENT OBJECTIVE");
}   // namespace f4m_142bad070

// @f4 0x142bad0b0
namespace f4m_142bad0b0 {
// src: PC_PDB_2019 0x142a44070: sCursorFilename. One definition, two functions: its dynamic initializer 0x142a44070 and its atexit
// destructor 0x142bad0b0.
SettingT<GameSettingCollection> sCursorFilename("sCursorFilename", "Interface\\Icons\\Misc\\cursor.dds");
}   // namespace f4m_142bad0b0

// @f4 0x142bad0f0
namespace f4m_142bad0f0 {
// src: PC_PDB_2019 0x142a440d0: sDaedric. One definition, two functions: its dynamic initializer 0x142a440d0 and its atexit
// destructor 0x142bad0f0.
SettingT<GameSettingCollection> sDaedric("sDaedric", "DAEDRIC");
}   // namespace f4m_142bad0f0

// @f4 0x142bad130
namespace f4m_142bad130 {
// src: PC_PDB_2019 0x142a44130: sDamage. One definition, two functions: its dynamic initializer 0x142a44130 and its atexit
// destructor 0x142bad130.
SettingT<GameSettingCollection> sDamage("sDamage", "Damage");
}   // namespace f4m_142bad130

// @f4 0x142bad170
namespace f4m_142bad170 {
// src: PC_PDB_2019 0x142a44190: sDefaultMessage. One definition, two functions: its dynamic initializer 0x142a44190 and its atexit
// destructor 0x142bad170.
SettingT<GameSettingCollection> sDefaultMessage("sDefaultMessage", "DEFAULT MESSAGE TEXT");
}   // namespace f4m_142bad170

// @f4 0x142bad1b0
namespace f4m_142bad1b0 {
// src: PC_PDB_2019 0x142a441f0: sDefaultPlayerName. One definition, two functions: its dynamic initializer 0x142a441f0 and its atexit
// destructor 0x142bad1b0.
SettingT<GameSettingCollection> sDefaultPlayerName("sDefaultPlayerName", "Player Name");
}   // namespace f4m_142bad1b0

// @f4 0x142bad1f0
namespace f4m_142bad1f0 {
// src: PC_PDB_2019 0x142a44250: sDeleteSaveGame. One definition, two functions: its dynamic initializer 0x142a44250 and its atexit
// destructor 0x142bad1f0.
SettingT<GameSettingCollection> sDeleteSaveGame("sDeleteSaveGame", "Are you sure you want to delete this save game?");
}   // namespace f4m_142bad1f0

// @f4 0x142bad230
namespace f4m_142bad230 {
// src: PC_PDB_2019 0x142a442b0: sDeleteSuccessful. One definition, two functions: its dynamic initializer 0x142a442b0 and its atexit
// destructor 0x142bad230.
SettingT<GameSettingCollection> sDeleteSuccessful("sDeleteSuccessful", "Save game deleted.");
}   // namespace f4m_142bad230

// @f4 0x142bad270
namespace f4m_142bad270 {
// src: PC_PDB_2019 0x142a44310: sDestruction. One definition, two functions: its dynamic initializer 0x142a44310 and its atexit
// destructor 0x142bad270.
SettingT<GameSettingCollection> sDestruction("sDestruction", "DESTRUCTION");
}   // namespace f4m_142bad270

// @f4 0x142bad2b0
namespace f4m_142bad2b0 {
// src: PC_PDB_2019 0x142a44370: sDeviceRemoved. One definition, two functions: its dynamic initializer 0x142a44370 and its atexit
// destructor 0x142bad2b0.
SettingT<GameSettingCollection> sDeviceRemoved("sDeviceRemoved", "The save device you selected is no longer available.  You will need to select a new device the next time you save.  Until then, Autosave is disabled.");
}   // namespace f4m_142bad2b0

// @f4 0x142bad2f0
namespace f4m_142bad2f0 {
// src: PC_PDB_2019 0x142a443d0: sDialogResponseNegative. One definition, two functions: its dynamic initializer 0x142a443d0 and its atexit
// destructor 0x142bad2f0.
SettingT<GameSettingCollection> sDialogResponseNegative("sDialogResponseNegative", "Negative");
}   // namespace f4m_142bad2f0

// @f4 0x142bad330
namespace f4m_142bad330 {
// src: PC_PDB_2019 0x142a44430: sDialogResponseNeutral. One definition, two functions: its dynamic initializer 0x142a44430 and its atexit
// destructor 0x142bad330.
SettingT<GameSettingCollection> sDialogResponseNeutral("sDialogResponseNeutral", "Neutral");
}   // namespace f4m_142bad330

// @f4 0x142bad370
namespace f4m_142bad370 {
// src: PC_PDB_2019 0x142a44490: sDialogResponsePositive. One definition, two functions: its dynamic initializer 0x142a44490 and its atexit
// destructor 0x142bad370.
SettingT<GameSettingCollection> sDialogResponsePositive("sDialogResponsePositive", "Positive");
}   // namespace f4m_142bad370

// @f4 0x142bad3b0
namespace f4m_142bad3b0 {
// src: PC_PDB_2019 0x142a444f0: sDialogResponseQuestion. One definition, two functions: its dynamic initializer 0x142a444f0 and its atexit
// destructor 0x142bad3b0.
SettingT<GameSettingCollection> sDialogResponseQuestion("sDialogResponseQuestion", "Question");
}   // namespace f4m_142bad3b0

// @f4 0x142bad3f0
namespace f4m_142bad3f0 {
// src: PC_PDB_2019 0x142a44550: sDisableHelp. One definition, two functions: its dynamic initializer 0x142a44550 and its atexit
// destructor 0x142bad3f0.
SettingT<GameSettingCollection> sDisableHelp("sDisableHelp", "Disable Help");
}   // namespace f4m_142bad3f0

// @f4 0x142bad430
namespace f4m_142bad430 {
// src: PC_PDB_2019 0x142a445b0: sDisableXBoxController. One definition, two functions: its dynamic initializer 0x142a445b0 and its atexit
// destructor 0x142bad430.
SettingT<GameSettingCollection> sDisableXBoxController("sDisableXBoxController", "Please connect a controller to continue.");
}   // namespace f4m_142bad430

// @f4 0x142bad470
namespace f4m_142bad470 {
// src: PC_PDB_2019 0x142a44610: sDisarm. One definition, two functions: its dynamic initializer 0x142a44610 and its atexit
// destructor 0x142bad470.
SettingT<GameSettingCollection> sDisarm("sDisram", "Disarm");
}   // namespace f4m_142bad470

// @f4 0x142bad4b0
namespace f4m_142bad4b0 {
// src: PC_PDB_2019 0x142a44670: sDiscoveredEffects. One definition, two functions: its dynamic initializer 0x142a44670 and its atexit
// destructor 0x142bad4b0.
SettingT<GameSettingCollection> sDiscoveredEffects("sDiscoveredEffects", "Discovered effects");
}   // namespace f4m_142bad4b0

// @f4 0x142bad4f0
namespace f4m_142bad4f0 {
// src: PC_PDB_2019 0x142a446d0: sDiscoveredIngredientEffectEating. One definition, two functions: its dynamic initializer 0x142a446d0 and its atexit
// destructor 0x142bad4f0.
SettingT<GameSettingCollection> sDiscoveredIngredientEffectEating("sDiscoveredIngredientEffectEating", "%s discovered from %s");
}   // namespace f4m_142bad4f0

// @f4 0x142bad530
namespace f4m_142bad530 {
// src: PC_PDB_2019 0x142a44730: sDiscoveredText. One definition, two functions: its dynamic initializer 0x142a44730 and its atexit
// destructor 0x142bad530.
SettingT<GameSettingCollection> sDiscoveredText("sDiscoveredText", "Discovered");
}   // namespace f4m_142bad530

// @f4 0x142bad570
namespace f4m_142bad570 {
// src: PC_PDB_2019 0x142a44790: sDisenchant. One definition, two functions: its dynamic initializer 0x142a44790 and its atexit
// destructor 0x142bad570.
SettingT<GameSettingCollection> sDisenchant("sDisenchant", "Disenchant");
}   // namespace f4m_142bad570

// @f4 0x142bad5b0
namespace f4m_142bad5b0 {
// src: PC_PDB_2019 0x142a447f0: sDone. One definition, two functions: its dynamic initializer 0x142a447f0 and its atexit
// destructor 0x142bad5b0.
SettingT<GameSettingCollection> sDone("sDone", "Done");
}   // namespace f4m_142bad5b0

// @f4 0x142bad5f0
namespace f4m_142bad5f0 {
// src: PC_PDB_2019 0x142a44850: sDragon. One definition, two functions: its dynamic initializer 0x142a44850 and its atexit
// destructor 0x142bad5f0.
SettingT<GameSettingCollection> sDragon("sDragon", "DRAGON");
}   // namespace f4m_142bad5f0

// @f4 0x142bad630
namespace f4m_142bad630 {
// src: PC_PDB_2019 0x142a448b0: sDraugr. One definition, two functions: its dynamic initializer 0x142a448b0 and its atexit
// destructor 0x142bad630.
SettingT<GameSettingCollection> sDraugr("sDraugr", "DRAUGR");
}   // namespace f4m_142bad630

// @f4 0x142bad670
namespace f4m_142bad670 {
// src: PC_PDB_2019 0x142a44910: sDropQuestItemWarning. One definition, two functions: its dynamic initializer 0x142a44910 and its atexit
// destructor 0x142bad670.
SettingT<GameSettingCollection> sDropQuestItemWarning("sDropQuestItemWarning", "You cannot remove Quest Items from your Inventory.");
}   // namespace f4m_142bad670

// @f4 0x142bad6b0
namespace f4m_142bad6b0 {
// src: PC_PDB_2019 0x142a44970: sDungeonCleared. One definition, two functions: its dynamic initializer 0x142a44970 and its atexit
// destructor 0x142bad6b0.
SettingT<GameSettingCollection> sDungeonCleared("sDungeonCleared", "Dungeon Cleared!");
}   // namespace f4m_142bad6b0

// @f4 0x142bad6f0
namespace f4m_142bad6f0 {
// src: PC_PDB_2019 0x142a449d0: sDurationText. One definition, two functions: its dynamic initializer 0x142a449d0 and its atexit
// destructor 0x142bad6f0.
SettingT<GameSettingCollection> sDurationText("sDurationText", "Duration");
}   // namespace f4m_142bad6f0

// @f4 0x142bad730
namespace f4m_142bad730 {
// src: PC_PDB_2019 0x142a44a30: sDwarven. One definition, two functions: its dynamic initializer 0x142a44a30 and its atexit
// destructor 0x142bad730.
SettingT<GameSettingCollection> sDwarven("sDwarven", "DWARVEN");
}   // namespace f4m_142bad730

// @f4 0x142bad770
namespace f4m_142bad770 {
// src: PC_PDB_2019 0x142a44a90: sEbony. One definition, two functions: its dynamic initializer 0x142a44a90 and its atexit
// destructor 0x142bad770.
SettingT<GameSettingCollection> sEbony("sEbony", "EBONY");
}   // namespace f4m_142bad770

// @f4 0x142bad7b0
namespace f4m_142bad7b0 {
// src: PC_PDB_2019 0x142a44af0: sEffectAlreadyAdded. One definition, two functions: its dynamic initializer 0x142a44af0 and its atexit
// destructor 0x142bad7b0.
SettingT<GameSettingCollection> sEffectAlreadyAdded("sEffectAlreadyAdded", "Effect has already been added.  Edit the effect instead.");
}   // namespace f4m_142bad7b0

// @f4 0x142bad7f0
namespace f4m_142bad7f0 {
// src: PC_PDB_2019 0x142a44b50: sEffectsListDisplayHour. One definition, two functions: its dynamic initializer 0x142a44b50 and its atexit
// destructor 0x142bad7f0.
SettingT<GameSettingCollection> sEffectsListDisplayHour("sEffectsListDisplayHour", "hour");
}   // namespace f4m_142bad7f0

// @f4 0x142bad830
namespace f4m_142bad830 {
// src: PC_PDB_2019 0x142a44bb0: sEffectsListDisplayHours. One definition, two functions: its dynamic initializer 0x142a44bb0 and its atexit
// destructor 0x142bad830.
SettingT<GameSettingCollection> sEffectsListDisplayHours("sEffectsListDisplayHours", "hours");
}   // namespace f4m_142bad830

// @f4 0x142bad870
namespace f4m_142bad870 {
// src: PC_PDB_2019 0x142a44c10: sEffectsListDisplayMin. One definition, two functions: its dynamic initializer 0x142a44c10 and its atexit
// destructor 0x142bad870.
SettingT<GameSettingCollection> sEffectsListDisplayMin("sEffectsListDisplayMin", "min");
}   // namespace f4m_142bad870

// @f4 0x142bad8b0
namespace f4m_142bad8b0 {
// src: PC_PDB_2019 0x142a44c70: sEffectsListDisplayMins. One definition, two functions: its dynamic initializer 0x142a44c70 and its atexit
// destructor 0x142bad8b0.
SettingT<GameSettingCollection> sEffectsListDisplayMins("sEffectsListDisplayMins", "mins");
}   // namespace f4m_142bad8b0

// @f4 0x142bad8f0
namespace f4m_142bad8f0 {
// src: PC_PDB_2019 0x142a44cd0: sEffectsListDisplaySec. One definition, two functions: its dynamic initializer 0x142a44cd0 and its atexit
// destructor 0x142bad8f0.
SettingT<GameSettingCollection> sEffectsListDisplaySec("sEffectsListDisplaySec", "sec");
}   // namespace f4m_142bad8f0

// @f4 0x142bad930
namespace f4m_142bad930 {
// src: PC_PDB_2019 0x142a44d30: sEffectsListDisplaySecs. One definition, two functions: its dynamic initializer 0x142a44d30 and its atexit
// destructor 0x142bad930.
SettingT<GameSettingCollection> sEffectsListDisplaySecs("sEffectsListDisplaySecs", "secs");
}   // namespace f4m_142bad930

// @f4 0x142bad970
namespace f4m_142bad970 {
// src: PC_PDB_2019 0x142a44d90: sEffectsListDisplaySecsShort. One definition, two functions: its dynamic initializer 0x142a44d90 and its atexit
// destructor 0x142bad970.
SettingT<GameSettingCollection> sEffectsListDisplaySecsShort("sEffectsListDisplaySecsShort", "s");
}   // namespace f4m_142bad970

// @f4 0x142bad9b0
namespace f4m_142bad9b0 {
// src: PC_PDB_2019 0x142a44df0: sEjectTape. One definition, two functions: its dynamic initializer 0x142a44df0 and its atexit
// destructor 0x142bad9b0.
SettingT<GameSettingCollection> sEjectTape("sEjectTape", "Eject Holotape");
}   // namespace f4m_142bad9b0

// @f4 0x142bad9f0
namespace f4m_142bad9f0 {
// src: PC_PDB_2019 0x142a44e50: sElven. One definition, two functions: its dynamic initializer 0x142a44e50 and its atexit
// destructor 0x142bad9f0.
SettingT<GameSettingCollection> sElven("sElven", "ELVEN");
}   // namespace f4m_142bad9f0

// @f4 0x142bada30
namespace f4m_142bada30 {
// src: PC_PDB_2019 0x142a44eb0: sEmpty. One definition, two functions: its dynamic initializer 0x142a44eb0 and its atexit
// destructor 0x142bada30.
SettingT<GameSettingCollection> sEmpty("sEmpty", "Empty");
}   // namespace f4m_142bada30

// @f4 0x142bada70
namespace f4m_142bada70 {
// src: PC_PDB_2019 0x142a44f10: sEnableHelp. One definition, two functions: its dynamic initializer 0x142a44f10 and its atexit
// destructor 0x142bada70.
SettingT<GameSettingCollection> sEnableHelp("sEnableHelp", "Enable Help");
}   // namespace f4m_142bada70

// @f4 0x142badab0
namespace f4m_142badab0 {
// src: PC_PDB_2019 0x142a44f70: sEnchantArmorIncompatible. One definition, two functions: its dynamic initializer 0x142a44f70 and its atexit
// destructor 0x142badab0.
SettingT<GameSettingCollection> sEnchantArmorIncompatible("sEnchantArmorIncompatible", "Chosen enchantment cannot be applied to this item");
}   // namespace f4m_142badab0

// @f4 0x142badaf0
namespace f4m_142badaf0 {
// src: PC_PDB_2019 0x142a44fd0: sEnchantDeconstructMenuDescription. One definition, two functions: its dynamic initializer 0x142a44fd0 and its atexit
// destructor 0x142badaf0.
SettingT<GameSettingCollection> sEnchantDeconstructMenuDescription("sEnchantDeconstructMenuDescription", "Choose an item to destroy and learn its effects");
}   // namespace f4m_142badaf0

// @f4 0x142badb30
namespace f4m_142badb30 {
// src: PC_PDB_2019 0x142a45030: sEnchantInsufficientCharge. One definition, two functions: its dynamic initializer 0x142a45030 and its atexit
// destructor 0x142badb30.
SettingT<GameSettingCollection> sEnchantInsufficientCharge("sEnchantInsufficientCharge", "Insufficient charge for enchantment");
}   // namespace f4m_142badb30

// @f4 0x142badb70
namespace f4m_142badb70 {
// src: PC_PDB_2019 0x142a45090: sEnchantItem. One definition, two functions: its dynamic initializer 0x142a45090 and its atexit
// destructor 0x142badb70.
SettingT<GameSettingCollection> sEnchantItem("sEnchantItem", "Enchant item?");
}   // namespace f4m_142badb70

// @f4 0x142badbb0
namespace f4m_142badbb0 {
// src: PC_PDB_2019 0x142a450f0: sEnchantMenuDescription. One definition, two functions: its dynamic initializer 0x142a450f0 and its atexit
// destructor 0x142badbb0.
SettingT<GameSettingCollection> sEnchantMenuDescription("sEnchantMenuDescription", "Choose an item to destroy and learn its Enchantment, or combine an Item, Enchantment, and Soul Gem to create magic items");
}   // namespace f4m_142badbb0

// @f4 0x142badbf0
namespace f4m_142badbf0 {
// src: PC_PDB_2019 0x142a45150: sEnchantMustChooseItems. One definition, two functions: its dynamic initializer 0x142a45150 and its atexit
// destructor 0x142badbf0.
SettingT<GameSettingCollection> sEnchantMustChooseItems("sEnchantMustChooseItems", "Choose an item, enchantment, and soul gem");
}   // namespace f4m_142badbf0

// @f4 0x142badc30
namespace f4m_142badc30 {
// src: PC_PDB_2019 0x142a451b0: sEnchanting. One definition, two functions: its dynamic initializer 0x142a451b0 and its atexit
// destructor 0x142badc30.
SettingT<GameSettingCollection> sEnchanting("sEnchanting", "Enchanting");
}   // namespace f4m_142badc30

// @f4 0x142badc70
namespace f4m_142badc70 {
// src: PC_PDB_2019 0x142a45210: sEnchantment. One definition, two functions: its dynamic initializer 0x142a45210 and its atexit
// destructor 0x142badc70.
SettingT<GameSettingCollection> sEnchantment("sEnchantment", "Enchantment");
}   // namespace f4m_142badc70

// @f4 0x142badcb0
namespace f4m_142badcb0 {
// src: PC_PDB_2019 0x142a45270: sEnchantmentKnown. One definition, two functions: its dynamic initializer 0x142a45270 and its atexit
// destructor 0x142badcb0.
SettingT<GameSettingCollection> sEnchantmentKnown("sEnchantmentKnown", "The enchantment on this item is already known");
}   // namespace f4m_142badcb0

// @f4 0x142badcf0
namespace f4m_142badcf0 {
// src: PC_PDB_2019 0x142a452d0: sEnchantmentsLearned. One definition, two functions: its dynamic initializer 0x142a452d0 and its atexit
// destructor 0x142badcf0.
SettingT<GameSettingCollection> sEnchantmentsLearned("sEnchantmentsLearned", "You learned the %s enchantment from destroying this item.");
}   // namespace f4m_142badcf0

// @f4 0x142badd30
namespace f4m_142badd30 {
// src: PC_PDB_2019 0x142a45330: sEnterItemName. One definition, two functions: its dynamic initializer 0x142a45330 and its atexit
// destructor 0x142badd30.
SettingT<GameSettingCollection> sEnterItemName("sEnterItemName", "Enter Item Name");
}   // namespace f4m_142badd30

// @f4 0x142badd70
namespace f4m_142badd70 {
// src: PC_PDB_2019 0x142a45390: sEnterName. One definition, two functions: its dynamic initializer 0x142a45390 and its atexit
// destructor 0x142badd70.
SettingT<GameSettingCollection> sEnterName("sEnterName", "Enter character name.");
}   // namespace f4m_142badd70

// @f4 0x142baddb0
namespace f4m_142baddb0 {
// src: PC_PDB_2019 0x142a453f0: sEnterNameGeneric. One definition, two functions: its dynamic initializer 0x142a453f0 and its atexit
// destructor 0x142baddb0.
SettingT<GameSettingCollection> sEnterNameGeneric("sEnterNameGeneric", "Enter name.");
}   // namespace f4m_142baddb0

// @f4 0x142baddf0
namespace f4m_142baddf0 {
// src: PC_PDB_2019 0x142a45450: sEquipItemOnPlayer. One definition, two functions: its dynamic initializer 0x142a45450 and its atexit
// destructor 0x142baddf0.
SettingT<GameSettingCollection> sEquipItemOnPlayer("sEquipItemOnPlayer", "was equipped.");
}   // namespace f4m_142baddf0

// @f4 0x142bade30
namespace f4m_142bade30 {
// src: PC_PDB_2019 0x142a454b0: sEssentialCharacterDown. One definition, two functions: its dynamic initializer 0x142a454b0 and its atexit
// destructor 0x142bade30.
SettingT<GameSettingCollection> sEssentialCharacterDown("sEssentialCharacterDown", "is unconscious.");
}   // namespace f4m_142bade30

// @f4 0x142bade70
namespace f4m_142bade70 {
// src: PC_PDB_2019 0x142a45510: sExit. One definition, two functions: its dynamic initializer 0x142a45510 and its atexit
// destructor 0x142bade70.
SettingT<GameSettingCollection> sExit("sExit", "Exit");
}   // namespace f4m_142bade70

// @f4 0x142badeb0
namespace f4m_142badeb0 {
// src: PC_PDB_2019 0x142a45570: sExitWorkbenchMenu. One definition, two functions: its dynamic initializer 0x142a45570 and its atexit
// destructor 0x142badeb0.
SettingT<GameSettingCollection> sExitWorkbenchMenu("sExitWorkbenchMenu", "Exit Workbench?");
}   // namespace f4m_142badeb0

// @f4 0x142badef0
namespace f4m_142badef0 {
// src: PC_PDB_2019 0x142a455d0: sExitsaveAbbrev. One definition, two functions: its dynamic initializer 0x142a455d0 and its atexit
// destructor 0x142badef0.
SettingT<GameSettingCollection> sExitsaveAbbrev("sExitsaveAbbrev", "EXIT");
}   // namespace f4m_142badef0

// @f4 0x142badf30
namespace f4m_142badf30 {
// src: PC_PDB_2019 0x142a45630: sExpert. One definition, two functions: its dynamic initializer 0x142a45630 and its atexit
// destructor 0x142badf30.
SettingT<GameSettingCollection> sExpert("sExpert", "Expert");
}   // namespace f4m_142badf30

// @f4 0x142badf70
namespace f4m_142badf70 {
// src: PC_PDB_2019 0x142a45690: sExpertDisplayName. One definition, two functions: its dynamic initializer 0x142a45690 and its atexit
// destructor 0x142badf70.
SettingT<GameSettingCollection> sExpertDisplayName("sExpertDisplayName", "Expert");
}   // namespace f4m_142badf70

// @f4 0x142badfb0
namespace f4m_142badfb0 {
// src: PC_PDB_2019 0x142a456f0: sFailedActivation. One definition, two functions: its dynamic initializer 0x142a456f0 and its atexit
// destructor 0x142badfb0.
SettingT<GameSettingCollection> sFailedActivation("sFailedActivation", "This object cannot be activated right now.");
}   // namespace f4m_142badfb0

// @f4 0x142badff0
namespace f4m_142badff0 {
// src: PC_PDB_2019 0x142a45750: sFalmer. One definition, two functions: its dynamic initializer 0x142a45750 and its atexit
// destructor 0x142badff0.
SettingT<GameSettingCollection> sFalmer("sFalmer", "FALMER");
}   // namespace f4m_142badff0
