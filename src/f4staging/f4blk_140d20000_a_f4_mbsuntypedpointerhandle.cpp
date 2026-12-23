// src/f4staging/f4blk_140d20000_a_f4_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"

// @f4 0x140d2a300
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140d2a300 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef volatile long VolatileLong;

struct BSTObjectArenaHeapAlloc {};

template <class T, class Alloc = BSTObjectArenaHeapAlloc, uint32_t PageSize = 256>
class BSTObjectArena
{
public:
    ~BSTObjectArena();

    void Push(const T& item)
    {
        void* pMem = Reserve();
        if (pMem) {
            *static_cast<T*>(pMem) = item;
        }
    }

private:
    void* Reserve();

    void* pHead;      // 0x00
    void** ppTail;    // 0x08
    void* pCurPage;   // 0x10
    void* pFreeList;  // 0x18
    T* pNext;         // 0x20
    T* pFirst;        // 0x28
    uint32_t uiCount; // 0x30
};

namespace BSTLocklessQueue
{
    template <class T, uint32_t Size, uint32_t Unknown = 0>
    class PtrMultiProdCons
    {
    public:
        void Add(T* pItem);
        T* Next();

    private:
        T* data[Size];
        __declspec(align(128)) uint32_t start;
        __declspec(align(128)) uint32_t fetched;
        __declspec(align(128)) uint32_t end;
        __declspec(align(128)) uint32_t allocated;
    };

    template <class QueueType, class T, uint32_t Size, uint32_t Unknown = 0>
    class ObjQueueBase
    {
    public:
        __declspec(align(128)) T data[Size];
        __declspec(align(128)) QueueType queued;
        __declspec(align(128)) QueueType free;
    };
}

// Back-off counter used by BSSpinLock::Lock (0x1400244d0).
struct BSSafeSleep
{
    uint32_t uiCount;

    BSSafeSleep() : uiCount(0) {}

    void DoSleep()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

// Q14: BSSpinLock::Lock (0x1400244d0) was inlined into this loop in the game binary;
// BSSpinLock.h declares it out-of-line, so a local helper reproduces the inlined lock body.
inline void LockSpinLockInline(BSSpinLock& lock)
{
    uint32_t uiThreadID = GetCurrentThreadId();
    if (lock.owningThread == uiThreadID) {
        _InterlockedIncrement(reinterpret_cast<VolatileLong*>(&lock.lockCount));
    } else {
        BSSafeSleep safeSleep;
        while (_InterlockedCompareExchange(reinterpret_cast<VolatileLong*>(&lock.lockCount), 1, 0) != 0) {
            safeSleep.DoSleep();
        }
        lock.owningThread = uiThreadID;
        _mm_mfence();
    }
}

template <class T, uint32_t Size>
class __declspec(align(128)) QueueWithOverflow
    : public BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<T, Size * 2, 0>, T, Size, 0>
{
public:
    bool Pop(T& outItem);

    void Push(const T& item)
    {
        T* pSlot = this->free.Next();
        if (pSlot) {
            *pSlot = item;
            this->queued.Add(pSlot);
        } else {
            LockSpinLockInline(overflowLock);
            overflow.Push(item);
            overflowLock.Unlock();
        }
    }

private:
    __declspec(align(128)) BSSpinLock overflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> overflow;
};

class IGCQueue
{
public:
    virtual ~IGCQueue() {}
    virtual bool PumpQueue() = 0;
    virtual const char* GetName() const = 0;
    virtual bool HasItems() const = 0;
    virtual uint32_t ItemCount() const = 0;
    virtual void Reset() = 0;
    virtual void PostCleanup() = 0;
};

class IDDQueueCollection
{
public:
    void UnregisterQueue(IGCQueue& queue);
};

extern IDDQueueCollection* DAT_145a73d10;
extern void* DAT_145a73d30;

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Alloc>
struct BSTSDMTraits
{
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Alloc>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Alloc> > : public BSTSDMTraits<T, Alloc>, public Alloc
{
    ~BSTSingletonSDMBase()
    {
        DAT_145a73d30 = 0;
    }
};

template <class T, template <class> class Alloc>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Alloc<T> > >
{
};

enum ProcessResult
{
    PROCESS_RESULT_READY = 0,
    PROCESS_RESULT_RETRY = 1,
    PROCESS_RESULT_EMPTY = 2
};

namespace
{
    struct ReferenceQueuePolicy
    {
        typedef ObjectRefHandle ItemType;
        static const uint32_t kQueueSize = 64;
        static const uint32_t kProcessQueueSize = 2048;
    };

    template <class Policy>
    class ReferenceHandleCleanupPolicy
    {
    };

    template <class Policy>
    class __declspec(align(128)) ProcessQueuePolicyBase
    {
    public:
        ProcessResult PopProcessedItem(typename Policy::ItemType& outItem)
        {
            typename Policy::ItemType item;
            if (processQueue.Pop(item)) {
                return ProcessItemImpl(item, outItem) ? PROCESS_RESULT_READY : PROCESS_RESULT_RETRY;
            }
            return PROCESS_RESULT_EMPTY;
        }

    protected:
        ~ProcessQueuePolicyBase() {}
        virtual bool ProcessItemImpl(const typename Policy::ItemType& inItem, typename Policy::ItemType& outItem) const = 0;

    private:
        __declspec(align(128)) QueueWithOverflow<typename Policy::ItemType, Policy::kProcessQueueSize> processQueue;
    };

    template <class Policy>
    class ReferenceHandleProcessPolicy : public ProcessQueuePolicyBase<Policy>
    {
    protected:
        virtual bool ProcessItemImpl(const typename Policy::ItemType& inItem, typename Policy::ItemType& outItem) const;
    };

    template <class Policy>
    class QueuePostCleanupPolicy
    {
    private:
        QueueWithOverflow<typename Policy::ItemType, Policy::kQueueSize> postCleanupQueue;
    };
}

template <
    class QueuePolicy,
    template <class> class CleanupPolicy,
    template <class> class ProcessPolicy,
    template <class> class PostCleanupPolicy>
class CleanupQueue
    : public IGCQueue
    , public BSTSingletonSDM<CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~CleanupQueue();

private:
    virtual bool PumpQueue();
    virtual const char* GetName() const;
    virtual bool HasItems() const;
    virtual uint32_t ItemCount() const;
    virtual void Reset();
    virtual void PostCleanup();

    bool CleanNextItem();

    bool ProcessNextItem()
    {
        typename QueuePolicy::ItemType item;
        ProcessResult res = ItemProcessPolicy.PopProcessedItem(item);
        if (res == PROCESS_RESULT_READY) {
            ItemQueue.Push(item);
        }
        return res != PROCESS_RESULT_EMPTY;
    }

    __declspec(align(128)) QueueWithOverflow<typename QueuePolicy::ItemType, QueuePolicy::kQueueSize> ItemQueue;
    CleanupPolicy<QueuePolicy> ItemCleanupPolicy;
    ProcessPolicy<QueuePolicy> ItemProcessPolicy;
    PostCleanupPolicy<QueuePolicy> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d2a300
template <>
CleanupQueue<
    ReferenceQueuePolicy,
    ReferenceHandleCleanupPolicy,
    ReferenceHandleProcessPolicy,
    QueuePostCleanupPolicy>::~CleanupQueue()
{
    while (ProcessNextItem()) {}
    while (CleanNextItem()) {}
    if (DAT_145a73d10) {
        DAT_145a73d10->UnregisterQueue(*this);
    }
}
}   // namespace f4m_140d2a300
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
