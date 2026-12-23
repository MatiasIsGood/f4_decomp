// src/f4staging/f4blk_142ba0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bac030
namespace f4m_142bac030 {
// src: PC_PDB_2019 0x142a427b0: sBack. One definition, two functions: its dynamic initializer 0x142a427b0 and its atexit
// destructor 0x142bac030.
SettingT<GameSettingCollection> sBack("sBack", "Back");
}   // namespace f4m_142bac030

// @f4 0x142bac070
namespace f4m_142bac070 {
// src: PC_PDB_2019 0x142a42810: sBaseBot. One definition, two functions: its dynamic initializer 0x142a42810 and its atexit
// destructor 0x142bac070.
SettingT<GameSettingCollection> sBaseBot("sBaseBot", "Construct new bot.");
}   // namespace f4m_142bac070

// @f4 0x142bac0b0
namespace f4m_142bac0b0 {
// src: PC_PDB_2019 0x142a42870: sBleedingOutMessage. One definition, two functions: its dynamic initializer 0x142a42870 and its atexit
// destructor 0x142bac0b0.
SettingT<GameSettingCollection> sBleedingOutMessage("sBleedingOutMessage", "You are bleeding out!");
}   // namespace f4m_142bac0b0

// @f4 0x142bac0f0
namespace f4m_142bac0f0 {
// src: PC_PDB_2019 0x142a428d0: sBooks. One definition, two functions: its dynamic initializer 0x142a428d0 and its atexit
// destructor 0x142bac0f0.
SettingT<GameSettingCollection> sBooks("sBooks", "BOOKS");
}   // namespace f4m_142bac0f0

// @f4 0x142bac130
namespace f4m_142bac130 {
// src: PC_PDB_2019 0x142a42930: sBroken. One definition, two functions: its dynamic initializer 0x142a42930 and its atexit
// destructor 0x142bac130.
SettingT<GameSettingCollection> sBroken("sBroken", "[Locked - Broken]");
}   // namespace f4m_142bac130

// @f4 0x142bac170
namespace f4m_142bac170 {
// src: PC_PDB_2019 0x142a42990: sBuildBaseBot. One definition, two functions: its dynamic initializer 0x142a42990 and its atexit
// destructor 0x142bac170.
SettingT<GameSettingCollection> sBuildBaseBot("sBuildBaseBot", "Build base bot?");
}   // namespace f4m_142bac170

// @f4 0x142bac1b0
namespace f4m_142bac1b0 {
// src: PC_PDB_2019 0x142a429f0: sCanNotEquipWornEnchantment. One definition, two functions: its dynamic initializer 0x142a429f0 and its atexit
// destructor 0x142bac1b0.
SettingT<GameSettingCollection> sCanNotEquipWornEnchantment("sCanNotEquipWornEnchantment", "You cannot equip this item right now.");
}   // namespace f4m_142bac1b0

// @f4 0x142bac1f0
namespace f4m_142bac1f0 {
// src: PC_PDB_2019 0x142a42a50: sCanNotReadBook. One definition, two functions: its dynamic initializer 0x142a42a50 and its atexit
// destructor 0x142bac1f0.
SettingT<GameSettingCollection> sCanNotReadBook("sCanNotReadBook", "You cannot read a book while in combat.");
}   // namespace f4m_142bac1f0

// @f4 0x142bac230
namespace f4m_142bac230 {
// src: PC_PDB_2019 0x142a42ab0: sCanNotTrainAnymore. One definition, two functions: its dynamic initializer 0x142a42ab0 and its atexit
// destructor 0x142bac230.
SettingT<GameSettingCollection> sCanNotTrainAnymore("sCanNotTrainAnymore", "You have reached your training limit for your current level.");
}   // namespace f4m_142bac230

// @f4 0x142bac270
namespace f4m_142bac270 {
// src: PC_PDB_2019 0x142a42b10: sCanNotTrainHigher. One definition, two functions: its dynamic initializer 0x142a42b10 and its atexit
// destructor 0x142bac270.
SettingT<GameSettingCollection> sCanNotTrainHigher("sCanNotTrainHigher", "This NPC cannot help you train any higher.");
}   // namespace f4m_142bac270

// @f4 0x142bac2b0
namespace f4m_142bac2b0 {
// src: PC_PDB_2019 0x142a42b70: sCancel. One definition, two functions: its dynamic initializer 0x142a42b70 and its atexit
// destructor 0x142bac2b0.
SettingT<GameSettingCollection> sCancel("sCancel", "Cancel");
}   // namespace f4m_142bac2b0

