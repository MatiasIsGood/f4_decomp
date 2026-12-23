// src/f4staging/f4blk_142b60000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b68000
namespace f4m_142b68000 {
// Destroys the global ConcreteFormFactory<BGSGodRays, 157>: clears the factory slot of form type 157 (0x9d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b68000 {
public:
    virtual ~FormFactoryBase_142b68000() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSGodRays;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b68000 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSGodRays (form type 157).
extern ConcreteFormFactory<BGSGodRays, 157> DAT_1436e8a78;

// Destroys the global factory at shutdown.
void FUN_142b68000()
{
    DAT_1436e8a78.ConcreteFormFactory<BGSGodRays, 157>::~ConcreteFormFactory();
}
}   // namespace f4m_142b68000

// @f4 0x142b68110
namespace f4m_142b68110 {
// src: PC_PDB_2019 0x1429cac10: fLargeRefMinSize. One definition, two functions: its dynamic initializer 0x1429cac10 and its atexit
// destructor 0x142b68110.
SettingT<GameSettingCollection> fLargeRefMinSize("fLargeRefMinSize", 1024.0f);
}   // namespace f4m_142b68110

// @f4 0x142b68170
namespace f4m_142b68170 {
// Destroys the global ConcreteFormFactory<BGSLightingTemplate, 112>: clears the factory slot of form type 112 (0x70), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b68170 {
public:
    virtual ~FormFactoryBase_142b68170() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSLightingTemplate;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b68170 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSLightingTemplate (form type 112).
extern ConcreteFormFactory<BGSLightingTemplate, 112> DAT_1436e8b80;

// Destroys the global factory at shutdown.
void FUN_142b68170()
{
    DAT_1436e8b80.ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory();
}
}   // namespace f4m_142b68170

// @f4 0x142b68550
namespace f4m_142b68550 {
// Destroys the global ConcreteFormFactory<BGSLocation, 107>: clears the factory slot of form type 107 (0x6b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b68550 {
public:
    virtual ~FormFactoryBase_142b68550() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSLocation;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b68550 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSLocation (form type 107).
extern ConcreteFormFactory<BGSLocation, 107> DAT_1436e8da8;

// Destroys the global factory at shutdown.
void FUN_142b68550()
{
    DAT_1436e8da8.ConcreteFormFactory<BGSLocation, 107>::~ConcreteFormFactory();
}
}   // namespace f4m_142b68550

// @f4 0x142b685c0
namespace f4m_142b685c0 {
// Destroys the global ConcreteFormFactory<BGSReferenceEffect, 60>: clears the factory slot of form type 60 (0x3c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b685c0 {
public:
    virtual ~FormFactoryBase_142b685c0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSReferenceEffect;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b685c0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSReferenceEffect (form type 60).
extern ConcreteFormFactory<BGSReferenceEffect, 60> DAT_1436e8f58;

// Destroys the global factory at shutdown.
void FUN_142b685c0()
{
    DAT_1436e8f58.ConcreteFormFactory<BGSReferenceEffect, 60>::~ConcreteFormFactory();
}
}   // namespace f4m_142b685c0

// @f4 0x142b68610
namespace f4m_142b68610 {
// Destroys the global ConcreteFormFactory<BGSReferenceGroup, 140>: clears the factory slot of form type 140 (0x8c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b68610 {
public:
    virtual ~FormFactoryBase_142b68610() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSReferenceGroup;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b68610 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSReferenceGroup (form type 140).
extern ConcreteFormFactory<BGSReferenceGroup, 140> DAT_1436e9018;

// Destroys the global factory at shutdown.
void FUN_142b68610()
{
    DAT_1436e9018.ConcreteFormFactory<BGSReferenceGroup, 140>::~ConcreteFormFactory();
}
}   // namespace f4m_142b68610

