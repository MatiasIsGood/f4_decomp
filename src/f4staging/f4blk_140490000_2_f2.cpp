// src/f4staging/f4blk_140490000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140492e90
namespace f4m_140492e90 {
extern float DAT_142c48d60;

struct FloatPairSource
{
    uint8_t unk000[0x1d8];
    float x;
    float y;
};

void FUN_140492e90(const FloatPairSource* source, int32_t* outX, int32_t* outY)
{
    float value = source->x;
    float one = DAT_142c48d60;
    float zero = 0.0f;
    float whole = (float)(int32_t)value;
    float fraction = value - whole;
    if (fraction < zero)
        whole -= one;
    *outX = (int32_t)whole >> 12;

    value = source->y;
    whole = (float)(int32_t)value;
    fraction = value - whole;
    if (fraction < zero)
        whole -= one;
    *outY = (int32_t)whole >> 12;
}
}   // namespace f4m_140492e90

// @f4 0x140492f00
namespace f4m_140492f00 {
extern float DAT_142c48d60;

struct FixedPointSource
{
    uint8_t unk000[0x1e0];
    float xPos;      
    float yPos;      
};

void FUN_140492f00(FixedPointSource* source, int32_t* outX, int32_t* outY)
{
    float value = source->xPos;
    float one = DAT_142c48d60;
    int32_t truncated = (int32_t)value;
    float fraction = value - (float)truncated;
    float whole = (float)truncated;
    if (fraction < 0.0f)
        whole = whole - one;
    *outX = (int32_t)whole >> 12;

    value = source->yPos;
    truncated = (int32_t)value;
    fraction = value - (float)truncated;
    whole = (float)truncated;
    if (fraction < 0.0f)
        whole = whole - one;
    *outY = (int32_t)whole >> 12;
}
}   // namespace f4m_140492f00
