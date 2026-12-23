// src/f4staging/f4blk_141c80000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <string.h>
#include <intrin.h>
#include "BSReadWriteLock.h"
#include "MemoryManager.h"

// @f4 0x141c815d0
namespace f4m_141c815d0 {
struct BSTSmartPointerIntrusiveRefCount;

// Single-pointer intrusive smart pointer; only its layout is needed here.  src: PC_PDB_2019
template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSResource {
    // src: RTTI. Only the slot this unit calls is named; the rest keep their vtable index.
    class Stream {
    public:
        virtual ~Stream();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void VirtualFunction06();
        // Reads up to `bytes` bytes at `offset` into `buffer`; 0 on success.
        virtual int DoReadAt(void* buffer, uint64_t bytes, uint64_t offset, uint64_t& read) const;

        // Reads unless the stream is flagged unreadable; 0 on success.
        int ReadAt(void* buffer, uint64_t bytes, uint64_t offset, uint64_t& read) const
        {
            if (flags & 1) {
                return 1;
            }
            return DoReadAt(buffer, bytes, offset, read);
        }

        uint32_t totalSize;
        uint32_t flags;   // bit 0 set: the stream cannot be read
    };
}

// src: PC_PDB_2019
class MemoryManager {
public:
    // Temporary scrap-heap allocation released when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* pData;
    };
};

// Switches the thread's memory context; Restore puts the previous one back.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// Bytes per vertex: the low four bits of a vertex descriptor count dwords.
inline uint32_t GetVertexSize(uint64_t vertexDesc)
{
    return static_cast<uint32_t>((vertexDesc << 2) & 0x3c);
}

// src: PC_PDB_2019
namespace BSStaticTriShapeDB {
    struct CpuBuffer {
        unsigned char* pVertexData;
        unsigned short* pIndexData;
        CpuBuffer* pParent;
        const uint64_t uiVertexDesc;
        unsigned int RefCount;
    };

    CpuBuffer* CreateCpuBuffer(uint64_t vertexDesc, unsigned int vertexBytes, unsigned int indexBytes);

    struct DBTraits {
        struct ArgsType {
            uint64_t VertexDesc;
            unsigned int Offset;
            unsigned int VertexCount;
            unsigned int IndexCount;
            bool bCreateSRV;
        };

        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& aStream, const char*,
                           const ArgsType& aArgs, CpuBuffer*& aOutStorage);
    };
}

// src: PC_PDB_2019 0x141c815d0
void BSStaticTriShapeDB::DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& aStream,
                                          const char*, const ArgsType& aArgs, CpuBuffer*& aOutStorage)
{
    MemoryContextScope context(43);
    {
        unsigned int vertexBytes = GetVertexSize(aArgs.VertexDesc) * aArgs.VertexCount;
        unsigned int indexBytes = aArgs.IndexCount * 2;
        unsigned int totalBytes = vertexBytes + indexBytes;
        MemoryManager::AutoScrapBuffer b(totalBytes, 8);
        uint64_t read = 0;
        if (aStream.pPtr->ReadAt(b.pData, totalBytes, aArgs.Offset, read) == 0) {
            CpuBuffer* buffer = CreateCpuBuffer(aArgs.VertexDesc, vertexBytes, indexBytes);
            memcpy_s(buffer->pVertexData, vertexBytes, b.pData, vertexBytes);
            memcpy_s(buffer->pIndexData, indexBytes, static_cast<unsigned char*>(b.pData) + vertexBytes, indexBytes);
            aOutStorage = buffer;
        } else {
            aOutStorage = nullptr;
        }
    }
    context.Restore();
}
}   // namespace f4m_141c815d0

// @f4 0x141c81830
namespace f4m_141c81830 {
namespace BSResource
{
    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID
    {
        explicit ID(const char* path);
        uint32_t uiDir;
    };

    class StreamBase
    {
    public:
        virtual ~StreamBase();

        unsigned long DecRef()
        {
            long observed = flags;
            long previous, next;
            do {
                previous = observed;
                next = previous - 0x1000;
                observed = _InterlockedCompareExchange(&flags, next, previous);
            } while (observed != previous);
            return next & 0xfffff000;
        }

        uint32_t totalSize;
        volatile long flags;
    };

