// src/f4staging/f4blk_140300000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x140302000
namespace f4m_140302000 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

static inline void* HeapAllocate(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

class Collection_FUN_1427d04c0 {
public:
    Collection_FUN_1427d04c0();
    virtual ~Collection_FUN_1427d04c0();
    uint8_t unk08[0x1b8];
};

class BGSStaticCollection {
public:
    class RootFacade : public Collection_FUN_1427d04c0 {
    public:
        class HandleArray {
        public:
            HandleArray(uint32_t count);
            static void* operator new(size_t size) { return HeapAllocate(size); }
            uint32_t refCount;
            uint32_t unk04;
            void* unk08[3];
        };

        RootFacade(uint32_t count);
        virtual ~RootFacade() {}

        HandleArray* handles;
        void* unk1c8;
    };
};

BGSStaticCollection::RootFacade::RootFacade(uint32_t count)
{
    HandleArray* array = new HandleArray(count);
    handles = array;
    if (array)
        _InterlockedIncrement((long*)&array->refCount);
    unk1c8 = 0;
}
}   // namespace f4m_140302000

// @f4 0x1403023b0
namespace f4m_1403023b0 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The base of the scrap-heap page allocators: holds the heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;
};

// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A pointer that holds a reference to a Gamebryo object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    T* object;
};

// src: PC_PDB_2019 (class name)
class NiAVObject : public NiRefObject {
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
{
    front->~T();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<T*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}

// Frees every item and page.  src: PC_PDB_2019 0x1403023b0
template <>
BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace f4m_1403023b0

// @f4 0x1403028a0
namespace f4m_1403028a0 {
// The destructor of ConcreteFormFactory<BGSStaticCollection, 37>: clears the factory slot of form type 37 (0x25), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1403028a0 {
public:
    virtual ~FormFactoryBase_1403028a0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSStaticCollection;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1403028a0 {
public:
    void FUN_1403028a0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1403028a0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSStaticCollection, 37>::FUN_1403028a0();
}   // namespace f4m_1403028a0

// @f4 0x140302950
namespace f4m_140302950 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    ~hkLocalArray();

    T *m_localMemory;
    int m_initialCapacity;
};

class hkLocalFrame : public hkReferencedObject {};

// stand-in: body construction info (0x60 bytes); only the members with destructors are laid out
struct hknpBodyCinfo {
    char m_header[0x20];
    hkStringPtr m_name;
    char m_body[0x30];
    hkRefPtr<const hkLocalFrame> m_localFrame;
};

// src: PC_PDB_2019 0x140302950
template <class T> hkLocalArray<T>::~hkLocalArray() {
    if (wasReallocated() != true) {
        hkArray<T>::clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
}

template hkLocalArray<hknpBodyCinfo>::~hkLocalArray();
}   // namespace f4m_140302950

// @f4 0x140302c50
namespace f4m_140302c50 {
class NiNode;

template <class T>
class NiPointer;   // NiPointer.h (Gamebryo): the counted node pointer, at global scope

enum IO_TASK_PRIORITY;
enum BS_TASK_STATE;

// The resource system's entry database types this file needs (BSResource/EntryDB.h, BSResource/EntryQueue.h). Not in include/ yet.
namespace BSResource
{
    // One entry of the database: its state word (interlocked) and the link the queues thread it on.
    struct EntryBase
    {
        unsigned int unk00;
        unsigned int unk04;
        unsigned int unk08;
        unsigned int uiState;   // 0x0c: interlocked; ReleaseEntryAction decides on it
        unsigned char unk10[8];
        EntryBase* pNext;   // 0x18
    };

    template <class TDBTraits, class TEntryDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class TDBTraits>
    class EntryDB;

    template <class T, class TArgs>
    class Entry : public EntryBase
    {
    };

    // A locked list of entries on one queue: spin lock, then the intrusive chain's first and last link.
    template <class T>
    class EntryQueue
    {
    public:
        void Push(T* apEntry);   // EntryQueue<T>::Push, 0x14000e6f0

    private:
        unsigned int uiLock;   // 0x00
        T* pFirst;             // 0x08
        T* pLast;              // 0x10
    };

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);   // 0x141b6e100
    };

    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();   // 0x141b6d090
            virtual bool DoOnNotify() = 0;   // slot 1: BSQueuedResourceCollectionBase overrides it (0x141ca8a50)
            virtual void unresolved_vfunc_2() = 0;   // slot 2: the override at 0x141ca8b50 releases the owning task

        private:
            unsigned char unk68[0x10];   // the notifier's own state
        };
    };
}

