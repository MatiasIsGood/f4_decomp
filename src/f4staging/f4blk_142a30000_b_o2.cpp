// src/f4staging/f4blk_142a30000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a3ba40
namespace f4m_142a3ba40 {
extern float DAT_1459dc338;
extern float DAT_1459dc33c;

void FUN_142a3ba40()
{
    DAT_1459dc33c = DAT_1459dc338;
}
}   // namespace f4m_142a3ba40

// @f4 0x142a3ba60
namespace f4m_142a3ba60 {
extern float DAT_1459dc338;
extern float DAT_1459dc340;

void FUN_142a3ba60()
{
    DAT_1459dc340 = DAT_1459dc338;
}
}   // namespace f4m_142a3ba60
