// src/f4staging/f4blk_140350000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "BSTSingletonImplicit.h"

// @f4 0x14035e120
namespace f4m_14035e120 {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_VERY_HIGH,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW,
    IO_TASK_PRIORITY_VERY_LOW
};

class IOTask {
public:
    virtual ~IOTask();

    uint32_t uiState;
    uint8_t pad0C[3];
    uint8_t ePriority;
    uint8_t pad10[0x20];
    volatile long iRefCount;
    uint8_t pad34[0xc];
};

class QueuedFile : public IOTask {
public:
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            DeleteThis();
    }
    void QueueMe();
    void DeleteThis() { delete this; }

    uint8_t pad40[0x20];
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject) : pObject(apObject) {
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace BSResource {
    struct ID {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };

    bool EnableSignalOnPrefetch(bool abEnable);
}

namespace BSStaticTriShapeDB {
    class IBatchRequestIter {
    public:
        virtual bool Unknown00();
    };

    class QueuedHandles : public QueuedFile {
    public:
        QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
        void BatchRequest(IBatchRequestIter& arIter, bool abQueue);

        uint8_t pad60[0x70];
    };
}

namespace BSBTreeFile {
    template <class Key, class Value, int PageSize>
    struct PGFSEDL {
        typedef Key KeyType;
    };

    template <class Pager, class Node, int Levels>
    class BPTree {
    public:
        struct Cursor {
            struct Level {
                uint64_t uiPage;
                void* pNode;
            };

            Cursor() {
                Stack[0].uiPage = 0;
                Stack[0].pNode = 0;
                Stack[1].uiPage = 0;
                Stack[1].pNode = 0;
                Stack[2].uiPage = 0;
                Stack[2].pNode = 0;
                uiDepth = 0;
                memset(Index, 0, sizeof(Index));
            }
            void Clear() {
                if (uiDepth) {
                    uint32_t i = uiDepth - 1;
                    do {
                        Stack[i].pNode = 0;
                        Index[i] = 0;
                    } while (i--);
                    uiDepth = 0;
                }
            }

            Level Stack[Levels];
            uint32_t Index[Levels];
            uint32_t uiDepth;
        };

        bool CursorGoto(Cursor& arCursor, const typename Node::KeyType& arKey) const;
    };
}

class BGSCombinedCellGeometryDB {
public:
    class LoadTask;

    class CDXInfoKey {
    public:
        enum ResourceType { };

        CDXInfoKey(const CDXInfoKey& arCell, const BSResource::ID& arID)
        {
            HighBits = (arCell.HighBits & ~(uint64_t)0x7f) | (uint64_t)ExtToType(arID.uiExt);
            LowBits = ((uint64_t)arID.uiDir << 32) | arID.uiFile;
        }

        static ResourceType ExtToType(uint32_t auiExt);

        uint64_t HighBits;
        uint64_t LowBits;
    };

    class CDX {
    public:
        class Pager {
        public:
            uint32_t uiUnk00;
        };

        typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tree;

        class PsgBatchIter : public BSStaticTriShapeDB::IBatchRequestIter {
        public:
            PsgBatchIter(Tree& arTree, Tree::Cursor& arCursor, const CDXInfoKey& arCellKey, const BSResource::ID& arID)
                : Begin(arCellKey, arID), Key(Begin), pTree(&arTree), pCursor(&arCursor), bPrevSignal(BSResource::EnableSignalOnPrefetch(true))
            {
                pTree->CursorGoto(*pCursor, Begin);
            }
            ~PsgBatchIter() { BSResource::EnableSignalOnPrefetch(bPrevSignal); }

            virtual bool Unknown00();

            CDXInfoKey Begin;
            CDXInfoKey Key;
            Tree* pTree;
            Tree::Cursor* pCursor;
            bool bPrevSignal;
        };

        bool BatchRequest(const CDXInfoKey& aCellKey, IO_TASK_PRIORITY aePriority, LoadTask* apLoadTask);
        bool GetHasDataForCell(const CDXInfoKey& arCellKey, Tree::Cursor& arCursor);

    private:
        void QueueTextures(Tree::Cursor& arCursor, const CDXInfoKey& arCellKey, uint32_t auiType, IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
        void QueueMaterials(Tree::Cursor& arCursor, const CDXInfoKey& arCellKey, IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
        void GetRefrKeys(Tree::Cursor& arCursor, const CDXInfoKey& arCellKey, LoadTask* apLoadTask);
        void QueueVisibility(Tree::Cursor& arCursor, const CDXInfoKey& arCellKey, LoadTask* apLoadTask);

    public:
        void* pSinkVTable;
        uint32_t uiSingletonPad;
        BSReadWriteLock RWLock;
        Pager Pg;
        Tree Tr;
    };

    class LoadTask : public QueuedFile {
    };
};

extern BSResource::ID DAT_145c0c3f8;

// src: PC_PDB_2019 0x14035e120
bool BGSCombinedCellGeometryDB::CDX::BatchRequest(const CDXInfoKey& aCellKey, IO_TASK_PRIORITY aePriority, LoadTask* apLoadTask)
{
    Tree::Cursor cursor;
    BSAutoReadLock lock(&RWLock);
    const bool bresult = GetHasDataForCell(aCellKey, cursor);
    if (bresult) {
        PsgBatchIter iter(Tr, cursor, aCellKey, DAT_145c0c3f8);
        void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(BSStaticTriShapeDB::QueuedHandles), 0, false);
        NiPointer<BSStaticTriShapeDB::QueuedHandles> spHandles(pMemory ? new (pMemory) BSStaticTriShapeDB::QueuedHandles(aePriority, apLoadTask) : 0);
        spHandles->BatchRequest(iter, true);
        spHandles->QueueMe();
        QueueTextures(cursor, aCellKey, 2, aePriority, apLoadTask);
        QueueMaterials(cursor, aCellKey, aePriority, apLoadTask);
        GetRefrKeys(cursor, aCellKey, apLoadTask);
        QueueVisibility(cursor, aCellKey, apLoadTask);
    }
    cursor.Clear();
    return bresult;
}
}   // namespace f4m_14035e120

// @f4 0x14035e370
namespace f4m_14035e370 {
enum IO_TASK_PRIORITY {};
class TESFile;
class TESObjectCELL;
class TESWorldSpace {
public:
  TESObjectCELL *GetCellFromKey(unsigned int auiKey) const;
};

// GetFile receives the cell directly through its TESForm base.
extern TESFile *FUN_140153690(const TESObjectCELL *self, int aiIndex); // TESForm::GetFile
extern bool FUN_140131f50(const TESFile *self);                        // TESFile::GetMaster

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

class QueuedFile {
public:
  virtual ~QueuedFile();
  void QueueMe();
  unsigned char schedulingData[0x28];
  volatile long iRefCount;
};

template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      _InterlockedIncrement(&m_pObject->iRefCount);
  }
  // Keep the acquired pointer across the reference count change.
  BSTSmartPointer(const BSTSmartPointer &arOther) : m_pObject(arOther.m_pObject) {
    T *pObject = m_pObject;
    if (pObject)
      _InterlockedIncrement(&pObject->iRefCount);
    m_pObject = pObject;
  }
  ~BSTSmartPointer() {
    if (m_pObject) {
      const long count = _InterlockedDecrement(&m_pObject->iRefCount);
      if (count == 0)
        delete m_pObject;
    }
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

namespace BSSystemFileStreamer {
void WaitInactive(unsigned int aWaitTimeMS);
}

namespace BSResource {
namespace Archive2 {
struct ClearRegistryEvent;
}
enum ErrorCode { kNone = 0, kNotExist = 1 };

struct FileID {
  unsigned int uiFile;
  unsigned int uiExt;
  FileID(unsigned int aFile, unsigned int aExt);
};

struct ID : public FileID {
  unsigned int uiDir;
  // The directory comes from the high half of the key after FileID construction.
  ID(unsigned int aFile, unsigned int aExt) : FileID(aFile, aExt) {}
};

struct EntryBase {};
struct EntryDBBaseUtil {
  static ErrorCode RequestUserCreateAction(EntryBase *apEntry);
  static bool ReleaseEntryAction(EntryBase *apEntry);
};
bool EnableSignalOnPrefetch(bool abEnable);

template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
  struct CArgs {};
};
template <class Payload, class Args> class Entry : public EntryBase {};

template <class T, class DB> class RHandleType {
public:
  explicit RHandleType(T *apEntry) : pEntry(apEntry) {}
  ~RHandleType() {
    if (pEntry) {
      DB &rDB = DB::QInstance();
      if (EntryDBBaseUtil::ReleaseEntryAction(pEntry))
        rDB.Push(pEntry, 127);
    }
  }
  T *pEntry;
};

} // namespace BSResource

namespace BSTextureDB {
struct TextureIDs {
  BSResource::FileID id;
};
} // namespace BSTextureDB

namespace BSStaticTriShapeDB {
class IBatchRequestIter {
public:
  virtual bool GetNext(BSResource::ID &arID) = 0;
};
class QueuedHandles : public QueuedFile {
public:
  void BatchRequest(IBatchRequestIter &aIter, bool abCreateSRV);
  unsigned char requestData[0xd0 - 0x38];
};
} // namespace BSStaticTriShapeDB
// The constructor receives the allocation first and returns the initialized object.
extern BSStaticTriShapeDB::QueuedHandles *FUN_141c82490(void *apMemory, IO_TASK_PRIORITY aePriority,
                                                        QueuedFile *apParent);

// DAT_145c0c3fc is the extension of the type zero resource ID at DAT_145c0c3f8.
extern BSResource::ID DAT_145c0c3f8;
extern unsigned int DAT_145efe564, DAT_145efe574, DAT_145e4fcbc, DAT_145c0c3fc, DAT_14671ed74;
extern int DAT_1436d9b50; // cells per side of the loaded grid

namespace BSBTreeFile {
template <class KEY, unsigned int PAGE_SIZE> struct PageBasics {
  enum { LEAF = 0x80000000, MAX_KEYS = (PAGE_SIZE - 4) / (sizeof(KEY) + 8) };
  struct InteriorNode {
    KEY Keys[MAX_KEYS];
    unsigned __int64 Children[MAX_KEYS + 1];
    unsigned char reserved[PAGE_SIZE - 4 - MAX_KEYS * (sizeof(KEY) + 8) - 8];
    unsigned uiCount;
  };
};

template <class T, class KEY, unsigned int PAGE_SIZE> struct PGFSEDL : PageBasics<KEY, PAGE_SIZE> {
  enum { MAX_ENTRIES = (PAGE_SIZE - 4) / sizeof(T) };
  typedef KEY Key;
  struct LeafNode {
    T Entries[MAX_ENTRIES];
    unsigned char pad[PAGE_SIZE - 4 - MAX_ENTRIES * sizeof(T)];
    unsigned int uiCount;
    unsigned int Count() const { return uiCount & 0x7fffffff; }
  };
};

template <class PAGER, class IMPL, unsigned int MAX_DEPTH> class BPTree : public IMPL {
public:
  typedef typename IMPL::InteriorNode InteriorNode;
  typedef typename IMPL::LeafNode LeafNode;
  typedef typename IMPL::Key Key;
  struct PagePtr {
    PagePtr() : pPage(0), uiIndex(0) {}
    void *pPage;
    unsigned __int64 uiIndex;
  };
  struct Cursor {
    Cursor() : uiDepth(0) { memset(Positions, 0, sizeof(Positions)); }
    PagePtr Pages[MAX_DEPTH];
    unsigned int Positions[MAX_DEPTH];
    unsigned int uiDepth;
  };

  static InteriorNode *AsInterior(void *apPage) {
    InteriorNode *pNode = static_cast<InteriorNode *>(apPage);
    return (pNode->uiCount & IMPL::LEAF) ? 0 : pNode;
  }

  bool CursorValid(const Cursor &arCursor) const {
    bool bValid = false;
    if (arCursor.uiDepth == uiDepth)
      bValid = arCursor.Positions[uiDepth - 1] <
               static_cast<LeafNode *>(arCursor.Pages[uiDepth - 1].pPage)->Count();
    return bValid;
  }
  const Key &CursorEntry(const Cursor &arCursor) const {
    return static_cast<LeafNode *>(arCursor.Pages[uiDepth - 1].pPage)
        ->Entries[arCursor.Positions[uiDepth - 1]];
  }
  void CursorClear(Cursor &arCursor) const {
    if (arCursor.uiDepth) {
      ReleasePages(arCursor, arCursor.uiDepth);
      arCursor.uiDepth = 0;
    }
  }
  void ReleasePages(Cursor &arCursor, unsigned int depth) const {
    if (depth) {
      unsigned int i = depth - 1;
      do {
        arCursor.Pages[i].uiIndex = 0;
        arCursor.Positions[i] = 0;
      } while (i--);
    }
  }

  PAGER *pFPol;
  void *pRoot;
  unsigned __int64 uiRootPageIndex;
  unsigned int uiActive;
  unsigned int uiDepth;
};
} // namespace BSBTreeFile

class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase();
  void *pScrapHeap;
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  void *Allocate(unsigned int auiSize) const;
};

