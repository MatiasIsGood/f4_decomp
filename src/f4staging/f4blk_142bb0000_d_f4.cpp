// src/f4staging/f4blk_142bb0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bbd430
namespace f4m_142bbd430 {
// src: PC_PDB_2019 0x142a63f90: bBackgroundInitializeGeometryDecals. One definition, two functions: its dynamic initializer 0x142a63f90 and its atexit
// destructor 0x142bbd430.
SettingT<INISettingCollection> bBackgroundInitializeGeometryDecals("bBackgroundInitializeGeometryDecals:Decals", true);
}   // namespace f4m_142bbd430

// @f4 0x142bbd5f0
namespace f4m_142bbd5f0 {
// src: PC_PDB_2019 0x142a642d0: fWeaponBloodAlphaToRGBScale. One definition, two functions: its dynamic initializer 0x142a642d0 and its atexit
// destructor 0x142bbd5f0.
SettingT<GameSettingCollection> fWeaponBloodAlphaToRGBScale("fWeaponBloodAlphaToRGBScale", 0.85f);
}   // namespace f4m_142bbd5f0

// @f4 0x142bbd630
namespace f4m_142bbd630 {
// src: PC_PDB_2019 0x142a64340: fWeaponBloodFadeDuration. One definition, two functions: its dynamic initializer 0x142a64340 and its atexit
// destructor 0x142bbd630.
SettingT<GameSettingCollection> fWeaponBloodFadeDuration("fWeaponBloodFadeDuration", 2.0f);
}   // namespace f4m_142bbd630

// @f4 0x142bbd670
namespace f4m_142bbd670 {
// src: PC_PDB_2019 0x142a643b0: fWeaponBloodFalloffThreshold. One definition, two functions: its dynamic initializer 0x142a643b0 and its atexit
// destructor 0x142bbd670.
SettingT<GameSettingCollection> fWeaponBloodFalloffThreshold("fWeaponBloodFalloffThreshold", 0.3f);
}   // namespace f4m_142bbd670

// @f4 0x142bbd6b0
namespace f4m_142bbd6b0 {
// src: PC_PDB_2019 0x142a64420: fWeaponBloodLifetime. One definition, two functions: its dynamic initializer 0x142a64420 and its atexit
// destructor 0x142bbd6b0.
SettingT<GameSettingCollection> fWeaponBloodLifetime("fWeaponBloodLifetime", 10.0f);
}   // namespace f4m_142bbd6b0

// @f4 0x142bbd880
namespace f4m_142bbd880 {
// src: PC_PDB_2019 0x142a64720: bFixPortalEdgeindices. One definition, two functions: its dynamic initializer 0x142a64720 and its atexit
// destructor 0x142bbd880.
SettingT<INISettingCollection> bFixPortalEdgeindices("bFixPortalEdgeindices:NavMeshGeneration", false);
}   // namespace f4m_142bbd880

// @f4 0x142bbd8c0
namespace f4m_142bbd8c0 {
// Destroys the global ConcreteFormFactory<NavMesh, 76>: clears the factory slot of form type 76 (0x4c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142bbd8c0 {
public:
    virtual ~FormFactoryBase_142bbd8c0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class NavMesh;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142bbd8c0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for NavMesh (form type 76).
extern ConcreteFormFactory<NavMesh, 76> DAT_143743ed8;

// Destroys the global factory at shutdown.
void FUN_142bbd8c0()
{
    DAT_143743ed8.ConcreteFormFactory<NavMesh, 76>::~ConcreteFormFactory();
}
}   // namespace f4m_142bbd8c0

// @f4 0x142bbda30
namespace f4m_142bbda30 {
// src: PC_PDB_2019 0x142a649a0: bINIGlobalNavMeshCheck. One definition, two functions: its dynamic initializer 0x142a649a0 and its atexit
// destructor 0x142bbda30.
SettingT<INISettingCollection> bINIGlobalNavMeshCheck("bGlobalNavMeshCheck:NavMeshGeneration", false);
}   // namespace f4m_142bbda30

// @f4 0x142bbda70
namespace f4m_142bbda70 {
// src: PC_PDB_2019 0x142a64a00: bINIGlobalNavMeshCheckDeleteWarningTriangles. One definition, two functions: its dynamic initializer 0x142a64a00 and its atexit
// destructor 0x142bbda70.
SettingT<INISettingCollection> bINIGlobalNavMeshCheckDeleteWarningTriangles("bGlobalNavMeshCheckDeleteWarningTriangles:NavMeshGeneration", false);
}   // namespace f4m_142bbda70

// @f4 0x142bbdd30
namespace f4m_142bbdd30 {
// src: PC_PDB_2019 0x142a64e40: bBackgroundNavmeshUpdate. One definition, two functions: its dynamic initializer 0x142a64e40 and its atexit
// destructor 0x142bbdd30.
SettingT<INISettingCollection> bBackgroundNavmeshUpdate("bBackgroundNavmeshUpdate:Pathfinding", true);
}   // namespace f4m_142bbdd30

// @f4 0x142bbdd70
namespace f4m_142bbdd70 {
// src: PC_PDB_2019 0x142a64ea0: bCutDoors. One definition, two functions: its dynamic initializer 0x142a64ea0 and its atexit
// destructor 0x142bbdd70.
SettingT<INISettingCollection> bCutDoors("bCutDoors:Pathfinding", true);
}   // namespace f4m_142bbdd70

// @f4 0x142bbde30
namespace f4m_142bbde30 {
// src: PC_PDB_2019 0x142a65020: fObstacleUpdateDeltaWhenMoving. One definition, two functions: its dynamic initializer 0x142a65020 and its atexit
// destructor 0x142bbde30.
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenMoving("fObstacleUpdateDeltaWhenMoving:Pathfinding", 1.0f);
}   // namespace f4m_142bbde30

// @f4 0x142bbde70
namespace f4m_142bbde70 {
// src: PC_PDB_2019 0x142a65090: fObstacleUpdateDeltaWhenUnknown. One definition, two functions: its dynamic initializer 0x142a65090 and its atexit
// destructor 0x142bbde70.
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenUnknown("fObstacleUpdateDeltaWhenUnknown:Pathfinding", 5.0f);
}   // namespace f4m_142bbde70
