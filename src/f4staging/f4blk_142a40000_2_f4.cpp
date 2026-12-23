// src/f4staging/f4blk_142a40000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a42030
namespace f4m_142a42030 {
// src: PC_PDB_2019 0x142a42030: sArmorEnchantments. One definition, two functions: its dynamic initializer 0x142a42030 and its atexit
// destructor 0x142babb30.
SettingT<GameSettingCollection> sArmorEnchantments("sArmorEnchantments", "ARMOR ENCHANTMENTS");
}   // namespace f4m_142a42030

// @f4 0x142a42090
namespace f4m_142a42090 {
// src: PC_PDB_2019 0x142a42090: sArmorRating. One definition, two functions: its dynamic initializer 0x142a42090 and its atexit
// destructor 0x142babb70.
SettingT<GameSettingCollection> sArmorRating("sArmorRating", "Armor Rating");
}   // namespace f4m_142a42090

// @f4 0x142a420f0
namespace f4m_142a420f0 {
// src: PC_PDB_2019 0x142a420f0: sArmorSmithing. One definition, two functions: its dynamic initializer 0x142a420f0 and its atexit
// destructor 0x142babbb0.
SettingT<GameSettingCollection> sArmorSmithing("sArmorSmithing", "Armor Smithing");
}   // namespace f4m_142a420f0

// @f4 0x142a42150
namespace f4m_142a42150 {
// src: PC_PDB_2019 0x142a42150: sAttack. One definition, two functions: its dynamic initializer 0x142a42150 and its atexit
// destructor 0x142babbf0.
SettingT<GameSettingCollection> sAttack("sAttack", "Attack");
}   // namespace f4m_142a42150

// @f4 0x142a421b0
namespace f4m_142a421b0 {
// src: PC_PDB_2019 0x142a421b0: sAttributeDamaged. One definition, two functions: its dynamic initializer 0x142a421b0 and its atexit
// destructor 0x142babc30.
SettingT<GameSettingCollection> sAttributeDamaged("sAttributeDamaged", "has been damaged");
}   // namespace f4m_142a421b0

// @f4 0x142a42210
namespace f4m_142a42210 {
// src: PC_PDB_2019 0x142a42210: sAttributeDrained. One definition, two functions: its dynamic initializer 0x142a42210 and its atexit
// destructor 0x142babc70.
SettingT<GameSettingCollection> sAttributeDrained("sAttributeDrained", "is being drained");
}   // namespace f4m_142a42210

// @f4 0x142a42270
namespace f4m_142a42270 {
// src: PC_PDB_2019 0x142a42270: sAutoLoading. One definition, two functions: its dynamic initializer 0x142a42270 and its atexit
// destructor 0x142babcb0.
SettingT<GameSettingCollection> sAutoLoading("sAutoLoading", "Autoloading...");
}   // namespace f4m_142a42270

// @f4 0x142a422d0
namespace f4m_142a422d0 {
// src: PC_PDB_2019 0x142a422d0: sAutoLockPickBrokePick. One definition, two functions: its dynamic initializer 0x142a422d0 and its atexit
// destructor 0x142babcf0.
SettingT<GameSettingCollection> sAutoLockPickBrokePick("sAutoLockPickBrokePick", "You broke a bobby pin.");
}   // namespace f4m_142a422d0

// @f4 0x142a42330
namespace f4m_142a42330 {
// src: PC_PDB_2019 0x142a42330: sAutoLockPickContainer. One definition, two functions: its dynamic initializer 0x142a42330 and its atexit
// destructor 0x142babd30.
SettingT<GameSettingCollection> sAutoLockPickContainer("sAutoLockPickContainer", "You have unlocked the container.");
}   // namespace f4m_142a42330

// @f4 0x142a42390
namespace f4m_142a42390 {
// src: PC_PDB_2019 0x142a42390: sAutoLockPickDoor. One definition, two functions: its dynamic initializer 0x142a42390 and its atexit
// destructor 0x142babd70.
SettingT<GameSettingCollection> sAutoLockPickDoor("sAutoLockPickDoor", "You have unlocked the door.");
}   // namespace f4m_142a42390

// @f4 0x142a423f0
namespace f4m_142a423f0 {
// src: PC_PDB_2019 0x142a423f0: sAutoLockPickGateFail. One definition, two functions: its dynamic initializer 0x142a423f0 and its atexit
// destructor 0x142babdb0.
SettingT<GameSettingCollection> sAutoLockPickGateFail("sAutoLockPickGateFail", "Your perception is too low.");
}   // namespace f4m_142a423f0