// @f4 0x142bac2f0
namespace f4m_142bac2f0 {
// src: PC_PDB_2019 0x142a42bd0: sCannotBuildBaseBot. One definition, two functions: its dynamic initializer 0x142a42bd0 and its atexit
// destructor 0x142bac2f0.
SettingT<GameSettingCollection> sCannotBuildBaseBot("sCannotBuildBaseBot", "You lack the requirements to build the base bot.");
}   // namespace f4m_142bac2f0

// @f4 0x142bac330
namespace f4m_142bac330 {
// src: PC_PDB_2019 0x142a42c30: sCannotBuildMessage. One definition, two functions: its dynamic initializer 0x142a42c30 and its atexit
// destructor 0x142bac330.
SettingT<GameSettingCollection> sCannotBuildMessage("sCannotBuildMessage", "You lack the requirements to create this item.");
}   // namespace f4m_142bac330

// @f4 0x142bac370
namespace f4m_142bac370 {
// src: PC_PDB_2019 0x142a42c90: sCannotRepairMessage. One definition, two functions: its dynamic initializer 0x142a42c90 and its atexit
// destructor 0x142bac370.
SettingT<GameSettingCollection> sCannotRepairMessage("sCannotRepairMessage", "You lack the requirements to repair this item.");
}   // namespace f4m_142bac370

// @f4 0x142bac3b0
namespace f4m_142bac3b0 {
// src: PC_PDB_2019 0x142a42cf0: sCannotScrap. One definition, two functions: its dynamic initializer 0x142a42cf0 and its atexit
// destructor 0x142bac3b0.
SettingT<GameSettingCollection> sCannotScrap("sCannotScrap", "This item cannot be scrapped");
}   // namespace f4m_142bac3b0

// @f4 0x142bac3f0
namespace f4m_142bac3f0 {
// src: PC_PDB_2019 0x142a42d50: sCantEquipAttackCondition. One definition, two functions: its dynamic initializer 0x142a42d50 and its atexit
// destructor 0x142bac3f0.
SettingT<GameSettingCollection> sCantEquipAttackCondition("sCantEquipAttackCondition", "Cannot equip weapon, your arm is damaged.");
}   // namespace f4m_142bac3f0

// @f4 0x142bac430
namespace f4m_142bac430 {
// src: PC_PDB_2019 0x142a42db0: sCantEquipBrokenItem. One definition, two functions: its dynamic initializer 0x142a42db0 and its atexit
// destructor 0x142bac430.
SettingT<GameSettingCollection> sCantEquipBrokenItem("sCantEquipBrokenItem", "You must repair this item before equipping it.");
}   // namespace f4m_142bac430

// @f4 0x142bac470
namespace f4m_142bac470 {
// src: PC_PDB_2019 0x142a42e10: sCantEquipGeneric. One definition, two functions: its dynamic initializer 0x142a42e10 and its atexit
// destructor 0x142bac470.
SettingT<GameSettingCollection> sCantEquipGeneric("sCantEquipGeneric", "You cannot equip this item.");
}   // namespace f4m_142bac470

// @f4 0x142bac4b0
namespace f4m_142bac4b0 {
// src: PC_PDB_2019 0x142a42e70: sCantEquipMods. One definition, two functions: its dynamic initializer 0x142a42e70 and its atexit
// destructor 0x142bac4b0.
SettingT<GameSettingCollection> sCantEquipMods("sCantEquipMods", "Mods can only be attached at a workbench.");
}   // namespace f4m_142bac4b0

// @f4 0x142bac4f0
namespace f4m_142bac4f0 {
// src: PC_PDB_2019 0x142a42ed0: sCantEquipNonPA. One definition, two functions: its dynamic initializer 0x142a42ed0 and its atexit
// destructor 0x142bac4f0.
SettingT<GameSettingCollection> sCantEquipNonPA("sCantEquipNonPA", "You cannot equip this while in Power Armor.");
}   // namespace f4m_142bac4f0

// @f4 0x142bac530
namespace f4m_142bac530 {
// src: PC_PDB_2019 0x142a42f30: sCantEquipPA. One definition, two functions: its dynamic initializer 0x142a42f30 and its atexit
// destructor 0x142bac530.
SettingT<GameSettingCollection> sCantEquipPA("sCantEquipPA", "You must be in Power Armor to equip this.");
}   // namespace f4m_142bac530

