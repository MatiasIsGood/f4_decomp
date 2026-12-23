// src/f4staging/f4blk_1429a0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429a5050
namespace f4m_1429a5050 {
// src: PC_PDB_2019 0x1429a5050: sMagicDeliveryAimed. One definition, two functions: its dynamic initializer 0x1429a5050 and its atexit
// destructor 0x142b53aa0.
SettingT<GameSettingCollection> sMagicDeliveryAimed("sMagicDeliveryAimed", "Aimed");
}   // namespace f4m_1429a5050

// @f4 0x1429a50b0
namespace f4m_1429a50b0 {
// src: PC_PDB_2019 0x1429a50b0: sMagicDeliverySelf. One definition, two functions: its dynamic initializer 0x1429a50b0 and its atexit
// destructor 0x142b53ae0.
SettingT<GameSettingCollection> sMagicDeliverySelf("sMagicDeliverySelf", "Self");
}   // namespace f4m_1429a50b0

// @f4 0x1429a5110
namespace f4m_1429a5110 {
// src: PC_PDB_2019 0x1429a5110: sMagicDeliveryTargetActor. One definition, two functions: its dynamic initializer 0x1429a5110 and its atexit
// destructor 0x142b53b20.
SettingT<GameSettingCollection> sMagicDeliveryTargetActor("sMagicDeliveryTargetActor", "Target Actor");
}   // namespace f4m_1429a5110

// @f4 0x1429a5170
namespace f4m_1429a5170 {
// src: PC_PDB_2019 0x1429a5170: sMagicDeliveryTargetLocation. One definition, two functions: its dynamic initializer 0x1429a5170 and its atexit
// destructor 0x142b53b60.
SettingT<GameSettingCollection> sMagicDeliveryTargetLocation("sMagicDeliveryTargetLocation", "Target Location");
}   // namespace f4m_1429a5170

// @f4 0x1429a51d0
namespace f4m_1429a51d0 {
// src: PC_PDB_2019 0x1429a51d0: sMagicDeliveryTouch. One definition, two functions: its dynamic initializer 0x1429a51d0 and its atexit
// destructor 0x142b53ba0.
SettingT<GameSettingCollection> sMagicDeliveryTouch("sMagicDeliveryTouch", "Contact");
}   // namespace f4m_1429a51d0

// @f4 0x1429a5230
namespace f4m_1429a5230 {
// src: PC_PDB_2019 0x1429a5230: sMagicFireAndForget. One definition, two functions: its dynamic initializer 0x1429a5230 and its atexit
// destructor 0x142b53be0.
SettingT<GameSettingCollection> sMagicFireAndForget("sMagicFireAndForget", "Fire and Forget");
}   // namespace f4m_1429a5230

// @f4 0x1429a5290
namespace f4m_1429a5290 {
// src: PC_PDB_2019 0x1429a5290: sMagicProjectileTypeBall. One definition, two functions: its dynamic initializer 0x1429a5290 and its atexit
// destructor 0x142b53c20.
SettingT<GameSettingCollection> sMagicProjectileTypeBall("sMagicProjectileTypeBall", "Ball");
}   // namespace f4m_1429a5290

// @f4 0x1429a52f0
namespace f4m_1429a52f0 {
// src: PC_PDB_2019 0x1429a52f0: sMagicProjectileTypeBolt. One definition, two functions: its dynamic initializer 0x1429a52f0 and its atexit
// destructor 0x142b53c60.
SettingT<GameSettingCollection> sMagicProjectileTypeBolt("sMagicProjectileTypeBolt", "Bolt");
}   // namespace f4m_1429a52f0

// @f4 0x1429a5350
namespace f4m_1429a5350 {
// src: PC_PDB_2019 0x1429a5350: sMagicProjectileTypeFog. One definition, two functions: its dynamic initializer 0x1429a5350 and its atexit
// destructor 0x142b53ca0.
SettingT<GameSettingCollection> sMagicProjectileTypeFog("sMagicProjectileTypeFog", "Fog");
}   // namespace f4m_1429a5350

