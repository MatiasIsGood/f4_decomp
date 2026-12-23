// src/f4staging/f4blk_142a40000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a44010
namespace f4m_142a44010 {
// src: PC_PDB_2019 0x142a44010: sCurrentObjective. One definition, two functions: its dynamic initializer 0x142a44010 and its atexit
// destructor 0x142bad070.
SettingT<GameSettingCollection> sCurrentObjective("sCurrentObjective", "CURRENT OBJECTIVE");
}   // namespace f4m_142a44010

// @f4 0x142a44070
namespace f4m_142a44070 {
// src: PC_PDB_2019 0x142a44070: sCursorFilename. One definition, two functions: its dynamic initializer 0x142a44070 and its atexit
// destructor 0x142bad0b0.
SettingT<GameSettingCollection> sCursorFilename("sCursorFilename", "Interface\\Icons\\Misc\\cursor.dds");
}   // namespace f4m_142a44070

// @f4 0x142a440d0
namespace f4m_142a440d0 {
// src: PC_PDB_2019 0x142a440d0: sDaedric. One definition, two functions: its dynamic initializer 0x142a440d0 and its atexit
// destructor 0x142bad0f0.
SettingT<GameSettingCollection> sDaedric("sDaedric", "DAEDRIC");
}   // namespace f4m_142a440d0

// @f4 0x142a44130
namespace f4m_142a44130 {
// src: PC_PDB_2019 0x142a44130: sDamage. One definition, two functions: its dynamic initializer 0x142a44130 and its atexit
// destructor 0x142bad130.
SettingT<GameSettingCollection> sDamage("sDamage", "Damage");
}   // namespace f4m_142a44130

// @f4 0x142a44190
namespace f4m_142a44190 {
// src: PC_PDB_2019 0x142a44190: sDefaultMessage. One definition, two functions: its dynamic initializer 0x142a44190 and its atexit
// destructor 0x142bad170.
SettingT<GameSettingCollection> sDefaultMessage("sDefaultMessage", "DEFAULT MESSAGE TEXT");
}   // namespace f4m_142a44190

// @f4 0x142a441f0
namespace f4m_142a441f0 {
// src: PC_PDB_2019 0x142a441f0: sDefaultPlayerName. One definition, two functions: its dynamic initializer 0x142a441f0 and its atexit
// destructor 0x142bad1b0.
SettingT<GameSettingCollection> sDefaultPlayerName("sDefaultPlayerName", "Player Name");
}   // namespace f4m_142a441f0

// @f4 0x142a44250
namespace f4m_142a44250 {
// src: PC_PDB_2019 0x142a44250: sDeleteSaveGame. One definition, two functions: its dynamic initializer 0x142a44250 and its atexit
// destructor 0x142bad1f0.
SettingT<GameSettingCollection> sDeleteSaveGame("sDeleteSaveGame", "Are you sure you want to delete this save game?");
}   // namespace f4m_142a44250

// @f4 0x142a442b0
namespace f4m_142a442b0 {
// src: PC_PDB_2019 0x142a442b0: sDeleteSuccessful. One definition, two functions: its dynamic initializer 0x142a442b0 and its atexit
// destructor 0x142bad230.
SettingT<GameSettingCollection> sDeleteSuccessful("sDeleteSuccessful", "Save game deleted.");
}   // namespace f4m_142a442b0

// @f4 0x142a44310
namespace f4m_142a44310 {
// src: PC_PDB_2019 0x142a44310: sDestruction. One definition, two functions: its dynamic initializer 0x142a44310 and its atexit
// destructor 0x142bad270.
SettingT<GameSettingCollection> sDestruction("sDestruction", "DESTRUCTION");
}   // namespace f4m_142a44310

// @f4 0x142a44370
namespace f4m_142a44370 {
// src: PC_PDB_2019 0x142a44370: sDeviceRemoved. One definition, two functions: its dynamic initializer 0x142a44370 and its atexit
// destructor 0x142bad2b0.
SettingT<GameSettingCollection> sDeviceRemoved("sDeviceRemoved", "The save device you selected is no longer available.  You will need to select a new device the next time you save.  Until then, Autosave is disabled.");
}   // namespace f4m_142a44370

// @f4 0x142a443d0
namespace f4m_142a443d0 {
// src: PC_PDB_2019 0x142a443d0: sDialogResponseNegative. One definition, two functions: its dynamic initializer 0x142a443d0 and its atexit
// destructor 0x142bad2f0.
SettingT<GameSettingCollection> sDialogResponseNegative("sDialogResponseNegative", "Negative");
}   // namespace f4m_142a443d0

