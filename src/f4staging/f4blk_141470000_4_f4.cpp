// src/f4staging/f4blk_141470000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x141474b60
namespace f4m_141474b60 {
struct BSStorage {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual int vf20(size_t size, void* out);
};

struct Obj_141474b60 {
    uint64_t unk00[3];
    BSSpinLock lock_18;
    uint64_t sub_20;
};

extern bool FUN_141477640(void* sub, BSStorage** pStorage, void* a2, void* a3, BSStorage* storage, void* a6);

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock(nullptr);
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

bool __fastcall FUN_141474b60(Obj_141474b60* self, void* a2, void* a3, uint16_t ver, BSStorage* storage, void* a6) {
    LockGuard guard(&self->lock_18);
    if (ver <= 0xb) {
        uint32_t tmpCount;
        int err = storage->vf20(4, &tmpCount);
        uint32_t count = (err == 0) ? tmpCount : 0;
        bool ok = (err == 0);
        for (uint32_t i = 0; i < count && ok; ++i) {
            uint64_t dummy;
            ok = storage->vf20(8, &dummy) == 0;
        }
        return ok;
    }
    BSStorage* s = storage;
    return FUN_141477640(&self->sub_20, &s, a2, a3, storage, a6);
}
}   // namespace f4m_141474b60
