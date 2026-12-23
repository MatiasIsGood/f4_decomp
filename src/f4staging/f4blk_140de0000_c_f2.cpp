// src/f4staging/f4blk_140de0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140dec130
namespace f4m_140dec130 {
struct ScaledRange {
    float unk00;
    float unk04;
    float unk08;       
    float unk0c;
    float unk10;
    float unk14;       
    float unk18;       
    float unk1c;
    float unk20;
    float unk24;       
    float unk28;       
    float unk2c;
    float unk30;
    float unk34;       
    float unk38;       
};

void FUN_140dec130(ScaledRange* range, float scale)
{
    if (scale < 0.0f)
        return;

    float value = scale * range->unk08;
    if (value > range->unk04)
        range->unk08 = value;
    else
        range->unk08 = range->unk04;

    value = scale * range->unk18;
    if (value > range->unk14)
        range->unk18 = value;
    else
        range->unk18 = range->unk14;

    value = scale * range->unk28;
    if (value > range->unk24)
        range->unk28 = value;
    else
        range->unk28 = range->unk24;

    value = scale * range->unk38;
    if (value > range->unk34)
        range->unk38 = value;
    else
        range->unk38 = range->unk34;
}
}   // namespace f4m_140dec130
