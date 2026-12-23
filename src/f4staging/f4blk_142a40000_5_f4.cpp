// src/f4staging/f4blk_142a40000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a45030
namespace f4m_142a45030 {
// src: PC_PDB_2019 0x142a45030: sEnchantInsufficientCharge. One definition, two functions: its dynamic initializer 0x142a45030 and its atexit
// destructor 0x142badb30.
SettingT<GameSettingCollection> sEnchantInsufficientCharge("sEnchantInsufficientCharge", "Insufficient charge for enchantment");
}   // namespace f4m_142a45030

// @f4 0x142a45090
namespace f4m_142a45090 {
// src: PC_PDB_2019 0x142a45090: sEnchantItem. One definition, two functions: its dynamic initializer 0x142a45090 and its atexit
// destructor 0x142badb70.
SettingT<GameSettingCollection> sEnchantItem("sEnchantItem", "Enchant item?");
}   // namespace f4m_142a45090

// @f4 0x142a450f0
namespace f4m_142a450f0 {
// src: PC_PDB_2019 0x142a450f0: sEnchantMenuDescription. One definition, two functions: its dynamic initializer 0x142a450f0 and its atexit
// destructor 0x142badbb0.
SettingT<GameSettingCollection> sEnchantMenuDescription("sEnchantMenuDescription", "Choose an item to destroy and learn its Enchantment, or combine an Item, Enchantment, and Soul Gem to create magic items");
}   // namespace f4m_142a450f0

// @f4 0x142a45150
namespace f4m_142a45150 {
// src: PC_PDB_2019 0x142a45150: sEnchantMustChooseItems. One definition, two functions: its dynamic initializer 0x142a45150 and its atexit
// destructor 0x142badbf0.
SettingT<GameSettingCollection> sEnchantMustChooseItems("sEnchantMustChooseItems", "Choose an item, enchantment, and soul gem");
}   // namespace f4m_142a45150

// @f4 0x142a451b0
namespace f4m_142a451b0 {
// src: PC_PDB_2019 0x142a451b0: sEnchanting. One definition, two functions: its dynamic initializer 0x142a451b0 and its atexit
// destructor 0x142badc30.
SettingT<GameSettingCollection> sEnchanting("sEnchanting", "Enchanting");
}   // namespace f4m_142a451b0

// @f4 0x142a45210
namespace f4m_142a45210 {
// src: PC_PDB_2019 0x142a45210: sEnchantment. One definition, two functions: its dynamic initializer 0x142a45210 and its atexit
// destructor 0x142badc70.
SettingT<GameSettingCollection> sEnchantment("sEnchantment", "Enchantment");
}   // namespace f4m_142a45210

// @f4 0x142a45270
namespace f4m_142a45270 {
// src: PC_PDB_2019 0x142a45270: sEnchantmentKnown. One definition, two functions: its dynamic initializer 0x142a45270 and its atexit
// destructor 0x142badcb0.
SettingT<GameSettingCollection> sEnchantmentKnown("sEnchantmentKnown", "The enchantment on this item is already known");
}   // namespace f4m_142a45270

// @f4 0x142a452d0
namespace f4m_142a452d0 {
// src: PC_PDB_2019 0x142a452d0: sEnchantmentsLearned. One definition, two functions: its dynamic initializer 0x142a452d0 and its atexit
// destructor 0x142badcf0.
SettingT<GameSettingCollection> sEnchantmentsLearned("sEnchantmentsLearned", "You learned the %s enchantment from destroying this item.");
}   // namespace f4m_142a452d0

// @f4 0x142a45330
namespace f4m_142a45330 {
// src: PC_PDB_2019 0x142a45330: sEnterItemName. One definition, two functions: its dynamic initializer 0x142a45330 and its atexit
// destructor 0x142badd30.
SettingT<GameSettingCollection> sEnterItemName("sEnterItemName", "Enter Item Name");
}   // namespace f4m_142a45330

// @f4 0x142a45390
namespace f4m_142a45390 {
// src: PC_PDB_2019 0x142a45390: sEnterName. One definition, two functions: its dynamic initializer 0x142a45390 and its atexit
// destructor 0x142badd70.
SettingT<GameSettingCollection> sEnterName("sEnterName", "Enter character name.");
}   // namespace f4m_142a45390

