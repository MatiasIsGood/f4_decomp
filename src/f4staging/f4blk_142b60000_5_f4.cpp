// src/f4staging/f4blk_142b60000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b65010
namespace f4m_142b65010 {
// Destroys the global ConcreteFormFactory<TESObjectBOOK, 30>: clears the factory slot of form type 30 (0x1e), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b65010 {
public:
    virtual ~FormFactoryBase_142b65010() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectBOOK;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b65010 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESObjectBOOK (form type 30).
extern ConcreteFormFactory<TESObjectBOOK, 30> DAT_1436e4740;

// Destroys the global factory at shutdown.
void FUN_142b65010()
{
    DAT_1436e4740.ConcreteFormFactory<TESObjectBOOK, 30>::~ConcreteFormFactory();
}
}   // namespace f4m_142b65010

// @f4 0x142b65120
namespace f4m_142b65120 {
// Destroys the global ConcreteFormFactory<TESObjectCONT, 31>: clears the factory slot of form type 31 (0x1f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b65120 {
public:
    virtual ~FormFactoryBase_142b65120() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectCONT;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b65120 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESObjectCONT (form type 31).
extern ConcreteFormFactory<TESObjectCONT, 31> DAT_1436e4870;

// Destroys the global factory at shutdown.
void FUN_142b65120()
{
    DAT_1436e4870.ConcreteFormFactory<TESObjectCONT, 31>::~ConcreteFormFactory();
}
}   // namespace f4m_142b65120

// @f4 0x142b65360
namespace f4m_142b65360 {
// src: PC_PDB_2019 0x1429c5fc0: fAutoDoorActivateDistance. One definition, two functions: its dynamic initializer 0x1429c5fc0 and its atexit
// destructor 0x142b65360.
SettingT<GameSettingCollection> fAutoDoorActivateDistance("fAutoDoorActivateDistance", 350.0f);
}   // namespace f4m_142b65360

// @f4 0x142b653a0
namespace f4m_142b653a0 {
// src: PC_PDB_2019 0x1429c6030: fAutoDoorDisplayDistance. One definition, two functions: its dynamic initializer 0x1429c6030 and its atexit
// destructor 0x142b653a0.
SettingT<GameSettingCollection> fAutoDoorDisplayDistance("fAutoDoorDisplayDistance", 700.0f);
}   // namespace f4m_142b653a0

// @f4 0x142b653e0
namespace f4m_142b653e0 {
// src: PC_PDB_2019 0x1429c60a0: fAutoDoorFadeSecs. One definition, two functions: its dynamic initializer 0x1429c60a0 and its atexit
// destructor 0x142b653e0.
SettingT<INISettingCollection> fAutoDoorFadeSecs("fAutoDoorFadeSecs:General", 0.5f);
}   // namespace f4m_142b653e0

// @f4 0x142b65420
namespace f4m_142b65420 {
// src: PC_PDB_2019 0x1429c6170: fNormalDoorFadeSecs. One definition, two functions: its dynamic initializer 0x1429c6170 and its atexit
// destructor 0x142b65420.
SettingT<INISettingCollection> fNormalDoorFadeSecs("fNormalDoorFadeSecs:General", 0.4f);
}   // namespace f4m_142b65420

// @f4 0x142b654a0
namespace f4m_142b654a0 {
// src: PC_PDB_2019 0x1429c6250: fRandomDoorDistance. One definition, two functions: its dynamic initializer 0x1429c6250 and its atexit
// destructor 0x142b654a0.
SettingT<GameSettingCollection> fRandomDoorDistance("fRandomDoorDistance", 150.0f);
}   // namespace f4m_142b654a0

// @f4 0x142b654e0
namespace f4m_142b654e0 {
// Destroys the global ConcreteFormFactory<TESObjectDOOR, 32>: clears the factory slot of form type 32 (0x20), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b654e0 {
public:
    virtual ~FormFactoryBase_142b654e0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectDOOR;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b654e0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESObjectDOOR (form type 32).
extern ConcreteFormFactory<TESObjectDOOR, 32> DAT_1436e4a80;

// Destroys the global factory at shutdown.
void FUN_142b654e0()
{
    DAT_1436e4a80.ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory();
}
}   // namespace f4m_142b654e0

