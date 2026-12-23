// src/f4staging/f4blk_140d30000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140d325a0
namespace f4m_140d325a0 {
struct KeyHandler
{
    virtual bool Handle(uint32_t& key, void* argument);

    uint8_t unknown008[0x78];
    uint8_t table;
};

bool FUN_140d318e0(void* table, uint32_t& key);

// 2 when the table yields no key, otherwise 0 when the handler accepts it and 1 when it does not.
int FUN_140d325a0(KeyHandler* handler, void* argument)
{
    uint32_t key = 0;
    int result = 2;
    if (FUN_140d318e0(&handler->table, key))
        result = handler->Handle(key, argument) ? 0 : 1;
    return result;
}
}   // namespace f4m_140d325a0

// @f4 0x140d32690
namespace f4m_140d32690 {
extern __declspec(thread) volatile int DAT_146a8c9c0;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void FUN_140d32690()
{
    DAT_146a8c9c0 = DAT_146a8c9c0;
}
}   // namespace f4m_140d32690

// @f4 0x140d326b0
namespace f4m_140d326b0 {
extern __declspec(thread) volatile int DAT_146a8c9c0;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void FUN_140d326b0()
{
    DAT_146a8c9c0 = DAT_146a8c9c0;
}
}   // namespace f4m_140d326b0

// @f4 0x140d326d0
namespace f4m_140d326d0 {
extern __declspec(thread) volatile int DAT_146a8c9c0;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void FUN_140d326d0()
{
    DAT_146a8c9c0 = DAT_146a8c9c0;
}
}   // namespace f4m_140d326d0

// @f4 0x140d326f0
namespace f4m_140d326f0 {
extern __declspec(thread) volatile int DAT_146a8c9c0;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void FUN_140d326f0()
{
    DAT_146a8c9c0 = DAT_146a8c9c0;
}
}   // namespace f4m_140d326f0

// @f4 0x140d32710
namespace f4m_140d32710 {
// Per-thread 32-bit slot of the animation cleanup queue. It is volatile, so
// the read and the write-back below both stay in the generated code.
extern __declspec(thread) volatile int32_t DAT_146a8c9c0;

void FUN_140d32710()
{
    DAT_146a8c9c0 = DAT_146a8c9c0;
}
}   // namespace f4m_140d32710

// @f4 0x140d32940
namespace f4m_140d32940 {
extern __declspec(thread) volatile int DAT_146a8c9c0;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void FUN_140d32940()
{
    DAT_146a8c9c0 = DAT_146a8c9c0;
}
}   // namespace f4m_140d32940

// @f4 0x140d32960
namespace f4m_140d32960 {
extern __declspec(thread) volatile int DAT_146a8c9c0;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void FUN_140d32960()
{
    DAT_146a8c9c0 = DAT_146a8c9c0;
}
}   // namespace f4m_140d32960

// @f4 0x140d32b70
namespace f4m_140d32b70 {
extern __declspec(thread) volatile int DAT_146a8c9c0;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void FUN_140d32b70()
{
    DAT_146a8c9c0 = DAT_146a8c9c0;
}
}   // namespace f4m_140d32b70

// @f4 0x140d32d60
namespace f4m_140d32d60 {
extern "C" void FUN_14072e880(void* self);

struct RefCounted_140d32d60 {
    void* vtable;
    volatile long refCount;
};

extern "C" bool FUN_140d32d60(void* self, RefCounted_140d32d60** src, RefCounted_140d32d60** dst)
{
    FUN_14072e880(*src);
    RefCounted_140d32d60* oldPtr = *dst;
    RefCounted_140d32d60* newPtr = *src;
    if (oldPtr != newPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->refCount);
        }
        *dst = newPtr;
        if (oldPtr != nullptr) {
            long prev = _InterlockedExchangeAdd(&oldPtr->refCount, -1);
            if (prev - 1 == 0) {
                void** vtbl = *reinterpret_cast<void***>(oldPtr);
                reinterpret_cast<void(*)(RefCounted_140d32d60*)>(vtbl[1])(oldPtr);
            }
        }
    }
    return true;
}
}   // namespace f4m_140d32d60

// @f4 0x140d32e40
namespace f4m_140d32e40 {
struct BSPointerHandle
{
    uint32_t uiHandle;
    BSPointerHandle() : uiHandle(0) {}
};

struct OverflowQueue64
{
    uint8_t pad[0xE00];
};

struct OverflowQueue2048
{
    uint8_t pad[0x100];
};

extern "C" bool FUN_140d318e0(OverflowQueue2048* apQueue, BSPointerHandle& arOut);
extern "C" void FUN_140d33ac0(OverflowQueue64* apQueue, const BSPointerHandle& arIn);

class ReferenceHandleProcessPolicy
{
public:
    virtual bool Process(const BSPointerHandle& arIn, BSPointerHandle& arOut);
    uint8_t pad08[0x78];
};

class CleanupQueue
{
public:
    enum ProcessResult
    {
        kSuccess = 0,
        kFailure = 1,
        kEmpty = 2
    };

