// src/f4staging/f4blk_1429c0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429cd5b0
namespace f4m_1429cd5b0 {
// src: PC_PDB_2019 0x1429cd5b0: bLeveledCreaturesAreMarkers. One definition, two functions: its dynamic initializer 0x1429cd5b0 and its atexit
// destructor 0x142b69c20.
SettingT<INISettingCollection> bLeveledCreaturesAreMarkers("bLeveledCreaturesAreMarkers:General", true);
}   // namespace f4m_1429cd5b0

// @f4 0x1429cd610
namespace f4m_1429cd610 {
// src: PC_PDB_2019 0x1429cd610: bPreventHavokAddAll. One definition, two functions: its dynamic initializer 0x1429cd610 and its atexit
// destructor 0x142b69c60.
SettingT<INISettingCollection> bPreventHavokAddAll("bPreventHavokAddAll:HAVOK", false);
}   // namespace f4m_1429cd610

// @f4 0x1429cd670
namespace f4m_1429cd670 {
// src: PC_PDB_2019 0x1429cd670: bPreventHavokAddClutter. One definition, two functions: its dynamic initializer 0x1429cd670 and its atexit
// destructor 0x142b69ca0.
SettingT<INISettingCollection> bPreventHavokAddClutter("bPreventHavokAddClutter:HAVOK", false);
}   // namespace f4m_1429cd670

// @f4 0x1429cd790
namespace f4m_1429cd790 {
// src: PC_PDB_2019 0x1429cd790: fDogmeatAttachWEAPRotX. One definition, two functions: its dynamic initializer 0x1429cd790 and its atexit
// destructor 0x142b69e20.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotX("fDogmeatAttachWEAPRotX", 0.0f);
}   // namespace f4m_1429cd790

// @f4 0x1429cd800
namespace f4m_1429cd800 {
// src: PC_PDB_2019 0x1429cd800: fDogmeatAttachWEAPRotY. One definition, two functions: its dynamic initializer 0x1429cd800 and its atexit
// destructor 0x142b69e60.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotY("fDogmeatAttachWEAPRotY", 90.0f);
}   // namespace f4m_1429cd800

// @f4 0x1429cd870
namespace f4m_1429cd870 {
// src: PC_PDB_2019 0x1429cd870: fDogmeatAttachWEAPRotZ. One definition, two functions: its dynamic initializer 0x1429cd870 and its atexit
// destructor 0x142b69ea0.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotZ("fDogmeatAttachWEAPRotZ", 90.0f);
}   // namespace f4m_1429cd870

// @f4 0x1429cd920
namespace f4m_1429cd920 {
// src: PC_PDB_2019 0x1429cd920: fPrimitiveAlphaAcousticSpace. One definition, two functions: its dynamic initializer 0x1429cd920 and its atexit
// destructor 0x142b69ee0.
SettingT<INISettingCollection> fPrimitiveAlphaAcousticSpace("fPrimitiveAlphaAcousticSpace:Graphics", 0.15f);
}   // namespace f4m_1429cd920

// @f4 0x1429cd990
namespace f4m_1429cd990 {
// src: PC_PDB_2019 0x1429cd990: fPrimitiveAlphaActivator. One definition, two functions: its dynamic initializer 0x1429cd990 and its atexit
// destructor 0x142b69f20.
SettingT<INISettingCollection> fPrimitiveAlphaActivator("fPrimitiveAlphaActivator:Graphics", 0.15f);
}   // namespace f4m_1429cd990

// @f4 0x1429cda00
namespace f4m_1429cda00 {
// src: PC_PDB_2019 0x1429cda00: fPrimitiveAlphaCollision. One definition, two functions: its dynamic initializer 0x1429cda00 and its atexit
// destructor 0x142b69f60.
SettingT<INISettingCollection> fPrimitiveAlphaCollision("fPrimitiveAlphaCollision:Graphics", 0.15f);
}   // namespace f4m_1429cda00