// @f4 0x142bac570
namespace f4m_142bac570 {
// src: PC_PDB_2019 0x142a42f90: sCantEquipPowerArmor. One definition, two functions: its dynamic initializer 0x142a42f90 and its atexit
// destructor 0x142bac570.
SettingT<GameSettingCollection> sCantEquipPowerArmor("sCantEquipPowerArmor", "Power armor training is required to equip this item.");
}   // namespace f4m_142bac570

// @f4 0x142bac5b0
namespace f4m_142bac5b0 {
// src: PC_PDB_2019 0x142a42ff0: sCantExitPowerArmor. One definition, two functions: its dynamic initializer 0x142a42ff0 and its atexit
// destructor 0x142bac5b0.
SettingT<GameSettingCollection> sCantExitPowerArmor("sCantExitPowerArmor", "You can't exit your armor here.");
}   // namespace f4m_142bac5b0

// @f4 0x142bac5f0
namespace f4m_142bac5f0 {
// src: PC_PDB_2019 0x142a43050: sCantFavoriteItem. One definition, two functions: its dynamic initializer 0x142a43050 and its atexit
// destructor 0x142bac5f0.
SettingT<GameSettingCollection> sCantFavoriteItem("sCantFavoriteItem", "You cannot favorite that item.");
}   // namespace f4m_142bac5f0

// @f4 0x142bac630
namespace f4m_142bac630 {
// src: PC_PDB_2019 0x142a430b0: sCantFindQuickLoad. One definition, two functions: its dynamic initializer 0x142a430b0 and its atexit
// destructor 0x142bac630.
SettingT<GameSettingCollection> sCantFindQuickLoad("sCantFindQuickLoad", "No quicksave found.");
}   // namespace f4m_142bac630

// @f4 0x142bac670
namespace f4m_142bac670 {
// src: PC_PDB_2019 0x142a43110: sCantPlaceItemInContainer. One definition, two functions: its dynamic initializer 0x142a43110 and its atexit
// destructor 0x142bac670.
SettingT<GameSettingCollection> sCantPlaceItemInContainer("sCantPlaceItemInContainer", "You cannot store that here.");
}   // namespace f4m_142bac670

// @f4 0x142bac6b0
namespace f4m_142bac6b0 {
// src: PC_PDB_2019 0x142a43170: sCantQuickLoad. One definition, two functions: its dynamic initializer 0x142a43170 and its atexit
// destructor 0x142bac6b0.
SettingT<GameSettingCollection> sCantQuickLoad("sCantQuickLoad", "You can't Quickload while the game is paused.");
}   // namespace f4m_142bac6b0

// @f4 0x142bac6f0
namespace f4m_142bac6f0 {
// src: PC_PDB_2019 0x142a431d0: sCantQuickSave. One definition, two functions: its dynamic initializer 0x142a431d0 and its atexit
// destructor 0x142bac6f0.
SettingT<GameSettingCollection> sCantQuickSave("sCantQuickSave", "You can't Quicksave while the game is paused.");
}   // namespace f4m_142bac6f0

// @f4 0x142bac730
namespace f4m_142bac730 {
// src: PC_PDB_2019 0x142a43230: sCantRemoveWornItem. One definition, two functions: its dynamic initializer 0x142a43230 and its atexit
// destructor 0x142bac730.
SettingT<GameSettingCollection> sCantRemoveWornItem("sCantRemoveWornItem", "Unable to remove the worn item.");
}   // namespace f4m_142bac730

// @f4 0x142bac770
namespace f4m_142bac770 {
// src: PC_PDB_2019 0x142a43290: sCantRepairPastMax. One definition, two functions: its dynamic initializer 0x142a43290 and its atexit
// destructor 0x142bac770.
SettingT<GameSettingCollection> sCantRepairPastMax("sCantRepairPastMax", "CANNOT REPAIR PAST %.0f%s");
}   // namespace f4m_142bac770

// @f4 0x142bac7b0
namespace f4m_142bac7b0 {
// src: PC_PDB_2019 0x142a432f0: sCantSaveNow. One definition, two functions: its dynamic initializer 0x142a432f0 and its atexit
// destructor 0x142bac7b0.
SettingT<GameSettingCollection> sCantSaveNow("sCantSaveNow", "You cannot save right now.");
}   // namespace f4m_142bac7b0

// @f4 0x142bac7f0
namespace f4m_142bac7f0 {
// src: PC_PDB_2019 0x142a43350: sCantUnequipGeneric. One definition, two functions: its dynamic initializer 0x142a43350 and its atexit
// destructor 0x142bac7f0.
SettingT<GameSettingCollection> sCantUnequipGeneric("sCantUnequipGeneric", "You cannot unequip this item.");
}   // namespace f4m_142bac7f0

