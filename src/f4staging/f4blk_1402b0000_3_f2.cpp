// src/f4staging/f4blk_1402b0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1402b3c70
namespace f4m_1402b3c70 {
struct VTable59
{
    uint8_t pad0[0x1d8];
    void* fn1d8;
};

struct SourceObj
{
    VTable59* vtbl;
};

struct StringHolder
{
    void* str;
};

struct CutData
{
    uint8_t pad0[0x80];
    float f80;
    uint8_t pad84[0x10];
    uint32_t i94;
};

struct ResultData
{
    CutData* data;
    StringHolder* nameHolder;
    float* best;
    float* threshold;
    uint8_t* changed;
};

extern const float DAT_142c48d68;
extern unsigned char DAT_142c48f30[16];

float FUN_141b9dc40(void*, uint32_t, void*, float);

int FUN_1402b3c70(ResultData* apArg1, SourceObj** apArg2)
{
    SourceObj* source = *apArg2;
    VTable59* vtbl = source->vtbl;
    void* blade = ((void* (*)(void*))vtbl->fn1d8)(source);

    StringHolder* nameHolder = apArg1->nameHolder;
    void* name = nameHolder->str;
    CutData* data = apArg1->data;

    float result = FUN_141b9dc40(blade, data->i94, (uint8_t*)name + 0x10, (&data->f80)[0]);

    if (result != DAT_142c48d68)
    {
        float* best = apArg1->best;
        float* threshold = apArg1->threshold;
        float diff = result - *best;
        diff = diff < 0.0f ? -diff : diff;
        if (diff < *threshold)
        {
            uint8_t* changed = apArg1->changed;
            *best = result;
            *changed = 1;
        }
    }
    return 1;
}
}   // namespace f4m_1402b3c70
