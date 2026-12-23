// src/f4staging/f4blk_142b50000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b54020
namespace f4m_142b54020 {
// src: PC_PDB_2019 0x1429a5890: sMagicTypePotion. One definition, two functions: its dynamic initializer 0x1429a5890 and its atexit
// destructor 0x142b54020.
SettingT<GameSettingCollection> sMagicTypePotion("sMagicTypePotion", "Potion");
}   // namespace f4m_142b54020

// @f4 0x142b54060
namespace f4m_142b54060 {
// src: PC_PDB_2019 0x1429a58f0: sMagicTypePower. One definition, two functions: its dynamic initializer 0x1429a58f0 and its atexit
// destructor 0x142b54060.
SettingT<GameSettingCollection> sMagicTypePower("sMagicTypePower", "Power");
}   // namespace f4m_142b54060

// @f4 0x142b540a0
namespace f4m_142b540a0 {
// src: PC_PDB_2019 0x1429a5950: sMagicTypeScroll. One definition, two functions: its dynamic initializer 0x1429a5950 and its atexit
// destructor 0x142b540a0.
SettingT<GameSettingCollection> sMagicTypeScroll("sMagicTypeScroll", "Scroll");
}   // namespace f4m_142b540a0

// @f4 0x142b540e0
namespace f4m_142b540e0 {
// src: PC_PDB_2019 0x1429a59b0: sMagicTypeSpell. One definition, two functions: its dynamic initializer 0x1429a59b0 and its atexit
// destructor 0x142b540e0.
SettingT<GameSettingCollection> sMagicTypeSpell("sMagicTypeSpell", "Spell");
}   // namespace f4m_142b540e0

// @f4 0x142b54120
namespace f4m_142b54120 {
// src: PC_PDB_2019 0x1429a5a10: sMagicTypeStaffEnchantment. One definition, two functions: its dynamic initializer 0x1429a5a10 and its atexit
// destructor 0x142b54120.
SettingT<GameSettingCollection> sMagicTypeStaffEnchantment("sMagicTypeStaffEnchantment", "Staff Enchantment");
}   // namespace f4m_142b54120

// @f4 0x142b54160
namespace f4m_142b54160 {
// src: PC_PDB_2019 0x1429a5a70: sMagicTypeVoicePower. One definition, two functions: its dynamic initializer 0x1429a5a70 and its atexit
// destructor 0x142b54160.
SettingT<GameSettingCollection> sMagicTypeVoicePower("sMagicTypeVoicePower", "Voice Power");
}   // namespace f4m_142b54160

// @f4 0x142b541a0
namespace f4m_142b541a0 {
// src: PC_PDB_2019 0x1429a5ad0: sMagicTypeWortcraft. One definition, two functions: its dynamic initializer 0x1429a5ad0 and its atexit
// destructor 0x142b541a0.
SettingT<GameSettingCollection> sMagicTypeWortcraft("sMagicTypeWortcraft", "Wortcraft");
}   // namespace f4m_142b541a0

// @f4 0x142b54200
namespace f4m_142b54200 {
// Destroys the global ConcreteFormFactory<ScrollItem, 26>: clears the factory slot of form type 26 (0x1a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b54200 {
public:
    virtual ~FormFactoryBase_142b54200() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class ScrollItem;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b54200 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for ScrollItem (form type 26).
extern ConcreteFormFactory<ScrollItem, 26> DAT_1436d0b20;

// Destroys the global factory at shutdown.
void FUN_142b54200()
{
    DAT_1436d0b20.ConcreteFormFactory<ScrollItem, 26>::~ConcreteFormFactory();
}
}   // namespace f4m_142b54200

// @f4 0x142b542e0
namespace f4m_142b542e0 {
// Destroys the global ConcreteFormFactory<SpellItem, 25>: clears the factory slot of form type 25 (0x19), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b542e0 {
public:
    virtual ~FormFactoryBase_142b542e0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class SpellItem;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b542e0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for SpellItem (form type 25).
extern ConcreteFormFactory<SpellItem, 25> DAT_1436d0c28;

// Destroys the global factory at shutdown.
void FUN_142b542e0()
{
    DAT_1436d0c28.ConcreteFormFactory<SpellItem, 25>::~ConcreteFormFactory();
}
}   // namespace f4m_142b542e0

