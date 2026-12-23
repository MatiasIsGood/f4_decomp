// src/f4staging/f4blk_140e00000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140e0efa0
namespace f4m_140e0efa0 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct RefObjE0efa0 {
    virtual void Release(int a);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool vfn20();
    volatile long refCount;
};

struct ObjE0efa0 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern bool FUN_140080710(void* sub, uint8_t key);
extern bool FUN_1403f74a0(ObjE0efa0* self, RefObjE0efa0** out);

struct RefPtrE0efa0 {
    RefObjE0efa0* p;
    RefPtrE0efa0() : p(0) {}
    ~RefPtrE0efa0() {
        RefObjE0efa0* cur = p;
        if (cur && _InterlockedDecrement(&cur->refCount) == 0) {
            cur->Release(1);
        }
    }
};

// src: PC_PDB_2019 0x140e0efa0
bool fn_140e0efa0(ObjE0efa0* self) {
    RefPtrE0efa0 ptr;
    Inner100* inner = self->inner100;
    bool b;
    {
        ScopedReadLock guard(&inner->lock20);
        b = FUN_140080710(inner->sub8, 0xa9);
    }
    return b && FUN_1403f74a0(self, &ptr.p) && ptr.p->vfn20();
}
}   // namespace f4m_140e0efa0
