// src/f4staging/f4blk_142a40000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a47010
namespace f4m_142a47010 {
// src: PC_PDB_2019 0x142a47010: sHide. One definition, two functions: its dynamic initializer 0x142a47010 and its atexit
// destructor 0x142baf070.
SettingT<GameSettingCollection> sHide("sHide", "HIDE");
}   // namespace f4m_142a47010

// @f4 0x142a47070
namespace f4m_142a47070 {
// src: PC_PDB_2019 0x142a47070: sHigh. One definition, two functions: its dynamic initializer 0x142a47070 and its atexit
// destructor 0x142baf0b0.
SettingT<GameSettingCollection> sHigh("sHigh", "High");
}   // namespace f4m_142a47070

// @f4 0x142a470d0
namespace f4m_142a470d0 {
// src: PC_PDB_2019 0x142a470d0: sHolotape. One definition, two functions: its dynamic initializer 0x142a470d0 and its atexit
// destructor 0x142baf0f0.
SettingT<GameSettingCollection> sHolotape("sHolotape", "Holotape");
}   // namespace f4m_142a470d0

// @f4 0x142a47130
namespace f4m_142a47130 {
// src: PC_PDB_2019 0x142a47130: sIllusion. One definition, two functions: its dynamic initializer 0x142a47130 and its atexit
// destructor 0x142baf130.
SettingT<GameSettingCollection> sIllusion("sIllusion", "ILLUSION");
}   // namespace f4m_142a47130

// @f4 0x142a47190
namespace f4m_142a47190 {
// src: PC_PDB_2019 0x142a47190: sImmortalModeDeath. One definition, two functions: its dynamic initializer 0x142a47190 and its atexit
// destructor 0x142baf170.
SettingT<GameSettingCollection> sImmortalModeDeath("sImmortalModeDeath", "Player would have died.");
}   // namespace f4m_142a47190

// @f4 0x142a471f0
namespace f4m_142a471f0 {
// src: PC_PDB_2019 0x142a471f0: sImperial. One definition, two functions: its dynamic initializer 0x142a471f0 and its atexit
// destructor 0x142baf1b0.
SettingT<GameSettingCollection> sImperial("sImperial", "IMPERIAL");
}   // namespace f4m_142a471f0

// @f4 0x142a47250
namespace f4m_142a47250 {
// src: PC_PDB_2019 0x142a47250: sImpossibleLock. One definition, two functions: its dynamic initializer 0x142a47250 and its atexit
// destructor 0x142baf1f0.
SettingT<GameSettingCollection> sImpossibleLock("sImpossibleLock", "This lock cannot be picked. It requires a key to open.");
}   // namespace f4m_142a47250

// @f4 0x142a472b0
namespace f4m_142a472b0 {
// src: PC_PDB_2019 0x142a472b0: sImprovement. One definition, two functions: its dynamic initializer 0x142a472b0 and its atexit
// destructor 0x142baf230.
SettingT<GameSettingCollection> sImprovement("sImprovement", "Improvement");
}   // namespace f4m_142a472b0

// @f4 0x142a47310
namespace f4m_142a47310 {
// src: PC_PDB_2019 0x142a47310: sInaccessible. One definition, two functions: its dynamic initializer 0x142a47310 and its atexit
// destructor 0x142baf270.
SettingT<GameSettingCollection> sInaccessible("sInaccessible", "[INACCESSIBLE]");
}   // namespace f4m_142a47310

// @f4 0x142a47370
namespace f4m_142a47370 {
// src: PC_PDB_2019 0x142a47370: sIngredient. One definition, two functions: its dynamic initializer 0x142a47370 and its atexit
// destructor 0x142baf2b0.
SettingT<GameSettingCollection> sIngredient("sIngredient", "Ingredient");
}   // namespace f4m_142a47370

// @f4 0x142a473d0
namespace f4m_142a473d0 {
// src: PC_PDB_2019 0x142a473d0: sIngredientFail. One definition, two functions: its dynamic initializer 0x142a473d0 and its atexit
// destructor 0x142baf2f0.
SettingT<GameSettingCollection> sIngredientFail("sIngredientFail", " Ingredient had no effect.");
}   // namespace f4m_142a473d0

