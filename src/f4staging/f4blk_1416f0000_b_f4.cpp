// src/f4staging/f4blk_1416f0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"

// @f4 0x1416fb9f0
namespace f4m_1416fb9f0 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy,
// DoNothingPostCleanupPolicy>: a queue of objects released a few at a time.  src: modding community (Buffout 4 PDB)
class GlobalTransitionDataCleanupQueue {
public:
    bool PumpQueue();

    // CleanupQueue::CleanNextItem  // src: modding community (Buffout 4 PDB)
    bool FUN_1416fa210();
};

// Releases the next queued item in memory context 115; returns whether there was one.  src: modding community
// (Buffout 4 PDB)
bool GlobalTransitionDataCleanupQueue::PumpQueue()
{
    MemoryContextScope context(115);
    return FUN_1416fa210() ? true : false;
}
}   // namespace f4m_1416fb9f0

// @f4 0x1416fba60
namespace f4m_1416fba60 {
class hkbBehaviorGraph {
public:
    class GlobalTransitionData : public hkReferencedObject {
    public:
        int m_pad[4];
    };
};
typedef hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> TransitionPtr;

struct ItemQueueData {
    char m_storage[3584];
};
struct ItemArena {
    char m_storage[8];
};

extern bool FUN_1416f9f90(ItemQueueData *self, const TransitionPtr &apObj);
extern void *FUN_1416fc080(ItemArena *self);

struct QueueWithOverflow {
    ItemQueueData ItemQueue;
    BSSpinLock OverflowLock;
    ItemArena OverflowA;
    void Push(const TransitionPtr &aItem);
};

// src: PC_PDB_2019 0x1416fba60
void QueueWithOverflow::Push(const TransitionPtr &aItem) {
    if (!FUN_1416f9f90(&ItemQueue, aItem)) {
        BSAutoLock<BSSpinLock> guard(OverflowLock);
        TransitionPtr *slot = static_cast<TransitionPtr *>(FUN_1416fc080(&OverflowA));
        if (slot) {
            new (slot) TransitionPtr(aItem);
        }
    }
}
}   // namespace f4m_1416fba60