// @f4 0x142b65510
namespace f4m_142b65510 {
// src: PC_PDB_2019 0x1429c6330: sRandomDoorTeleportFailureMessage. One definition, two functions: its dynamic initializer 0x1429c6330 and its atexit
// destructor 0x142b65510.
SettingT<GameSettingCollection> sRandomDoorTeleportFailureMessage("sRandomDoorTeleportFailureMessage", "This door leads nowhere.");
}   // namespace f4m_142b65510

// @f4 0x142b65580
namespace f4m_142b65580 {
// Destroys the global ConcreteFormFactory<TESObjectMISC, 35>: clears the factory slot of form type 35 (0x23), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b65580 {
public:
    virtual ~FormFactoryBase_142b65580() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectMISC;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b65580 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESObjectMISC (form type 35).
extern ConcreteFormFactory<TESObjectMISC, 35> DAT_1436e5278;

// Destroys the global factory at shutdown.
void FUN_142b65580()
{
    DAT_1436e5278.ConcreteFormFactory<TESObjectMISC, 35>::~ConcreteFormFactory();
}
}   // namespace f4m_142b65580

// @f4 0x142b655d0
namespace f4m_142b655d0 {
// Destroys the global ConcreteFormFactory<TESObjectSTAT, 36>: clears the factory slot of form type 36 (0x24), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b655d0 {
public:
    virtual ~FormFactoryBase_142b655d0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectSTAT;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b655d0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESObjectSTAT (form type 36).
extern ConcreteFormFactory<TESObjectSTAT, 36> DAT_1436e5360;

// Destroys the global factory at shutdown.
void FUN_142b655d0()
{
    DAT_1436e5360.ConcreteFormFactory<TESObjectSTAT, 36>::~ConcreteFormFactory();
}
}   // namespace f4m_142b655d0

// @f4 0x142b65620
namespace f4m_142b65620 {
// Destroys the global ConcreteFormFactory<TESObjectTREE, 40>: clears the factory slot of form type 40 (0x28), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b65620 {
public:
    virtual ~FormFactoryBase_142b65620() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectTREE;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b65620 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESObjectTREE (form type 40).
extern ConcreteFormFactory<TESObjectTREE, 40> DAT_1436e5410;

// Destroys the global factory at shutdown.
void FUN_142b65620()
{
    DAT_1436e5410.ConcreteFormFactory<TESObjectTREE, 40>::~ConcreteFormFactory();
}
}   // namespace f4m_142b65620

// @f4 0x142b65750
namespace f4m_142b65750 {
// src: PC_PDB_2019 0x1429c6830: bAimSights. One definition, two functions: its dynamic initializer 0x1429c6830 and its atexit
// destructor 0x142b65750.
SettingT<INISettingCollection> bAimSights("bAimSights:Combat", false);
}   // namespace f4m_142b65750

// @f4 0x142b65790
namespace f4m_142b65790 {
// src: PC_PDB_2019 0x1429c6890: bForceNPCsUseAmmo. One definition, two functions: its dynamic initializer 0x1429c6890 and its atexit
// destructor 0x142b65790.
SettingT<INISettingCollection> bForceNPCsUseAmmo("bForceNPCsUseAmmo:Combat", false);
}   // namespace f4m_142b65790

// @f4 0x142b657d0
namespace f4m_142b657d0 {
// src: PC_PDB_2019 0x1429c68f0: bLaserSights. One definition, two functions: its dynamic initializer 0x1429c68f0 and its atexit
// destructor 0x142b657d0.
SettingT<INISettingCollection> bLaserSights("bLaserSights:Combat", false);
}   // namespace f4m_142b657d0

// @f4 0x142b65810
namespace f4m_142b65810 {
// src: PC_PDB_2019 0x1429c6950: f1PArrowTiltUpAngle. One definition, two functions: its dynamic initializer 0x1429c6950 and its atexit
// destructor 0x142b65810.
SettingT<INISettingCollection> f1PArrowTiltUpAngle("f1PArrowTiltUpAngle:Combat", 2.0f);
}   // namespace f4m_142b65810

// @f4 0x142b65890
namespace f4m_142b65890 {
// src: PC_PDB_2019 0x1429c6a50: fCombatSneak1HAxeMult. One definition, two functions: its dynamic initializer 0x1429c6a50 and its atexit
// destructor 0x142b65890.
SettingT<GameSettingCollection> fCombatSneak1HAxeMult("fCombatSneak1HAxeMult", 2.0f);
}   // namespace f4m_142b65890

