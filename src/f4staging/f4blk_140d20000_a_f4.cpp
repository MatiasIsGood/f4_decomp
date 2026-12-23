// src/f4staging/f4blk_140d20000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140d2a020
namespace f4m_140d2a020 {
// CleanupQueue<MovieResourceQueuePolicy, MovieResourceCleanupPolicy, DoNothingProcessPolicy,
// QueuePostCleanupPolicy>::~CleanupQueue() -- Game/Misc/DeferredDeleter.cpp

class IGCQueue;
struct BINKTEXTURESET;

class Movie
{
public:
    static void HandleDelete(BINKTEXTURESET* textureSet);
};

struct MovieResource
{
    MovieResource() : pTextureSet(0), uiFrame(0) {}

    BINKTEXTURESET* pTextureSet;
    uint32_t uiFrame;     // frame the movie was released on
};

extern uint32_t DAT_14378e3a8;                    // current render frame
extern void* DAT_145a73d68;                       // BSTSingletonSDM<CleanupQueue<MovieResource...>>::pinstanceS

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
    class __declspec(align(128)) PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T* item);

    private:
        uint8_t storage[0x280];
    };

    template <class Q, class T, int SIZE, int FLAGS>
    class __declspec(align(128)) ObjQueueBase
    {
    public:
        bool AllocAndProduce(const T& item)
        {
            T* slot = kFree.Next();
            if (!slot)
                return false;
            *slot = item;
            kUsed.Add(slot);
            return true;
        }

    private:
        ObjQueueBase();
        friend class QueueWithOverflow<T, SIZE>;

        T items[SIZE];
        Q kUsed;
        Q kFree;
    };
}

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class ALLOCATOR, int PAGE_SIZE>
class BSTObjectArena
{
public:
    ~BSTObjectArena();

private:
    void* Reserve();
    template <class U, int N> friend class QueueWithOverflow;

    void* pHead;
    void* pTail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
};

template <class T, int SIZE>
class QueueWithOverflow :
    public BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0>, T, SIZE, 0>
{
public:
    bool Pop(T& item);

    void Push(const T& item)
    {
        if (!this->AllocAndProduce(item))
        {
            BSAutoLock<BSSpinLock> locker(kLock);
            void* slot = kOverflow.Reserve();
            if (slot)
                new (slot) T(item);
        }
    }

    BSSpinLock kLock;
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
    BSTSingletonSDM() { DAT_145a73d68 = static_cast<T*>(this); }
    ~BSTSingletonSDM() { DAT_145a73d68 = 0; }
};

namespace
{
    struct MovieResourceQueuePolicy
    {
        typedef MovieResource ItemType;
    };

    // A movie's textures stay alive for two frames after release; younger ones are postponed.
    template <class POLICY>
    class MovieResourceCleanupPolicy
    {
    public:
        bool CleanupItem(typename POLICY::ItemType& item)
        {
            if (DAT_14378e3a8 - item.uiFrame < 2)
                return false;
            Movie::HandleDelete(item.pTextureSet);
            return true;
        }
    };

    template <class POLICY>
    class QueuePostCleanupPolicy
    {
    public:
        void PostponeItem(const typename POLICY::ItemType& item) { PendingQueue.Push(item); }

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
    virtual ~CleanupQueue();

    virtual void ProcessQueue();

