// src/f4staging/f4blk_140360000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSNonReentrantSpinLock.h"
#include "BSTEventSink.h"

// @f4 0x14036a400
namespace f4m_14036a400 {
class BSFixedString
{
public:
  BSFixedString();
  ~BSFixedString();
  void* data;
};

namespace BGSCombinedCellGeometryDB {
  class Data;
  struct DBTraits {};
}

namespace BSResource {
  struct EntryBase;

  template <class D> class EntryDB;

  template <class D, class DB> struct EntryDBTraits {
    struct CArgs {
      struct Flags { uint8_t uiBits; };
      CArgs() : kFlags() {}
      Flags kFlags;
      BSFixedString strName;
    };
  };

  template <class T, class A> class Entry {
  public:
    typedef A ArgsType;
  };

  class EntryDBBaseUtil {
  public:
    enum TryFailAction { TFA_NONE, TFA_REQUEUE };
    static TryFailAction TryFailEntryAction(EntryBase* apEntry);
  };

  template <class T> class EntryQueue {
  public:
    void* pHead;
    void* pTail;
    uint32_t uiCount;
    void Push(T* apEntry);
  };

  template <class T, uint32_t N> class EntryBucketQueue {
  public:
    EntryQueue<T> Buckets[N];
    uint32_t uiStep;

    // Puts the entry in the bucket before the current step.
    void Push(T* apEntry) {
      const uint32_t& ruiPrev = uiStep + (N - 1);
      Buckets[ruiPrev & (N - 1)].Push(apEntry);
    }
  };

  template <class T, class DB> class RHandleType {
  public:
    typedef T EntryType;
    T* pEntry;
  };

  template <class H, int N> class Streamer {
  public:
    uint8_t unk000[0x780];
    typename H::EntryType* PopBestRequest(typename H::EntryType::ArgsType& arArgs);
  };

  template <class Traits> class EntryDBBase;
}

typedef BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> CCGDB;
typedef BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, CCGDB> CCGTraits;
typedef BSResource::Entry<BGSCombinedCellGeometryDB::Data*, CCGTraits::CArgs> CCGEntry;

namespace BSResource {
  template <> class EntryDBBase<CCGTraits> : public EntryDBBaseUtil, public BGSCombinedCellGeometryDB::DBTraits {
  public:
    uint8_t unk1;
    uint8_t unk2;
    uint8_t unk3;
    uint32_t unk4;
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
    Streamer<RHandleType<CCGEntry, CCGDB>, 2> EStreamer;
    EntryBucketQueue<CCGEntry, 128> ReleaseQueue;

  protected:
    void EmptyLoadQueue();
  };
}

// src: PC_PDB_2019 0x14036a400
void BSResource::EntryDBBase<CCGTraits>::EmptyLoadQueue() {
  CCGTraits::CArgs cargs;
  CCGEntry* pEntry;
  while ((pEntry = EStreamer.PopBestRequest(cargs)) != 0) {
    if (TryFailEntryAction((EntryBase*)pEntry) == TFA_REQUEUE)
      ReleaseQueue.Push(pEntry);
  }
}
}   // namespace f4m_14036a400

// @f4 0x14036a4b0
namespace f4m_14036a4b0 {
// Layouts: PC_PDB_2019 class facts (credit mathisto), names and offsets as the PDB gives them.

namespace BSStringPool { class Entry; }

// BSFixedString.h is layout only (members not declared yet, Q5 flag-only): private copy with ctor/dtor.
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;   // 0x0
};

template <class T>
class BSTAtomicValue {
public:
    T Value;   // 0x0
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = (T*)0) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { T* pObject = m_pObject; if (pObject) pObject->DecRefCount(); }
    T* m_pObject;   // 0x0
};

// IOTask: base of the load task; iRefCount at 0x30, virtual destructor in slot 0
class IOTask {
public:
    virtual ~IOTask();
    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount() {
        int iNewCount = _InterlockedDecrement((long*)&iRefCount);
        if (iNewCount == 0)
            delete this;
    }
    unsigned __int64 iKey;              // 0x08
    IOTask* pLeft;                      // 0x10
    IOTask* pRight;                     // 0x18
    IOTask** ppRoot;                    // 0x20
    unsigned __int64 uiParentAndBlack;  // 0x28
    int iRefCount;                      // 0x30 (volatile int in the PDB)
};

