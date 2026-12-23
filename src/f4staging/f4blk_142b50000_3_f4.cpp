// src/f4staging/f4blk_142b50000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b53000
namespace f4m_142b53000 {
// src: PC_PDB_2019 0x1429a3fe0: sMagicEffectItemSecondsSingular. One definition, two functions: its dynamic initializer 0x1429a3fe0 and its atexit
// destructor 0x142b53000.
SettingT<GameSettingCollection> sMagicEffectItemSecondsSingular("sMagicEffectItemSecondsSingular", "sec");
}   // namespace f4m_142b53000

// @f4 0x142b53040
namespace f4m_142b53040 {
// src: PC_PDB_2019 0x1429a4040: sMagicEffectItemUpToLevel. One definition, two functions: its dynamic initializer 0x1429a4040 and its atexit
// destructor 0x142b53040.
SettingT<GameSettingCollection> sMagicEffectItemUpToLevel("sMagicEffectItemUpToLevel", "up to level");
}   // namespace f4m_142b53040

// @f4 0x142b530a0
namespace f4m_142b530a0 {
// Destroys the global ConcreteFormFactory<EffectSetting, 21>: clears the factory slot of form type 21 (0x15), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b530a0 {
public:
    virtual ~FormFactoryBase_142b530a0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class EffectSetting;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b530a0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for EffectSetting (form type 21).
extern ConcreteFormFactory<EffectSetting, 21> DAT_1436cfb48;

// Destroys the global factory at shutdown.
void FUN_142b530a0()
{
    DAT_1436cfb48.ConcreteFormFactory<EffectSetting, 21>::~ConcreteFormFactory();
}
}   // namespace f4m_142b530a0

// @f4 0x142b53130
namespace f4m_142b53130 {
// Destroys the global ConcreteFormFactory<EnchantmentItem, 24>: clears the factory slot of form type 24 (0x18), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b53130 {
public:
    virtual ~FormFactoryBase_142b53130() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class EnchantmentItem;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b53130 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for EnchantmentItem (form type 24).
extern ConcreteFormFactory<EnchantmentItem, 24> DAT_1436cfcc8;

// Destroys the global factory at shutdown.
void FUN_142b53130()
{
    DAT_1436cfcc8.ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory();
}
}   // namespace f4m_142b53130

// @f4 0x142b53250
namespace f4m_142b53250 {
// src: PC_PDB_2019 0x1429a4320: fDefaultIngredientSkillUseModifier. One definition, two functions: its dynamic initializer 0x1429a4320 and its atexit
// destructor 0x142b53250.
SettingT<GameSettingCollection> fDefaultIngredientSkillUseModifier("fDefaultIngredientSkillUseModifier", 1.0f);
}   // namespace f4m_142b53250

// @f4 0x142b533e0
namespace f4m_142b533e0 {
// src: PC_PDB_2019 0x1429a4510: fInvisibilityMaxRefraction. One definition, two functions: its dynamic initializer 0x1429a4510 and its atexit
// destructor 0x142b533e0.
SettingT<GameSettingCollection> fInvisibilityMaxRefraction("fInvisibilityMaxRefraction", 1.0f);
}   // namespace f4m_142b533e0

// @f4 0x142b53420
namespace f4m_142b53420 {
// src: PC_PDB_2019 0x1429a4580: fInvisibilityMinRefraction. One definition, two functions: its dynamic initializer 0x1429a4580 and its atexit
// destructor 0x142b53420.
SettingT<GameSettingCollection> fInvisibilityMinRefraction("fInvisibilityMinRefraction", 0.01f);
}   // namespace f4m_142b53420

// @f4 0x142b53460
namespace f4m_142b53460 {
// src: PC_PDB_2019 0x1429a45f0: fMagicBallMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a45f0 and its atexit
// destructor 0x142b53460.
SettingT<GameSettingCollection> fMagicBallMaximumDistance("fMagicBallMaximumDistance", 2000.0f);
}   // namespace f4m_142b53460

