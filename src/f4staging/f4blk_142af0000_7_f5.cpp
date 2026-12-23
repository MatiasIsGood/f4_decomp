// src/f4staging/f4blk_142af0000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142af7720
namespace f4m_142af7720 {
// src: PC_PDB_2019 0x142af7720: fHavokWindMultiplier. One definition, two functions: its dynamic initializer 0x142af7720 and its atexit
// destructor 0x142bffdb0.
SettingT<INISettingCollection> fHavokWindMultiplier("fHavokWindMultiplier:HAVOK", 1500.0f);
}   // namespace f4m_142af7720

// @f4 0x142af7790
namespace f4m_142af7790 {
// src: PC_PDB_2019 0x142af7790: fMaxRandomDelay. One definition, two functions: its dynamic initializer 0x142af7790 and its atexit
// destructor 0x142bffdf0.
SettingT<INISettingCollection> fMaxRandomDelay("fMaxRandomDelay:HAVOK", -1.0f);
}   // namespace f4m_142af7790

// @f4 0x142af7800
namespace f4m_142af7800 {
// src: PC_PDB_2019 0x142af7800: fMaxWindActionTimingDifference. One definition, two functions: its dynamic initializer 0x142af7800 and its atexit
// destructor 0x142bffe30.
SettingT<INISettingCollection> fMaxWindActionTimingDifference("fMaxWindActionTimingDifference:HAVOK", 0.8f);
}   // namespace f4m_142af7800

// @f4 0x142af7ba0
namespace f4m_142af7ba0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bfff60();
extern "C" uint8_t DAT_1438532d0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af7ba0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438532d0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bfff60);
}
}   // namespace f4m_142af7ba0

// @f4 0x142af7cd0
namespace f4m_142af7cd0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c00050();
extern "C" uint8_t DAT_143853330[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af7cd0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143853330);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c00050);
}
}   // namespace f4m_142af7cd0

// @f4 0x142af7d40
namespace f4m_142af7d40 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c00090();
extern "C" uint8_t DAT_143853318[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af7d40() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143853318);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c00090);
}
}   // namespace f4m_142af7d40

// @f4 0x142af7db0
namespace f4m_142af7db0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c000d0();
extern "C" uint8_t DAT_143853348[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af7db0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143853348);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c000d0);
}
}   // namespace f4m_142af7db0