    QueueWithOverflow<typename POLICY::ItemType, 4> ItemQueue;
    CLEANUP<POLICY> ItemCleanupPolicy;
    PROCESS<POLICY> ItemProcessPolicy;
    POSTCLEANUP<POLICY> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d2a020
template <>
CleanupQueue<MovieResourceQueuePolicy, MovieResourceCleanupPolicy, DoNothingProcessPolicy,
             QueuePostCleanupPolicy>::~CleanupQueue()
{
    bool popped;
    do
    {
        MovieResourceQueuePolicy::ItemType item;
        popped = ItemQueue.Pop(item);
        if (popped && !ItemCleanupPolicy.CleanupItem(item))
            ItemPostCleanupPolicy.PostponeItem(item);
    } while (popped);

    if (DAT_145a73d10)
        DAT_145a73d10->UnregisterQueue(*this);
}
}   // namespace f4m_140d2a020

// @f4 0x140d2a170
namespace f4m_140d2a170 {

// CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy,
// DoNothingPostCleanupPolicy>::~CleanupQueue() -- Game/Misc/DeferredDeleter.cpp

class IGCQueue;

extern char DAT_1438cc980[];                      // MemoryManager singleton buffer (cbuffer)
extern uint32_t DAT_1438cce00;                    // MemoryManager singleton init fence
extern void* DAT_145a73d60;                       // BSTSingletonSDM<CleanupQueue<MuzzleFlash...>>::pinstanceS

void FUN_141b0f450(char* buffer, uint32_t* initFence);   // MemoryManager::UpdateInitState

class IDDQueueCollection
{
public:
    void UnregisterQueue(IGCQueue& queue);
};

extern IDDQueueCollection* DAT_145a73d10;         // IDDQueueCollection::pInstanceS

class MuzzleFlash
{
public:
    ~MuzzleFlash();

    void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(memory, false);
    }
};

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
    BSTSingletonSDM() { DAT_145a73d60 = static_cast<T*>(this); }
    ~BSTSingletonSDM() { DAT_145a73d60 = 0; }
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
    public:
        void CleanupItem(typename POLICY::ItemType item) { delete item; }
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

    QueueWithOverflow<typename POLICY::ItemType, 32> ItemQueue;
    CLEANUP<POLICY> ItemCleanupPolicy;
    PROCESS<POLICY> ItemProcessPolicy;
    POSTCLEANUP<POLICY> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d2a170
template <>
CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy,
             DoNothingPostCleanupPolicy>::~CleanupQueue()
{
    MuzzleFlashQueuePolicy::ItemType item;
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
}   // namespace f4m_140d2a170

// @f4 0x140d2a4d0
namespace f4m_140d2a4d0 {
// src: PDB 1.10.155 0x140d2a4d0 (function name; the shared map does not name this address)
// src: PDB 1.10.155 (class, struct, member, method, parameter and local names, layouts and template arguments of the stand-in types)

// src: PDB 1.10.155 (bases)
class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
};

class NiAVObject : public NiObjectNET
{
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion, the assignments, Acquire, Release and
// their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(Acquire(apObject)) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    operator T*() const { return m_pObject; }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};


// src: PDB 1.10.155 (base)
class BSTempEffect : public NiObject
{
};

namespace BSTLocklessQueue
{
// src: PDB 1.10.155 (members, Add, Next); a private stand-in until include/ has it. The four counts are volatile
// as the PDB declares them, and each sits on its own 128-byte boundary, as the PDB's layouts show (offsets and sizes
// of every type that holds the queue)
template <class T, unsigned int Capacity, unsigned int Flags>
class PtrMultiProdCons
{
public:
    void Add(T* apItem);
    T* Next();

    T* QueueA[Capacity];
    __declspec(align(128)) volatile unsigned int uiQueueStart;
    __declspec(align(128)) volatile unsigned int uiQueueFetched;
    __declspec(align(128)) volatile unsigned int uiQueueEnd;
    __declspec(align(128)) volatile unsigned int uiQueueAlloced;
};

// src: PDB 1.10.155 (members, Consume, FreeObject); a private stand-in until include/ has it
template <class Queue, class T, unsigned int Capacity, unsigned int Flags>
class ObjQueueBase
{
public:
    T* Consume() { return Queued.Next(); }
    void FreeObject(T* apObject) { Free.Add(apObject); }

    T ObjectA[Capacity];
    Queue Queued;
    Queue Free;
};

// src: PDB 1.10.155 (base)
template <class T, unsigned int Capacity, unsigned int Flags>
class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, Capacity * 2, Flags>, T, Capacity, Flags>
{
};
}

// src: PDB 1.10.155 (Deallocate); a private stand-in until include/ has it
struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* apMemory) const;
};