// @f4 0x142b534a0
namespace f4m_142b534a0 {
// src: PC_PDB_2019 0x1429a4660: fMagicBallOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a4660 and its atexit
// destructor 0x142b534a0.
SettingT<GameSettingCollection> fMagicBallOptimalDistance("fMagicBallOptimalDistance", 1000.0f);
}   // namespace f4m_142b534a0

// @f4 0x142b534e0
namespace f4m_142b534e0 {
// src: PC_PDB_2019 0x1429a46d0: fMagicBoltMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a46d0 and its atexit
// destructor 0x142b534e0.
SettingT<GameSettingCollection> fMagicBoltMaximumDistance("fMagicBoltMaximumDistance", 2000.0f);
}   // namespace f4m_142b534e0

// @f4 0x142b53520
namespace f4m_142b53520 {
// src: PC_PDB_2019 0x1429a4740: fMagicBoltOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a4740 and its atexit
// destructor 0x142b53520.
SettingT<GameSettingCollection> fMagicBoltOptimalDistance("fMagicBoltOptimalDistance", 1000.0f);
}   // namespace f4m_142b53520

// @f4 0x142b53560
namespace f4m_142b53560 {
// src: PC_PDB_2019 0x1429a47b0: fMagicCasterTargetUpdateInterval. One definition, two functions: its dynamic initializer 0x1429a47b0 and its atexit
// destructor 0x142b53560.
SettingT<GameSettingCollection> fMagicCasterTargetUpdateInterval("fMagicCasterTargetUpdateInterval", 0.25f);
}   // namespace f4m_142b53560

// @f4 0x142b535a0
namespace f4m_142b535a0 {
// src: PC_PDB_2019 0x1429a4820: fMagicDefaultCEBarterFactor. One definition, two functions: its dynamic initializer 0x1429a4820 and its atexit
// destructor 0x142b535a0.
SettingT<GameSettingCollection> fMagicDefaultCEBarterFactor("fMagicDefaultCEBarterFactor", 1.0f);
}   // namespace f4m_142b535a0

// @f4 0x142b535e0
namespace f4m_142b535e0 {
// src: PC_PDB_2019 0x1429a4890: fMagicFogMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a4890 and its atexit
// destructor 0x142b535e0.
SettingT<GameSettingCollection> fMagicFogMaximumDistance("fMagicFogMaximumDistance", 500.0f);
}   // namespace f4m_142b535e0

// @f4 0x142b53620
namespace f4m_142b53620 {
// src: PC_PDB_2019 0x1429a4900: fMagicFogOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a4900 and its atexit
// destructor 0x142b53620.
SettingT<GameSettingCollection> fMagicFogOptimalDistance("fMagicFogOptimalDistance", 300.0f);
}   // namespace f4m_142b53620

// @f4 0x142b53660
namespace f4m_142b53660 {
// src: PC_PDB_2019 0x1429a4970: fMagicSprayMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a4970 and its atexit
// destructor 0x142b53660.
SettingT<GameSettingCollection> fMagicSprayMaximumDistance("fMagicSprayMaximumDistance", 1000.0f);
}   // namespace f4m_142b53660

// @f4 0x142b536a0
namespace f4m_142b536a0 {
// src: PC_PDB_2019 0x1429a49e0: fMagicSprayOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a49e0 and its atexit
// destructor 0x142b536a0.
SettingT<GameSettingCollection> fMagicSprayOptimalDistance("fMagicSprayOptimalDistance", 500.0f);
}   // namespace f4m_142b536a0

// @f4 0x142b536e0
namespace f4m_142b536e0 {
// src: PC_PDB_2019 0x1429a4ab0: iWortcraftMaxEffectsApprentice. One definition, two functions: its dynamic initializer 0x1429a4ab0 and its atexit
// destructor 0x142b536e0.
SettingT<GameSettingCollection> iWortcraftMaxEffectsApprentice("iWortcraftMaxEffectsApprentice", 2);
}   // namespace f4m_142b536e0

