// src/f4staging/f4blk_142ac0000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac9010
namespace f4m_142ac9010 {
// src: PC_PDB_2019 0x142ac9010: fPowerArmorCriticalDamagePercent. One definition, two functions: its dynamic initializer 0x142ac9010 and its atexit
// destructor 0x142bf1fd0.
SettingT<INISettingCollection> fPowerArmorCriticalDamagePercent("fPowerArmorCriticalDamagePercent:Interface", 25.0f);
}   // namespace f4m_142ac9010

// @f4 0x142ac9080
namespace f4m_142ac9080 {
// src: PC_PDB_2019 0x142ac9080: fShadedBackgroundDimFactor. One definition, two functions: its dynamic initializer 0x142ac9080 and its atexit
// destructor 0x142bf2010.
SettingT<INISettingCollection> fShadedBackgroundDimFactor("fShadedBackgroundDimFactor:Interface", 4.5f);
}   // namespace f4m_142ac9080

// @f4 0x142ac9130
namespace f4m_142ac9130 {
// src: PC_PDB_2019 0x142ac9130: fUIPowerArmorGeometry_TranslateX16x10. One definition, two functions: its dynamic initializer 0x142ac9130 and its atexit
// destructor 0x142bf2050.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateX16x10("fUIPowerArmorGeometry_TranslateX:Interface", 0.0f);
}   // namespace f4m_142ac9130

// @f4 0x142ac91a0
namespace f4m_142ac91a0 {
// src: PC_PDB_2019 0x142ac91a0: fUIPowerArmorGeometry_TranslateX. One definition, two functions: its dynamic initializer 0x142ac91a0 and its atexit
// destructor 0x142bf2090.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateX("fUIPowerArmorGeometry_TranslateX:Interface", 0.0f);
}   // namespace f4m_142ac91a0

// @f4 0x142ac9210
namespace f4m_142ac9210 {
// src: PC_PDB_2019 0x142ac9210: fUIPowerArmorGeometry_TranslateY16x10. One definition, two functions: its dynamic initializer 0x142ac9210 and its atexit
// destructor 0x142bf20d0.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateY16x10("fUIPowerArmorGeometry_TranslateY:Interface", 385.0f);
}   // namespace f4m_142ac9210

// @f4 0x142ac92f0
namespace f4m_142ac92f0 {
// src: PC_PDB_2019 0x142ac92f0: fUIPowerArmorGeometry_TranslateZ16x10. One definition, two functions: its dynamic initializer 0x142ac92f0 and its atexit
// destructor 0x142bf2150.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateZ16x10("fUIPowerArmorGeometry_TranslateZ:Interface", -6.5f);
}   // namespace f4m_142ac92f0

// @f4 0x142ac9360
namespace f4m_142ac9360 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bf2190();
extern "C" uint8_t DAT_1438066d0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ac9360() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438066d0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bf2190);
}
}   // namespace f4m_142ac9360