// @f4 0x142a42450
namespace f4m_142a42450 {
// src: PC_PDB_2019 0x142a42450: sAutoLockPickInaccessible. One definition, two functions: its dynamic initializer 0x142a42450 and its atexit
// destructor 0x142babdf0.
SettingT<GameSettingCollection> sAutoLockPickInaccessible("sAutoLockPickInaccessible", "This cannot be opened.");
}   // namespace f4m_142a42450

// @f4 0x142a424b0
namespace f4m_142a424b0 {
// src: PC_PDB_2019 0x142a424b0: sAutoLockPickKeyOnly. One definition, two functions: its dynamic initializer 0x142a424b0 and its atexit
// destructor 0x142babe30.
SettingT<GameSettingCollection> sAutoLockPickKeyOnly("sAutoLockPickKeyOnly", "Only %s can unlock.");
}   // namespace f4m_142a424b0

// @f4 0x142a42510
namespace f4m_142a42510 {
// src: PC_PDB_2019 0x142a42510: sAutoLockPickNoKey. One definition, two functions: its dynamic initializer 0x142a42510 and its atexit
// destructor 0x142babe70.
SettingT<GameSettingCollection> sAutoLockPickNoKey("sAutoLockPickNoKey", "This is unlocked elsewhere.");
}   // namespace f4m_142a42510

// @f4 0x142a42570
namespace f4m_142a42570 {
// src: PC_PDB_2019 0x142a42570: sAutoLockPickNoPicks. One definition, two functions: its dynamic initializer 0x142a42570 and its atexit
// destructor 0x142babeb0.
SettingT<GameSettingCollection> sAutoLockPickNoPicks("sAutoLockPickNoPicks", "No bobby pins.");
}   // namespace f4m_142a42570

// @f4 0x142a425d0
namespace f4m_142a425d0 {
// src: PC_PDB_2019 0x142a425d0: sAutoLockPickTerminal. One definition, two functions: its dynamic initializer 0x142a425d0 and its atexit
// destructor 0x142babef0.
SettingT<GameSettingCollection> sAutoLockPickTerminal("sAutoLockPickTerminal", "This is opened with a terminal.");
}   // namespace f4m_142a425d0

// @f4 0x142a42630
namespace f4m_142a42630 {
// src: PC_PDB_2019 0x142a42630: sAutoSaveDisabledDueToLackOfSpace. One definition, two functions: its dynamic initializer 0x142a42630 and its atexit
// destructor 0x142babf30.
SettingT<GameSettingCollection> sAutoSaveDisabledDueToLackOfSpace("sAutoSaveDisabledDueToLackOfSpace", "Save location full. Disabling Autosave.");
}   // namespace f4m_142a42630

// @f4 0x142a42690
namespace f4m_142a42690 {
// src: PC_PDB_2019 0x142a42690: sAutoSaving. One definition, two functions: its dynamic initializer 0x142a42690 and its atexit
// destructor 0x142babf70.
SettingT<GameSettingCollection> sAutoSaving("sAutoSaving", "Autosaving...");
}   // namespace f4m_142a42690

// @f4 0x142a426f0
namespace f4m_142a426f0 {
// src: PC_PDB_2019 0x142a426f0: sAutoSavingLong. One definition, two functions: its dynamic initializer 0x142a426f0 and its atexit
// destructor 0x142babfb0.
SettingT<GameSettingCollection> sAutoSavingLong("sAutoSavingLong", "Saving content. Please don't turn off your console.");
}   // namespace f4m_142a426f0

// @f4 0x142a42750
namespace f4m_142a42750 {
// src: PC_PDB_2019 0x142a42750: sAutosaveAbbrev. One definition, two functions: its dynamic initializer 0x142a42750 and its atexit
// destructor 0x142babff0.
SettingT<GameSettingCollection> sAutosaveAbbrev("sAutosaveAbbrev", "AUTO");
}   // namespace f4m_142a42750

// @f4 0x142a427b0
namespace f4m_142a427b0 {
// src: PC_PDB_2019 0x142a427b0: sBack. One definition, two functions: its dynamic initializer 0x142a427b0 and its atexit
// destructor 0x142bac030.
SettingT<GameSettingCollection> sBack("sBack", "Back");
}   // namespace f4m_142a427b0

// @f4 0x142a42810
namespace f4m_142a42810 {
// src: PC_PDB_2019 0x142a42810: sBaseBot. One definition, two functions: its dynamic initializer 0x142a42810 and its atexit
// destructor 0x142bac070.
SettingT<GameSettingCollection> sBaseBot("sBaseBot", "Construct new bot.");
}   // namespace f4m_142a42810