// @f4 0x142b54400
namespace f4m_142b54400 {
// src: PC_PDB_2019 0x1429a6070: iMaxAttachedArrows. One definition, two functions: its dynamic initializer 0x1429a6070 and its atexit
// destructor 0x142b54400.
SettingT<GameSettingCollection> iMaxAttachedArrows("iMaxAttachedArrows", 3);
}   // namespace f4m_142b54400

// @f4 0x142b546c0
namespace f4m_142b546c0 {
// src: PC_PDB_2019 0x1429a6510: fDestructionMassHealthMult. One definition, two functions: its dynamic initializer 0x1429a6510 and its atexit
// destructor 0x142b546c0.
SettingT<GameSettingCollection> fDestructionMassHealthMult("fDestructionMassHealthMult", 4.0f);
}   // namespace f4m_142b546c0

// @f4 0x142b54700
namespace f4m_142b54700 {
// src: PC_PDB_2019 0x1429a6580: fHealthDataValue1. One definition, two functions: its dynamic initializer 0x1429a6580 and its atexit
// destructor 0x142b54700.
SettingT<GameSettingCollection> fHealthDataValue1("fHealthDataValue1", 1.1f);
}   // namespace f4m_142b54700

// @f4 0x142b54740
namespace f4m_142b54740 {
// src: PC_PDB_2019 0x1429a65f0: fHealthDataValue2. One definition, two functions: its dynamic initializer 0x1429a65f0 and its atexit
// destructor 0x142b54740.
SettingT<GameSettingCollection> fHealthDataValue2("fHealthDataValue2", 1.2f);
}   // namespace f4m_142b54740

// @f4 0x142b54780
namespace f4m_142b54780 {
// src: PC_PDB_2019 0x1429a6660: fHealthDataValue3. One definition, two functions: its dynamic initializer 0x1429a6660 and its atexit
// destructor 0x142b54780.
SettingT<GameSettingCollection> fHealthDataValue3("fHealthDataValue3", 1.3f);
}   // namespace f4m_142b54780

// @f4 0x142b547c0
namespace f4m_142b547c0 {
// src: PC_PDB_2019 0x1429a66d0: fHealthDataValue4. One definition, two functions: its dynamic initializer 0x1429a66d0 and its atexit
// destructor 0x142b547c0.
SettingT<GameSettingCollection> fHealthDataValue4("fHealthDataValue4", 1.4f);
}   // namespace f4m_142b547c0

// @f4 0x142b54800
namespace f4m_142b54800 {
// src: PC_PDB_2019 0x1429a6740: fHealthDataValue5. One definition, two functions: its dynamic initializer 0x1429a6740 and its atexit
// destructor 0x142b54800.
SettingT<GameSettingCollection> fHealthDataValue5("fHealthDataValue5", 1.5f);
}   // namespace f4m_142b54800

// @f4 0x142b54840
namespace f4m_142b54840 {
// src: PC_PDB_2019 0x1429a67b0: fHealthDataValue6. One definition, two functions: its dynamic initializer 0x1429a67b0 and its atexit
// destructor 0x142b54840.
SettingT<GameSettingCollection> fHealthDataValue6("fHealthDataValue6", 1.6f);
}   // namespace f4m_142b54840

// @f4 0x142b54880
namespace f4m_142b54880 {
// src: PC_PDB_2019 0x1429a6820: fLeveledActorMultEasy. One definition, two functions: its dynamic initializer 0x1429a6820 and its atexit
// destructor 0x142b54880.
SettingT<GameSettingCollection> fLeveledActorMultEasy("fLeveledActorMultEasy", 0.25f);
}   // namespace f4m_142b54880

// @f4 0x142b548c0
namespace f4m_142b548c0 {
// src: PC_PDB_2019 0x1429a6890: fLeveledActorMultHard. One definition, two functions: its dynamic initializer 0x1429a6890 and its atexit
// destructor 0x142b548c0.
SettingT<GameSettingCollection> fLeveledActorMultHard("fLeveledActorMultHard", 0.75f);
}   // namespace f4m_142b548c0