// The model database's traits (BSModelDB/BSModelDB.h): its resource is a node model. Not in include/ yet.
namespace BSModelDB
{
    struct DBTraits
    {
        typedef NiPointer<NiNode> T;
    };
}

namespace BSResource
{
    // The model database: released entries wait in a ring of queues until the next flush.
    template <class TDBTraits>
    class EntryDB
    {
    public:
        typedef Entry<typename TDBTraits::T, typename EntryDBTraits<TDBTraits, EntryDB<TDBTraits> >::CArgs> TEntry;
        typedef EntryQueue<TEntry> TReleaseQueue;

        static const unsigned int kNumReleaseQueues = 512;

        unsigned char unk0000[0x88700];   // the entry database (IEntryDB, the entry cache, the streamer): not modelled
        TReleaseQueue releaseQueues[kNumReleaseQueues];   // 0x88700
        unsigned int uiReleaseQueue;   // 0x8b700: the queue the next flush takes
    };
}

// The queued file behind a resource request (QueuedFile.h: an IOTask with a parent) and the queued-resource collection
// that groups requests (BSQueuedResourceCollection.h). The task's own slots are not modelled here. Not in include/ yet.
class QueuedFile
{
public:
    virtual ~QueuedFile();   // 0x141ca7c70
    virtual void Finish();   // 0x141ca7ef0 (slot 3)
    virtual void Cancel(BS_TASK_STATE aeState, void* apResult);   // 0x141ca7f90 (slot 4)
    virtual void Requeue(IO_TASK_PRIORITY aePriority);   // 0x141ca7f00 (slot 7)

private:
    unsigned char unk08[0x58];   // IOTask and QueuedFile fields
};

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abArg);   // 0x141ca8880

protected:
    virtual bool DoOnNotify();   // 0x141ca8a50

private:
    unsigned int unk78;   // 0x78: zeroed by DoOnNotify
    unsigned int uiState;   // 0x7c: 5 when constructed
    bool b80;   // 0x80: true when constructed
    unsigned char unk81[7];
};

template <class TEntryDB>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
private:
    unsigned int unk88;   // 0x88: 0x80000000 when constructed
    unsigned char unk8C[0x34];
    unsigned int uiHandleCount;   // 0xc0: the handle array (BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48>>) starts here
    unsigned char unkC4[4];
};

namespace BSModelDB
{
    // The queued handles of a model request (BSModelDB/BSModelDB.h).
    class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<DBTraits> >
    {
    public:
        virtual ~QueuedHandles();   // 0x141c8e4a0
    };
}

namespace TESModelDB
{
    // The queued handles of a form's models (TESModelDB/TESModelDB.h): the model database's handles with the form requests.
    class TESQueuedHandles : public BSModelDB::QueuedHandles
    {
    public:
        TESQueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);   // 0x14007a160
        virtual ~TESQueuedHandles() {}

    private:
        int unkC8;   // 0xc8: -1 when constructed
    };
}

namespace
{
    // The queued models of a static collection (Shared/TESForms/Objects/BGSStaticCollection.cpp): the form's queued handles
    // plus the collection's own entry in the model database.
    class QueuedBGSStaticCollection : public TESModelDB::TESQueuedHandles
    {
    public:
        QueuedBGSStaticCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);   // 0x140301ea0
        virtual ~QueuedBGSStaticCollection();   // src: PC_PDB_2019 0x140302c50

    private:
        BSResource::EntryDB<BSModelDB::DBTraits>::TEntry* pEntry;   // 0xd0: the collection's model entry
    };
}

namespace
{
    typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;   // the model database (BSModelDB::DBTraits)
}

extern ModelDB* DAT_1458cd0a0;   // BSResource::EntryDB<BSModelDB::DBTraits>::pinstanceS (not named in the shared map)

QueuedBGSStaticCollection::~QueuedBGSStaticCollection()
{
    ModelDB::TEntry* pQueuedEntry = pEntry;
    if (pQueuedEntry)
    {
        ModelDB* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pQueuedEntry))
        {
            // The queue before the one the next flush takes, wrapping round the ring: (uiReleaseQueue + 512 - 1) & 511.
            // Q14: the mask is written in this form on purpose: as a plain `t & 511` the compiler folds the + 511 into a
            // decrement (`dec`, then `and`), where the game's code keeps `add 511`, then `and 511`.
            unsigned long long t = (unsigned int)(pDB->uiReleaseQueue + 0x1ff);
            const unsigned long long idx = t ^ (t & 0xfffffffffffffe00ull);
            pDB->releaseQueues[idx].Push(pQueuedEntry);
        }
    }
}
}   // namespace f4m_140302c50
