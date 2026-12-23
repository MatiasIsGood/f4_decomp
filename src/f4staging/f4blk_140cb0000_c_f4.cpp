// src/f4staging/f4blk_140cb0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140cbc250
namespace f4m_140cbc250 {
// Builds the engine's job lists under memory context 0x56: sets the task
// queue's thread counts, then creates each named job list (with its own
// worker thread and wake-up event) and adds it to the job list array, keeping
// the index or owner pointer of the ones the game looks up later.

typedef void* HANDLE;
extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(HANDLE handle);

extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);

static inline void* HeapAllocate(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)DAT_1438cc980)->Allocate(size, 0, false);
}

static inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)DAT_1438cc980)->Deallocate(memory, false);
}

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    const char* data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave_FUN_140cbc250
{
    explicit ContextSave_FUN_140cbc250(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

class JobThread_FUN_141b50290
{
public:
    JobThread_FUN_141b50290(const BSFixedString& name, uint8_t priority, uint32_t threads, uint32_t stackSize,
                            uint32_t affinity, bool flag, HANDLE* wakeEvent, bool flag2);

    void* unk00;
};

void FUN_141b50370(void* thread);

struct JobTable
{
    JobTable() : table(0) {}
    const void* table;
};

class JobList : public JobThread_FUN_141b50290
{
public:
    JobList(const BSFixedString& name, uint32_t threads, uint32_t stackSize, uint32_t affinity) :
        JobThread_FUN_141b50290(name, 0x23, threads, stackSize, affinity, false, &event, false),
        event(CreateEventA(0, 0, 0, 0))
    {
    }

    static void* operator new(size_t, void* where) { return where; }
    static void operator delete(void*, void*) {}

    HANDLE event;        // 08
    JobTable work;       // 10
};

struct JobListOwner
{
    void Set(JobList* list)
    {
        JobList* old = current;
        if (list != old)
        {
            if (old)
            {
                CloseHandle(old->event);
                FUN_141b50370(old);
                HeapFree(old);
            }
            current = list;
        }
    }

    JobList* current;
};

struct JobListArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void Push(JobList* list)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, 8);
        JobList** slot = (JobList**)data + index;
        if (slot)
            *slot = list;
    }

    uint32_t PushIndex(JobList* list)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, 8);
        if (index != (uint32_t)-1)
        {
            JobList** slot = (JobList**)data + index;
            if (slot)
                *slot = list;
        }
        return index;
    }
};

struct JobListFactory
{
    JobListFactory() {}
    JobList* FUN_140cbe670(const void* table, const char* name, uint8_t priority, uint32_t threads);
};

void FUN_141b63250(int mode);
void FUN_141b62f40(void* queue, int index, int count);
void* FUN_140cbf610(void* source);

extern void* DAT_145a6bda0;
extern void* DAT_145a6bd88;
extern char DAT_145a6bdc0[];
extern uint32_t DAT_145a6bd84;
extern uint32_t DAT_145a6bd80;
extern JobListArray DAT_145a6bd40;
extern JobListOwner DAT_145a6bd30;
extern JobListOwner DAT_145a6bd38;
extern uint32_t DAT_145a6bcd8;
extern uint32_t DAT_145a6bce0;
extern uint32_t DAT_145a6bcdc;
extern uint32_t DAT_145a6bcd4;
extern uint32_t DAT_145a6bcd0;
extern char DAT_143788d80[];
extern char DAT_143788e60[];
extern char DAT_143789010[];
extern char DAT_143789090[];
extern char DAT_143789140[];
extern char DAT_143789268[];
extern char DAT_143789278[];
extern char DAT_143789288[];
extern char DAT_143789298[];

void FUN_140cbc250()
{
    ContextSave_FUN_140cbc250 save(0x56);
    FUN_141b63250(1);
    FUN_141b62f40(DAT_145a6bda0, 0, 5);
    FUN_141b62f40(DAT_145a6bda0, 1, 8);
    if (DAT_145a6bd88 == 0)
        DAT_145a6bd88 = FUN_140cbf610(DAT_145a6bdc0);

    if (!(DAT_145a6bd84 & 1))
    {
        DAT_145a6bd84 |= 1;
        DAT_145a6bd80 = 6;
    }
    uint32_t threads = DAT_145a6bd80;

    DAT_145a6bd40.Push(JobListFactory().FUN_140cbe670(DAT_143788d80, "DuringMainRenderJobList", 0x23, threads));

    void* memory = HeapAllocate(0x18);
    JobList* list = memory ? new (memory) JobList(BSFixedString("ActorUpdateJobList"), threads, 0x200, 4) : 0;
    DAT_145a6bcd8 = DAT_145a6bd40.PushIndex(list);

    DAT_145a6bd40.PushIndex(JobListFactory().FUN_140cbe670(DAT_143788e60, "AfterActorUpdateJobList", 0x23, threads));

    memory = HeapAllocate(0x18);
    list = memory ? new (memory) JobList(BSFixedString("RagdollVelocityJobList"), threads, 0x1000, 0) : 0;
    DAT_145a6bce0 = DAT_145a6bd40.PushIndex(list);
    list->work.table = DAT_143789268;

    memory = HeapAllocate(0x18);
    list = memory ? new (memory) JobList(BSFixedString("AfterPhysicsJobList"), threads, 0x200, 0) : 0;
    DAT_145a6bcdc = DAT_145a6bd40.PushIndex(list);
    list->work.table = DAT_143789278;

    memory = HeapAllocate(0x18);
    DAT_145a6bd30.Set(memory ? new (memory) JobList(BSFixedString("PostPhysicsUpdateJobList"), threads, 0x10, 0) : 0);

    DAT_145a6bd40.Push(JobListFactory().FUN_140cbe670(DAT_143789010, "Composite/AlphaRenderJobList", 0x23, threads));
    DAT_145a6bd40.Push(JobListFactory().FUN_140cbe670(DAT_143789090, "PostMainRenderJobList", 0x23, threads));

    memory = HeapAllocate(0x18);
    list = memory ? new (memory) JobList(BSFixedString("CellAttachJobList"), threads, 0x1000, 4) : 0;
    list->work.table = DAT_143789288;
    DAT_145a6bcd4 = DAT_145a6bd40.PushIndex(list);

    memory = HeapAllocate(0x18);
    list = memory ? new (memory) JobList(BSFixedString("DynamicJobList"), threads, 0x1000, 8) : 0;
    list->work.table = DAT_143789298;
    DAT_145a6bcd0 = DAT_145a6bd40.PushIndex(list);

    DAT_145a6bd40.Push(JobListFactory().FUN_140cbe670(DAT_143789140, "PostAllRenderJobList", 0x23, threads));

    memory = HeapAllocate(0x18);
    DAT_145a6bd38.Set(memory ? new (memory) JobList(BSFixedString("PlayerClothJobList"), threads, 0x1000, 8) : 0);

    save.Restore();
}
}   // namespace f4m_140cbc250
