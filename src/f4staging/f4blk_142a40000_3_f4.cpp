// src/f4staging/f4blk_142a40000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a43050
namespace f4m_142a43050 {
// src: PC_PDB_2019 0x142a43050: sCantFavoriteItem. One definition, two functions: its dynamic initializer 0x142a43050 and its atexit
// destructor 0x142bac5f0.
SettingT<GameSettingCollection> sCantFavoriteItem("sCantFavoriteItem", "You cannot favorite that item.");
}   // namespace f4m_142a43050

// @f4 0x142a430b0
namespace f4m_142a430b0 {
// src: PC_PDB_2019 0x142a430b0: sCantFindQuickLoad. One definition, two functions: its dynamic initializer 0x142a430b0 and its atexit
// destructor 0x142bac630.
SettingT<GameSettingCollection> sCantFindQuickLoad("sCantFindQuickLoad", "No quicksave found.");
}   // namespace f4m_142a430b0

// @f4 0x142a43110
namespace f4m_142a43110 {
// src: PC_PDB_2019 0x142a43110: sCantPlaceItemInContainer. One definition, two functions: its dynamic initializer 0x142a43110 and its atexit
// destructor 0x142bac670.
SettingT<GameSettingCollection> sCantPlaceItemInContainer("sCantPlaceItemInContainer", "You cannot store that here.");
}   // namespace f4m_142a43110

// @f4 0x142a43170
namespace f4m_142a43170 {
// src: PC_PDB_2019 0x142a43170: sCantQuickLoad. One definition, two functions: its dynamic initializer 0x142a43170 and its atexit
// destructor 0x142bac6b0.
SettingT<GameSettingCollection> sCantQuickLoad("sCantQuickLoad", "You can't Quickload while the game is paused.");
}   // namespace f4m_142a43170

// @f4 0x142a431d0
namespace f4m_142a431d0 {
// src: PC_PDB_2019 0x142a431d0: sCantQuickSave. One definition, two functions: its dynamic initializer 0x142a431d0 and its atexit
// destructor 0x142bac6f0.
SettingT<GameSettingCollection> sCantQuickSave("sCantQuickSave", "You can't Quicksave while the game is paused.");
}   // namespace f4m_142a431d0

// @f4 0x142a43230
namespace f4m_142a43230 {
// src: PC_PDB_2019 0x142a43230: sCantRemoveWornItem. One definition, two functions: its dynamic initializer 0x142a43230 and its atexit
// destructor 0x142bac730.
SettingT<GameSettingCollection> sCantRemoveWornItem("sCantRemoveWornItem", "Unable to remove the worn item.");
}   // namespace f4m_142a43230

// @f4 0x142a43290
namespace f4m_142a43290 {
// src: PC_PDB_2019 0x142a43290: sCantRepairPastMax. One definition, two functions: its dynamic initializer 0x142a43290 and its atexit
// destructor 0x142bac770.
SettingT<GameSettingCollection> sCantRepairPastMax("sCantRepairPastMax", "CANNOT REPAIR PAST %.0f%s");
}   // namespace f4m_142a43290

// @f4 0x142a432f0
namespace f4m_142a432f0 {
// src: PC_PDB_2019 0x142a432f0: sCantSaveNow. One definition, two functions: its dynamic initializer 0x142a432f0 and its atexit
// destructor 0x142bac7b0.
SettingT<GameSettingCollection> sCantSaveNow("sCantSaveNow", "You cannot save right now.");
}   // namespace f4m_142a432f0

// @f4 0x142a43350
namespace f4m_142a43350 {
// src: PC_PDB_2019 0x142a43350: sCantUnequipGeneric. One definition, two functions: its dynamic initializer 0x142a43350 and its atexit
// destructor 0x142bac7f0.
SettingT<GameSettingCollection> sCantUnequipGeneric("sCantUnequipGeneric", "You cannot unequip this item.");
}   // namespace f4m_142a43350

// @f4 0x142a433b0
namespace f4m_142a433b0 {
// src: PC_PDB_2019 0x142a433b0: sChangeItemSelection. One definition, two functions: its dynamic initializer 0x142a433b0 and its atexit
// destructor 0x142bac830.
SettingT<GameSettingCollection> sChangeItemSelection("sChangeItemSelection", "Change Item Selection");
}   // namespace f4m_142a433b0

