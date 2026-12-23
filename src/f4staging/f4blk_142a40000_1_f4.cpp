// src/f4staging/f4blk_142a40000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a41010
namespace f4m_142a41010 {
// src: PC_PDB_2019 0x142a41010: iHairColor12. One definition, two functions: its dynamic initializer 0x142a41010 and its atexit
// destructor 0x142bab070.
SettingT<GameSettingCollection> iHairColor12("iHairColor12", 2958114);
}   // namespace f4m_142a41010

// @f4 0x142a41070
namespace f4m_142a41070 {
// src: PC_PDB_2019 0x142a41070: iHairColor13. One definition, two functions: its dynamic initializer 0x142a41070 and its atexit
// destructor 0x142bab0b0.
SettingT<GameSettingCollection> iHairColor13("iHairColor13", 2239537);
}   // namespace f4m_142a41070

// @f4 0x142a410d0
namespace f4m_142a410d0 {
// src: PC_PDB_2019 0x142a410d0: iHairColor14. One definition, two functions: its dynamic initializer 0x142a410d0 and its atexit
// destructor 0x142bab0f0.
SettingT<GameSettingCollection> iHairColor14("iHairColor14", 7237230);
}   // namespace f4m_142a410d0

// @f4 0x142a41130
namespace f4m_142a41130 {
// src: PC_PDB_2019 0x142a41130: iHairColor15. One definition, two functions: its dynamic initializer 0x142a41130 and its atexit
// destructor 0x142bab130.
SettingT<GameSettingCollection> iHairColor15("iHairColor15", 5400188);
}   // namespace f4m_142a41130

// @f4 0x142a41190
namespace f4m_142a41190 {
// src: PC_PDB_2019 0x142a41190: iInventoryAskQuantityAt. One definition, two functions: its dynamic initializer 0x142a41190 and its atexit
// destructor 0x142bab170.
SettingT<GameSettingCollection> iInventoryAskQuantityAt("iInventoryAskQuantityAt", 5);
}   // namespace f4m_142a41190

// @f4 0x142a411f0
namespace f4m_142a411f0 {
// src: PC_PDB_2019 0x142a411f0: iLevelUpReminder. One definition, two functions: its dynamic initializer 0x142a411f0 and its atexit
// destructor 0x142bab1b0.
SettingT<GameSettingCollection> iLevelUpReminder("iLevelUpReminder", 300000);
}   // namespace f4m_142a411f0

// @f4 0x142a41250
namespace f4m_142a41250 {
// src: PC_PDB_2019 0x142a41250: iMapMarkerFadeStartDistance. One definition, two functions: its dynamic initializer 0x142a41250 and its atexit
// destructor 0x142bab1f0.
SettingT<GameSettingCollection> iMapMarkerFadeStartDistance("iMapMarkerFadeStartDistance", 7500);
}   // namespace f4m_142a41250

// @f4 0x142a412b0
namespace f4m_142a412b0 {
// src: PC_PDB_2019 0x142a412b0: iMapMarkerFullAlphaDistance. One definition, two functions: its dynamic initializer 0x142a412b0 and its atexit
// destructor 0x142bab230.
SettingT<GameSettingCollection> iMapMarkerFullAlphaDistance("iMapMarkerFullAlphaDistance", 100);
}   // namespace f4m_142a412b0

// @f4 0x142a41310
namespace f4m_142a41310 {
// src: PC_PDB_2019 0x142a41310: iMapMarkerRevealDistance. One definition, two functions: its dynamic initializer 0x142a41310 and its atexit
// destructor 0x142bab270.
SettingT<GameSettingCollection> iMapMarkerRevealDistance("iMapMarkerRevealDistance", 1000);
}   // namespace f4m_142a41310

// @f4 0x142a41370
namespace f4m_142a41370 {
// src: PC_PDB_2019 0x142a41370: iObjectivesWaitTime. One definition, two functions: its dynamic initializer 0x142a41370 and its atexit
// destructor 0x142bab2b0.
SettingT<GameSettingCollection> iObjectivesWaitTime("iObjectivesWaitTime:Interface", 250);
}   // namespace f4m_142a41370

// @f4 0x142a413d0
namespace f4m_142a413d0 {
// src: PC_PDB_2019 0x142a413d0: iPipboyCategoryVariationChance. One definition, two functions: its dynamic initializer 0x142a413d0 and its atexit
// destructor 0x142bab2f0.
SettingT<GameSettingCollection> iPipboyCategoryVariationChance("iPipboyCategoryVariationChance", 5);
}   // namespace f4m_142a413d0

