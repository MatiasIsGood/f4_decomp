// src/f4staging/f4blk_142b60000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b63360
namespace f4m_142b63360 {
// Destroys the global ConcreteFormFactory<BGSOutfit, 128>: clears the factory slot of form type 128 (0x80), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b63360 {
public:
    virtual ~FormFactoryBase_142b63360() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSOutfit;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b63360 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSOutfit (form type 128).
extern ConcreteFormFactory<BGSOutfit, 128> DAT_1436e2258;

// Destroys the global factory at shutdown.
void FUN_142b63360()
{
    DAT_1436e2258.ConcreteFormFactory<BGSOutfit, 128>::~ConcreteFormFactory();
}
}   // namespace f4m_142b63360

// @f4 0x142b633d0
namespace f4m_142b633d0 {
// Destroys the global ConcreteFormFactory<BGSPackIn, 139>: clears the factory slot of form type 139 (0x8b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b633d0 {
public:
    virtual ~FormFactoryBase_142b633d0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSPackIn;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b633d0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSPackIn (form type 139).
extern ConcreteFormFactory<BGSPackIn, 139> DAT_1436e2320;

// Destroys the global factory at shutdown.
void FUN_142b633d0()
{
    DAT_1436e2320.ConcreteFormFactory<BGSPackIn, 139>::~ConcreteFormFactory();
}
}   // namespace f4m_142b633d0

// @f4 0x142b634a0
namespace f4m_142b634a0 {
// src: PC_PDB_2019 0x1429c2370: fArrowWobbleAmplitude. One definition, two functions: its dynamic initializer 0x1429c2370 and its atexit
// destructor 0x142b634a0.
SettingT<GameSettingCollection> fArrowWobbleAmplitude("fArrowWobbleAmplitude", 0.1f);
}   // namespace f4m_142b634a0

// @f4 0x142b634e0
namespace f4m_142b634e0 {
// src: PC_PDB_2019 0x1429c23e0: fArrowWobbleCurve. One definition, two functions: its dynamic initializer 0x1429c23e0 and its atexit
// destructor 0x142b634e0.
SettingT<GameSettingCollection> fArrowWobbleCurve("fArrowWobbleCurve", 1.0f);
}   // namespace f4m_142b634e0

// @f4 0x142b63520
namespace f4m_142b63520 {
// src: PC_PDB_2019 0x1429c2450: fArrowWobbleDuration. One definition, two functions: its dynamic initializer 0x1429c2450 and its atexit
// destructor 0x142b63520.
SettingT<GameSettingCollection> fArrowWobbleDuration("fArrowWobbleDuration", 1.0f);
}   // namespace f4m_142b63520

// @f4 0x142b63560
namespace f4m_142b63560 {
// src: PC_PDB_2019 0x1429c24c0: fArrowWobblePeriod. One definition, two functions: its dynamic initializer 0x1429c24c0 and its atexit
// destructor 0x142b63560.
SettingT<GameSettingCollection> fArrowWobblePeriod("fArrowWobblePeriod", 0.05f);
}   // namespace f4m_142b63560

// @f4 0x142b635a0
namespace f4m_142b635a0 {
// src: PC_PDB_2019 0x1429c2550: fDefaultRelaunchInterval. One definition, two functions: its dynamic initializer 0x1429c2550 and its atexit
// destructor 0x142b635a0.
SettingT<GameSettingCollection> fDefaultRelaunchInterval("fDefaultRelaunchInterval", 0.25f);
}   // namespace f4m_142b635a0

// @f4 0x142b635e0
namespace f4m_142b635e0 {
// Destroys the global ConcreteFormFactory<BGSProjectile, 51>: clears the factory slot of form type 51 (0x33), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b635e0 {
public:
    virtual ~FormFactoryBase_142b635e0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSProjectile;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b635e0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSProjectile (form type 51).
extern ConcreteFormFactory<BGSProjectile, 51> DAT_1436e2430;

// Destroys the global factory at shutdown.
void FUN_142b635e0()
{
    DAT_1436e2430.ConcreteFormFactory<BGSProjectile, 51>::~ConcreteFormFactory();
}
}   // namespace f4m_142b635e0

// @f4 0x142b63700
namespace f4m_142b63700 {
// Destroys the global ConcreteFormFactory<BGSStaticCollection, 37>: clears the factory slot of form type 37 (0x25), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b63700 {
public:
    virtual ~FormFactoryBase_142b63700() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSStaticCollection;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b63700 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSStaticCollection (form type 37).
extern ConcreteFormFactory<BGSStaticCollection, 37> DAT_1436e2588;

// Destroys the global factory at shutdown.
void FUN_142b63700()
{
    DAT_1436e2588.ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory();
}
}   // namespace f4m_142b63700

// @f4 0x142b637d0
namespace f4m_142b637d0 {
// Destroys the global ConcreteFormFactory<BGSTalkingActivator, 28>: clears the factory slot of form type 28 (0x1c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b637d0 {
public:
    virtual ~FormFactoryBase_142b637d0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSTalkingActivator;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b637d0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSTalkingActivator (form type 28).
extern ConcreteFormFactory<BGSTalkingActivator, 28> DAT_1436e2820;

// Destroys the global factory at shutdown.
void FUN_142b637d0()
{
    DAT_1436e2820.ConcreteFormFactory<BGSTalkingActivator, 28>::~ConcreteFormFactory();
}
}   // namespace f4m_142b637d0

// @f4 0x142b638a0
namespace f4m_142b638a0 {
// src: PC_PDB_2019 0x1429c2c40: fHackLevelMult. One definition, two functions: its dynamic initializer 0x1429c2c40 and its atexit
// destructor 0x142b638a0.
SettingT<GameSettingCollection> fHackLevelMult("fHackLevelMult", 0.25f);
}   // namespace f4m_142b638a0