// @f4 0x142bac830
namespace f4m_142bac830 {
// src: PC_PDB_2019 0x142a433b0: sChangeItemSelection. One definition, two functions: its dynamic initializer 0x142a433b0 and its atexit
// destructor 0x142bac830.
SettingT<GameSettingCollection> sChangeItemSelection("sChangeItemSelection", "Change Item Selection");
}   // namespace f4m_142bac830

// @f4 0x142bac870
namespace f4m_142bac870 {
// src: PC_PDB_2019 0x142a43410: sCharGenControlsDisabled. One definition, two functions: its dynamic initializer 0x142a43410 and its atexit
// destructor 0x142bac870.
SettingT<GameSettingCollection> sCharGenControlsDisabled("sCharGenControlsDisabled", "Your hands are bound.");
}   // namespace f4m_142bac870

// @f4 0x142bac8b0
namespace f4m_142bac8b0 {
// src: PC_PDB_2019 0x142a43470: sChemsAddicted. One definition, two functions: its dynamic initializer 0x142a43470 and its atexit
// destructor 0x142bac8b0.
SettingT<GameSettingCollection> sChemsAddicted("sChemsAddicted", "You have become addicted to %s.");
}   // namespace f4m_142bac8b0

// @f4 0x142bac8f0
namespace f4m_142bac8f0 {
// src: PC_PDB_2019 0x142a434d0: sChemsWithdrawal. One definition, two functions: its dynamic initializer 0x142a434d0 and its atexit
// destructor 0x142bac8f0.
SettingT<GameSettingCollection> sChemsWithdrawal("sChemsWithdrawal", "You are suffering from %s withdrawal.");
}   // namespace f4m_142bac8f0

// @f4 0x142bac930
namespace f4m_142bac930 {
// src: PC_PDB_2019 0x142a43530: sChemsWornOff. One definition, two functions: its dynamic initializer 0x142a43530 and its atexit
// destructor 0x142bac930.
SettingT<GameSettingCollection> sChemsWornOff("sChemsWornOff", "%s has worn off.");
}   // namespace f4m_142bac930

// @f4 0x142bac970
namespace f4m_142bac970 {
// src: PC_PDB_2019 0x142a43590: sChoose. One definition, two functions: its dynamic initializer 0x142a43590 and its atexit
// destructor 0x142bac970.
SettingT<GameSettingCollection> sChoose("sChoose", "Choose");
}   // namespace f4m_142bac970

// @f4 0x142bac9b0
namespace f4m_142bac9b0 {
// src: PC_PDB_2019 0x142a435f0: sClearSelections. One definition, two functions: its dynamic initializer 0x142a435f0 and its atexit
// destructor 0x142bac9b0.
SettingT<GameSettingCollection> sClearSelections("sClearSelections", "Clear Selections");
}   // namespace f4m_142bac9b0

// @f4 0x142bac9f0
namespace f4m_142bac9f0 {
// src: PC_PDB_2019 0x142a43650: sCleared. One definition, two functions: its dynamic initializer 0x142a43650 and its atexit
// destructor 0x142bac9f0.
SettingT<GameSettingCollection> sCleared("sCleared", "Cleared");
}   // namespace f4m_142bac9f0

// @f4 0x142baca30
namespace f4m_142baca30 {
// src: PC_PDB_2019 0x142a436b0: sClose. One definition, two functions: its dynamic initializer 0x142a436b0 and its atexit
// destructor 0x142baca30.
SettingT<GameSettingCollection> sClose("sClose", "Close");
}   // namespace f4m_142baca30

// @f4 0x142baca70
namespace f4m_142baca70 {
// src: PC_PDB_2019 0x142a43710: sCombatCannotActivate. One definition, two functions: its dynamic initializer 0x142a43710 and its atexit
// destructor 0x142baca70.
SettingT<GameSettingCollection> sCombatCannotActivate("sCombatCannotActivate", "You cannot use this while in combat.");
}   // namespace f4m_142baca70

// @f4 0x142bacab0
namespace f4m_142bacab0 {
// src: PC_PDB_2019 0x142a43770: sConfirmAttribute. One definition, two functions: its dynamic initializer 0x142a43770 and its atexit
// destructor 0x142bacab0.
SettingT<GameSettingCollection> sConfirmAttribute("sConfirmAttribute", "Increase %s?");
}   // namespace f4m_142bacab0