// @f4 0x142b68770
namespace f4m_142b68770 {
// src: PC_PDB_2019 0x1429cb230: bBackgroundCellLoads. One definition, two functions: its dynamic initializer 0x1429cb230 and its atexit
// destructor 0x142b68770.
SettingT<INISettingCollection> bBackgroundCellLoads("bBackgroundCellLoads:BackgroundLoad", true);
}   // namespace f4m_142b68770

// @f4 0x142b68840
namespace f4m_142b68840 {
// Destroys the global ConcreteFormFactory<TESClimate, 58>: clears the factory slot of form type 58 (0x3a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b68840 {
public:
    virtual ~FormFactoryBase_142b68840() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESClimate;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b68840 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESClimate (form type 58).
extern ConcreteFormFactory<TESClimate, 58> DAT_1436e9438;

// Destroys the global factory at shutdown.
void FUN_142b68840()
{
    DAT_1436e9438.ConcreteFormFactory<TESClimate, 58>::~ConcreteFormFactory();
}
}   // namespace f4m_142b68840

// @f4 0x142b68870
namespace f4m_142b68870 {
// Destroys the global ConcreteFormFactory<TESImageSpace, 92>: clears the factory slot of form type 92 (0x5c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b68870 {
public:
    virtual ~FormFactoryBase_142b68870() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESImageSpace;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b68870 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESImageSpace (form type 92).
extern ConcreteFormFactory<TESImageSpace, 92> DAT_1436e9530;

// Destroys the global factory at shutdown.
void FUN_142b68870()
{
    DAT_1436e9530.ConcreteFormFactory<TESImageSpace, 92>::~ConcreteFormFactory();
}
}   // namespace f4m_142b68870

// @f4 0x142b688f0
namespace f4m_142b688f0 {
// src: PC_PDB_2019 0x1429cb4a0: bShouldUseDialogueImageSpace. One definition, two functions: its dynamic initializer 0x1429cb4a0 and its atexit
// destructor 0x142b688f0.
SettingT<INISettingCollection> bShouldUseDialogueImageSpace("bShouldUseDialogueImageSpace:Imagespace", true);
}   // namespace f4m_142b688f0

// @f4 0x142b68930
namespace f4m_142b68930 {
// Destroys the global ConcreteFormFactory<TESImageSpaceModifier, 93>: clears the factory slot of form type 93 (0x5d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b68930 {
public:
    virtual ~FormFactoryBase_142b68930() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESImageSpaceModifier;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b68930 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESImageSpaceModifier (form type 93).
extern ConcreteFormFactory<TESImageSpaceModifier, 93> DAT_1436e9608;

// Destroys the global factory at shutdown.
void FUN_142b68930()
{
    DAT_1436e9608.ConcreteFormFactory<TESImageSpaceModifier, 93>::~ConcreteFormFactory();
}
}   // namespace f4m_142b68930

// @f4 0x142b68aa0
namespace f4m_142b68aa0 {
// src: PC_PDB_2019 0x1429cb6f0: bCurrentCellOnly. One definition, two functions: its dynamic initializer 0x1429cb6f0 and its atexit
// destructor 0x142b68aa0.
SettingT<INISettingCollection> bCurrentCellOnly("bCurrentCellOnly:Landscape", false);
}   // namespace f4m_142b68aa0

// @f4 0x142b68ae0
namespace f4m_142b68ae0 {
// src: PC_PDB_2019 0x1429cb750: bDisableLandTextureLoad. One definition, two functions: its dynamic initializer 0x1429cb750 and its atexit
// destructor 0x142b68ae0.
SettingT<INISettingCollection> bDisableLandTextureLoad("bDisableLandTextureLoad:Display", false);
}   // namespace f4m_142b68ae0

// @f4 0x142b68b20
namespace f4m_142b68b20 {
// src: PC_PDB_2019 0x1429cb7b0: bDrawQuadBorders. One definition, two functions: its dynamic initializer 0x1429cb7b0 and its atexit
// destructor 0x142b68b20.
SettingT<INISettingCollection> bDrawQuadBorders("bDrawQuadBorders:Landscape", true);
}   // namespace f4m_142b68b20