// @f4 0x142b53720
namespace f4m_142b53720 {
// src: PC_PDB_2019 0x1429a4b10: iWortcraftMaxEffectsExpert. One definition, two functions: its dynamic initializer 0x1429a4b10 and its atexit
// destructor 0x142b53720.
SettingT<GameSettingCollection> iWortcraftMaxEffectsExpert("iWortcraftMaxEffectsExpert", 4);
}   // namespace f4m_142b53720

// @f4 0x142b53760
namespace f4m_142b53760 {
// src: PC_PDB_2019 0x1429a4b70: iWortcraftMaxEffectsJourneyman. One definition, two functions: its dynamic initializer 0x1429a4b70 and its atexit
// destructor 0x142b53760.
SettingT<GameSettingCollection> iWortcraftMaxEffectsJourneyman("iWortcraftMaxEffectsJourneyman", 3);
}   // namespace f4m_142b53760

// @f4 0x142b537a0
namespace f4m_142b537a0 {
// src: PC_PDB_2019 0x1429a4bd0: iWortcraftMaxEffectsMaster. One definition, two functions: its dynamic initializer 0x1429a4bd0 and its atexit
// destructor 0x142b537a0.
SettingT<GameSettingCollection> iWortcraftMaxEffectsMaster("iWortcraftMaxEffectsMaster", 5);
}   // namespace f4m_142b537a0

// @f4 0x142b537e0
namespace f4m_142b537e0 {
// src: PC_PDB_2019 0x1429a4c30: iWortcraftMaxEffectsNovice. One definition, two functions: its dynamic initializer 0x1429a4c30 and its atexit
// destructor 0x142b537e0.
SettingT<GameSettingCollection> iWortcraftMaxEffectsNovice("iWortcraftMaxEffectsNovice", 1);
}   // namespace f4m_142b537e0

// @f4 0x142b53820
namespace f4m_142b53820 {
// src: PC_PDB_2019 0x1429a4c90: sMagicCastCastWhileShouting. One definition, two functions: its dynamic initializer 0x1429a4c90 and its atexit
// destructor 0x142b53820.
SettingT<GameSettingCollection> sMagicCastCastWhileShouting("sMagicCastCastWhileShouting", "You cannot cast a spell while shouting");
}   // namespace f4m_142b53820

// @f4 0x142b53860
namespace f4m_142b53860 {
// src: PC_PDB_2019 0x1429a4cf0: sMagicCastInsufficientItemCharge. One definition, two functions: its dynamic initializer 0x1429a4cf0 and its atexit
// destructor 0x142b53860.
SettingT<GameSettingCollection> sMagicCastInsufficientItemCharge("sMagicCastInsufficientItemCharge", "Your item has insufficient charge");
}   // namespace f4m_142b53860

// @f4 0x142b538a0
namespace f4m_142b538a0 {
// src: PC_PDB_2019 0x1429a4d50: sMagicCastInsufficientMagicka. One definition, two functions: its dynamic initializer 0x1429a4d50 and its atexit
// destructor 0x142b538a0.
SettingT<GameSettingCollection> sMagicCastInsufficientMagicka("sMagicCastInsufficientMagicka", "You don't have enough Magicka");
}   // namespace f4m_142b538a0

// @f4 0x142b538e0
namespace f4m_142b538e0 {
// src: PC_PDB_2019 0x1429a4db0: sMagicCastMultiCast. One definition, two functions: its dynamic initializer 0x1429a4db0 and its atexit
// destructor 0x142b538e0.
SettingT<GameSettingCollection> sMagicCastMultiCast("sMagicCastMultiCast", "You cannot cast this spell while casting another");
}   // namespace f4m_142b538e0

// @f4 0x142b53920
namespace f4m_142b53920 {
// src: PC_PDB_2019 0x1429a4e10: sMagicCastOKText. One definition, two functions: its dynamic initializer 0x1429a4e10 and its atexit
// destructor 0x142b53920.
SettingT<GameSettingCollection> sMagicCastOKText("sMagicCastOKText", "");
}   // namespace f4m_142b53920

