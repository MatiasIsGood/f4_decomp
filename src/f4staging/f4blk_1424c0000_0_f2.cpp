// src/f4staging/f4blk_1424c0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424c0050
namespace f4m_1424c0050 {
extern const float DAT_142c48d68;  // a float constant

// Answers true unless the 32-bit mode in the first field is 0 and the float at +0xC equals DAT_142c48d68.
bool FUN_1424c0050(const char* object)
{
    if (*reinterpret_cast<const uint32_t*>(object) == 0 && DAT_142c48d68 == *reinterpret_cast<const float*>(object + 0xC)) {
        return false;
    }
    return true;
}
}   // namespace f4m_1424c0050