// @f4 0x142a41430
namespace f4m_142a41430 {
// src: PC_PDB_2019 0x142a41430: iPipboyTabVariationChance. One definition, two functions: its dynamic initializer 0x142a41430 and its atexit
// destructor 0x142bab330.
SettingT<GameSettingCollection> iPipboyTabVariationChance("iPipboyTabVariationChance", 5);
}   // namespace f4m_142a41430

// @f4 0x142a41490
namespace f4m_142a41490 {
// src: PC_PDB_2019 0x142a41490: iQuestReminderPipboyDisabledTime. One definition, two functions: its dynamic initializer 0x142a41490 and its atexit
// destructor 0x142bab370.
SettingT<GameSettingCollection> iQuestReminderPipboyDisabledTime("iQuestReminderPipboyDisabledTime", 30);
}   // namespace f4m_142a41490

// @f4 0x142a414f0
namespace f4m_142a414f0 {
// src: PC_PDB_2019 0x142a414f0: iQuestUpdateTime. One definition, two functions: its dynamic initializer 0x142a414f0 and its atexit
// destructor 0x142bab3b0.
SettingT<GameSettingCollection> iQuestUpdateTime("iQuestUpdateTime", 2000);
}   // namespace f4m_142a414f0

// @f4 0x142a41550
namespace f4m_142a41550 {
// src: PC_PDB_2019 0x142a41550: iQuestWaitTime. One definition, two functions: its dynamic initializer 0x142a41550 and its atexit
// destructor 0x142bab3f0.
SettingT<GameSettingCollection> iQuestWaitTime("iQuestWaitTime:Interface", 1000);
}   // namespace f4m_142a41550

// @f4 0x142a415b0
namespace f4m_142a415b0 {
// src: PC_PDB_2019 0x142a415b0: iTerminalDisplayRate. One definition, two functions: its dynamic initializer 0x142a415b0 and its atexit
// destructor 0x142bab430.
SettingT<GameSettingCollection> iTerminalDisplayRate("iTerminalDisplayRate", 60);
}   // namespace f4m_142a415b0

// @f4 0x142a41610
namespace f4m_142a41610 {
// src: PC_PDB_2019 0x142a41610: iVATSConcentratedFireBonus. One definition, two functions: its dynamic initializer 0x142a41610 and its atexit
// destructor 0x142bab470.
SettingT<GameSettingCollection> iVATSConcentratedFireBonus("iVATSConcentratedFireBonus", 5);
}   // namespace f4m_142a41610

// @f4 0x142a41670
namespace f4m_142a41670 {
// src: PC_PDB_2019 0x142a41670: iWorkshopSettlerPopulationMax. One definition, two functions: its dynamic initializer 0x142a41670 and its atexit
// destructor 0x142bab4b0.
SettingT<GameSettingCollection> iWorkshopSettlerPopulationMax("iWorkshopSettlerPopulationMax", 10);
}   // namespace f4m_142a41670

// @f4 0x142a416d0
namespace f4m_142a416d0 {
// src: PC_PDB_2019 0x142a416d0: sAccept. One definition, two functions: its dynamic initializer 0x142a416d0 and its atexit
// destructor 0x142bab4f0.
SettingT<GameSettingCollection> sAccept("sAccept", "Accept");
}   // namespace f4m_142a416d0

// @f4 0x142a41730
namespace f4m_142a41730 {
// src: PC_PDB_2019 0x142a41730: sActivate. One definition, two functions: its dynamic initializer 0x142a41730 and its atexit
// destructor 0x142bab530.
SettingT<GameSettingCollection> sActivate("sActivate", "Activate");
}   // namespace f4m_142a41730

// @f4 0x142a41790
namespace f4m_142a41790 {
// src: PC_PDB_2019 0x142a41790: sActivationChoiceMessage. One definition, two functions: its dynamic initializer 0x142a41790 and its atexit
// destructor 0x142bab570.
SettingT<GameSettingCollection> sActivationChoiceMessage("sActivationChoiceMessage", "What would you like to do?");
}   // namespace f4m_142a41790

// @f4 0x142a417f0
namespace f4m_142a417f0 {
// src: PC_PDB_2019 0x142a417f0: sActiveEffects. One definition, two functions: its dynamic initializer 0x142a417f0 and its atexit
// destructor 0x142bab5b0.
SettingT<GameSettingCollection> sActiveEffects("sActiveEffects", "ACTIVE EFFECTS");
}   // namespace f4m_142a417f0