// @f4 0x142b638e0
namespace f4m_142b638e0 {
// src: PC_PDB_2019 0x1429c2d30: sHackIneligible. One definition, two functions: its dynamic initializer 0x1429c2d30 and its atexit
// destructor 0x142b638e0.
SettingT<GameSettingCollection> sHackIneligible("sHackIneligible", "A %s skill of %d is required to hack this terminal.");
}   // namespace f4m_142b638e0

// @f4 0x142b63920
namespace f4m_142b63920 {
// src: PC_PDB_2019 0x1429c2d90: sTerminalActivateText. One definition, two functions: its dynamic initializer 0x1429c2d90 and its atexit
// destructor 0x142b63920.
SettingT<GameSettingCollection> sTerminalActivateText("sTerminalActivateText", "$Use");
}   // namespace f4m_142b63920

// @f4 0x142b63960
namespace f4m_142b63960 {
// src: PC_PDB_2019 0x1429c2df0: sTerminalHeader. One definition, two functions: its dynamic initializer 0x1429c2df0 and its atexit
// destructor 0x142b63960.
SettingT<GameSettingCollection> sTerminalHeader("sTerminalHeader", "Welcome to ROBCO Industries");
}   // namespace f4m_142b63960

// @f4 0x142b639a0
namespace f4m_142b639a0 {
// Destroys the global ConcreteFormFactory<BGSTerminal, 55>: clears the factory slot of form type 55 (0x37), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b639a0 {
public:
    virtual ~FormFactoryBase_142b639a0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSTerminal;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b639a0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSTerminal (form type 55).
extern ConcreteFormFactory<BGSTerminal, 55> DAT_1436e2a58;

// Destroys the global factory at shutdown.
void FUN_142b639a0()
{
    DAT_1436e2a58.ConcreteFormFactory<BGSTerminal, 55>::~ConcreteFormFactory();
}
}   // namespace f4m_142b639a0

// @f4 0x142b639d0
namespace f4m_142b639d0 {
// Destroys the global ConcreteFormFactory<BGSZoomData, 146>: clears the factory slot of form type 146 (0x92), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b639d0 {
public:
    virtual ~FormFactoryBase_142b639d0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSZoomData;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b639d0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSZoomData (form type 146).
extern ConcreteFormFactory<BGSZoomData, 146> DAT_1436e2b40;

// Destroys the global factory at shutdown.
void FUN_142b639d0()
{
    DAT_1436e2b40.ConcreteFormFactory<BGSZoomData, 146>::~ConcreteFormFactory();
}
}   // namespace f4m_142b639d0

// @f4 0x142b63ba0
namespace f4m_142b63ba0 {
// src: PC_PDB_2019 0x1429c3270: iMaxArrowsInQuiver. One definition, two functions: its dynamic initializer 0x1429c3270 and its atexit
// destructor 0x142b63ba0.
SettingT<GameSettingCollection> iMaxArrowsInQuiver("iMaxArrowsInQuiver", 20);
}   // namespace f4m_142b63ba0

// @f4 0x142b63be0
namespace f4m_142b63be0 {
// Destroys the global ConcreteFormFactory<TESAmmo, 44>: clears the factory slot of form type 44 (0x2c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b63be0 {
public:
    virtual ~FormFactoryBase_142b63be0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESAmmo;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b63be0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESAmmo (form type 44).
extern ConcreteFormFactory<TESAmmo, 44> DAT_1436e2c70;

// Destroys the global factory at shutdown.
void FUN_142b63be0()
{
    DAT_1436e2c70.ConcreteFormFactory<TESAmmo, 44>::~ConcreteFormFactory();
}
}   // namespace f4m_142b63be0

// @f4 0x142b63c80
namespace f4m_142b63c80 {
// src: PC_PDB_2019 0x1429c3390: fEffectShaderFillEdgeMinFadeRate. One definition, two functions: its dynamic initializer 0x1429c3390 and its atexit
// destructor 0x142b63c80.
SettingT<GameSettingCollection> fEffectShaderFillEdgeMinFadeRate("fEffectShaderFillEdgeMinFadeRate", 0.05f);
}   // namespace f4m_142b63c80

// @f4 0x142b63cc0
namespace f4m_142b63cc0 {
// Destroys the global ConcreteFormFactory<TESEffectShader, 88>: clears the factory slot of form type 88 (0x58), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b63cc0 {
public:
    virtual ~FormFactoryBase_142b63cc0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESEffectShader;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b63cc0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESEffectShader (form type 88).
extern ConcreteFormFactory<TESEffectShader, 88> DAT_1436e3128;

// Destroys the global factory at shutdown.
void FUN_142b63cc0()
{
    DAT_1436e3128.ConcreteFormFactory<TESEffectShader, 88>::~ConcreteFormFactory();
}
}   // namespace f4m_142b63cc0

// @f4 0x142b63f80
namespace f4m_142b63f80 {
// src: PC_PDB_2019 0x1429c3b00: bShowFurnitureEntryMarker. One definition, two functions: its dynamic initializer 0x1429c3b00 and its atexit
// destructor 0x142b63f80.
SettingT<INISettingCollection> bShowFurnitureEntryMarker("bShowFurnitureEntryMarkers:AI", true);
}   // namespace f4m_142b63f80

// @f4 0x142b63fc0
namespace f4m_142b63fc0 {
// src: PC_PDB_2019 0x1429c3b60: bShowFurnitureExitMarker. One definition, two functions: its dynamic initializer 0x1429c3b60 and its atexit
// destructor 0x142b63fc0.
SettingT<INISettingCollection> bShowFurnitureExitMarker("bShowFurnitureExitMarkers:AI", true);
}   // namespace f4m_142b63fc0
