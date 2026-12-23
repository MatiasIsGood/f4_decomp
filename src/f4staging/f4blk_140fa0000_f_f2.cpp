// src/f4staging/f4blk_140fa0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140fafd30
namespace f4m_140fafd30 {
extern "C" float DAT_145b5b6d0;
extern "C" float DAT_1437928f8;
extern "C" void* FUN_140320a60(void* a, void* b, void* c, int d, uint8_t e, uint8_t f, void* g, float h, uint8_t i);

struct Cls_140fafd30 {
    uint8_t unk00[0xe0];
    uint8_t* unk_e0;
    uint8_t unk_e8[0x4a0];
    void* unk_588;
};

struct RefCounted_140fafd30 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140fafd30(Cls_140fafd30* self)
{
    if (DAT_145b5b6d0 < DAT_1437928f8) {
        void** vtbl = *reinterpret_cast<void***>(self);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(self);
        if (r != nullptr) {
            uint8_t* p = self->unk_e0;
            void* rdi = *reinterpret_cast<void**>(p + 0xd8);
            if (rdi != nullptr) {
                void** vtbl2 = *reinterpret_cast<void***>(self);
                void* r2 = reinterpret_cast<void*(*)(void*)>(vtbl2[0x8c])(self);
                void* rax = FUN_140320a60(rdi, self, r2, 0, 1, 0, nullptr, 0.0f, 0);
                void* rcx = self->unk_588;
                if (rcx != rax) {
                    if (rax != nullptr) {
                        _InterlockedIncrement(&reinterpret_cast<RefCounted_140fafd30*>(rax)->refCount);
                    }
                    self->unk_588 = rax;
                    if (rcx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140fafd30*>(rcx)->refCount) == 0) {
                            void** vtbl3 = *reinterpret_cast<void***>(rcx);
                            reinterpret_cast<void(*)(void*)>(vtbl3[1])(rcx);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140fafd30
