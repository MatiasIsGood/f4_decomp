// src/f4staging/f4blk_142730000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x1427369a0
namespace f4m_1427369a0 {
void* FUN_142743640(void* a, void* b, void* c, void* d, void* e, bool flag);

// Calls FUN_142743640 with the flag clear.
void* FUN_1427369a0(void* a, void* b, void* c, void* d, void* e)
{
    return FUN_142743640(a, b, c, d, e, false);
}
}   // namespace f4m_1427369a0

// @f4 0x142736de0
namespace f4m_142736de0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct RefObj_2736de0 {
    uint32_t refCount;
};

struct HashEntry_2736de0 {
    uint32_t key;
    uint32_t unk04;
    RefObj_2736de0* val;
    HashEntry_2736de0* next;
};

struct Obj_2736de0 {
    uint8_t unk00[0xbd58];
    BSSpinLock lock;
    uint8_t unkBD60[0xbd9c - 0xbd60];
    uint32_t cap;
    uint8_t unkBDA0[0xbda8 - 0xbda0];
    HashEntry_2736de0* sentinel;
    uint8_t unkBDB0[0xbdb8 - 0xbdb0];
    HashEntry_2736de0* entries;
};

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern "C" void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" void __fastcall FUN_142703a20(RefObj_2736de0* ref);
extern "C" void __fastcall FUN_141b0f450(void* mgr, uint32_t* pState);
extern "C" void __fastcall FUN_141b0f2e0(void* mgr, RefObj_2736de0* ref, uint32_t a3);

uint8_t __fastcall target_142736de0(Obj_2736de0* self, uint32_t key) {
    LockGuard guard(&self->lock);
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    HashEntry_2736de0* entries = self->entries;
    HashEntry_2736de0* match = 0;
    if (entries) {
        HashEntry_2736de0* e = &entries[hash & (self->cap - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) {
                    match = e;
                    break;
                }
                e = e->next;
            } while (e && e != self->sentinel);
        }
    }
    bool found = (match != 0);
    if (found) {
        RefObj_2736de0* ref = match->val;
        if (ref) {
            _InterlockedIncrement(reinterpret_cast<long*>(&ref->refCount));
            if ((_InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->refCount), -1) - 1) == 0) {
                FUN_142703a20(ref);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, ref, 0);
            }
        }
    }
    return found;
}
}   // namespace f4m_142736de0
