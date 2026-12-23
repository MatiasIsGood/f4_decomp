// src/f4staging/f4blk_1406d0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406d1940
namespace f4m_1406d1940 {
extern "C" float DAT_142c48d68;

struct FUN_1406d1940_Param {
    uint8_t unk00[0x44];
    float targetField;
};

void FUN_1406d1940(FUN_1406d1940_Param* self, float val)
{
    if (val <= 0.0f)
    {
        self->targetField = DAT_142c48d68;
    }
    else
    {
        self->targetField = val;
    }
}
}   // namespace f4m_1406d1940

// @f4 0x1406d19b0
namespace f4m_1406d19b0 {
extern "C" float DAT_142c48d68;

struct FUN_1406d19b0_Param {
    uint8_t unk00[0x8c];
    float targetField;
};

void FUN_1406d19b0(FUN_1406d19b0_Param* self, float val)
{
    if (val <= 0.0f)
    {
        self->targetField = DAT_142c48d68;
    }
    else
    {
        self->targetField = val;
    }
}
}   // namespace f4m_1406d19b0