namespace BGSCombinedCellGeometryDB {
class Data;
struct DBTraits {};
typedef BSResource::EntryDB<DBTraits> EntryDBType;
typedef BSResource::Entry<Data *, BSResource::EntryDBTraits<DBTraits, EntryDBType>::CArgs> CellEntry;
typedef BSResource::RHandleType<CellEntry, EntryDBType> CellHandle;

class CDXInfoKey {
public:
  CDXInfoKey(unsigned int aFormID, int aiCellX, int aiCellY, bool abExterior)
      : HighBits((((((static_cast<unsigned __int64>(aFormID) << 12) |
                     (static_cast<unsigned __int64>(aiCellX) & 0xfff))
                        << 12 |
                    (static_cast<unsigned __int64>(aiCellY) & 0xfff))
                   << 1) |
                  static_cast<unsigned __int64>(abExterior))
                 << 7),
        LowBits(0) {}
  explicit CDXInfoKey(unsigned __int64 aHighBits) : HighBits(aHighBits), LowBits(0) {}
  __forceinline CDXInfoKey(const CDXInfoKey &arCellKey, const BSResource::ID &arID)
      : HighBits((arCellKey.HighBits & ~static_cast<unsigned __int64>(0x7f)) | ExtToType(arID.uiExt)),
        LowBits((static_cast<unsigned __int64>(arID.uiDir) << 32) | arID.uiFile) {}