// @f4 0x1429a53b0
namespace f4m_1429a53b0 {
// src: PC_PDB_2019 0x1429a53b0: sMagicProjectileTypeSpray. One definition, two functions: its dynamic initializer 0x1429a53b0 and its atexit
// destructor 0x142b53ce0.
SettingT<GameSettingCollection> sMagicProjectileTypeSpray("sMagicProjectileTypeSpray", "Spray");
}   // namespace f4m_1429a53b0

// @f4 0x1429a5410
namespace f4m_1429a5410 {
// src: PC_PDB_2019 0x1429a5410: sMagicSchoolAlteration. One definition, two functions: its dynamic initializer 0x1429a5410 and its atexit
// destructor 0x142b53d20.
SettingT<GameSettingCollection> sMagicSchoolAlteration("sMagicSchoolAlteration", "Alteration");
}   // namespace f4m_1429a5410

// @f4 0x1429a5470
namespace f4m_1429a5470 {
// src: PC_PDB_2019 0x1429a5470: sMagicSchoolConjuration. One definition, two functions: its dynamic initializer 0x1429a5470 and its atexit
// destructor 0x142b53d60.
SettingT<GameSettingCollection> sMagicSchoolConjuration("sMagicSchoolConjuration", "Conjuration");
}   // namespace f4m_1429a5470

// @f4 0x1429a54d0
namespace f4m_1429a54d0 {
// src: PC_PDB_2019 0x1429a54d0: sMagicSchoolDestruction. One definition, two functions: its dynamic initializer 0x1429a54d0 and its atexit
// destructor 0x142b53da0.
SettingT<GameSettingCollection> sMagicSchoolDestruction("sMagicSchoolDestruction", "Destruction");
}   // namespace f4m_1429a54d0

// @f4 0x1429a5530
namespace f4m_1429a5530 {
// src: PC_PDB_2019 0x1429a5530: sMagicSchoolIllusion. One definition, two functions: its dynamic initializer 0x1429a5530 and its atexit
// destructor 0x142b53de0.
SettingT<GameSettingCollection> sMagicSchoolIllusion("sMagicSchoolIllusion", "Illusion");
}   // namespace f4m_1429a5530

// @f4 0x1429a5590
namespace f4m_1429a5590 {
// src: PC_PDB_2019 0x1429a5590: sMagicSchoolRestoration. One definition, two functions: its dynamic initializer 0x1429a5590 and its atexit
// destructor 0x142b53e20.
SettingT<GameSettingCollection> sMagicSchoolRestoration("sMagicSchoolRestoration", "Restoration");
}   // namespace f4m_1429a5590

// @f4 0x1429a55f0
namespace f4m_1429a55f0 {
// src: PC_PDB_2019 0x1429a55f0: sMagicTypeAbility. One definition, two functions: its dynamic initializer 0x1429a55f0 and its atexit
// destructor 0x142b53e60.
SettingT<GameSettingCollection> sMagicTypeAbility("sMagicTypeAbility", "Ability");
}   // namespace f4m_1429a55f0

// @f4 0x1429a5650
namespace f4m_1429a5650 {
// src: PC_PDB_2019 0x1429a5650: sMagicTypeAddiction. One definition, two functions: its dynamic initializer 0x1429a5650 and its atexit
// destructor 0x142b53ea0.
SettingT<GameSettingCollection> sMagicTypeAddiction("sMagicTypeAddiction", "Addiction");
}   // namespace f4m_1429a5650

// @f4 0x1429a56b0
namespace f4m_1429a56b0 {
// src: PC_PDB_2019 0x1429a56b0: sMagicTypeDisease. One definition, two functions: its dynamic initializer 0x1429a56b0 and its atexit
// destructor 0x142b53ee0.
SettingT<GameSettingCollection> sMagicTypeDisease("sMagicTypeDisease", "Disease");
}   // namespace f4m_1429a56b0

// @f4 0x1429a5710
namespace f4m_1429a5710 {
// src: PC_PDB_2019 0x1429a5710: sMagicTypeEnchantment. One definition, two functions: its dynamic initializer 0x1429a5710 and its atexit
// destructor 0x142b53f20.
SettingT<GameSettingCollection> sMagicTypeEnchantment("sMagicTypeEnchantment", "Enchantment");
}   // namespace f4m_1429a5710

