// src/f4staging/f4blk_142930000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x1429373bc
namespace f4m_1429373bc {
extern "C" void __crtCapturePreviousContext(void* context);
extern "C" uint64_t __security_cookie;

extern uint8_t DAT_146734890[];
extern uint64_t DAT_146734988;
extern uint64_t DAT_146734928;
extern uint64_t DAT_146734800;
extern uint64_t DAT_146734910;
extern uint32_t DAT_1467347f0;
extern uint32_t DAT_1467347f4;
extern uint32_t DAT_146734808;
extern uint64_t DAT_146734810[];
extern uint64_t DAT_1438cc198;
extern uint8_t DAT_1430a2cf8[];

void FUN_142937370(void* descriptor);

void FUN_1429373bc(uint64_t stackCookie)
{
    if (IsProcessorFeaturePresent(0x17))
        __fastfail(2);

    __crtCapturePreviousContext(&DAT_146734890);

    DAT_146734988 = (uint64_t)_ReturnAddress();
    DAT_146734928 = (uint64_t)((char*)_AddressOfReturnAddress() + 8);
    DAT_146734800 = DAT_146734988;
    DAT_146734910 = stackCookie;

    DAT_1467347f0 = 0xC0000409;
    DAT_1467347f4 = 1;
    DAT_146734808 = 1;
    DAT_146734810[0] = 2;

    uint64_t stackArgs[2];
    stackArgs[0] = __security_cookie;
    stackArgs[1] = DAT_1438cc198;

    FUN_142937370(&DAT_1430a2cf8);
}
}   // namespace f4m_1429373bc
