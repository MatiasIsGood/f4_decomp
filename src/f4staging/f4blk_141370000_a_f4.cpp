// src/f4staging/f4blk_141370000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x14137a2c0
namespace f4m_14137a2c0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct VObj14137a2c0 {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void* vf38(uint32_t a, void* item);
};

struct Self14137a2c0 {
    uint8_t unk0[0x70];
    void** data;
    uint64_t unk78;
    uint32_t count;
    uint8_t unk84[0xc0 - 0x84];
    BSSpinLock lock;
};

extern void FUN_14131bee0(void* dst, void* val);

int FUN_14137a2c0(Self14137a2c0* self, uint8_t** arg2) {
    LockGuard guard(&self->lock);
    for (int64_t i = static_cast<int32_t>(self->count) - 1; i >= 0; --i) {
        void* item = self->data[i];
        if (item) {
            VObj14137a2c0* v = reinterpret_cast<VObj14137a2c0*>(*arg2 + 0x1e0);
            void* r = v->vf38(0x40, item);
            FUN_14131bee0(*arg2 + 0x288, r);
        }
    }
    return 1;
}
}   // namespace f4m_14137a2c0
