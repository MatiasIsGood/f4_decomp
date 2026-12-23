// src/f4staging/f4blk_140190000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1401961c0
namespace f4m_1401961c0 {
class BSFixedString
{
public:
    BSFixedString(BSFixedString&& amOther);
    ~BSFixedString();

    struct BSStringPoolEntry* pData;
};

class NiNode;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace BSModelDB
{
    struct DBTraits;
}

namespace BSResource
{
    // Common base of the entries a resource database hands out. // src: PC_PDB_2019
    struct EntryBase
    {
    };

    // Helpers shared by every resource database. // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    // Per-database traits; CArgs carries the request arguments into the entry. // src: PC_PDB_2019
    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // One loaded resource of type T. // src: PC_PDB_2019
    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    // A locked queue of entries. // src: PC_PDB_2019
    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        // Field names reasoned: a lock word, then the head and the tail link of the list.
        uint32_t uiLock;
        T_Entry* pHead;
        T_Entry** ppTail;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    // src: PC_PDB_2019 (EntryBucketQueue<T,N>::Push)
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            unsigned __int64 uiBucket = auiOffset + uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    template <class T_Entry, class T_EntryDB>
    class RHandleType;

    typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

    // State shared by the databases of one entry type. // src: PC_PDB_2019
    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // An entry whose last handle went away waits a full turn of the release queue.
        void Release(ModelEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 511);
            }
        }

        uint8_t pad0[0x88600];
        EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    // A resource database. // src: PC_PDB_2019
    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        typedef RHandleType<ModelEntry, EntryDB> HandleType;

        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<BSModelDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return DAT_1458cd0a0;
    }

    // Handle that keeps an entry of a resource database alive. // src: PC_PDB_2019
    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType(RHandleType&& amOther) : pEntry(amOther.pEntry) { amOther.pEntry = 0; }
        ~RHandleType()
        {
            Release(pEntry);
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };
}

// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { if (uiUsingInternalBuffer) return &pBuffer; return pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& amItem);
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: RTTI (QueuedFile, IEntryDB::PostFlushNotify bases)
class BSQueuedResourceCollectionBase
{
public:
    uint8_t pad0[0x78];
    uint32_t uiBusyCount;   // name reasoned
    uint8_t pad7C[0xC];
};

// src: PC_PDB_2019 (layout: HandlesA 0x88, BusyList 0xC8 for N=2, 0xB0 for N=1)
template <class T_EntryDB, unsigned int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    typedef typename T_EntryDB::HandleType HandleType;

    struct HandleEntry
    {
        HandleEntry(HandleType&& amHandle, BSFixedString&& amName)
            : Handle(static_cast<HandleType&&>(amHandle)), Name(static_cast<BSFixedString&&>(amName)), uiNextBusy((unsigned int)-1)
        {
        }

        HandleType Handle;
        BSFixedString Name;
        unsigned int uiNextBusy;
    };

    void Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName);

    BSTSmallArray<HandleEntry, N> HandlesA;
    unsigned int BusyList;
};

// src: PC_PDB_2019 0x1401961c0
template <class T_EntryDB, unsigned int N>
void BSQueuedResourceCollection<T_EntryDB, N>::Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (amHandle.pEntry)
    {
        unsigned int uiIndex = HandlesA.Add(HandleEntry(static_cast<HandleType&&>(amHandle), static_cast<BSFixedString&&>(amName)));
        if (abBusy)
        {
            ++uiBusyCount;
            HandlesA[uiIndex].uiNextBusy = BusyList;
            BusyList = uiIndex;
        }
    }
}

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2> ModelCollection;
template void ModelCollection::Add(ModelCollection::HandleType&&, bool, BSFixedString&&);
}   // namespace f4m_1401961c0

// @f4 0x140196e80
namespace f4m_140196e80 {
class BSFixedString {
public:
    void* pData;
    BSFixedString();
    ~BSFixedString();
};

class NiNode;
template <class T> class NiPointer {
public:
    T* m_pObject;
};
namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            uint32_t uiUnk00;
            uint32_t uiUnk04;
            uint8_t bUnk0 : 1;
            uint8_t bUnk1 : 1;
            uint8_t bUnk2 : 1;
            uint8_t bUnk3 : 1;
            uint8_t bUnk4 : 1;
            uint8_t bUnk5 : 1;
            ArgsType() : uiUnk00(0), uiUnk04(0) {
                bUnk0 = 1;
                bUnk1 = 0;
                bUnk2 = 1;
                bUnk3 = 1;
                bUnk4 = 0;
                bUnk5 = 1;
            }
        };
    };
}

namespace BSResource {
    struct EntryBase {};
    class IEntryDB;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {
            typename D::ArgsType kArgs;
            BSFixedString strName;
        };
    };

    template <class T, class A> class Entry : public EntryBase {};

    struct EntryDBBaseUtil {
        enum TryFailAction { TFA_FAIL = 0, TFA_REQUEUE = 1 };
        static TryFailAction ForceWaitAction(EntryBase* apEntry, IEntryDB& arIEntryDB);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> aQueues[N];
        uint32_t uiQueueIndex;
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
    };

    template <class H, uint32_t N> class Streamer;

    template <class Traits> class EntryDBBase;
}

typedef BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> > ModelTraits;
typedef BSResource::Entry<NiPointer<NiNode>, ModelTraits::CArgs> ModelEntry;

namespace BSResource {
    template <> class Streamer<RHandleType<ModelEntry, EntryDB<BSModelDB::DBTraits> >, 4096> {
    public:
        uint8_t unk000[0x88500];
        ModelEntry* PopMatchingEntry(const ModelEntry* apEntry, ModelTraits::CArgs& arArgs);
    };

    template <> class EntryDBBase<ModelTraits> : public EntryDBBaseUtil {
    public:
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint8_t ECache[0x80];
        Streamer<RHandleType<ModelEntry, EntryDB<BSModelDB::DBTraits> >, 4096> EStreamer;
        EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
    protected:
        void ForceLoadEntry(ModelEntry* apEntry, IEntryDB& arIEntryDB);
    private:
        bool LoadEntryFromQueue(ModelEntry* apEntry, const ModelTraits::CArgs& arArgs, bool abFlag);
    };
}

// src: PC_PDB_2019 0x140196e80
void BSResource::EntryDBBase<ModelTraits>::ForceLoadEntry(ModelEntry* apEntry, IEntryDB& arIEntryDB) {
    ModelTraits::CArgs cargs;
    if (EStreamer.PopMatchingEntry(apEntry, cargs)) {
        LoadEntryFromQueue(apEntry, cargs, false);
    } else if (ForceWaitAction(apEntry, arIEntryDB) == TFA_REQUEUE) {
        // The ring slot before the current one; kept as add/and like the shipped code.
        const uint64_t& ruiPrev = ReleaseQueue.uiQueueIndex + 511;
        ReleaseQueue.aQueues[ruiPrev & 511].Push(apEntry);
    }
}
}   // namespace f4m_140196e80