// @f4 0x1429a5770
namespace f4m_1429a5770 {
// src: PC_PDB_2019 0x1429a5770: sMagicTypeLesserPower. One definition, two functions: its dynamic initializer 0x1429a5770 and its atexit
// destructor 0x142b53f60.
SettingT<GameSettingCollection> sMagicTypeLesserPower("sMagicTypeLesserPower", "Lesser Power");
}   // namespace f4m_1429a5770

// @f4 0x1429a57d0
namespace f4m_1429a57d0 {
// src: PC_PDB_2019 0x1429a57d0: sMagicTypeLevelled. One definition, two functions: its dynamic initializer 0x1429a57d0 and its atexit
// destructor 0x142b53fa0.
SettingT<GameSettingCollection> sMagicTypeLevelled("sMagicTypeLevelled", "Levelled Spell");
}   // namespace f4m_1429a57d0

// @f4 0x1429a5830
namespace f4m_1429a5830 {
// src: PC_PDB_2019 0x1429a5830: sMagicTypePoison. One definition, two functions: its dynamic initializer 0x1429a5830 and its atexit
// destructor 0x142b53fe0.
SettingT<GameSettingCollection> sMagicTypePoison("sMagicTypePoison", "Poison");
}   // namespace f4m_1429a5830

// @f4 0x1429a5890
namespace f4m_1429a5890 {
// src: PC_PDB_2019 0x1429a5890: sMagicTypePotion. One definition, two functions: its dynamic initializer 0x1429a5890 and its atexit
// destructor 0x142b54020.
SettingT<GameSettingCollection> sMagicTypePotion("sMagicTypePotion", "Potion");
}   // namespace f4m_1429a5890

// @f4 0x1429a58f0
namespace f4m_1429a58f0 {
// src: PC_PDB_2019 0x1429a58f0: sMagicTypePower. One definition, two functions: its dynamic initializer 0x1429a58f0 and its atexit
// destructor 0x142b54060.
SettingT<GameSettingCollection> sMagicTypePower("sMagicTypePower", "Power");
}   // namespace f4m_1429a58f0

// @f4 0x1429a5950
namespace f4m_1429a5950 {
// src: PC_PDB_2019 0x1429a5950: sMagicTypeScroll. One definition, two functions: its dynamic initializer 0x1429a5950 and its atexit
// destructor 0x142b540a0.
SettingT<GameSettingCollection> sMagicTypeScroll("sMagicTypeScroll", "Scroll");
}   // namespace f4m_1429a5950

// @f4 0x1429a59b0
namespace f4m_1429a59b0 {
// src: PC_PDB_2019 0x1429a59b0: sMagicTypeSpell. One definition, two functions: its dynamic initializer 0x1429a59b0 and its atexit
// destructor 0x142b540e0.
SettingT<GameSettingCollection> sMagicTypeSpell("sMagicTypeSpell", "Spell");
}   // namespace f4m_1429a59b0

// @f4 0x1429a5a10
namespace f4m_1429a5a10 {
// src: PC_PDB_2019 0x1429a5a10: sMagicTypeStaffEnchantment. One definition, two functions: its dynamic initializer 0x1429a5a10 and its atexit
// destructor 0x142b54120.
SettingT<GameSettingCollection> sMagicTypeStaffEnchantment("sMagicTypeStaffEnchantment", "Staff Enchantment");
}   // namespace f4m_1429a5a10

// @f4 0x1429a5a70
namespace f4m_1429a5a70 {
// src: PC_PDB_2019 0x1429a5a70: sMagicTypeVoicePower. One definition, two functions: its dynamic initializer 0x1429a5a70 and its atexit
// destructor 0x142b54160.
SettingT<GameSettingCollection> sMagicTypeVoicePower("sMagicTypeVoicePower", "Voice Power");
}   // namespace f4m_1429a5a70

// @f4 0x1429a5ad0
namespace f4m_1429a5ad0 {
// src: PC_PDB_2019 0x1429a5ad0: sMagicTypeWortcraft. One definition, two functions: its dynamic initializer 0x1429a5ad0 and its atexit
// destructor 0x142b541a0.
SettingT<GameSettingCollection> sMagicTypeWortcraft("sMagicTypeWortcraft", "Wortcraft");
}   // namespace f4m_1429a5ad0