// @f4 0x142a47430
namespace f4m_142a47430 {
// src: PC_PDB_2019 0x142a47430: sIngredients. One definition, two functions: its dynamic initializer 0x142a47430 and its atexit
// destructor 0x142baf330.
SettingT<GameSettingCollection> sIngredients("sIngredients", "INGREDIENTS");
}   // namespace f4m_142a47430

// @f4 0x142a47490
namespace f4m_142a47490 {
// src: PC_PDB_2019 0x142a47490: sInsufficientGoldToTrain. One definition, two functions: its dynamic initializer 0x142a47490 and its atexit
// destructor 0x142baf370.
SettingT<GameSettingCollection> sInsufficientGoldToTrain("sInsufficientGoldToTrain", "You have insufficient gold to train.");
}   // namespace f4m_142a47490

// @f4 0x142a474f0
namespace f4m_142a474f0 {
// src: PC_PDB_2019 0x142a474f0: sInvalidPickpocket. One definition, two functions: its dynamic initializer 0x142a474f0 and its atexit
// destructor 0x142baf3b0.
SettingT<GameSettingCollection> sInvalidPickpocket("sInvalidPickpocket", "You cannot place items in a container while pickpocketing.");
}   // namespace f4m_142a474f0

// @f4 0x142a47550
namespace f4m_142a47550 {
// src: PC_PDB_2019 0x142a47550: sInventoryPlayerArmor. One definition, two functions: its dynamic initializer 0x142a47550 and its atexit
// destructor 0x142baf3f0.
SettingT<GameSettingCollection> sInventoryPlayerArmor("sInventoryPlayerArmor", "DR");
}   // namespace f4m_142a47550

// @f4 0x142a475b0
namespace f4m_142a475b0 {
// src: PC_PDB_2019 0x142a475b0: sInventoryPlayerDamage. One definition, two functions: its dynamic initializer 0x142a475b0 and its atexit
// destructor 0x142baf430.
SettingT<GameSettingCollection> sInventoryPlayerDamage("sInventoryPlayerDamage", "Damage");
}   // namespace f4m_142a475b0

// @f4 0x142a47610
namespace f4m_142a47610 {
// src: PC_PDB_2019 0x142a47610: sInventoryPlayerMoney. One definition, two functions: its dynamic initializer 0x142a47610 and its atexit
// destructor 0x142baf470.
SettingT<GameSettingCollection> sInventoryPlayerMoney("sInventoryPlayerMoney", "Caps");
}   // namespace f4m_142a47610

// @f4 0x142a47670
namespace f4m_142a47670 {
// src: PC_PDB_2019 0x142a47670: sInventoryPlayerMoneySingularLabel. One definition, two functions: its dynamic initializer 0x142a47670 and its atexit
// destructor 0x142baf4b0.
SettingT<GameSettingCollection> sInventoryPlayerMoneySingularLabel("sInventoryPlayerMoneySingularLabel", "cap");
}   // namespace f4m_142a47670

// @f4 0x142a476d0
namespace f4m_142a476d0 {
// src: PC_PDB_2019 0x142a476d0: sInventoryPlayerMoneySingularList. One definition, two functions: its dynamic initializer 0x142a476d0 and its atexit
// destructor 0x142baf4f0.
SettingT<GameSettingCollection> sInventoryPlayerMoneySingularList("sInventoryPlayerMoneySingularList", "Bottle Cap");
}   // namespace f4m_142a476d0

// @f4 0x142a47730
namespace f4m_142a47730 {
// src: PC_PDB_2019 0x142a47730: sInventoryPlayerWeight. One definition, two functions: its dynamic initializer 0x142a47730 and its atexit
// destructor 0x142baf530.
SettingT<GameSettingCollection> sInventoryPlayerWeight("sInventoryPlayerWeight", "Weight");
}   // namespace f4m_142a47730

// @f4 0x142a47790
namespace f4m_142a47790 {
// src: PC_PDB_2019 0x142a47790: sInvestConfirm. One definition, two functions: its dynamic initializer 0x142a47790 and its atexit
// destructor 0x142baf570.
SettingT<GameSettingCollection> sInvestConfirm("sInvestConfirm", "Invest %u caps?");
}   // namespace f4m_142a47790

