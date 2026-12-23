// src/f4staging/f4blk_1409b0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409bbb90
namespace f4m_1409bbb90 {
// src: reasoned name. The fields this function touches.
struct Record_1409bbb90 {
    char unk0[0x4];
    float value;  // 4
};

extern float DAT_142c4b1f4;  // the lower bound

// src: reasoned name. Whether the value lies between DAT_142c4b1f4 and 0.
bool FUN_1409bbb90(const Record_1409bbb90* record)
{
    float value = record->value;
    if (value > DAT_142c4b1f4 && value < 0.0f) {
        return true;
    }
    return false;
}
}   // namespace f4m_1409bbb90