  static __forceinline int ExtToType(unsigned int auiExt) {
    int iType = 8;
    if (auiExt == BSTSingletonImplicit<BSTextureDB::TextureIDs>::QInstance().id.uiExt)
      iType = 3;
    else if (auiExt == DAT_145efe564)
      iType = 1;
    else if (auiExt == DAT_145efe574)
      iType = 2;
    else if (auiExt == DAT_145e4fcbc)
      iType = 5;
    else if (auiExt == DAT_145c0c3fc)
      iType = 0;
    else if (auiExt == DAT_14671ed74)
      iType = 7;
    return iType;
  }
  bool operator==(const CDXInfoKey &other) const {
    return (HighBits == other.HighBits) & (LowBits == other.LowBits);
  }
  bool operator>(const CDXInfoKey &other) const {
    return (HighBits > other.HighBits) | ((HighBits == other.HighBits) & (LowBits > other.LowBits));
  }
  bool operator<(const CDXInfoKey &other) const {
    return (HighBits < other.HighBits) | ((HighBits == other.HighBits) & (LowBits < other.LowBits));
  }
  bool SameCell(const CDXInfoKey &arOther) const {
    return ((HighBits ^ arOther.HighBits) & ~static_cast<unsigned __int64>(0x7f)) == 0;
  }

