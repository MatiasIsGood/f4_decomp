// src/f4staging/f4blk_140770000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14077d800
namespace f4m_14077d800 {
unsigned char FUN_14077f690(__int64, __int64, __int64);
__int64 FUN_14077fb20(__int64);
void FUN_14077fbe0(__int64, __int64, __int64);

int FUN_14077d800(__int64 value, __int64 value2, float x, __int64 obj, __int64 obj2)
{
    __int64 value3;
    __int64 ptr;
    unsigned int result;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value4;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value5;
    __int64 ptr6;
    __int64 value6;
    value3 = value + 80;
    if (FUN_14077f690(value3, (__int64)&value2, obj2) != 0) {
        ptr = *(__int64*)obj2;
        if (!(x < *(float*)ptr)) {
            result = 2;
            goto done;
        }
        ptr2 = *(__int64*)((char*)ptr + 0x48);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = *(__int64*)((char*)ptr + 0x50);
        }
        ptr3 = *(__int64*)((char*)ptr + 0x50);
        if (ptr3 != 0) {
            *(__int64*)((char*)ptr3 + 0x48) = *(__int64*)((char*)ptr + 0x48);
        }
        *(__int64*)((char*)ptr + 0x48) = 0;
        *(__int64*)((char*)ptr + 0x50) = 0;
        *(float*)*(__int64*)obj2 = x;
        result = (unsigned int)0 + 1;
        goto done;
    }
    value4 = *(__int64*)obj;
    ptr4 = *(__int64*)((char*)obj + 8);
    ptr5 = FUN_14077fb20(value4);
    if (ptr5 != 0) {
        *(__int64*)ptr5 = 0;
        *(__int64*)((char*)ptr5 + 8) = *(__int64*)ptr4;
        *(__int64*)((char*)ptr5 + 0x10) = *(__int64*)((char*)ptr4 + 8);
        value5 = *(__int64*)((char*)ptr4 + 0x10);
        *(__int64*)((char*)ptr5 + 0x38) = 0;
        *(__int64*)((char*)ptr5 + 0x40) = 0;
        *(__int64*)((char*)ptr5 + 0x48) = 0;
        *(__int64*)((char*)ptr5 + 0x50) = 0;
        *(__int64*)((char*)ptr5 + 0x18) = value5;
    } else {
        ptr5 = 0;
    }
    *(__int64*)obj2 = ptr5;
    *(__int64*)((char*)ptr5 + 0x38) = value2;
    ptr6 = *(__int64*)obj2;
    value6 = value3;
    *(float*)ptr6 = x;
    FUN_14077fbe0(value6, (__int64)&value2, obj2);
    result = 0;
    done:
    return result;
}
}   // namespace f4m_14077d800