// @f4 0x142bacaf0
namespace f4m_142bacaf0 {
// src: PC_PDB_2019 0x142a437d0: sConfirmContainerTakeAll. One definition, two functions: its dynamic initializer 0x142a437d0 and its atexit
// destructor 0x142bacaf0.
SettingT<GameSettingCollection> sConfirmContainerTakeAll("sConfirmContainerTakeAll", "Are you sure you want to take all?");
}   // namespace f4m_142bacaf0

// @f4 0x142bacb30
namespace f4m_142bacb30 {
// src: PC_PDB_2019 0x142a43830: sConfirmDeleteContent. One definition, two functions: its dynamic initializer 0x142a43830 and its atexit
// destructor 0x142bacb30.
SettingT<GameSettingCollection> sConfirmDeleteContent("sConfirmDeleteContent", "Are you sure you want to delete this DLC? Game data will be reset.");
}   // namespace f4m_142bacb30

// @f4 0x142bacb70
namespace f4m_142bacb70 {
// src: PC_PDB_2019 0x142a43890: sConfirmDisenchant. One definition, two functions: its dynamic initializer 0x142a43890 and its atexit
// destructor 0x142bacb70.
SettingT<GameSettingCollection> sConfirmDisenchant("sConfirmDisenchant", "Are you sure you want to destroy this item and learn its enchantment?");
}   // namespace f4m_142bacb70

// @f4 0x142bacbb0
namespace f4m_142bacbb0 {
// src: PC_PDB_2019 0x142a438f0: sConfirmExitWorkshopMessage. One definition, two functions: its dynamic initializer 0x142a438f0 and its atexit
// destructor 0x142bacbb0.
SettingT<GameSettingCollection> sConfirmExitWorkshopMessage("sConfirmExitWorkshopMessage", "Do you want to exit Workshop mode?");
}   // namespace f4m_142bacbb0

// @f4 0x142bacbf0
namespace f4m_142bacbf0 {
// src: PC_PDB_2019 0x142a43950: sConjuration. One definition, two functions: its dynamic initializer 0x142a43950 and its atexit
// destructor 0x142bacbf0.
SettingT<GameSettingCollection> sConjuration("sConjuration", "CONJURATION");
}   // namespace f4m_142bacbf0

// @f4 0x142bacc30
namespace f4m_142bacc30 {
// src: PC_PDB_2019 0x142a439b0: sConstructibleMenuConfirm. One definition, two functions: its dynamic initializer 0x142a439b0 and its atexit
// destructor 0x142bacc30.
SettingT<GameSettingCollection> sConstructibleMenuConfirm("sConstructibleMenuConfirm", "Do you want to create this item?");
}   // namespace f4m_142bacc30

// @f4 0x142bacc70
namespace f4m_142bacc70 {
// src: PC_PDB_2019 0x142a43a10: sConstructibleMenuDescription. One definition, two functions: its dynamic initializer 0x142a43a10 and its atexit
// destructor 0x142bacc70.
SettingT<GameSettingCollection> sConstructibleMenuDescription("sConstructibleMenuDescription", "Choose an item to create");
}   // namespace f4m_142bacc70

// @f4 0x142baccb0
namespace f4m_142baccb0 {
// src: PC_PDB_2019 0x142a43a70: sContainerActivate. One definition, two functions: its dynamic initializer 0x142a43a70 and its atexit
// destructor 0x142baccb0.
SettingT<GameSettingCollection> sContainerActivate("sContainerActivate", "[$OWNER]'s [$CONTAINER]");
}   // namespace f4m_142baccb0

// @f4 0x142baccf0
namespace f4m_142baccf0 {
// src: PC_PDB_2019 0x142a43ad0: sContainerItemsTitle. One definition, two functions: its dynamic initializer 0x142a43ad0 and its atexit
// destructor 0x142baccf0.
SettingT<GameSettingCollection> sContainerItemsTitle("sContainerItemsTitle", "Inventory");
}   // namespace f4m_142baccf0

// @f4 0x142bacd30
namespace f4m_142bacd30 {
// src: PC_PDB_2019 0x142a43b30: sContainerPlaceChance. One definition, two functions: its dynamic initializer 0x142a43b30 and its atexit
// destructor 0x142bacd30.
SettingT<GameSettingCollection> sContainerPlaceChance("sContainerPlaceChance", "TO PLACE");
}   // namespace f4m_142bacd30