  unsigned __int64 HighBits;
  unsigned __int64 LowBits;
};

class LoadTask : public QueuedFile {
public:
  LoadTask(CellHandle &&arHandle, unsigned int aFormID, IO_TASK_PRIORITY aePriority);
  void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
  void operator delete(void *apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
  unsigned char taskData[0x140 - 0x38];
};

struct CellTask {
  CellTask(const CDXInfoKey &arKey, const BSTSmartPointer<LoadTask> &arTask)
      : Key(arKey.HighBits), spTask(arTask) {}
  CDXInfoKey Key;
  BSTSmartPointer<LoadTask> spTask;
};
} // namespace BGSCombinedCellGeometryDB

// The arena of cell tasks. The map names its out-of-line destructor only through this class name.
class ChunkQueue_140364c40 : public BSTObjectArenaScrapAlloc {
public:
  typedef BGSCombinedCellGeometryDB::CellTask T;
  struct Page {
    char cBuffer[sizeof(T) * 32];
    Page *pNext;
  };
  class iterator {
  public:
    iterator(char *apPos, Page *apPage) : pPos(apPos), pPage(apPage) {}
    bool operator!=(const iterator &arOther) const { return pPos != arOther.pPos; }
    T *operator->() const { return reinterpret_cast<T *>(pPos); }
    iterator &operator++() {
      pPos += sizeof(T);
      if (pPos >= pPage->cBuffer + sizeof(T) * 32) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = pPage->cBuffer;
      }
      return *this;
    }
    char *pPos;
    Page *pPage;
  };