// @f4 0x142b53960
namespace f4m_142b53960 {
// src: PC_PDB_2019 0x1429a4e70: sMagicCastPowerUsed. One definition, two functions: its dynamic initializer 0x1429a4e70 and its atexit
// destructor 0x142b53960.
SettingT<GameSettingCollection> sMagicCastPowerUsed("sMagicCastPowerUsed", "You can only cast Powers once per day");
}   // namespace f4m_142b53960

// @f4 0x142b539a0
namespace f4m_142b539a0 {
// src: PC_PDB_2019 0x1429a4ed0: sMagicCastRangedUnderwater. One definition, two functions: its dynamic initializer 0x1429a4ed0 and its atexit
// destructor 0x142b539a0.
SettingT<GameSettingCollection> sMagicCastRangedUnderwater("sMagicCastRangedUnderwater", "You cannot cast ranged spells underwater");
}   // namespace f4m_142b539a0

// @f4 0x142b539e0
namespace f4m_142b539e0 {
// src: PC_PDB_2019 0x1429a4f30: sMagicCastShoutWhileCasting. One definition, two functions: its dynamic initializer 0x1429a4f30 and its atexit
// destructor 0x142b539e0.
SettingT<GameSettingCollection> sMagicCastShoutWhileCasting("sMagicCastShoutWhileCasting", "You cannot shout while casting a spell");
}   // namespace f4m_142b539e0

// @f4 0x142b53a20
namespace f4m_142b53a20 {
// src: PC_PDB_2019 0x1429a4f90: sMagicConcentration. One definition, two functions: its dynamic initializer 0x1429a4f90 and its atexit
// destructor 0x142b53a20.
SettingT<GameSettingCollection> sMagicConcentration("sMagicConcentration", "Concentration");
}   // namespace f4m_142b53a20

// @f4 0x142b53a60
namespace f4m_142b53a60 {
// src: PC_PDB_2019 0x1429a4ff0: sMagicConstantEffect. One definition, two functions: its dynamic initializer 0x1429a4ff0 and its atexit
// destructor 0x142b53a60.
SettingT<GameSettingCollection> sMagicConstantEffect("sMagicConstantEffect", "Constant Effect");
}   // namespace f4m_142b53a60

// @f4 0x142b53aa0
namespace f4m_142b53aa0 {
// src: PC_PDB_2019 0x1429a5050: sMagicDeliveryAimed. One definition, two functions: its dynamic initializer 0x1429a5050 and its atexit
// destructor 0x142b53aa0.
SettingT<GameSettingCollection> sMagicDeliveryAimed("sMagicDeliveryAimed", "Aimed");
}   // namespace f4m_142b53aa0

// @f4 0x142b53ae0
namespace f4m_142b53ae0 {
// src: PC_PDB_2019 0x1429a50b0: sMagicDeliverySelf. One definition, two functions: its dynamic initializer 0x1429a50b0 and its atexit
// destructor 0x142b53ae0.
SettingT<GameSettingCollection> sMagicDeliverySelf("sMagicDeliverySelf", "Self");
}   // namespace f4m_142b53ae0

// @f4 0x142b53b20
namespace f4m_142b53b20 {
// src: PC_PDB_2019 0x1429a5110: sMagicDeliveryTargetActor. One definition, two functions: its dynamic initializer 0x1429a5110 and its atexit
// destructor 0x142b53b20.
SettingT<GameSettingCollection> sMagicDeliveryTargetActor("sMagicDeliveryTargetActor", "Target Actor");
}   // namespace f4m_142b53b20

// @f4 0x142b53b60
namespace f4m_142b53b60 {
// src: PC_PDB_2019 0x1429a5170: sMagicDeliveryTargetLocation. One definition, two functions: its dynamic initializer 0x1429a5170 and its atexit
// destructor 0x142b53b60.
SettingT<GameSettingCollection> sMagicDeliveryTargetLocation("sMagicDeliveryTargetLocation", "Target Location");
}   // namespace f4m_142b53b60