// @f4 0x142a42870
namespace f4m_142a42870 {
// src: PC_PDB_2019 0x142a42870: sBleedingOutMessage. One definition, two functions: its dynamic initializer 0x142a42870 and its atexit
// destructor 0x142bac0b0.
SettingT<GameSettingCollection> sBleedingOutMessage("sBleedingOutMessage", "You are bleeding out!");
}   // namespace f4m_142a42870

// @f4 0x142a428d0
namespace f4m_142a428d0 {
// src: PC_PDB_2019 0x142a428d0: sBooks. One definition, two functions: its dynamic initializer 0x142a428d0 and its atexit
// destructor 0x142bac0f0.
SettingT<GameSettingCollection> sBooks("sBooks", "BOOKS");
}   // namespace f4m_142a428d0

// @f4 0x142a42930
namespace f4m_142a42930 {
// src: PC_PDB_2019 0x142a42930: sBroken. One definition, two functions: its dynamic initializer 0x142a42930 and its atexit
// destructor 0x142bac130.
SettingT<GameSettingCollection> sBroken("sBroken", "[Locked - Broken]");
}   // namespace f4m_142a42930

// @f4 0x142a42990
namespace f4m_142a42990 {
// src: PC_PDB_2019 0x142a42990: sBuildBaseBot. One definition, two functions: its dynamic initializer 0x142a42990 and its atexit
// destructor 0x142bac170.
SettingT<GameSettingCollection> sBuildBaseBot("sBuildBaseBot", "Build base bot?");
}   // namespace f4m_142a42990

// @f4 0x142a429f0
namespace f4m_142a429f0 {
// src: PC_PDB_2019 0x142a429f0: sCanNotEquipWornEnchantment. One definition, two functions: its dynamic initializer 0x142a429f0 and its atexit
// destructor 0x142bac1b0.
SettingT<GameSettingCollection> sCanNotEquipWornEnchantment("sCanNotEquipWornEnchantment", "You cannot equip this item right now.");
}   // namespace f4m_142a429f0

// @f4 0x142a42a50
namespace f4m_142a42a50 {
// src: PC_PDB_2019 0x142a42a50: sCanNotReadBook. One definition, two functions: its dynamic initializer 0x142a42a50 and its atexit
// destructor 0x142bac1f0.
SettingT<GameSettingCollection> sCanNotReadBook("sCanNotReadBook", "You cannot read a book while in combat.");
}   // namespace f4m_142a42a50

// @f4 0x142a42ab0
namespace f4m_142a42ab0 {
// src: PC_PDB_2019 0x142a42ab0: sCanNotTrainAnymore. One definition, two functions: its dynamic initializer 0x142a42ab0 and its atexit
// destructor 0x142bac230.
SettingT<GameSettingCollection> sCanNotTrainAnymore("sCanNotTrainAnymore", "You have reached your training limit for your current level.");
}   // namespace f4m_142a42ab0

// @f4 0x142a42b10
namespace f4m_142a42b10 {
// src: PC_PDB_2019 0x142a42b10: sCanNotTrainHigher. One definition, two functions: its dynamic initializer 0x142a42b10 and its atexit
// destructor 0x142bac270.
SettingT<GameSettingCollection> sCanNotTrainHigher("sCanNotTrainHigher", "This NPC cannot help you train any higher.");
}   // namespace f4m_142a42b10

// @f4 0x142a42b70
namespace f4m_142a42b70 {
// src: PC_PDB_2019 0x142a42b70: sCancel. One definition, two functions: its dynamic initializer 0x142a42b70 and its atexit
// destructor 0x142bac2b0.
SettingT<GameSettingCollection> sCancel("sCancel", "Cancel");
}   // namespace f4m_142a42b70

// @f4 0x142a42bd0
namespace f4m_142a42bd0 {
// src: PC_PDB_2019 0x142a42bd0: sCannotBuildBaseBot. One definition, two functions: its dynamic initializer 0x142a42bd0 and its atexit
// destructor 0x142bac2f0.
SettingT<GameSettingCollection> sCannotBuildBaseBot("sCannotBuildBaseBot", "You lack the requirements to build the base bot.");
}   // namespace f4m_142a42bd0

// @f4 0x142a42c30
namespace f4m_142a42c30 {
// src: PC_PDB_2019 0x142a42c30: sCannotBuildMessage. One definition, two functions: its dynamic initializer 0x142a42c30 and its atexit
// destructor 0x142bac330.
SettingT<GameSettingCollection> sCannotBuildMessage("sCannotBuildMessage", "You lack the requirements to create this item.");
}   // namespace f4m_142a42c30