// @f4 0x142a44430
namespace f4m_142a44430 {
// src: PC_PDB_2019 0x142a44430: sDialogResponseNeutral. One definition, two functions: its dynamic initializer 0x142a44430 and its atexit
// destructor 0x142bad330.
SettingT<GameSettingCollection> sDialogResponseNeutral("sDialogResponseNeutral", "Neutral");
}   // namespace f4m_142a44430

// @f4 0x142a44490
namespace f4m_142a44490 {
// src: PC_PDB_2019 0x142a44490: sDialogResponsePositive. One definition, two functions: its dynamic initializer 0x142a44490 and its atexit
// destructor 0x142bad370.
SettingT<GameSettingCollection> sDialogResponsePositive("sDialogResponsePositive", "Positive");
}   // namespace f4m_142a44490

// @f4 0x142a444f0
namespace f4m_142a444f0 {
// src: PC_PDB_2019 0x142a444f0: sDialogResponseQuestion. One definition, two functions: its dynamic initializer 0x142a444f0 and its atexit
// destructor 0x142bad3b0.
SettingT<GameSettingCollection> sDialogResponseQuestion("sDialogResponseQuestion", "Question");
}   // namespace f4m_142a444f0

// @f4 0x142a44550
namespace f4m_142a44550 {
// src: PC_PDB_2019 0x142a44550: sDisableHelp. One definition, two functions: its dynamic initializer 0x142a44550 and its atexit
// destructor 0x142bad3f0.
SettingT<GameSettingCollection> sDisableHelp("sDisableHelp", "Disable Help");
}   // namespace f4m_142a44550

// @f4 0x142a445b0
namespace f4m_142a445b0 {
// src: PC_PDB_2019 0x142a445b0: sDisableXBoxController. One definition, two functions: its dynamic initializer 0x142a445b0 and its atexit
// destructor 0x142bad430.
SettingT<GameSettingCollection> sDisableXBoxController("sDisableXBoxController", "Please connect a controller to continue.");
}   // namespace f4m_142a445b0

// @f4 0x142a44610
namespace f4m_142a44610 {
// src: PC_PDB_2019 0x142a44610: sDisarm. One definition, two functions: its dynamic initializer 0x142a44610 and its atexit
// destructor 0x142bad470.
SettingT<GameSettingCollection> sDisarm("sDisram", "Disarm");
}   // namespace f4m_142a44610

// @f4 0x142a44670
namespace f4m_142a44670 {
// src: PC_PDB_2019 0x142a44670: sDiscoveredEffects. One definition, two functions: its dynamic initializer 0x142a44670 and its atexit
// destructor 0x142bad4b0.
SettingT<GameSettingCollection> sDiscoveredEffects("sDiscoveredEffects", "Discovered effects");
}   // namespace f4m_142a44670

// @f4 0x142a446d0
namespace f4m_142a446d0 {
// src: PC_PDB_2019 0x142a446d0: sDiscoveredIngredientEffectEating. One definition, two functions: its dynamic initializer 0x142a446d0 and its atexit
// destructor 0x142bad4f0.
SettingT<GameSettingCollection> sDiscoveredIngredientEffectEating("sDiscoveredIngredientEffectEating", "%s discovered from %s");
}   // namespace f4m_142a446d0

// @f4 0x142a44730
namespace f4m_142a44730 {
// src: PC_PDB_2019 0x142a44730: sDiscoveredText. One definition, two functions: its dynamic initializer 0x142a44730 and its atexit
// destructor 0x142bad530.
SettingT<GameSettingCollection> sDiscoveredText("sDiscoveredText", "Discovered");
}   // namespace f4m_142a44730

// @f4 0x142a44790
namespace f4m_142a44790 {
// src: PC_PDB_2019 0x142a44790: sDisenchant. One definition, two functions: its dynamic initializer 0x142a44790 and its atexit
// destructor 0x142bad570.
SettingT<GameSettingCollection> sDisenchant("sDisenchant", "Disenchant");
}   // namespace f4m_142a44790

// @f4 0x142a447f0
namespace f4m_142a447f0 {
// src: PC_PDB_2019 0x142a447f0: sDone. One definition, two functions: its dynamic initializer 0x142a447f0 and its atexit
// destructor 0x142bad5b0.
SettingT<GameSettingCollection> sDone("sDone", "Done");
}   // namespace f4m_142a447f0

