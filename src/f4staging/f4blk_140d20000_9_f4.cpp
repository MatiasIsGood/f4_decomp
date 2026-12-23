// src/f4staging/f4blk_140d20000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d29ce0
namespace f4m_140d29ce0 {
class BSAnimationGraphManager {
public:
    // Slot 0: destroys the manager and frees its memory when the low flag bit is set.
    virtual void* DeleteThis(unsigned int auiFlags);

    long DecRef() {
        return _InterlockedDecrement(&m_uiRefCount);
    }

    long m_uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* m_pObject;

    BSTSmartPointer() : m_pObject(0) {}

    ~BSTSmartPointer() {
        T* pObject = m_pObject;
        if (pObject && pObject->DecRef() == 0) {
            pObject->DeleteThis(1);
        }
    }

    void reset() {
        if (m_pObject && m_pObject->DecRef() == 0) {
            m_pObject->DeleteThis(1);
        }
        m_pObject = 0;
    }
};

extern void FUN_140d29330(void* apArena);

template <class T, int PageSize>
class BSTObjectArena {
public:
    uint64_t m_ullHead;

    ~BSTObjectArena() {
        FUN_140d29330(this);
    }
};

template <class T, int Size>
class QueueWithOverflow {
public:
    bool Pop(T& arItem);

    T m_aQueue[Size];
    uint64_t m_aQueueMeta[385];
    BSTObjectArena<T, 256> m_Overflow;
};

extern const void* const DAT_142d3b5e8[];
extern const void* const DAT_142d3b428[];

class IGCQueue {
public:
    const void* const* m_pVtable;

    ~IGCQueue() {
        m_pVtable = DAT_142d3b428;
    }
};

class IDDQueueCollection {
public:
    void UnregisterQueue(IGCQueue& arQueue);
};

extern IDDQueueCollection* DAT_145a73d10;
extern void* DAT_145a73d20;

template <class T>
class BSTSingletonSDM {
public:
    ~BSTSingletonSDM() {
        DAT_145a73d20 = 0;
    }
};

struct AnimationQueuePolicy {
    typedef BSTSmartPointer<BSAnimationGraphManager> ItemType;
};

class DoNothingCleanupPolicy {};
class DoNothingProcessPolicy {};
class DoNothingPostCleanupPolicy {};

template <class QueuePolicy, class CleanupPolicy, class ProcessPolicy, class PostCleanupPolicy>
class CleanupQueue : public IGCQueue, public BSTSingletonSDM<CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy> > {
public:
    uint64_t m_aHeader[15];
    QueueWithOverflow<typename QueuePolicy::ItemType, 64> ItemQueue;

    ~CleanupQueue();
};

// src: PC_PDB_2019 0x140d29ce0
template <>
CleanupQueue<AnimationQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>::~CleanupQueue() {
    m_pVtable = DAT_142d3b5e8;
    // Drain the queue, releasing each animation graph manager that was still waiting.
    bool bPopped;
    do {
        AnimationQueuePolicy::ItemType kItem;
        bPopped = ItemQueue.Pop(kItem);
        kItem.reset();
    } while (bPopped);

    if (DAT_145a73d10) {
        DAT_145a73d10->UnregisterQueue(*this);
    }
}
}   // namespace f4m_140d29ce0

// @f4 0x140d29dc0
namespace f4m_140d29dc0 {
// CleanupQueue<BaseObjectQueuePolicy, FormPointerCleanupPolicy, DoNothingProcessPolicy,
// DoNothingPostCleanupPolicy>::~CleanupQueue() -- Game/Misc/DeferredDeleter.cpp

class IGCQueue;

class TESForm
{
public:
    virtual ~TESForm();
};

class TESBoundObject : public TESForm
{
};

class TESDataHandler
{
public:
    void ReleaseForm(TESForm* form);
};

extern TESDataHandler* DAT_1458cf080;             // TESDataHandler pinstanceS
extern void* DAT_145a73d28;                       // BSTSingletonSDM<CleanupQueue<BaseObject...>>::pinstanceS

class IDDQueueCollection
{
public:
    void UnregisterQueue(IGCQueue& queue);
};

extern IDDQueueCollection* DAT_145a73d10;         // IDDQueueCollection::pInstanceS

template <class T, int SIZE>
class QueueWithOverflow;

namespace BSTLocklessQueue
{
    template <class T, int SIZE, int FLAGS>
    class PtrMultiProdCons;

