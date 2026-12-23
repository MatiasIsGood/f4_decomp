// src/f4staging/f4blk_1408c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1408ca350
namespace f4m_1408ca350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_145a5cf40;
extern void* DAT_145a5cf48;
extern void* DAT_145a5cf50;
extern void* DAT_145a5cf58;
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

void FUN_1408ca350()
{
    uint32_t i = 0;
    if (i < DAT_145a5cf40)
    {
        do
        {
            void* value = ((void**)DAT_145a5cf50)[i];
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
            void* value2 = ((void**)DAT_145a5cf58)[i];
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value2, 0);
            ++i;
        } while (i < DAT_145a5cf40);
    }
    void* value3 = DAT_145a5cf50;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, value3, 0);
    void* value4 = DAT_145a5cf58;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, value4, 0);
    void* value5 = DAT_145a5cf48;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, value5, 0);
}
}   // namespace f4m_1408ca350