// @f4 0x142a43410
namespace f4m_142a43410 {
// src: PC_PDB_2019 0x142a43410: sCharGenControlsDisabled. One definition, two functions: its dynamic initializer 0x142a43410 and its atexit
// destructor 0x142bac870.
SettingT<GameSettingCollection> sCharGenControlsDisabled("sCharGenControlsDisabled", "Your hands are bound.");
}   // namespace f4m_142a43410

// @f4 0x142a43470
namespace f4m_142a43470 {
// src: PC_PDB_2019 0x142a43470: sChemsAddicted. One definition, two functions: its dynamic initializer 0x142a43470 and its atexit
// destructor 0x142bac8b0.
SettingT<GameSettingCollection> sChemsAddicted("sChemsAddicted", "You have become addicted to %s.");
}   // namespace f4m_142a43470

// @f4 0x142a434d0
namespace f4m_142a434d0 {
// src: PC_PDB_2019 0x142a434d0: sChemsWithdrawal. One definition, two functions: its dynamic initializer 0x142a434d0 and its atexit
// destructor 0x142bac8f0.
SettingT<GameSettingCollection> sChemsWithdrawal("sChemsWithdrawal", "You are suffering from %s withdrawal.");
}   // namespace f4m_142a434d0

// @f4 0x142a43530
namespace f4m_142a43530 {
// src: PC_PDB_2019 0x142a43530: sChemsWornOff. One definition, two functions: its dynamic initializer 0x142a43530 and its atexit
// destructor 0x142bac930.
SettingT<GameSettingCollection> sChemsWornOff("sChemsWornOff", "%s has worn off.");
}   // namespace f4m_142a43530

// @f4 0x142a43590
namespace f4m_142a43590 {
// src: PC_PDB_2019 0x142a43590: sChoose. One definition, two functions: its dynamic initializer 0x142a43590 and its atexit
// destructor 0x142bac970.
SettingT<GameSettingCollection> sChoose("sChoose", "Choose");
}   // namespace f4m_142a43590

// @f4 0x142a435f0
namespace f4m_142a435f0 {
// src: PC_PDB_2019 0x142a435f0: sClearSelections. One definition, two functions: its dynamic initializer 0x142a435f0 and its atexit
// destructor 0x142bac9b0.
SettingT<GameSettingCollection> sClearSelections("sClearSelections", "Clear Selections");
}   // namespace f4m_142a435f0

// @f4 0x142a43650
namespace f4m_142a43650 {
// src: PC_PDB_2019 0x142a43650: sCleared. One definition, two functions: its dynamic initializer 0x142a43650 and its atexit
// destructor 0x142bac9f0.
SettingT<GameSettingCollection> sCleared("sCleared", "Cleared");
}   // namespace f4m_142a43650

// @f4 0x142a436b0
namespace f4m_142a436b0 {
// src: PC_PDB_2019 0x142a436b0: sClose. One definition, two functions: its dynamic initializer 0x142a436b0 and its atexit
// destructor 0x142baca30.
SettingT<GameSettingCollection> sClose("sClose", "Close");
}   // namespace f4m_142a436b0

// @f4 0x142a43710
namespace f4m_142a43710 {
// src: PC_PDB_2019 0x142a43710: sCombatCannotActivate. One definition, two functions: its dynamic initializer 0x142a43710 and its atexit
// destructor 0x142baca70.
SettingT<GameSettingCollection> sCombatCannotActivate("sCombatCannotActivate", "You cannot use this while in combat.");
}   // namespace f4m_142a43710

// @f4 0x142a43770
namespace f4m_142a43770 {
// src: PC_PDB_2019 0x142a43770: sConfirmAttribute. One definition, two functions: its dynamic initializer 0x142a43770 and its atexit
// destructor 0x142bacab0.
SettingT<GameSettingCollection> sConfirmAttribute("sConfirmAttribute", "Increase %s?");
}   // namespace f4m_142a43770

// @f4 0x142a437d0
namespace f4m_142a437d0 {
// src: PC_PDB_2019 0x142a437d0: sConfirmContainerTakeAll. One definition, two functions: its dynamic initializer 0x142a437d0 and its atexit
// destructor 0x142bacaf0.
SettingT<GameSettingCollection> sConfirmContainerTakeAll("sConfirmContainerTakeAll", "Are you sure you want to take all?");
}   // namespace f4m_142a437d0

