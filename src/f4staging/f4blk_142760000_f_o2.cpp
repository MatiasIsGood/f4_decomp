// src/f4staging/f4blk_142760000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14276f000
namespace f4m_14276f000 {
struct Context_14276f000
{
    uint64_t unk00;
    uint64_t unk08;
    void* data;
    void* object;
};

struct Data_14276f000
{
    uint8_t unk00[0x58];
    uint32_t state;
};

void FUN_1426f0fb0(void* target);
void FUN_14273dde0(void* object, void* data);
bool FUN_14273f680(void* object, void* data, uint8_t flag, uint8_t extra);
void FUN_14277a420(void* context, void* arg);
void FUN_14276f080(void* context, void* arg);

bool FUN_14276f000(Context_14276f000* context, void* unused, void* arg)
{
    FUN_1426f0fb0((uint8_t*)context->data + 0x70);
    Data_14276f000* data = (Data_14276f000*)context->data;
    void* object = context->object;
    if (data->state <= 1)
    {
        FUN_14273dde0(object, data);
        return false;
    }
    if (FUN_14273f680(object, data, 1, 1))
    {
        FUN_14277a420(context, arg);
        FUN_14276f080(context, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_14276f000