    class Stream : public StreamBase {};
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* previous = pPtr;
        if (previous && !previous->DecRef())
            delete previous;
    }

    T* pPtr;
};

namespace BSResource
{
    enum ErrorCode { kNone };
    class LocationTraverser;
    class Location
    {
    public:
        virtual ~Location();
        virtual ErrorCode UnknownVirtual08();
        virtual void UnknownVirtual10();
        virtual ErrorCode DoCreateStream(const char*, BSTSmartPointer<Stream>&, Location*&,
                                         bool, LocationTraverser*) = 0;
    };

    void GetLocationRoot(Location*&, bool);
}

// Inferred name for the scoped thread memory context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
private:
    uint32_t previous;
};

namespace BSStaticTriShapeDB
{
    void RegisterID(const BSResource::ID&, const BSTSmartPointer<BSResource::Stream>&);

    // src: PC_PDB_2019 0x141c81830
    void Register(const char* apNameText)
    {
        MemoryContextScope context(9);
        if (apNameText && *apNameText) {
            BSTSmartPointer<BSResource::Stream> spstream;
            BSResource::Location* plocation = 0;
            BSResource::GetLocationRoot(plocation, false);
            if (plocation->DoCreateStream(apNameText, spstream, plocation, false, 0) == BSResource::kNone)
                RegisterID(BSResource::ID(apNameText), spstream);
        }
    }
}
}   // namespace f4m_141c81830

