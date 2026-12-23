// src/f4staging/f4blk_142760000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142768060
namespace f4m_142768060 {
struct Item_142768060 {
    explicit Item_142768060(void* a_value) : value(a_value) {}
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    void* value;
};

struct ItemArray_142768060 {
    void Push(void* a_item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        const uint32_t index = count.AddUninitialized(functor, allocator.capacity, 8);
        if (index != 0xffffffff) {
            new (static_cast<Item_142768060*>(allocator.data) + index) Item_142768060(a_item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

namespace BSScript { namespace Internal {
class CodeTasklet;

class VirtualMachine {
public:
    void PushTask(CodeTasklet* apTask);

    uint8_t unk0000[0x240];
    BSSpinLock lock;                  // +0x240
    uint8_t unk0248[0x82a0 - 0x248];
    ItemArray_142768060 tasks;        // +0x82a0
};
} }

// src: PC_PDB_2019 0x142768060
// Appends the tasklet to the task array under the lock.
void BSScript::Internal::VirtualMachine::PushTask(CodeTasklet* apTask)
{
    BSAutoLock<BSSpinLock> guard(lock);
    tasks.Push(apTask);
}
}   // namespace f4m_142768060
