#include "f4_common.h"

typedef int (*NvFunc)(uint64_t, uint32_t, uint32_t, uint64_t);

extern int DAT_146734df0[];
extern NvFunc DAT_1467354c8;
extern NvFunc (*DAT_146734da8)(int);
extern void (*DAT_146734db8)(int, uint64_t*);
extern void (*DAT_146734dc0)(int, uint64_t, int);

int FUN_142938300(int);

int FUN_14294b4c0(uint64_t a1, uint32_t a2, uint32_t a3, uint64_t a4)
{
    int s14 = 0;
    DAT_146734df0[s14] = DAT_146734df0[s14] + 1;
    int s18 = FUN_142938300(s14);
    if (s18 != 0) {
        DAT_146734df0[s14] = DAT_146734df0[s14] - 1;
        return s18;
    }
    if (DAT_1467354c8 == 0 && DAT_146734da8 != 0) {
        DAT_1467354c8 = DAT_146734da8(0x42892957);
    }
    if (DAT_1467354c8 == 0) {
        DAT_146734df0[s14] = DAT_146734df0[s14] - 1;
        return -3;
    }
    NvFunc pc1 = DAT_1467354c8;
    uint64_t s20 = 0;
    if (DAT_146734db8 != 0) {
        DAT_146734db8(0x42892957, &s20);
    }
    s18 = pc1(a1, a2, a3, a4);
    if (DAT_146734dc0 != 0) {
        DAT_146734dc0(0x42892957, s20, s18);
    }
    DAT_146734df0[s14] = DAT_146734df0[s14] - 1;
    return s18;
}