    template <class Q, class T, int SIZE, int FLAGS>
    class __declspec(align(128)) ObjQueueBase
    {
    private:
        ObjQueueBase();
        friend class QueueWithOverflow<T, SIZE>;

        uint8_t storage[0xe00];
    };
}

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class ALLOCATOR, int PAGE_SIZE>
class BSTObjectArena
{
public:
    BSTObjectArena() :
        pHead(0),
        pTail(this),
        unk10(0),
        unk18(0),
        unk20(0),
        unk28(0),
        unk30(0)
    {
    }

    ~BSTObjectArena();

    void* pHead;
    void* pTail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
};

struct QueueCounts
{
    QueueCounts()
    {
        uiProcessed = 0;
        uiQueued = 0;
        uint64_t snapshot = uiCounts;
        (void)snapshot;
    }

    union
    {
        struct
        {
            volatile uint32_t uiProcessed;
            volatile uint32_t uiQueued;
        };
        volatile uint64_t uiCounts;
    };
};

template <class T, int SIZE>
class QueueWithOverflow :
    public BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0>, T, SIZE, 0>
{
public:
    QueueWithOverflow() {}

    bool Pop(T& item);

    QueueCounts kCounts;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> kOverflow;
};

class IGCQueue
{
public:
    IGCQueue() {}
    virtual ~IGCQueue() {}

    virtual void ProcessQueue() = 0;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class OP>
struct BSTSingletonSDM
{
    BSTSingletonSDM() { DAT_145a73d28 = static_cast<T*>(this); }
    ~BSTSingletonSDM() { DAT_145a73d28 = 0; }
};

namespace
{
    struct BaseObjectQueuePolicy
    {
        typedef TESBoundObject* ItemType;
    };

    template <class POLICY>
    class FormPointerCleanupPolicy
    {
    public:
        void CleanupItem(typename POLICY::ItemType item)
        {
            DAT_1458cf080->ReleaseForm(item);
            delete item;
        }
    };
}

template <class POLICY>
class DoNothingProcessPolicy
{
};

template <class POLICY>
class DoNothingPostCleanupPolicy
{
};

template <class POLICY, template <class> class CLEANUP, template <class> class PROCESS,
          template <class> class POSTCLEANUP>
class CleanupQueue :
    public IGCQueue,
    public BSTSingletonSDM<CleanupQueue<POLICY, CLEANUP, PROCESS, POSTCLEANUP>, BSTSingletonSDMOpStaticBuffer>
{
public:
    CleanupQueue();
    virtual ~CleanupQueue();

    virtual void ProcessQueue();

    QueueWithOverflow<typename POLICY::ItemType, 64> ItemQueue;
    CLEANUP<POLICY> ItemCleanupPolicy;
    PROCESS<POLICY> ItemProcessPolicy;
    POSTCLEANUP<POLICY> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d29dc0
template <>
CleanupQueue<BaseObjectQueuePolicy, FormPointerCleanupPolicy, DoNothingProcessPolicy,
             DoNothingPostCleanupPolicy>::~CleanupQueue()
{
    BaseObjectQueuePolicy::ItemType item;
    bool popped;
    do
    {
        popped = ItemQueue.Pop(item);
        if (popped)
            ItemCleanupPolicy.CleanupItem(item);
    } while (popped);

    if (DAT_145a73d10)
        DAT_145a73d10->UnregisterQueue(*this);
}
}   // namespace f4m_140d29dc0