class QueuedFile : public IOTask {};
class BSQueuedResourceCollectionBase : public QueuedFile {};
template <class DB, unsigned int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {};

namespace BSResource {
    template <class Traits> class EntryDB;
    struct DAP;
    class Location;
}

enum ENUM_LOD_MULT {};

namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            ArgsType() : eLODFadeMult(), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false), bUseErrorMarker(true),
                bPerformProcess(true), bCreateFadeNode(false), bLoadTextures(true) {}
            ENUM_LOD_MULT eLODFadeMult;   // 0x0
            unsigned int uiLoadLevel;     // 0x4
            bool bPrepareAfterLoad : 1;   // 0x8
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
}

namespace BGSCombinedCellGeometryDB {
    class LoadTask;
    namespace ModelDB {
        struct DBTraits {
            struct StorageType;
            struct ArgsType : public BSModelDB::DBTraits::ArgsType {
                NiPointer<LoadTask> spOwner;   // 0x10
            };
        };
        class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2> {};
    }
    class LoadTask : public ModelDB::QueuedHandles {};
}

namespace BSResource {
    struct EntryBase {};

    template <class S, class C>
    class Entry : public EntryBase {};

    template <class E, class DB>
    class RHandleType;

    template <class Traits, class DB>
    struct EntryDBTraits {
        struct CArgs {
            typename Traits::ArgsType UserArgs;   // 0x00
            BSFixedString NameText;               // 0x18
        };
    };

    struct EntryDBBaseUtil {
        enum TryFailAction {};
        static TryFailAction TryFailEntryAction(EntryBase* pEntry);
        Location* pRootLocation;           // 0x0
        unsigned int ResourcePriorityBase; // 0x8
        bool bAllowDeadLoadSkipping;       // 0xc
    };

    template <class S, class C, class P, unsigned int N>
    struct EntryCacheTraits;

    template <class T>
    class REntryCache;

    template <class S, class C, class P, unsigned int N>
    class __declspec(align(128)) REntryCache<EntryCacheTraits<S, C, P, N> > {
    public:
        BSTAtomicValue<unsigned int> Ctrl;   // PDB: BSTAtomicValue<unsigned int volatile>   // 0x00
        Entry<S, C>** ppTable;                        // 0x08
        unsigned int TableSize;                       // 0x10
        unsigned int TombstoneCount;                  // 0x14
        unsigned int Active;                          // 0x18
        unsigned int MaxActive;                       // 0x1c
        unsigned int Misses;                          // 0x20
    };

    template <class H, unsigned int N>
    struct StreamerTraits;

    template <class E, class DB, unsigned int N>
    struct StreamerTraits<RHandleType<E, DB>, N> {
        struct __declspec(align(64)) StreamRequest {
            unsigned __int64 KeyHigh;        // 0x00
            unsigned __int64 KeyLow;         // 0x08
            StreamRequest* pLeft;            // 0x10
            StreamRequest* pRight;           // 0x18
            StreamRequest** ppRoot;          // 0x20
            unsigned __int64 ParentAndBlack; // 0x28
            StreamRequest** ppTableSlot;     // 0x30
            E* pEntry;                       // 0x38
        };
    };
}

namespace BSTLocklessQueue {
    template <class T, unsigned int N, unsigned int F>
    struct PtrMultiProdCons {
        T* QueueA[N];
        __declspec(align(128)) volatile unsigned int uiQueueStart;
        __declspec(align(128)) volatile unsigned int uiQueueFetched;
        __declspec(align(128)) volatile unsigned int uiQueueEnd;
        __declspec(align(128)) volatile unsigned int uiQueueAlloced;
    };

    template <class Q, class T, unsigned int N, unsigned int F>
    struct ObjQueueBase {
        T ObjectA[N];
        Q Queued;
        Q Free;
    };

    template <class T, unsigned int N, unsigned int F>
    struct ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, N * 2, F>, T, N, F> {};
}

namespace BSResource {
    template <class H, unsigned int N>
    class Streamer;

    template <class S, class C, class DB, unsigned int N>
    class Streamer<RHandleType<Entry<S, C>, DB>, N> {
    public:
        typedef typename StreamerTraits<RHandleType<Entry<S, C>, DB>, N>::StreamRequest StreamRequest;
        Entry<S, C>* PopBestRequest(C& rArgs);
        StreamRequest* pTableA[N * 2];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, N, 0> Queue;
        C CArgsA[N];
        BSNonReentrantSpinLock SchedProtect;
        StreamRequest RescheduleSearchRequest;
        BSTAtomicValue<unsigned int> IDGen;
        StreamRequest* pRoot;
        StreamRequest* pLowest;
        StreamRequest* pTombstone;
        unsigned int TableActive;
    };