// @f4 0x141c81950
namespace f4m_141c81950 {
namespace BSResource {
enum ErrorCode { Success = 0, NotExist = 1, Busy = 6, Unavailable = 8 };
struct FileID {
  unsigned uiFile, uiExt;
  FileID() : uiFile(0), uiExt(0) {}
  FileID(unsigned, unsigned);
};
struct ID : FileID {
  unsigned uiDir;
  ID() : uiDir(0) {}
  ID(unsigned directory, unsigned fileCode, unsigned extension)
      : FileID(fileCode, extension), uiDir(directory) {}
  uint64_t fileKey() const { return (static_cast<uint64_t>(uiExt) << 32) | uiFile; }
};
class Stream {
public:
  // The final release invokes the first virtual slot with the delete flag set.
  struct Dispatch {
    void (*destroy)(Stream *, unsigned);
  } *vtable;
  unsigned totalSize;
  volatile long flags;
  bool release() {
    long before, after, observed = flags;
    do {
      before = observed;
      after = before - 0x1000;
      observed = _InterlockedCompareExchange(&flags, after, before);
    } while (observed != before);
    return !(after & 0xfffff000);
  }
};
} // namespace BSResource
namespace BSStaticTriShapeDB {
struct ShapeID {
  unsigned dir, file;
};
struct CpuBuffer;
struct DBTraits {
  struct ArgsType {
    uint64_t vertexDesc;
    unsigned offset, vertexCount, indexCount;
    bool createSRV;
  };
};
namespace Index {
struct Entry {
  BSResource::ID NameID;
  unsigned BaseOffset;
  BSResource::Stream *Stream;
  uint64_t VertexDesc;
  unsigned VertexCount, IndexCount;
  Entry() : Stream(0) {}
  const Entry &operator=(const Entry &);
};
} // namespace Index
} // namespace BSStaticTriShapeDB
struct PageView {
  unsigned char payload[4088];
  unsigned pageState, countAndFlags;
  unsigned count() const { return countAndFlags & 0x7fffffff; }
  bool isLeaf() const { return (countAndFlags >> 31) != 0; }
};
struct BranchPage {
  BSResource::ID keys[204];
  PageView *children[205];
  unsigned pageState, countAndFlags;
};
struct LeafPage {
  BSStaticTriShapeDB::Index::Entry records[102];
};
struct Tree {
  void *header;
  PageView *root, *rootPage;
  unsigned state, depth;
  BSReadWriteLock lock;
};
struct ShapeIndex {
  char state[16];
  Tree tree;
};
extern ShapeIndex *DAT_145c0c418;

struct Cursor {
  struct Level {
    PageView *node;
    uint64_t page;
    Level() : node(0), page(0) {}
  };
  Level levels[3];
  unsigned positions[3], depth;
  Cursor() : depth(0) { memset(positions, 0, sizeof(positions)); }
};

struct Reader : Cursor {
  BSStaticTriShapeDB::Index::Entry entry;
  Tree &tree;
  Reader(Tree *&searchTree, PageView *&currentRoot) : tree(DAT_145c0c418->tree) {
    searchTree = &tree;
    currentRoot = levels[0].node;

    tree.lock.LockForRead();
  }
  ~Reader() {
    unsigned n = depth;
    if (n) {
      --n;
      do {
        levels[n].page = 0;
        positions[n] = 0;
      } while (n--);
    }
    tree.lock.UnlockRead();
    if (entry.Stream && entry.Stream->release())
      entry.Stream->vtable->destroy(entry.Stream, 1);
  }
};
struct ResourceEntry {
  BSResource::ID id;
  unsigned Ctrl;
  char links[16];
  BSStaticTriShapeDB::CpuBuffer *Data;
};
struct EntryQueue {
  uint64_t lock;
  ResourceEntry *head;
  ResourceEntry **tail;
};
// Push receives the address of a 24-byte queue followed by the entry pointer.
extern void FUN_140005140(EntryQueue *, ResourceEntry *);
struct EntryDB {
  char state[384];
  char cache[0x240700 - 384];
  struct ReleaseQueue {
    EntryQueue Buckets[512];
    volatile unsigned uiStep;
    void Push(ResourceEntry *entry, unsigned delay) {
      delay += uiStep;
      delay &= 511;
      FUN_140005140(&Buckets[delay], entry);
    }
  } releaseQueue;
};

extern EntryDB *DAT_1438ccfd8;
extern unsigned DAT_145c0c3fc;
extern void FUN_141c8b150(const ResourceEntry &);
// The leaf search takes the same page address that holds the type bit.
extern bool FUN_141c8cd40(const PageView *, const BSResource::ID &, unsigned &);
// Acquire takes the embedded cache address and a plain initialization callback.
extern ResourceEntry *FUN_141c845a0(void *, const BSResource::ID &,
                                    void (*)(const ResourceEntry &));
// The request and release calls use the same entry base at offset zero.
extern BSResource::ErrorCode FUN_141b6e170(ResourceEntry *);
// Demand returns a word-sized action tested against one.
extern int FUN_141b6e290(ResourceEntry *);
// Create receives the address of the single pointer in the stream handle.
extern void FUN_141c815d0(BSResource::Stream **, const char *,
                          const BSStaticTriShapeDB::DBTraits::ArgsType &,
                          BSStaticTriShapeDB::CpuBuffer *&);
extern void FUN_141b6dca0(ResourceEntry *);
extern BSStaticTriShapeDB::CpuBuffer *FUN_141c83c60(BSStaticTriShapeDB::CpuBuffer *);
extern bool FUN_141b6e100(ResourceEntry *);

struct Handle {
  ResourceEntry *entry;
  Handle() : entry(0) {}
  ~Handle() {
    if (entry) {
      EntryDB *db = DAT_1438ccfd8;
      if (FUN_141b6e100(entry))
        db->releaseQueue.Push(entry, 511);
    }
  }
};

static __forceinline BSResource::ErrorCode Request(Handle &handle, const BSResource::ID &id) {
  BSResource::ErrorCode status = BSResource::Unavailable;
  ResourceEntry *requested = FUN_141c845a0(DAT_1438ccfd8->cache, id, FUN_141c8b150);
  if (requested) {
    status = FUN_141b6e170(requested);
    handle.entry = requested;
  }
  return status;
}
namespace BSStaticTriShapeDB {

static __forceinline bool CursorGoto(const Tree &tree, Cursor &rdr, const BSResource::ID &id,
                                     PageView *currentRoot) {
  unsigned depth = 0;
  bool found = false;
  if (currentRoot != tree.root) {
    rdr.levels[0].node = tree.root;
    rdr.levels[0].page = uint64_t(tree.rootPage);
  }
  do {
    unsigned level = depth;
    const Cursor::Level &current = rdr.levels[level];
    PageView *page = current.node;
    const BranchPage *branch = page->isLeaf() ? 0 : reinterpret_cast<const BranchPage *>(page);
    if (branch) {
      unsigned lo = 0, hi = branch->countAndFlags;
      while (lo < hi) {
        unsigned mid = (lo + hi) / 2;
        const BSResource::ID &key = branch->keys[mid];
        uint64_t file = key.fileKey();
        bool sameDir = id.uiDir == key.uiDir;
        if (static_cast<unsigned char>(sameDir & (id.fileKey() == file))) {
          hi = mid;
          break;
        }
        if (static_cast<unsigned char>((sameDir & (id.fileKey() < file)) | (id.uiDir < key.uiDir)))
          hi = mid;
        else
          lo = mid + 1;
      }
      rdr.positions[depth++] = hi;
      PageView *next = branch->children[rdr.positions[level]];
      if (rdr.levels[depth].page != uint64_t(next)) {
        rdr.levels[depth].node = next;
        rdr.levels[depth].page = uint64_t(next);
      }
    } else {
      found = FUN_141c8cd40(current.node, id, rdr.positions[depth++]);
    }
  } while (depth < tree.depth);
  rdr.depth = depth;
  return found;
}

static __forceinline bool ReadEntry(Reader &rdr) {
  bool valid = false;
  if (rdr.depth == rdr.tree.depth) {
    unsigned last = rdr.tree.depth - 1;
    PageView *leaf = rdr.levels[last].node;
    unsigned index = rdr.positions[last];
    valid = index < leaf->count();
    if (valid)
      rdr.entry = reinterpret_cast<const LeafPage *>(leaf->payload)->records[index];
  }
  return valid;
}

// src: PC_PDB_2019 0x141c81950
BSResource::ErrorCode Demand(const ShapeID &aID, CpuBuffer *&aOutTriShape, bool abCreateSRV) {
  Tree *tree;
  PageView *currentRoot;
  Reader rdr(tree, currentRoot);
  BSResource::ID id(aID.dir, aID.file, DAT_145c0c3fc);
  BSResource::ErrorCode result = BSResource::NotExist;
  bool found = CursorGoto(*tree, rdr, id, currentRoot);
  if (found && ReadEntry(rdr)) {
    Handle handle;
    result = Request(handle, id);
    if (result == BSResource::NotExist || result == BSResource::Busy) {
      DBTraits::ArgsType args;
      args.vertexDesc = rdr.entry.VertexDesc;
      args.offset = aID.file + rdr.entry.BaseOffset;
      args.vertexCount = rdr.entry.VertexCount;
      args.indexCount = rdr.entry.IndexCount;
      args.createSRV = abCreateSRV;
      if (handle.entry && FUN_141b6e290(handle.entry) == 1) {
        CpuBuffer *buffer;
        FUN_141c815d0(&rdr.entry.Stream, 0, args, buffer);
        handle.entry->Data = buffer;
        FUN_141b6dca0(handle.entry);
      }
    }
    if (handle.entry) {
      unsigned state = handle.entry->Ctrl & 0x70000000;
      if (state == 0x30000000 || state == 0x40000000) {
        aOutTriShape = FUN_141c83c60(handle.entry->Data);
        result = BSResource::Success;
      }
    }
  }
  return result;
}
} // namespace BSStaticTriShapeDB
}   // namespace f4m_141c81950

