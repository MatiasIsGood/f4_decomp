// src/f4staging/f4blk_142b50000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b52890
namespace f4m_142b52890 {
// src: PC_PDB_2019 0x1429a2920: bRenamePropertiesOnMaterialSwap. One definition, two functions: its dynamic initializer 0x1429a2920 and its atexit
// destructor 0x142b52890.
SettingT<INISettingCollection> bRenamePropertiesOnMaterialSwap("bRenamePropertiesOnMaterialSwap:General", false);
}   // namespace f4m_142b52890

// @f4 0x142b52aa0
namespace f4m_142b52aa0 {
// Destroys the global ConcreteFormFactory<AlchemyItem, 48>: clears the factory slot of form type 48 (0x30), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b52aa0 {
public:
    virtual ~FormFactoryBase_142b52aa0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class AlchemyItem;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b52aa0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for AlchemyItem (form type 48).
extern ConcreteFormFactory<AlchemyItem, 48> DAT_1436cec40;

// Destroys the global factory at shutdown.
void FUN_142b52aa0()
{
    DAT_1436cec40.ConcreteFormFactory<AlchemyItem, 48>::~ConcreteFormFactory();
}
}   // namespace f4m_142b52aa0

// @f4 0x142b52c00
namespace f4m_142b52c00 {
// src: PC_PDB_2019 0x1429a39e0: sMagicDeliveryStrike. One definition, two functions: its dynamic initializer 0x1429a39e0 and its atexit
// destructor 0x142b52c00.
SettingT<GameSettingCollection> sMagicDeliveryStrike("sMagicDeliveryStrike", "Strike");
}   // namespace f4m_142b52c00

// @f4 0x142b52c40
namespace f4m_142b52c40 {
// src: PC_PDB_2019 0x1429a3a40: sMagicEffectItemAbsorb. One definition, two functions: its dynamic initializer 0x1429a3a40 and its atexit
// destructor 0x142b52c40.
SettingT<GameSettingCollection> sMagicEffectItemAbsorb("sMagicEffectItemAbsorb", "Absorb");
}   // namespace f4m_142b52c40

// @f4 0x142b52c80
namespace f4m_142b52c80 {
// src: PC_PDB_2019 0x1429a3aa0: sMagicEffectItemCreateLock. One definition, two functions: its dynamic initializer 0x1429a3aa0 and its atexit
// destructor 0x142b52c80.
SettingT<GameSettingCollection> sMagicEffectItemCreateLock("sMagicEffectItemCreateLock", "Create");
}   // namespace f4m_142b52c80

// @f4 0x142b52cc0
namespace f4m_142b52cc0 {
// src: PC_PDB_2019 0x1429a3b00: sMagicEffectItemDamage. One definition, two functions: its dynamic initializer 0x1429a3b00 and its atexit
// destructor 0x142b52cc0.
SettingT<GameSettingCollection> sMagicEffectItemDamage("sMagicEffectItemDamage", "Damage");
}   // namespace f4m_142b52cc0

// @f4 0x142b52d00
namespace f4m_142b52d00 {
// src: PC_PDB_2019 0x1429a3b60: sMagicEffectItemDrain. One definition, two functions: its dynamic initializer 0x1429a3b60 and its atexit
// destructor 0x142b52d00.
SettingT<GameSettingCollection> sMagicEffectItemDrain("sMagicEffectItemDrain", "Drain");
}   // namespace f4m_142b52d00

// @f4 0x142b52d40
namespace f4m_142b52d40 {
// src: PC_PDB_2019 0x1429a3bc0: sMagicEffectItemFeet. One definition, two functions: its dynamic initializer 0x1429a3bc0 and its atexit
// destructor 0x142b52d40.
SettingT<GameSettingCollection> sMagicEffectItemFeet("sMagicEffectItemFeet", "ft");
}   // namespace f4m_142b52d40

// @f4 0x142b52d80
namespace f4m_142b52d80 {
// src: PC_PDB_2019 0x1429a3c20: sMagicEffectItemFor. One definition, two functions: its dynamic initializer 0x1429a3c20 and its atexit
// destructor 0x142b52d80.
SettingT<GameSettingCollection> sMagicEffectItemFor("sMagicEffectItemFor", "for");
}   // namespace f4m_142b52d80