// @f4 0x142a41850
namespace f4m_142a41850 {
// src: PC_PDB_2019 0x142a41850: sActiveExplosiveDescription. One definition, two functions: its dynamic initializer 0x142a41850 and its atexit
// destructor 0x142bab5f0.
SettingT<GameSettingCollection> sActiveExplosiveDescription("sActiveExplosiveDescription", "Live");
}   // namespace f4m_142a41850

// @f4 0x142a418b0
namespace f4m_142a418b0 {
// src: PC_PDB_2019 0x142a418b0: sAdd. One definition, two functions: its dynamic initializer 0x142a418b0 and its atexit
// destructor 0x142bab630.
SettingT<GameSettingCollection> sAdd("sAdd", "Add");
}   // namespace f4m_142a418b0

// @f4 0x142a41910
namespace f4m_142a41910 {
// src: PC_PDB_2019 0x142a41910: sAddCrimeGold. One definition, two functions: its dynamic initializer 0x142a41910 and its atexit
// destructor 0x142bab670.
SettingT<GameSettingCollection> sAddCrimeGold("sAddCrimeGold", "crimegold added to");
}   // namespace f4m_142a41910

// @f4 0x142a41970
namespace f4m_142a41970 {
// src: PC_PDB_2019 0x142a41970: sAddItemtoInventory. One definition, two functions: its dynamic initializer 0x142a41970 and its atexit
// destructor 0x142bab6b0.
SettingT<GameSettingCollection> sAddItemtoInventory("sAddItemtoInventory", "Added");
}   // namespace f4m_142a41970

// @f4 0x142a419d0
namespace f4m_142a419d0 {
// src: PC_PDB_2019 0x142a419d0: sAddItemtoSpellList. One definition, two functions: its dynamic initializer 0x142a419d0 and its atexit
// destructor 0x142bab6f0.
SettingT<GameSettingCollection> sAddItemtoSpellList("sAddItemtoSpellList", "added");
}   // namespace f4m_142a419d0

// @f4 0x142a41a30
namespace f4m_142a41a30 {
// src: PC_PDB_2019 0x142a41a30: sAddedEffects. One definition, two functions: its dynamic initializer 0x142a41a30 and its atexit
// destructor 0x142bab730.
SettingT<GameSettingCollection> sAddedEffects("sAddedEffects", "Added Effects");
}   // namespace f4m_142a41a30

// @f4 0x142a41a90
namespace f4m_142a41a90 {
// src: PC_PDB_2019 0x142a41a90: sAddedNote. One definition, two functions: its dynamic initializer 0x142a41a90 and its atexit
// destructor 0x142bab770.
SettingT<GameSettingCollection> sAddedNote("sAddedNote", "Note Added: %s");
}   // namespace f4m_142a41a90

// @f4 0x142a41af0
namespace f4m_142a41af0 {
// src: PC_PDB_2019 0x142a41af0: sAlchemy. One definition, two functions: its dynamic initializer 0x142a41af0 and its atexit
// destructor 0x142bab7b0.
SettingT<GameSettingCollection> sAlchemy("sAlchemy", "Alchemy");
}   // namespace f4m_142a41af0

// @f4 0x142a41b50
namespace f4m_142a41b50 {
// src: PC_PDB_2019 0x142a41b50: sAlchemyMenuDescription. One definition, two functions: its dynamic initializer 0x142a41b50 and its atexit
// destructor 0x142bab7f0.
SettingT<GameSettingCollection> sAlchemyMenuDescription("sAlchemyMenuDescription", "Combine ingredients to make potions");
}   // namespace f4m_142a41b50

// @f4 0x142a41bb0
namespace f4m_142a41bb0 {
// src: PC_PDB_2019 0x142a41bb0: sAllItems. One definition, two functions: its dynamic initializer 0x142a41bb0 and its atexit
// destructor 0x142bab830.
SettingT<GameSettingCollection> sAllItems("sAllItems", "ALL");
}   // namespace f4m_142a41bb0

// @f4 0x142a41c10
namespace f4m_142a41c10 {
// src: PC_PDB_2019 0x142a41c10: sAlreadyKnown. One definition, two functions: its dynamic initializer 0x142a41c10 and its atexit
// destructor 0x142bab870.
SettingT<GameSettingCollection> sAlreadyKnown("sAlreadyKnown", "You already know");
}   // namespace f4m_142a41c10

