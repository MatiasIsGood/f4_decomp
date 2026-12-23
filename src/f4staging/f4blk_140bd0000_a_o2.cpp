// src/f4staging/f4blk_140bd0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140bda0d0
namespace f4m_140bda0d0 {
extern "C" void FUN_1420f1bf0(void* self, void* a, void* b);

struct Cls_140bda0d0 {
    uint8_t unk00[0x280];
    uint32_t unk280;
    uint8_t unk284[4];
    void* unk288;
    uint8_t unk290[0x78];
    uint32_t unk308;
};

extern "C" void FUN_140bda0d0(Cls_140bda0d0* self, void* a, void* b)
{
    FUN_1420f1bf0(self, a, b);
    uint32_t eax = self->unk308;
    void** rbx;
    if (eax == 0) {
        rbx = nullptr;
    } else if (self->unk280 & 0x80000000U) {
        rbx = &self->unk288;
    } else {
        rbx = static_cast<void**>(self->unk288);
    }
    void** rsi = nullptr;
    if (eax != 0) {
        void* base;
        if (self->unk280 & 0x80000000U) {
            base = &self->unk288;
        } else {
            base = self->unk288;
        }
        rsi = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(base) + static_cast<uint64_t>(eax) * 8);
    }
    if (rbx != rsi) {
        do {
            void* rcx = *rbx;
            void** vtbl = *static_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[1])(rcx, a, b);
            ++rbx;
        } while (rbx != rsi);
    }
}
}   // namespace f4m_140bda0d0

// @f4 0x140bda190
namespace f4m_140bda190 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Sub_140bda190 {
    uint8_t unk00[8];
    uint8_t flag8;
    uint8_t flag9;
    uint8_t unka[2];
    BSSpinLock lock;
};

struct Obj_140bda190 {
    uint8_t unk00[0x1578];
    Sub_140bda190 sub;
};

extern "C" void FUN_140be5da0(Sub_140bda190* sub);

void FUN_140bda190(Obj_140bda190* self) {
    Sub_140bda190* sub = &self->sub;
    LockGuard guard(&sub->lock);
    if (sub->flag9) {
        sub->flag8 = 0;
    } else {
        sub->flag8 = 0;
        sub->flag9 = 1;
    }
    FUN_140be5da0(sub);
}
}   // namespace f4m_140bda190
