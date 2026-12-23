// src/f4staging/f4blk_142b60000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b6a020
namespace f4m_142b6a020 {
// src: PC_PDB_2019 0x1429cdb50: fPrimitiveAlphaLODClipVolume. One definition, two functions: its dynamic initializer 0x1429cdb50 and its atexit
// destructor 0x142b6a020.
SettingT<INISettingCollection> fPrimitiveAlphaLODClipVolume("fPrimitiveAlphaLODClipVolume:Graphics", 0.2f);
}   // namespace f4m_142b6a020

// @f4 0x142b6a060
namespace f4m_142b6a060 {
// src: PC_PDB_2019 0x1429cdbc0: fPrimitiveAlphaLight. One definition, two functions: its dynamic initializer 0x1429cdbc0 and its atexit
// destructor 0x142b6a060.
SettingT<INISettingCollection> fPrimitiveAlphaLight("fPrimitiveAlphaLight:Graphics", 0.2f);
}   // namespace f4m_142b6a060

// @f4 0x142b6a0a0
namespace f4m_142b6a0a0 {
// src: PC_PDB_2019 0x1429cdc30: fPrimitiveAlphaMultibound. One definition, two functions: its dynamic initializer 0x1429cdc30 and its atexit
// destructor 0x142b6a0a0.
SettingT<INISettingCollection> fPrimitiveAlphaMultibound("fPrimitiveAlphaMultibound:Graphics", 0.15f);
}   // namespace f4m_142b6a0a0

// @f4 0x142b6a0e0
namespace f4m_142b6a0e0 {
// src: PC_PDB_2019 0x1429cdca0: fPrimitiveAlphaMultiplier. One definition, two functions: its dynamic initializer 0x1429cdca0 and its atexit
// destructor 0x142b6a0e0.
SettingT<INISettingCollection> fPrimitiveAlphaMultiplier("fPrimitiveAlphaMultiplier:General", 2.0f);
}   // namespace f4m_142b6a0e0

// @f4 0x142b6a120
namespace f4m_142b6a120 {
// src: PC_PDB_2019 0x1429cdd10: fPrimitiveAlphaOcclusion. One definition, two functions: its dynamic initializer 0x1429cdd10 and its atexit
// destructor 0x142b6a120.
SettingT<INISettingCollection> fPrimitiveAlphaOcclusion("fPrimitiveAlphaOcclusion:Graphics", 0.15f);
}   // namespace f4m_142b6a120

// @f4 0x142b6a160
namespace f4m_142b6a160 {
// src: PC_PDB_2019 0x1429cdd80: fPrimitiveAlphaPortal. One definition, two functions: its dynamic initializer 0x1429cdd80 and its atexit
// destructor 0x142b6a160.
SettingT<INISettingCollection> fPrimitiveAlphaPortal("fPrimitiveAlphaPortal:Graphics", 0.25f);
}   // namespace f4m_142b6a160

// @f4 0x142b6a1a0
namespace f4m_142b6a1a0 {
// src: PC_PDB_2019 0x1429cddf0: fPrimitiveAlphaRoom. One definition, two functions: its dynamic initializer 0x1429cddf0 and its atexit
// destructor 0x142b6a1a0.
SettingT<INISettingCollection> fPrimitiveAlphaRoom("fPrimitiveAlphaRoom:Graphics", 0.2f);
}   // namespace f4m_142b6a1a0

// @f4 0x142b6a1e0
namespace f4m_142b6a1e0 {
// src: PC_PDB_2019 0x1429cde60: fPrimitiveAlphaSoundEmitter. One definition, two functions: its dynamic initializer 0x1429cde60 and its atexit
// destructor 0x142b6a1e0.
SettingT<INISettingCollection> fPrimitiveAlphaSoundEmitter("fPrimitiveAlphaSoundEmitter:Graphics", 1.0f);
}   // namespace f4m_142b6a1e0

// @f4 0x142b6a400
namespace f4m_142b6a400 {
// src: PC_PDB_2019 0x1429ce110: bFileControllerOnRoot. One definition, two functions: its dynamic initializer 0x1429ce110 and its atexit
// destructor 0x142b6a400.
SettingT<INISettingCollection> bFileControllerOnRoot("bFileControllerOnRoot:TestAllCells", true);
}   // namespace f4m_142b6a400

// @f4 0x142b6aae0
namespace f4m_142b6aae0 {
// src: PC_PDB_2019 0x1429ce550: iCalcLevelAdjustDown. One definition, two functions: its dynamic initializer 0x1429ce550 and its atexit
// destructor 0x142b6aae0.
SettingT<GameSettingCollection> iCalcLevelAdjustDown("iCalcLevelAdjustDown", 1);
}   // namespace f4m_142b6aae0

// @f4 0x142b6ab20
namespace f4m_142b6ab20 {
// src: PC_PDB_2019 0x1429ce5b0: iCalcLevelAdjustUp. One definition, two functions: its dynamic initializer 0x1429ce5b0 and its atexit
// destructor 0x142b6ab20.
SettingT<GameSettingCollection> iCalcLevelAdjustUp("iCalcLevelAdjustUp", 1);
}   // namespace f4m_142b6ab20

// @f4 0x142b6acc0
namespace f4m_142b6acc0 {
// Destroys the global ConcreteFormFactory<TESWaterForm, 87>: clears the factory slot of form type 87 (0x57), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6acc0 {
public:
    virtual ~FormFactoryBase_142b6acc0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESWaterForm;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6acc0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The global factory for TESWaterForm (form type 87).
extern ConcreteFormFactory<TESWaterForm, 87> DAT_1436eaf90;

// Destroys the global factory at shutdown.
void FUN_142b6acc0()
{
    DAT_1436eaf90.ConcreteFormFactory<TESWaterForm, 87>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6acc0

// @f4 0x142b6af50
namespace f4m_142b6af50 {
// src: PC_PDB_2019 0x1429cecc0: fDragonLandingZoneClearRadius. One definition, two functions: its dynamic initializer 0x1429cecc0 and its atexit
// destructor 0x142b6af50.
SettingT<GameSettingCollection> fDragonLandingZoneClearRadius("fDragonLandingZoneClearRadius", 256.0f);
}   // namespace f4m_142b6af50

// @f4 0x142b6af90
namespace f4m_142b6af90 {
// src: PC_PDB_2019 0x1429ced90: iPrefetchCellBufferSize. One definition, two functions: its dynamic initializer 0x1429ced90 and its atexit
// destructor 0x142b6af90.
SettingT<INISettingCollection> iPrefetchCellBufferSize("iPrefetchCellBufferSize:General", 65536);
}   // namespace f4m_142b6af90
