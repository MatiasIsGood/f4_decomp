// src/f4staging/f4blk_140fd0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140fd60b0
namespace f4m_140fd60b0 {
extern "C" bool FUN_14000ac90(const uint32_t* handle, void** out);
extern "C" bool FUN_140d89d90(void* self);
extern "C" void FUN_140fc7b50(void* self, void* owner);

struct Cls_140fd60b0 {
    uint8_t unk00[0x1a8];
    uint32_t unk_1a8;
    uint8_t unk_1ac[0x44];
    void* unk_1f0;
};

struct RefCounted_140fd60b0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140fd60b0(Cls_140fd60b0* self)
{
    if (self->unk_1f0 == nullptr) {
        return;
    }

    uint32_t handle = self->unk_1a8;
    void* result = nullptr;
    FUN_14000ac90(&handle, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* rdi = nullptr;
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x1a) == 0x41) {
            rdi = ptr;
        }
        void** vtbl = *reinterpret_cast<void***>(ptr);
        bool r = reinterpret_cast<bool(*)(void*, uint32_t)>(vtbl[0xc0])(ptr, 0);
        if (!r) {
            if (rdi == nullptr || !FUN_140d89d90(rdi)) {
                FUN_140fc7b50(ptr, self);
            }
        }
        RefCounted_140fd60b0* rc = reinterpret_cast<RefCounted_140fd60b0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
}
}   // namespace f4m_140fd60b0
