// src/f4staging/f4blk_1424d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1424d9ef0
namespace f4m_1424d9ef0 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

struct TaskSlot
{
    void* task;
};

void FUN_1424e3f80(TaskSlot* slot);

// Worker that runs one task at a time and signals an event when started.
struct TaskWorker
{
    uint8_t unk00[0x98];
    void* startEvent;   // 0x98
    uint8_t unka0[8];
    TaskSlot current;   // 0xa8

    void FUN_1424da5d0();
    void FUN_1424da6d0();
    bool FUN_1424d9ef0();
};

// Starts the next task when idle; false while a task is still running.
bool TaskWorker::FUN_1424d9ef0()
{
    TaskSlot* slot = &current;
    if (!slot->task)
    {
        FUN_1424e3f80(slot);
        FUN_1424da5d0();
        FUN_1424da6d0();
        SetEvent(startEvent);
        return true;
    }
    return false;
}
}   // namespace f4m_1424d9ef0

// @f4 0x1424d9f40
namespace f4m_1424d9f40 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock_1424d9f40
{
    volatile long refCount;
};

// An object holding a reference-counted block at +0xa8.
struct BlockOwner_1424d9f40
{
    uint64_t unk00[21];
    RefCountedBlock_1424d9f40* block;
};

void FUN_1424e3cb0(RefCountedBlock_1424d9f40* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Detaches the held block; the last owner runs its finaliser and hands the
// block to the default allocator.
void FUN_1424d9f40(BlockOwner_1424d9f40* owner)
{
    RefCountedBlock_1424d9f40* object = owner->block;
    if (object == nullptr)
        return;

    owner->block = nullptr;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_1424e3cb0(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1424d9f40

// @f4 0x1424d9fd0
namespace f4m_1424d9fd0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long ms);

struct Waiter_1424d9fd0
{
    uint8_t pad[0xA0];
    void* handle;   // 0xA0

    bool FUN_1424d9fd0();
};

bool Waiter_1424d9fd0::FUN_1424d9fd0()
{
    return WaitForSingleObject(handle, 0) == 0;
}
}   // namespace f4m_1424d9fd0
