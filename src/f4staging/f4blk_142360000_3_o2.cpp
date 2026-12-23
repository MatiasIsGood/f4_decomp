// src/f4staging/f4blk_142360000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423638c0
namespace f4m_1423638c0 {
extern unsigned char DAT_142f00200[];
extern unsigned char DAT_142f00220[];
extern unsigned char DAT_142f00250[];
extern unsigned char DAT_142f00288[];
extern unsigned char DAT_142f002a8[];
extern int DAT_146591b7c;
__int64 FUN_142936db0(__int64, __int64, __int64);
__int64 FUN_142936db0(__int64, __int64, __int64, int);
__int64 FUN_142936db0(__int64, __int64, int);
__int64 FUN_142936db0(__int64, int, __int64, int);

void FUN_1423638c0(__int64 obj)
{
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value2;
    __int64 ptr6;
    __int64 ptr = *(__int64*)obj;
    __int64 value = *(__int64*)((char*)obj + 8);
    unsigned int index = 0;
    if (ptr != 0) {
        do {
            ptr2 = *(__int64*)((char*)ptr + 0x38);
            ptr3 = ptr;
            if (*(__int64*)((char*)ptr2 + 0x18) == 0) {
                ptr4 = FUN_142936db0((__int64)DAT_142f00200, ptr, ptr2);
            }
            ptr5 = ptr + 8;
            value2 = 0;
            if (*(__int64*)ptr5 != value2) {
                do {
                    ptr4 = *(__int64*)((char*)ptr3 + 0x38);
                    if (*(__int64*)((char*)ptr4 + 0x18) == 0) {
                        ptr4 = FUN_142936db0((__int64)DAT_142f00220, ptr, *(__int64*)((char*)ptr + 0x38), (int)(unsigned int)value2);
                    }
                    ptr3 = *(__int64*)ptr5;
                    value2 = (unsigned int)value2 + 1;
                    ptr5 = ptr3 + 8;
                } while (*(__int64*)((char*)ptr3 + 8) != 0);
            }
            if (ptr != *(__int64*)((char*)obj + 8)) {
                if (*(__int64*)ptr == 0) {
                    FUN_142936db0((__int64)DAT_142f00250, (int)(unsigned int)DAT_146591b7c, ptr, (int)index);
                    ptr6 = *(__int64*)((char*)ptr2 + 0x30);
                    ptr4 = FUN_142936db0((__int64)DAT_142f00288, ptr2, ptr6);
                    if (ptr6 != 0) {
                        do {
                            ptr4 = FUN_142936db0((__int64)DAT_142f002a8, ptr6, (int)(unsigned int)*(unsigned short*)((char*)ptr6 + 0x48));
                            ptr6 = *(__int64*)((char*)ptr6 + 0x30);
                        } while (ptr6 != 0);
                    }
                }
            }
            if (ptr == value) {
                value = 0;
                ptr = 0;
            } else {
                ptr = *(__int64*)ptr;
            }
            ++index;
        } while (ptr != 0);
    }
}
}   // namespace f4m_1423638c0