// @f4 0x142b68b60
namespace f4m_142b68b60 {
// src: PC_PDB_2019 0x1429cb830: fLandBorderHeightFt. One definition, two functions: its dynamic initializer 0x1429cb830 and its atexit
// destructor 0x142b68b60.
SettingT<INISettingCollection> fLandBorderHeightFt("fLandBorderHeightFt:Landscape", 1.0f);
}   // namespace f4m_142b68b60

// @f4 0x142b68ba0
namespace f4m_142b68ba0 {
// src: PC_PDB_2019 0x1429cb8a0: fLandFriction. One definition, two functions: its dynamic initializer 0x1429cb8a0 and its atexit
// destructor 0x142b68ba0.
SettingT<INISettingCollection> fLandFriction("fLandFriction:Landscape", 2.5f);
}   // namespace f4m_142b68ba0

// @f4 0x142b68be0
namespace f4m_142b68be0 {
// src: PC_PDB_2019 0x1429cb910: fLandTextureTilingMult. One definition, two functions: its dynamic initializer 0x1429cb910 and its atexit
// destructor 0x142b68be0.
SettingT<INISettingCollection> fLandTextureTilingMult("fLandTextureTilingMult:Landscape", 1.5f);
}   // namespace f4m_142b68be0

// @f4 0x142b68c20
namespace f4m_142b68c20 {
// src: PC_PDB_2019 0x1429cb980: fQuadBorderHeightFt. One definition, two functions: its dynamic initializer 0x1429cb980 and its atexit
// destructor 0x142b68c20.
SettingT<INISettingCollection> fQuadBorderHeightFt("fQuadBorderHeightFt:Landscape", 0.5f);
}   // namespace f4m_142b68c20

// @f4 0x142b68c60
namespace f4m_142b68c60 {
// src: PC_PDB_2019 0x1429cb9f0: fTexturePctThreshold. One definition, two functions: its dynamic initializer 0x1429cb9f0 and its atexit
// destructor 0x142b68c60.
SettingT<INISettingCollection> fTexturePctThreshold("fTexturePctThreshold:Grass", 0.005f);
}   // namespace f4m_142b68c60

// @f4 0x142b68ca0
namespace f4m_142b68ca0 {
// src: PC_PDB_2019 0x1429cba60: iLandBorder1B. One definition, two functions: its dynamic initializer 0x1429cba60 and its atexit
// destructor 0x142b68ca0.
SettingT<INISettingCollection> iLandBorder1B("iLandBorder1B:Landscape", 0);
}   // namespace f4m_142b68ca0

// @f4 0x142b68ce0
namespace f4m_142b68ce0 {
// src: PC_PDB_2019 0x1429cbac0: iLandBorder1G. One definition, two functions: its dynamic initializer 0x1429cbac0 and its atexit
// destructor 0x142b68ce0.
SettingT<INISettingCollection> iLandBorder1G("iLandBorder1G:Landscape", 255);
}   // namespace f4m_142b68ce0

// @f4 0x142b68d20
namespace f4m_142b68d20 {
// src: PC_PDB_2019 0x1429cbb20: iLandBorder1R. One definition, two functions: its dynamic initializer 0x1429cbb20 and its atexit
// destructor 0x142b68d20.
SettingT<INISettingCollection> iLandBorder1R("iLandBorder1R:Landscape", 255);
}   // namespace f4m_142b68d20

// @f4 0x142b68d60
namespace f4m_142b68d60 {
// src: PC_PDB_2019 0x1429cbb80: iLandBorder2B. One definition, two functions: its dynamic initializer 0x1429cbb80 and its atexit
// destructor 0x142b68d60.
SettingT<INISettingCollection> iLandBorder2B("iLandBorder2B:Landscape", 0);
}   // namespace f4m_142b68d60

