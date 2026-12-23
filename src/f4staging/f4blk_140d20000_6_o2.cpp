// src/f4staging/f4blk_140d20000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140d26110
namespace f4m_140d26110 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142d3b6c8;   // CleanupQueue vftable
extern void* DAT_145a73d38;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void FUN_140d27e20(ItemQueue_140d261c0* queue);
void FUN_141b66d40(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        FUN_140d27e20(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* FUN_140d26110();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::FUN_140d26110()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145a73d38 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142d3b6c8;
    queue.Init();
    if (DAT_145a73d10)
        FUN_141b66d40(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_140d26110

// @f4 0x140d261c0
namespace f4m_140d261c0 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142d3b5e8;   // CleanupQueue vftable
extern void* DAT_145a73d20;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void FUN_140d27430(ItemQueue_140d261c0* queue);
void FUN_141b66d40(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        FUN_140d27430(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* FUN_140d261c0();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::FUN_140d261c0()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145a73d20 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142d3b5e8;
    queue.Init();
    if (DAT_145a73d10)
        FUN_141b66d40(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_140d261c0

// @f4 0x140d26270
namespace f4m_140d26270 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142d3b628;   // CleanupQueue vftable
extern void* DAT_145a73d28;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void FUN_140d26a80(ItemQueue_140d261c0* queue);
void FUN_141b66d40(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        FUN_140d26a80(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* FUN_140d26270();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::FUN_140d26270()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145a73d28 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142d3b628;
    queue.Init();
    if (DAT_145a73d10)
        FUN_141b66d40(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_140d26270

// @f4 0x140d26320
namespace f4m_140d26320 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142d3b708;   // CleanupQueue vftable
extern void* DAT_145a73d40;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void FUN_140d27640(ItemQueue_140d261c0* queue);
void FUN_141b66d40(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        FUN_140d27640(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* FUN_140d26320();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::FUN_140d26320()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145a73d40 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142d3b708;
    queue.Init();
    if (DAT_145a73d10)
        FUN_141b66d40(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_140d26320

// @f4 0x140d263d0
namespace f4m_140d263d0 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142d3b7e8;   // CleanupQueue vftable
extern void* DAT_145a73d58;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void FUN_140d27850(ItemQueue_140d261c0* queue);
void FUN_141b66d40(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        FUN_140d27850(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* FUN_140d263d0();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::FUN_140d263d0()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145a73d58 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142d3b7e8;
    queue.Init();
    if (DAT_145a73d10)
        FUN_141b66d40(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_140d263d0

// @f4 0x140d26480
namespace f4m_140d26480 {
// CleanupQueue<MovieResourceQueuePolicy, MovieResourceCleanupPolicy, DoNothingProcessPolicy,
// QueuePostCleanupPolicy>::CleanupQueue() -- Game/Misc/DeferredDeleter.cpp

struct MovieResource;
class IDDQueueCollection;

extern void* DAT_145a73d68;                       // BSTSingletonSDM<CleanupQueue<MovieResource...>>::pinstanceS
extern IDDQueueCollection* DAT_145a73d10;         // IDDQueueCollection::pInstanceS

void FUN_141b66d40(IDDQueueCollection* collection, void* queue);   // IDDQueueCollection::RegisterQueue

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

        uint8_t storage[0x580];
    };
}

struct OverflowList
{
    OverflowList() :
        pHead(0),
        pTail(this),
        unk10(0),
        unk18(0),
        unk20(0),
        unk28(0),
        unk30(0)
    {
    }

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

    QueueCounts kCounts;
    OverflowList kOverflow;
};

class IGCQueue
{
public:
    IGCQueue() {}

    virtual void ProcessQueue() = 0;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class OP>
struct BSTSingletonSDM
{
    BSTSingletonSDM() { DAT_145a73d68 = static_cast<T*>(this); }
};

namespace
{
    struct MovieResourceQueuePolicy
    {
        typedef MovieResource ItemType;
    };

    template <class POLICY>
    class MovieResourceCleanupPolicy
    {
    };

    // Items whose cleanup must wait are parked in a second queue.
    template <class POLICY>
    class QueuePostCleanupPolicy
    {
    public:
        QueueWithOverflow<typename POLICY::ItemType, 4> PendingQueue;
    };
}

template <class POLICY>
class DoNothingProcessPolicy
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

    virtual void ProcessQueue();

    QueueWithOverflow<typename POLICY::ItemType, 4> ItemQueue;
    CLEANUP<POLICY> ItemCleanupPolicy;
    PROCESS<POLICY> ItemProcessPolicy;
    POSTCLEANUP<POLICY> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d26480
template <>
CleanupQueue<MovieResourceQueuePolicy, MovieResourceCleanupPolicy, DoNothingProcessPolicy,
             QueuePostCleanupPolicy>::CleanupQueue()
{
    if (DAT_145a73d10)
        FUN_141b66d40(DAT_145a73d10, this);
}
}   // namespace f4m_140d26480

// @f4 0x140d26570
namespace f4m_140d26570 {

// CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy,
// DoNothingPostCleanupPolicy>::CleanupQueue() -- Game/Misc/DeferredDeleter.cpp

class MuzzleFlash;
class IDDQueueCollection;

extern void* DAT_145a73d60;                       // BSTSingletonSDM<CleanupQueue<MuzzleFlash...>>::pinstanceS
extern IDDQueueCollection* DAT_145a73d10;         // IDDQueueCollection::pInstanceS

void FUN_141b66d40(IDDQueueCollection* collection, void* queue);   // IDDQueueCollection::RegisterQueue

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

        uint8_t storage[0x900];
    };
}

struct OverflowList
{
    OverflowList() :
        pHead(0),
        pTail(this),
        unk10(0),
        unk18(0),
        unk20(0),
        unk28(0),
        unk30(0)
    {
    }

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

    QueueCounts kCounts;
    OverflowList kOverflow;
};

class IGCQueue
{
public:
    IGCQueue() {}

    virtual void ProcessQueue() = 0;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class OP>
struct BSTSingletonSDM
{
    BSTSingletonSDM() { DAT_145a73d60 = static_cast<T*>(this); }
};

namespace
{
    struct MuzzleFlashQueuePolicy
    {
        typedef const MuzzleFlash* ItemType;
    };

    template <class POLICY>
    class PointerCleanupPolicy
    {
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

    virtual void ProcessQueue();

    QueueWithOverflow<typename POLICY::ItemType, 32> ItemQueue;
    CLEANUP<POLICY> ItemCleanupPolicy;
    PROCESS<POLICY> ItemProcessPolicy;
    POSTCLEANUP<POLICY> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d26570
template <>
CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy,
             DoNothingPostCleanupPolicy>::CleanupQueue()
{
    if (DAT_145a73d10)
        FUN_141b66d40(DAT_145a73d10, this);
}
}   // namespace f4m_140d26570

// @f4 0x140d26620
namespace f4m_140d26620 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142d3b7a8;   // CleanupQueue vftable
extern void* DAT_145a73d50;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void FUN_140d28030(ItemQueue_140d261c0* queue);
void FUN_141b66d40(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        FUN_140d28030(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* FUN_140d26620();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::FUN_140d26620()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145a73d50 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142d3b7a8;
    queue.Init();
    if (DAT_145a73d10)
        FUN_141b66d40(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_140d26620

// @f4 0x140d266d0
namespace f4m_140d266d0 {
// src: PC_PDB_2019 0x140d266d0
extern char DAT_142d3b428;
extern char DAT_142d3b688;
extern char DAT_142d3b678;
extern void* DAT_145a73d30;
extern void* DAT_145a73d10;

extern "C" void* FUN_140d27220(void* self);
extern "C" void FUN_140d28240(void* self);
extern "C" void FUN_141b66d40(void* collection, void* queue);

// The two-word header of a queue policy. The count is published to other
// threads, so the pair is also read as a single word.
typedef volatile uint64_t QueueHeaderBits;

struct QueueHeader {
    uint32_t owner;
    volatile uint32_t count;
};

// The head node kept by each policy: the item link points at itself while the
// queue is empty, and the slots behind it start cleared.
struct QueueNode {
    void* item;
    void* next;
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    uint32_t count;
};

// Fields of the cleanup queue that this constructor initialises. src: PC_PDB_2019
struct CleanupQueue {
    void* vptr;
    void* singletonBase;
    char pad[0x70];
    char itemQueue[0xd00];
    QueueHeader cleanupHeader;
    QueueNode cleanupNode;
    char gap[0xe80 - 0xd88 - sizeof(QueueNode)];
    void* processVptr;
    char gap2[0x13380 - 0xe88];
    char postQueue[0xd00];
    QueueHeader postHeader;
    QueueNode postNode;
};

void* FUN_140d266d0(void* self)
{
    int zero = 0;
    *(void**)self = &DAT_142d3b428;

    void* p = (char*)self + 8;
    if (p) {
        DAT_145a73d30 = (char*)p - 8;
    } else {
        DAT_145a73d30 = (void*)zero;
    }

    void* rcx = (char*)self - (-0x80);
    *(void**)((char*)rcx - 0x80) = &DAT_142d3b688;

    FUN_140d27220(rcx);

    QueueHeader* header = (QueueHeader*)((char*)self + 0xd80);
    header->owner = zero;
    header->count = zero;
    uint64_t bits = *(QueueHeaderBits*)header;
    (void)bits;

    void* node = (char*)self + 0xd88;
    *(void**)node = (void*)zero;
    *(void**)((char*)node + 8) = node;
    *(void**)((char*)node + 0x10) = (void*)zero;
    *(void**)((char*)node + 0x18) = (void*)zero;
    *(void**)((char*)node + 0x20) = (void*)zero;
    *(void**)((char*)node + 0x28) = (void*)zero;
    *(int*)((char*)node + 0x30) = zero;

    FUN_140d28240((char*)self + 0xe80);
    *(void**)((char*)self + 0xe80) = &DAT_142d3b678;

    FUN_140d27220((char*)self + 0x13380);

    QueueHeader* postHeader = (QueueHeader*)((char*)self + 0x14080);
    postHeader->owner = zero;
    postHeader->count = zero;
    bits = *(QueueHeaderBits*)postHeader;
    (void)bits;

    void* node2 = (char*)self + 0x14088;
    *(void**)node2 = (void*)zero;
    *(void**)((char*)node2 + 8) = node2;
    *(void**)((char*)node2 + 0x10) = (void*)zero;
    *(void**)((char*)node2 + 0x18) = (void*)zero;
    *(void**)((char*)node2 + 0x20) = (void*)zero;
    *(void**)((char*)node2 + 0x28) = (void*)zero;
    *(int*)((char*)node2 + 0x30) = zero;

    void* collection = DAT_145a73d10;
    if (collection) {
        FUN_141b66d40(collection, self);
    }
    return self;
}
}   // namespace f4m_140d266d0

// @f4 0x140d26900
namespace f4m_140d26900 {
void FUN_140d26a80(void* apThis);

void* FUN_140d26900(void* apThis)
{
	FUN_140d26a80(apThis);
	return apThis;
}
}   // namespace f4m_140d26900

// @f4 0x140d26920
namespace f4m_140d26920 {
void FUN_140d26c60(void* apThis);

void* FUN_140d26920(void* apThis)
{
	FUN_140d26c60(apThis);
	return apThis;
}
}   // namespace f4m_140d26920

// @f4 0x140d26940
namespace f4m_140d26940 {
void FUN_140d26e40(void* apThis);

void* FUN_140d26940(void* apThis)
{
	FUN_140d26e40(apThis);
	return apThis;
}
}   // namespace f4m_140d26940

// @f4 0x140d26960
namespace f4m_140d26960 {
void FUN_140d27220(void* apThis);

void* FUN_140d26960(void* apThis)
{
	FUN_140d27220(apThis);
	return apThis;
}
}   // namespace f4m_140d26960

// @f4 0x140d26980
namespace f4m_140d26980 {
void FUN_140d27050(void* apThis);

void* FUN_140d26980(void* apThis)
{
	FUN_140d27050(apThis);
	return apThis;
}
}   // namespace f4m_140d26980

// @f4 0x140d269a0
namespace f4m_140d269a0 {
void FUN_140d27430(void* apThis);

void* FUN_140d269a0(void* apThis)
{
	FUN_140d27430(apThis);
	return apThis;
}
}   // namespace f4m_140d269a0

// @f4 0x140d269c0
namespace f4m_140d269c0 {
void FUN_140d27640(void* apThis);

void* FUN_140d269c0(void* apThis)
{
	FUN_140d27640(apThis);
	return apThis;
}
}   // namespace f4m_140d269c0

// @f4 0x140d269e0
namespace f4m_140d269e0 {
void FUN_140d27850(void* apThis);

void* FUN_140d269e0(void* apThis)
{
	FUN_140d27850(apThis);
	return apThis;
}
}   // namespace f4m_140d269e0

// @f4 0x140d26a00
namespace f4m_140d26a00 {
void FUN_140d27c30(void* apThis);

void* FUN_140d26a00(void* apThis)
{
	FUN_140d27c30(apThis);
	return apThis;
}
}   // namespace f4m_140d26a00

// @f4 0x140d26a20
namespace f4m_140d26a20 {
void FUN_140d27a60(void* apThis);

void* FUN_140d26a20(void* apThis)
{
	FUN_140d27a60(apThis);
	return apThis;
}
}   // namespace f4m_140d26a20

// @f4 0x140d26a40
namespace f4m_140d26a40 {
void FUN_140d27e20(void* apThis);

void* FUN_140d26a40(void* apThis)
{
	FUN_140d27e20(apThis);
	return apThis;
}
}   // namespace f4m_140d26a40

// @f4 0x140d26a60
namespace f4m_140d26a60 {
void FUN_140d28030();

void *FUN_140d26a60(void *object) {
  FUN_140d28030();
  return object;
}
}   // namespace f4m_140d26a60

// @f4 0x140d26a80
namespace f4m_140d26a80 {
class TESBoundObject;
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d26a80
template <>
ObjQueueBase<
    PtrMultiProdCons<TESBoundObject*, 128, 0>,
    TESBoundObject*,
    64,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 64; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140d26a80

// @f4 0x140d26c60
namespace f4m_140d26c60 {
class MuzzleFlash;
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d26c60
template <>
ObjQueueBase<
    PtrMultiProdCons<const MuzzleFlash*, 64, 0>,
    const MuzzleFlash*,
    32,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 32; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140d26c60

// @f4 0x140d26e40
namespace f4m_140d26e40 {
struct CleanupEntry {
    void* resource;
    unsigned state;
    CleanupEntry() : resource(0), state(0) {}
};
// The four queue positions occupy separate 128-byte regions.
struct CleanupPointerRing {
    __declspec(align(128)) CleanupEntry* items[8];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;

    CleanupPointerRing() {
        memset(items, 0, sizeof(items));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};
struct CleanupEntryQueue {
    CleanupEntry entries[4];
    CleanupPointerRing queued, free;
    CleanupEntryQueue();
};
extern void FUN_140d2bde0(CleanupPointerRing*, CleanupEntry*);
CleanupEntryQueue::CleanupEntryQueue() {
    for (unsigned i = 0; i < 4; ++i)
        FUN_140d2bde0(&free, &entries[i]);
}
}   // namespace f4m_140d26e40