// @f4 0x142a453f0
namespace f4m_142a453f0 {
// src: PC_PDB_2019 0x142a453f0: sEnterNameGeneric. One definition, two functions: its dynamic initializer 0x142a453f0 and its atexit
// destructor 0x142baddb0.
SettingT<GameSettingCollection> sEnterNameGeneric("sEnterNameGeneric", "Enter name.");
}   // namespace f4m_142a453f0

// @f4 0x142a45450
namespace f4m_142a45450 {
// src: PC_PDB_2019 0x142a45450: sEquipItemOnPlayer. One definition, two functions: its dynamic initializer 0x142a45450 and its atexit
// destructor 0x142baddf0.
SettingT<GameSettingCollection> sEquipItemOnPlayer("sEquipItemOnPlayer", "was equipped.");
}   // namespace f4m_142a45450

// @f4 0x142a454b0
namespace f4m_142a454b0 {
// src: PC_PDB_2019 0x142a454b0: sEssentialCharacterDown. One definition, two functions: its dynamic initializer 0x142a454b0 and its atexit
// destructor 0x142bade30.
SettingT<GameSettingCollection> sEssentialCharacterDown("sEssentialCharacterDown", "is unconscious.");
}   // namespace f4m_142a454b0

// @f4 0x142a45510
namespace f4m_142a45510 {
// src: PC_PDB_2019 0x142a45510: sExit. One definition, two functions: its dynamic initializer 0x142a45510 and its atexit
// destructor 0x142bade70.
SettingT<GameSettingCollection> sExit("sExit", "Exit");
}   // namespace f4m_142a45510

// @f4 0x142a45570
namespace f4m_142a45570 {
// src: PC_PDB_2019 0x142a45570: sExitWorkbenchMenu. One definition, two functions: its dynamic initializer 0x142a45570 and its atexit
// destructor 0x142badeb0.
SettingT<GameSettingCollection> sExitWorkbenchMenu("sExitWorkbenchMenu", "Exit Workbench?");
}   // namespace f4m_142a45570

// @f4 0x142a455d0
namespace f4m_142a455d0 {
// src: PC_PDB_2019 0x142a455d0: sExitsaveAbbrev. One definition, two functions: its dynamic initializer 0x142a455d0 and its atexit
// destructor 0x142badef0.
SettingT<GameSettingCollection> sExitsaveAbbrev("sExitsaveAbbrev", "EXIT");
}   // namespace f4m_142a455d0

// @f4 0x142a45630
namespace f4m_142a45630 {
// src: PC_PDB_2019 0x142a45630: sExpert. One definition, two functions: its dynamic initializer 0x142a45630 and its atexit
// destructor 0x142badf30.
SettingT<GameSettingCollection> sExpert("sExpert", "Expert");
}   // namespace f4m_142a45630

// @f4 0x142a45690
namespace f4m_142a45690 {
// src: PC_PDB_2019 0x142a45690: sExpertDisplayName. One definition, two functions: its dynamic initializer 0x142a45690 and its atexit
// destructor 0x142badf70.
SettingT<GameSettingCollection> sExpertDisplayName("sExpertDisplayName", "Expert");
}   // namespace f4m_142a45690

// @f4 0x142a456f0
namespace f4m_142a456f0 {
// src: PC_PDB_2019 0x142a456f0: sFailedActivation. One definition, two functions: its dynamic initializer 0x142a456f0 and its atexit
// destructor 0x142badfb0.
SettingT<GameSettingCollection> sFailedActivation("sFailedActivation", "This object cannot be activated right now.");
}   // namespace f4m_142a456f0

// @f4 0x142a45750
namespace f4m_142a45750 {
// src: PC_PDB_2019 0x142a45750: sFalmer. One definition, two functions: its dynamic initializer 0x142a45750 and its atexit
// destructor 0x142badff0.
SettingT<GameSettingCollection> sFalmer("sFalmer", "FALMER");
}   // namespace f4m_142a45750

// @f4 0x142a457b0
namespace f4m_142a457b0 {
// src: PC_PDB_2019 0x142a457b0: sFastTravelNoTravelHealthDamage. One definition, two functions: its dynamic initializer 0x142a457b0 and its atexit
// destructor 0x142bae030.
SettingT<GameSettingCollection> sFastTravelNoTravelHealthDamage("sFastTravelNoTravelHealthDamage", "You can't fast travel while taking health damage");
}   // namespace f4m_142a457b0