// @f4 0x142b52dc0
namespace f4m_142b52dc0 {
// src: PC_PDB_2019 0x1429a3c80: sMagicEffectItemFortify. One definition, two functions: its dynamic initializer 0x1429a3c80 and its atexit
// destructor 0x142b52dc0.
SettingT<GameSettingCollection> sMagicEffectItemFortify("sMagicEffectItemFortify", "Fortify");
}   // namespace f4m_142b52dc0

// @f4 0x142b52e00
namespace f4m_142b52e00 {
// src: PC_PDB_2019 0x1429a3ce0: sMagicEffectItemIn. One definition, two functions: its dynamic initializer 0x1429a3ce0 and its atexit
// destructor 0x142b52e00.
SettingT<GameSettingCollection> sMagicEffectItemIn("sMagicEffectItemIn", "in");
}   // namespace f4m_142b52e00

// @f4 0x142b52e40
namespace f4m_142b52e40 {
// src: PC_PDB_2019 0x1429a3d40: sMagicEffectItemLock. One definition, two functions: its dynamic initializer 0x1429a3d40 and its atexit
// destructor 0x142b52e40.
SettingT<GameSettingCollection> sMagicEffectItemLock("sMagicEffectItemLock", "Lock");
}   // namespace f4m_142b52e40

// @f4 0x142b52e80
namespace f4m_142b52e80 {
// src: PC_PDB_2019 0x1429a3da0: sMagicEffectItemOn. One definition, two functions: its dynamic initializer 0x1429a3da0 and its atexit
// destructor 0x142b52e80.
SettingT<GameSettingCollection> sMagicEffectItemOn("sMagicEffectItemOn", "on");
}   // namespace f4m_142b52e80

// @f4 0x142b52ec0
namespace f4m_142b52ec0 {
// src: PC_PDB_2019 0x1429a3e00: sMagicEffectItemPercent. One definition, two functions: its dynamic initializer 0x1429a3e00 and its atexit
// destructor 0x142b52ec0.
SettingT<GameSettingCollection> sMagicEffectItemPercent("sMagicEffectItemPercent", "%");
}   // namespace f4m_142b52ec0

// @f4 0x142b52f00
namespace f4m_142b52f00 {
// src: PC_PDB_2019 0x1429a3e60: sMagicEffectItemPointsPlural. One definition, two functions: its dynamic initializer 0x1429a3e60 and its atexit
// destructor 0x142b52f00.
SettingT<GameSettingCollection> sMagicEffectItemPointsPlural("sMagicEffectItemPointsPlural", "pts");
}   // namespace f4m_142b52f00

// @f4 0x142b52f40
namespace f4m_142b52f40 {
// src: PC_PDB_2019 0x1429a3ec0: sMagicEffectItemPointsSingular. One definition, two functions: its dynamic initializer 0x1429a3ec0 and its atexit
// destructor 0x142b52f40.
SettingT<GameSettingCollection> sMagicEffectItemPointsSingular("sMagicEffectItemPointsSingular", "pt");
}   // namespace f4m_142b52f40

// @f4 0x142b52f80
namespace f4m_142b52f80 {
// src: PC_PDB_2019 0x1429a3f20: sMagicEffectItemRestore. One definition, two functions: its dynamic initializer 0x1429a3f20 and its atexit
// destructor 0x142b52f80.
SettingT<GameSettingCollection> sMagicEffectItemRestore("sMagicEffectItemRestore", "Restore");
}   // namespace f4m_142b52f80

// @f4 0x142b52fc0
namespace f4m_142b52fc0 {
// src: PC_PDB_2019 0x1429a3f80: sMagicEffectItemSecondsPlural. One definition, two functions: its dynamic initializer 0x1429a3f80 and its atexit
// destructor 0x142b52fc0.
SettingT<GameSettingCollection> sMagicEffectItemSecondsPlural("sMagicEffectItemSecondsPlural", "secs");
}   // namespace f4m_142b52fc0