    template <class E>
    class EntryQueue {
    public:
        void Push(E* pEntry);
        BSNonReentrantSpinLock Lock;   // 0x00
        E* pHead;                      // 0x08
        E** ppTail;                    // 0x10
    };

    template <class E, unsigned int N>
    class EntryBucketQueue {
    public:
        void Push(E* apEntry, unsigned int auiStepDelay) { auiStepDelay += uiStep; Buckets[auiStepDelay % N].Push(apEntry); }
        EntryQueue<E> Buckets[N];      // 0x00
        volatile unsigned int uiStep;  // 0x60
    };

    template <class Traits>
    struct EntryDBBase;

    template <>
    struct EntryDBBase<EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >
        : public EntryDBBaseUtil, public BGSCombinedCellGeometryDB::ModelDB::DBTraits {
        typedef EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs CArgs;
        typedef Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, CArgs> EntryType;
        REntryCache<EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, CArgs, DAP, 64> > ECache;
        Streamer<RHandleType<EntryType, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >, 4096> EStreamer;
        EntryBucketQueue<EntryType, 4> ReleaseQueue;
    protected:
        void EmptyLoadQueue();
    };

    // src: PC_PDB_2019 0x14036a4b0
    void EntryDBBase<EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >::EmptyLoadQueue()
    {
        CArgs cargs;
        EntryType* pEntry;
        while ((pEntry = EStreamer.PopBestRequest(cargs)) != 0) {
            if (EntryDBBaseUtil::TryFailEntryAction(pEntry) == 1)
                ReleaseQueue.Push(pEntry, 3);
        }
    }
}
}   // namespace f4m_14036a4b0

// @f4 0x14036aba0
namespace f4m_14036aba0 {
namespace BSBTreeFile {
template <class Key, class Entry, unsigned PageSize> struct PGFSEDL;

template <class Pager, class PageFormat, unsigned MaxDepth> class BPTree {
public:
    struct Cursor {
        struct PageHandle {
            PageHandle() : page(0), id(0) {}
            void* page;
            uintptr_t id;
        };
        PageHandle path[MaxDepth];
        uint32_t indices[MaxDepth];
        uint32_t depth;

        Cursor() : depth(0) { memset(indices, 0, sizeof(indices)); }
        ~Cursor() {
            if (depth) {
                unsigned level = depth - 1;
                do {
                    path[level].id = 0;
                    indices[level] = 0;
                } while (level--);
                depth = 0;
            }
        }
    };
};
}

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey;
class CDX {
    class Pager;
    typedef BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096> PageFormat;
    typedef BSBTreeFile::BPTree<Pager, PageFormat, 3>::Cursor Cursor;
public:
    bool GetHasDataForCell(const CDXInfoKey& key, Cursor& cursor);
    bool GetHasDataForCell(const CDXInfoKey& key);
};

// src: PC_PDB_2019 0x14036aba0
bool CDX::GetHasDataForCell(const CDXInfoKey& key) {
    Cursor cursor;
    return GetHasDataForCell(key, cursor);
}
}
}   // namespace f4m_14036aba0

// @f4 0x14036ac00
namespace f4m_14036ac00 {
// Source: disassembly of 0x14036ac00 + PDB class layout (CDX, CDXInfoKey, BPTree<...,3>, Cursor, PageEntry, PagePtr, PGFSEDL LeafNode, MemoryPager, CDX::Pager) + PDB function facts 0x14036ac00 (params aCellKey/aCursor) + map callee names

namespace BSResource { namespace Archive2 { struct ClearRegistryEvent; } }

// src: PC_PDB_2019 BSTSDMTraits / BSTSingletonSDMOpStaticBuffer / BSTSingletonSDMBase / BSTSingletonSDM (empty, size 1)
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Op> struct BSTSDMTraits {};
template <class Traits> struct BSTSingletonSDMBase;
template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : BSTSDMTraits<T, Op>, Op {};
template <class T, template <class> class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > > {};

// BSReadWriteLock.h layout plus the members this function calls (Q5 debt: flag-only).
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;   // 0x4
};

