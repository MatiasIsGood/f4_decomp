// src/f4staging/f4blk_140350000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPointer.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSNonReentrantSpinLock.h"
#include <intrin.h>
#include <string.h>

// @f4 0x14035d830
namespace f4m_14035d830 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern void *AllocateDefaultAlignedBytes(size_t);
class TESWorldSpace;
enum IO_TASK_PRIORITY {};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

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
class QueuedFile {
public:
  virtual ~QueuedFile();
  uint64_t iKey;
  QueuedFile *pLeft, *pRight, **ppRoot;
  uint64_t uiParentAndBlack;
  volatile long iRefCount;
  void IncRefCount() { _InterlockedIncrement(&iRefCount); }
  void DecRefCount() {
    const long count = _InterlockedDecrement(&iRefCount);
    if (!count)
      delete this;
  }
  unsigned char taskState[0x60 - 0x34];
  void QueueMe();
};
class IOSystemTask {
public:
  virtual ~IOSystemTask();
  volatile long iRefCount;
  void IncRefCount() { _InterlockedIncrement(&iRefCount); }
  void DecRefCount() {
    const long count = _InterlockedDecrement(&iRefCount);
    if (!count)
      delete this;
  }
};
class IOManager {
public:
  unsigned GetThreadID() const;
  void InstallSystemTask(IOSystemTask *);
};
extern IOManager *DAT_145fff088;

