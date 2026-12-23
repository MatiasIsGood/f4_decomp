// src/f4staging/f4blk_141b20000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x141b21cd0
namespace f4m_141b21cd0 {
struct Local20;

struct Local20
{
	char pad00[0x8];
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_141b22a20(unsigned __int64, unsigned __int64, void*, unsigned __int64);

void FUN_141b21cd0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Local20 kLocal20;
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x56;
	FUN_141b22a20(auiArg0, auiArg1, &kLocal20, auiArg2);
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_141b21cd0

// @f4 0x141b21d20
namespace f4m_141b21d20 {
struct Local20;

struct Local20
{
	char pad00[0x8];
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_141b22ae0(unsigned __int64, unsigned __int64, void*, unsigned __int64);

void FUN_141b21d20(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Local20 kLocal20;
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x56;
	FUN_141b22ae0(auiArg0, auiArg1, &kLocal20, auiArg2);
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_141b21d20

// @f4 0x141b21e00
namespace f4m_141b21e00 {
struct QueueLock
{
    long owner;
    long count;
};

void FUN_1400244d0(QueueLock* lock, uint32_t spinCount);

struct QueueGuard
{
    QueueLock* lock;

    void Enter(QueueLock* queueLock)
    {
        lock = queueLock;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long current = lock->count;
            long remaining = current - 1;
            if (!remaining)
            {
                lock->owner = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->count, remaining, current);
            }
            else
            {
                _InterlockedDecrement(&lock->count);
            }
        }
    }
};

struct FlagEntry
{
    uint32_t flags;
    uint32_t value;
};

struct FlagTable
{
    QueueLock lock;
    FlagEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

struct FlagOwner
{
    FlagTable& GetFlags()
    {
        const size_t flagsOffset = 0x128;
        return *reinterpret_cast<FlagTable*>(reinterpret_cast<char*>(this) + flagsOffset);
    }
};

bool FUN_141b21e00(FlagOwner* owner, uint32_t index, uint32_t mask)
{
    bool hasFlags = false;
    QueueGuard guard;
    guard.Enter(&owner->GetFlags().lock);
    if (index < owner->GetFlags().count)
        hasFlags = (owner->GetFlags().entries[index].flags & mask) == mask;
    guard.Leave();
    return hasFlags;
}
}   // namespace f4m_141b21e00

// @f4 0x141b21ea0
namespace f4m_141b21ea0 {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope141b21ea0
{
    MemoryContextScope141b21ea0(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope141b21ea0() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

namespace UserEvents
{
    enum SENDER_ID
    {
    };
}

class BSInputEnableManager;

// The original passes a lambda capturing these by reference; the same captures as a named functor.
struct EnableUserEventFunctor
{
    unsigned int* puiLayer;
    BSInputEnableManager* pManager;
    unsigned int* puiUserEventFlags;
    bool* pbEnable;
};

class BSInputEnableManager
{
public:
    void EnableUserEvent(unsigned int auiLayer, unsigned int auiUserEventFlags, bool abEnable, UserEvents::SENDER_ID aeSenderID);

    // BSInputEnableManager::NotifyLayerChanged<lambda>
    void FUN_141b232e0(const EnableUserEventFunctor& arFunctor, UserEvents::SENDER_ID aeSenderID) throw();
};

// src: PC_PDB_2019 0x141b21ea0
void BSInputEnableManager::EnableUserEvent(unsigned int auiLayer, unsigned int auiUserEventFlags, bool abEnable, UserEvents::SENDER_ID aeSenderID)
{
    MemoryContextScope141b21ea0 scope(0x56);
    EnableUserEventFunctor functor = { &auiLayer, this, &auiUserEventFlags, &abEnable };
    FUN_141b232e0(functor, aeSenderID);
}
}   // namespace f4m_141b21ea0

// @f4 0x141b21f20
namespace f4m_141b21f20 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_141b21f20
{
    explicit BSAutoLock_141b21f20(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141b21f20() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Entry_141b21f20
{
    uint32_t key;
    uint32_t flags;
};

struct Table_141b21f20
{
    char pad00[0x128];
    BSSpinLock lock;            // 0x128
    Entry_141b21f20* entries;   // 0x130
    uint32_t capacity;          // 0x138
    uint32_t pad13c;
    uint32_t count;             // 0x140

    bool FUN_141b21f20(uint32_t index, uint32_t mask);
};

bool Table_141b21f20::FUN_141b21f20(uint32_t index, uint32_t mask)
{
    bool result = false;
    BSAutoLock_141b21f20 guard(&lock);
    if (index < count)
        result = (entries[index].flags & mask) == mask;
    return result;
}
}   // namespace f4m_141b21f20

// @f4 0x141b21fc0
namespace f4m_141b21fc0 {
// Thread-local scratch value used while reporting an error through the message helper.
extern "C" __declspec(thread) int DAT_146a8c9c0;

extern "C" void FUN_141b236e0(void* a1, void** args, int argCount);

void FUN_141b21fc0(void* a1, int a2, int a3, bool a4, int a5)
{
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x56;
    void* args[4] = { &a2, a1, &a3, &a4 };
    FUN_141b236e0(a1, args, a5);
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_141b21fc0
