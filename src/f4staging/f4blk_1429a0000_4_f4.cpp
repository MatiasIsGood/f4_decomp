// src/f4staging/f4blk_1429a0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429a4040
namespace f4m_1429a4040 {
// src: PC_PDB_2019 0x1429a4040: sMagicEffectItemUpToLevel. One definition, two functions: its dynamic initializer 0x1429a4040 and its atexit
// destructor 0x142b53040.
SettingT<GameSettingCollection> sMagicEffectItemUpToLevel("sMagicEffectItemUpToLevel", "up to level");
}   // namespace f4m_1429a4040

// @f4 0x1429a4320
namespace f4m_1429a4320 {
// src: PC_PDB_2019 0x1429a4320: fDefaultIngredientSkillUseModifier. One definition, two functions: its dynamic initializer 0x1429a4320 and its atexit
// destructor 0x142b53250.
SettingT<GameSettingCollection> fDefaultIngredientSkillUseModifier("fDefaultIngredientSkillUseModifier", 1.0f);
}   // namespace f4m_1429a4320

// @f4 0x1429a4510
namespace f4m_1429a4510 {
// src: PC_PDB_2019 0x1429a4510: fInvisibilityMaxRefraction. One definition, two functions: its dynamic initializer 0x1429a4510 and its atexit
// destructor 0x142b533e0.
SettingT<GameSettingCollection> fInvisibilityMaxRefraction("fInvisibilityMaxRefraction", 1.0f);
}   // namespace f4m_1429a4510

// @f4 0x1429a4580
namespace f4m_1429a4580 {
// src: PC_PDB_2019 0x1429a4580: fInvisibilityMinRefraction. One definition, two functions: its dynamic initializer 0x1429a4580 and its atexit
// destructor 0x142b53420.
SettingT<GameSettingCollection> fInvisibilityMinRefraction("fInvisibilityMinRefraction", 0.01f);
}   // namespace f4m_1429a4580

// @f4 0x1429a45f0
namespace f4m_1429a45f0 {
// src: PC_PDB_2019 0x1429a45f0: fMagicBallMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a45f0 and its atexit
// destructor 0x142b53460.
SettingT<GameSettingCollection> fMagicBallMaximumDistance("fMagicBallMaximumDistance", 2000.0f);
}   // namespace f4m_1429a45f0

// @f4 0x1429a4660
namespace f4m_1429a4660 {
// src: PC_PDB_2019 0x1429a4660: fMagicBallOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a4660 and its atexit
// destructor 0x142b534a0.
SettingT<GameSettingCollection> fMagicBallOptimalDistance("fMagicBallOptimalDistance", 1000.0f);
}   // namespace f4m_1429a4660

// @f4 0x1429a46d0
namespace f4m_1429a46d0 {
// src: PC_PDB_2019 0x1429a46d0: fMagicBoltMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a46d0 and its atexit
// destructor 0x142b534e0.
SettingT<GameSettingCollection> fMagicBoltMaximumDistance("fMagicBoltMaximumDistance", 2000.0f);
}   // namespace f4m_1429a46d0

// @f4 0x1429a4740
namespace f4m_1429a4740 {
// src: PC_PDB_2019 0x1429a4740: fMagicBoltOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a4740 and its atexit
// destructor 0x142b53520.
SettingT<GameSettingCollection> fMagicBoltOptimalDistance("fMagicBoltOptimalDistance", 1000.0f);
}   // namespace f4m_1429a4740

// @f4 0x1429a47b0
namespace f4m_1429a47b0 {
// src: PC_PDB_2019 0x1429a47b0: fMagicCasterTargetUpdateInterval. One definition, two functions: its dynamic initializer 0x1429a47b0 and its atexit
// destructor 0x142b53560.
SettingT<GameSettingCollection> fMagicCasterTargetUpdateInterval("fMagicCasterTargetUpdateInterval", 0.25f);
}   // namespace f4m_1429a47b0

// @f4 0x1429a4820
namespace f4m_1429a4820 {
// src: PC_PDB_2019 0x1429a4820: fMagicDefaultCEBarterFactor. One definition, two functions: its dynamic initializer 0x1429a4820 and its atexit
// destructor 0x142b535a0.
SettingT<GameSettingCollection> fMagicDefaultCEBarterFactor("fMagicDefaultCEBarterFactor", 1.0f);
}   // namespace f4m_1429a4820