// @f4 0x142a43830
namespace f4m_142a43830 {
// src: PC_PDB_2019 0x142a43830: sConfirmDeleteContent. One definition, two functions: its dynamic initializer 0x142a43830 and its atexit
// destructor 0x142bacb30.
SettingT<GameSettingCollection> sConfirmDeleteContent("sConfirmDeleteContent", "Are you sure you want to delete this DLC? Game data will be reset.");
}   // namespace f4m_142a43830

// @f4 0x142a43890
namespace f4m_142a43890 {
// src: PC_PDB_2019 0x142a43890: sConfirmDisenchant. One definition, two functions: its dynamic initializer 0x142a43890 and its atexit
// destructor 0x142bacb70.
SettingT<GameSettingCollection> sConfirmDisenchant("sConfirmDisenchant", "Are you sure you want to destroy this item and learn its enchantment?");
}   // namespace f4m_142a43890

// @f4 0x142a438f0
namespace f4m_142a438f0 {
// src: PC_PDB_2019 0x142a438f0: sConfirmExitWorkshopMessage. One definition, two functions: its dynamic initializer 0x142a438f0 and its atexit
// destructor 0x142bacbb0.
SettingT<GameSettingCollection> sConfirmExitWorkshopMessage("sConfirmExitWorkshopMessage", "Do you want to exit Workshop mode?");
}   // namespace f4m_142a438f0

// @f4 0x142a43950
namespace f4m_142a43950 {
// src: PC_PDB_2019 0x142a43950: sConjuration. One definition, two functions: its dynamic initializer 0x142a43950 and its atexit
// destructor 0x142bacbf0.
SettingT<GameSettingCollection> sConjuration("sConjuration", "CONJURATION");
}   // namespace f4m_142a43950

// @f4 0x142a439b0
namespace f4m_142a439b0 {
// src: PC_PDB_2019 0x142a439b0: sConstructibleMenuConfirm. One definition, two functions: its dynamic initializer 0x142a439b0 and its atexit
// destructor 0x142bacc30.
SettingT<GameSettingCollection> sConstructibleMenuConfirm("sConstructibleMenuConfirm", "Do you want to create this item?");
}   // namespace f4m_142a439b0

// @f4 0x142a43a10
namespace f4m_142a43a10 {
// src: PC_PDB_2019 0x142a43a10: sConstructibleMenuDescription. One definition, two functions: its dynamic initializer 0x142a43a10 and its atexit
// destructor 0x142bacc70.
SettingT<GameSettingCollection> sConstructibleMenuDescription("sConstructibleMenuDescription", "Choose an item to create");
}   // namespace f4m_142a43a10

// @f4 0x142a43a70
namespace f4m_142a43a70 {
// src: PC_PDB_2019 0x142a43a70: sContainerActivate. One definition, two functions: its dynamic initializer 0x142a43a70 and its atexit
// destructor 0x142baccb0.
SettingT<GameSettingCollection> sContainerActivate("sContainerActivate", "[$OWNER]'s [$CONTAINER]");
}   // namespace f4m_142a43a70

// @f4 0x142a43ad0
namespace f4m_142a43ad0 {
// src: PC_PDB_2019 0x142a43ad0: sContainerItemsTitle. One definition, two functions: its dynamic initializer 0x142a43ad0 and its atexit
// destructor 0x142baccf0.
SettingT<GameSettingCollection> sContainerItemsTitle("sContainerItemsTitle", "Inventory");
}   // namespace f4m_142a43ad0

// @f4 0x142a43b30
namespace f4m_142a43b30 {
// src: PC_PDB_2019 0x142a43b30: sContainerPlaceChance. One definition, two functions: its dynamic initializer 0x142a43b30 and its atexit
// destructor 0x142bacd30.
SettingT<GameSettingCollection> sContainerPlaceChance("sContainerPlaceChance", "TO PLACE");
}   // namespace f4m_142a43b30

// @f4 0x142a43b90
namespace f4m_142a43b90 {
// src: PC_PDB_2019 0x142a43b90: sContainerStealChance. One definition, two functions: its dynamic initializer 0x142a43b90 and its atexit
// destructor 0x142bacd70.
SettingT<GameSettingCollection> sContainerStealChance("sContainerStealChance", "TO STEAL");
}   // namespace f4m_142a43b90