// @f4 0x142a42c90
namespace f4m_142a42c90 {
// src: PC_PDB_2019 0x142a42c90: sCannotRepairMessage. One definition, two functions: its dynamic initializer 0x142a42c90 and its atexit
// destructor 0x142bac370.
SettingT<GameSettingCollection> sCannotRepairMessage("sCannotRepairMessage", "You lack the requirements to repair this item.");
}   // namespace f4m_142a42c90

// @f4 0x142a42cf0
namespace f4m_142a42cf0 {
// src: PC_PDB_2019 0x142a42cf0: sCannotScrap. One definition, two functions: its dynamic initializer 0x142a42cf0 and its atexit
// destructor 0x142bac3b0.
SettingT<GameSettingCollection> sCannotScrap("sCannotScrap", "This item cannot be scrapped");
}   // namespace f4m_142a42cf0

// @f4 0x142a42d50
namespace f4m_142a42d50 {
// src: PC_PDB_2019 0x142a42d50: sCantEquipAttackCondition. One definition, two functions: its dynamic initializer 0x142a42d50 and its atexit
// destructor 0x142bac3f0.
SettingT<GameSettingCollection> sCantEquipAttackCondition("sCantEquipAttackCondition", "Cannot equip weapon, your arm is damaged.");
}   // namespace f4m_142a42d50

// @f4 0x142a42db0
namespace f4m_142a42db0 {
// src: PC_PDB_2019 0x142a42db0: sCantEquipBrokenItem. One definition, two functions: its dynamic initializer 0x142a42db0 and its atexit
// destructor 0x142bac430.
SettingT<GameSettingCollection> sCantEquipBrokenItem("sCantEquipBrokenItem", "You must repair this item before equipping it.");
}   // namespace f4m_142a42db0

// @f4 0x142a42e10
namespace f4m_142a42e10 {
// src: PC_PDB_2019 0x142a42e10: sCantEquipGeneric. One definition, two functions: its dynamic initializer 0x142a42e10 and its atexit
// destructor 0x142bac470.
SettingT<GameSettingCollection> sCantEquipGeneric("sCantEquipGeneric", "You cannot equip this item.");
}   // namespace f4m_142a42e10

// @f4 0x142a42e70
namespace f4m_142a42e70 {
// src: PC_PDB_2019 0x142a42e70: sCantEquipMods. One definition, two functions: its dynamic initializer 0x142a42e70 and its atexit
// destructor 0x142bac4b0.
SettingT<GameSettingCollection> sCantEquipMods("sCantEquipMods", "Mods can only be attached at a workbench.");
}   // namespace f4m_142a42e70

// @f4 0x142a42ed0
namespace f4m_142a42ed0 {
// src: PC_PDB_2019 0x142a42ed0: sCantEquipNonPA. One definition, two functions: its dynamic initializer 0x142a42ed0 and its atexit
// destructor 0x142bac4f0.
SettingT<GameSettingCollection> sCantEquipNonPA("sCantEquipNonPA", "You cannot equip this while in Power Armor.");
}   // namespace f4m_142a42ed0

// @f4 0x142a42f30
namespace f4m_142a42f30 {
// src: PC_PDB_2019 0x142a42f30: sCantEquipPA. One definition, two functions: its dynamic initializer 0x142a42f30 and its atexit
// destructor 0x142bac530.
SettingT<GameSettingCollection> sCantEquipPA("sCantEquipPA", "You must be in Power Armor to equip this.");
}   // namespace f4m_142a42f30

// @f4 0x142a42f90
namespace f4m_142a42f90 {
// src: PC_PDB_2019 0x142a42f90: sCantEquipPowerArmor. One definition, two functions: its dynamic initializer 0x142a42f90 and its atexit
// destructor 0x142bac570.
SettingT<GameSettingCollection> sCantEquipPowerArmor("sCantEquipPowerArmor", "Power armor training is required to equip this item.");
}   // namespace f4m_142a42f90

// @f4 0x142a42ff0
namespace f4m_142a42ff0 {
// src: PC_PDB_2019 0x142a42ff0: sCantExitPowerArmor. One definition, two functions: its dynamic initializer 0x142a42ff0 and its atexit
// destructor 0x142bac5b0.
SettingT<GameSettingCollection> sCantExitPowerArmor("sCantExitPowerArmor", "You can't exit your armor here.");
}   // namespace f4m_142a42ff0
