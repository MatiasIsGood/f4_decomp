// src/f4staging/f4blk_142b60000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b62400
namespace f4m_142b62400 {
// Destroys the global ConcreteFormFactory<BGSAudioEffectChain, 149>: clears the factory slot of form type 149 (0x95), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62400 {
public:
    virtual ~FormFactoryBase_142b62400() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSAudioEffectChain;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62400 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSAudioEffectChain (form type 149).
extern ConcreteFormFactory<BGSAudioEffectChain, 149> DAT_1436e0540;

// Destroys the global factory at shutdown.
void FUN_142b62400()
{
    DAT_1436e0540.ConcreteFormFactory<BGSAudioEffectChain, 149>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62400

// @f4 0x142b624e0
namespace f4m_142b624e0 {
// Destroys the global ConcreteFormFactory<BGSComponent, 8>: clears the factory slot of form type 8 (0x8), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b624e0 {
public:
    virtual ~FormFactoryBase_142b624e0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSComponent;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b624e0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSComponent (form type 8).
extern ConcreteFormFactory<BGSComponent, 8> DAT_1436e0950;

// Destroys the global factory at shutdown.
void FUN_142b624e0()
{
    DAT_1436e0950.ConcreteFormFactory<BGSComponent, 8>::~ConcreteFormFactory();
}
}   // namespace f4m_142b624e0

// @f4 0x142b62550
namespace f4m_142b62550 {
// Destroys the global ConcreteFormFactory<BGSDamageType, 12>: clears the factory slot of form type 12 (0xc), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62550 {
public:
    virtual ~FormFactoryBase_142b62550() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSDamageType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62550 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSDamageType (form type 12).
extern ConcreteFormFactory<BGSDamageType, 12> DAT_1436e0c48;

// Destroys the global factory at shutdown.
void FUN_142b62550()
{
    DAT_1436e0c48.ConcreteFormFactory<BGSDamageType, 12>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62550

// @f4 0x142b625d0
namespace f4m_142b625d0 {
// Destroys the global ConcreteFormFactory<BGSInstanceNamingRules, 147>: clears the factory slot of form type 147 (0x93), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b625d0 {
public:
    virtual ~FormFactoryBase_142b625d0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSInstanceNamingRules;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b625d0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSInstanceNamingRules (form type 147).
extern ConcreteFormFactory<BGSInstanceNamingRules, 147> DAT_1436e0db0;

// Destroys the global factory at shutdown.
void FUN_142b625d0()
{
    DAT_1436e0db0.ConcreteFormFactory<BGSInstanceNamingRules, 147>::~ConcreteFormFactory();
}
}   // namespace f4m_142b625d0

// @f4 0x142b62600
namespace f4m_142b62600 {
// Destroys the global ConcreteFormFactory<BGSMaterialSwap, 145>: clears the factory slot of form type 145 (0x91), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62600 {
public:
    virtual ~FormFactoryBase_142b62600() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSMaterialSwap;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62600 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSMaterialSwap (form type 145).
extern ConcreteFormFactory<BGSMaterialSwap, 145> DAT_1436e0ea0;

// Destroys the global factory at shutdown.
void FUN_142b62600()
{
    DAT_1436e0ea0.ConcreteFormFactory<BGSMaterialSwap, 145>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62600

// @f4 0x142b62630
namespace f4m_142b62630 {
// Destroys the global ConcreteFormFactory<BGSSoundCategorySnapshot, 152>: clears the factory slot of form type 152 (0x98), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62630 {
public:
    virtual ~FormFactoryBase_142b62630() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSSoundCategorySnapshot;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62630 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSSoundCategorySnapshot (form type 152).
extern ConcreteFormFactory<BGSSoundCategorySnapshot, 152> DAT_1436e0f68;

// Destroys the global factory at shutdown.
void FUN_142b62630()
{
    DAT_1436e0f68.ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62630

// @f4 0x142b62660
namespace f4m_142b62660 {
// src: PC_PDB_2019 0x1429c0d60: fDefaultVATSDescriptorThreshold. One definition, two functions: its dynamic initializer 0x1429c0d60 and its atexit
// destructor 0x142b62660.
SettingT<INISettingCollection> fDefaultVATSDescriptorThreshold("fDefaultVATSDescriptorThreshold:Audio", 0.3f);
}   // namespace f4m_142b62660

// @f4 0x142b626a0
namespace f4m_142b626a0 {
// Destroys the global ConcreteFormFactory<BGSSoundKeywordMapping, 148>: clears the factory slot of form type 148 (0x94), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b626a0 {
public:
    virtual ~FormFactoryBase_142b626a0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSSoundKeywordMapping;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b626a0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSSoundKeywordMapping (form type 148).
extern ConcreteFormFactory<BGSSoundKeywordMapping, 148> DAT_1436e1078;

// Destroys the global factory at shutdown.
void FUN_142b626a0()
{
    DAT_1436e1078.ConcreteFormFactory<BGSSoundKeywordMapping, 148>::~ConcreteFormFactory();
}
}   // namespace f4m_142b626a0

// @f4 0x142b626d0
namespace f4m_142b626d0 {
// Destroys the global ConcreteFormFactory<BGSSoundTagSet, 153>: clears the factory slot of form type 153 (0x99), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b626d0 {
public:
    virtual ~FormFactoryBase_142b626d0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSSoundTagSet;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b626d0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSSoundTagSet (form type 153).
extern ConcreteFormFactory<BGSSoundTagSet, 153> DAT_1436e1170;

// Destroys the global factory at shutdown.
void FUN_142b626d0()
{
    DAT_1436e1170.ConcreteFormFactory<BGSSoundTagSet, 153>::~ConcreteFormFactory();
}
}   // namespace f4m_142b626d0

// @f4 0x142b62710
namespace f4m_142b62710 {
// Destroys the global ConcreteFormFactory<BGSTransform, 7>: clears the factory slot of form type 7 (0x7), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62710 {
public:
    virtual ~FormFactoryBase_142b62710() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSTransform;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62710 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSTransform (form type 7).
extern ConcreteFormFactory<BGSTransform, 7> DAT_1436e1238;

// Destroys the global factory at shutdown.
void FUN_142b62710()
{
    DAT_1436e1238.ConcreteFormFactory<BGSTransform, 7>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62710

// @f4 0x142b62780
namespace f4m_142b62780 {
// Destroys the global ConcreteFormFactory<BGSAddonNode, 97>: clears the factory slot of form type 97 (0x61), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62780 {
public:
    virtual ~FormFactoryBase_142b62780() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSAddonNode;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62780 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSAddonNode (form type 97).
extern ConcreteFormFactory<BGSAddonNode, 97> DAT_1436e12e0;

// Destroys the global factory at shutdown.
void FUN_142b62780()
{
    DAT_1436e12e0.ConcreteFormFactory<BGSAddonNode, 97>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62780

// @f4 0x142b62800
namespace f4m_142b62800 {
// Destroys the global ConcreteFormFactory<BGSArtObject, 129>: clears the factory slot of form type 129 (0x81), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62800 {
public:
    virtual ~FormFactoryBase_142b62800() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSArtObject;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62800 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSArtObject (form type 129).
extern ConcreteFormFactory<BGSArtObject, 129> DAT_1436e14c0;

// Destroys the global factory at shutdown.
void FUN_142b62800()
{
    DAT_1436e14c0.ConcreteFormFactory<BGSArtObject, 129>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62800

// @f4 0x142b62830
namespace f4m_142b62830 {
// src: PC_PDB_2019 0x1429c0f80: fDefaultSplineColorB. One definition, two functions: its dynamic initializer 0x1429c0f80 and its atexit
// destructor 0x142b62830.
SettingT<INISettingCollection> fDefaultSplineColorB("fDefaultSplineColorB:General", 0.1f);
}   // namespace f4m_142b62830

// @f4 0x142b62870
namespace f4m_142b62870 {
// src: PC_PDB_2019 0x1429c0ff0: fDefaultSplineColorG. One definition, two functions: its dynamic initializer 0x1429c0ff0 and its atexit
// destructor 0x142b62870.
SettingT<INISettingCollection> fDefaultSplineColorG("fDefaultSplineColorG:General", 0.1f);
}   // namespace f4m_142b62870

// @f4 0x142b628b0
namespace f4m_142b628b0 {
// src: PC_PDB_2019 0x1429c1060: fDefaultSplineColorR. One definition, two functions: its dynamic initializer 0x1429c1060 and its atexit
// destructor 0x142b628b0.
SettingT<INISettingCollection> fDefaultSplineColorR("fDefaultSplineColorR:General", 0.1f);
}   // namespace f4m_142b628b0

// @f4 0x142b628f0
namespace f4m_142b628f0 {
// src: PC_PDB_2019 0x1429c10d0: fDefaultSplineFlexibility. One definition, two functions: its dynamic initializer 0x1429c10d0 and its atexit
// destructor 0x142b628f0.
SettingT<INISettingCollection> fDefaultSplineFlexibility("fDefaultSplineFlexibility:General", 0.0f);
}   // namespace f4m_142b628f0

// @f4 0x142b62930
namespace f4m_142b62930 {
// src: PC_PDB_2019 0x1429c1140: fDefaultSplineWindSensibility. One definition, two functions: its dynamic initializer 0x1429c1140 and its atexit
// destructor 0x142b62930.
SettingT<INISettingCollection> fDefaultSplineWindSensibility("fDefaultSplineWindSensibility:General", 0.0f);
}   // namespace f4m_142b62930

// @f4 0x142b62970
namespace f4m_142b62970 {
// Destroys the global ConcreteFormFactory<BGSBendableSpline, 53>: clears the factory slot of form type 53 (0x35), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62970 {
public:
    virtual ~FormFactoryBase_142b62970() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSBendableSpline;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62970 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSBendableSpline (form type 53).
extern ConcreteFormFactory<BGSBendableSpline, 53> DAT_1436e1680;

// Destroys the global factory at shutdown.
void FUN_142b62970()
{
    DAT_1436e1680.ConcreteFormFactory<BGSBendableSpline, 53>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62970

// @f4 0x142b62b30
namespace f4m_142b62b30 {
// Destroys the global ConcreteFormFactory<BGSConstructibleObject, 143>: clears the factory slot of form type 143 (0x8f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62b30 {
public:
    virtual ~FormFactoryBase_142b62b30() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSConstructibleObject;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62b30 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSConstructibleObject (form type 143).
extern ConcreteFormFactory<BGSConstructibleObject, 143> DAT_1436e17c8;

// Destroys the global factory at shutdown.
void FUN_142b62b30()
{
    DAT_1436e17c8.ConcreteFormFactory<BGSConstructibleObject, 143>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62b30

// @f4 0x142b62ba0
namespace f4m_142b62ba0 {
// Destroys the global ConcreteFormFactory<BGSDebris, 91>: clears the factory slot of form type 91 (0x5b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62ba0 {
public:
    virtual ~FormFactoryBase_142b62ba0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSDebris;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62ba0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSDebris (form type 91).
extern ConcreteFormFactory<BGSDebris, 91> DAT_1436e1940;

// Destroys the global factory at shutdown.
void FUN_142b62ba0()
{
    DAT_1436e1940.ConcreteFormFactory<BGSDebris, 91>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62ba0

// @f4 0x142b62c00
namespace f4m_142b62c00 {
// Destroys the global ConcreteFormFactory<BGSExplosion, 90>: clears the factory slot of form type 90 (0x5a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62c00 {
public:
    virtual ~FormFactoryBase_142b62c00() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSExplosion;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62c00 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSExplosion (form type 90).
extern ConcreteFormFactory<BGSExplosion, 90> DAT_1436e1a10;

// Destroys the global factory at shutdown.
void FUN_142b62c00()
{
    DAT_1436e1a10.ConcreteFormFactory<BGSExplosion, 90>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62c00

// @f4 0x142b62c60
namespace f4m_142b62c60 {
// src: PC_PDB_2019 0x1429c16a0: fHazardDefaultTargetInterval. One definition, two functions: its dynamic initializer 0x1429c16a0 and its atexit
// destructor 0x142b62c60.
SettingT<GameSettingCollection> fHazardDefaultTargetInterval("fHazardDefaultTargetInterval", 0.25f);
}   // namespace f4m_142b62c60

// @f4 0x142b62ca0
namespace f4m_142b62ca0 {
// src: PC_PDB_2019 0x1429c1710: fHazardMinimumSpawnInterval. One definition, two functions: its dynamic initializer 0x1429c1710 and its atexit
// destructor 0x142b62ca0.
SettingT<GameSettingCollection> fHazardMinimumSpawnInterval("fHazardMinimumSpawnInterval", 0.1f);
}   // namespace f4m_142b62ca0

// @f4 0x142b62ce0
namespace f4m_142b62ce0 {
// Destroys the global ConcreteFormFactory<BGSHazard, 52>: clears the factory slot of form type 52 (0x34), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62ce0 {
public:
    virtual ~FormFactoryBase_142b62ce0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSHazard;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62ce0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSHazard (form type 52).
extern ConcreteFormFactory<BGSHazard, 52> DAT_1436e1ab8;

// Destroys the global factory at shutdown.
void FUN_142b62ce0()
{
    DAT_1436e1ab8.ConcreteFormFactory<BGSHazard, 52>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62ce0

// @f4 0x142b62d10
namespace f4m_142b62d10 {
// Destroys the global ConcreteFormFactory<BGSLensFlare, 155>: clears the factory slot of form type 155 (0x9b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62d10 {
public:
    virtual ~FormFactoryBase_142b62d10() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSLensFlare;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62d10 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSLensFlare (form type 155).
extern ConcreteFormFactory<BGSLensFlare, 155> DAT_1436e1bb0;

// Destroys the global factory at shutdown.
void FUN_142b62d10()
{
    DAT_1436e1bb0.ConcreteFormFactory<BGSLensFlare, 155>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62d10

// @f4 0x142b62d60
namespace f4m_142b62d60 {
// Destroys the global ConcreteFormFactory<BGSMovableStatic, 38>: clears the factory slot of form type 38 (0x26), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62d60 {
public:
    virtual ~FormFactoryBase_142b62d60() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSMovableStatic;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62d60 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSMovableStatic (form type 38).
extern ConcreteFormFactory<BGSMovableStatic, 38> DAT_1436e1e08;

// Destroys the global factory at shutdown.
void FUN_142b62d60()
{
    DAT_1436e1e08.ConcreteFormFactory<BGSMovableStatic, 38>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62d60
