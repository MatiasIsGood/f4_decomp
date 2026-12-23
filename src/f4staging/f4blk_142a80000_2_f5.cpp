// src/f4staging/f4blk_142a80000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a82090
namespace f4m_142a82090 {
// src: PC_PDB_2019 0x142a82090: fLongRangeUICameraFarDistance. One definition, two functions: its dynamic initializer 0x142a82090 and its atexit
// destructor 0x142bcb5b0.
SettingT<INISettingCollection> fLongRangeUICameraFarDistance("fLongRangeUICameraFarDistance:Interface", 25000.0f);
}   // namespace f4m_142a82090

// @f4 0x142a82100
namespace f4m_142a82100 {
// src: PC_PDB_2019 0x142a82100: fLongRangeUICameraNearDistance. One definition, two functions: its dynamic initializer 0x142a82100 and its atexit
// destructor 0x142bcb5f0.
SettingT<INISettingCollection> fLongRangeUICameraNearDistance("fLongRangeUICameraNearDistance:Interface", 100.0f);
}   // namespace f4m_142a82100

// @f4 0x142a82170
namespace f4m_142a82170 {
// src: PC_PDB_2019 0x142a82170: fUICameraFarDistance. One definition, two functions: its dynamic initializer 0x142a82170 and its atexit
// destructor 0x142bcb630.
SettingT<INISettingCollection> fUICameraFarDistance("fUICameraFarDistance:Interface", 15000.0f);
}   // namespace f4m_142a82170

// @f4 0x142a821e0
namespace f4m_142a821e0 {
// src: PC_PDB_2019 0x142a821e0: fUICameraNearDistance. One definition, two functions: its dynamic initializer 0x142a821e0 and its atexit
// destructor 0x142bcb670.
SettingT<INISettingCollection> fUICameraNearDistance("fUICameraNearDistance:Interface", 15.0f);
}   // namespace f4m_142a821e0

// @f4 0x142a82250
namespace f4m_142a82250 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bcb6b0();
extern "C" uint8_t DAT_14377c760[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a82250() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14377c760);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bcb6b0);
}
}   // namespace f4m_142a82250

// @f4 0x142a82da0
namespace f4m_142a82da0 {
// src: PC_PDB_2019 0x142a82da0: fContainer3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142a82da0 and its atexit
// destructor 0x142bcbb90.
SettingT<INISettingCollection> fContainer3DItemScreenPosX("fContainer3DItemScreenPosX:Interface", 0.5f);
}   // namespace f4m_142a82da0

// @f4 0x142a82e10
namespace f4m_142a82e10 {
// src: PC_PDB_2019 0x142a82e10: fContainer3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142a82e10 and its atexit
// destructor 0x142bcbbd0.
SettingT<INISettingCollection> fContainer3DItemScreenPosY("fContainer3DItemScreenPosY:Interface", 0.35f);
}   // namespace f4m_142a82e10

// @f4 0x142a82e80
namespace f4m_142a82e80 {
// src: PC_PDB_2019 0x142a82e80: fContainerMenu_MaxZoomDistance. One definition, two functions: its dynamic initializer 0x142a82e80 and its atexit
// destructor 0x142bcbc10.
SettingT<INISettingCollection> fContainerMenu_MaxZoomDistance("fContainerMenu_MaxZoomDistance:Interface", 40.0f);
}   // namespace f4m_142a82e80

// @f4 0x142a82ef0
namespace f4m_142a82ef0 {
// src: PC_PDB_2019 0x142a82ef0: fContainerMenu_MinZoomDistance. One definition, two functions: its dynamic initializer 0x142a82ef0 and its atexit
// destructor 0x142bcbc50.
SettingT<INISettingCollection> fContainerMenu_MinZoomDistance("fContainerMenu_MinZoomDistance:Interface", -40.0f);
}   // namespace f4m_142a82ef0

// @f4 0x142a82f60
namespace f4m_142a82f60 {
// src: PC_PDB_2019 0x142a82f60: fContainerMenu_ThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142a82f60 and its atexit
// destructor 0x142bcbc90.
SettingT<INISettingCollection> fContainerMenu_ThumbstickAxisMin("fContainerMenu_ThumbstickMin:Interface", 0.35f);
}   // namespace f4m_142a82f60

// @f4 0x142a82fd0
namespace f4m_142a82fd0 {
// src: PC_PDB_2019 0x142a82fd0: fContainerMenu_ThumbstickToZoomSpeed. One definition, two functions: its dynamic initializer 0x142a82fd0 and its atexit
// destructor 0x142bcbcd0.
SettingT<INISettingCollection> fContainerMenu_ThumbstickToZoomSpeed("fContainerMenu_ThumbstickToZoomSpeed:Interface", 35.0f);
}   // namespace f4m_142a82fd0