// @f4 0x142a44850
namespace f4m_142a44850 {
// src: PC_PDB_2019 0x142a44850: sDragon. One definition, two functions: its dynamic initializer 0x142a44850 and its atexit
// destructor 0x142bad5f0.
SettingT<GameSettingCollection> sDragon("sDragon", "DRAGON");
}   // namespace f4m_142a44850

// @f4 0x142a448b0
namespace f4m_142a448b0 {
// src: PC_PDB_2019 0x142a448b0: sDraugr. One definition, two functions: its dynamic initializer 0x142a448b0 and its atexit
// destructor 0x142bad630.
SettingT<GameSettingCollection> sDraugr("sDraugr", "DRAUGR");
}   // namespace f4m_142a448b0

// @f4 0x142a44910
namespace f4m_142a44910 {
// src: PC_PDB_2019 0x142a44910: sDropQuestItemWarning. One definition, two functions: its dynamic initializer 0x142a44910 and its atexit
// destructor 0x142bad670.
SettingT<GameSettingCollection> sDropQuestItemWarning("sDropQuestItemWarning", "You cannot remove Quest Items from your Inventory.");
}   // namespace f4m_142a44910

// @f4 0x142a44970
namespace f4m_142a44970 {
// src: PC_PDB_2019 0x142a44970: sDungeonCleared. One definition, two functions: its dynamic initializer 0x142a44970 and its atexit
// destructor 0x142bad6b0.
SettingT<GameSettingCollection> sDungeonCleared("sDungeonCleared", "Dungeon Cleared!");
}   // namespace f4m_142a44970

// @f4 0x142a449d0
namespace f4m_142a449d0 {
// src: PC_PDB_2019 0x142a449d0: sDurationText. One definition, two functions: its dynamic initializer 0x142a449d0 and its atexit
// destructor 0x142bad6f0.
SettingT<GameSettingCollection> sDurationText("sDurationText", "Duration");
}   // namespace f4m_142a449d0

// @f4 0x142a44a30
namespace f4m_142a44a30 {
// src: PC_PDB_2019 0x142a44a30: sDwarven. One definition, two functions: its dynamic initializer 0x142a44a30 and its atexit
// destructor 0x142bad730.
SettingT<GameSettingCollection> sDwarven("sDwarven", "DWARVEN");
}   // namespace f4m_142a44a30

// @f4 0x142a44a90
namespace f4m_142a44a90 {
// src: PC_PDB_2019 0x142a44a90: sEbony. One definition, two functions: its dynamic initializer 0x142a44a90 and its atexit
// destructor 0x142bad770.
SettingT<GameSettingCollection> sEbony("sEbony", "EBONY");
}   // namespace f4m_142a44a90

// @f4 0x142a44af0
namespace f4m_142a44af0 {
// src: PC_PDB_2019 0x142a44af0: sEffectAlreadyAdded. One definition, two functions: its dynamic initializer 0x142a44af0 and its atexit
// destructor 0x142bad7b0.
SettingT<GameSettingCollection> sEffectAlreadyAdded("sEffectAlreadyAdded", "Effect has already been added.  Edit the effect instead.");
}   // namespace f4m_142a44af0

// @f4 0x142a44b50
namespace f4m_142a44b50 {
// src: PC_PDB_2019 0x142a44b50: sEffectsListDisplayHour. One definition, two functions: its dynamic initializer 0x142a44b50 and its atexit
// destructor 0x142bad7f0.
SettingT<GameSettingCollection> sEffectsListDisplayHour("sEffectsListDisplayHour", "hour");
}   // namespace f4m_142a44b50

// @f4 0x142a44bb0
namespace f4m_142a44bb0 {
// src: PC_PDB_2019 0x142a44bb0: sEffectsListDisplayHours. One definition, two functions: its dynamic initializer 0x142a44bb0 and its atexit
// destructor 0x142bad830.
SettingT<GameSettingCollection> sEffectsListDisplayHours("sEffectsListDisplayHours", "hours");
}   // namespace f4m_142a44bb0

// @f4 0x142a44c10
namespace f4m_142a44c10 {
// src: PC_PDB_2019 0x142a44c10: sEffectsListDisplayMin. One definition, two functions: its dynamic initializer 0x142a44c10 and its atexit
// destructor 0x142bad870.
SettingT<GameSettingCollection> sEffectsListDisplayMin("sEffectsListDisplayMin", "min");
}   // namespace f4m_142a44c10