// @f4 0x142a41c70
namespace f4m_142a41c70 {
// src: PC_PDB_2019 0x142a41c70: sAlreadyPlacedMine. One definition, two functions: its dynamic initializer 0x142a41c70 and its atexit
// destructor 0x142bab8b0.
SettingT<GameSettingCollection> sAlreadyPlacedMine("sAlreadyPlacedMine", "An active mine has already been placed on this enemy.");
}   // namespace f4m_142a41c70

// @f4 0x142a41cd0
namespace f4m_142a41cd0 {
// src: PC_PDB_2019 0x142a41cd0: sAlteration. One definition, two functions: its dynamic initializer 0x142a41cd0 and its atexit
// destructor 0x142bab8f0.
SettingT<GameSettingCollection> sAlteration("sAlteration", "ALTERATION");
}   // namespace f4m_142a41cd0

// @f4 0x142a41d30
namespace f4m_142a41d30 {
// src: PC_PDB_2019 0x142a41d30: sAnimationCanNotEquipArmor. One definition, two functions: its dynamic initializer 0x142a41d30 and its atexit
// destructor 0x142bab930.
SettingT<GameSettingCollection> sAnimationCanNotEquipArmor("sAnimationCanNotEquipArmor", "You cannot change armor while attacking.");
}   // namespace f4m_142a41d30

// @f4 0x142a41d90
namespace f4m_142a41d90 {
// src: PC_PDB_2019 0x142a41d90: sAnimationCanNotEquipWeapon. One definition, two functions: its dynamic initializer 0x142a41d90 and its atexit
// destructor 0x142bab970.
SettingT<GameSettingCollection> sAnimationCanNotEquipWeapon("sAnimationCanNotEquipWeapon", "You cannot change weapons while attacking.");
}   // namespace f4m_142a41d90

// @f4 0x142a41df0
namespace f4m_142a41df0 {
// src: PC_PDB_2019 0x142a41df0: sAnimationCanNotUnequip. One definition, two functions: its dynamic initializer 0x142a41df0 and its atexit
// destructor 0x142bab9b0.
SettingT<GameSettingCollection> sAnimationCanNotUnequip("sAnimationCanNotUnequip", "You cannot change weapons while attacking.");
}   // namespace f4m_142a41df0

// @f4 0x142a41e50
namespace f4m_142a41e50 {
// src: PC_PDB_2019 0x142a41e50: sAnimatonCanNotDropItem. One definition, two functions: its dynamic initializer 0x142a41e50 and its atexit
// destructor 0x142bab9f0.
SettingT<GameSettingCollection> sAnimatonCanNotDropItem("sDropEquippedItemWarning", "You cannot drop an equipped item until you complete your current action.");
}   // namespace f4m_142a41e50

// @f4 0x142a41eb0
namespace f4m_142a41eb0 {
// src: PC_PDB_2019 0x142a41eb0: sApparel. One definition, two functions: its dynamic initializer 0x142a41eb0 and its atexit
// destructor 0x142baba30.
SettingT<GameSettingCollection> sApparel("sApparel", "APPAREL");
}   // namespace f4m_142a41eb0

// @f4 0x142a41f10
namespace f4m_142a41f10 {
// src: PC_PDB_2019 0x142a41f10: sApprenticeDisplayName. One definition, two functions: its dynamic initializer 0x142a41f10 and its atexit
// destructor 0x142baba70.
SettingT<GameSettingCollection> sApprenticeDisplayName("sApprenticeDisplayName", "Apprentice");
}   // namespace f4m_142a41f10

// @f4 0x142a41f70
namespace f4m_142a41f70 {
// src: PC_PDB_2019 0x142a41f70: sAreaText. One definition, two functions: its dynamic initializer 0x142a41f70 and its atexit
// destructor 0x142babab0.
SettingT<GameSettingCollection> sAreaText("sAreaText", "Area");
}   // namespace f4m_142a41f70

// @f4 0x142a41fd0
namespace f4m_142a41fd0 {
// src: PC_PDB_2019 0x142a41fd0: sArmor. One definition, two functions: its dynamic initializer 0x142a41fd0 and its atexit
// destructor 0x142babaf0.
SettingT<GameSettingCollection> sArmor("sArmor", "ARMOR");
}   // namespace f4m_142a41fd0
