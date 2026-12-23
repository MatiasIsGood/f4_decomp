// src/f4staging/f4blk_141150000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14115d5e0
namespace f4m_14115d5e0 {
extern "C" void* FUN_1410c9860(void* self);
extern "C" void* FUN_1410c97a0(void* self);

struct Cls_14115d5e0 {
    void* vtable;
    uint8_t unk08[8];
};

extern "C" bool FUN_14115d5e0(Cls_14115d5e0* self, float* value)
{
    void* a = FUN_1410c9860(reinterpret_cast<uint8_t*>(self) + 9);
    void* b = FUN_1410c97a0(&self->unk08[0]);
    float result = reinterpret_cast<float (*)(void*, void*)>(self->vtable)(b, a);
    return result < *value;
}
}   // namespace f4m_14115d5e0

// @f4 0x14115d630
namespace f4m_14115d630 {
struct Item_14115d630
{
    float (*score)(void* a, void* b);   // 0x00
    char data[0x8];                     // 0x08
    float threshold;                    // 0x10
};

struct Filter_14115d630
{
    bool (*reject)(void* value);        // 0x00
    bool FUN_14115d630(Item_14115d630* item);
};

void* FUN_1410c0b30(Filter_14115d630* self);
void* FUN_1410c97a0(void* p);
void* FUN_1410c9860(void* p);

bool Filter_14115d630::FUN_14115d630(Item_14115d630* item)
{
    if (!reject(FUN_1410c0b30(this)))
    {
        void* b = FUN_1410c9860(&item->data[1]);
        void* a = FUN_1410c97a0(&item->data[0]);
        if (item->score(a, b) < item->threshold)
            return true;
    }
    return false;
}
}   // namespace f4m_14115d630
