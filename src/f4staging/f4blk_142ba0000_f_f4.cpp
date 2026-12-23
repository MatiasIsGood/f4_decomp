// src/f4staging/f4blk_142ba0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142baf030
namespace f4m_142baf030 {
// src: PC_PDB_2019 0x142a46fb0: sHeavyArmorSink. One definition, two functions: its dynamic initializer 0x142a46fb0 and its atexit
// destructor 0x142baf030.
SettingT<GameSettingCollection> sHeavyArmorSink("sHeavyArmorSink", "Your heavy armor is causing you to sink.");
}   // namespace f4m_142baf030

// @f4 0x142baf070
namespace f4m_142baf070 {
// src: PC_PDB_2019 0x142a47010: sHide. One definition, two functions: its dynamic initializer 0x142a47010 and its atexit
// destructor 0x142baf070.
SettingT<GameSettingCollection> sHide("sHide", "HIDE");
}   // namespace f4m_142baf070

// @f4 0x142baf0b0
namespace f4m_142baf0b0 {
// src: PC_PDB_2019 0x142a47070: sHigh. One definition, two functions: its dynamic initializer 0x142a47070 and its atexit
// destructor 0x142baf0b0.
SettingT<GameSettingCollection> sHigh("sHigh", "High");
}   // namespace f4m_142baf0b0

// @f4 0x142baf0f0
namespace f4m_142baf0f0 {
// src: PC_PDB_2019 0x142a470d0: sHolotape. One definition, two functions: its dynamic initializer 0x142a470d0 and its atexit
// destructor 0x142baf0f0.
SettingT<GameSettingCollection> sHolotape("sHolotape", "Holotape");
}   // namespace f4m_142baf0f0

// @f4 0x142baf130
namespace f4m_142baf130 {
// src: PC_PDB_2019 0x142a47130: sIllusion. One definition, two functions: its dynamic initializer 0x142a47130 and its atexit
// destructor 0x142baf130.
SettingT<GameSettingCollection> sIllusion("sIllusion", "ILLUSION");
}   // namespace f4m_142baf130

// @f4 0x142baf170
namespace f4m_142baf170 {
// src: PC_PDB_2019 0x142a47190: sImmortalModeDeath. One definition, two functions: its dynamic initializer 0x142a47190 and its atexit
// destructor 0x142baf170.
SettingT<GameSettingCollection> sImmortalModeDeath("sImmortalModeDeath", "Player would have died.");
}   // namespace f4m_142baf170

// @f4 0x142baf1b0
namespace f4m_142baf1b0 {
// src: PC_PDB_2019 0x142a471f0: sImperial. One definition, two functions: its dynamic initializer 0x142a471f0 and its atexit
// destructor 0x142baf1b0.
SettingT<GameSettingCollection> sImperial("sImperial", "IMPERIAL");
}   // namespace f4m_142baf1b0

// @f4 0x142baf1f0
namespace f4m_142baf1f0 {
// src: PC_PDB_2019 0x142a47250: sImpossibleLock. One definition, two functions: its dynamic initializer 0x142a47250 and its atexit
// destructor 0x142baf1f0.
SettingT<GameSettingCollection> sImpossibleLock("sImpossibleLock", "This lock cannot be picked. It requires a key to open.");
}   // namespace f4m_142baf1f0

// @f4 0x142baf230
namespace f4m_142baf230 {
// src: PC_PDB_2019 0x142a472b0: sImprovement. One definition, two functions: its dynamic initializer 0x142a472b0 and its atexit
// destructor 0x142baf230.
SettingT<GameSettingCollection> sImprovement("sImprovement", "Improvement");
}   // namespace f4m_142baf230

// @f4 0x142baf270
namespace f4m_142baf270 {
// src: PC_PDB_2019 0x142a47310: sInaccessible. One definition, two functions: its dynamic initializer 0x142a47310 and its atexit
// destructor 0x142baf270.
SettingT<GameSettingCollection> sInaccessible("sInaccessible", "[INACCESSIBLE]");
}   // namespace f4m_142baf270

// @f4 0x142baf2b0
namespace f4m_142baf2b0 {
// src: PC_PDB_2019 0x142a47370: sIngredient. One definition, two functions: its dynamic initializer 0x142a47370 and its atexit
// destructor 0x142baf2b0.
SettingT<GameSettingCollection> sIngredient("sIngredient", "Ingredient");
}   // namespace f4m_142baf2b0