// @f4 0x141c81d10
namespace f4m_141c81d10 {
namespace BSResource {
    enum ErrorCode { kNone = 0, kNotFound = 1, kBusy = 6, kInvalid = 8 };

    class Stream {
    public:
        virtual void DeleteThis(unsigned int auiFlags);
        virtual void V1();
        virtual void V2();
        virtual void V3();
        virtual void V4();
        virtual void V5();
        virtual void V6();
        virtual unsigned int DoRead(void* apBuf, uint64_t auiBytes, uint64_t auiOffset, uint64_t& aruiRead);
        void IncRef()
        {
            long iOld = iRefCount;
            long iExpected;
            long iNew;
            do {
                iExpected = iOld;
                iNew = iExpected + 0x1000;
                iOld = _InterlockedCompareExchange(&iRefCount, iNew, iExpected);
            } while (iOld != iExpected);
        }
        bool DecRef()
        {
            long iOld = iRefCount;
            long iExpected;
            long iNew;
            do {
                iExpected = iOld;
                iNew = iExpected - 0x1000;
                iOld = _InterlockedCompareExchange(&iRefCount, iNew, iExpected);
            } while (iOld != iExpected);
            return (iNew & 0xfffff000) == 0;
        }
        uint32_t uiUnknown08;
        long iRefCount;
    };