// @f4 0x1429a4890
namespace f4m_1429a4890 {
// src: PC_PDB_2019 0x1429a4890: fMagicFogMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a4890 and its atexit
// destructor 0x142b535e0.
SettingT<GameSettingCollection> fMagicFogMaximumDistance("fMagicFogMaximumDistance", 500.0f);
}   // namespace f4m_1429a4890

// @f4 0x1429a4900
namespace f4m_1429a4900 {
// src: PC_PDB_2019 0x1429a4900: fMagicFogOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a4900 and its atexit
// destructor 0x142b53620.
SettingT<GameSettingCollection> fMagicFogOptimalDistance("fMagicFogOptimalDistance", 300.0f);
}   // namespace f4m_1429a4900

// @f4 0x1429a4970
namespace f4m_1429a4970 {
// src: PC_PDB_2019 0x1429a4970: fMagicSprayMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a4970 and its atexit
// destructor 0x142b53660.
SettingT<GameSettingCollection> fMagicSprayMaximumDistance("fMagicSprayMaximumDistance", 1000.0f);
}   // namespace f4m_1429a4970

// @f4 0x1429a49e0
namespace f4m_1429a49e0 {
// src: PC_PDB_2019 0x1429a49e0: fMagicSprayOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a49e0 and its atexit
// destructor 0x142b536a0.
SettingT<GameSettingCollection> fMagicSprayOptimalDistance("fMagicSprayOptimalDistance", 500.0f);
}   // namespace f4m_1429a49e0

// @f4 0x1429a4ab0
namespace f4m_1429a4ab0 {
// src: PC_PDB_2019 0x1429a4ab0: iWortcraftMaxEffectsApprentice. One definition, two functions: its dynamic initializer 0x1429a4ab0 and its atexit
// destructor 0x142b536e0.
SettingT<GameSettingCollection> iWortcraftMaxEffectsApprentice("iWortcraftMaxEffectsApprentice", 2);
}   // namespace f4m_1429a4ab0

// @f4 0x1429a4b10
namespace f4m_1429a4b10 {
// src: PC_PDB_2019 0x1429a4b10: iWortcraftMaxEffectsExpert. One definition, two functions: its dynamic initializer 0x1429a4b10 and its atexit
// destructor 0x142b53720.
SettingT<GameSettingCollection> iWortcraftMaxEffectsExpert("iWortcraftMaxEffectsExpert", 4);
}   // namespace f4m_1429a4b10

// @f4 0x1429a4b70
namespace f4m_1429a4b70 {
// src: PC_PDB_2019 0x1429a4b70: iWortcraftMaxEffectsJourneyman. One definition, two functions: its dynamic initializer 0x1429a4b70 and its atexit
// destructor 0x142b53760.
SettingT<GameSettingCollection> iWortcraftMaxEffectsJourneyman("iWortcraftMaxEffectsJourneyman", 3);
}   // namespace f4m_1429a4b70

// @f4 0x1429a4bd0
namespace f4m_1429a4bd0 {
// src: PC_PDB_2019 0x1429a4bd0: iWortcraftMaxEffectsMaster. One definition, two functions: its dynamic initializer 0x1429a4bd0 and its atexit
// destructor 0x142b537a0.
SettingT<GameSettingCollection> iWortcraftMaxEffectsMaster("iWortcraftMaxEffectsMaster", 5);
}   // namespace f4m_1429a4bd0

// @f4 0x1429a4c30
namespace f4m_1429a4c30 {
// src: PC_PDB_2019 0x1429a4c30: iWortcraftMaxEffectsNovice. One definition, two functions: its dynamic initializer 0x1429a4c30 and its atexit
// destructor 0x142b537e0.
SettingT<GameSettingCollection> iWortcraftMaxEffectsNovice("iWortcraftMaxEffectsNovice", 1);
}   // namespace f4m_1429a4c30

// @f4 0x1429a4c90
namespace f4m_1429a4c90 {
// src: PC_PDB_2019 0x1429a4c90: sMagicCastCastWhileShouting. One definition, two functions: its dynamic initializer 0x1429a4c90 and its atexit
// destructor 0x142b53820.
SettingT<GameSettingCollection> sMagicCastCastWhileShouting("sMagicCastCastWhileShouting", "You cannot cast a spell while shouting");
}   // namespace f4m_1429a4c90