namespace BSResource {
namespace Archive2 {
struct ClearRegistryEvent;
}
enum ErrorCode { kNotExist = 1, kUnsupported = 8 };
struct FileID {
  unsigned uiFile, uiExt;
  FileID(unsigned, unsigned);
};
struct ID : FileID {
  unsigned uiDir;
  ID(unsigned file, unsigned ext) : FileID(file, ext) {}
};
struct EntryBase;
struct EntryDBBaseUtil {
  static ErrorCode RequestUserCreateAction(EntryBase *);
  static bool ReleaseEntryAction(EntryBase *);
};
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
  struct CArgs {};
};
template <class Payload, class Args> class Entry;
template <class T, class DB> class RHandleType {
public:
  T *pEntry;
  RHandleType() : pEntry(0) {}
  ~RHandleType();
};
} // namespace BSResource
namespace BGSCombinedCellGeometryDB {
class Data;
struct DBTraits;
typedef BSResource::EntryDB<DBTraits> CellDB;
typedef BSResource::EntryDBTraits<DBTraits, CellDB>::CArgs CellArgs;
typedef BSResource::Entry<Data *, CellArgs> CellEntry;
typedef BSResource::RHandleType<CellEntry, CellDB> CellHandle;

class CDXInfoKey {
public:
  CDXInfoKey(unsigned int aFormID, int aiCellX, int aiCellY, bool abInterior)
      : HighBits((((((static_cast<unsigned __int64>(aFormID) << 12) |
                     (static_cast<unsigned __int64>(aiCellX) & 0xfff))
                        << 12 |
                    (static_cast<unsigned __int64>(aiCellY) & 0xfff))
                   << 1) |
                  static_cast<unsigned __int64>(abInterior))
                 << 7),
        LowBits(0) {}
  bool operator==(const CDXInfoKey &other) const {
    return (HighBits == other.HighBits) & (LowBits == other.LowBits);
  }
  bool operator>(const CDXInfoKey &other) const {
    return (HighBits > other.HighBits) | ((HighBits == other.HighBits) & (LowBits > other.LowBits));
  }
  bool operator<(const CDXInfoKey &other) const {
    return (HighBits < other.HighBits) | ((HighBits == other.HighBits) & (LowBits < other.LowBits));
  }
  unsigned __int64 HighBits;
  unsigned __int64 LowBits;
};

class LoadTask : public QueuedFile {
  unsigned char loadData[0x140 - 0x60];

public:
  void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
  LoadTask(CellHandle &&, unsigned, IO_TASK_PRIORITY);
};
class PreloadTask : public IOSystemTask {
  unsigned char requestStorage[0xe580 - 0x10];

public:
  void *operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
  PreloadTask();
  void AddRequest(const CDXInfoKey &, LoadTask *);
};
class CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
            public BSTSingletonSDM<CDX, BSTSingletonSDMOpStaticBuffer> {
public:
  class Pager {};
  typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tree;

  virtual ~CDX();
  bool BatchRequest(const CDXInfoKey &, IO_TASK_PRIORITY, LoadTask *);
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
  const uint64_t bits = arCellKey.HighBits;
  Tree::Cursor cursor;
  bool bFound;
  {
    BSAutoReadLock lock(RWLock);
    FUN_1403694a0(&Tr, cursor, arCellKey);
    bFound = Tr.CursorValid(cursor) && !((Tr.CursorEntry(cursor).HighBits ^ bits) & ~uint64_t(127));
  }
  Tr.CursorClear(cursor);
  return bFound;
}

struct EntryQueue {
  BSNonReentrantSpinLock Lock;
  CellEntry *pHead, **ppTail;
};
struct EntryBucketQueue {
  EntryQueue Buckets[128];
  volatile unsigned uiStep;
};
} // namespace BGSCombinedCellGeometryDB
namespace BSResource {
struct EntryBase {
  ID NameID;
  unsigned Ctrl;
};
template <class Payload, class Args> class Entry : public EntryBase {};
template <class Traits> class EntryDB {
public:
  unsigned char databaseState[0x180];
  unsigned char ECache[0x80];
  unsigned char EStreamer[0x780];
  BGSCombinedCellGeometryDB::EntryBucketQueue ReleaseQueue;
};
} // namespace BSResource
extern BGSCombinedCellGeometryDB::CDX *DAT_1458e3f88;
extern BGSCombinedCellGeometryDB::CellDB *DAT_1458e3f80;
// The system task acquires the new reference before releasing the previous task.
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
  T *operator->() const { return pPtr; }
  operator T *() const { return pPtr; }
  BSTSmartPointer &operator=(T *p) {
    if (p != pPtr) {
      T *old = pPtr;
      if (p)
        p->IncRefCount();
      pPtr = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
extern BSTSmartPointer<BGSCombinedCellGeometryDB::PreloadTask> DAT_1458e3f38;

namespace BGSCombinedCellGeometryDB {
extern void FUN_14036c060(const CellEntry &);
// The cache address and callback identify the cell entry specialization.
extern CellEntry *FUN_14035f430(void *, const BSResource::ID &, void (&)(const CellEntry &));
// The queue is one of the 128 release buckets for cell entries.
extern void FUN_1400f0440(EntryQueue *, CellEntry *);
} // namespace BGSCombinedCellGeometryDB
namespace BSResource {
template <class T, class DB> inline RHandleType<T, DB>::~RHandleType() {
  if (pEntry) {
    DB *db = DAT_1458e3f80;
    if (EntryDBBaseUtil::ReleaseEntryAction(pEntry)) {
      unsigned next = db->ReleaseQueue.uiStep + 127u;
      size_t i = static_cast<size_t>(next) & 127u;
      BGSCombinedCellGeometryDB::FUN_1400f0440(&db->ReleaseQueue.Buckets[i], pEntry);
    }
  }
}
} // namespace BSResource
namespace BGSCombinedCellGeometryDB {
// src: PC_PDB_2019 0x14035d830
BSResource::ErrorCode RequestPreload(unsigned aFormID, int aCellX, int aCellY, TESWorldSpace *apWorldSpace,
                                     NiPointer<QueuedFile> &aTask, IO_TASK_PRIORITY aePriority) {
  BSResource::ErrorCode result = BSResource::kNotExist;
  CDXInfoKey cellKey(aFormID, aCellX, aCellY, !apWorldSpace);
  const uint64_t cellID = cellKey.HighBits;
  if (DAT_1458e3f88->HasCell(cellKey)) {
    BSResource::ID id(unsigned(cellID) & ~127u, 0);
    id.uiDir = unsigned(cellID >> 32);
    CellHandle h;
    // A failed acquisition has its own status even when the cell exists.
    BSResource::ErrorCode status = BSResource::kUnsupported;
    CellEntry *entry = FUN_14035f430(DAT_1458e3f80->ECache, id, FUN_14036c060);
    if (entry) {
      status = BSResource::EntryDBBaseUtil::RequestUserCreateAction(entry);
      h.pEntry = entry;
    }
    result = status;
    if (status == BSResource::kNotExist) {
      NiPointer<LoadTask> task(new LoadTask(static_cast<CellHandle &&>(h), aFormID, aePriority));
      const unsigned thread = GetCurrentThreadId();
      if (DAT_145fff088->GetThreadID() != thread) {
        if (!DAT_1458e3f38) {
          DAT_1458e3f38 = new PreloadTask;
          DAT_145fff088->InstallSystemTask(DAT_1458e3f38);
        }
        DAT_1458e3f38->AddRequest(cellKey, task);
      } else {
        DAT_1458e3f88->BatchRequest(cellKey, aePriority, task);
        task->QueueMe();
      }
      aTask = task;
    }
  }
  return result;
}
} // namespace BGSCombinedCellGeometryDB
}   // namespace f4m_14035d830