// @f4 0x1429cda70
namespace f4m_1429cda70 {
// src: PC_PDB_2019 0x1429cda70: fPrimitiveAlphaCurrent. One definition, two functions: its dynamic initializer 0x1429cda70 and its atexit
// destructor 0x142b69fa0.
SettingT<INISettingCollection> fPrimitiveAlphaCurrent("fPrimitiveAlphaCurrent:Graphics", 0.2f);
}   // namespace f4m_1429cda70

// @f4 0x1429cdae0
namespace f4m_1429cdae0 {
// src: PC_PDB_2019 0x1429cdae0: fPrimitiveAlphaDecalVolume. One definition, two functions: its dynamic initializer 0x1429cdae0 and its atexit
// destructor 0x142b69fe0.
SettingT<INISettingCollection> fPrimitiveAlphaDecalVolume("fPrimitiveAlphaDecalVolume:General", 0.2f);
}   // namespace f4m_1429cdae0

// @f4 0x1429cdb50
namespace f4m_1429cdb50 {
// src: PC_PDB_2019 0x1429cdb50: fPrimitiveAlphaLODClipVolume. One definition, two functions: its dynamic initializer 0x1429cdb50 and its atexit
// destructor 0x142b6a020.
SettingT<INISettingCollection> fPrimitiveAlphaLODClipVolume("fPrimitiveAlphaLODClipVolume:Graphics", 0.2f);
}   // namespace f4m_1429cdb50

// @f4 0x1429cdbc0
namespace f4m_1429cdbc0 {
// src: PC_PDB_2019 0x1429cdbc0: fPrimitiveAlphaLight. One definition, two functions: its dynamic initializer 0x1429cdbc0 and its atexit
// destructor 0x142b6a060.
SettingT<INISettingCollection> fPrimitiveAlphaLight("fPrimitiveAlphaLight:Graphics", 0.2f);
}   // namespace f4m_1429cdbc0

// @f4 0x1429cdc30
namespace f4m_1429cdc30 {
// src: PC_PDB_2019 0x1429cdc30: fPrimitiveAlphaMultibound. One definition, two functions: its dynamic initializer 0x1429cdc30 and its atexit
// destructor 0x142b6a0a0.
SettingT<INISettingCollection> fPrimitiveAlphaMultibound("fPrimitiveAlphaMultibound:Graphics", 0.15f);
}   // namespace f4m_1429cdc30

// @f4 0x1429cdca0
namespace f4m_1429cdca0 {
// src: PC_PDB_2019 0x1429cdca0: fPrimitiveAlphaMultiplier. One definition, two functions: its dynamic initializer 0x1429cdca0 and its atexit
// destructor 0x142b6a0e0.
SettingT<INISettingCollection> fPrimitiveAlphaMultiplier("fPrimitiveAlphaMultiplier:General", 2.0f);
}   // namespace f4m_1429cdca0

// @f4 0x1429cdd10
namespace f4m_1429cdd10 {
// src: PC_PDB_2019 0x1429cdd10: fPrimitiveAlphaOcclusion. One definition, two functions: its dynamic initializer 0x1429cdd10 and its atexit
// destructor 0x142b6a120.
SettingT<INISettingCollection> fPrimitiveAlphaOcclusion("fPrimitiveAlphaOcclusion:Graphics", 0.15f);
}   // namespace f4m_1429cdd10

// @f4 0x1429cdd80
namespace f4m_1429cdd80 {
// src: PC_PDB_2019 0x1429cdd80: fPrimitiveAlphaPortal. One definition, two functions: its dynamic initializer 0x1429cdd80 and its atexit
// destructor 0x142b6a160.
SettingT<INISettingCollection> fPrimitiveAlphaPortal("fPrimitiveAlphaPortal:Graphics", 0.25f);
}   // namespace f4m_1429cdd80

// @f4 0x1429cddf0
namespace f4m_1429cddf0 {
// src: PC_PDB_2019 0x1429cddf0: fPrimitiveAlphaRoom. One definition, two functions: its dynamic initializer 0x1429cddf0 and its atexit
// destructor 0x142b6a1a0.
SettingT<INISettingCollection> fPrimitiveAlphaRoom("fPrimitiveAlphaRoom:Graphics", 0.2f);
}   // namespace f4m_1429cddf0
