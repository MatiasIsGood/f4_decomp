// src/f4staging/f4blk_142b60000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b69360
namespace f4m_142b69360 {
// src: PC_PDB_2019 0x1429cc4b0: bAllowPluginPreCalcDataWipe. One definition, two functions: its dynamic initializer 0x1429cc4b0 and its atexit
// destructor 0x142b69360.
SettingT<INISettingCollection> bAllowPluginPreCalcDataWipe("bAllowPluginPreCalcDataWipe:General", true);
}   // namespace f4m_142b69360

// @f4 0x142b693a0
namespace f4m_142b693a0 {
// src: PC_PDB_2019 0x1429cc510: bDefaultCOCPlacement. One definition, two functions: its dynamic initializer 0x1429cc510 and its atexit
// destructor 0x142b693a0.
SettingT<INISettingCollection> bDefaultCOCPlacement("bDefaultCOCPlacement:General", false);
}   // namespace f4m_142b693a0

// @f4 0x142b693e0
namespace f4m_142b693e0 {
// src: PC_PDB_2019 0x1429cc570: bUseCombinedObjects. One definition, two functions: its dynamic initializer 0x1429cc570 and its atexit
// destructor 0x142b693e0.
SettingT<INISettingCollection> bUseCombinedObjects("bUseCombinedObjects:General", true);
}   // namespace f4m_142b693e0

// @f4 0x142b69420
namespace f4m_142b69420 {
// src: PC_PDB_2019 0x1429cc5d0: bUseMultibounds. One definition, two functions: its dynamic initializer 0x1429cc5d0 and its atexit
// destructor 0x142b69420.
SettingT<INISettingCollection> bUseMultibounds("bUseMultibounds:General", true);
}   // namespace f4m_142b69420

// @f4 0x142b69500
namespace f4m_142b69500 {
// src: PC_PDB_2019 0x1429cc650: fFlickeringLightDistance. One definition, two functions: its dynamic initializer 0x1429cc650 and its atexit
// destructor 0x142b69500.
SettingT<INISettingCollection> fFlickeringLightDistance("fFlickeringLightDistance:General", 1024.0f);
}   // namespace f4m_142b69500

// @f4 0x142b69540
namespace f4m_142b69540 {
// src: PC_PDB_2019 0x1429cc740: fSmallObjectSize. One definition, two functions: its dynamic initializer 0x1429cc740 and its atexit
// destructor 0x142b69540.
SettingT<INISettingCollection> fSmallObjectSize("fSmallObjectSize:General", 100.0f);
}   // namespace f4m_142b69540

// @f4 0x142b69580
namespace f4m_142b69580 {
// src: PC_PDB_2019 0x1429cc7b0: iMaxAnimatedRefDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc7b0 and its atexit
// destructor 0x142b69580.
SettingT<INISettingCollection> iMaxAnimatedRefDelayFrames("iMaxAnimatedRefDelayFrames:Animation", 1);
}   // namespace f4m_142b69580

// @f4 0x142b695c0
namespace f4m_142b695c0 {
// src: PC_PDB_2019 0x1429cc810: iMaxAnimatedRefPhysicsDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc810 and its atexit
// destructor 0x142b695c0.
SettingT<INISettingCollection> iMaxAnimatedRefPhysicsDelayFrames("iMaxAnimatedRefPhysicsDelayFrames:Animation", 1);
}   // namespace f4m_142b695c0

// @f4 0x142b69600
namespace f4m_142b69600 {
// src: PC_PDB_2019 0x1429cc870: iMinAnimatedRefDelayFrames. One definition, two functions: its dynamic initializer 0x1429cc870 and its atexit
// destructor 0x142b69600.
SettingT<INISettingCollection> iMinAnimatedRefDelayFrames("iMinAnimatedRefDelayFrames:Animation", 1);
}   // namespace f4m_142b69600

// @f4 0x142b69640
namespace f4m_142b69640 {
// src: PC_PDB_2019 0x1429cc8d0: iNumCellWorldExtents. One definition, two functions: its dynamic initializer 0x1429cc8d0 and its atexit
// destructor 0x142b69640.
SettingT<INISettingCollection> iNumCellWorldExtents("iNumCellWorldExtents:Havok", 128);
}   // namespace f4m_142b69640

// @f4 0x142b696d0
namespace f4m_142b696d0 {
// Destroys the global ConcreteFormFactory<TESObjectCELL, 63>: clears the factory slot of form type 63 (0x3f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b696d0 {
public:
    virtual ~FormFactoryBase_142b696d0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESObjectCELL;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b696d0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESObjectCELL (form type 63).
extern ConcreteFormFactory<TESObjectCELL, 63> DAT_1436e9d00;

// Destroys the global factory at shutdown.
void FUN_142b696d0()
{
    DAT_1436e9d00.ConcreteFormFactory<TESObjectCELL, 63>::~ConcreteFormFactory();
}
}   // namespace f4m_142b696d0

// @f4 0x142b69700
namespace f4m_142b69700 {
// src: PC_PDB_2019 0x1429cc9f0: uDefaultCombinedObjectLevelsXY. One definition, two functions: its dynamic initializer 0x1429cc9f0 and its atexit
// destructor 0x142b69700.
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsXY("uDefaultCombinedObjectLevelsXY:General", 2u);
}   // namespace f4m_142b69700

