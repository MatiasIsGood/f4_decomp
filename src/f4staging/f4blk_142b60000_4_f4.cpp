// src/f4staging/f4blk_142b60000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b64000
namespace f4m_142b64000 {
// src: PC_PDB_2019 0x1429c3bc0: bSkipFurnitureMarkerVisualization. One definition, two functions: its dynamic initializer 0x1429c3bc0 and its atexit
// destructor 0x142b64000.
SettingT<INISettingCollection> bSkipFurnitureMarkerVisualization("bSkipFurnitureMarkerVisualization", false);
}   // namespace f4m_142b64000

// @f4 0x142b64040
namespace f4m_142b64040 {
// Destroys the global ConcreteFormFactory<TESFurniture, 42>: clears the factory slot of form type 42 (0x2a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b64040 {
public:
    virtual ~FormFactoryBase_142b64040() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESFurniture;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b64040 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESFurniture (form type 42).
extern ConcreteFormFactory<TESFurniture, 42> DAT_1436e33a0;

// Destroys the global factory at shutdown.
void FUN_142b64040()
{
    DAT_1436e33a0.ConcreteFormFactory<TESFurniture, 42>::~ConcreteFormFactory();
}
}   // namespace f4m_142b64040

// @f4 0x142b640b0
namespace f4m_142b640b0 {
// Destroys the global ConcreteFormFactory<TESGrass, 39>: clears the factory slot of form type 39 (0x27), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b640b0 {
public:
    virtual ~FormFactoryBase_142b640b0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESGrass;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b640b0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESGrass (form type 39).
extern ConcreteFormFactory<TESGrass, 39> DAT_1436e35f8;

// Destroys the global factory at shutdown.
void FUN_142b640b0()
{
    DAT_1436e35f8.ConcreteFormFactory<TESGrass, 39>::~ConcreteFormFactory();
}
}   // namespace f4m_142b640b0

// @f4 0x142b640e0
namespace f4m_142b640e0 {
// Destroys the global ConcreteFormFactory<TESKey, 47>: clears the factory slot of form type 47 (0x2f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b640e0 {
public:
    virtual ~FormFactoryBase_142b640e0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESKey;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b640e0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESKey (form type 47).
extern ConcreteFormFactory<TESKey, 47> DAT_1436e36c0;

// Destroys the global factory at shutdown.
void FUN_142b640e0()
{
    DAT_1436e36c0.ConcreteFormFactory<TESKey, 47>::~ConcreteFormFactory();
}
}   // namespace f4m_142b640e0

// @f4 0x142b641a0
namespace f4m_142b641a0 {
// Destroys the global ConcreteFormFactory<TESLevCharacter, 46>: clears the factory slot of form type 46 (0x2e), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b641a0 {
public:
    virtual ~FormFactoryBase_142b641a0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESLevCharacter;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b641a0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESLevCharacter (form type 46).
extern ConcreteFormFactory<TESLevCharacter, 46> DAT_1436e37b0;

// Destroys the global factory at shutdown.
void FUN_142b641a0()
{
    DAT_1436e37b0.ConcreteFormFactory<TESLevCharacter, 46>::~ConcreteFormFactory();
}
}   // namespace f4m_142b641a0

// @f4 0x142b64220
namespace f4m_142b64220 {
// Destroys the global ConcreteFormFactory<TESLevItem, 56>: clears the factory slot of form type 56 (0x38), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b64220 {
public:
    virtual ~FormFactoryBase_142b64220() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESLevItem;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b64220 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESLevItem (form type 56).
extern ConcreteFormFactory<TESLevItem, 56> DAT_1436e38b0;

// Destroys the global factory at shutdown.
void FUN_142b64220()
{
    DAT_1436e38b0.ConcreteFormFactory<TESLevItem, 56>::~ConcreteFormFactory();
}
}   // namespace f4m_142b64220