// @f4 0x1429a4cf0
namespace f4m_1429a4cf0 {
// src: PC_PDB_2019 0x1429a4cf0: sMagicCastInsufficientItemCharge. One definition, two functions: its dynamic initializer 0x1429a4cf0 and its atexit
// destructor 0x142b53860.
SettingT<GameSettingCollection> sMagicCastInsufficientItemCharge("sMagicCastInsufficientItemCharge", "Your item has insufficient charge");
}   // namespace f4m_1429a4cf0

// @f4 0x1429a4d50
namespace f4m_1429a4d50 {
// src: PC_PDB_2019 0x1429a4d50: sMagicCastInsufficientMagicka. One definition, two functions: its dynamic initializer 0x1429a4d50 and its atexit
// destructor 0x142b538a0.
SettingT<GameSettingCollection> sMagicCastInsufficientMagicka("sMagicCastInsufficientMagicka", "You don't have enough Magicka");
}   // namespace f4m_1429a4d50

// @f4 0x1429a4db0
namespace f4m_1429a4db0 {
// src: PC_PDB_2019 0x1429a4db0: sMagicCastMultiCast. One definition, two functions: its dynamic initializer 0x1429a4db0 and its atexit
// destructor 0x142b538e0.
SettingT<GameSettingCollection> sMagicCastMultiCast("sMagicCastMultiCast", "You cannot cast this spell while casting another");
}   // namespace f4m_1429a4db0

// @f4 0x1429a4e10
namespace f4m_1429a4e10 {
// src: PC_PDB_2019 0x1429a4e10: sMagicCastOKText. One definition, two functions: its dynamic initializer 0x1429a4e10 and its atexit
// destructor 0x142b53920.
SettingT<GameSettingCollection> sMagicCastOKText("sMagicCastOKText", "");
}   // namespace f4m_1429a4e10

// @f4 0x1429a4e70
namespace f4m_1429a4e70 {
// src: PC_PDB_2019 0x1429a4e70: sMagicCastPowerUsed. One definition, two functions: its dynamic initializer 0x1429a4e70 and its atexit
// destructor 0x142b53960.
SettingT<GameSettingCollection> sMagicCastPowerUsed("sMagicCastPowerUsed", "You can only cast Powers once per day");
}   // namespace f4m_1429a4e70

// @f4 0x1429a4ed0
namespace f4m_1429a4ed0 {
// src: PC_PDB_2019 0x1429a4ed0: sMagicCastRangedUnderwater. One definition, two functions: its dynamic initializer 0x1429a4ed0 and its atexit
// destructor 0x142b539a0.
SettingT<GameSettingCollection> sMagicCastRangedUnderwater("sMagicCastRangedUnderwater", "You cannot cast ranged spells underwater");
}   // namespace f4m_1429a4ed0

// @f4 0x1429a4f30
namespace f4m_1429a4f30 {
// src: PC_PDB_2019 0x1429a4f30: sMagicCastShoutWhileCasting. One definition, two functions: its dynamic initializer 0x1429a4f30 and its atexit
// destructor 0x142b539e0.
SettingT<GameSettingCollection> sMagicCastShoutWhileCasting("sMagicCastShoutWhileCasting", "You cannot shout while casting a spell");
}   // namespace f4m_1429a4f30

// @f4 0x1429a4f90
namespace f4m_1429a4f90 {
// src: PC_PDB_2019 0x1429a4f90: sMagicConcentration. One definition, two functions: its dynamic initializer 0x1429a4f90 and its atexit
// destructor 0x142b53a20.
SettingT<GameSettingCollection> sMagicConcentration("sMagicConcentration", "Concentration");
}   // namespace f4m_1429a4f90

// @f4 0x1429a4ff0
namespace f4m_1429a4ff0 {
// src: PC_PDB_2019 0x1429a4ff0: sMagicConstantEffect. One definition, two functions: its dynamic initializer 0x1429a4ff0 and its atexit
// destructor 0x142b53a60.
SettingT<GameSettingCollection> sMagicConstantEffect("sMagicConstantEffect", "Constant Effect");
}   // namespace f4m_1429a4ff0
