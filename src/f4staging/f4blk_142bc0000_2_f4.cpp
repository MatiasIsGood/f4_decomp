// src/f4staging/f4blk_142bc0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bc2010
namespace f4m_142bc2010 {
// src: PC_PDB_2019 0x142a6b130: iStoryManagerLoggingEvent. One definition, two functions: its dynamic initializer 0x142a6b130 and its atexit
// destructor 0x142bc2010.
SettingT<INIPrefSettingCollection> iStoryManagerLoggingEvent("iStoryManagerLoggingEvent:General", -1);
}   // namespace f4m_142bc2010

// @f4 0x142bc2050
namespace f4m_142bc2050 {
// Destroys the global ConcreteFormFactory<BGSStoryManagerBranchNode, 116>: clears the factory slot of form type 116 (0x74), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142bc2050 {
public:
    virtual ~FormFactoryBase_142bc2050() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSStoryManagerBranchNode;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142bc2050 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSStoryManagerBranchNode (form type 116).
extern ConcreteFormFactory<BGSStoryManagerBranchNode, 116> DAT_14374ae80;

// Destroys the global factory at shutdown.
void FUN_142bc2050()
{
    DAT_14374ae80.ConcreteFormFactory<BGSStoryManagerBranchNode, 116>::~ConcreteFormFactory();
}
}   // namespace f4m_142bc2050

// @f4 0x142bc2080
namespace f4m_142bc2080 {
// Destroys the global ConcreteFormFactory<BGSStoryManagerEventNode, 118>: clears the factory slot of form type 118 (0x76), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142bc2080 {
public:
    virtual ~FormFactoryBase_142bc2080() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSStoryManagerEventNode;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142bc2080 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSStoryManagerEventNode (form type 118).
extern ConcreteFormFactory<BGSStoryManagerEventNode, 118> DAT_14374aee0;

// Destroys the global factory at shutdown.
void FUN_142bc2080()
{
    DAT_14374aee0.ConcreteFormFactory<BGSStoryManagerEventNode, 118>::~ConcreteFormFactory();
}
}   // namespace f4m_142bc2080

// @f4 0x142bc2150
namespace f4m_142bc2150 {
// Destroys the global ConcreteFormFactory<BGSStoryManagerQuestNode, 117>: clears the factory slot of form type 117 (0x75), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142bc2150 {
public:
    virtual ~FormFactoryBase_142bc2150() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSStoryManagerQuestNode;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142bc2150 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for BGSStoryManagerQuestNode (form type 117).
extern ConcreteFormFactory<BGSStoryManagerQuestNode, 117> DAT_14374b008;

// Destroys the global factory at shutdown.
void FUN_142bc2150()
{
    DAT_14374b008.ConcreteFormFactory<BGSStoryManagerQuestNode, 117>::~ConcreteFormFactory();
}
}   // namespace f4m_142bc2150

// @f4 0x142bc2710
namespace f4m_142bc2710 {
// src: PC_PDB_2019 0x142a6c200: strPlayerCharacterBehavior1stPGraphName. One definition, two functions: its dynamic initializer 0x142a6c200 and its atexit
// destructor 0x142bc2710.
SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphName("strPlayerCharacterBehavior1stPGraphName:Animation", "FirstPersonBase.hkx");
}   // namespace f4m_142bc2710

// @f4 0x142bc2750
namespace f4m_142bc2750 {
// src: PC_PDB_2019 0x142a6c260: strPlayerCharacterBehavior1stPGraphPathAddition. One definition, two functions: its dynamic initializer 0x142a6c260 and its atexit
// destructor 0x142bc2750.
SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphPathAddition("strPlayerCharacterBehavior1stPGraphPathAddition:Animation", "_1stPerson\\");
}   // namespace f4m_142bc2750

// @f4 0x142bc29c0
namespace f4m_142bc29c0 {
// src: PC_PDB_2019 0x142a6c6c0: bDisplayMarkWarningS. One definition, two functions: its dynamic initializer 0x142a6c6c0 and its atexit
// destructor 0x142bc29c0.
SettingT<INISettingCollection> bDisplayMarkWarningS("bDisplayMarkWarning:Animation", false);
}   // namespace f4m_142bc29c0