  ChunkQueue_140364c40()
      : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
  ~ChunkQueue_140364c40();

  __forceinline void *AddUninitialized() {
    if (!pCurr || pCurrAddPos == pCurr->cBuffer + sizeof(T) * 32) {
      Page *pPage = pAvail;
      if (pPage)
        pAvail = pPage->pNext;
      else
        pPage = static_cast<Page *>(Allocate(sizeof(Page)));
      if (pPage) {
        pPage->pNext = 0;
        *ppTail = pPage;
        ppTail = &pPage->pNext;
        pCurr = pPage;
      } else {
        pPage = 0;
        pCurr = 0;
      }
      pCurrAddPos = reinterpret_cast<char *>(pCurr);
      if (!pCurrHeadPos)
        pCurrHeadPos = pCurrAddPos;
    }
    ++Size;
    char *pSlot = pCurrAddPos;
    pCurrAddPos += sizeof(T);
    return pSlot;
  }
  iterator end() const {
    char *pPos = pCurrAddPos;
    if (pCurr && pPos >= pCurr->cBuffer + sizeof(T) * 32 && pCurr->pNext)
      pPos = pCurr->pNext->cBuffer;
    return iterator(pPos, 0);
  }
  iterator begin() const {
    return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead);
  }

  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  char *pCurrAddPos;
  char *pCurrHeadPos;
  unsigned int Size;
};

namespace BSResource {
template <class T> class EntryQueue {
public:
  void *pHead;
  void *pTail;
  void *pLock;
};
extern void FUN_1400f0440(EntryQueue<BGSCombinedCellGeometryDB::CellEntry> *self,
                          BGSCombinedCellGeometryDB::CellEntry *apEntry);
template <class Traits> class EntryDB {
public:
  typedef Entry<BGSCombinedCellGeometryDB::Data *, typename EntryDBTraits<Traits, EntryDB>::CArgs> EntryType;
  struct Cache {
    unsigned char storage[0x800];
  };
  static EntryDB &QInstance();

  unsigned char baseData[0x180];
  Cache EntryCache;
  EntryQueue<EntryType> Buckets[128];
  volatile unsigned int uiStep;
  void Push(EntryType *apEntry, unsigned int auiStepDelay) {
    auiStepDelay += uiStep;
    auiStepDelay &= 127;
    FUN_1400f0440(&Buckets[auiStepDelay], apEntry);
  }
};
} // namespace BSResource

extern BGSCombinedCellGeometryDB::EntryDBType *DAT_1458e3f80; // the cell database singleton
extern BGSCombinedCellGeometryDB::CellEntry *
FUN_14035f430(BGSCombinedCellGeometryDB::EntryDBType::Cache *self, const BSResource::ID &arID,
              void (*arFunctor)(const BGSCombinedCellGeometryDB::CellEntry &)); // REntryCache::Acquire
extern void FUN_14036c060(const BGSCombinedCellGeometryDB::CellEntry &arEntry); // the Acquire functor

