// src/f4staging/f4blk_140d60000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d60120
namespace f4m_140d60120 {
extern "C" void FUN_1400244d0(void* lock, uint32_t spin);
extern "C" void FUN_140d60440(void* message);
extern "C" void* FUN_142936d38(void* destination, int value, size_t count);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

extern "C" uint8_t DAT_1437905d8;
extern "C" uint32_t DAT_145ac64e8;
// The engine's spin lock.  src: modding community
struct SpinLock
{
    uint32_t m_uOwningThread;    // 0x00
    volatile long m_uLockCount;  // 0x04
};

extern "C" SpinLock DAT_145ac6528;

// The message posted to the target.  src: reasoned name
struct PostMessage
{
    uint32_t m_uType;        // 0x00
    uint32_t m_uField04;     // 0x04
    uint32_t m_uValue;       // 0x08
    uint32_t m_uField0c;     // 0x0c
    void* m_pPayload;        // 0x10
    uint8_t m_auRest[0x68];  // 0x18
};

// The object that receives the message.  src: reasoned name
struct MessageSink
{
    virtual void m_vfunc00();
    virtual bool m_vfunc08(PostMessage* message);
};

// The poster object.  src: reasoned name
struct Poster
{
    uint8_t m_auGap00[0x10];
    MessageSink* m_pSink;  // 0x10
};

// src: reasoned name — posts the value and payload to the sink, or queues them.
void FUN_140d60120(Poster* self, const uint32_t* value, void* payload)
{
    if (!payload)
        return;

    PostMessage message;
    FUN_142936d38(&message, 0, sizeof(message));
    message.m_uType = 0x89;
    message.m_uValue = *value;
    message.m_pPayload = payload;

    if (DAT_1437905d8 != 0)
    {
        uint32_t posterThread = DAT_145ac64e8;
        if (posterThread != GetCurrentThreadId())
        {
            FUN_1400244d0(&DAT_145ac6528, 0);
            bool delivered = self->m_pSink->m_vfunc08(&message);

            long current = DAT_145ac6528.m_uLockCount;
            long next = current - 1;
            if (next == 0)
            {
                DAT_145ac6528.m_uOwningThread = (uint32_t)next;
                _mm_mfence();
                _InterlockedCompareExchange(&DAT_145ac6528.m_uLockCount, next, current);
            }
            else
            {
                _InterlockedDecrement(&DAT_145ac6528.m_uLockCount);
            }

            if (delivered)
                return;
        }
    }

    FUN_140d60440(&message);
}
}   // namespace f4m_140d60120

// @f4 0x140d60200
namespace f4m_140d60200 {
// src: PC_PDB_2019 0x140d60200
extern __declspec(thread) unsigned int DAT_146a8c9c0; // the calling thread's current memory context

struct MemoryContextScope_140d60200
{
    MemoryContextScope_140d60200(unsigned int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope_140d60200() { DAT_146a8c9c0 = previous; }
    unsigned int previous;
};

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();
    static MemoryManager& GetSingleton() throw();
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState) throw();
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton() throw()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSPackedTaskQueue;

class TaskQueueInterface
{
public:
    TaskQueueInterface(BSPackedTaskQueue& apQueue, BSPackedTaskQueue& apSecondaryQueue)
        : pQueue(&apQueue), pSecondaryQueue(&apSecondaryQueue), pCurrentQueue(&apQueue) {}
    static void* operator new(size_t uiSize) throw() { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static void Instantiate(BSPackedTaskQueue& apQueue, BSPackedTaskQueue& apSecondayQueue);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pCurrentQueue;
};

extern TaskQueueInterface* DAT_145ac64f0; // TaskQueueInterface singleton

void TaskQueueInterface::Instantiate(BSPackedTaskQueue& apQueue, BSPackedTaskQueue& apSecondayQueue)
{
    MemoryContextScope_140d60200 scope(0x57);
    DAT_145ac64f0 = new TaskQueueInterface(apQueue, apSecondayQueue);
}
}   // namespace f4m_140d60200