// @f4 0x142baf2f0
namespace f4m_142baf2f0 {
// src: PC_PDB_2019 0x142a473d0: sIngredientFail. One definition, two functions: its dynamic initializer 0x142a473d0 and its atexit
// destructor 0x142baf2f0.
SettingT<GameSettingCollection> sIngredientFail("sIngredientFail", " Ingredient had no effect.");
}   // namespace f4m_142baf2f0

// @f4 0x142baf330
namespace f4m_142baf330 {
// src: PC_PDB_2019 0x142a47430: sIngredients. One definition, two functions: its dynamic initializer 0x142a47430 and its atexit
// destructor 0x142baf330.
SettingT<GameSettingCollection> sIngredients("sIngredients", "INGREDIENTS");
}   // namespace f4m_142baf330

// @f4 0x142baf370
namespace f4m_142baf370 {
// src: PC_PDB_2019 0x142a47490: sInsufficientGoldToTrain. One definition, two functions: its dynamic initializer 0x142a47490 and its atexit
// destructor 0x142baf370.
SettingT<GameSettingCollection> sInsufficientGoldToTrain("sInsufficientGoldToTrain", "You have insufficient gold to train.");
}   // namespace f4m_142baf370

// @f4 0x142baf3b0
namespace f4m_142baf3b0 {
// src: PC_PDB_2019 0x142a474f0: sInvalidPickpocket. One definition, two functions: its dynamic initializer 0x142a474f0 and its atexit
// destructor 0x142baf3b0.
SettingT<GameSettingCollection> sInvalidPickpocket("sInvalidPickpocket", "You cannot place items in a container while pickpocketing.");
}   // namespace f4m_142baf3b0

// @f4 0x142baf3f0
namespace f4m_142baf3f0 {
// src: PC_PDB_2019 0x142a47550: sInventoryPlayerArmor. One definition, two functions: its dynamic initializer 0x142a47550 and its atexit
// destructor 0x142baf3f0.
SettingT<GameSettingCollection> sInventoryPlayerArmor("sInventoryPlayerArmor", "DR");
}   // namespace f4m_142baf3f0

// @f4 0x142baf430
namespace f4m_142baf430 {
// src: PC_PDB_2019 0x142a475b0: sInventoryPlayerDamage. One definition, two functions: its dynamic initializer 0x142a475b0 and its atexit
// destructor 0x142baf430.
SettingT<GameSettingCollection> sInventoryPlayerDamage("sInventoryPlayerDamage", "Damage");
}   // namespace f4m_142baf430

// @f4 0x142baf470
namespace f4m_142baf470 {
// src: PC_PDB_2019 0x142a47610: sInventoryPlayerMoney. One definition, two functions: its dynamic initializer 0x142a47610 and its atexit
// destructor 0x142baf470.
SettingT<GameSettingCollection> sInventoryPlayerMoney("sInventoryPlayerMoney", "Caps");
}   // namespace f4m_142baf470

// @f4 0x142baf4b0
namespace f4m_142baf4b0 {
// src: PC_PDB_2019 0x142a47670: sInventoryPlayerMoneySingularLabel. One definition, two functions: its dynamic initializer 0x142a47670 and its atexit
// destructor 0x142baf4b0.
SettingT<GameSettingCollection> sInventoryPlayerMoneySingularLabel("sInventoryPlayerMoneySingularLabel", "cap");
}   // namespace f4m_142baf4b0

// @f4 0x142baf4f0
namespace f4m_142baf4f0 {
// src: PC_PDB_2019 0x142a476d0: sInventoryPlayerMoneySingularList. One definition, two functions: its dynamic initializer 0x142a476d0 and its atexit
// destructor 0x142baf4f0.
SettingT<GameSettingCollection> sInventoryPlayerMoneySingularList("sInventoryPlayerMoneySingularList", "Bottle Cap");
}   // namespace f4m_142baf4f0

// @f4 0x142baf530
namespace f4m_142baf530 {
// src: PC_PDB_2019 0x142a47730: sInventoryPlayerWeight. One definition, two functions: its dynamic initializer 0x142a47730 and its atexit
// destructor 0x142baf530.
SettingT<GameSettingCollection> sInventoryPlayerWeight("sInventoryPlayerWeight", "Weight");
}   // namespace f4m_142baf530