    uint8_t pad00[0x80];
    OverflowQueue64 kPostQueue;
    ReferenceHandleProcessPolicy kProcessPolicy;
    OverflowQueue2048 kInputQueue;

    bool ProcessNextItem();
};

// src: PC_PDB_2019 0x140d32e40
bool CleanupQueue::ProcessNextItem()
{
    BSPointerHandle kOutHandle;
    BSPointerHandle kInHandle;
    ProcessResult eResult = kEmpty;
    ReferenceHandleProcessPolicy& rProcess = kProcessPolicy;
    OverflowQueue64& rPost = kPostQueue;

    if (FUN_140d318e0(&kInputQueue, kInHandle))
    {
        eResult = rProcess.Process(kInHandle, kOutHandle) ? kSuccess : kFailure;
        if (eResult == kSuccess)
        {
            FUN_140d33ac0(&rPost, kOutHandle);
        }
    }

    return eResult != kEmpty;
}
}   // namespace f4m_140d32e40

// @f4 0x140d32ec0
namespace f4m_140d32ec0 {
struct TempEffect_140d32ec0
{
    virtual void unk00();
    virtual void Release();

    long refCount;                       
};

static inline void IncRef_140d32ec0(TempEffect_140d32ec0* object)
{
    if (object)
        _InterlockedIncrement(&object->refCount);
}

static inline void DecRef_140d32ec0(TempEffect_140d32ec0* object)
{
    if (object)
    {
        long remaining = _InterlockedDecrement(&object->refCount);
        if (remaining == 0)
            object->Release();
    }
}

struct OverflowQueue_140d32ec0
{
    uint8_t unk00[0x80];                 
};

struct Filter_140d32ec0
{
    virtual bool unk00(TempEffect_140d32ec0** popped, TempEffect_140d32ec0** output);

    uint8_t unk08[0x78];                 
    OverflowQueue_140d32ec0 overflow;    
};

struct PrimaryQueue_140d32ec0
{
    uint8_t unk00[0x100];                
};

struct NextQueue_140d32ec0
{
    uint8_t unk00[0x300];                
};

struct Arena_140d32ec0
{
    uint8_t unk00[0x80];                 
};

bool FUN_140d32060(OverflowQueue_140d32ec0* queue, TempEffect_140d32ec0** result);
TempEffect_140d32ec0** FUN_140d30e30(NextQueue_140d32ec0* queue);
void FUN_140d2c340(PrimaryQueue_140d32ec0* queue, TempEffect_140d32ec0** slot);
TempEffect_140d32ec0** FUN_140d35290(Arena_140d32ec0* arena);

struct Processor_140d32ec0
{
    uint8_t unk000[0x100];               
    PrimaryQueue_140d32ec0 primaryQueue; 
    uint8_t unk200[0x200];               
    NextQueue_140d32ec0 nextQueue;       
    BSSpinLock lock;                     
    Arena_140d32ec0 arena;               
    uint8_t unk788[0x78];                
    Filter_140d32ec0 filter;             
};

// src: PC_PDB_2019 0x140d32ec0
bool FUN_140d32ec0(Processor_140d32ec0* processor)
{
    Filter_140d32ec0* filter = &processor->filter;
    TempEffect_140d32ec0* output = 0;
    TempEffect_140d32ec0* popped = 0;
    int status = 2;

    if (FUN_140d32060(&filter->overflow, &popped))
        status = !filter->unk00(&popped, &output);
    DecRef_140d32ec0(popped);

    if (status == 0)
    {
        TempEffect_140d32ec0** slot = FUN_140d30e30(&processor->nextQueue);
        if (slot)
        {
            TempEffect_140d32ec0* previous = (&slot[0])[0];
            TempEffect_140d32ec0* outgoing = (&output)[0];
            if (previous != outgoing)
            {
                IncRef_140d32ec0(outgoing);
                (&slot[0])[0] = outgoing;
                DecRef_140d32ec0(previous);
            }
            FUN_140d2c340(&processor->primaryQueue, slot);
        }
        else
        {
            BSSpinLock* lock = &processor->lock;
            lock->Lock();
            TempEffect_140d32ec0** freeSlot = FUN_140d35290(&processor->arena);
            if (freeSlot)
            {
                (&freeSlot[0])[0] = output;
                TempEffect_140d32ec0* held = output;
                IncRef_140d32ec0(held);
                (&freeSlot[0])[0] = held;
            }
            if (lock)
                lock->Unlock();
        }
    }

    bool result = status != 2;
    DecRef_140d32ec0(output);
    return result;
}
}   // namespace f4m_140d32ec0
