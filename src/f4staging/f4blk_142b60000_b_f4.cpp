// src/f4staging/f4blk_142b60000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b6b000
namespace f4m_142b6b000 {
// Destroys the global ConcreteFormFactory<TESWorldSpace, 74>: clears the factory slot of form type 74 (0x4a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6b000 {
public:
    virtual ~FormFactoryBase_142b6b000() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESWorldSpace;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6b000 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESWorldSpace (form type 74).
extern ConcreteFormFactory<TESWorldSpace, 74> DAT_1436eb240;

// Destroys the global factory at shutdown.
void FUN_142b6b000()
{
    DAT_1436eb240.ConcreteFormFactory<TESWorldSpace, 74>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6b000

// @f4 0x142b6b4b0
namespace f4m_142b6b4b0 {
// Destroys the global ConcreteFormFactory<BGSAcousticSpace, 19>: clears the factory slot of form type 19 (0x13), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6b4b0 {
public:
    virtual ~FormFactoryBase_142b6b4b0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSAcousticSpace;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6b4b0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSAcousticSpace (form type 19).
extern ConcreteFormFactory<BGSAcousticSpace, 19> DAT_1436eb5a8;

// Destroys the global factory at shutdown.
void FUN_142b6b4b0()
{
    DAT_1436eb5a8.ConcreteFormFactory<BGSAcousticSpace, 19>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6b4b0

// @f4 0x142b6b4f0
namespace f4m_142b6b4f0 {
// src: PC_PDB_2019 0x1429cf5e0: bDebugCameraPathSelection. One definition, two functions: its dynamic initializer 0x1429cf5e0 and its atexit
// destructor 0x142b6b4f0.
SettingT<INISettingCollection> bDebugCameraPathSelection("bDebugCameraPathSelection:Camera", false);
}   // namespace f4m_142b6b4f0

// @f4 0x142b6b530
namespace f4m_142b6b530 {
// Destroys the global ConcreteFormFactory<BGSCameraPath, 100>: clears the factory slot of form type 100 (0x64), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6b530 {
public:
    virtual ~FormFactoryBase_142b6b530() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSCameraPath;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6b530 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSCameraPath (form type 100).
extern ConcreteFormFactory<BGSCameraPath, 100> DAT_1436eb6b0;

// Destroys the global factory at shutdown.
void FUN_142b6b530()
{
    DAT_1436eb6b0.ConcreteFormFactory<BGSCameraPath, 100>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6b530

// @f4 0x142b6b640
namespace f4m_142b6b640 {
// src: PC_PDB_2019 0x1429cf7a0: bCameraShotAllowDeadzone. One definition, two functions: its dynamic initializer 0x1429cf7a0 and its atexit
// destructor 0x142b6b640.
SettingT<GameSettingCollection> bCameraShotAllowDeadzone("bCameraShotAllowDeadzone", true);
}   // namespace f4m_142b6b640

// @f4 0x142b6b680
namespace f4m_142b6b680 {
// src: PC_PDB_2019 0x1429cf820: fCameraShotActorRadiusStrength. One definition, two functions: its dynamic initializer 0x1429cf820 and its atexit
// destructor 0x142b6b680.
SettingT<GameSettingCollection> fCameraShotActorRadiusStrength("fCameraShotActorRadiusStrength", 0.8f);
}   // namespace f4m_142b6b680

// @f4 0x142b6b6c0
namespace f4m_142b6b6c0 {
// src: PC_PDB_2019 0x1429cf890: fCameraShotBaseActorRadiusSpring. One definition, two functions: its dynamic initializer 0x1429cf890 and its atexit
// destructor 0x142b6b6c0.
SettingT<GameSettingCollection> fCameraShotBaseActorRadiusSpring("fCameraShotBaseActorRadiusSpring", 1.0f);
}   // namespace f4m_142b6b6c0

// @f4 0x142b6b700
namespace f4m_142b6b700 {
// src: PC_PDB_2019 0x1429cf900: fCameraShotPitchAdjustDist. One definition, two functions: its dynamic initializer 0x1429cf900 and its atexit
// destructor 0x142b6b700.
SettingT<GameSettingCollection> fCameraShotPitchAdjustDist("fCameraShotPitchAdjustDist", 300.0f);
}   // namespace f4m_142b6b700

// @f4 0x142b6b740
namespace f4m_142b6b740 {
// src: PC_PDB_2019 0x1429cf970: fCameraShotPitchAdjustSpring. One definition, two functions: its dynamic initializer 0x1429cf970 and its atexit
// destructor 0x142b6b740.
SettingT<GameSettingCollection> fCameraShotPitchAdjustSpring("fCameraShotPitchAdjustSpring", 1.0f);
}   // namespace f4m_142b6b740

// @f4 0x142b6b780
namespace f4m_142b6b780 {
// src: PC_PDB_2019 0x1429cf9e0: fCameraShotRotationOffsetSpring. One definition, two functions: its dynamic initializer 0x1429cf9e0 and its atexit
// destructor 0x142b6b780.
SettingT<GameSettingCollection> fCameraShotRotationOffsetSpring("fCameraShotRotationOffsetSpring", 10.0f);
}   // namespace f4m_142b6b780

// @f4 0x142b6b7c0
namespace f4m_142b6b7c0 {
// src: PC_PDB_2019 0x1429cfa50: fCameraShotTargetReferencePosSpring. One definition, two functions: its dynamic initializer 0x1429cfa50 and its atexit
// destructor 0x142b6b7c0.
SettingT<GameSettingCollection> fCameraShotTargetReferencePosSpring("fCameraShotTargetReferencePosSpring", 10.0f);
}   // namespace f4m_142b6b7c0

// @f4 0x142b6b800
namespace f4m_142b6b800 {
// Destroys the global ConcreteFormFactory<BGSCameraShot, 99>: clears the factory slot of form type 99 (0x63), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6b800 {
public:
    virtual ~FormFactoryBase_142b6b800() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSCameraShot;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6b800 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSCameraShot (form type 99).
extern ConcreteFormFactory<BGSCameraShot, 99> DAT_1436eba00;

// Destroys the global factory at shutdown.
void FUN_142b6b800()
{
    DAT_1436eba00.ConcreteFormFactory<BGSCameraShot, 99>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6b800

// @f4 0x142b6b840
namespace f4m_142b6b840 {
// Destroys the global ConcreteFormFactory<BGSCollisionLayer, 136>: clears the factory slot of form type 136 (0x88), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6b840 {
public:
    virtual ~FormFactoryBase_142b6b840() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSCollisionLayer;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6b840 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSCollisionLayer (form type 136).
extern ConcreteFormFactory<BGSCollisionLayer, 136> DAT_1436ebaa8;

// Destroys the global factory at shutdown.
void FUN_142b6b840()
{
    DAT_1436ebaa8.ConcreteFormFactory<BGSCollisionLayer, 136>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6b840

// @f4 0x142b6b870
namespace f4m_142b6b870 {
// Destroys the global ConcreteFormFactory<BGSColorForm, 137>: clears the factory slot of form type 137 (0x89), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6b870 {
public:
    virtual ~FormFactoryBase_142b6b870() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSColorForm;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6b870 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSColorForm (form type 137).
extern ConcreteFormFactory<BGSColorForm, 137> DAT_1436ebb98;

// Destroys the global factory at shutdown.
void FUN_142b6b870()
{
    DAT_1436ebb98.ConcreteFormFactory<BGSColorForm, 137>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6b870

// @f4 0x142b6b9c0
namespace f4m_142b6b9c0 {
// src: PC_PDB_2019 0x1429cfc70: sValidMidairFootsteps. One definition, two functions: its dynamic initializer 0x1429cfc70 and its atexit
// destructor 0x142b6b9c0.
SettingT<GameSettingCollection> sValidMidairFootsteps("sValidMidairFootsteps", "JumpDown,JumpFall,JumpUp,PowerArmorHardLanding");
}   // namespace f4m_142b6b9c0

// @f4 0x142b6ba00
namespace f4m_142b6ba00 {
// Destroys the global ConcreteFormFactory<BGSFootstepSet, 115>: clears the factory slot of form type 115 (0x73), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6ba00 {
public:
    virtual ~FormFactoryBase_142b6ba00() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSFootstepSet;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6ba00 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSFootstepSet (form type 115).
extern ConcreteFormFactory<BGSFootstepSet, 115> DAT_1436eeef0;

// Destroys the global factory at shutdown.
void FUN_142b6ba00()
{
    DAT_1436eeef0.ConcreteFormFactory<BGSFootstepSet, 115>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6ba00

// @f4 0x142b6ba30
namespace f4m_142b6ba30 {
// src: PC_PDB_2019 0x1429cfd00: fDefaultFootstepParticleMaxDist. One definition, two functions: its dynamic initializer 0x1429cfd00 and its atexit
// destructor 0x142b6ba30.
SettingT<GameSettingCollection> fDefaultFootstepParticleMaxDist("fDefaultFootstepParticleMaxDist", 800.0f);
}   // namespace f4m_142b6ba30

// @f4 0x142b6ba70
namespace f4m_142b6ba70 {
// Destroys the global ConcreteFormFactory<BGSImpactData, 103>: clears the factory slot of form type 103 (0x67), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6ba70 {
public:
    virtual ~FormFactoryBase_142b6ba70() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSImpactData;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6ba70 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSImpactData (form type 103).
extern ConcreteFormFactory<BGSImpactData, 103> DAT_1436eeff0;

// Destroys the global factory at shutdown.
void FUN_142b6ba70()
{
    DAT_1436eeff0.ConcreteFormFactory<BGSImpactData, 103>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6ba70

// @f4 0x142b6bad0
namespace f4m_142b6bad0 {
// Destroys the global ConcreteFormFactory<BGSImpactDataSet, 104>: clears the factory slot of form type 104 (0x68), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6bad0 {
public:
    virtual ~FormFactoryBase_142b6bad0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSImpactDataSet;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6bad0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSImpactDataSet (form type 104).
extern ConcreteFormFactory<BGSImpactDataSet, 104> DAT_1436ef0c8;

// Destroys the global factory at shutdown.
void FUN_142b6bad0()
{
    DAT_1436ef0c8.ConcreteFormFactory<BGSImpactDataSet, 104>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6bad0

// @f4 0x142b6bb00
namespace f4m_142b6bb00 {
// Destroys the global ConcreteFormFactory<BGSListForm, 94>: clears the factory slot of form type 94 (0x5e), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6bb00 {
public:
    virtual ~FormFactoryBase_142b6bb00() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSListForm;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6bb00 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSListForm (form type 94).
extern ConcreteFormFactory<BGSListForm, 94> DAT_1436ef188;

// Destroys the global factory at shutdown.
void FUN_142b6bb00()
{
    DAT_1436ef188.ConcreteFormFactory<BGSListForm, 94>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6bb00

// @f4 0x142b6bb40
namespace f4m_142b6bb40 {
// Destroys the global ConcreteFormFactory<BGSMaterialObject, 130>: clears the factory slot of form type 130 (0x82), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6bb40 {
public:
    virtual ~FormFactoryBase_142b6bb40() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSMaterialObject;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6bb40 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSMaterialObject (form type 130).
extern ConcreteFormFactory<BGSMaterialObject, 130> DAT_1436ef230;

// Destroys the global factory at shutdown.
void FUN_142b6bb40()
{
    DAT_1436ef230.ConcreteFormFactory<BGSMaterialObject, 130>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6bb40

// @f4 0x142b6bb80
namespace f4m_142b6bb80 {
// Destroys the global ConcreteFormFactory<BGSMaterialType, 102>: clears the factory slot of form type 102 (0x66), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6bb80 {
public:
    virtual ~FormFactoryBase_142b6bb80() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSMaterialType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6bb80 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSMaterialType (form type 102).
extern ConcreteFormFactory<BGSMaterialType, 102> DAT_1436ef368;

// Destroys the global factory at shutdown.
void FUN_142b6bb80()
{
    DAT_1436ef368.ConcreteFormFactory<BGSMaterialType, 102>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6bb80

// @f4 0x142b6bbb0
namespace f4m_142b6bbb0 {
// Destroys the global ConcreteFormFactory<BGSMenuIcon, 10>: clears the factory slot of form type 10 (0xa), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6bbb0 {
public:
    virtual ~FormFactoryBase_142b6bbb0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSMenuIcon;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6bbb0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSMenuIcon (form type 10).
extern ConcreteFormFactory<BGSMenuIcon, 10> DAT_1436ef428;

// Destroys the global factory at shutdown.
void FUN_142b6bbb0()
{
    DAT_1436ef428.ConcreteFormFactory<BGSMenuIcon, 10>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6bbb0

// @f4 0x142b6bbe0
namespace f4m_142b6bbe0 {
// src: PC_PDB_2019 0x1429cff40: iMessageBoxMaxItems. One definition, two functions: its dynamic initializer 0x1429cff40 and its atexit
// destructor 0x142b6bbe0.
SettingT<GameSettingCollection> iMessageBoxMaxItems("iMessageBoxMaxItems", 10);
}   // namespace f4m_142b6bbe0

// @f4 0x142b6bc20
namespace f4m_142b6bc20 {
// Destroys the global ConcreteFormFactory<BGSMessage, 108>: clears the factory slot of form type 108 (0x6c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6bc20 {
public:
    virtual ~FormFactoryBase_142b6bc20() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSMessage;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6bc20 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSMessage (form type 108).
extern ConcreteFormFactory<BGSMessage, 108> DAT_1436ef520;

// Destroys the global factory at shutdown.
void FUN_142b6bc20()
{
    DAT_1436ef520.ConcreteFormFactory<BGSMessage, 108>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6bc20

// @f4 0x142b6be50
namespace f4m_142b6be50 {
// Destroys the global ConcreteFormFactory<BGSMusicType, 113>: clears the factory slot of form type 113 (0x71), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6be50 {
public:
    virtual ~FormFactoryBase_142b6be50() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSMusicType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6be50 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSMusicType (form type 113).
extern ConcreteFormFactory<BGSMusicType, 113> DAT_1436efcf0;

// Destroys the global factory at shutdown.
void FUN_142b6be50()
{
    DAT_1436efcf0.ConcreteFormFactory<BGSMusicType, 113>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6be50

// @f4 0x142b6bec0
namespace f4m_142b6bec0 {
// Destroys the global ConcreteFormFactory<BGSReverbParameters, 138>: clears the factory slot of form type 138 (0x8a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6bec0 {
public:
    virtual ~FormFactoryBase_142b6bec0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSReverbParameters;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6bec0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSReverbParameters (form type 138).
extern ConcreteFormFactory<BGSReverbParameters, 138> DAT_1436efdc8;

// Destroys the global factory at shutdown.
void FUN_142b6bec0()
{
    DAT_1436efdc8.ConcreteFormFactory<BGSReverbParameters, 138>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6bec0

// @f4 0x142b6bf40
namespace f4m_142b6bf40 {
// Destroys the global ConcreteFormFactory<BGSSoundCategory, 134>: clears the factory slot of form type 134 (0x86), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6bf40 {
public:
    virtual ~FormFactoryBase_142b6bf40() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSSoundCategory;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6bf40 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSSoundCategory (form type 134).
extern ConcreteFormFactory<BGSSoundCategory, 134> DAT_1436efed8;

// Destroys the global factory at shutdown.
void FUN_142b6bf40()
{
    DAT_1436efed8.ConcreteFormFactory<BGSSoundCategory, 134>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6bf40

// @f4 0x142b6bf80
namespace f4m_142b6bf80 {
// Destroys the global ConcreteFormFactory<BGSSoundDescriptorForm, 132>: clears the factory slot of form type 132 (0x84), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6bf80 {
public:
    virtual ~FormFactoryBase_142b6bf80() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSSoundDescriptorForm;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6bf80 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSSoundDescriptorForm (form type 132).
extern ConcreteFormFactory<BGSSoundDescriptorForm, 132> DAT_1436effb8;

// Destroys the global factory at shutdown.
void FUN_142b6bf80()
{
    DAT_1436effb8.ConcreteFormFactory<BGSSoundDescriptorForm, 132>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6bf80

// @f4 0x142b6bfc0
namespace f4m_142b6bfc0 {
// Destroys the global ConcreteFormFactory<BGSSoundOutput, 135>: clears the factory slot of form type 135 (0x87), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6bfc0 {
public:
    virtual ~FormFactoryBase_142b6bfc0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSSoundOutput;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6bfc0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSSoundOutput (form type 135).
extern ConcreteFormFactory<BGSSoundOutput, 135> DAT_1436f00f0;

// Destroys the global factory at shutdown.
void FUN_142b6bfc0()
{
    DAT_1436f00f0.ConcreteFormFactory<BGSSoundOutput, 135>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6bfc0
