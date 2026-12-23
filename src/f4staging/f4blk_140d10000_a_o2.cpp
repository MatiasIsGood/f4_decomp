// src/f4staging/f4blk_140d10000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140d1af70
namespace f4m_140d1af70 {
struct Worker {
    char pad[0x18];
    BSSpinLock lock;
    uint64_t field_20;
    bool initialized;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
void FUN_140d1d1e0(Worker* worker, uint32_t arg);

void FUN_140d1af70(Worker* worker, uint32_t arg)
{
    BSSpinLock* lock = &worker->lock;
    FUN_1400244d0(lock, 0);
    if (!worker->initialized) {
        uint32_t saved = DAT_146a8c9c0;
        DAT_146a8c9c0 = 8;
        FUN_140d1d1e0(worker, arg);
        worker->initialized = true;
        DAT_146a8c9c0 = saved;
    }
    lock->Unlock();
}
}   // namespace f4m_140d1af70