// @f4 0x142b54900
namespace f4m_142b54900 {
// src: PC_PDB_2019 0x1429a6900: fLeveledActorMultMedium. One definition, two functions: its dynamic initializer 0x1429a6900 and its atexit
// destructor 0x142b54900.
SettingT<GameSettingCollection> fLeveledActorMultMedium("fLeveledActorMultMedium", 0.5f);
}   // namespace f4m_142b54900

// @f4 0x142b54940
namespace f4m_142b54940 {
// src: PC_PDB_2019 0x1429a6970: fLeveledActorMultVeryHard. One definition, two functions: its dynamic initializer 0x1429a6970 and its atexit
// destructor 0x142b54940.
SettingT<GameSettingCollection> fLeveledActorMultVeryHard("fLeveledActorMultVeryHard", 1.0f);
}   // namespace f4m_142b54940

// @f4 0x142b54980
namespace f4m_142b54980 {
// src: PC_PDB_2019 0x1429a69e0: fLeveledLockMult. One definition, two functions: its dynamic initializer 0x1429a69e0 and its atexit
// destructor 0x142b54980.
SettingT<GameSettingCollection> fLeveledLockMult("fLeveledLockMult", 1.5f);
}   // namespace f4m_142b54980

// @f4 0x142b549c0
namespace f4m_142b549c0 {
// src: PC_PDB_2019 0x1429a6a90: fRefTranslationAlmostDonePercentSC. One definition, two functions: its dynamic initializer 0x1429a6a90 and its atexit
// destructor 0x142b549c0.
SettingT<GameSettingCollection> fRefTranslationAlmostDonePercentSC("fRefTranslationAlmostDonePercent", 0.9f);
}   // namespace f4m_142b549c0

// @f4 0x142b54a00
namespace f4m_142b54a00 {
// src: PC_PDB_2019 0x1429a6b40: iLockLevelMaxAverage. One definition, two functions: its dynamic initializer 0x1429a6b40 and its atexit
// destructor 0x142b54a00.
SettingT<GameSettingCollection> iLockLevelMaxAverage("iLockLevelMaxAverage", 50);
}   // namespace f4m_142b54a00

// @f4 0x142b54a40
namespace f4m_142b54a40 {
// src: PC_PDB_2019 0x1429a6ba0: iLockLevelMaxBarred. One definition, two functions: its dynamic initializer 0x1429a6ba0 and its atexit
// destructor 0x142b54a40.
SettingT<GameSettingCollection> iLockLevelMaxBarred("iLockLevelMaxBarred", 251);
}   // namespace f4m_142b54a40

// @f4 0x142b54a80
namespace f4m_142b54a80 {
// src: PC_PDB_2019 0x1429a6c00: iLockLevelMaxChained. One definition, two functions: its dynamic initializer 0x1429a6c00 and its atexit
// destructor 0x142b54a80.
SettingT<GameSettingCollection> iLockLevelMaxChained("iLockLevelMaxChained", 252);
}   // namespace f4m_142b54a80

// @f4 0x142b54ac0
namespace f4m_142b54ac0 {
// src: PC_PDB_2019 0x1429a6c60: iLockLevelMaxEasy. One definition, two functions: its dynamic initializer 0x1429a6c60 and its atexit
// destructor 0x142b54ac0.
SettingT<GameSettingCollection> iLockLevelMaxEasy("iLockLevelMaxEasy", 25);
}   // namespace f4m_142b54ac0

// @f4 0x142b54b00
namespace f4m_142b54b00 {
// src: PC_PDB_2019 0x1429a6cc0: iLockLevelMaxHard. One definition, two functions: its dynamic initializer 0x1429a6cc0 and its atexit
// destructor 0x142b54b00.
SettingT<GameSettingCollection> iLockLevelMaxHard("iLockLevelMaxHard", 75);
}   // namespace f4m_142b54b00