template <>
inline BGSCombinedCellGeometryDB::EntryDBType &BGSCombinedCellGeometryDB::EntryDBType::QInstance() {
  return *DAT_1458e3f80;
}
namespace BGSCombinedCellGeometryDB {
class CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
            public BSTSingletonSDM<CDX, BSTSingletonSDMOpStaticBuffer> {
public:
  class Pager {};
  class PsgBatchIter;
  typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tree;

  virtual ~CDX();
  void PreloadGrid(unsigned int aFormID, int aStartCellX, int aStartCellY, TESWorldSpace *apWorldSpace,
                   IO_TASK_PRIORITY aePriority);

private:
  void QueueMaterials(Tree::Cursor &aCursor, const CDXInfoKey &aCellKey, IO_TASK_PRIORITY aePriority,
                      QueuedFile *apParent);
  void QueueTextures(Tree::Cursor &aCursor, const CDXInfoKey &aCellKey, unsigned int aLoadLevel,
                     IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
  void QueueVisibility(Tree::Cursor &aCursor, const CDXInfoKey &aCellKey, LoadTask *apLoadTask);
  void GetRefrKeys(Tree::Cursor &aCursor, const CDXInfoKey &aCellKey, LoadTask *apTask);

public:
  bool HasCell(const CDXInfoKey &arCellKey);
  BSReadWriteLock RWLock;
  Pager Pg;
  Tree Tr;
};

typedef CDX::Tree Tree;
typedef Tree::InteriorNode InteriorNode;
typedef Tree::LeafNode LeafNode;

// Search takes the leaf first and writes the insertion position through its third argument.
// @f4-second-body 0x1403704a0
bool FUN_1403704a0(const LeafNode *leaf, const CDXInfoKey &key, unsigned &position) {
  unsigned count = leaf->uiCount & 0x7fffffff;
  unsigned lo = 0, hi = count;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (!(key > leaf->Entries[mid]))
      hi = mid;
    else
      lo = mid + 1;
  }
  position = hi;
  return hi < count && leaf->Entries[hi] == key;
}
// CursorGoto reads the tree through its first argument and updates the cursor in place.
// @f4-second-body 0x1403694a0
bool FUN_1403694a0(const Tree *tree, Tree::Cursor &arCursor, const CDXInfoKey &arKey) {
  unsigned depth = 0;
  bool found = false;
  if (arCursor.Pages[0].pPage != tree->pRoot) {
    arCursor.Pages[0].pPage = tree->pRoot;
    arCursor.Pages[0].uiIndex = tree->uiRootPageIndex;
  }

  do {
    unsigned level = depth;
    void *page = arCursor.Pages[level].pPage;
    InteriorNode *node = Tree::AsInterior(page);
    if (node) {
      unsigned begin = 0, end = node->uiCount;
      while (begin < end) {
        unsigned mid = (end + begin) >> 1;
        const CDXInfoKey &entry = node->Keys[mid];
        if (arKey == entry) {
          end = mid;
          break;
        }
        if (arKey < entry)
          end = mid;
        else
          begin = mid + 1;
      }
      arCursor.Positions[level] = end;
      ++depth;
      if (arCursor.Pages[depth].uiIndex != node->Children[end]) {
        arCursor.Pages[depth].pPage = reinterpret_cast<void *>(node->Children[end]);
        arCursor.Pages[depth].uiIndex = node->Children[end];
      }
    } else {
      found = FUN_1403704a0(static_cast<LeafNode *>(page), arKey, arCursor.Positions[level]);
      ++depth;
    }
  } while (depth < tree->uiDepth);
  arCursor.uiDepth = depth;
  return found;
}

__forceinline bool CDX::HasCell(const CDXInfoKey &arCellKey) {
  Tree::Cursor cursor;
  bool bFound;
  {
    BSAutoReadLock lock(RWLock);
    FUN_1403694a0(&Tr, cursor, arCellKey);
    bFound = Tr.CursorValid(cursor) && Tr.CursorEntry(cursor).SameCell(arCellKey);
  }
  Tr.CursorClear(cursor);
  return bFound;
}

class CDX::PsgBatchIter : public BSStaticTriShapeDB::IBatchRequestIter {
public:
  PsgBatchIter(Tree &arTree, Tree::Cursor &arCursor, const CDXInfoKey &arCellKey)
      : StartKey(arCellKey, DAT_145c0c3f8), CurrentKey(StartKey), pTree(&arTree), pCursor(&arCursor),
        bSignalOnPrefetch(BSResource::EnableSignalOnPrefetch(true)) {
    FUN_1403694a0(pTree, *pCursor, StartKey);
  }
  ~PsgBatchIter() { BSResource::EnableSignalOnPrefetch(bSignalOnPrefetch); }
  virtual bool GetNext(BSResource::ID &arID);

