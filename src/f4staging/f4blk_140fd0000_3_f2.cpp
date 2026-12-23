// src/f4staging/f4blk_140fd0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140fd3b20
namespace f4m_140fd3b20 {
extern float DAT_142c48d60;
extern unsigned char DAT_145ad6f38[];
extern unsigned char DAT_145ad6f40[];
unsigned char FUN_141626a10(__int64, __int64, float);
void FUN_141626a20(__int64, __int64, int);

unsigned char FUN_140fd3b20(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    __int64 ptr2;
    float f;
    float f2;
    float f3;
    float f4;
    FUN_141626a20(*(__int64*)obj2, (__int64)DAT_145ad6f38, (int)*(float*)((char*)obj + 0x1d0));
    ptr = *(__int64*)((char*)obj + 0x1f0);
    if (ptr != 0) {
        ptr2 = *(__int64*)((char*)obj + 0x1f8);
        f = *(float*)((char*)obj + 0x1d0);
        if (ptr2 != 0) {
            f2 = *(float*)((char*)ptr2 + 0xfc);
        } else {
            f2 = *(float*)((char*)ptr + 0x294);
        }
        f3 = DAT_142c48d60;
        f4 = (f - f2) / (f3 - f2);
        if (!(f4 <= (float)0)) {
            if (f4 < f3) goto done;
            goto done2;
        }
        f4 = (float)0;
        done:
        f3 = f4;
        goto done2;
    }
    f3 = *(float*)((char*)obj + 0x1d0);
    done2:
    FUN_141626a10(*(__int64*)obj2, (__int64)DAT_145ad6f40, f3);
    return 1;
}
}   // namespace f4m_140fd3b20