// @f4 0x142a45810
namespace f4m_142a45810 {
// src: PC_PDB_2019 0x142a45810: sFatigueWarningString. One definition, two functions: its dynamic initializer 0x142a45810 and its atexit
// destructor 0x142bae070.
SettingT<GameSettingCollection> sFatigueWarningString("sFatigueWarningString", "+FATIGUE");
}   // namespace f4m_142a45810

// @f4 0x142a45870
namespace f4m_142a45870 {
// src: PC_PDB_2019 0x142a45870: sFavoriteComponents. One definition, two functions: its dynamic initializer 0x142a45870 and its atexit
// destructor 0x142bae0b0.
SettingT<GameSettingCollection> sFavoriteComponents("sFavoriteComponents", "TAG FOR SEARCH");
}   // namespace f4m_142a45870

// @f4 0x142a458d0
namespace f4m_142a458d0 {
// src: PC_PDB_2019 0x142a458d0: sFavorites. One definition, two functions: its dynamic initializer 0x142a458d0 and its atexit
// destructor 0x142bae0f0.
SettingT<GameSettingCollection> sFavorites("sFavorites", "FAVORITES");
}   // namespace f4m_142a458d0

// @f4 0x142a45930
namespace f4m_142a45930 {
// src: PC_PDB_2019 0x142a45930: sFileNotFound. One definition, two functions: its dynamic initializer 0x142a45930 and its atexit
// destructor 0x142bae130.
SettingT<GameSettingCollection> sFileNotFound("sFileNotFound", "File does not exist");
}   // namespace f4m_142a45930

// @f4 0x142a45990
namespace f4m_142a45990 {
// src: PC_PDB_2019 0x142a45990: sFindingContentMessage. One definition, two functions: its dynamic initializer 0x142a45990 and its atexit
// destructor 0x142bae170.
SettingT<GameSettingCollection> sFindingContentMessage("sFindingContentMessage", "Looking for content.  Please wait.");
}   // namespace f4m_142a45990

// @f4 0x142a459f0
namespace f4m_142a459f0 {
// src: PC_PDB_2019 0x142a459f0: sFood. One definition, two functions: its dynamic initializer 0x142a459f0 and its atexit
// destructor 0x142bae1b0.
SettingT<GameSettingCollection> sFood("sFood", "FOOD");
}   // namespace f4m_142a459f0

// @f4 0x142a45a50
namespace f4m_142a45a50 {
// src: PC_PDB_2019 0x142a45a50: sFor. One definition, two functions: its dynamic initializer 0x142a45a50 and its atexit
// destructor 0x142bae1f0.
SettingT<GameSettingCollection> sFor("sFor", "for");
}   // namespace f4m_142a45a50

// @f4 0x142a45ab0
namespace f4m_142a45ab0 {
// src: PC_PDB_2019 0x142a45ab0: sFullHealth. One definition, two functions: its dynamic initializer 0x142a45ab0 and its atexit
// destructor 0x142bae230.
SettingT<GameSettingCollection> sFullHealth("sFullHealth", "You are already at full health.");
}   // namespace f4m_142a45ab0

// @f4 0x142a45b10
namespace f4m_142a45b10 {
// src: PC_PDB_2019 0x142a45b10: sFurnitureSleep. One definition, two functions: its dynamic initializer 0x142a45b10 and its atexit
// destructor 0x142bae270.
SettingT<GameSettingCollection> sFurnitureSleep("sFurnitureSleep", "Sleep");
}   // namespace f4m_142a45b10

// @f4 0x142a45b70
namespace f4m_142a45b70 {
// src: PC_PDB_2019 0x142a45b70: sGlass. One definition, two functions: its dynamic initializer 0x142a45b70 and its atexit
// destructor 0x142bae2b0.
SettingT<GameSettingCollection> sGlass("sGlass", "GLASS");
}   // namespace f4m_142a45b70

// @f4 0x142a45bd0
namespace f4m_142a45bd0 {
// src: PC_PDB_2019 0x142a45bd0: sGold. One definition, two functions: its dynamic initializer 0x142a45bd0 and its atexit
// destructor 0x142bae2f0.
SettingT<GameSettingCollection> sGold("sGold", "gold");
}   // namespace f4m_142a45bd0