// @f4 0x142b658d0
namespace f4m_142b658d0 {
// src: PC_PDB_2019 0x1429c6ac0: fCombatSneak1HDaggerMult. One definition, two functions: its dynamic initializer 0x1429c6ac0 and its atexit
// destructor 0x142b658d0.
SettingT<GameSettingCollection> fCombatSneak1HDaggerMult("fCombatSneak1HDaggerMult", 2.0f);
}   // namespace f4m_142b658d0

// @f4 0x142b65910
namespace f4m_142b65910 {
// src: PC_PDB_2019 0x1429c6b30: fCombatSneak1HMaceMult. One definition, two functions: its dynamic initializer 0x1429c6b30 and its atexit
// destructor 0x142b65910.
SettingT<GameSettingCollection> fCombatSneak1HMaceMult("fCombatSneak1HMaceMult", 2.0f);
}   // namespace f4m_142b65910

// @f4 0x142b65950
namespace f4m_142b65950 {
// src: PC_PDB_2019 0x1429c6ba0: fCombatSneak1HSwordMult. One definition, two functions: its dynamic initializer 0x1429c6ba0 and its atexit
// destructor 0x142b65950.
SettingT<GameSettingCollection> fCombatSneak1HSwordMult("fCombatSneak1HSwordMult", 2.0f);
}   // namespace f4m_142b65950

// @f4 0x142b65990
namespace f4m_142b65990 {
// src: PC_PDB_2019 0x1429c6c10: fCombatSneak2HAxeMult. One definition, two functions: its dynamic initializer 0x1429c6c10 and its atexit
// destructor 0x142b65990.
SettingT<GameSettingCollection> fCombatSneak2HAxeMult("fCombatSneak2HAxeMult", 1.0f);
}   // namespace f4m_142b65990

// @f4 0x142b659d0
namespace f4m_142b659d0 {
// src: PC_PDB_2019 0x1429c6c80: fCombatSneak2HSwordMult. One definition, two functions: its dynamic initializer 0x1429c6c80 and its atexit
// destructor 0x142b659d0.
SettingT<GameSettingCollection> fCombatSneak2HSwordMult("fCombatSneak2HSwordMult", 1.0f);
}   // namespace f4m_142b659d0

// @f4 0x142b65a10
namespace f4m_142b65a10 {
// src: PC_PDB_2019 0x1429c6cf0: fCombatSneakBowMult. One definition, two functions: its dynamic initializer 0x1429c6cf0 and its atexit
// destructor 0x142b65a10.
SettingT<GameSettingCollection> fCombatSneakBowMult("fCombatSneakBowMult", 2.0f);
}   // namespace f4m_142b65a10

// @f4 0x142b65a50
namespace f4m_142b65a50 {
// src: PC_PDB_2019 0x1429c6d60: fCombatSneakGrenadeMult. One definition, two functions: its dynamic initializer 0x1429c6d60 and its atexit
// destructor 0x142b65a50.
SettingT<GameSettingCollection> fCombatSneakGrenadeMult("fCombatSneakGrenadeMult", 2.0f);
}   // namespace f4m_142b65a50

// @f4 0x142b65a90
namespace f4m_142b65a90 {
// src: PC_PDB_2019 0x1429c6dd0: fCombatSneakGunMult. One definition, two functions: its dynamic initializer 0x1429c6dd0 and its atexit
// destructor 0x142b65a90.
SettingT<GameSettingCollection> fCombatSneakGunMult("fCombatSneakGunMult", 2.0f);
}   // namespace f4m_142b65a90

// @f4 0x142b65ad0
namespace f4m_142b65ad0 {
// src: PC_PDB_2019 0x1429c6e40: fCombatSneakHandMult. One definition, two functions: its dynamic initializer 0x1429c6e40 and its atexit
// destructor 0x142b65ad0.
SettingT<GameSettingCollection> fCombatSneakHandMult("fCombatSneakHandMult", 1.0f);
}   // namespace f4m_142b65ad0

// @f4 0x142b65b10
namespace f4m_142b65b10 {
// src: PC_PDB_2019 0x1429c6eb0: fCombatSneakMineMult. One definition, two functions: its dynamic initializer 0x1429c6eb0 and its atexit
// destructor 0x142b65b10.
SettingT<GameSettingCollection> fCombatSneakMineMult("fCombatSneakMineMult", 2.0f);
}   // namespace f4m_142b65b10