// @f4 0x142baf570
namespace f4m_142baf570 {
// src: PC_PDB_2019 0x142a47790: sInvestConfirm. One definition, two functions: its dynamic initializer 0x142a47790 and its atexit
// destructor 0x142baf570.
SettingT<GameSettingCollection> sInvestConfirm("sInvestConfirm", "Invest %u caps?");
}   // namespace f4m_142baf570

// @f4 0x142baf5b0
namespace f4m_142baf5b0 {
// src: PC_PDB_2019 0x142a477f0: sInvestedInStore. One definition, two functions: its dynamic initializer 0x142a477f0 and its atexit
// destructor 0x142baf5b0.
SettingT<GameSettingCollection> sInvestedInStore("sInvestedInStore", "You've invested in this store.");
}   // namespace f4m_142baf5b0

// @f4 0x142baf5f0
namespace f4m_142baf5f0 {
// src: PC_PDB_2019 0x142a47850: sIron. One definition, two functions: its dynamic initializer 0x142a47850 and its atexit
// destructor 0x142baf5f0.
SettingT<GameSettingCollection> sIron("sIron", "IRON");
}   // namespace f4m_142baf5f0

// @f4 0x142baf630
namespace f4m_142baf630 {
// src: PC_PDB_2019 0x142a478b0: sItem. One definition, two functions: its dynamic initializer 0x142a478b0 and its atexit
// destructor 0x142baf630.
SettingT<GameSettingCollection> sItem("sItem", "Item");
}   // namespace f4m_142baf630

// @f4 0x142baf670
namespace f4m_142baf670 {
// src: PC_PDB_2019 0x142a47910: sItemCardACC. One definition, two functions: its dynamic initializer 0x142a47910 and its atexit
// destructor 0x142baf670.
SettingT<GameSettingCollection> sItemCardACC("sItemCardACC", "acc");
}   // namespace f4m_142baf670

// @f4 0x142baf6b0
namespace f4m_142baf6b0 {
// src: PC_PDB_2019 0x142a47970: sItemCardAMMO. One definition, two functions: its dynamic initializer 0x142a47970 and its atexit
// destructor 0x142baf6b0.
SettingT<GameSettingCollection> sItemCardAMMO("sItemCardAMMO", "ammo");
}   // namespace f4m_142baf6b0

// @f4 0x142baf6f0
namespace f4m_142baf6f0 {
// src: PC_PDB_2019 0x142a479d0: sItemCardAR. One definition, two functions: its dynamic initializer 0x142a479d0 and its atexit
// destructor 0x142baf6f0.
SettingT<GameSettingCollection> sItemCardAR("sItemCardAR", "dr");
}   // namespace f4m_142baf6f0

// @f4 0x142baf730
namespace f4m_142baf730 {
// src: PC_PDB_2019 0x142a47a30: sItemCardCND. One definition, two functions: its dynamic initializer 0x142a47a30 and its atexit
// destructor 0x142baf730.
SettingT<GameSettingCollection> sItemCardCND("sItemCardCND", "cnd");
}   // namespace f4m_142baf730

// @f4 0x142baf770
namespace f4m_142baf770 {
// src: PC_PDB_2019 0x142a47a90: sItemCardCarryWt. One definition, two functions: its dynamic initializer 0x142a47a90 and its atexit
// destructor 0x142baf770.
SettingT<GameSettingCollection> sItemCardCarryWt("sItemCardCarryWt", "Carry Weight");
}   // namespace f4m_142baf770

// @f4 0x142baf7b0
namespace f4m_142baf7b0 {
// src: PC_PDB_2019 0x142a47af0: sItemCardCharge. One definition, two functions: its dynamic initializer 0x142a47af0 and its atexit
// destructor 0x142baf7b0.
SettingT<GameSettingCollection> sItemCardCharge("sItemCardCharge", "charge");
}   // namespace f4m_142baf7b0

// @f4 0x142baf7f0
namespace f4m_142baf7f0 {
// src: PC_PDB_2019 0x142a47b50: sItemCardDMG. One definition, two functions: its dynamic initializer 0x142a47b50 and its atexit
// destructor 0x142baf7f0.
SettingT<GameSettingCollection> sItemCardDMG("sItemCardDMG", "dmg");
}   // namespace f4m_142baf7f0