// @f4 0x142a45c30
namespace f4m_142a45c30 {
// src: PC_PDB_2019 0x142a45c30: sGotAwayWithStealing. One definition, two functions: its dynamic initializer 0x142a45c30 and its atexit
// destructor 0x142bae330.
SettingT<GameSettingCollection> sGotAwayWithStealing("sGotAwayWithStealing", "got away with stealing");
}   // namespace f4m_142a45c30

// @f4 0x142a45c90
namespace f4m_142a45c90 {
// src: PC_PDB_2019 0x142a45c90: sHUDArmorRating. One definition, two functions: its dynamic initializer 0x142a45c90 and its atexit
// destructor 0x142bae370.
SettingT<GameSettingCollection> sHUDArmorRating("sHUDArmorRating", "ARMOR RATING");
}   // namespace f4m_142a45c90

// @f4 0x142a45cf0
namespace f4m_142a45cf0 {
// src: PC_PDB_2019 0x142a45cf0: sHUDCommandAssign. One definition, two functions: its dynamic initializer 0x142a45cf0 and its atexit
// destructor 0x142bae3b0.
SettingT<GameSettingCollection> sHUDCommandAssign("sHUDCommandAssign", "Assign");
}   // namespace f4m_142a45cf0

// @f4 0x142a45d50
namespace f4m_142a45d50 {
// src: PC_PDB_2019 0x142a45d50: sHUDCommandAttack. One definition, two functions: its dynamic initializer 0x142a45d50 and its atexit
// destructor 0x142bae3f0.
SettingT<GameSettingCollection> sHUDCommandAttack("sHUDCommandAttack", "Attack");
}   // namespace f4m_142a45d50

// @f4 0x142a45db0
namespace f4m_142a45db0 {
// src: PC_PDB_2019 0x142a45db0: sHUDCommandCall. One definition, two functions: its dynamic initializer 0x142a45db0 and its atexit
// destructor 0x142bae430.
SettingT<GameSettingCollection> sHUDCommandCall("sHUDCommandCall", "Command");
}   // namespace f4m_142a45db0

// @f4 0x142a45e10
namespace f4m_142a45e10 {
// src: PC_PDB_2019 0x142a45e10: sHUDCommandDrink. One definition, two functions: its dynamic initializer 0x142a45e10 and its atexit
// destructor 0x142bae470.
SettingT<GameSettingCollection> sHUDCommandDrink("sHUDCommandDrink", "Drink Water");
}   // namespace f4m_142a45e10

// @f4 0x142a45e70
namespace f4m_142a45e70 {
// src: PC_PDB_2019 0x142a45e70: sHUDCommandEnter. One definition, two functions: its dynamic initializer 0x142a45e70 and its atexit
// destructor 0x142bae4b0.
SettingT<GameSettingCollection> sHUDCommandEnter("sHUDCommandEnter", "Enter");
}   // namespace f4m_142a45e70

// @f4 0x142a45ed0
namespace f4m_142a45ed0 {
// src: PC_PDB_2019 0x142a45ed0: sHUDCommandFollow. One definition, two functions: its dynamic initializer 0x142a45ed0 and its atexit
// destructor 0x142bae4f0.
SettingT<GameSettingCollection> sHUDCommandFollow("sHUDCommandFollow", "Follow");
}   // namespace f4m_142a45ed0

// @f4 0x142a45f30
namespace f4m_142a45f30 {
// src: PC_PDB_2019 0x142a45f30: sHUDCommandHeal. One definition, two functions: its dynamic initializer 0x142a45f30 and its atexit
// destructor 0x142bae530.
SettingT<GameSettingCollection> sHUDCommandHeal("sHUDCommandHeal", "Stimpak");
}   // namespace f4m_142a45f30

// @f4 0x142a45f90
namespace f4m_142a45f90 {
// src: PC_PDB_2019 0x142a45f90: sHUDCommandInspect. One definition, two functions: its dynamic initializer 0x142a45f90 and its atexit
// destructor 0x142bae570.
SettingT<GameSettingCollection> sHUDCommandInspect("sHUDCommandInspect", "Inspect");
}   // namespace f4m_142a45f90

// @f4 0x142a45ff0
namespace f4m_142a45ff0 {
// src: PC_PDB_2019 0x142a45ff0: sHUDCommandInspectChair. One definition, two functions: its dynamic initializer 0x142a45ff0 and its atexit
// destructor 0x142bae5b0.
SettingT<GameSettingCollection> sHUDCommandInspectChair("sHUDCommandInspectChair", "Sit");
}   // namespace f4m_142a45ff0