// src: map decorated names (struct BSAutoReadLock); members src: reasoned from the disassembly (lock on entry, null-checked unlock on exit)
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }   // apLock: src: reasoned (parameter name)
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;   // src: reasoned (the lock the destructor releases)
};

// Layouts below: PC_PDB_2019 class layouts (bgscombinedcellgeometrydb.cpp, bstbtreefile.h)
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    // src: reasoned (member-wise copy, as the matched sibling 0x140369600 writes it); Q14: a user copy-assign leaves out the unused LowBits copy, as the game does
    CDXInfoKey& operator=(const CDXInfoKey& arKey)
    {
        HighBits = arKey.HighBits;
        LowBits = arKey.LowBits;
        return *this;
    }

    uint64_t HighBits;   // 0x00
    uint64_t LowBits;    // 0x08
};
}

namespace BSBTreeFile {
class MemoryPager {
public:
    uint32_t uiPageSize;   // 0x00
};

template <class Key, unsigned int PageSize>
struct PageBasics {
    struct InteriorNode;
};

template <class Key, class Value, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    struct LeafNode {
        Value EntryA[PageSize / 16 - 2];   // 0x000 (4064 bytes)
    };

    // copies out the entry at auiPos when the leaf holds it; the count is the page's last word, top bit = leaf
    // GetAt, apNode, auiPos, arEntry, bResult: src: reasoned (names)
    static bool GetAt(const LeafNode* apNode, unsigned int auiPos, Value& arEntry)  // src: reasoned (bounded leaf read, same shape as the matched sibling trees)
    {
        bool bResult = auiPos < (((const unsigned int*)apNode)[PageSize / 4 - 1] & 0x7FFFFFFF);
        if (bResult)
            arEntry = apNode->EntryA[auiPos];
        return bResult;
    }
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree : public Policy {
public:
    class PagePtr {
    public:
        union {
            typename Policy::InteriorNode* pIN;
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;          // 0x00
            uint64_t uiPageIndex;   // 0x08
        };

        PageEntry PageA[Depth];     // 0x00
        uint32_t uiPosA[Depth];     // 0x30
        uint32_t uiDepth;           // 0x3c
    };

    bool CursorGoto(Cursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey) const;   // map name 0x1403694a0; arCursor/arKey: src: reasoned (parameter names)

    // src: map name BPTree::CursorGetAt (on the sibling BPTree instances, same signature shape); body, parameter and local names src: reasoned (as the matched sibling 0x141cea1b0)
    bool CursorGetAt(const Cursor& arCursor, BGSCombinedCellGeometryDB::CDXInfoKey& arEntry) const
    {
        if (arCursor.uiDepth == uiDepth) {
            unsigned int uiLevel = uiDepth - 1;
            const typename Policy::LeafNode* pLeaf = arCursor.PageA[uiLevel].pPage.pLN;
            unsigned int uiPos = arCursor.uiPosA[uiLevel];
            if (Policy::GetAt(pLeaf, uiPos, arEntry))
                return true;
        }
        return false;
    }

    Pager* pFPol;                 // 0x00
    PagePtr pRoot;                // 0x08
    uint64_t uiRootPageIndex;     // 0x10
    uint32_t uiActive;            // 0x18
    uint32_t uiDepth;             // 0x1c
};
}

namespace BGSCombinedCellGeometryDB {
class CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>, public BSTSingletonSDM<CDX, BSTSingletonSDMOpStaticBuffer> {
public:
    class Pager : public BSBTreeFile::MemoryPager {
    };

    typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tree;   // src: reasoned (alias for the PDB type of Tr)

    bool GetHasDataForCell(const CDXInfoKey& aCellKey, Tree::Cursor& aCursor);

    BSReadWriteLock RWLock;     // 0x0c
    Pager Pg;                   // 0x14
    Tree Tr;                    // 0x18
};

// src: PC_PDB_2019 0x14036ac00
bool CDX::GetHasDataForCell(const CDXInfoKey& aCellKey, Tree::Cursor& aCursor)
{
    BSAutoReadLock Lock(&RWLock);   // src: reasoned (local name)
    Tr.CursorGoto(aCursor, aCellKey);
    CDXInfoKey kEntry;   // src: reasoned (local name)
    // src: reasoned (same cell: key bits above the low 7 match)
    return Tr.CursorGetAt(aCursor, kEntry) && ((aCellKey.HighBits ^ kEntry.HighBits) & ~(uint64_t)0x7F) == 0;
}
}
}   // namespace f4m_14036ac00