// src: PDB 1.10.155 (base, members, Page with its members, PageEnd, RemoveHeadPage, QEmpty, QFront, ClearFront and
// their parameters, the destructor); a private stand-in until include/ has it
template <class T, class Allocation, unsigned int PageCapacity>
class BSTObjectArena : protected Allocation
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * PageCapacity];
        Page* pNext;
    };

    ~BSTObjectArena();

    static const char* PageEnd(const Page* apPage) { return reinterpret_cast<const char*>(&apPage->pNext); }

    void RemoveHeadPage(bool abFree)
    {
        Page* pOldHead = pHead;
        Page* pNewHead = pHead->pNext;
        if (pOldHead == pCurr)
        {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = pNewHead->cBuffer;
        }

        if (abFree)
        {
            this->Deallocate(pOldHead);
            pHead = pNewHead;
        }
        else
        {
            pOldHead->pNext = pAvail;
            pAvail = pHead;
            pHead = pNewHead;
        }
    }

    unsigned int QSize() const { return Size; }
    bool QEmpty() const { return Size == 0; }
    T& QFront() { return *reinterpret_cast<T*>(pCurrHeadPos); }

    void ClearFront(bool abFree)
    {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= PageEnd(pHead))
            RemoveHeadPage(abFree);
        --Size;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155 (members, Pop and its parameter); a private stand-in until include/ has it
template <class T, int Capacity>
class QueueWithOverflow
{
public:
    bool Pop(T& arItem);

    BSTLocklessQueue::ObjMultiProdCons<T, Capacity, 0> ItemQueue;
    BSSpinLock OverflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowA;
};

// src: PDB 1.10.155 (the queue interface's virtual functions)
class IGCQueue
{
public:
    virtual ~IGCQueue() {}
    virtual bool PumpQueue() = 0;
    virtual const char* GetName() const = 0;
    virtual bool HasItems() const = 0;
    virtual unsigned int ItemCount() const = 0;
    virtual unsigned int QueueSize() const = 0;
    virtual void PostCleanup() = 0;
};

class IDDQueueCollection;

// QinstancePtr's function-local static pinstanceS (src: PDB 1.10.155): the queue collection; the shared map does not
// name it
extern IDDQueueCollection* DAT_145a73d10;

// src: PDB 1.10.155 (QinstancePtr, QInstance, QInitialized)
template <class T>
struct BSTSingletonExplicit
{
    // The function-local static of QinstancePtr, read through its placeholder because the checker binds only
    // placeholders (the template has one instance here).
    static T*& QinstancePtr() { return DAT_145a73d10; }
    static T& QInstance() { return *QinstancePtr(); }
    static bool QInitialized() { return QinstancePtr() != 0; }
};

// src: PDB 1.10.155 (base, UnregisterQueue and its parameter); a private stand-in until include/ has it
class IDDQueueCollection : public BSTSingletonExplicit<IDDQueueCollection>
{
public:
    void UnregisterQueue(IGCQueue& arQueue);
};

// src: PDB 1.10.155 (the traits, the static-buffer policy, the singleton base with its policy as its private base and
// QInstancePtr, the singleton and its destructor, which clears the instance pointer)
template <class T, class Op>
struct BSTSDMTraits
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    static T*& QInstancePtr();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
    ~BSTSingletonSDM() { this->QInstancePtr() = 0; }
};


// The queue's Pop, a class template member defined beside the class as the original's header defines it. The game
// keeps it out of line (a call) but compiled its callers with this body in view.
template <class T, int Capacity>
bool QueueWithOverflow<T, Capacity>::Pop(T& arItem)
{
    bool bresult = false;
    T* pItem = ItemQueue.Consume();
    if (pItem)
    {
        arItem = *pItem;
        *pItem = T();
        ItemQueue.FreeObject(pItem);
        bresult = true;
    }
    else
    {
        BSAutoLock<BSSpinLock> locker(OverflowLock);
        if (!OverflowA.QEmpty())
        {
            arItem = OverflowA.QFront();
            OverflowA.ClearFront(true);
            bresult = true;
        }
    }

    return bresult;
}

// src: PDB 1.10.155 (the do-nothing policies and CleanupItem with its parameter)
template <class QueuePolicy>
class DoNothingCleanupPolicy
{
public:
    bool CleanupItem(const typename QueuePolicy::ItemType& arItem) { return true; }
};

