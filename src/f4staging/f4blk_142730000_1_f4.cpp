// src/f4staging/f4blk_142730000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x1427316d0
namespace f4m_1427316d0 {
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

struct Sub_1427316d0 {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10(void* arg);
};

struct Obj_1427316d0 {
    uint8_t unk00[0xc0];
    BSSpinLock lock;
    Sub_1427316d0 sub_c8;
};

void FUN_1427316d0(Obj_1427316d0* self, void* arg) {
    LockGuard guard(&self->lock);
    self->sub_c8.vf10(arg);
}
}   // namespace f4m_1427316d0