  CDXInfoKey StartKey;
  CDXInfoKey CurrentKey;
  Tree *pTree;
  Tree::Cursor *pCursor;
  bool bSignalOnPrefetch;
};

static __forceinline BSStaticTriShapeDB::QueuedHandles *
CreateQueuedHandles(IO_TASK_PRIORITY aePriority, const BSTSmartPointer<LoadTask> &arParent) {
  void *pMemory = MemoryManager::Instance().Allocate(sizeof(BSStaticTriShapeDB::QueuedHandles), 0, false);
  return pMemory ? FUN_141c82490(pMemory, aePriority, arParent) : 0;
}

// src: PC_PDB_2019 0x14035e370
void CDX::PreloadGrid(unsigned int aFormID, int aStartCellX, int aStartCellY, TESWorldSpace *apWorldSpace,
                      IO_TASK_PRIORITY aePriority) {
  ChunkQueue_140364c40 taskA;
  const int iEndCellX = aStartCellX + DAT_1436d9b50;
  for (int iCellX = aStartCellX; iCellX < iEndCellX; ++iCellX) {
    const int iEndCellY = aStartCellY + DAT_1436d9b50;
    for (int iCellY = aStartCellY; iCellY < iEndCellY; ++iCellY) {
      if (apWorldSpace) {
        TESObjectCELL *pCell =
            apWorldSpace->GetCellFromKey((static_cast<unsigned>(iCellX) << 16) | static_cast<unsigned short>(iCellY));
        if (pCell && FUN_140153690(pCell, -1) && !FUN_140131f50(FUN_140153690(pCell, -1)))
          continue;
      }
      CDXInfoKey cellKey(aFormID, iCellX, iCellY, apWorldSpace == 0);
      if (HasCell(cellKey)) {
        BSResource::ID id(static_cast<unsigned int>(cellKey.HighBits) & 0xffffff80, 0);
        id.uiDir = static_cast<unsigned int>(cellKey.HighBits >> 32);
        CellEntry *pEntry = FUN_14035f430(&EntryDBType::QInstance().EntryCache, id, FUN_14036c060);
        if (pEntry) {
          BSResource::ErrorCode eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pEntry);
          CellHandle h(pEntry);
          if (eResult == BSResource::kNotExist) {
            LoadTask *pTask = new LoadTask(static_cast<CellHandle &&>(h), aFormID, aePriority);
            new (taskA.AddUninitialized()) CellTask(cellKey, pTask);
          }
        }
      }
    }
  }
  if (taskA.Size) {
    BSAutoReadLock lock(RWLock);
    Tree::Cursor cursor;
    for (ChunkQueue_140364c40::iterator it = taskA.begin(), itEnd = taskA.end(); it != itEnd; ++it) {
      PsgBatchIter iter(Tr, cursor, it->Key);
      BSTSmartPointer<BSStaticTriShapeDB::QueuedHandles> spHandles(
          CreateQueuedHandles(aePriority, it->spTask));
      spHandles->BatchRequest(iter, true);
      spHandles->QueueMe();
    }
    for (ChunkQueue_140364c40::iterator it = taskA.begin(), itEnd = taskA.end(); it != itEnd; ++it)
      QueueMaterials(cursor, it->Key, aePriority, it->spTask);
    for (ChunkQueue_140364c40::iterator it = taskA.begin(), itEnd = taskA.end(); it != itEnd; ++it)
      QueueTextures(cursor, it->Key, 2, aePriority, it->spTask);
    for (ChunkQueue_140364c40::iterator it = taskA.begin(), itEnd = taskA.end(); it != itEnd; ++it)
      QueueVisibility(cursor, it->Key, it->spTask);
    for (ChunkQueue_140364c40::iterator it = taskA.begin(), itEnd = taskA.end(); it != itEnd; ++it) {
      GetRefrKeys(cursor, it->Key, it->spTask);
      it->spTask->QueueMe();
    }
    Tr.CursorClear(cursor);
    BSSystemFileStreamer::WaitInactive(30000);
  }
}
} // namespace BGSCombinedCellGeometryDB
}   // namespace f4m_14035e370