// @f4 0x142b642e0
namespace f4m_142b642e0 {
// Destroys the global ConcreteFormFactory<TESLevSpell, 85>: clears the factory slot of form type 85 (0x55), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b642e0 {
public:
    virtual ~FormFactoryBase_142b642e0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESLevSpell;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b642e0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESLevSpell (form type 85).
extern ConcreteFormFactory<TESLevSpell, 85> DAT_1436e39c8;

// Destroys the global factory at shutdown.
void FUN_142b642e0()
{
    DAT_1436e39c8.ConcreteFormFactory<TESLevSpell, 85>::~ConcreteFormFactory();
}
}   // namespace f4m_142b642e0

// @f4 0x142b645f0
namespace f4m_142b645f0 {
// src: PC_PDB_2019 0x1429c4730: bUseConstant. One definition, two functions: its dynamic initializer 0x1429c4730 and its atexit
// destructor 0x142b645f0.
SettingT<INISettingCollection> bUseConstant("bUseConstant:bLightAttenuation", false);
}   // namespace f4m_142b645f0

// @f4 0x142b64630
namespace f4m_142b64630 {
// src: PC_PDB_2019 0x1429c4790: bUseLinear. One definition, two functions: its dynamic initializer 0x1429c4790 and its atexit
// destructor 0x142b64630.
SettingT<INISettingCollection> bUseLinear("bUseLinear:bLightAttenuation", false);
}   // namespace f4m_142b64630

// @f4 0x142b64670
namespace f4m_142b64670 {
// src: PC_PDB_2019 0x1429c47f0: bUseQuadratic. One definition, two functions: its dynamic initializer 0x1429c47f0 and its atexit
// destructor 0x142b64670.
SettingT<INISettingCollection> bUseQuadratic("bUseQuadratic:bLightAttenuation", true);
}   // namespace f4m_142b64670

// @f4 0x142b646b0
namespace f4m_142b646b0 {
// Destroys the global ConcreteFormFactory<TESObjectLIGH, 34>: clears the factory slot of form type 34 (0x22), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b646b0 {
public:
    virtual ~FormFactoryBase_142b646b0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectLIGH;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b646b0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESObjectLIGH (form type 34).
extern ConcreteFormFactory<TESObjectLIGH, 34> DAT_1436e3bc8;

// Destroys the global factory at shutdown.
void FUN_142b646b0()
{
    DAT_1436e3bc8.ConcreteFormFactory<TESObjectLIGH, 34>::~ConcreteFormFactory();
}
}   // namespace f4m_142b646b0

// @f4 0x142b64890
namespace f4m_142b64890 {
// Destroys the global ConcreteFormFactory<TESObjectACTI, 27>: clears the factory slot of form type 27 (0x1b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b64890 {
public:
    virtual ~FormFactoryBase_142b64890() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectACTI;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b64890 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESObjectACTI (form type 27).
extern ConcreteFormFactory<TESObjectACTI, 27> DAT_1436e3d88;

// Destroys the global factory at shutdown.
void FUN_142b64890()
{
    DAT_1436e3d88.ConcreteFormFactory<TESObjectACTI, 27>::~ConcreteFormFactory();
}
}   // namespace f4m_142b64890

// @f4 0x142b648c0
namespace f4m_142b648c0 {
// src: PC_PDB_2019 0x1429c4d90: sWaterName. One definition, two functions: its dynamic initializer 0x1429c4d90 and its atexit
// destructor 0x142b648c0.
SettingT<GameSettingCollection> sWaterName("sWaterName", "Water");
}   // namespace f4m_142b648c0

// @f4 0x142b64900
namespace f4m_142b64900 {
// Destroys the global ConcreteFormFactory<TESObjectANIO, 86>: clears the factory slot of form type 86 (0x56), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b64900 {
public:
    virtual ~FormFactoryBase_142b64900() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectANIO;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b64900 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESObjectANIO (form type 86).
extern ConcreteFormFactory<TESObjectANIO, 86> DAT_1436e3f18;

// Destroys the global factory at shutdown.
void FUN_142b64900()
{
    DAT_1436e3f18.ConcreteFormFactory<TESObjectANIO, 86>::~ConcreteFormFactory();
}
}   // namespace f4m_142b64900

