// src/f4staging/f4blk_140fc0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140fc7b50
namespace f4m_140fc7b50 {
extern __int64 DAT_1458cee98;
extern __int64 DAT_1459d6fd0;
extern __int64 DAT_145aa4388;
__int64 FUN_140e781a0(__int64, __int64, __int64);
void FUN_140f0d420(__int64, __int64, __int64);

void FUN_140fc7b50(__int64 obj, __int64 value)
{
    __int64 ptr;
    __int64 value2;
    __int64 ptr2;
    __int64 ptr3;
    if (obj != 0) {
        if (value != 0) {
            ptr = *(unsigned char*)((char*)obj + 0x1a) == 65 ? obj : 0;
            if (ptr != 0) {
                if (ptr == DAT_1459d6fd0) {
                    if ((*(unsigned char*)((char*)DAT_145aa4388 + 0xe01) & 4) != 0) goto done;
                }
                value2 = *(__int64*)((char*)ptr + 0x300);
                if (value2 == 0) goto done;
                ptr2 = FUN_140e781a0(value2, value, obj);
                if (ptr2 == 0) goto done;
                if ((float)0 < *(float*)((char*)ptr2 + 4)) goto done;
                ptr3 = *(__int64*)((char*)ptr2 + 0x28);
                *(unsigned char*)ptr2 = 1;
                *(unsigned char*)((char*)ptr2 + 2) = 1;
                *(int*)((char*)ptr2 + 8) = (unsigned int)*(int*)((char*)ptr3 + 0xf8);
                return;
            }
            FUN_140f0d420(DAT_1458cee98, value, obj);
            return;
        }
    }
    done:
    return;
}
}   // namespace f4m_140fc7b50