// @f4 0x142a43bf0
namespace f4m_142a43bf0 {
// src: PC_PDB_2019 0x142a43bf0: sContinue. One definition, two functions: its dynamic initializer 0x142a43bf0 and its atexit
// destructor 0x142bacdb0.
SettingT<GameSettingCollection> sContinue("sContinue", "Continue");
}   // namespace f4m_142a43bf0

// @f4 0x142a43c50
namespace f4m_142a43c50 {
// src: PC_PDB_2019 0x142a43c50: sContractedDisease. One definition, two functions: its dynamic initializer 0x142a43c50 and its atexit
// destructor 0x142bacdf0.
SettingT<GameSettingCollection> sContractedDisease("sContractedDisease", "You have contracted");
}   // namespace f4m_142a43c50

// @f4 0x142a43cb0
namespace f4m_142a43cb0 {
// src: PC_PDB_2019 0x142a43cb0: sControllerOption. One definition, two functions: its dynamic initializer 0x142a43cb0 and its atexit
// destructor 0x142bace30.
SettingT<GameSettingCollection> sControllerOption("sControllerOption", "Turn off controller in the Controls section of the Settings menu to switch back to Keyboard/Mouse.");
}   // namespace f4m_142a43cb0

// @f4 0x142a43d10
namespace f4m_142a43d10 {
// src: PC_PDB_2019 0x142a43d10: sCorruptContentMessage. One definition, two functions: its dynamic initializer 0x142a43d10 and its atexit
// destructor 0x142bace70.
SettingT<GameSettingCollection> sCorruptContentMessage("sCorruptContentMessage", "Some of your downloaded content is corrupt and could not be loaded.");
}   // namespace f4m_142a43d10

// @f4 0x142a43d70
namespace f4m_142a43d70 {
// src: PC_PDB_2019 0x142a43d70: sCraft. One definition, two functions: its dynamic initializer 0x142a43d70 and its atexit
// destructor 0x142baceb0.
SettingT<GameSettingCollection> sCraft("sCraft", "Craft");
}   // namespace f4m_142a43d70

// @f4 0x142a43dd0
namespace f4m_142a43dd0 {
// src: PC_PDB_2019 0x142a43dd0: sCreate. One definition, two functions: its dynamic initializer 0x142a43dd0 and its atexit
// destructor 0x142bacef0.
SettingT<GameSettingCollection> sCreate("sCreate", "Create");
}   // namespace f4m_142a43dd0

// @f4 0x142a43e30
namespace f4m_142a43e30 {
// src: PC_PDB_2019 0x142a43e30: sCreated. One definition, two functions: its dynamic initializer 0x142a43e30 and its atexit
// destructor 0x142bacf30.
SettingT<GameSettingCollection> sCreated("sCreated", "Created");
}   // namespace f4m_142a43e30

// @f4 0x142a43e90
namespace f4m_142a43e90 {
// src: PC_PDB_2019 0x142a43e90: sCreatedPoisonNamePrefix. One definition, two functions: its dynamic initializer 0x142a43e90 and its atexit
// destructor 0x142bacf70.
SettingT<GameSettingCollection> sCreatedPoisonNamePrefix("sCreatedPoisonNamePrefix", "Poison of ");
}   // namespace f4m_142a43e90

// @f4 0x142a43ef0
namespace f4m_142a43ef0 {
// src: PC_PDB_2019 0x142a43ef0: sCreatedPotionNamePrefix. One definition, two functions: its dynamic initializer 0x142a43ef0 and its atexit
// destructor 0x142bacfb0.
SettingT<GameSettingCollection> sCreatedPotionNamePrefix("sCreatedPotionNamePrefix", "Potion of ");
}   // namespace f4m_142a43ef0

// @f4 0x142a43f50
namespace f4m_142a43f50 {
// src: PC_PDB_2019 0x142a43f50: sCriticalStrike. One definition, two functions: its dynamic initializer 0x142a43f50 and its atexit
// destructor 0x142bacff0.
SettingT<GameSettingCollection> sCriticalStrike("sCriticalStrike", "Critical Strike on");
}   // namespace f4m_142a43f50

// @f4 0x142a43fb0
namespace f4m_142a43fb0 {
// src: PC_PDB_2019 0x142a43fb0: sCurrentLocation. One definition, two functions: its dynamic initializer 0x142a43fb0 and its atexit
// destructor 0x142bad030.
SettingT<GameSettingCollection> sCurrentLocation("sCurrentLocation", "Current Location");
}   // namespace f4m_142a43fb0