template <class QueuePolicy>
class DoNothingPostCleanupPolicy
{
};

namespace
{
// src: PDB 1.10.155 (the policy)
struct TempEffectQueuePolicy
{
    typedef NiPointer<BSTempEffect> ItemType;
    enum { QueueSizeC = 16 };
};

// src: PDB 1.10.155 (the virtual function, the destructor, the member); a private stand-in until include/ has it
template <class QueuePolicy>
class ProcessQueuePolicyBase
{
public:
    ~ProcessQueuePolicyBase() {}

    virtual bool ProcessItemImpl(const typename QueuePolicy::ItemType& arItem,
                                 typename QueuePolicy::ItemType& arProcessed) const = 0;

    QueueWithOverflow<typename QueuePolicy::ItemType, 2048> ItemQueue;
};

// src: PDB 1.10.155 (base, the virtual function)
template <class QueuePolicy>
class TempEffectProcessPolicy : public ProcessQueuePolicyBase<QueuePolicy>
{
public:
    virtual bool ProcessItemImpl(const typename QueuePolicy::ItemType& arItem,
                                 typename QueuePolicy::ItemType& arProcessed) const;
};
}

// src: PDB 1.10.155 (bases, members, the virtual functions, CleanNextItem); a private stand-in until include/ has it.
// The item type and the queue's size are reached through the policy (the names ItemType and QueueSizeC are ours: the
// PDB lists only the policy's QName)
template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy,
          template <class> class PostCleanupPolicy>
class CleanupQueue
    : public IGCQueue,
      public BSTSingletonSDM<CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>,
                             BSTSingletonSDMOpStaticBuffer>
{
public:
    typedef typename QueuePolicy::ItemType ItemType;

    virtual ~CleanupQueue();
    virtual bool PumpQueue();
    virtual const char* GetName() const;
    virtual bool HasItems() const;
    virtual unsigned int ItemCount() const;
    virtual unsigned int QueueSize() const;
    virtual void PostCleanup();

private:
    // ProcessNextItem (src: PDB 1.10.155), called through its placeholder: the shared map does not name this
    // instance
    bool FUN_140d32ec0();
    bool CleanNextItem();

public:
    QueueWithOverflow<typename QueuePolicy::ItemType, QueuePolicy::QueueSizeC> ItemQueue;
    CleanupPolicy<QueuePolicy> ItemCleanupPolicy;
    ProcessPolicy<QueuePolicy> ItemProcessPolicy;
    PostCleanupPolicy<QueuePolicy> ItemPostCleanupPolicy;
};

// CleanNextItem, the class template's member: pops one item, hands it to the cleanup policy, and the local releases it
template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy,
          template <class> class PostCleanupPolicy>
bool CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>::CleanNextItem()
{
    ItemType topItem;
    bool bresult = ItemQueue.Pop(topItem);
    if (bresult)
        ItemCleanupPolicy.CleanupItem(topItem);
    return bresult;
}

typedef CleanupQueue<TempEffectQueuePolicy, DoNothingCleanupPolicy, TempEffectProcessPolicy, DoNothingPostCleanupPolicy>
    TempEffectCleanupQueue;

// QInstancePtr's function-local static for this queue (src: PDB 1.10.155); the shared map does not name it
extern TempEffectCleanupQueue* DAT_145a73d48;

template <>
inline TempEffectCleanupQueue*& BSTSingletonSDMBase<BSTSDMTraits<TempEffectCleanupQueue, BSTSingletonSDMOpStaticBuffer<TempEffectCleanupQueue> > >::QInstancePtr()
{
    return DAT_145a73d48;
}

// Processes every waiting item, pops and releases every queued item, takes the queue out of the collection, then the
// members and bases go.
template <>
TempEffectCleanupQueue::~CleanupQueue()
{
    while (FUN_140d32ec0())
    {
    }

    while (CleanNextItem())
    {
    }

    if (IDDQueueCollection::QInitialized())
        IDDQueueCollection::QInstance().UnregisterQueue(*this);
}
}   // namespace f4m_140d2a4d0

