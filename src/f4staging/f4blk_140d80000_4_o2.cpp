// src/f4staging/f4blk_140d80000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d84fe0
namespace f4m_140d84fe0 {
void* FUN_140d7ed10(void);
void FUN_1405a60f0(void*);

void FUN_140d84fe0(void)
{
    void* result = FUN_140d7ed10();
    if (result != 0)
    {
        FUN_1405a60f0(result);
    }
}
}   // namespace f4m_140d84fe0