// @f4 0x142a477f0
namespace f4m_142a477f0 {
// src: PC_PDB_2019 0x142a477f0: sInvestedInStore. One definition, two functions: its dynamic initializer 0x142a477f0 and its atexit
// destructor 0x142baf5b0.
SettingT<GameSettingCollection> sInvestedInStore("sInvestedInStore", "You've invested in this store.");
}   // namespace f4m_142a477f0

// @f4 0x142a47850
namespace f4m_142a47850 {
// src: PC_PDB_2019 0x142a47850: sIron. One definition, two functions: its dynamic initializer 0x142a47850 and its atexit
// destructor 0x142baf5f0.
SettingT<GameSettingCollection> sIron("sIron", "IRON");
}   // namespace f4m_142a47850

// @f4 0x142a478b0
namespace f4m_142a478b0 {
// src: PC_PDB_2019 0x142a478b0: sItem. One definition, two functions: its dynamic initializer 0x142a478b0 and its atexit
// destructor 0x142baf630.
SettingT<GameSettingCollection> sItem("sItem", "Item");
}   // namespace f4m_142a478b0

// @f4 0x142a47910
namespace f4m_142a47910 {
// src: PC_PDB_2019 0x142a47910: sItemCardACC. One definition, two functions: its dynamic initializer 0x142a47910 and its atexit
// destructor 0x142baf670.
SettingT<GameSettingCollection> sItemCardACC("sItemCardACC", "acc");
}   // namespace f4m_142a47910

// @f4 0x142a47970
namespace f4m_142a47970 {
// src: PC_PDB_2019 0x142a47970: sItemCardAMMO. One definition, two functions: its dynamic initializer 0x142a47970 and its atexit
// destructor 0x142baf6b0.
SettingT<GameSettingCollection> sItemCardAMMO("sItemCardAMMO", "ammo");
}   // namespace f4m_142a47970

// @f4 0x142a479d0
namespace f4m_142a479d0 {
// src: PC_PDB_2019 0x142a479d0: sItemCardAR. One definition, two functions: its dynamic initializer 0x142a479d0 and its atexit
// destructor 0x142baf6f0.
SettingT<GameSettingCollection> sItemCardAR("sItemCardAR", "dr");
}   // namespace f4m_142a479d0

// @f4 0x142a47a30
namespace f4m_142a47a30 {
// src: PC_PDB_2019 0x142a47a30: sItemCardCND. One definition, two functions: its dynamic initializer 0x142a47a30 and its atexit
// destructor 0x142baf730.
SettingT<GameSettingCollection> sItemCardCND("sItemCardCND", "cnd");
}   // namespace f4m_142a47a30

// @f4 0x142a47a90
namespace f4m_142a47a90 {
// src: PC_PDB_2019 0x142a47a90: sItemCardCarryWt. One definition, two functions: its dynamic initializer 0x142a47a90 and its atexit
// destructor 0x142baf770.
SettingT<GameSettingCollection> sItemCardCarryWt("sItemCardCarryWt", "Carry Weight");
}   // namespace f4m_142a47a90

// @f4 0x142a47af0
namespace f4m_142a47af0 {
// src: PC_PDB_2019 0x142a47af0: sItemCardCharge. One definition, two functions: its dynamic initializer 0x142a47af0 and its atexit
// destructor 0x142baf7b0.
SettingT<GameSettingCollection> sItemCardCharge("sItemCardCharge", "charge");
}   // namespace f4m_142a47af0

// @f4 0x142a47b50
namespace f4m_142a47b50 {
// src: PC_PDB_2019 0x142a47b50: sItemCardDMG. One definition, two functions: its dynamic initializer 0x142a47b50 and its atexit
// destructor 0x142baf7f0.
SettingT<GameSettingCollection> sItemCardDMG("sItemCardDMG", "dmg");
}   // namespace f4m_142a47b50

// @f4 0x142a47bb0
namespace f4m_142a47bb0 {
// src: PC_PDB_2019 0x142a47bb0: sItemCardDR. One definition, two functions: its dynamic initializer 0x142a47bb0 and its atexit
// destructor 0x142baf830.
SettingT<GameSettingCollection> sItemCardDR("sItemCardDR", "dr");
}   // namespace f4m_142a47bb0

