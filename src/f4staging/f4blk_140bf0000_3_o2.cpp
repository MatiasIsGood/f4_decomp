// src/f4staging/f4blk_140bf0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bf30a0
namespace f4m_140bf30a0 {

extern unsigned char DAT_145a69170[];

void* FUN_14204ca50();
void FUN_14204f6a0(void*, uint32_t, void*);

int FUN_140bf30a0()
{
    FUN_14204f6a0(FUN_14204ca50(), 6, DAT_145a69170);
    return 0;
}
}   // namespace f4m_140bf30a0

// @f4 0x140bf3160
namespace f4m_140bf3160 {
extern unsigned char DAT_145a69168[];

void FUN_140ae5bc0(void*, int);
void FUN_140ae5c10(void*);
void* FUN_140ae5ca0(void*);
void FUN_14210f550(void*);
uint8_t FUN_14210f680(void*);

void FUN_140bf3160(void* object)
{
    FUN_14210f550(object);
    void* result = FUN_140ae5ca0(DAT_145a69168);
    if (result != 0) {
        if (FUN_14210f680(object) != 0) {
            FUN_140ae5bc0(result, 0);
            return;
        }
        FUN_140ae5c10(result);
    }
}
}   // namespace f4m_140bf3160
