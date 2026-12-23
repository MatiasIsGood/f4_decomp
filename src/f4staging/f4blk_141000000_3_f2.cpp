// src/f4staging/f4blk_141000000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141003ba0
namespace f4m_141003ba0 {
struct TargetStruct
{
    uint8_t unk00[8];
    float min;
    float max;
};

extern "C" bool FUN_141003ba0(TargetStruct* self, float value)
{
    if (value >= self->min && value <= self->max)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141003ba0

// @f4 0x141003bc0
namespace f4m_141003bc0 {
// src: PC_PDB_2019 0x141003bc0

class Range
{
public:
    char cPad[8];
    float fMin;              // 0x8
    float fMax;              // 0xC

    bool Contains(float afStart, float afWidth);
};

bool Range::Contains(float afStart, float afWidth)
{
    float fEnd = afWidth * 0.5f - 0.0001f;

    if (afStart - fEnd < this->fMin || afStart + fEnd > this->fMax)
        return false;

    return true;
}
}   // namespace f4m_141003bc0