// @f4 0x142b69740
namespace f4m_142b69740 {
// src: PC_PDB_2019 0x1429cca50: uDefaultCombinedObjectLevelsZ. One definition, two functions: its dynamic initializer 0x1429cca50 and its atexit
// destructor 0x142b69740.
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsZ("uDefaultCombinedObjectLevelsZ:General", 4u);
}   // namespace f4m_142b69740

// @f4 0x142b69780
namespace f4m_142b69780 {
// src: PC_PDB_2019 0x1429ccab0: uDistantObjectExtraHideDelayMS. One definition, two functions: its dynamic initializer 0x1429ccab0 and its atexit
// destructor 0x142b69780.
SettingT<INISettingCollection> uDistantObjectExtraHideDelayMS("uDistantObjectExtraHideDelayMS:LOD", 0u);
}   // namespace f4m_142b69780

// @f4 0x142b69c20
namespace f4m_142b69c20 {
// src: PC_PDB_2019 0x1429cd5b0: bLeveledCreaturesAreMarkers. One definition, two functions: its dynamic initializer 0x1429cd5b0 and its atexit
// destructor 0x142b69c20.
SettingT<INISettingCollection> bLeveledCreaturesAreMarkers("bLeveledCreaturesAreMarkers:General", true);
}   // namespace f4m_142b69c20

// @f4 0x142b69c60
namespace f4m_142b69c60 {
// src: PC_PDB_2019 0x1429cd610: bPreventHavokAddAll. One definition, two functions: its dynamic initializer 0x1429cd610 and its atexit
// destructor 0x142b69c60.
SettingT<INISettingCollection> bPreventHavokAddAll("bPreventHavokAddAll:HAVOK", false);
}   // namespace f4m_142b69c60

// @f4 0x142b69ca0
namespace f4m_142b69ca0 {
// src: PC_PDB_2019 0x1429cd670: bPreventHavokAddClutter. One definition, two functions: its dynamic initializer 0x1429cd670 and its atexit
// destructor 0x142b69ca0.
SettingT<INISettingCollection> bPreventHavokAddClutter("bPreventHavokAddClutter:HAVOK", false);
}   // namespace f4m_142b69ca0

// @f4 0x142b69e20
namespace f4m_142b69e20 {
// src: PC_PDB_2019 0x1429cd790: fDogmeatAttachWEAPRotX. One definition, two functions: its dynamic initializer 0x1429cd790 and its atexit
// destructor 0x142b69e20.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotX("fDogmeatAttachWEAPRotX", 0.0f);
}   // namespace f4m_142b69e20

// @f4 0x142b69e60
namespace f4m_142b69e60 {
// src: PC_PDB_2019 0x1429cd800: fDogmeatAttachWEAPRotY. One definition, two functions: its dynamic initializer 0x1429cd800 and its atexit
// destructor 0x142b69e60.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotY("fDogmeatAttachWEAPRotY", 90.0f);
}   // namespace f4m_142b69e60

// @f4 0x142b69ea0
namespace f4m_142b69ea0 {
// src: PC_PDB_2019 0x1429cd870: fDogmeatAttachWEAPRotZ. One definition, two functions: its dynamic initializer 0x1429cd870 and its atexit
// destructor 0x142b69ea0.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotZ("fDogmeatAttachWEAPRotZ", 90.0f);
}   // namespace f4m_142b69ea0

// @f4 0x142b69ee0
namespace f4m_142b69ee0 {
// src: PC_PDB_2019 0x1429cd920: fPrimitiveAlphaAcousticSpace. One definition, two functions: its dynamic initializer 0x1429cd920 and its atexit
// destructor 0x142b69ee0.
SettingT<INISettingCollection> fPrimitiveAlphaAcousticSpace("fPrimitiveAlphaAcousticSpace:Graphics", 0.15f);
}   // namespace f4m_142b69ee0

// @f4 0x142b69f20
namespace f4m_142b69f20 {
// src: PC_PDB_2019 0x1429cd990: fPrimitiveAlphaActivator. One definition, two functions: its dynamic initializer 0x1429cd990 and its atexit
// destructor 0x142b69f20.
SettingT<INISettingCollection> fPrimitiveAlphaActivator("fPrimitiveAlphaActivator:Graphics", 0.15f);
}   // namespace f4m_142b69f20

// @f4 0x142b69f60
namespace f4m_142b69f60 {
// src: PC_PDB_2019 0x1429cda00: fPrimitiveAlphaCollision. One definition, two functions: its dynamic initializer 0x1429cda00 and its atexit
// destructor 0x142b69f60.
SettingT<INISettingCollection> fPrimitiveAlphaCollision("fPrimitiveAlphaCollision:Graphics", 0.15f);
}   // namespace f4m_142b69f60

// @f4 0x142b69fa0
namespace f4m_142b69fa0 {
// src: PC_PDB_2019 0x1429cda70: fPrimitiveAlphaCurrent. One definition, two functions: its dynamic initializer 0x1429cda70 and its atexit
// destructor 0x142b69fa0.
SettingT<INISettingCollection> fPrimitiveAlphaCurrent("fPrimitiveAlphaCurrent:Graphics", 0.2f);
}   // namespace f4m_142b69fa0

// @f4 0x142b69fe0
namespace f4m_142b69fe0 {
// src: PC_PDB_2019 0x1429cdae0: fPrimitiveAlphaDecalVolume. One definition, two functions: its dynamic initializer 0x1429cdae0 and its atexit
// destructor 0x142b69fe0.
SettingT<INISettingCollection> fPrimitiveAlphaDecalVolume("fPrimitiveAlphaDecalVolume:General", 0.2f);
}   // namespace f4m_142b69fe0