// @f4 0x140d2abf0
namespace f4m_140d2abf0 {
// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

class BSCloneReserver : public NiRefObject
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct BSTObjectArenaHeapAlloc;

template <class T, class ALLOC, unsigned int PAGE_SIZE>
class BSTObjectArena
{
public:
    ~BSTObjectArena();
};

namespace BSTLocklessQueue
{
// src: PC_PDB_2019 (ObjMultiProdCons: the item slots come first)
template <class T, unsigned int SIZE, unsigned int FLAGS>
class ObjMultiProdCons
{
public:
    T Items[SIZE];
};
}

// src: PC_PDB_2019 (ItemQueue at +0, OverflowA at +0xe08)
template <class T, unsigned int SIZE>
class QueueWithOverflow
{
public:
    ~QueueWithOverflow();

    typedef BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowArena;
    OverflowArena& GetOverflowA() { return *(OverflowArena*)((char*)this + 0xe08); }

    BSTLocklessQueue::ObjMultiProdCons<T, SIZE, 0> ItemQueue;   // 00
};

// src: PC_PDB_2019 0x140d2abf0
template <class T, unsigned int SIZE>
QueueWithOverflow<T, SIZE>::~QueueWithOverflow()
{
    GetOverflowA().~OverflowArena();
}

template class QueueWithOverflow<NiPointer<BSCloneReserver>, 64>;
}   // namespace f4m_140d2abf0

// @f4 0x140d2aca0
namespace f4m_140d2aca0 {
// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

class BSTempEffect : public NiRefObject
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct BSTObjectArenaHeapAlloc;

template <class T, class ALLOC, unsigned int PAGE_SIZE>
class BSTObjectArena
{
public:
    ~BSTObjectArena();
};

namespace BSTLocklessQueue
{
// src: PC_PDB_2019 (ObjMultiProdCons: the item slots come first)
template <class T, unsigned int SIZE, unsigned int FLAGS>
class ObjMultiProdCons
{
public:
    T Items[SIZE];
};
}

// src: PC_PDB_2019 (ItemQueue at +0, OverflowA at +0x14408)
template <class T, unsigned int SIZE>
class QueueWithOverflow
{
public:
    ~QueueWithOverflow();

    typedef BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowArena;
    OverflowArena& GetOverflowA() { return *(OverflowArena*)((char*)this + 0x14408); }

    BSTLocklessQueue::ObjMultiProdCons<T, SIZE, 0> ItemQueue;   // 00
};

// src: PC_PDB_2019 0x140d2aca0
template <class T, unsigned int SIZE>
QueueWithOverflow<T, SIZE>::~QueueWithOverflow()
{
    GetOverflowA().~OverflowArena();
}

template class QueueWithOverflow<NiPointer<BSTempEffect>, 2048>;
}   // namespace f4m_140d2aca0

// @f4 0x140d2ad00
namespace f4m_140d2ad00 {
// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

class NiAVObject : public NiRefObject
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct BSTObjectArenaHeapAlloc;

template <class T, class ALLOC, unsigned int PAGE_SIZE>
class BSTObjectArena
{
public:
    ~BSTObjectArena();
};

namespace BSTLocklessQueue
{
// src: PC_PDB_2019 (ObjMultiProdCons: the item slots come first)
template <class T, unsigned int SIZE, unsigned int FLAGS>
class ObjMultiProdCons
{
public:
    T Items[SIZE];
};
}

// src: PC_PDB_2019 (ItemQueue at +0, OverflowA at +0xe08)
template <class T, unsigned int SIZE>
class QueueWithOverflow
{
public:
    ~QueueWithOverflow();

    typedef BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowArena;
    OverflowArena& GetOverflowA() { return *(OverflowArena*)((char*)this + 0xe08); }

    BSTLocklessQueue::ObjMultiProdCons<T, SIZE, 0> ItemQueue;   // 00
};

// src: PC_PDB_2019 0x140d2ad00
template <class T, unsigned int SIZE>
QueueWithOverflow<T, SIZE>::~QueueWithOverflow()
{
    GetOverflowA().~OverflowArena();
}

template class QueueWithOverflow<NiPointer<NiAVObject>, 64>;
}   // namespace f4m_140d2ad00