// @f4 0x142b53ba0
namespace f4m_142b53ba0 {
// src: PC_PDB_2019 0x1429a51d0: sMagicDeliveryTouch. One definition, two functions: its dynamic initializer 0x1429a51d0 and its atexit
// destructor 0x142b53ba0.
SettingT<GameSettingCollection> sMagicDeliveryTouch("sMagicDeliveryTouch", "Contact");
}   // namespace f4m_142b53ba0

// @f4 0x142b53be0
namespace f4m_142b53be0 {
// src: PC_PDB_2019 0x1429a5230: sMagicFireAndForget. One definition, two functions: its dynamic initializer 0x1429a5230 and its atexit
// destructor 0x142b53be0.
SettingT<GameSettingCollection> sMagicFireAndForget("sMagicFireAndForget", "Fire and Forget");
}   // namespace f4m_142b53be0

// @f4 0x142b53c20
namespace f4m_142b53c20 {
// src: PC_PDB_2019 0x1429a5290: sMagicProjectileTypeBall. One definition, two functions: its dynamic initializer 0x1429a5290 and its atexit
// destructor 0x142b53c20.
SettingT<GameSettingCollection> sMagicProjectileTypeBall("sMagicProjectileTypeBall", "Ball");
}   // namespace f4m_142b53c20

// @f4 0x142b53c60
namespace f4m_142b53c60 {
// src: PC_PDB_2019 0x1429a52f0: sMagicProjectileTypeBolt. One definition, two functions: its dynamic initializer 0x1429a52f0 and its atexit
// destructor 0x142b53c60.
SettingT<GameSettingCollection> sMagicProjectileTypeBolt("sMagicProjectileTypeBolt", "Bolt");
}   // namespace f4m_142b53c60

// @f4 0x142b53ca0
namespace f4m_142b53ca0 {
// src: PC_PDB_2019 0x1429a5350: sMagicProjectileTypeFog. One definition, two functions: its dynamic initializer 0x1429a5350 and its atexit
// destructor 0x142b53ca0.
SettingT<GameSettingCollection> sMagicProjectileTypeFog("sMagicProjectileTypeFog", "Fog");
}   // namespace f4m_142b53ca0

// @f4 0x142b53ce0
namespace f4m_142b53ce0 {
// src: PC_PDB_2019 0x1429a53b0: sMagicProjectileTypeSpray. One definition, two functions: its dynamic initializer 0x1429a53b0 and its atexit
// destructor 0x142b53ce0.
SettingT<GameSettingCollection> sMagicProjectileTypeSpray("sMagicProjectileTypeSpray", "Spray");
}   // namespace f4m_142b53ce0

// @f4 0x142b53d20
namespace f4m_142b53d20 {
// src: PC_PDB_2019 0x1429a5410: sMagicSchoolAlteration. One definition, two functions: its dynamic initializer 0x1429a5410 and its atexit
// destructor 0x142b53d20.
SettingT<GameSettingCollection> sMagicSchoolAlteration("sMagicSchoolAlteration", "Alteration");
}   // namespace f4m_142b53d20

// @f4 0x142b53d60
namespace f4m_142b53d60 {
// src: PC_PDB_2019 0x1429a5470: sMagicSchoolConjuration. One definition, two functions: its dynamic initializer 0x1429a5470 and its atexit
// destructor 0x142b53d60.
SettingT<GameSettingCollection> sMagicSchoolConjuration("sMagicSchoolConjuration", "Conjuration");
}   // namespace f4m_142b53d60

// @f4 0x142b53da0
namespace f4m_142b53da0 {
// src: PC_PDB_2019 0x1429a54d0: sMagicSchoolDestruction. One definition, two functions: its dynamic initializer 0x1429a54d0 and its atexit
// destructor 0x142b53da0.
SettingT<GameSettingCollection> sMagicSchoolDestruction("sMagicSchoolDestruction", "Destruction");
}   // namespace f4m_142b53da0

