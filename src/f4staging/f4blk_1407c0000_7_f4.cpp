// src/f4staging/f4blk_1407c0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1407c7720
namespace f4m_1407c7720 {
class TES;
class TESWorldSpace;
class TESObjectCELL;


extern TES* DAT_145aa4288;

extern TESWorldSpace* FUN_1400f7a80(const TES* self);
extern TESObjectCELL* FUN_140066950(const TESWorldSpace* self, unsigned int auiKey);
extern void FUN_141b10d00(BSTArrayBase* self);
extern void FUN_141b10fc0(BSTArrayBase* self);
extern bool FUN_141b10d50(BSTArrayBase* self, BSTArrayAllocatorFunctor<class BSScrapArrayAllocator>& arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};
extern void FUN_141b114b0(BSScrapArrayAllocator* self);

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1407c7720Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
static __forceinline void Swap(T& a, T& b);

template <class T>
class BSScrapArray {
public:
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    BSScrapArray() {
        allocator.allocator = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
    }
    ~BSScrapArray() {
        if (allocator.data) {
            FUN_141b114b0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

template <class T>
static __forceinline void Swap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

static __forceinline TESObjectCELL* GetCell(const TESWorldSpace* ws, int x, int y)
{
    return FUN_140066950(ws, ((unsigned int)x << 16) | (y & 0xffff));
}

// Cell grid coordinate, low word of the cell key first.
struct CellCoord {
    int y;
    int x;
};

class BGSTerrainNode {
public:
    void* pManager;
    void* handles[5];
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;

    void BuildCellCache(BSScrapArray<TESObjectCELL*>& arCellCache) const;
};

// src: PC_PDB_2019 0x1407c7720
void BGSTerrainNode::BuildCellCache(BSScrapArray<TESObjectCELL*>& arCellCache) const
{
    unsigned int level = (uiNodeState >> 21) & 0x3fc;
    TESWorldSpace* worldSpace = FUN_1400f7a80(DAT_145aa4288);
    short baseY = sBaseCellY;
    short baseX = sBaseCellX;
    BSScrapArray<TESObjectCELL*> cellCache;
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&cellCache.allocator);
        FUN_141b10d50(&cellCache.base, functor, 16, 8);
    }
    unsigned int count = cellCache.allocator.capacity;
    for (unsigned int i = 0; i < count; ++i) {
        const div_t& d = div((int)i, (int)level);
        CellCoord coord;
        coord.x = baseX + d.quot;
        coord.y = baseY + d.rem;
        TESObjectCELL* cell = GetCell(worldSpace, coord.x, coord.y);
        unsigned int cap = cellCache.allocator.capacity;
        BSTArrayBase* base = &cellCache.base;
        Unknown1407c7720Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &cellCache.allocator;
        unsigned int index = base->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), cap, 8);
        functor.vtable = DAT_142c496c8;
        new (static_cast<TESObjectCELL**>(cellCache.allocator.data) + index) TESObjectCELL*(cell);
    }
    Swap(cellCache.base.size, arCellCache.base.size);
    Swap(cellCache.allocator.allocator, arCellCache.allocator.allocator);
    Swap(cellCache.allocator.data, arCellCache.allocator.data);
    Swap(cellCache.allocator.capacity, arCellCache.allocator.capacity);
}
}   // namespace f4m_1407c7720

// @f4 0x1407c7bd0
namespace f4m_1407c7bd0 {
class BGSDistantObjectBlock;


namespace BGSBtoDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
        void* pVTable;
        uint32_t uiCtrl;
        volatile long iRefCount;
    };

    // src: RTTI (a base of EntryDBBase)
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        T_Entry* pHead;
        T_Entry* pTail;
        uint64_t uiCount;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            // Q14: the offset is copied, then the current bucket added, as the game's out-of-line Push does.
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs> TexEntry;

    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // Entries whose last handle went away wait one full turn of the release queue.
        void Release(TexEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 127);
            }
        }

        uint8_t pad0[0x14600];
        EntryBucketQueue<TexEntry, 128> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

extern BSResource::EntryDB<BGSBtoDB::DBTraits>* DAT_145a077c8;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return DAT_145a077c8;
    }

    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}

        explicit RHandleType(T_Entry* apEntry)
        {
            if (apEntry)
            {
                _InterlockedIncrement(&apEntry->iRefCount);
            }
            pEntry = apEntry;
        }

        ~RHandleType()
        {
            Release(pEntry);
        }

        void Swap(RHandleType& arOther)
        {
            if (arOther.pEntry != pEntry)
            {
                T_Entry* pPrevious = pEntry;
                pEntry = arOther.pEntry;
                arOther.pEntry = pPrevious;
            }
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

    template <class T_Entry, class T_EntryDB>
    void Replicate(RHandleType<T_Entry, T_EntryDB>& arDest, const RHandleType<T_Entry, T_EntryDB>& arSource);

    typedef RHandleType<TexEntry, EntryDB<BGSBtoDB::DBTraits> > TexHandle;

    // Gives arDest its own reference to arSource's entry; the handle it held before is released.
    // src: PC_PDB_2019 0x1407c7bd0
    template <>
    void Replicate<TexEntry, EntryDB<BGSBtoDB::DBTraits> >(TexHandle& arDest, const TexHandle& arSource)
    {
        arDest.Swap(arSource.pEntry ? TexHandle(arSource.pEntry) : TexHandle());
    }
}
}   // namespace f4m_1407c7bd0

// @f4 0x1407c7cc0
namespace f4m_1407c7cc0 {
class BGSTerrainChunk;


namespace BGSBtrDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
        void* pVTable;
        uint32_t uiCtrl;
        volatile long iRefCount;
    };

    // src: RTTI (a base of EntryDBBase)
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        T_Entry* pHead;
        T_Entry* pTail;
        uint64_t uiCount;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            // Q14: the offset is copied, then the current bucket added, as the game's out-of-line Push does.
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs> TexEntry;

    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // Entries whose last handle went away wait one full turn of the release queue.
        void Release(TexEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 127);
            }
        }

        uint8_t pad0[0x13600];
        EntryBucketQueue<TexEntry, 128> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

extern BSResource::EntryDB<BGSBtrDB::DBTraits>* DAT_145a40070;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return DAT_145a40070;
    }

    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}

        explicit RHandleType(T_Entry* apEntry)
        {
            if (apEntry)
            {
                _InterlockedIncrement(&apEntry->iRefCount);
            }
            pEntry = apEntry;
        }

        ~RHandleType()
        {
            Release(pEntry);
        }

        void Swap(RHandleType& arOther)
        {
            if (arOther.pEntry != pEntry)
            {
                T_Entry* pPrevious = pEntry;
                pEntry = arOther.pEntry;
                arOther.pEntry = pPrevious;
            }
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

    template <class T_Entry, class T_EntryDB>
    void Replicate(RHandleType<T_Entry, T_EntryDB>& arDest, const RHandleType<T_Entry, T_EntryDB>& arSource);

    typedef RHandleType<TexEntry, EntryDB<BGSBtrDB::DBTraits> > TexHandle;

    // Gives arDest its own reference to arSource's entry; the handle it held before is released.
    // src: PC_PDB_2019 0x1407c7cc0
    template <>
    void Replicate<TexEntry, EntryDB<BGSBtrDB::DBTraits> >(TexHandle& arDest, const TexHandle& arSource)
    {
        arDest.Swap(arSource.pEntry ? TexHandle(arSource.pEntry) : TexHandle());
    }
}
}   // namespace f4m_1407c7cc0
