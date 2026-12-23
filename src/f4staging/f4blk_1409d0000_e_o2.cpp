// src/f4staging/f4blk_1409d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1409de140
namespace f4m_1409de140 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint8_t flag);

extern uint64_t DAT_145a5f730;
extern uint64_t DAT_145a5f738;
extern uint32_t DAT_145a5f740;
extern uint32_t DAT_145a5f748;
extern uint32_t DAT_145a5f720;
extern uint32_t DAT_145a5f724;
extern uint32_t DAT_145a5f728;
extern uint32_t DAT_145a5f72c;
extern uint32_t DAT_1438cce04;

struct Object_1409de140
{
    uint8_t unk00[0x08];       
    uint8_t unk08[0x38];       
    uint8_t flag40;            
    uint8_t unk41[0x07];       
    BSSpinLock lock;           
};

void* FUN_1409de140(Object_1409de140* object)
{
    if ((DAT_145a5f748 & 1) == 0)
    {
        DAT_145a5f748 |= 1;
        DAT_145a5f730 = 0;
        DAT_145a5f738 = 0;
        DAT_145a5f740 = 0;
        uint32_t value = DAT_1438cce04;
        DAT_145a5f720 = value;
        DAT_145a5f724 = value;
        DAT_145a5f728 = value;
        DAT_145a5f72c = value;
    }

    BSSpinLock* lock = &object->lock;
    FUN_1400244d0(lock, 0);

    uint8_t flag = object->flag40;

    if (lock != 0)
    {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    void* result;
    if (flag != 0)
        result = object->unk08;
    else
        result = &DAT_145a5f720;

    return result;
}
}   // namespace f4m_1409de140
