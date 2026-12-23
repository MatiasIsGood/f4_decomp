// src/f4staging/f4blk_142a80000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a84260
namespace f4m_142a84260 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bcc510();
extern "C" uint8_t DAT_14377dd00[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a84260() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14377dd00);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bcc510);
}
}   // namespace f4m_142a84260

// @f4 0x142a84920
namespace f4m_142a84920 {
// src: PC_PDB_2019 0x142a84920: fPipboyGridMoveSpeed. One definition, two functions: its dynamic initializer 0x142a84920 and its atexit
// destructor 0x142bcc860.
SettingT<INISettingCollection> fPipboyGridMoveSpeed("fPipboyGridMoveSpeed:Pipboy", 600.0f);
}   // namespace f4m_142a84920

// @f4 0x142a84a00
namespace f4m_142a84a00 {
// src: PC_PDB_2019 0x142a84a00: fPipboyGridZoomWheelSpeed. One definition, two functions: its dynamic initializer 0x142a84a00 and its atexit
// destructor 0x142bcc8e0.
SettingT<INISettingCollection> fPipboyGridZoomWheelSpeed("fPipboyGridZoomWheelSpeed:Pipboy", 2.0f);
}   // namespace f4m_142a84a00

// @f4 0x142a84d80
namespace f4m_142a84d80 {
// src: PC_PDB_2019 0x142a84d80: fGamepadCursorSpeedLooksMenu_G. One definition, two functions: its dynamic initializer 0x142a84d80 and its atexit
// destructor 0x142bccb30.
SettingT<INISettingCollection> fGamepadCursorSpeedLooksMenu_G("fGamepadCursorSpeedLooksMenu_G:Interface", 650.0f);
}   // namespace f4m_142a84d80

// @f4 0x142a84e60
namespace f4m_142a84e60 {
// src: PC_PDB_2019 0x142a84e60: fLooksMenuBoneTintColorB. One definition, two functions: its dynamic initializer 0x142a84e60 and its atexit
// destructor 0x142bccbb0.
SettingT<INISettingCollection> fLooksMenuBoneTintColorB("fLooksMenuBoneTintColorB:Interface", 0.0f);
}   // namespace f4m_142a84e60

// @f4 0x142a84ed0
namespace f4m_142a84ed0 {
// src: PC_PDB_2019 0x142a84ed0: fLooksMenuBoneTintColorG. One definition, two functions: its dynamic initializer 0x142a84ed0 and its atexit
// destructor 0x142bccbf0.
SettingT<INISettingCollection> fLooksMenuBoneTintColorG("fLooksMenuBoneTintColorG:Interface", 1.0f);
}   // namespace f4m_142a84ed0

// @f4 0x142a84f40
namespace f4m_142a84f40 {
// src: PC_PDB_2019 0x142a84f40: fLooksMenuBoneTintColorR. One definition, two functions: its dynamic initializer 0x142a84f40 and its atexit
// destructor 0x142bccc30.
SettingT<INISettingCollection> fLooksMenuBoneTintColorR("fLooksMenuBoneTintColorR:Interface", 0.0f);
}   // namespace f4m_142a84f40

// @f4 0x142a84fb0
namespace f4m_142a84fb0 {
// src: PC_PDB_2019 0x142a84fb0: fLooksMenuBoneTintPulseRate. One definition, two functions: its dynamic initializer 0x142a84fb0 and its atexit
// destructor 0x142bccc70.
SettingT<INISettingCollection> fLooksMenuBoneTintPulseRate("fLooksMenuBoneTintPulseRate:Interface", 0.005f);
}   // namespace f4m_142a84fb0