// @f4 0x142baf830
namespace f4m_142baf830 {
// src: PC_PDB_2019 0x142a47bb0: sItemCardDR. One definition, two functions: its dynamic initializer 0x142a47bb0 and its atexit
// destructor 0x142baf830.
SettingT<GameSettingCollection> sItemCardDR("sItemCardDR", "dr");
}   // namespace f4m_142baf830

// @f4 0x142baf870
namespace f4m_142baf870 {
// src: PC_PDB_2019 0x142a47c10: sItemCardMax. One definition, two functions: its dynamic initializer 0x142a47c10 and its atexit
// destructor 0x142baf870.
SettingT<GameSettingCollection> sItemCardMax("sItemCardMax", "Max %s");
}   // namespace f4m_142baf870

// @f4 0x142baf8b0
namespace f4m_142baf8b0 {
// src: PC_PDB_2019 0x142a47c70: sItemCardRNG. One definition, two functions: its dynamic initializer 0x142a47c70 and its atexit
// destructor 0x142baf8b0.
SettingT<GameSettingCollection> sItemCardRNG("sItemCardRNG", "rng");
}   // namespace f4m_142baf8b0

// @f4 0x142baf8f0
namespace f4m_142baf8f0 {
// src: PC_PDB_2019 0x142a47cd0: sItemCardROF. One definition, two functions: its dynamic initializer 0x142a47cd0 and its atexit
// destructor 0x142baf8f0.
SettingT<GameSettingCollection> sItemCardROF("sItemCardROF", "ROF");
}   // namespace f4m_142baf8f0

// @f4 0x142baf930
namespace f4m_142baf930 {
// src: PC_PDB_2019 0x142a47d30: sItemCardStolen. One definition, two functions: its dynamic initializer 0x142a47d30 and its atexit
// destructor 0x142baf930.
SettingT<GameSettingCollection> sItemCardStolen("sItemCardStolen", "stolen");
}   // namespace f4m_142baf930

// @f4 0x142baf970
namespace f4m_142baf970 {
// src: PC_PDB_2019 0x142a47d90: sItemCardVAL. One definition, two functions: its dynamic initializer 0x142a47d90 and its atexit
// destructor 0x142baf970.
SettingT<GameSettingCollection> sItemCardVAL("sItemCardVAL", "val");
}   // namespace f4m_142baf970

// @f4 0x142baf9b0
namespace f4m_142baf9b0 {
// src: PC_PDB_2019 0x142a47df0: sItemCardWT. One definition, two functions: its dynamic initializer 0x142a47df0 and its atexit
// destructor 0x142baf9b0.
SettingT<GameSettingCollection> sItemCardWT("sItemCardWT", "wt");
}   // namespace f4m_142baf9b0

// @f4 0x142baf9f0
namespace f4m_142baf9f0 {
// src: PC_PDB_2019 0x142a47e50: sItemTooExpensive. One definition, two functions: its dynamic initializer 0x142a47e50 and its atexit
// destructor 0x142baf9f0.
SettingT<GameSettingCollection> sItemTooExpensive("sItemTooExpensive", "You don't have enough gold.");
}   // namespace f4m_142baf9f0

// @f4 0x142bafa30
namespace f4m_142bafa30 {
// src: PC_PDB_2019 0x142a47eb0: sItemTooHeavy. One definition, two functions: its dynamic initializer 0x142a47eb0 and its atexit
// destructor 0x142bafa30.
SettingT<GameSettingCollection> sItemTooHeavy("sItemTooHeavy", "The item is too heavy to carry.");
}   // namespace f4m_142bafa30

// @f4 0x142bafa70
namespace f4m_142bafa70 {
// src: PC_PDB_2019 0x142a47f10: sJewelry. One definition, two functions: its dynamic initializer 0x142a47f10 and its atexit
// destructor 0x142bafa70.
SettingT<GameSettingCollection> sJewelry("sJewelry", "JEWELRY");
}   // namespace f4m_142bafa70

// @f4 0x142bafab0
namespace f4m_142bafab0 {
// src: PC_PDB_2019 0x142a47f70: sJourneyman. One definition, two functions: its dynamic initializer 0x142a47f70 and its atexit
// destructor 0x142bafab0.
SettingT<GameSettingCollection> sJourneyman("sJourneyman", "Journeyman");
}   // namespace f4m_142bafab0

