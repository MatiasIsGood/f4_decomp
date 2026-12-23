// src/f4staging/f4blk_140cd0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140cd7fe0
namespace f4m_140cd7fe0 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Entry32_140cd7fe0 {
    uint8_t unk00[0x10];
    void* ptr10;
    void* ptr18;
};

struct Obj_140cd7fe0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18[0x10];
    Entry32_140cd7fe0* entries;
    BSReadWriteLock lock30;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* p);
}

void FUN_140cd7fe0(Obj_140cd7fe0* self) {
    AutoWriteLock guard(&self->lock30);
    Entry32_140cd7fe0* it = self->entries;
    if (it) {
        uint32_t n = self->capacity;
        while (n != 0) {
            --n;
            if (it->ptr18) {
                void* p = it->ptr10;
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(p, false);
                it->ptr10 = 0;
                it->ptr18 = 0;
            }
            ++it;
        }
    } else {
        self->capacity = 0;
    }
    uint32_t cap = self->capacity;
    self->unk10 = cap;
    self->unk14 = cap;
}
}   // namespace f4m_140cd7fe0
