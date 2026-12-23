// src/f4staging/f4blk_140070000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14007a0e0
namespace f4m_14007a0e0 {
enum IO_TASK_PRIORITY
{
};

// src: PC_PDB_2019 (QueuedFile, reduced: an IOTask, 0x60 bytes)
class QueuedFile
{
public:
    virtual ~QueuedFile();

    char unk08[0x60 - 0x08];
};

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::IEntryDB)
    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();
        };
    };

    template <class Traits>
    class EntryDB;
}

namespace BSModelDB
{
    struct DBTraits;
}

// src: PC_PDB_2019 (BSQueuedResourceCollectionBase, reduced)
class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);
    virtual ~BSQueuedResourceCollectionBase();

    char unk68[0x88 - 0x68];
};

// src: PC_PDB_2019 (BSTSmallArray allocator: inline storage for N handles, the top bit marks it local)
template <class T, unsigned int N>
struct BSTSmallArrayHeapAllocator
{
    BSTSmallArrayHeapAllocator() : uiCapacityAndLocal(0x80000000) {}

    unsigned int uiCapacityAndLocal;
    union
    {
        T* pHeap;
        char cLocal[N * sizeof(T)];
    };
};

// BSTArrayBase::BSTArrayBase (out of line; the shared header declares no constructor)
void FUN_141b10d00(BSTArrayBase* apArray);

// src: PC_PDB_2019 (BSTSmallArray<T,N>: inline storage for N elements, then the element count)
template <class T, unsigned int N>
struct BSTSmallArray : BSTSmallArrayHeapAllocator<T, N>
{
    BSTSmallArray() { FUN_141b10d00(&Base); }

    BSTArrayBase Base;
};

// src: PC_PDB_2019 (BSQueuedResourceCollection<T,N>, reduced)
template <class DB, unsigned int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    struct Handle
    {
        void* pEntry;
        void* pData;
        unsigned int uiID;
    };

    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : BSQueuedResourceCollectionBase(aePriority, apParent, true)
    {
    }
    virtual ~BSQueuedResourceCollection();

    BSTSmallArray<Handle, N> Handles;  // 88
};

// src: PC_PDB_2019 (TESModelDB::TESQueuedHandles)
class TESModelDB
{
public:
    class TESQueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>
    {
    public:
        TESQueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
            : BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>(aePriority, apParent), iIndex(-1)
        {
        }
        virtual ~TESQueuedHandles();

        int iIndex;  // c8
    };
};

namespace AnimationSystemUtils
{
    // src: PC_PDB_2019 (AnimationSystemUtils::TESModelAndAnimationHandles)
    class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles
    {
    public:
        typedef void function(void* apArg);

        TESModelAndAnimationHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
        virtual ~TESModelAndAnimationHandles();

        void* pArg;           // d0
        function* pCallback;  // d8
    };

    // src: PC_PDB_2019 0x14007a0e0
    TESModelAndAnimationHandles::TESModelAndAnimationHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : TESModelDB::TESQueuedHandles(aePriority, apParent), pArg(0), pCallback(0)
    {
    }
}
}   // namespace f4m_14007a0e0

// @f4 0x14007afa0
namespace f4m_14007afa0 {
class NiNode;
template <class T> class NiPointer { public: T* m_pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSModelDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSModelDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSModelDB::DBTraits> {
public:
    uint8_t unk00[0x88700];
    EntryBucketQueue<TargetEntry, 512> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458cd0a0;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk04;
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        return bLocal ? static_cast<void*>(aLocal) : pHeap;
    }
};
template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
    };
};
template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    void Clear(bool abDeallocate);
};
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x14007afa0
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<48> >::Clear(bool abDeallocate) {
    if (GetData()) {
        uint32_t uiCount = uiSize;
        TargetHE* pData = static_cast<TargetHE*>(GetData());
        for (uint32_t i = 0; i < uiCount; ++i) {
            pData[i].~TargetHE();
        }
        if (abDeallocate) {
            Deallocate();
        }
        uiSize = 0;
    }
}
}   // namespace f4m_14007afa0
