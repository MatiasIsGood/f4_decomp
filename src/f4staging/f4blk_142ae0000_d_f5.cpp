// src/f4staging/f4blk_142ae0000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aed190
namespace f4m_142aed190 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bfd660();
extern "C" uint8_t DAT_143846308[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aed190() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143846308);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bfd660);
}
}   // namespace f4m_142aed190

// @f4 0x142aed200
namespace f4m_142aed200 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bfd6a0();
extern "C" uint8_t DAT_1438462f0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aed200() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438462f0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bfd6a0);
}
}   // namespace f4m_142aed200

// @f4 0x142aed760
namespace f4m_142aed760 {
// src: PC_PDB_2019 0x142aed760: fDirectionalDeadzone. One definition, two functions: its dynamic initializer 0x142aed760 and its atexit
// destructor 0x142bfda10.
SettingT<INISettingCollection> fDirectionalDeadzone("fDirectionalDeadzone:Controls", 0.5f);
}   // namespace f4m_142aed760

// @f4 0x142aed920
namespace f4m_142aed920 {
// src: PC_PDB_2019 0x142aed920: fRThumbDeadzone_G. One definition, two functions: its dynamic initializer 0x142aed920 and its atexit
// destructor 0x142bfdb10.
SettingT<INISettingCollection> fRThumbDeadzone_G("fRThumbDeadzone:Controls", 0.25f);
}   // namespace f4m_142aed920

// @f4 0x142aed990
namespace f4m_142aed990 {
// src: PC_PDB_2019 0x142aed990: fThumbstickRepeatLong. One definition, two functions: its dynamic initializer 0x142aed990 and its atexit
// destructor 0x142bfdb50.
SettingT<INISettingCollection> fThumbstickRepeatLong("fThumbstickRepeatLong:Controls", 0.5f);
}   // namespace f4m_142aed990

// @f4 0x142aeda00
namespace f4m_142aeda00 {
// src: PC_PDB_2019 0x142aeda00: fThumbstickRepeatShort. One definition, two functions: its dynamic initializer 0x142aeda00 and its atexit
// destructor 0x142bfdb90.
SettingT<INISettingCollection> fThumbstickRepeatShort("fThumbstickRepeatShort:Controls", 0.1f);
}   // namespace f4m_142aeda00

// @f4 0x142aeda70
namespace f4m_142aeda70 {
// src: PC_PDB_2019 0x142aeda70: fTriggerDeadzone_G. One definition, two functions: its dynamic initializer 0x142aeda70 and its atexit
// destructor 0x142bfdbd0.
SettingT<INISettingCollection> fTriggerDeadzone_G("fTriggerDeadzone:Controls", 0.05f);
}   // namespace f4m_142aeda70
