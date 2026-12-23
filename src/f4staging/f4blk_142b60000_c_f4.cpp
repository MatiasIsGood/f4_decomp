// src/f4staging/f4blk_142b60000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b6c0c0
namespace f4m_142b6c0c0 {
// Destroys the global ConcreteFormFactory<BGSTextureSet, 9>: clears the factory slot of form type 9 (0x9), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6c0c0 {
public:
    virtual ~FormFactoryBase_142b6c0c0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSTextureSet;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6c0c0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSTextureSet (form type 9).
extern ConcreteFormFactory<BGSTextureSet, 9> DAT_1436f0528;

// Destroys the global factory at shutdown.
void FUN_142b6c0c0()
{
    DAT_1436f0528.ConcreteFormFactory<BGSTextureSet, 9>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6c0c0

// @f4 0x142b6c2b0
namespace f4m_142b6c2b0 {
// src: PC_PDB_2019 0x1429d0fe0: bTestLeftSideCameras. One definition, two functions: its dynamic initializer 0x1429d0fe0 and its atexit
// destructor 0x142b6c2b0.
SettingT<INISettingCollection> bTestLeftSideCameras("bTestLeftSideCameras:Camera", false);
}   // namespace f4m_142b6c2b0

// @f4 0x142b6c390
namespace f4m_142b6c390 {
// Destroys the global ConcreteFormFactory<TESGlobal, 11>: clears the factory slot of form type 11 (0xb), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6c390 {
public:
    virtual ~FormFactoryBase_142b6c390() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESGlobal;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6c390 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESGlobal (form type 11).
extern ConcreteFormFactory<TESGlobal, 11> DAT_1436f0a10;

// Destroys the global factory at shutdown.
void FUN_142b6c390()
{
    DAT_1436f0a10.ConcreteFormFactory<TESGlobal, 11>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6c390

// @f4 0x142b6c450
namespace f4m_142b6c450 {
// Destroys the global ConcreteFormFactory<TESLoadScreen, 84>: clears the factory slot of form type 84 (0x54), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6c450 {
public:
    virtual ~FormFactoryBase_142b6c450() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESLoadScreen;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6c450 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESLoadScreen (form type 84).
extern ConcreteFormFactory<TESLoadScreen, 84> DAT_1436f0af0;

// Destroys the global factory at shutdown.
void FUN_142b6c450()
{
    DAT_1436f0af0.ConcreteFormFactory<TESLoadScreen, 84>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6c450

// @f4 0x142b6c580
namespace f4m_142b6c580 {
// src: PC_PDB_2019 0x1429d16a0: fQuestScriptDelayTime. One definition, two functions: its dynamic initializer 0x1429d16a0 and its atexit
// destructor 0x142b6c580.
SettingT<INISettingCollection> fQuestScriptDelayTime("fQuestScriptDelayTime:MAIN", 5.0f);
}   // namespace f4m_142b6c580

// @f4 0x142b6c5c0
namespace f4m_142b6c5c0 {
// Destroys the global ConcreteFormFactory<Script, 22>: clears the factory slot of form type 22 (0x16), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6c5c0 {
public:
    virtual ~FormFactoryBase_142b6c5c0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class Script;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6c5c0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for Script (form type 22).
extern ConcreteFormFactory<Script, 22> DAT_1436f0c40;

// Destroys the global factory at shutdown.
void FUN_142b6c5c0()
{
    DAT_1436f0c40.ConcreteFormFactory<Script, 22>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6c5c0

// @f4 0x142b6cc60
namespace f4m_142b6cc60 {
// src: PC_PDB_2019 0x1429d2470: fShoutRumbleBigMotorDurationV1. One definition, two functions: its dynamic initializer 0x1429d2470 and its atexit
// destructor 0x142b6cc60.
SettingT<GameSettingCollection> fShoutRumbleBigMotorDurationV1("fShoutRumbleBigMotorDurationV1", 0.0f);
}   // namespace f4m_142b6cc60

// @f4 0x142b6cca0
namespace f4m_142b6cca0 {
// src: PC_PDB_2019 0x1429d24e0: fShoutRumbleBigMotorDurationV2. One definition, two functions: its dynamic initializer 0x1429d24e0 and its atexit
// destructor 0x142b6cca0.
SettingT<GameSettingCollection> fShoutRumbleBigMotorDurationV2("fShoutRumbleBigMotorDurationV2", 0.0f);
}   // namespace f4m_142b6cca0

// @f4 0x142b6cce0
namespace f4m_142b6cce0 {
// src: PC_PDB_2019 0x1429d2550: fShoutRumbleBigMotorDurationV3. One definition, two functions: its dynamic initializer 0x1429d2550 and its atexit
// destructor 0x142b6cce0.
SettingT<GameSettingCollection> fShoutRumbleBigMotorDurationV3("fShoutRumbleBigMotorDurationV3", 0.0f);
}   // namespace f4m_142b6cce0

// @f4 0x142b6cd20
namespace f4m_142b6cd20 {
// src: PC_PDB_2019 0x1429d25c0: fShoutRumbleBigMotorFrequencyV1. One definition, two functions: its dynamic initializer 0x1429d25c0 and its atexit
// destructor 0x142b6cd20.
SettingT<GameSettingCollection> fShoutRumbleBigMotorFrequencyV1("fShoutRumbleBigMotorFrequencyV1", 0.0f);
}   // namespace f4m_142b6cd20

// @f4 0x142b6cd60
namespace f4m_142b6cd60 {
// src: PC_PDB_2019 0x1429d2630: fShoutRumbleBigMotorFrequencyV2. One definition, two functions: its dynamic initializer 0x1429d2630 and its atexit
// destructor 0x142b6cd60.
SettingT<GameSettingCollection> fShoutRumbleBigMotorFrequencyV2("fShoutRumbleBigMotorFrequencyV2", 0.0f);
}   // namespace f4m_142b6cd60

// @f4 0x142b6cda0
namespace f4m_142b6cda0 {
// src: PC_PDB_2019 0x1429d26a0: fShoutRumbleBigMotorFrequencyV3. One definition, two functions: its dynamic initializer 0x1429d26a0 and its atexit
// destructor 0x142b6cda0.
SettingT<GameSettingCollection> fShoutRumbleBigMotorFrequencyV3("fShoutRumbleBigMotorFrequencyV3", 0.0f);
}   // namespace f4m_142b6cda0

// @f4 0x142b6cde0
namespace f4m_142b6cde0 {
// src: PC_PDB_2019 0x1429d2710: fShoutRumbleSmallMotorDurationV1. One definition, two functions: its dynamic initializer 0x1429d2710 and its atexit
// destructor 0x142b6cde0.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorDurationV1("fShoutRumbleSmallMotorDurationV1", 0.0f);
}   // namespace f4m_142b6cde0

// @f4 0x142b6ce20
namespace f4m_142b6ce20 {
// src: PC_PDB_2019 0x1429d2780: fShoutRumbleSmallMotorDurationV2. One definition, two functions: its dynamic initializer 0x1429d2780 and its atexit
// destructor 0x142b6ce20.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorDurationV2("fShoutRumbleSmallMotorDurationV2", 0.0f);
}   // namespace f4m_142b6ce20

// @f4 0x142b6ce60
namespace f4m_142b6ce60 {
// src: PC_PDB_2019 0x1429d27f0: fShoutRumbleSmallMotorDurationV3. One definition, two functions: its dynamic initializer 0x1429d27f0 and its atexit
// destructor 0x142b6ce60.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorDurationV3("fShoutRumbleSmallMotorDurationV3", 0.0f);
}   // namespace f4m_142b6ce60

// @f4 0x142b6cea0
namespace f4m_142b6cea0 {
// src: PC_PDB_2019 0x1429d2860: fShoutRumbleSmallMotorFrequencyV1. One definition, two functions: its dynamic initializer 0x1429d2860 and its atexit
// destructor 0x142b6cea0.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorFrequencyV1("fShoutRumbleSmallMotorFrequencyV1", 0.0f);
}   // namespace f4m_142b6cea0

// @f4 0x142b6cee0
namespace f4m_142b6cee0 {
// src: PC_PDB_2019 0x1429d28d0: fShoutRumbleSmallMotorFrequencyV2. One definition, two functions: its dynamic initializer 0x1429d28d0 and its atexit
// destructor 0x142b6cee0.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorFrequencyV2("fShoutRumbleSmallMotorFrequencyV2", 0.0f);
}   // namespace f4m_142b6cee0

// @f4 0x142b6cf20
namespace f4m_142b6cf20 {
// src: PC_PDB_2019 0x1429d2940: fShoutRumbleSmallMotorFrequencyV3. One definition, two functions: its dynamic initializer 0x1429d2940 and its atexit
// destructor 0x142b6cf20.
SettingT<GameSettingCollection> fShoutRumbleSmallMotorFrequencyV3("fShoutRumbleSmallMotorFrequencyV3", 0.0f);
}   // namespace f4m_142b6cf20

// @f4 0x142b6cf60
namespace f4m_142b6cf60 {
// Destroys the global ConcreteFormFactory<TESShout, 123>: clears the factory slot of form type 123 (0x7b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6cf60 {
public:
    virtual ~FormFactoryBase_142b6cf60() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESShout;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6cf60 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESShout (form type 123).
extern ConcreteFormFactory<TESShout, 123> DAT_1437114c0;

// Destroys the global factory at shutdown.
void FUN_142b6cf60()
{
    DAT_1437114c0.ConcreteFormFactory<TESShout, 123>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6cf60

// @f4 0x142b6cfb0
namespace f4m_142b6cfb0 {
// Destroys the global ConcreteFormFactory<TESSound, 18>: clears the factory slot of form type 18 (0x12), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6cfb0 {
public:
    virtual ~FormFactoryBase_142b6cfb0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESSound;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6cfb0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESSound (form type 18).
extern ConcreteFormFactory<TESSound, 18> DAT_143711560;

// Destroys the global factory at shutdown.
void FUN_142b6cfb0()
{
    DAT_143711560.ConcreteFormFactory<TESSound, 18>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6cfb0

// @f4 0x142b6cfe0
namespace f4m_142b6cfe0 {
// Destroys the global ConcreteFormFactory<TESWordOfPower, 122>: clears the factory slot of form type 122 (0x7a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6cfe0 {
public:
    virtual ~FormFactoryBase_142b6cfe0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESWordOfPower;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6cfe0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESWordOfPower (form type 122).
extern ConcreteFormFactory<TESWordOfPower, 122> DAT_143711620;

// Destroys the global factory at shutdown.
void FUN_142b6cfe0()
{
    DAT_143711620.ConcreteFormFactory<TESWordOfPower, 122>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6cfe0