// @f4 0x142b68da0
namespace f4m_142b68da0 {
// src: PC_PDB_2019 0x1429cbbe0: iLandBorder2G. One definition, two functions: its dynamic initializer 0x1429cbbe0 and its atexit
// destructor 0x142b68da0.
SettingT<INISettingCollection> iLandBorder2G("iLandBorder2G:Landscape", 0);
}   // namespace f4m_142b68da0

// @f4 0x142b68de0
namespace f4m_142b68de0 {
// src: PC_PDB_2019 0x1429cbc40: iLandBorder2R. One definition, two functions: its dynamic initializer 0x1429cbc40 and its atexit
// destructor 0x142b68de0.
SettingT<INISettingCollection> iLandBorder2R("iLandBorder2R:Landscape", 0);
}   // namespace f4m_142b68de0

// @f4 0x142b68e20
namespace f4m_142b68e20 {
// src: PC_PDB_2019 0x1429cbca0: iMaxGrassTypesPerTexture. One definition, two functions: its dynamic initializer 0x1429cbca0 and its atexit
// destructor 0x142b68e20.
SettingT<INISettingCollection> iMaxGrassTypesPerTexture("iMaxGrassTypesPerTexure:Grass", 2);
}   // namespace f4m_142b68e20

// @f4 0x142b68e60
namespace f4m_142b68e60 {
// src: PC_PDB_2019 0x1429cbd00: iQuadBorderB. One definition, two functions: its dynamic initializer 0x1429cbd00 and its atexit
// destructor 0x142b68e60.
SettingT<INISettingCollection> iQuadBorderB("iQuadBorderB:Landscape", 255);
}   // namespace f4m_142b68e60

// @f4 0x142b68ea0
namespace f4m_142b68ea0 {
// src: PC_PDB_2019 0x1429cbd60: iQuadBorderG. One definition, two functions: its dynamic initializer 0x1429cbd60 and its atexit
// destructor 0x142b68ea0.
SettingT<INISettingCollection> iQuadBorderG("iQuadBorderG:Landscape", 255);
}   // namespace f4m_142b68ea0

// @f4 0x142b68ee0
namespace f4m_142b68ee0 {
// src: PC_PDB_2019 0x1429cbdc0: iQuadBorderR. One definition, two functions: its dynamic initializer 0x1429cbdc0 and its atexit
// destructor 0x142b68ee0.
SettingT<INISettingCollection> iQuadBorderR("iQuadBorderR:Landscape", 0);
}   // namespace f4m_142b68ee0

// @f4 0x142b68f20
namespace f4m_142b68f20 {
// Destroys the global ConcreteFormFactory<TESObjectLAND, 75>: clears the factory slot of form type 75 (0x4b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b68f20 {
public:
    virtual ~FormFactoryBase_142b68f20() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectLAND;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b68f20 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESObjectLAND (form type 75).
extern ConcreteFormFactory<TESObjectLAND, 75> DAT_1436e9798;

// Destroys the global factory at shutdown.
void FUN_142b68f20()
{
    DAT_1436e9798.ConcreteFormFactory<TESObjectLAND, 75>::~ConcreteFormFactory();
}
}   // namespace f4m_142b68f20

// @f4 0x142b68f70
namespace f4m_142b68f70 {
// Destroys the global ConcreteFormFactory<TESLandTexture, 23>: clears the factory slot of form type 23 (0x17), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b68f70 {
public:
    virtual ~FormFactoryBase_142b68f70() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESLandTexture;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b68f70 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESLandTexture (form type 23).
extern ConcreteFormFactory<TESLandTexture, 23> DAT_1436e9a10;

// Destroys the global factory at shutdown.
void FUN_142b68f70()
{
    DAT_1436e9a10.ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory();
}
}   // namespace f4m_142b68f70
