// src/f4staging/f4blk_140780000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140782000
namespace f4m_140782000 {
unsigned char FUN_140784d40(__int64, __int64, __int64);
__int64 FUN_140785390(__int64);
void FUN_1407854d0(__int64, __int64, __int64);

int FUN_140782000(__int64 value, __int64 value2, float x, __int64 obj, __int64 obj2)
{
    __int64 value3;
    __int64 ptr;
    unsigned int result;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value4;
    value3 = value + 80;
    if (FUN_140784d40(value3, (__int64)&value2, obj2) != 0) {
        ptr = *(__int64*)obj2;
        if (!(x < *(float*)ptr)) {
            result = 2;
            goto done;
        }
        ptr2 = *(__int64*)((char*)ptr + 0x50);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = *(__int64*)((char*)ptr + 0x58);
        }
        ptr3 = *(__int64*)((char*)ptr + 0x58);
        if (ptr3 != 0) {
            *(__int64*)((char*)ptr3 + 0x50) = *(__int64*)((char*)ptr + 0x50);
        }
        *(__int64*)((char*)ptr + 0x50) = 0;
        *(__int64*)((char*)ptr + 0x58) = 0;
        *(float*)*(__int64*)obj2 = x;
        result = (unsigned int)0 + 1;
        goto done;
    }
    ptr4 = FUN_140785390(*(__int64*)obj);
    if (ptr4 != 0) {
        *(__int64*)ptr4 = 0;
        *(__int64*)((char*)ptr4 + 0x40) = 0;
        *(__int64*)((char*)ptr4 + 0x48) = 0;
        *(__int64*)((char*)ptr4 + 0x50) = 0;
        *(__int64*)((char*)ptr4 + 0x58) = 0;
    } else {
        ptr4 = 0;
    }
    *(__int64*)obj2 = ptr4;
    *(__int64*)((char*)ptr4 + 0x40) = value2;
    ptr5 = *(__int64*)obj2;
    value4 = value3;
    *(float*)ptr5 = x;
    FUN_1407854d0(value4, (__int64)&value2, obj2);
    result = 0;
    done:
    return result;
}
}   // namespace f4m_140782000