// @f4 0x142bc2a00
namespace f4m_142bc2a00 {
// src: PC_PDB_2019 0x142a6c780: fMaxTimeToMarkSecS. One definition, two functions: its dynamic initializer 0x142a6c780 and its atexit
// destructor 0x142bc2a00.
SettingT<INISettingCollection> fMaxTimeToMarkSecS("fMaxTimeToMarkSec:Animation", 3.0f);
}   // namespace f4m_142bc2a00

// @f4 0x142bc2c60
namespace f4m_142bc2c60 {
// src: PC_PDB_2019 0x142a6ccc0: fActorFadeOutBoundMax. One definition, two functions: its dynamic initializer 0x142a6ccc0 and its atexit
// destructor 0x142bc2c60.
SettingT<INISettingCollection> fActorFadeOutBoundMax("fActorFadeOutBoundMax:Camera", 100.0f);
}   // namespace f4m_142bc2c60

// @f4 0x142bc2ca0
namespace f4m_142bc2ca0 {
// src: PC_PDB_2019 0x142a6cd30: fActorFadeOutLimit_G. One definition, two functions: its dynamic initializer 0x142a6cd30 and its atexit
// destructor 0x142bc2ca0.
SettingT<INISettingCollection> fActorFadeOutLimit_G("fActorFadeOutLimit:Camera", 30.0f);
}   // namespace f4m_142bc2ca0

// @f4 0x142bc2ce0
namespace f4m_142bc2ce0 {
// src: PC_PDB_2019 0x142a6cdc0: fCameraCasterFadeSittingRadius. One definition, two functions: its dynamic initializer 0x142a6cdc0 and its atexit
// destructor 0x142bc2ce0.
SettingT<INISettingCollection> fCameraCasterFadeSittingRadius("fCameraCasterFadeSittingRadius:HAVOK", 45.0f);
}   // namespace f4m_142bc2ce0

// @f4 0x142bc2d20
namespace f4m_142bc2d20 {
// src: PC_PDB_2019 0x142a6ce30: fCameraCollisionRigCastLength. One definition, two functions: its dynamic initializer 0x142a6ce30 and its atexit
// destructor 0x142bc2d20.
SettingT<INISettingCollection> fCameraCollisionRigCastLength("fCameraCollisionRigCastLength:Camera", 150.0f);
}   // namespace f4m_142bc2d20

// @f4 0x142bc2d60
namespace f4m_142bc2d60 {
// src: PC_PDB_2019 0x142a6cea0: fCameraCollisionRigSphereRadius. One definition, two functions: its dynamic initializer 0x142a6cea0 and its atexit
// destructor 0x142bc2d60.
SettingT<INISettingCollection> fCameraCollisionRigSphereRadius("fCameraCollisionRigSphereRadius:Camera", 12.0f);
}   // namespace f4m_142bc2d60

// @f4 0x142bc2da0
namespace f4m_142bc2da0 {
// src: PC_PDB_2019 0x142a6cf10: fCameraCollisionRigSpring. One definition, two functions: its dynamic initializer 0x142a6cf10 and its atexit
// destructor 0x142bc2da0.
SettingT<INISettingCollection> fCameraCollisionRigSpring("fCameraCollisionRigSpring:Camera", 30.0f);
}   // namespace f4m_142bc2da0

// @f4 0x142bc2e70
namespace f4m_142bc2e70 {
// src: PC_PDB_2019 0x142a6d0e0: sCameraShakeFilename_G. One definition, two functions: its dynamic initializer 0x142a6d0e0 and its atexit
// destructor 0x142bc2e70.
SettingT<GameSettingCollection> sCameraShakeFilename_G("sCameraShakeFilename_G", "%s\\Actors\\Character\\CameraShake.nif");
}   // namespace f4m_142bc2e70