// @f4 0x142b53de0
namespace f4m_142b53de0 {
// src: PC_PDB_2019 0x1429a5530: sMagicSchoolIllusion. One definition, two functions: its dynamic initializer 0x1429a5530 and its atexit
// destructor 0x142b53de0.
SettingT<GameSettingCollection> sMagicSchoolIllusion("sMagicSchoolIllusion", "Illusion");
}   // namespace f4m_142b53de0

// @f4 0x142b53e20
namespace f4m_142b53e20 {
// src: PC_PDB_2019 0x1429a5590: sMagicSchoolRestoration. One definition, two functions: its dynamic initializer 0x1429a5590 and its atexit
// destructor 0x142b53e20.
SettingT<GameSettingCollection> sMagicSchoolRestoration("sMagicSchoolRestoration", "Restoration");
}   // namespace f4m_142b53e20

// @f4 0x142b53e60
namespace f4m_142b53e60 {
// src: PC_PDB_2019 0x1429a55f0: sMagicTypeAbility. One definition, two functions: its dynamic initializer 0x1429a55f0 and its atexit
// destructor 0x142b53e60.
SettingT<GameSettingCollection> sMagicTypeAbility("sMagicTypeAbility", "Ability");
}   // namespace f4m_142b53e60

// @f4 0x142b53ea0
namespace f4m_142b53ea0 {
// src: PC_PDB_2019 0x1429a5650: sMagicTypeAddiction. One definition, two functions: its dynamic initializer 0x1429a5650 and its atexit
// destructor 0x142b53ea0.
SettingT<GameSettingCollection> sMagicTypeAddiction("sMagicTypeAddiction", "Addiction");
}   // namespace f4m_142b53ea0

// @f4 0x142b53ee0
namespace f4m_142b53ee0 {
// src: PC_PDB_2019 0x1429a56b0: sMagicTypeDisease. One definition, two functions: its dynamic initializer 0x1429a56b0 and its atexit
// destructor 0x142b53ee0.
SettingT<GameSettingCollection> sMagicTypeDisease("sMagicTypeDisease", "Disease");
}   // namespace f4m_142b53ee0

// @f4 0x142b53f20
namespace f4m_142b53f20 {
// src: PC_PDB_2019 0x1429a5710: sMagicTypeEnchantment. One definition, two functions: its dynamic initializer 0x1429a5710 and its atexit
// destructor 0x142b53f20.
SettingT<GameSettingCollection> sMagicTypeEnchantment("sMagicTypeEnchantment", "Enchantment");
}   // namespace f4m_142b53f20

// @f4 0x142b53f60
namespace f4m_142b53f60 {
// src: PC_PDB_2019 0x1429a5770: sMagicTypeLesserPower. One definition, two functions: its dynamic initializer 0x1429a5770 and its atexit
// destructor 0x142b53f60.
SettingT<GameSettingCollection> sMagicTypeLesserPower("sMagicTypeLesserPower", "Lesser Power");
}   // namespace f4m_142b53f60

// @f4 0x142b53fa0
namespace f4m_142b53fa0 {
// src: PC_PDB_2019 0x1429a57d0: sMagicTypeLevelled. One definition, two functions: its dynamic initializer 0x1429a57d0 and its atexit
// destructor 0x142b53fa0.
SettingT<GameSettingCollection> sMagicTypeLevelled("sMagicTypeLevelled", "Levelled Spell");
}   // namespace f4m_142b53fa0

// @f4 0x142b53fe0
namespace f4m_142b53fe0 {
// src: PC_PDB_2019 0x1429a5830: sMagicTypePoison. One definition, two functions: its dynamic initializer 0x1429a5830 and its atexit
// destructor 0x142b53fe0.
SettingT<GameSettingCollection> sMagicTypePoison("sMagicTypePoison", "Poison");
}   // namespace f4m_142b53fe0
