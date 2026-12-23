// src/f4staging/f4blk_1401e0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401ee770
namespace f4m_1401ee770 {
extern uint32_t DAT_1458df620;
extern uint32_t DAT_1458dfe2c;
extern uint32_t DAT_1458df61c;
extern uint32_t DAT_1458dfdc4;
extern float DAT_142c48d60;

float FUN_1401ee770()
{
    float ratio1 = (float)DAT_1458df620 / (float)DAT_1458dfe2c;
    float ratio2 = (float)DAT_1458df61c / (float)DAT_1458dfdc4;
    if (ratio2 <= ratio1)
        ratio2 = ratio1;
    float result = DAT_142c48d60;
    if (ratio2 < result)
        result = ratio2;
    return result;
}
}   // namespace f4m_1401ee770