// @f4 0x142bacd70
namespace f4m_142bacd70 {
// src: PC_PDB_2019 0x142a43b90: sContainerStealChance. One definition, two functions: its dynamic initializer 0x142a43b90 and its atexit
// destructor 0x142bacd70.
SettingT<GameSettingCollection> sContainerStealChance("sContainerStealChance", "TO STEAL");
}   // namespace f4m_142bacd70

// @f4 0x142bacdb0
namespace f4m_142bacdb0 {
// src: PC_PDB_2019 0x142a43bf0: sContinue. One definition, two functions: its dynamic initializer 0x142a43bf0 and its atexit
// destructor 0x142bacdb0.
SettingT<GameSettingCollection> sContinue("sContinue", "Continue");
}   // namespace f4m_142bacdb0

// @f4 0x142bacdf0
namespace f4m_142bacdf0 {
// src: PC_PDB_2019 0x142a43c50: sContractedDisease. One definition, two functions: its dynamic initializer 0x142a43c50 and its atexit
// destructor 0x142bacdf0.
SettingT<GameSettingCollection> sContractedDisease("sContractedDisease", "You have contracted");
}   // namespace f4m_142bacdf0

// @f4 0x142bace30
namespace f4m_142bace30 {
// src: PC_PDB_2019 0x142a43cb0: sControllerOption. One definition, two functions: its dynamic initializer 0x142a43cb0 and its atexit
// destructor 0x142bace30.
SettingT<GameSettingCollection> sControllerOption("sControllerOption", "Turn off controller in the Controls section of the Settings menu to switch back to Keyboard/Mouse.");
}   // namespace f4m_142bace30

// @f4 0x142bace70
namespace f4m_142bace70 {
// src: PC_PDB_2019 0x142a43d10: sCorruptContentMessage. One definition, two functions: its dynamic initializer 0x142a43d10 and its atexit
// destructor 0x142bace70.
SettingT<GameSettingCollection> sCorruptContentMessage("sCorruptContentMessage", "Some of your downloaded content is corrupt and could not be loaded.");
}   // namespace f4m_142bace70

// @f4 0x142baceb0
namespace f4m_142baceb0 {
// src: PC_PDB_2019 0x142a43d70: sCraft. One definition, two functions: its dynamic initializer 0x142a43d70 and its atexit
// destructor 0x142baceb0.
SettingT<GameSettingCollection> sCraft("sCraft", "Craft");
}   // namespace f4m_142baceb0

// @f4 0x142bacef0
namespace f4m_142bacef0 {
// src: PC_PDB_2019 0x142a43dd0: sCreate. One definition, two functions: its dynamic initializer 0x142a43dd0 and its atexit
// destructor 0x142bacef0.
SettingT<GameSettingCollection> sCreate("sCreate", "Create");
}   // namespace f4m_142bacef0

// @f4 0x142bacf30
namespace f4m_142bacf30 {
// src: PC_PDB_2019 0x142a43e30: sCreated. One definition, two functions: its dynamic initializer 0x142a43e30 and its atexit
// destructor 0x142bacf30.
SettingT<GameSettingCollection> sCreated("sCreated", "Created");
}   // namespace f4m_142bacf30

// @f4 0x142bacf70
namespace f4m_142bacf70 {
// src: PC_PDB_2019 0x142a43e90: sCreatedPoisonNamePrefix. One definition, two functions: its dynamic initializer 0x142a43e90 and its atexit
// destructor 0x142bacf70.
SettingT<GameSettingCollection> sCreatedPoisonNamePrefix("sCreatedPoisonNamePrefix", "Poison of ");
}   // namespace f4m_142bacf70

// @f4 0x142bacfb0
namespace f4m_142bacfb0 {
// src: PC_PDB_2019 0x142a43ef0: sCreatedPotionNamePrefix. One definition, two functions: its dynamic initializer 0x142a43ef0 and its atexit
// destructor 0x142bacfb0.
SettingT<GameSettingCollection> sCreatedPotionNamePrefix("sCreatedPotionNamePrefix", "Potion of ");
}   // namespace f4m_142bacfb0

// @f4 0x142bacff0
namespace f4m_142bacff0 {
// src: PC_PDB_2019 0x142a43f50: sCriticalStrike. One definition, two functions: its dynamic initializer 0x142a43f50 and its atexit
// destructor 0x142bacff0.
SettingT<GameSettingCollection> sCriticalStrike("sCriticalStrike", "Critical Strike on");
}   // namespace f4m_142bacff0
