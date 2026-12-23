// src/f4staging/f4blk_141cf0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x141cf45e0
namespace f4m_141cf45e0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct Arr141cf45e0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct Self141cf45e0 {
    uint8_t unk0[0x5c];
    BSSpinLock lock;
    uint32_t unk64;
    Arr141cf45e0 arr;
};

void FUN_141cf45e0(Self141cf45e0* self, void* item) {
    LockGuard guard(&self->lock);
    Arr141cf45e0* arr = &self->arr;
    uint32_t n = arr->base.size;
    int found = -1;
    for (uint32_t i = 0; i < n && found == -1; ++i) {
        if (reinterpret_cast<void**>(arr->alloc.data)[i] == item) {
            found = static_cast<int>(i);
        }
    }
    if (found == -1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arr->alloc);
        uint32_t idx = arr->base.AddUninitialized(functor, arr->alloc.capacity, sizeof(void*));
        if (idx != static_cast<uint32_t>(-1)) {
            void** slot = &reinterpret_cast<void**>(arr->alloc.data)[idx];
            if (slot) {
                *slot = item;
            }
        }
    }
}
}   // namespace f4m_141cf45e0