// @f4 0x142b649d0
namespace f4m_142b649d0 {
// src: PC_PDB_2019 0x1429c4f50: bCalculateArmorMeshAndTextureFileCounts. One definition, two functions: its dynamic initializer 0x1429c4f50 and its atexit
// destructor 0x142b649d0.
SettingT<INISettingCollection> bCalculateArmorMeshAndTextureFileCounts("bCalculateArmorMeshAndTextureFileCounts:General", true);
}   // namespace f4m_142b649d0

// @f4 0x142b64a10
namespace f4m_142b64a10 {
// src: PC_PDB_2019 0x1429c4fb0: bUseLooseScalingFiles. One definition, two functions: its dynamic initializer 0x1429c4fb0 and its atexit
// destructor 0x142b64a10.
SettingT<INISettingCollection> bUseLooseScalingFiles("bUseLooseScalingFiles:General", false);
}   // namespace f4m_142b64a10

// @f4 0x142b64a50
namespace f4m_142b64a50 {
// Destroys the global ConcreteFormFactory<TESObjectARMA, 105>: clears the factory slot of form type 105 (0x69), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b64a50 {
public:
    virtual ~FormFactoryBase_142b64a50() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectARMA;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b64a50 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESObjectARMA (form type 105).
extern ConcreteFormFactory<TESObjectARMA, 105> DAT_1436e4040;

// Destroys the global factory at shutdown.
void FUN_142b64a50()
{
    DAT_1436e4040.ConcreteFormFactory<TESObjectARMA, 105>::~ConcreteFormFactory();
}
}   // namespace f4m_142b64a50

// @f4 0x142b64b20
namespace f4m_142b64b20 {
// src: PC_PDB_2019 0x1429c5230: fPropModScaleArmofColorRemappingIndex. One definition, two functions: its dynamic initializer 0x1429c5230 and its atexit
// destructor 0x142b64b20.
SettingT<GameSettingCollection> fPropModScaleArmofColorRemappingIndex("fPropModScaleArmofColorRemappingIndex", 1.0f);
}   // namespace f4m_142b64b20

// @f4 0x142b64b60
namespace f4m_142b64b60 {
// src: PC_PDB_2019 0x1429c52a0: fPropModScaleArmofWeight. One definition, two functions: its dynamic initializer 0x1429c52a0 and its atexit
// destructor 0x142b64b60.
SettingT<GameSettingCollection> fPropModScaleArmofWeight("fPropModScaleArmofWeight", 1.0f);
}   // namespace f4m_142b64b60

// @f4 0x142b64ba0
namespace f4m_142b64ba0 {
// src: PC_PDB_2019 0x1429c5310: fPropModScaleArmouiHealth. One definition, two functions: its dynamic initializer 0x1429c5310 and its atexit
// destructor 0x142b64ba0.
SettingT<GameSettingCollection> fPropModScaleArmouiHealth("fPropModScaleArmouiHealth", 1.0f);
}   // namespace f4m_142b64ba0

// @f4 0x142b64be0
namespace f4m_142b64be0 {
// src: PC_PDB_2019 0x1429c5380: fPropModScaleArmouiValue. One definition, two functions: its dynamic initializer 0x1429c5380 and its atexit
// destructor 0x142b64be0.
SettingT<GameSettingCollection> fPropModScaleArmouiValue("fPropModScaleArmouiValue", 1.0f);
}   // namespace f4m_142b64be0

// @f4 0x142b64c20
namespace f4m_142b64c20 {
// src: PC_PDB_2019 0x1429c53f0: fPropModScaleArmousIndex. One definition, two functions: its dynamic initializer 0x1429c53f0 and its atexit
// destructor 0x142b64c20.
SettingT<GameSettingCollection> fPropModScaleArmousIndex("fPropModScaleArmousIndex", 1.0f);
}   // namespace f4m_142b64c20

