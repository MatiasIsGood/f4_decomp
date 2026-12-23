// src/f4staging/f4blk_1424e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424ea160
namespace f4m_1424ea160 {
void FUN_1424ea180(void* object, void* context, uint32_t* first, uint32_t* second);

// Calls FUN_1424ea180 with two scratch outputs whose values are not used.
void FUN_1424ea160(void* object, void* context)
{
    uint32_t first;
    uint32_t second;
    FUN_1424ea180(object, context, &first, &second);
}
}   // namespace f4m_1424ea160

// @f4 0x1424ea5a0
namespace f4m_1424ea5a0 {
extern const float DAT_142c4b1b8;  // a float threshold

// Answers whether both values of the first pair (+0x4, +0x8) or both values of the second pair (+0x14, +0x18) reach
// the threshold DAT_142c4b1b8.
bool FUN_1424ea5a0(const float* object)
{
    float limit = DAT_142c4b1b8;
    return (!(limit > object[1]) && !(limit > object[2])) || (!(limit > object[5]) && !(limit > object[6]));
}
}   // namespace f4m_1424ea5a0