// @f4 0x142b54b40
namespace f4m_142b54b40 {
// src: PC_PDB_2019 0x1429a6d20: iLockLevelMaxImpossible. One definition, two functions: its dynamic initializer 0x1429a6d20 and its atexit
// destructor 0x142b54b40.
SettingT<GameSettingCollection> iLockLevelMaxImpossible("iLockLevelMaxImpossible", 255);
}   // namespace f4m_142b54b40

// @f4 0x142b54b80
namespace f4m_142b54b80 {
// src: PC_PDB_2019 0x1429a6d80: iLockLevelMaxInaccessible. One definition, two functions: its dynamic initializer 0x1429a6d80 and its atexit
// destructor 0x142b54b80.
SettingT<GameSettingCollection> iLockLevelMaxInaccessible("iLockLevelMaxInaccessible", 254);
}   // namespace f4m_142b54b80

// @f4 0x142b54bc0
namespace f4m_142b54bc0 {
// src: PC_PDB_2019 0x1429a6de0: iLockLevelMaxTerminal. One definition, two functions: its dynamic initializer 0x1429a6de0 and its atexit
// destructor 0x142b54bc0.
SettingT<GameSettingCollection> iLockLevelMaxTerminal("iLockLevelMaxTerminal", 253);
}   // namespace f4m_142b54bc0

// @f4 0x142b54c00
namespace f4m_142b54c00 {
// src: PC_PDB_2019 0x1429a6e40: iLockLevelMaxVeryHard. One definition, two functions: its dynamic initializer 0x1429a6e40 and its atexit
// destructor 0x142b54c00.
SettingT<GameSettingCollection> iLockLevelMaxVeryHard("iLockLevelMaxVeryHard", 100);
}   // namespace f4m_142b54c00

// @f4 0x142b54c40
namespace f4m_142b54c40 {
// src: PC_PDB_2019 0x1429a6ea0: sHealthDataPrefixArmo1. One definition, two functions: its dynamic initializer 0x1429a6ea0 and its atexit
// destructor 0x142b54c40.
SettingT<GameSettingCollection> sHealthDataPrefixArmo1("sHealthDataPrefixArmo1", "Fine");
}   // namespace f4m_142b54c40

// @f4 0x142b54c80
namespace f4m_142b54c80 {
// src: PC_PDB_2019 0x1429a6f00: sHealthDataPrefixArmo2. One definition, two functions: its dynamic initializer 0x1429a6f00 and its atexit
// destructor 0x142b54c80.
SettingT<GameSettingCollection> sHealthDataPrefixArmo2("sHealthDataPrefixArmo2", "Very Fine");
}   // namespace f4m_142b54c80

// @f4 0x142b54cc0
namespace f4m_142b54cc0 {
// src: PC_PDB_2019 0x1429a6f60: sHealthDataPrefixArmo3. One definition, two functions: its dynamic initializer 0x1429a6f60 and its atexit
// destructor 0x142b54cc0.
SettingT<GameSettingCollection> sHealthDataPrefixArmo3("sHealthDataPrefixArmo3", "Extra Fine");
}   // namespace f4m_142b54cc0

// @f4 0x142b54d00
namespace f4m_142b54d00 {
// src: PC_PDB_2019 0x1429a6fc0: sHealthDataPrefixArmo4. One definition, two functions: its dynamic initializer 0x1429a6fc0 and its atexit
// destructor 0x142b54d00.
SettingT<GameSettingCollection> sHealthDataPrefixArmo4("sHealthDataPrefixArmo4", "Super Fine");
}   // namespace f4m_142b54d00

// @f4 0x142b54d40
namespace f4m_142b54d40 {
// src: PC_PDB_2019 0x1429a7020: sHealthDataPrefixArmo5. One definition, two functions: its dynamic initializer 0x1429a7020 and its atexit
// destructor 0x142b54d40.
SettingT<GameSettingCollection> sHealthDataPrefixArmo5("sHealthDataPrefixArmo5", "Super Duper Fine");
}   // namespace f4m_142b54d40

// @f4 0x142b54d80
namespace f4m_142b54d80 {
// src: PC_PDB_2019 0x1429a7080: sHealthDataPrefixArmo6. One definition, two functions: its dynamic initializer 0x1429a7080 and its atexit
// destructor 0x142b54d80.
SettingT<GameSettingCollection> sHealthDataPrefixArmo6("sHealthDataPrefixArmo6", "Ultra Fine");
}   // namespace f4m_142b54d80

