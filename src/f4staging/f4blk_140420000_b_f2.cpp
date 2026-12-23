// src/f4staging/f4blk_140420000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14042b060
namespace f4m_14042b060 {
extern "C" {
    extern float DAT_142c5cba8;
}

struct TargetStruct
{
    uint64_t unk00[14];
    float field_70;
};

extern "C" bool FUN_14042b060(const TargetStruct* self)
{
    if (self->field_70 == DAT_142c5cba8)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_14042b060
