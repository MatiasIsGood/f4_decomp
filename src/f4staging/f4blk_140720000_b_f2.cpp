// src/f4staging/f4blk_140720000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14072b050
namespace f4m_14072b050 {
bool FUN_14072b050(int comparison, float first, float second)
{
    bool result = true;

    switch (comparison)
    {
    case 0: result = first == second; break;
    case 1: result = first != second; break;
    case 2: result = first > second; break;
    case 3: result = first >= second; break;
    case 4: result = first < second; break;
    case 5: result = first <= second; break;
    }

    return result;
}
}   // namespace f4m_14072b050
