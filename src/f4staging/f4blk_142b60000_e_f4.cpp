// src/f4staging/f4blk_142b60000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b6e120
namespace f4m_142b6e120 {
// Destroys the global ConcreteFormFactory<BGSVoiceType, 101>: clears the factory slot of form type 101 (0x65), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6e120 {
public:
    virtual ~FormFactoryBase_142b6e120() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSVoiceType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6e120 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSVoiceType (form type 101).
extern ConcreteFormFactory<BGSVoiceType, 101> DAT_143714cf8;

// Destroys the global factory at shutdown.
void FUN_142b6e120()
{
    DAT_143714cf8.ConcreteFormFactory<BGSVoiceType, 101>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6e120

// @f4 0x142b6e220
namespace f4m_142b6e220 {
// Destroys the global ConcreteFormFactory<TESClass, 13>: clears the factory slot of form type 13 (0xd), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6e220 {
public:
    virtual ~FormFactoryBase_142b6e220() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESClass;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6e220 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESClass (form type 13).
extern ConcreteFormFactory<TESClass, 13> DAT_143714e18;

// Destroys the global factory at shutdown.
void FUN_142b6e220()
{
    DAT_143714e18.ConcreteFormFactory<TESClass, 13>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6e220

// @f4 0x142b6e250
namespace f4m_142b6e250 {
// Destroys the global ConcreteFormFactory<TESEyes, 16>: clears the factory slot of form type 16 (0x10), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6e250 {
public:
    virtual ~FormFactoryBase_142b6e250() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESEyes;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6e250 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESEyes (form type 16).
extern ConcreteFormFactory<TESEyes, 16> DAT_143714ee0;

// Destroys the global factory at shutdown.
void FUN_142b6e250()
{
    DAT_143714ee0.ConcreteFormFactory<TESEyes, 16>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6e250

// @f4 0x142b6e310
namespace f4m_142b6e310 {
// src: PC_PDB_2019 0x1429d5b00: iDaysToRespawnVendor. One definition, two functions: its dynamic initializer 0x1429d5b00 and its atexit
// destructor 0x142b6e310.
SettingT<GameSettingCollection> iDaysToRespawnVendor("iDaysToRespawnVendor", 1);
}   // namespace f4m_142b6e310

// @f4 0x142b6e350
namespace f4m_142b6e350 {
// Destroys the global ConcreteFormFactory<TESFaction, 14>: clears the factory slot of form type 14 (0xe), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6e350 {
public:
    virtual ~FormFactoryBase_142b6e350() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESFaction;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6e350 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESFaction (form type 14).
extern ConcreteFormFactory<TESFaction, 14> DAT_143714fb8;

// Destroys the global factory at shutdown.
void FUN_142b6e350()
{
    DAT_143714fb8.ConcreteFormFactory<TESFaction, 14>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6e350

// @f4 0x142b6e390
namespace f4m_142b6e390 {
// Destroys the global ConcreteFormFactory<TESIdleForm, 81>: clears the factory slot of form type 81 (0x51), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6e390 {
public:
    virtual ~FormFactoryBase_142b6e390() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESIdleForm;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6e390 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESIdleForm (form type 81).
extern ConcreteFormFactory<TESIdleForm, 81> DAT_143715080;

// Destroys the global factory at shutdown.
void FUN_142b6e390()
{
    DAT_143715080.ConcreteFormFactory<TESIdleForm, 81>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6e390

// @f4 0x142b6e700
namespace f4m_142b6e700 {
// src: PC_PDB_2019 0x1429d6400: bDisableGearedUp. One definition, two functions: its dynamic initializer 0x1429d6400 and its atexit
// destructor 0x142b6e700.
SettingT<INISettingCollection> bDisableGearedUp("bDisableGearedUp:General", true);
}   // namespace f4m_142b6e700

// @f4 0x142b6e740
namespace f4m_142b6e740 {
// src: PC_PDB_2019 0x1429d6460: bWarnWhenReplacingInvalidHeadParts. One definition, two functions: its dynamic initializer 0x1429d6460 and its atexit
// destructor 0x142b6e740.
SettingT<INISettingCollection> bWarnWhenReplacingInvalidHeadParts("bWarnWhenReplacingInvalidHeadParts:General", false);
}   // namespace f4m_142b6e740

// @f4 0x142b6e790
namespace f4m_142b6e790 {
// src: PC_PDB_2019 0x1429d64f0: fAttributeClassPrimaryBonus. One definition, two functions: its dynamic initializer 0x1429d64f0 and its atexit
// destructor 0x142b6e790.
SettingT<GameSettingCollection> fAttributeClassPrimaryBonus("fAttributeClassPrimaryBonus", 5.0f);
}   // namespace f4m_142b6e790

// @f4 0x142b6e7d0
namespace f4m_142b6e7d0 {
// src: PC_PDB_2019 0x1429d6560: fAttributeClassSecondaryBonus. One definition, two functions: its dynamic initializer 0x1429d6560 and its atexit
// destructor 0x142b6e7d0.
SettingT<GameSettingCollection> fAttributeClassSecondaryBonus("fAttributeClassSecondaryBonus", 5.0f);
}   // namespace f4m_142b6e7d0

// @f4 0x142b6e810
namespace f4m_142b6e810 {
// src: PC_PDB_2019 0x1429d65f0: fDefaultNPCWeightMax. One definition, two functions: its dynamic initializer 0x1429d65f0 and its atexit
// destructor 0x142b6e810.
SettingT<INISettingCollection> fDefaultNPCWeightMax("fDefaultNPCWeightMax:General", 25.0f);
}   // namespace f4m_142b6e810

// @f4 0x142b6e850
namespace f4m_142b6e850 {
// src: PC_PDB_2019 0x1429d6660: fDefaultNPCWeightMin. One definition, two functions: its dynamic initializer 0x1429d6660 and its atexit
// destructor 0x142b6e850.
SettingT<INISettingCollection> fDefaultNPCWeightMin("fDefaultNPCWeightMin:General", 25.0f);
}   // namespace f4m_142b6e850

// @f4 0x142b6e890
namespace f4m_142b6e890 {
// src: PC_PDB_2019 0x1429d6750: iAVDAutoCalcSkillMax. One definition, two functions: its dynamic initializer 0x1429d6750 and its atexit
// destructor 0x142b6e890.
SettingT<GameSettingCollection> iAVDAutoCalcSkillMax("iAVDAutoCalcSkillMax", 100);
}   // namespace f4m_142b6e890

// @f4 0x142b6e8d0
namespace f4m_142b6e8d0 {
// src: PC_PDB_2019 0x1429d67b0: iAVDSkillStart. One definition, two functions: its dynamic initializer 0x1429d67b0 and its atexit
// destructor 0x142b6e8d0.
SettingT<GameSettingCollection> iAVDSkillStart("iAVDSkillStart", 15);
}   // namespace f4m_142b6e8d0

// @f4 0x142b6e910
namespace f4m_142b6e910 {
// src: PC_PDB_2019 0x1429d6810: iAVDSkillsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6810 and its atexit
// destructor 0x142b6e910.
SettingT<GameSettingCollection> iAVDSkillsLevelUp("iAVDSkillsLevelUp", 10);
}   // namespace f4m_142b6e910

// @f4 0x142b6e950
namespace f4m_142b6e950 {
// src: PC_PDB_2019 0x1429d6870: iAVDhmsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6870 and its atexit
// destructor 0x142b6e950.
SettingT<GameSettingCollection> iAVDhmsLevelUp("iAVDhmsLevelUp", 10);
}   // namespace f4m_142b6e950

// @f4 0x142b6e990
namespace f4m_142b6e990 {
// src: PC_PDB_2019 0x1429d68d0: iBrowMorphCount. One definition, two functions: its dynamic initializer 0x1429d68d0 and its atexit
// destructor 0x142b6e990.
SettingT<GameSettingCollection> iBrowMorphCount("iBrowMorphCount", 10);
}   // namespace f4m_142b6e990

// @f4 0x142b6e9d0
namespace f4m_142b6e9d0 {
// src: PC_PDB_2019 0x1429d6930: iEyeMorphCount. One definition, two functions: its dynamic initializer 0x1429d6930 and its atexit
// destructor 0x142b6e9d0.
SettingT<GameSettingCollection> iEyeMorphCount("iEyeMorphCount", 10);
}   // namespace f4m_142b6e9d0

// @f4 0x142b6ea10
namespace f4m_142b6ea10 {
// src: PC_PDB_2019 0x1429d6990: iLipMorphCount. One definition, two functions: its dynamic initializer 0x1429d6990 and its atexit
// destructor 0x142b6ea10.
SettingT<GameSettingCollection> iLipMorphCount("iLipMorphCount", 10);
}   // namespace f4m_142b6ea10

// @f4 0x142b6ea50
namespace f4m_142b6ea50 {
// src: PC_PDB_2019 0x1429d69f0: iNoseMorphCount. One definition, two functions: its dynamic initializer 0x1429d69f0 and its atexit
// destructor 0x142b6ea50.
SettingT<GameSettingCollection> iNoseMorphCount("iNoseMorphCount", 10);
}   // namespace f4m_142b6ea50

// @f4 0x142b6ea90
namespace f4m_142b6ea90 {
// Destroys the global ConcreteFormFactory<TESNPC, 45>: clears the factory slot of form type 45 (0x2d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6ea90 {
public:
    virtual ~FormFactoryBase_142b6ea90() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESNPC;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6ea90 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESNPC (form type 45).
extern ConcreteFormFactory<TESNPC, 45> DAT_143715488;

// Destroys the global factory at shutdown.
void FUN_142b6ea90()
{
    DAT_143715488.ConcreteFormFactory<TESNPC, 45>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6ea90