    struct FileID {
        // both halves are cleared as the one 64-bit value they are compared as
        FileID() { *reinterpret_cast<unsigned __int64*>(this) = 0; }
        FileID(unsigned int auiFile, unsigned int auiExt);
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned __int64 QFileExt() const { return (static_cast<unsigned __int64>(uiExt) << 32) | uiFile; }
    };

    struct ID : FileID {
        ID() : uiDir(0) {}
        ID(unsigned int auiFile, unsigned int auiExt, unsigned int auiDir) : FileID(auiFile, auiExt) { uiDir = auiDir; }
        bool operator==(const ID& arRHS) const { return (uiDir == arRHS.uiDir) & (QFileExt() == arRHS.QFileExt()); }
        bool operator<(const ID& arRHS) const { return ((QFileExt() < arRHS.QFileExt()) & (uiDir == arRHS.uiDir)) | (uiDir < arRHS.uiDir); }
        bool operator>(const ID& arRHS) const { return ((QFileExt() > arRHS.QFileExt()) & (uiDir == arRHS.uiDir)) | (uiDir > arRHS.uiDir); }
        unsigned int uiDir;
    };

    struct EntryBase {
        ID kName;
        volatile unsigned int uiCtrl;   // reference count and state, changed by other threads
        uint64_t uiUnknown10;
        uint64_t uiUnknown18;
    };

    struct EntryDBBaseUtil {
        enum RequestAction { kNoAction = 0, kUserCreate = 1 };
        static ErrorCode RequestUserCreateAction(EntryBase* apEntry);
        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject && pObject->DecRef())
            pObject->DeleteThis(1);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);
    T* pObject;
};

namespace BSStaticTriShapeDB {
    struct ShapeID {
        unsigned int FileID;
        unsigned int Offset;
    };

    struct CpuBuffer {
        unsigned char* pVertexData;
        unsigned short* pIndexData;
        CpuBuffer* pParent;
        const unsigned __int64 uiVertexDesc;
        unsigned int RefCount;
    };

    class Index {
    public:
        struct Entry {
            BSResource::ID kID;
            unsigned int uiOffset;
            BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
            unsigned __int64 uiVertexDesc;
            unsigned int uiVertexCount;
            unsigned int uiIndexCount;
            const Entry& operator=(const Entry& arRHS);
        };
    };

    struct DBTraits {
        struct ArgsType {
            unsigned __int64 uiVertexDesc;
            unsigned int uiOffset;
            unsigned int uiVertexCount;
            unsigned int uiIndexCount;
            bool bCreateSRV;
        };
        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, const char* apName, const ArgsType& arArgs, CpuBuffer*& arpOut);
    };

    CpuBuffer* CreateCpuBuffer(unsigned __int64 auiVertexDesc, unsigned int auiVertexBytes, unsigned int auiIndexBytes);
    CpuBuffer* CreateCpuBuffer(CpuBuffer* apParent);

    struct TriShapeEntry : BSResource::EntryBase {
        CpuBuffer* pData;
    };

    BSResource::ErrorCode Demand(const ShapeID& aID, CpuBuffer*& aOutTriShape, unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount, bool abCreateSRV);
}

namespace BSBTreeFile {
    template <class Key, unsigned int PAGE_SIZE>
    struct PageBasics {
        struct InteriorNode {
            Key kKeys[204];
            unsigned __int64 pChildren[204];
            unsigned int uiUnknownFF0;
            unsigned int uiUnknownFF4;
            unsigned int uiUnknownFF8;
            unsigned int uiCount;
        };
    };

    template <class Entry, class Key, unsigned int PAGE_SIZE>
    struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
        struct LeafNode {
            Entry kEntries[102];
            unsigned int uiUnknownFF0;
            unsigned int uiUnknownFF4;
            unsigned int uiUnknownFF8;
            unsigned int uiCount;
        };

        static bool Search(const LeafNode* apLeaf, const Key& arID, unsigned int& aruiPos);
    };
}

namespace BSStaticTriShapeDB {
    typedef BSBTreeFile::PGFSEDL<Index::Entry, BSResource::ID, 4096> IndexTraits;
    typedef IndexTraits::InteriorNode InteriorNode;
    typedef IndexTraits::LeafNode LeafNode;

