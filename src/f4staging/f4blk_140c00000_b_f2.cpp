// src/f4staging/f4blk_140c00000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c0b750
namespace f4m_140c0b750 {
// src: PC_PDB_2019 0x140c0b750
// Thresholds live in a table (0x18-byte stride); 1.0 appears twice, so they are data, not literals.
extern float DAT_143784570; // 0.6
extern float DAT_143784588; // 0.8
extern float DAT_1437845a0; // 1.0
extern float DAT_1437845b8; // 1.4
extern float DAT_1437845d0; // 1.2
extern float DAT_1437845e8; // 1.0

namespace PipboyInventoryUtils
{
enum COMPARISON_DIFF { V_m3 = -3, V_m2 = -2, V_m1 = -1, V0 = 0, V1 = 1, V2 = 2, V3 = 3 };
COMPARISON_DIFF GetComparisonDiff(float aItemVal, float aCompareVal);
}

PipboyInventoryUtils::COMPARISON_DIFF PipboyInventoryUtils::GetComparisonDiff(float aItemVal, float aCompareVal)
{
    COMPARISON_DIFF eDiff = V0;
    if (aCompareVal == 0.0f)
    {
        if (aItemVal != 0.0f)
            eDiff = V3;
    }
    else
    {
        float fRatio = aItemVal / aCompareVal;
        if (fRatio < DAT_143784570)
            eDiff = V_m3;
        else if (fRatio < DAT_143784588)
            eDiff = V_m2;
        else if (fRatio < DAT_1437845a0)
            eDiff = V_m1;
        else if (fRatio > DAT_1437845b8)
            eDiff = V3;
        else if (fRatio > DAT_1437845d0)
            eDiff = V2;
        else if (fRatio > DAT_1437845e8)
            eDiff = V1;
    }
    return eDiff;
}
}   // namespace f4m_140c0b750
