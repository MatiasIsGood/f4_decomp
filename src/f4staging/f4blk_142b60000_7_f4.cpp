// src/f4staging/f4blk_142b60000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b67ad0
namespace f4m_142b67ad0 {
// Destroys the global ConcreteFormFactory<TESObjectWEAP, 43>: clears the factory slot of form type 43 (0x2b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b67ad0 {
public:
    virtual ~FormFactoryBase_142b67ad0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectWEAP;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b67ad0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESObjectWEAP (form type 43).
extern ConcreteFormFactory<TESObjectWEAP, 43> DAT_1436e6320;

// Destroys the global factory at shutdown.
void FUN_142b67ad0()
{
    DAT_1436e6320.ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
}
}   // namespace f4m_142b67ad0

// @f4 0x142b67dd0
namespace f4m_142b67dd0 {
// Destroys the global ConcreteFormFactory<TESSoulGem, 54>: clears the factory slot of form type 54 (0x36), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b67dd0 {
public:
    virtual ~FormFactoryBase_142b67dd0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESSoulGem;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b67dd0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESSoulGem (form type 54).
extern ConcreteFormFactory<TESSoulGem, 54> DAT_1436e79c0;

// Destroys the global factory at shutdown.
void FUN_142b67dd0()
{
    DAT_1436e79c0.ConcreteFormFactory<TESSoulGem, 54>::~ConcreteFormFactory();
}
}   // namespace f4m_142b67dd0

// @f4 0x142b67f90
namespace f4m_142b67f90 {
// src: PC_PDB_2019 0x1429ca9b0: fLevelScalingMult. One definition, two functions: its dynamic initializer 0x1429ca9b0 and its atexit
// destructor 0x142b67f90.
SettingT<GameSettingCollection> fLevelScalingMult("fLevelScalingMult", 0.6f);
}   // namespace f4m_142b67f90

// @f4 0x142b67fd0
namespace f4m_142b67fd0 {
// Destroys the global ConcreteFormFactory<BGSEncounterZone, 106>: clears the factory slot of form type 106 (0x6a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b67fd0 {
public:
    virtual ~FormFactoryBase_142b67fd0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSEncounterZone;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b67fd0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSEncounterZone (form type 106).
extern ConcreteFormFactory<BGSEncounterZone, 106> DAT_1436e89a8;

// Destroys the global factory at shutdown.
void FUN_142b67fd0()
{
    DAT_1436e89a8.ConcreteFormFactory<BGSEncounterZone, 106>::~ConcreteFormFactory();
}
}   // namespace f4m_142b67fd0