    struct Page {
        Page() : pNode(0), uiPageID(0) {}
        InteriorNode* pNode;
        unsigned __int64 uiPageID;
    };

    struct Cursor {
        Cursor() : uiDepth(0)
        {
            memset(uiPos, 0, sizeof(uiPos));
        }
        Page kPages[3];
        unsigned int uiPos[3];
        unsigned int uiDepth;
    };

    struct Tree {
        void* pPager;
        InteriorNode* pRoot;
        unsigned __int64 uiRootPageID;
        unsigned int uiUnknown18;
        unsigned int uiDepth;
        bool CursorGetEntry(const Cursor& arCursor, Index::Entry& arOut) const
        {
            if (arCursor.uiDepth != uiDepth)
                return false;
            LeafNode* pLeaf = reinterpret_cast<LeafNode*>(arCursor.kPages[uiDepth - 1].pNode);
            unsigned int uiIndex = arCursor.uiPos[uiDepth - 1];
            bool bValid = uiIndex < (pLeaf->uiCount & 0x7fffffff);
            if (bValid)
                arOut = pLeaf->kEntries[uiIndex];
            return bValid;
        }
        BSReadWriteLock kLock;
    };

    struct Manager {
        uint64_t uiUnknown00;
        uint64_t uiUnknown08;
        Tree kTree;
    };
}

extern BSStaticTriShapeDB::Manager* DAT_145c0c418;

namespace BSStaticTriShapeDB {
    struct Reader {
        Reader() : pTree(&DAT_145c0c418->kTree) { pTree->kLock.LockForRead(); }
        ~Reader()
        {
            if (kCursor.uiDepth) {
                unsigned int i = kCursor.uiDepth - 1;
                do {
                    kCursor.kPages[i].uiPageID = 0;
                    kCursor.uiPos[i] = 0;
                } while (i-- != 0);
            }
            pTree->kLock.UnlockRead();
        }

        bool ReadCurrent()
        {
            return pTree->CursorGetEntry(kCursor, kEntry);
        }
        Cursor kCursor;
        Index::Entry kEntry;
        Tree* pTree;
    };
}

struct EntryQueue_141c81d10 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
};

void FUN_140005140(EntryQueue_141c81d10* apQueue, BSStaticTriShapeDB::TriShapeEntry* apEntry);

template <unsigned int N>
struct ReleaseQueueRing_141c81d10 {
    EntryQueue_141c81d10 kQueues[N];
    unsigned int uiHead;

    void Push(BSStaticTriShapeDB::TriShapeEntry* apEntry)
    {
        unsigned int uiIdx = uiHead;
        unsigned int uiMask = N - 1;
        if (uiMask)
            uiIdx += uiMask;
        FUN_140005140(&kQueues[uiIdx & uiMask], apEntry);
    }
};

struct REntryCache_141c81d10 {
    BSStaticTriShapeDB::TriShapeEntry* pSlots[0x480b0];
};

struct EntryDB_141c81d10 {
    EntryQueue_141c81d10 kPendingQueues[16];
    REntryCache_141c81d10 kCache;
    ReleaseQueueRing_141c81d10<512> kReleaseRing;
};

extern unsigned int DAT_145c0c3fc;
extern EntryDB_141c81d10* DAT_1438ccfd8;
extern uint8_t DAT_141c8b150;

BSStaticTriShapeDB::TriShapeEntry* FUN_141c845a0(REntryCache_141c81d10* apCache, const BSResource::ID& arID, const void* apfnInit);

inline void ReleaseEntry_141c81d10(EntryDB_141c81d10* apDB, BSStaticTriShapeDB::TriShapeEntry* apEntry)
{
    if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
        apDB->kReleaseRing.Push(apEntry);
}

struct RHandle_141c81d10 {
    RHandle_141c81d10() : pEntry(0) {}
    ~RHandle_141c81d10()
    {
        if (pEntry)
            ReleaseEntry_141c81d10(DAT_1438ccfd8, pEntry);
    }
    BSStaticTriShapeDB::TriShapeEntry* pEntry;
};

inline BSResource::ErrorCode RequestEntry_141c81d10(const BSResource::ID& arID, BSStaticTriShapeDB::TriShapeEntry*& arpEntry)
{
    BSResource::ErrorCode eResult = BSResource::kInvalid;
    BSStaticTriShapeDB::TriShapeEntry* pFound = FUN_141c845a0(&DAT_1438ccfd8->kCache, arID, &DAT_141c8b150);
    if (pFound) {
        eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pFound);
        arpEntry = pFound;
    }
    return eResult;
}