// @f4 0x142a44c70
namespace f4m_142a44c70 {
// src: PC_PDB_2019 0x142a44c70: sEffectsListDisplayMins. One definition, two functions: its dynamic initializer 0x142a44c70 and its atexit
// destructor 0x142bad8b0.
SettingT<GameSettingCollection> sEffectsListDisplayMins("sEffectsListDisplayMins", "mins");
}   // namespace f4m_142a44c70

// @f4 0x142a44cd0
namespace f4m_142a44cd0 {
// src: PC_PDB_2019 0x142a44cd0: sEffectsListDisplaySec. One definition, two functions: its dynamic initializer 0x142a44cd0 and its atexit
// destructor 0x142bad8f0.
SettingT<GameSettingCollection> sEffectsListDisplaySec("sEffectsListDisplaySec", "sec");
}   // namespace f4m_142a44cd0

// @f4 0x142a44d30
namespace f4m_142a44d30 {
// src: PC_PDB_2019 0x142a44d30: sEffectsListDisplaySecs. One definition, two functions: its dynamic initializer 0x142a44d30 and its atexit
// destructor 0x142bad930.
SettingT<GameSettingCollection> sEffectsListDisplaySecs("sEffectsListDisplaySecs", "secs");
}   // namespace f4m_142a44d30

// @f4 0x142a44d90
namespace f4m_142a44d90 {
// src: PC_PDB_2019 0x142a44d90: sEffectsListDisplaySecsShort. One definition, two functions: its dynamic initializer 0x142a44d90 and its atexit
// destructor 0x142bad970.
SettingT<GameSettingCollection> sEffectsListDisplaySecsShort("sEffectsListDisplaySecsShort", "s");
}   // namespace f4m_142a44d90

// @f4 0x142a44df0
namespace f4m_142a44df0 {
// src: PC_PDB_2019 0x142a44df0: sEjectTape. One definition, two functions: its dynamic initializer 0x142a44df0 and its atexit
// destructor 0x142bad9b0.
SettingT<GameSettingCollection> sEjectTape("sEjectTape", "Eject Holotape");
}   // namespace f4m_142a44df0

// @f4 0x142a44e50
namespace f4m_142a44e50 {
// src: PC_PDB_2019 0x142a44e50: sElven. One definition, two functions: its dynamic initializer 0x142a44e50 and its atexit
// destructor 0x142bad9f0.
SettingT<GameSettingCollection> sElven("sElven", "ELVEN");
}   // namespace f4m_142a44e50

// @f4 0x142a44eb0
namespace f4m_142a44eb0 {
// src: PC_PDB_2019 0x142a44eb0: sEmpty. One definition, two functions: its dynamic initializer 0x142a44eb0 and its atexit
// destructor 0x142bada30.
SettingT<GameSettingCollection> sEmpty("sEmpty", "Empty");
}   // namespace f4m_142a44eb0

// @f4 0x142a44f10
namespace f4m_142a44f10 {
// src: PC_PDB_2019 0x142a44f10: sEnableHelp. One definition, two functions: its dynamic initializer 0x142a44f10 and its atexit
// destructor 0x142bada70.
SettingT<GameSettingCollection> sEnableHelp("sEnableHelp", "Enable Help");
}   // namespace f4m_142a44f10

// @f4 0x142a44f70
namespace f4m_142a44f70 {
// src: PC_PDB_2019 0x142a44f70: sEnchantArmorIncompatible. One definition, two functions: its dynamic initializer 0x142a44f70 and its atexit
// destructor 0x142badab0.
SettingT<GameSettingCollection> sEnchantArmorIncompatible("sEnchantArmorIncompatible", "Chosen enchantment cannot be applied to this item");
}   // namespace f4m_142a44f70

// @f4 0x142a44fd0
namespace f4m_142a44fd0 {
// src: PC_PDB_2019 0x142a44fd0: sEnchantDeconstructMenuDescription. One definition, two functions: its dynamic initializer 0x142a44fd0 and its atexit
// destructor 0x142badaf0.
SettingT<GameSettingCollection> sEnchantDeconstructMenuDescription("sEnchantDeconstructMenuDescription", "Choose an item to destroy and learn its effects");
}   // namespace f4m_142a44fd0
