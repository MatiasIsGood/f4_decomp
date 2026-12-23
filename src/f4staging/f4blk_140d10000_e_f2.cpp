// src/f4staging/f4blk_140d10000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <emmintrin.h>

// @f4 0x140d1e520
namespace f4m_140d1e520 {
struct Src_140d1e520 {
    char pad[0x30];
    float value;
};

struct Obj_140d1e520 {
    char pad[0x28];
    Src_140d1e520* src;
    char pad2[0xc];
    float result;
    void FUN_140d1e520();
};

void Obj_140d1e520::FUN_140d1e520()
{
    result = floorf(src->value);
}
}   // namespace f4m_140d1e520

// @f4 0x140d1e7c0
namespace f4m_140d1e7c0 {
extern __int64 DAT_1436da918;
extern unsigned char DAT_1436da920[];
extern __int64 DAT_1436da950;

int FUN_140d1e7c0(float x, __int64 unused, int value)
{
    __int64 ptr;
    __int64 ptr2;
    unsigned int result;
    unsigned int index;
    __int64 cursor;
    float f;
    float f2;
    ptr = DAT_1436da950;
    ptr2 = DAT_1436da918;
    result = value | (unsigned int)-1;
    index = 0;
    cursor = (__int64)DAT_1436da920;
    again:
    if (result == -1) {
        if ((int)index >= 0) {
            f = (float)0;
            f2 = (float)0;
            if ((int)index < 7) {
                f = *(float*)((char*)*(__int64*)((char*)cursor - 8) + 8);
                f2 = *(float*)((char*)*(__int64*)cursor + 8);
                goto done;
            }
            if (index == 8) {
                f = *(float*)((char*)ptr2 + 8);
                f2 = *(float*)((char*)ptr + 8);
                goto done;
            }
            if (index != 9) goto done2;
            f = *(float*)((char*)ptr + 8);
            f2 = *(float*)((char*)ptr2 + 8);
            done:
            if (!(f2 <= f)) {
                if (x < f) goto done4;
                if (x < f2) goto done3;
                goto done4;
            }
            done2:
            if (!(x >= f)) {
                if (x >= f2) goto done4;
            }
            done3:
            result = index;
        }
        done4:
        ++index;
        cursor += 24;
        if ((int)index < 7) goto again;
    }
    return result;
}
}   // namespace f4m_140d1e7c0
