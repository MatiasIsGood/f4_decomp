// src/f4staging/f4blk_140ea0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140ea1ca0
namespace f4m_140ea1ca0 {
extern "C" void* FUN_14006b1f0();
extern "C" uint16_t FUN_140d79e90(void* self);
extern "C" float FUN_140664b30(uint32_t index);
extern "C" void FUN_140ea1a70(void* self);
extern "C" void FUN_140ea1b80(void* self);

struct Cls_140ea1ca0 {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" bool FUN_140ea1ca0(Cls_140ea1ca0* self)
{
    void* obj = FUN_14006b1f0();
    void** vtbl = *reinterpret_cast<void***>(&self->unk58);
    float f = reinterpret_cast<float(*)(void*, void*)>(vtbl[1])(&self->unk58, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xd0));
    uint16_t idx = FUN_140d79e90(self);
    float limit = FUN_140664b30(static_cast<uint32_t>(idx) + 1);
    bool result = f >= limit;
    if (result) {
        for (;;) {
            FUN_140ea1a70(self);
            void* obj2 = FUN_14006b1f0();
            void** vtbl2 = *reinterpret_cast<void***>(&self->unk58);
            float f2 = reinterpret_cast<float(*)(void*, void*)>(vtbl2[1])(&self->unk58, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj2) + 0xd0));
            uint16_t idx2 = FUN_140d79e90(self);
            float limit2 = FUN_140664b30(static_cast<uint32_t>(idx2) + 1);
            if (f2 < limit2) {
                break;
            }
        }
        FUN_140ea1b80(self);
    }
    return result;
}
}   // namespace f4m_140ea1ca0
