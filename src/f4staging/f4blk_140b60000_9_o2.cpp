// src/f4staging/f4blk_140b60000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b69ed0
namespace f4m_140b69ed0 {

extern void* DAT_145a67a40;
extern uint32_t DAT_145a67a48;
extern void* DAT_145a67a50;

uint8_t FUN_140b69f40(void*);
void FUN_140b6b870(bool);
void FUN_1420b1d20(void*, void*, int, const char*, void*, int64_t, bool);

void FUN_140b69ed0(void* object)
{
    if (FUN_140b69f40(object) != 0) {
        FUN_1420b1d20(DAT_145a67a40, DAT_145a67a50, 0, "onDataObjectChange", object, 1, (DAT_145a67a48 & 143) == 10);
        FUN_140b6b870(true);
    }
}
}   // namespace f4m_140b69ed0