// @f4 0x142b64c60
namespace f4m_142b64c60 {
// src: PC_PDB_2019 0x1429c5460: fPropModScaleArmousRating. One definition, two functions: its dynamic initializer 0x1429c5460 and its atexit
// destructor 0x142b64c60.
SettingT<GameSettingCollection> fPropModScaleArmousRating("fPropModScaleArmousRating", 1.0f);
}   // namespace f4m_142b64c60

// @f4 0x142b64ca0
namespace f4m_142b64ca0 {
// Destroys the global ConcreteFormFactory<TESObjectARMO, 29>: clears the factory slot of form type 29 (0x1d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b64ca0 {
public:
    virtual ~FormFactoryBase_142b64ca0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectARMO;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b64ca0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESObjectARMO (form type 29).
extern ConcreteFormFactory<TESObjectARMO, 29> DAT_1436e42a0;

// Destroys the global factory at shutdown.
void FUN_142b64ca0()
{
    DAT_1436e42a0.ConcreteFormFactory<TESObjectARMO, 29>::~ConcreteFormFactory();
}
}   // namespace f4m_142b64ca0

// @f4 0x142b64cd0
namespace f4m_142b64cd0 {
// src: PC_PDB_2019 0x1429c5550: sPropModNameArmoEnchantment. One definition, two functions: its dynamic initializer 0x1429c5550 and its atexit
// destructor 0x142b64cd0.
SettingT<GameSettingCollection> sPropModNameArmoEnchantment("sPropModNameArmoEnchantment", "Enchantment");
}   // namespace f4m_142b64cd0

// @f4 0x142b64d10
namespace f4m_142b64d10 {
// src: PC_PDB_2019 0x1429c55b0: sPropModNameArmofColorRemappingIndex. One definition, two functions: its dynamic initializer 0x1429c55b0 and its atexit
// destructor 0x142b64d10.
SettingT<GameSettingCollection> sPropModNameArmofColorRemappingIndex("sPropModNameArmofColorRemappingIndex", "fColorRemappingIndex");
}   // namespace f4m_142b64d10

// @f4 0x142b64d50
namespace f4m_142b64d50 {
// src: PC_PDB_2019 0x1429c5610: sPropModNameArmofWeight. One definition, two functions: its dynamic initializer 0x1429c5610 and its atexit
// destructor 0x142b64d50.
SettingT<GameSettingCollection> sPropModNameArmofWeight("sPropModNameArmofWeight", "fWeight");
}   // namespace f4m_142b64d50

// @f4 0x142b64d90
namespace f4m_142b64d90 {
// src: PC_PDB_2019 0x1429c5670: sPropModNameArmouiHealth. One definition, two functions: its dynamic initializer 0x1429c5670 and its atexit
// destructor 0x142b64d90.
SettingT<GameSettingCollection> sPropModNameArmouiHealth("sPropModNameArmouiHealth", "uiHealth");
}   // namespace f4m_142b64d90

// @f4 0x142b64dd0
namespace f4m_142b64dd0 {
// src: PC_PDB_2019 0x1429c56d0: sPropModNameArmouiValue. One definition, two functions: its dynamic initializer 0x1429c56d0 and its atexit
// destructor 0x142b64dd0.
SettingT<GameSettingCollection> sPropModNameArmouiValue("sPropModNameArmouiValue", "uiValue");
}   // namespace f4m_142b64dd0

// @f4 0x142b64e10
namespace f4m_142b64e10 {
// src: PC_PDB_2019 0x1429c5730: sPropModNameArmousIndex. One definition, two functions: its dynamic initializer 0x1429c5730 and its atexit
// destructor 0x142b64e10.
SettingT<GameSettingCollection> sPropModNameArmousIndex("sPropModNameArmousIndex", "usIndex");
}   // namespace f4m_142b64e10

// @f4 0x142b64e50
namespace f4m_142b64e50 {
// src: PC_PDB_2019 0x1429c5790: sPropModNameArmousRating. One definition, two functions: its dynamic initializer 0x1429c5790 and its atexit
// destructor 0x142b64e50.
SettingT<GameSettingCollection> sPropModNameArmousRating("sPropModNameArmousRating", "usRating");
}   // namespace f4m_142b64e50