// @f4 0x142bafaf0
namespace f4m_142bafaf0 {
// src: PC_PDB_2019 0x142a47fd0: sJourneymanDisplayName. One definition, two functions: its dynamic initializer 0x142a47fd0 and its atexit
// destructor 0x142bafaf0.
SettingT<GameSettingCollection> sJourneymanDisplayName("sJourneymanDisplayName", "Journeyman");
}   // namespace f4m_142bafaf0

// @f4 0x142bafb30
namespace f4m_142bafb30 {
// src: PC_PDB_2019 0x142a48030: sJunk. One definition, two functions: its dynamic initializer 0x142a48030 and its atexit
// destructor 0x142bafb30.
SettingT<GameSettingCollection> sJunk("sJunk", "Junk");
}   // namespace f4m_142bafb30

// @f4 0x142bafb70
namespace f4m_142bafb70 {
// src: PC_PDB_2019 0x142a48090: sKeys. One definition, two functions: its dynamic initializer 0x142a48090 and its atexit
// destructor 0x142bafb70.
SettingT<GameSettingCollection> sKeys("sKeys", "KEYS");
}   // namespace f4m_142bafb70

// @f4 0x142bafbb0
namespace f4m_142bafbb0 {
// src: PC_PDB_2019 0x142a480f0: sKinectAllyTooFarToTrade. One definition, two functions: its dynamic initializer 0x142a480f0 and its atexit
// destructor 0x142bafbb0.
SettingT<GameSettingCollection> sKinectAllyTooFarToTrade("sKinectAllyTooFarToTrade", "Your follower is too far to trade with.");
}   // namespace f4m_142bafbb0

// @f4 0x142bafbf0
namespace f4m_142bafbf0 {
// src: PC_PDB_2019 0x142a48150: sKinectCantInit. One definition, two functions: its dynamic initializer 0x142a48150 and its atexit
// destructor 0x142bafbf0.
SettingT<GameSettingCollection> sKinectCantInit("sKinectCantInit", "The Kinect Sensor has failed to initialize. Voice commands have been disabled. Ensure that your Kinect Sensor is connected and updated.");
}   // namespace f4m_142bafbf0

// @f4 0x142bafc30
namespace f4m_142bafc30 {
// src: PC_PDB_2019 0x142a481b0: sKinectNotCalibrated. One definition, two functions: its dynamic initializer 0x142a481b0 and its atexit
// destructor 0x142bafc30.
SettingT<GameSettingCollection> sKinectNotCalibrated("sKinectNotCalibrated", "Your Kinect Sensor has not been calibrated. Voice commands have been disabled. Please use the Kinect Tuner to calibrate your Kinect Sensor.");
}   // namespace f4m_142bafc30

// @f4 0x142bafc70
namespace f4m_142bafc70 {
// src: PC_PDB_2019 0x142a48210: sKnownEffects. One definition, two functions: its dynamic initializer 0x142a48210 and its atexit
// destructor 0x142bafc70.
SettingT<GameSettingCollection> sKnownEffects("sKnownEffects", "Known Effects");
}   // namespace f4m_142bafc70

// @f4 0x142bafcb0
namespace f4m_142bafcb0 {
// src: PC_PDB_2019 0x142a48270: sLackRequiredPerkToImproveMagical. One definition, two functions: its dynamic initializer 0x142a48270 and its atexit
// destructor 0x142bafcb0.
SettingT<GameSettingCollection> sLackRequiredPerkToImproveMagical("sLackRequiredPerkToImproveMagical", "You lack the perk to improve magical items");
}   // namespace f4m_142bafcb0

// @f4 0x142bafcf0
namespace f4m_142bafcf0 {
// src: PC_PDB_2019 0x142a482d0: sLackRequiredPerksToImprove. One definition, two functions: its dynamic initializer 0x142a482d0 and its atexit
// destructor 0x142bafcf0.
SettingT<GameSettingCollection> sLackRequiredPerksToImprove("sLackRequiredPerksToImprove", "You lack the required perks to improve this item");
}   // namespace f4m_142bafcf0

// @f4 0x142bafd30
namespace f4m_142bafd30 {
// src: PC_PDB_2019 0x142a48330: sLackRequiredSkillToImprove. One definition, two functions: its dynamic initializer 0x142a48330 and its atexit
// destructor 0x142bafd30.
SettingT<GameSettingCollection> sLackRequiredSkillToImprove("sLackRequiredSkillToImprove", "You lack the required skill to improve this item");
}   // namespace f4m_142bafd30

