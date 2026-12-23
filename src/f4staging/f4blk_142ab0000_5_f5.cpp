// src/f4staging/f4blk_142ab0000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ab5c90
namespace f4m_142ab5c90 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be8cb0();
extern "C" uint8_t DAT_1437b2eb0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab5c90() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1437b2eb0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be8cb0);
}
}   // namespace f4m_142ab5c90

// @f4 0x142ab5d00
namespace f4m_142ab5d00 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be8cf0();
extern "C" uint8_t DAT_1437b2ec8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab5d00() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1437b2ec8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be8cf0);
}
}   // namespace f4m_142ab5d00
