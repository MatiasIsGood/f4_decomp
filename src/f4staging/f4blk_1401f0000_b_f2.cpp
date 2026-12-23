// src/f4staging/f4blk_1401f0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401fb000
namespace f4m_1401fb000 {
extern float DAT_1436dbbe8;

// src: the setting is named fWorkshopRepairComponentMult.
unsigned int GetWorkshopComponentCount(bool repairing, unsigned int count)
{
    if (repairing) {
        float scaled = count * DAT_1436dbbe8;
        count = static_cast<unsigned int>(scaled < 1.0f ? 1.0f : scaled);
    }
    return count;
}
}   // namespace f4m_1401fb000