// @f4 0x142bafd70
namespace f4m_142bafd70 {
// src: PC_PDB_2019 0x142a48390: sLackRequiredToCreate. One definition, two functions: its dynamic initializer 0x142a48390 and its atexit
// destructor 0x142bafd70.
SettingT<GameSettingCollection> sLackRequiredToCreate("sLackRequiredToCreate", "You lack the required components to create this item");
}   // namespace f4m_142bafd70

// @f4 0x142bafdb0
namespace f4m_142bafdb0 {
// src: PC_PDB_2019 0x142a483f0: sLackRequiredToImprove. One definition, two functions: its dynamic initializer 0x142a483f0 and its atexit
// destructor 0x142bafdb0.
SettingT<GameSettingCollection> sLackRequiredToImprove("sLackRequiredToImprove", "You lack the required components to improve this item");
}   // namespace f4m_142bafdb0

// @f4 0x142bafdf0
namespace f4m_142bafdf0 {
// src: PC_PDB_2019 0x142a48450: sLarge. One definition, two functions: its dynamic initializer 0x142a48450 and its atexit
// destructor 0x142bafdf0.
SettingT<GameSettingCollection> sLarge("sLarge", "Large");
}   // namespace f4m_142bafdf0

// @f4 0x142bafe30
namespace f4m_142bafe30 {
// src: PC_PDB_2019 0x142a484b0: sLearn. One definition, two functions: its dynamic initializer 0x142a484b0 and its atexit
// destructor 0x142bafe30.
SettingT<GameSettingCollection> sLearn("sLearn", "Learn");
}   // namespace f4m_142bafe30

// @f4 0x142bafe70
namespace f4m_142bafe70 {
// src: PC_PDB_2019 0x142a48510: sLearningEnchantments. One definition, two functions: its dynamic initializer 0x142a48510 and its atexit
// destructor 0x142bafe70.
SettingT<GameSettingCollection> sLearningEnchantments("sLearningEnchantments", "Learning Enchantments");
}   // namespace f4m_142bafe70

// @f4 0x142bafeb0
namespace f4m_142bafeb0 {
// src: PC_PDB_2019 0x142a48570: sLeather. One definition, two functions: its dynamic initializer 0x142a48570 and its atexit
// destructor 0x142bafeb0.
SettingT<GameSettingCollection> sLeather("sLeather", "LEATHER");
}   // namespace f4m_142bafeb0

// @f4 0x142bafef0
namespace f4m_142bafef0 {
// src: PC_PDB_2019 0x142a485d0: sLevelAbbrev. One definition, two functions: its dynamic initializer 0x142a485d0 and its atexit
// destructor 0x142bafef0.
SettingT<GameSettingCollection> sLevelAbbrev("sLevelAbbrev", "Level");
}   // namespace f4m_142bafef0

// @f4 0x142baff30
namespace f4m_142baff30 {
// src: PC_PDB_2019 0x142a48630: sLevelProgress. One definition, two functions: its dynamic initializer 0x142a48630 and its atexit
// destructor 0x142baff30.
SettingT<GameSettingCollection> sLevelProgress("sLevelProgress", "Level Progress");
}   // namespace f4m_142baff30

// @f4 0x142baff70
namespace f4m_142baff70 {
// src: PC_PDB_2019 0x142a48690: sLevelUpAvailable. One definition, two functions: its dynamic initializer 0x142a48690 and its atexit
// destructor 0x142baff70.
SettingT<GameSettingCollection> sLevelUpAvailable("sLevelUpAvailable", "Open the Perks menu to level up.");
}   // namespace f4m_142baff70

// @f4 0x142baffb0
namespace f4m_142baffb0 {
// src: PC_PDB_2019 0x142a486f0: sLevelUpPromptText. One definition, two functions: its dynamic initializer 0x142a486f0 and its atexit
// destructor 0x142baffb0.
SettingT<GameSettingCollection> sLevelUpPromptText("sLevelUpPromptText", "Hold [Pipboy] to open Perks menu.");
}   // namespace f4m_142baffb0

// @f4 0x142bafff0
namespace f4m_142bafff0 {
// src: PC_PDB_2019 0x142a48750: sLoadFromMainMenu. One definition, two functions: its dynamic initializer 0x142a48750 and its atexit
// destructor 0x142bafff0.
SettingT<GameSettingCollection> sLoadFromMainMenu("sLoadFromMainMenu", "Are you sure you want to load this game?");
}   // namespace f4m_142bafff0
