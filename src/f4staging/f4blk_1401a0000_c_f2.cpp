// src/f4staging/f4blk_1401a0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1401ac960
namespace f4m_1401ac960 {
struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lock;
};

extern "C" void FUN_141b10930(BSReadWriteLock* lock);
extern "C" void FUN_141b10bf0(BSReadWriteLock* lock);

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoReadLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

extern const float DAT_142c4b1f0;

struct InventoryWeightFunctor {
    uint64_t vtable;
    float weight;
};

struct BGSInventoryList {
    uint8_t headerBytes[0x58];
    uint8_t DataA[0x18];
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

extern "C" void FUN_1401afab0(const void* dataA, InventoryWeightFunctor* func);

// src: PC_PDB_2019 0x1401ac960
float fn_1401ac960(const BGSInventoryList* self, InventoryWeightFunctor& arFunc) {
    if (self->fCachedWeight == DAT_142c4b1f0) {
        {
            BSAutoReadLock guard(const_cast<BSReadWriteLock*>(&self->RWLock));
            FUN_1401afab0(&self->DataA, &arFunc);
        }
        const_cast<BGSInventoryList*>(self)->fCachedWeight = arFunc.weight;
    }
    return self->fCachedWeight;
}
}   // namespace f4m_1401ac960

// @f4 0x1401ac9e0
namespace f4m_1401ac9e0 {
extern uint32_t DAT_145aa4390;
extern float DAT_142c4b1f0;
extern float DAT_1458d4a60;

uint32_t FUN_1401ac9e0(uint64_t arg1)
{
    const uint32_t value1 = DAT_145aa4390;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x74);
    if (!(value61 != value1)) {
        const float value111 = *reinterpret_cast<const float*>(arg1 + 0x70);
        const float value161 = DAT_142c4b1f0;
        if (!(value111 == value161)) {
            DAT_1458d4a60 = value111;
        }
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x70) = 0xbf800000u;
    return value1;
}
}   // namespace f4m_1401ac9e0