// src: PC_PDB_2019 0x141c81d10
BSResource::ErrorCode BSStaticTriShapeDB::Demand(const ShapeID& aID, CpuBuffer*& aOutTriShape, unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount, bool abCreateSRV)
{
    Reader rdr;
    BSResource::ID id(aID.Offset, DAT_145c0c3fc, aID.FileID);
    RHandle_141c81d10 kHandle;
    BSResource::ErrorCode eResult = RequestEntry_141c81d10(id, kHandle.pEntry);
    TriShapeEntry* pEntry = kHandle.pEntry;

    if (eResult == BSResource::kNotFound || eResult == BSResource::kBusy) {
        Tree* pTree = rdr.pTree;
        unsigned int uiLevel = 0;
        bool bFound = false;
        if (rdr.kCursor.kPages[0].pNode != pTree->pRoot) {
            rdr.kCursor.kPages[0].pNode = pTree->pRoot;
            rdr.kCursor.kPages[0].uiPageID = pTree->uiRootPageID;
        }
        do {
            InteriorNode* pNode = rdr.kCursor.kPages[uiLevel].pNode;
            const unsigned __int64 uiIdx = uiLevel;
            InteriorNode* pInterior = (pNode->uiCount & 0x80000000) ? 0 : pNode;
            if (pInterior) {
                unsigned int uiLow = 0;
                unsigned int uiHigh = pInterior->uiCount;
                if (uiHigh) {
                    do {
                        unsigned int uiMid = (uiLow + uiHigh) >> 1;
                        const BSResource::ID& kKey = pInterior->kKeys[uiMid];
                        if (id == kKey) {
                            uiHigh = uiMid;
                            break;
                        }
                        if (id < kKey)
                            uiHigh = uiMid;
                        else
                            uiLow = uiMid + 1;
                    } while (uiLow < uiHigh);
                }
                rdr.kCursor.uiPos[uiIdx] = uiHigh;
                ++uiLevel;
                unsigned __int64 uiChild = pInterior->pChildren[uiHigh];
                if (rdr.kCursor.kPages[uiLevel].uiPageID != uiChild) {
                    rdr.kCursor.kPages[uiLevel].pNode = reinterpret_cast<InteriorNode*>(uiChild);
                    rdr.kCursor.kPages[uiLevel].uiPageID = uiChild;
                }
            } else {
                const LeafNode* pLeaf = reinterpret_cast<const LeafNode*>(pNode);
                bFound = IndexTraits::Search(pLeaf, id, rdr.kCursor.uiPos[uiIdx]);
                ++uiLevel;
            }
        } while (uiLevel < pTree->uiDepth);
        rdr.kCursor.uiDepth = uiLevel;

        if (bFound && rdr.ReadCurrent()) {
            DBTraits::ArgsType args;
            args.uiVertexDesc = rdr.kEntry.uiVertexDesc;
            args.uiOffset = aID.Offset + rdr.kEntry.uiOffset;
            args.uiVertexCount = rdr.kEntry.uiVertexCount;
            args.uiIndexCount = rdr.kEntry.uiIndexCount;
            args.bCreateSRV = abCreateSRV;
            if (pEntry && BSResource::EntryDBBaseUtil::DemandUserCreateAction(pEntry) == BSResource::EntryDBBaseUtil::kUserCreate) {
                CpuBuffer* pBuffer;
                DBTraits::Create(rdr.kEntry.spStream, 0, args, pBuffer);
                pEntry->pData = pBuffer;
                BSResource::EntryDBBaseUtil::PostDemandEntryAction(pEntry);
            }
        } else {
            if (pEntry && BSResource::EntryDBBaseUtil::DemandUserCreateAction(pEntry) == BSResource::EntryDBBaseUtil::kUserCreate) {
                unsigned int uiVertexBytes = static_cast<unsigned int>((aVertexDesc << 2) & 0x3c) * aVertexCount;
                unsigned int uiIndexBytes = aIndexCount * 2;
                CpuBuffer* pBuffer = CreateCpuBuffer(aVertexDesc, uiVertexBytes, uiIndexBytes);
                memset(pBuffer->pVertexData, 0, uiVertexBytes);
                memset(pBuffer->pIndexData, 0, uiIndexBytes);
                pEntry->pData = pBuffer;
                BSResource::EntryDBBaseUtil::PostDemandEntryAction(pEntry);
            }
        }
    }

    if (pEntry) {
        unsigned int uiState = pEntry->uiCtrl & 0x70000000;
        if (uiState == 0x30000000 || uiState == 0x40000000) {
            aOutTriShape = CreateCpuBuffer(pEntry->pData);
            eResult = BSResource::kNone;
        }
    }
    return eResult;
}