// @f4 0x142b54dc0
namespace f4m_142b54dc0 {
// src: PC_PDB_2019 0x1429a70e0: sHealthDataPrefixWeap1. One definition, two functions: its dynamic initializer 0x1429a70e0 and its atexit
// destructor 0x142b54dc0.
SettingT<GameSettingCollection> sHealthDataPrefixWeap1("sHealthDataPrefixWeap1", "Fine");
}   // namespace f4m_142b54dc0

// @f4 0x142b54e00
namespace f4m_142b54e00 {
// src: PC_PDB_2019 0x1429a7140: sHealthDataPrefixWeap2. One definition, two functions: its dynamic initializer 0x1429a7140 and its atexit
// destructor 0x142b54e00.
SettingT<GameSettingCollection> sHealthDataPrefixWeap2("sHealthDataPrefixWeap2", "Very Fine");
}   // namespace f4m_142b54e00

// @f4 0x142b54e40
namespace f4m_142b54e40 {
// src: PC_PDB_2019 0x1429a71a0: sHealthDataPrefixWeap3. One definition, two functions: its dynamic initializer 0x1429a71a0 and its atexit
// destructor 0x142b54e40.
SettingT<GameSettingCollection> sHealthDataPrefixWeap3("sHealthDataPrefixWeap3", "Extra Fine");
}   // namespace f4m_142b54e40

// @f4 0x142b54e80
namespace f4m_142b54e80 {
// src: PC_PDB_2019 0x1429a7200: sHealthDataPrefixWeap4. One definition, two functions: its dynamic initializer 0x1429a7200 and its atexit
// destructor 0x142b54e80.
SettingT<GameSettingCollection> sHealthDataPrefixWeap4("sHealthDataPrefixWeap4", "Super Fine");
}   // namespace f4m_142b54e80

// @f4 0x142b54ec0
namespace f4m_142b54ec0 {
// src: PC_PDB_2019 0x1429a7260: sHealthDataPrefixWeap5. One definition, two functions: its dynamic initializer 0x1429a7260 and its atexit
// destructor 0x142b54ec0.
SettingT<GameSettingCollection> sHealthDataPrefixWeap5("sHealthDataPrefixWeap5", "Super Duper Fine");
}   // namespace f4m_142b54ec0

// @f4 0x142b54f00
namespace f4m_142b54f00 {
// src: PC_PDB_2019 0x1429a72c0: sHealthDataPrefixWeap6. One definition, two functions: its dynamic initializer 0x1429a72c0 and its atexit
// destructor 0x142b54f00.
SettingT<GameSettingCollection> sHealthDataPrefixWeap6("sHealthDataPrefixWeap6", "Ultra Fine");
}   // namespace f4m_142b54f00

// @f4 0x142b54f40
namespace f4m_142b54f40 {
// src: PC_PDB_2019 0x1429a7320: sLockLevelNameAverage. One definition, two functions: its dynamic initializer 0x1429a7320 and its atexit
// destructor 0x142b54f40.
SettingT<GameSettingCollection> sLockLevelNameAverage("sLockLevelNameAverage", "Average");
}   // namespace f4m_142b54f40

// @f4 0x142b54f80
namespace f4m_142b54f80 {
// src: PC_PDB_2019 0x1429a7380: sLockLevelNameBarred. One definition, two functions: its dynamic initializer 0x1429a7380 and its atexit
// destructor 0x142b54f80.
SettingT<GameSettingCollection> sLockLevelNameBarred("sLockLevelNameBarred", "Barred");
}   // namespace f4m_142b54f80

// @f4 0x142b54fc0
namespace f4m_142b54fc0 {
// src: PC_PDB_2019 0x1429a73e0: sLockLevelNameChained. One definition, two functions: its dynamic initializer 0x1429a73e0 and its atexit
// destructor 0x142b54fc0.
SettingT<GameSettingCollection> sLockLevelNameChained("sLockLevelNameChained", "Chained");
}   // namespace f4m_142b54fc0
