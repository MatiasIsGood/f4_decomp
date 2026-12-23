// src/f4staging/f4blk_140d60000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x140d6a2a0
namespace f4m_140d6a2a0 {
struct TextureUpdateTask {
    virtual bool Process();
};

extern BSSpinLock DAT_145ac6630;
extern bool DAT_145ac65bb;
extern bool DAT_143791ee0;
extern int DAT_145ac6658;
extern bool DAT_145ac665c;
extern int DAT_145ac65d4;
extern unsigned DAT_145ac65d8;
extern int64_t DAT_145ac6648;
extern int64_t DAT_145ac6650;
extern float DAT_143845850;
extern TextureUpdateTask* DAT_143791d80[];
extern __declspec(thread) int DAT_146a8c9c0;
int64_t FUN_141b158f0();

struct ScopedThreadTag {
    int previous;
    explicit ScopedThreadTag(int tag) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
    ~ScopedThreadTag() { DAT_146a8c9c0 = previous; }
};

struct TextureUpdateStage {
    static void Update(float afTime);
};

// src: PC_PDB_2019 0x140d6a2a0
void TextureUpdateStage::Update(float afTime)
{
    BSSpinLock& lock = DAT_145ac6630;
    uint32_t threadId = GetCurrentThreadId();
    if (lock.owningThread == threadId) {
        _InterlockedIncrement((long*)&lock.lockCount);
    } else {
        bool acquired = _InterlockedCompareExchange((long*)&lock.lockCount, 1, 0) == 0;
        if (!acquired) {
            return;
        }
        lock.owningThread = threadId;
        _mm_mfence();
    }
    if (DAT_145ac65bb && DAT_143791ee0) {
        DAT_145ac6658 = 0;
        ScopedThreadTag scopedTag(0x56);
        DAT_145ac665c = false;
        DAT_145ac6648 = FUN_141b158f0();
        ++DAT_145ac65d4;
        DAT_145ac6650 = (int64_t)(DAT_143845850 * afTime);
        while (!DAT_143791d80[DAT_145ac65d8]->Process()) {
        }
    }
    lock.Unlock();
}
}   // namespace f4m_140d6a2a0