template <class T, class RefCountPolicy>
const BSTSmartPointer<T, RefCountPolicy>& BSTSmartPointer<T, RefCountPolicy>::operator=(const BSTSmartPointer& arRHS)
{
    T* pNew = arRHS.pObject;
    T* pOld = pObject;
    if (pNew != pOld) {
        if (pNew)
            pNew->IncRef();
        pObject = pNew;
        if (pOld && pOld->DecRef())
            pOld->DeleteThis(1);
    }
    return *this;
}

template <class Entry, class Key, unsigned int PAGE_SIZE>
bool BSBTreeFile::PGFSEDL<Entry, Key, PAGE_SIZE>::Search(const LeafNode* apLeaf, const Key& arID, unsigned int& aruiPos)
{
    unsigned int uiCount = apLeaf->uiCount & 0x7fffffff;
    unsigned int uiLow = 0;
    unsigned int uiHigh = uiCount;
    while (uiLow < uiHigh) {
        unsigned int uiMid = (uiLow + uiHigh) >> 1;
        if (arID > apLeaf->kEntries[uiMid].kID)
            uiLow = uiMid + 1;
        else
            uiHigh = uiMid;
    }
    aruiPos = uiHigh;
    return uiHigh < uiCount && apLeaf->kEntries[uiHigh].kID == arID;
}

const BSStaticTriShapeDB::Index::Entry& BSStaticTriShapeDB::Index::Entry::operator=(const Entry& arRHS)
{
    kID.uiDir = arRHS.kID.uiDir;
    unsigned __int64 q = arRHS.kID.QFileExt();
    kID.uiFile = static_cast<unsigned int>(q);
    kID.uiExt = static_cast<unsigned int>(q >> 32);
    spStream = arRHS.spStream;
    uiOffset = arRHS.uiOffset;
    uiVertexDesc = arRHS.uiVertexDesc;
    uiVertexCount = arRHS.uiVertexCount;
    uiIndexCount = arRHS.uiIndexCount;
    return *this;
}

__declspec(thread) unsigned int g_uiMemCtx_141c81d10;

void BSStaticTriShapeDB::DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, const char* apName, const ArgsType& arArgs, CpuBuffer*& arpOut)
{
    (void)apName;
    unsigned int uiOldCtx = g_uiMemCtx_141c81d10;
    g_uiMemCtx_141c81d10 = 0x2b;
    unsigned int uiVertexBytes = static_cast<unsigned int>((arArgs.uiVertexDesc << 2) & 0x3c) * arArgs.uiVertexCount;
    unsigned int uiIndexBytes = arArgs.uiIndexCount * 2;
    unsigned int uiTotal = uiVertexBytes + uiIndexBytes;
    MemoryManager::AutoScrapBuffer kBuf(uiTotal, 8);
    BSResource::Stream* pStream = arStream.pObject;
    uint64_t uiRead = 0;
    if ((pStream->iRefCount & 1) == 0 && pStream->DoRead(kBuf.pPtr, uiTotal, arArgs.uiOffset, uiRead) == 0) {
        CpuBuffer* pOut = CreateCpuBuffer(arArgs.uiVertexDesc, uiVertexBytes, uiIndexBytes);
        memcpy_s(pOut->pVertexData, uiVertexBytes, kBuf.pPtr, uiVertexBytes);
        memcpy_s(pOut->pIndexData, uiIndexBytes, static_cast<unsigned char*>(kBuf.pPtr) + uiVertexBytes, uiIndexBytes);
        arpOut = pOut;
    } else {
        arpOut = 0;
    }
    g_uiMemCtx_141c81d10 = uiOldCtx;
}
}   // namespace f4m_141c81d10