// @f4 0x142a47c10
namespace f4m_142a47c10 {
// src: PC_PDB_2019 0x142a47c10: sItemCardMax. One definition, two functions: its dynamic initializer 0x142a47c10 and its atexit
// destructor 0x142baf870.
SettingT<GameSettingCollection> sItemCardMax("sItemCardMax", "Max %s");
}   // namespace f4m_142a47c10

// @f4 0x142a47c70
namespace f4m_142a47c70 {
// src: PC_PDB_2019 0x142a47c70: sItemCardRNG. One definition, two functions: its dynamic initializer 0x142a47c70 and its atexit
// destructor 0x142baf8b0.
SettingT<GameSettingCollection> sItemCardRNG("sItemCardRNG", "rng");
}   // namespace f4m_142a47c70

// @f4 0x142a47cd0
namespace f4m_142a47cd0 {
// src: PC_PDB_2019 0x142a47cd0: sItemCardROF. One definition, two functions: its dynamic initializer 0x142a47cd0 and its atexit
// destructor 0x142baf8f0.
SettingT<GameSettingCollection> sItemCardROF("sItemCardROF", "ROF");
}   // namespace f4m_142a47cd0

// @f4 0x142a47d30
namespace f4m_142a47d30 {
// src: PC_PDB_2019 0x142a47d30: sItemCardStolen. One definition, two functions: its dynamic initializer 0x142a47d30 and its atexit
// destructor 0x142baf930.
SettingT<GameSettingCollection> sItemCardStolen("sItemCardStolen", "stolen");
}   // namespace f4m_142a47d30

// @f4 0x142a47d90
namespace f4m_142a47d90 {
// src: PC_PDB_2019 0x142a47d90: sItemCardVAL. One definition, two functions: its dynamic initializer 0x142a47d90 and its atexit
// destructor 0x142baf970.
SettingT<GameSettingCollection> sItemCardVAL("sItemCardVAL", "val");
}   // namespace f4m_142a47d90

// @f4 0x142a47df0
namespace f4m_142a47df0 {
// src: PC_PDB_2019 0x142a47df0: sItemCardWT. One definition, two functions: its dynamic initializer 0x142a47df0 and its atexit
// destructor 0x142baf9b0.
SettingT<GameSettingCollection> sItemCardWT("sItemCardWT", "wt");
}   // namespace f4m_142a47df0

// @f4 0x142a47e50
namespace f4m_142a47e50 {
// src: PC_PDB_2019 0x142a47e50: sItemTooExpensive. One definition, two functions: its dynamic initializer 0x142a47e50 and its atexit
// destructor 0x142baf9f0.
SettingT<GameSettingCollection> sItemTooExpensive("sItemTooExpensive", "You don't have enough gold.");
}   // namespace f4m_142a47e50

// @f4 0x142a47eb0
namespace f4m_142a47eb0 {
// src: PC_PDB_2019 0x142a47eb0: sItemTooHeavy. One definition, two functions: its dynamic initializer 0x142a47eb0 and its atexit
// destructor 0x142bafa30.
SettingT<GameSettingCollection> sItemTooHeavy("sItemTooHeavy", "The item is too heavy to carry.");
}   // namespace f4m_142a47eb0

// @f4 0x142a47f10
namespace f4m_142a47f10 {
// src: PC_PDB_2019 0x142a47f10: sJewelry. One definition, two functions: its dynamic initializer 0x142a47f10 and its atexit
// destructor 0x142bafa70.
SettingT<GameSettingCollection> sJewelry("sJewelry", "JEWELRY");
}   // namespace f4m_142a47f10

// @f4 0x142a47f70
namespace f4m_142a47f70 {
// src: PC_PDB_2019 0x142a47f70: sJourneyman. One definition, two functions: its dynamic initializer 0x142a47f70 and its atexit
// destructor 0x142bafab0.
SettingT<GameSettingCollection> sJourneyman("sJourneyman", "Journeyman");
}   // namespace f4m_142a47f70

// @f4 0x142a47fd0
namespace f4m_142a47fd0 {
// src: PC_PDB_2019 0x142a47fd0: sJourneymanDisplayName. One definition, two functions: its dynamic initializer 0x142a47fd0 and its atexit
// destructor 0x142bafaf0.
SettingT<GameSettingCollection> sJourneymanDisplayName("sJourneymanDisplayName", "Journeyman");
}   // namespace f4m_142a47fd0
