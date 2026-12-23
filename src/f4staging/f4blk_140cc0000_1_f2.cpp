// src/f4staging/f4blk_140cc0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140cc1b20
namespace f4m_140cc1b20 {
struct Tracker_140cc1b20
{
    char pad00[0x48];
    float value;                // 0x48
    char pad4C[0x10];
    bool active;                // 0x5C
};

extern char DAT_145a6d678;      // lock
extern Tracker_140cc1b20* DAT_145a6be30;

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

// Under the lock: true when the active tracker holds a non-zero value within 0.01 of the given one.
bool FUN_140cc1b20(float value)
{
    bool result = false;
    FUN_141b10930(&DAT_145a6d678);
    Tracker_140cc1b20* tracker = DAT_145a6be30;
    if (tracker && tracker->active && tracker->value != 0.0f)
        result = fabsf(tracker->value - value) <= 0.01f;
    FUN_141b10bf0(&DAT_145a6d678);
    return result;
}
}   // namespace f4m_140cc1b20
