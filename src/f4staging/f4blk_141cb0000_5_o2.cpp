// src/f4staging/f4blk_141cb0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x141cb5000
namespace f4m_141cb5000 {
namespace BSTextureStreamer
{
    struct TextureRequest;

    class LocalHeap
    {
        struct FreeBlock;
        void* arena;
        FreeBlock* freeBlockTree;
        uint32_t freeBlockCount;
    };

    struct TextureModifyBatch
    {
        virtual ~TextureModifyBatch();

        TextureRequest* head;
        TextureRequest** tail;

        void Reset()
        {
            tail = &head;
            *tail = nullptr;
        }
    };

    class Manager
    {
    public:
        struct UpdateContext
        {
            LocalHeap heap;
            TextureModifyBatch pendingModifications;
            TextureModifyBatch rescheduleRequests;
        };

        void ConsumeRescheduleRequests(UpdateContext& context);
        void ScheduleList(TextureRequest** head);
    };

    // src: PC_PDB_2019 0x141cb5000
    void Manager::ConsumeRescheduleRequests(UpdateContext& context)
    {
        ScheduleList(&context.rescheduleRequests.head);
        context.rescheduleRequests.Reset();
    }
}
}   // namespace f4m_141cb5000

// @f4 0x141cb5030
namespace f4m_141cb5030 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct TextureEntry {
  char resourceState[0x18];
  TextureEntry *nextRelease;
};
extern bool FUN_141b6e100(TextureEntry *);
struct SafeSleep {
  unsigned count;
  SafeSleep() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else
      Sleep(1);
  }
};
struct QueueLock {
  volatile long value;
  void acquire() {
    SafeSleep backoff;
    while (_InterlockedCompareExchange(&value, 1, 0)) {
      backoff.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};
template <class Mutex> struct LockPolicy {
  static void acquire(Mutex &m) { m.acquire(); }
  static void release(Mutex &m) { m.release(); }
};
template <class Mutex, template <class> class Policy = LockPolicy>
struct AutoLock {
  Mutex *held;
  AutoLock(Mutex &m) : held(&m) { Policy<Mutex>::acquire(*held); }
  ~AutoLock() {
    if (held)
      Policy<Mutex>::release(*held);
  }
};
struct ReleaseQueue {
  QueueLock lock;
  TextureEntry *head;
  TextureEntry **tail;
  void append(TextureEntry *entry) {
    AutoLock<QueueLock> guard(lock);
    *tail = entry;
    tail = &entry->nextRelease;
  }
};
struct TextureDatabase {
  char entryStorage[0x22700];
  ReleaseQueue queues[64];
  volatile unsigned current;
  void enqueue(TextureEntry *entry, unsigned index) {
    queues[index % 64].append(entry);
  }
  void release(TextureEntry *entry) { enqueue(entry, current + 63); }
};
extern TextureDatabase *DAT_1458d0800;
struct TextureHandle {
  TextureEntry *entry;
  void clear() {
    TextureEntry *old = entry;
    if (old) {
      entry = 0;
      TextureDatabase *database = DAT_1458d0800;
      if (FUN_141b6e100(old))
        database->release(old);
    }
  }
};
namespace BSTextureStreamer {
struct TextureRequest {
  char Desc[128];
  unsigned uiUncompressedSizesA[4];
  uintptr_t uiParentAndBlack;
  TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
  TextureHandle Handle;
  void *spTexture;
  const char *Name;
  volatile unsigned *puiUserTag;
  void *pInputBuffer;
  unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
  volatile unsigned uiIoTag;
  unsigned uiIoTagValue;
  unsigned short usFirstDesiredChunk, usLastDesiredChunk;
  int eType;
  bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal,
      bDegradeInProgress;

  unsigned __int64 key() const {
    return ((static_cast<unsigned __int64>(eType) << 28 | uiPriority) << 32) |
           uiReqID;
  }
  TextureRequest *parent() const {
    return reinterpret_cast<TextureRequest *>(uiParentAndBlack & ~uintptr_t(1));
  }
  static TextureRequest *successor(TextureRequest *child) {
    TextureRequest *next = 0;
    if (child) {
      if (child->pRight) {
        next = child->pRight;
        while (next->pLeft)
          next = next->pLeft;
      } else {
        TextureRequest *up = child->parent();
        while (up && !next) {
          if (up->pLeft == child)
            next = up;
          else {
            child = up;
            up = up->parent();
          }
        }
      }
    }
    return next;
  }
};
struct TextureEscalateRequest {
  TextureHandle Handle;
};

struct RequestQueues {
  TextureRequest requests[2048];
  char pending[0x8200], free[0x8200];
};
struct EscalationQueues {
  TextureEscalateRequest requests[32];
  char pending[0x400], free[0x400];
};
struct Manager {
  struct UpdateContext {
    char streamState[0x20];
    TextureRequest *pending;
  };
  char threadState[0x80];
  RequestQueues RequestQueue;
  EscalationQueues EscalateQueue;
  void *pThreadZStream, *pThreadShadowBuffer;
  TextureRequest *pRootRequest, *pLowestRequest;
  void ConsumeToSchedule(UpdateContext &arCtx);
  void insert(TextureRequest *);
};
} // namespace BSTextureStreamer
using namespace BSTextureStreamer;
extern TextureRequest *FUN_141cb8210(void *);
extern void FUN_141cb7780(TextureRequest *&, TextureRequest *,
                          TextureRequest *&);
extern void FUN_141cb9db0(Manager *, TextureRequest *&);
extern TextureEscalateRequest *FUN_141cb8160(void *);
extern void FUN_141cb9310(TextureRequest *);
extern void FUN_141cb3ed0(void *, TextureEscalateRequest *);
inline void Manager::insert(TextureRequest *request) {
  if (!pLowestRequest || request->key() < pLowestRequest->key())
    pLowestRequest = request;
  TextureRequest *inserted;
  FUN_141cb7780(pRootRequest, request, inserted);
}

// src: PC_PDB_2019 0x141cb5030
void Manager::ConsumeToSchedule(UpdateContext &arCtx) {
  while (TextureRequest *request = FUN_141cb8210(RequestQueue.pending)) {
    insert(request);
    FUN_141cb9db0(this, request->pNext);
  }
  while (TextureEscalateRequest *escalation =
             FUN_141cb8160(EscalateQueue.pending)) {
    bool found = false;
    TextureRequest *current = pLowestRequest;
    while (current && !found) {
      TextureRequest *next = TextureRequest::successor(current);
      found = current->Handle.entry == escalation->Handle.entry;
      if (found) {
        if (current == pLowestRequest)
          pLowestRequest = TextureRequest::successor(current);
        FUN_141cb9310(current);
        current->uiPriority = 0;
        insert(current);
        current->bEscalated = true;
      }
      current = next;
    }
    if (!found) {
      for (current = arCtx.pending; !found && current;
           current = current->pNext) {
        found = current->Handle.entry == escalation->Handle.entry;
        if (found) {
          current->uiPriority = 0;
          current->bEscalated = true;
        }
      }
    }
    escalation->Handle.clear();
    FUN_141cb3ed0(EscalateQueue.free, escalation);
  }
}
}   // namespace f4m_141cb5030

// @f4 0x141cb53f0
namespace f4m_141cb53f0 {
bool FUN_141cb5d00(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);
void FUN_141cb5840(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);

void FUN_141cb53f0(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags)
{
    if (!FUN_141cb5d00(object, source, value, context, count, flags))
        FUN_141cb5840(object, source, value, context, count, flags);
}
}   // namespace f4m_141cb53f0

// @f4 0x141cb5480
namespace f4m_141cb5480 {
// src: PC_PDB_2019 0x141cb5480

template <uint32_t N>
struct BSIntToType {};

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID() {
        uiFile = 0;
        uiExt = 0;
        uiDir = 0;
    }
    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiRefCount;

    __forceinline void DecRef() {
        long expected = uiRefCount;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiRefCount, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

} // namespace BSResource

namespace BSBTreeFile {

class MemoryPager {
public:
    uint32_t uiPageSize;

    bool AllocatePage(void*& arpPage, uint64_t& aruiPageIndex);
    void DeallocatePage(void* apPage);

    template <class T>
    __forceinline bool AcquirePage(T*& arpPage, uint64_t auiPageIndex) {
        arpPage = reinterpret_cast<T*>(auiPageIndex);
        return true;
    }
};

} // namespace BSBTreeFile

namespace BSResource {
namespace Archive2 {
namespace Index {
class Pager : public BSBTreeFile::MemoryPager {};
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}
} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline CDXInfoKey() {
        HighBits = 0;
        LowBits = 0;
    }
    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager : public BSBTreeFile::MemoryPager {}; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType : public BSBTreeFile::MemoryPager {};
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline Info() {
        uiWidth = 0;
        uiHeight = 0;
        uiFormat = 0;
        uiUserKey = 0;
    }
    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSTextureStreamer {
class Pager : public BSBTreeFile::MemoryPager {};
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager : public BSBTreeFile::MemoryPager {};
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline bool IsLeafPage(const void* apPage) {
        return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x80000000U) != 0;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
    static bool TryOverflowLeft(InteriorNode* __restrict apLeft, InteriorNode* __restrict apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos, InteriorNode* __restrict apParent, uint32_t auiParentPos);
    static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos, InteriorNode* __restrict apParent, uint32_t auiParentPos);
    static InteriorNode* Underflow(InteriorNode* __restrict apLeft, InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, uint32_t auiNodePos, InteriorNode* __restrict apParent, uint32_t auiParentPos, uint32_t& aruiDirtyMask);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    typedef Entry EntryType;
    typedef Key KeyType;
    static const uint32_t PageSizeC = PAGE_SIZE;
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

    static __forceinline bool GetAt(const LeafNode* apNode, uint32_t auiPos, Entry& arEntry) {
        bool ok = auiPos < PageBasics<Key, PAGE_SIZE>::GetLeafCount(apNode);
        if (ok) {
            arEntry = apNode->EntryA[auiPos];
        }
        return ok;
    }
    static __forceinline bool RemoveAtInline(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow) {
        uint32_t count = PageBasics<Key, PAGE_SIZE>::GetLeafCount(apNode);
        if (auiPos < count) {
            uint32_t newCount = count - 1;
            Entry* p = apNode->EntryA + auiPos;
            arPrev = *p;
            p->~Entry();
            uint32_t moveCount = newCount - auiPos;
            if (moveCount != 0) {
                size_t bytes = uint32_t(moveCount * uint32_t(sizeof(Entry)));
                memmove_s(p, bytes, p + 1, bytes);
            }
            PageBasics<Key, PAGE_SIZE>::SetLeafCount(apNode, newCount);
            aruiUnderflow = newCount < HalfEntries ? 1U : 0U;
            return true;
        }
        return false;
    }
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryInsertAt(LeafNode* apNode, const Entry& arEntry, uint32_t auiPos);
    static bool TryReplaceAt(LeafNode* apNode, const Entry& arEntry, uint32_t auiPos, Entry& arPrevious);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
    static void InsertSplit(LeafNode* __restrict apDest, LeafNode* __restrict apSrc, const Entry& arEntry, uint32_t auiPos, Key& arKeySplit);
    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode, typename PageBasics<Key, PAGE_SIZE>::InteriorNode* __restrict apParent, uint32_t auiParentPos, uint32_t& aruiDirtyMask);
    static bool BalancedInsert(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode, const Entry& arEntry, uint32_t auiPos, typename PageBasics<Key, PAGE_SIZE>::InteriorNode* __restrict apParent, uint32_t auiParentPos, uint32_t& aruiDirtyFlags);
};

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree : public NodePolicy {
public:
    typedef typename NodePolicy::EntryType Entry;
    typedef typename NodePolicy::KeyType Key;
    typedef typename NodePolicy::LeafNode LeafNode;
    typedef typename NodePolicy::InteriorNode InteriorNode;

    class PagePtr {
    public:
        union {
            InteriorNode* pIN;
            LeafNode* pLN;
            void* pV;
        };
        __forceinline InteriorNode* GetInterior() const {
            return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(pV) + NodePolicy::FooterOffset) & 0x80000000U) ? nullptr : pIN;
        }
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            uint64_t uiPageIndex;
        };
        PageEntry PageA[MAX_DEPTH];
        uint32_t uiPosA[MAX_DEPTH];
        uint32_t uiDepth;
    };

    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };

    Pager* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    uint32_t uiActive;
    uint32_t uiDepth;

    bool CursorGetAt(const Cursor& arCursor, Entry& arEntry) const;
    bool CursorGoto(Cursor& arCursor, const Key& arKey) const;
    bool CursorInsertAt(Cursor& arCursor, const Entry& arEntry, Entry& arPrevious, bool abKeyFound);
    bool CursorNext(Cursor& arCursor, Entry& arEntry) const;
    bool CursorRemoveAt(Cursor& arCursor, Entry& arPrev);
    template <class Functor>
    void CursorClearEach(Cursor& arCursor, Functor& arFunctor);

private:
    void NewRoot(const Key& arKey, uint64_t auiRightPage);
    bool CursorBalancedInsert(Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry, uint32_t auiLeafPos, uint32_t auiParentIndex, BSIntToType<1>);
    bool CursorTrySiblingOverflow(const Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry, uint32_t auiLeafPos, uint32_t auiParentIndex) const;
    bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry, uint32_t auiLeafPos, uint32_t auiParentIndex);
    bool CursorUnderflow(Cursor& arCursor, LeafNode* apLeaf, uint32_t auiParentIndex);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
bool BPTree<BSTextureStreamer::Pager, PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::CursorGetAt(const Cursor& arCursor, Entry& arEntry) const {
    if (arCursor.uiDepth == uiDepth) {
        uint32_t d = uiDepth - 1;
        LeafNode* pLeaf = arCursor.PageA[d].pPage.pLN;
        uint32_t pos = arCursor.uiPosA[d];
        if (GetAt(pLeaf, pos, arEntry)) {
            return true;
        }
    }
    return false;
}
}
}   // namespace f4m_141cb5480

// @f4 0x141cb54e0
namespace f4m_141cb54e0 {
namespace BSResource {
class Stream;
struct FileID {
    uint32_t file;
    uint32_t ext;
};
struct ID : FileID {
    uint32_t dir;
};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
    T* ptr;
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace BSGraphics {
struct TextureHeader {
    uint16_t height;
    uint16_t width;
    uint8_t mipCount;
    uint8_t format;
    uint8_t flags;
    uint8_t tileMode;
};
}

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID id;
    uint8_t dataFileIndex;
    uint8_t chunkCount;
    uint16_t chunkOffset;
};
struct ChunkDesc {
    uint64_t offset;
    uint32_t compressedSize;
    uint32_t uncompressedSize;
    uint16_t firstMip;
    uint16_t lastMip;
};
template <class Header> struct NativeDesc : TextureDescHeader {
    Header header;
    ChunkDesc chunks[4];
    BSFixedString name;

    const NativeDesc& operator=(const NativeDesc& other);
};
}

namespace BSBTreeFile {
template <class Entry, class Key, unsigned PageSize> struct PGFSEDL {
    typedef Entry EntryType;
    struct LeafNode {
        Entry entries[(PageSize - sizeof(uint32_t)) / sizeof(Entry)];
        uint8_t unused[(PageSize - sizeof(uint32_t)) % sizeof(Entry)];
        uint32_t countAndLeafFlag;
    };

    static bool GetAt(const LeafNode* leaf, uint32_t index, Entry& entry) {
        const bool inRange = index < (leaf->countAndLeafFlag & 0x7fffffffu);
        if (inRange) {
            entry = leaf->entries[index];
            return true;
        }
        return inRange;
    }
};

template <class Pager, class Format, unsigned MaxDepth> class BPTree {
    struct PageHandle {
        void* page;
        uint64_t id;
    };
    Pager* pager;
    PageHandle root;
    uint32_t entryCount;
    uint32_t depth;

public:
    struct Cursor {
        PageHandle path[MaxDepth];
        uint32_t indices[MaxDepth];
        uint32_t depth;
    };

    bool CursorGetAt(const Cursor& cursor, typename Format::EntryType& entry) const {
        if (cursor.depth != depth)
            return false;
        const uint32_t level = depth - 1;
        const typename Format::LeafNode* leaf = static_cast<const typename Format::LeafNode*>(cursor.path[level].page);
        return Format::GetAt(leaf, cursor.indices[level], entry);
    }
};
}

namespace BSTextureIndex {
template <class Pager, class Header> class Index {
    typedef BSTextureStreamer::NativeDesc<Header> Entry;
    typedef BSBTreeFile::PGFSEDL<Entry, BSResource::ID, 4096> PageFormat;
    typedef BSBTreeFile::BPTree<Pager, PageFormat, 16> Tree;

    struct DataFileLookup {
        uint8_t allocatorStorage;
        uint32_t* buckets;
        uint32_t capacity;
        uint32_t mask;
        uint32_t freeCount;
        uint32_t lastFree;
    } dataFileLookup;
    BSTArray<BSTSmartPointer<BSResource::Stream> > dataFiles;
    BSResource::ID dataFileIDs[256];
    Tree tree;

public:
    class CursorWithEntry {
        friend class Index;
        typename Tree::Cursor cursor;
        Entry entry;
    };
    bool CursorGetAt(CursorWithEntry& cursor) const;
};

typedef Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader> TextureIndex;

// src: PC_PDB_2019 0x141cb54e0
template <> bool TextureIndex::CursorGetAt(CursorWithEntry& cursor) const {
    return tree.CursorGetAt(cursor.cursor, cursor.entry);
}
}
}   // namespace f4m_141cb54e0

// @f4 0x141cb5540
namespace f4m_141cb5540 {
struct ResourceId
{
    uint32_t name;
    uint32_t extension;
    uint32_t directory;
};

struct ResourceNode
{
    ResourceNode* const& Child(uint32_t index) const
    {
        const size_t childrenOffset = 0x990;
        const char* bytes = reinterpret_cast<const char*>(this);
        return reinterpret_cast<ResourceNode* const*>(bytes + childrenOffset)[index];
    }

    ResourceNode* Branch()
    {
        const size_t flagsOffset = 0xffc;
        const uint32_t leafFlag = 0x80000000;
        const char* bytes = reinterpret_cast<const char*>(this);
        return (*reinterpret_cast<const uint32_t*>(bytes + flagsOffset) & leafFlag) ? 0 : this;
    }
};

uint32_t FUN_141b7a6a0(ResourceNode* node, const ResourceId& id);
bool FUN_141cb9ee0(ResourceNode* node, const ResourceId& id, uint32_t* index);

struct NodeCursor
{
    ResourceNode* node;
    ResourceNode* cached;
};

struct ResourcePath
{
    NodeCursor levels[16];
    uint32_t indices[16];
    uint32_t depth;
};

struct ResourceTree
{
    void* storage;
    NodeCursor root;
    uint32_t entryCount;
    uint32_t height;

    bool FUN_141cb5540(ResourcePath& path, const ResourceId& id);
};

bool ResourceTree::FUN_141cb5540(ResourcePath& path, const ResourceId& id)
{
    bool found = false;
    uint32_t depth = 0;
    if (path.levels[0].node != root.node)
    {
        path.levels[0].node = root.node;
        path.levels[0].cached = root.cached;
    }

    do
    {
        const uint32_t level = depth;
        ResourceNode* node = path.levels[level].node;
        ResourceNode* branch = node->Branch();
        if (branch)
        {
            const uint32_t index = FUN_141b7a6a0(branch, id);
            ++depth;
            path.indices[level] = index;
            ResourceNode* const& child = branch->Child(index);
            if (path.levels[depth].cached != child)
            {
                path.levels[depth].node = child;
                path.levels[depth].cached = child;
            }
        }
        else
        {
            found = FUN_141cb9ee0(node, id, &path.indices[level]);
            ++depth;
        }
    } while (depth < height);

    path.depth = depth;
    return found;
}
}   // namespace f4m_141cb5540

// @f4 0x141cb5640
namespace f4m_141cb5640 {
uint64_t FUN_141cb5540(uint64_t);
uint64_t FUN_141cb5690(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t);

uint64_t FUN_141cb5640(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = FUN_141cb5540(arg1 + 0xc38);
    const uint64_t callResult2 = FUN_141cb5690(arg1 + 0xc38, arg2, arg3, arg2 + 0x148, static_cast<uint8_t>(callResult1));
    return callResult2;
}
}   // namespace f4m_141cb5640

// @f4 0x141cb5690
namespace f4m_141cb5690 {
// Source: disassembly of 0x141cb5690 + PC_PDB_2019 class layouts (BPTree, Cursor, PagePtr, PGFSEDL LeafNode,
// NativeDesc, TextureDescHeader, TextureHeader, ChunkDesc, BSResource::ID/FileID, MemoryPager) and parameter names.

// PC_PDB_2019 BSIntToType<1> (empty tag type)
template <int N>
struct BSIntToType {
};

// Layouts below: PC_PDB_2019 (bsresourceid.h, bstexturestreamertypes.h, bstbtreefile.h, bstexturestreamer.cpp)
namespace BSResource {
struct FileID {
    FileID() : uiFile(0), uiExt(0) {}

    uint32_t uiFile;   // 0x0
    uint32_t uiExt;    // 0x4
};

struct ID : public FileID {
    ID() : uiDir(0) {}

    uint32_t uiDir;    // 0x8
};
}

namespace BSGraphics {
struct TextureHeader {
    union {
        uint64_t ui64;   // 0x0
        struct {
            uint16_t uiHeight;     // 0x0
            uint16_t uiWidth;      // 0x2
            uint8_t uiMipCount;    // 0x4
            uint8_t uiFormat;      // 0x5
            uint8_t uiFlags;       // 0x6
            uint8_t uiTilemode;    // 0x7
        };
    };
};
}

namespace BSTextureStreamer {
struct TextureDescHeader {
    BSResource::ID ID;          // 0x0
    uint8_t ucDataFileIndex;    // 0xc
    uint8_t ucChunkCount;       // 0xd
    uint16_t usChunkOffset;     // 0xe
};

// 24 bytes in the PDB; the last 4 bytes are left to alignment
struct ChunkDesc {
    uint64_t uiDataFileOffset;     // 0x00
    uint32_t uiSize;               // 0x08
    uint32_t uiUncompressedSize;   // 0x0c
    uint16_t usMipFirst;           // 0x10
    uint16_t usMipLast;            // 0x12
};

template <class T>
struct NativeDesc : public TextureDescHeader {
    const NativeDesc& operator=(const NativeDesc& arDesc);

    T Info;                     // 0x10
    ChunkDesc ChunkA[4];        // 0x18
    BSFixedString StreamName;   // 0x78
};
}

namespace BSBTreeFile {
class MemoryPager {
public:
    bool AllocatePage(void*& apPage, uint64_t& auiPageIndex);

    uint32_t uiPageSize;   // 0x00
};

template <class Value, unsigned int PageSize>
struct PageBasics {
    struct InteriorNode;
};

template <class Key, class Value, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Value, PageSize> {
    struct LeafNode {
        Key EntryA[PageSize / sizeof(Key) - 2];   // 0x000
    };

    static bool TryInsertAt(LeafNode* apNode, const Key& akKey, uint32_t auiPos);
    static void InsertSplit(LeafNode* __restrict apNewNode, LeafNode* __restrict apNode, const Key& akKey, uint32_t auiPos, Value& akSplitKey);
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree;
}

namespace BSTextureStreamer {
class Pager : public BSBTreeFile::MemoryPager {
};
}

namespace BSBTreeFile {
template <>
class BPTree<BSTextureStreamer::Pager, PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>
    : public PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096> {
public:
    class PagePtr {
    public:
        union {
            InteriorNode* pIN;
            LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;          // 0x00
            uint64_t uiPageIndex;   // 0x08
        };

        PageEntry PageA[16];        // 0x000
        uint32_t uiPosA[16];        // 0x100
        uint32_t uiDepth;           // 0x140
    };

    bool CursorInsertAt(Cursor& arCursor, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arEntry, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arPrevious, bool abKeyFound);

private:
    bool CursorBalancedInsert(Cursor& arCursor, LeafNode* apNode, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arEntry, uint32_t auiPos, uint32_t auiLevel, BSIntToType<1>);
    void NewRoot(const BSResource::ID& akSplitKey, uint64_t auiPageIndex);

    BSTextureStreamer::Pager* pFPol;   // 0x00
    PagePtr pRoot;                     // 0x08
    uint64_t uiRootPageIndex;          // 0x10
    uint32_t uiActive;                 // 0x18
    uint32_t uiDepth;                  // 0x1c
};
}

// src: PC_PDB_2019 0x141cb5690
bool BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::CursorInsertAt(
    Cursor& arCursor, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arEntry, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arPrevious, bool abKeyFound)
{
    bool bResult = false;
    if (arCursor.uiDepth == uiDepth) {
        uint32_t uiLevel = arCursor.uiDepth - 1;
        PagePtr pPage = arCursor.PageA[uiLevel].pPage;
        uint32_t uiPos = arCursor.uiPosA[uiLevel];
        if (abKeyFound) {
            arPrevious = pPage.pLN->EntryA[uiPos];
            pPage.pLN->EntryA[uiPos] = arEntry;
            bResult = true;
        } else {
            bResult = TryInsertAt(pPage.pLN, arEntry, uiPos);
            if (!bResult) {
                if (uiLevel) {
                    bResult = CursorBalancedInsert(arCursor, pPage.pLN, arEntry, uiPos, uiLevel - 1, BSIntToType<1>());
                } else {
                    BSResource::ID keysplit;
                    uint64_t uinewPage = 0;
                    void* pNewPage = 0;
                    if (pFPol->AllocatePage(pNewPage, uinewPage)) {
                        InsertSplit(static_cast<LeafNode*>(pNewPage), pPage.pLN, arEntry, uiPos, keysplit);
                        NewRoot(keysplit, uinewPage);
                        bResult = true;
                    }
                }
            }
            if (bResult)
                ++uiActive;
        }
    }
    return bResult;
}
}   // namespace f4m_141cb5690

// @f4 0x141cb5810
namespace f4m_141cb5810 {
struct Arg1;

struct Member148_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x148];
	Member148_Arg1 k148;
};

void FUN_141cb5690(unsigned __int64, Arg1*, unsigned __int64, void*, unsigned char);

void FUN_141cb5810(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	FUN_141cb5690(auiArg0 + 0xc38, apArg1, auiArg2, &apArg1->k148, (unsigned char)((unsigned char)auiArg3));
}
}   // namespace f4m_141cb5810

// @f4 0x141cb5840
namespace f4m_141cb5840 {
namespace BSResource {
    // src: PC_PDB_2019, member names describe the three components of a resource key.
    struct ID {
        ID() : uiFile(0), uiExtension(0), uiDirectory(0) {}

        unsigned int uiFile;
        unsigned int uiExtension;
        unsigned int uiDirectory;
    };
}

namespace BSGraphics {
    struct TextureHeader;  // src: PC_PDB_2019
}

namespace BSTextureStreamer {
    template <class Header>
    struct NativeDesc;  // src: PC_PDB_2019
}

namespace BSBTreeFile {
    // src: PC_PDB_2019 0x141b59dd0
    class MemoryPager {
    public:
        bool AllocatePage(void*& apPage, uint64_t& auiPageIndex);
    };

    // src: PC_PDB_2019, node members describe the stored keys, child indices and entry count.
    template <class Key, unsigned int PageSize>
    struct PageBasics {
        enum { InteriorCapacity = (PageSize - sizeof(uint64_t) - 2 * sizeof(unsigned int)) /
                                  (sizeof(Key) + sizeof(uint64_t)) };

        struct InteriorNode {
            Key KeyA[InteriorCapacity];
            uint64_t ChildA[InteriorCapacity + 1];
            unsigned int uiPageMetadata;
            unsigned int uiCount;
        };

        // src: Reasoned name for shifting the entries at and after the insertion point.
        static void ShiftForInsert(InteriorNode* apNode, unsigned int auiPos, unsigned int auiCount)
        {
            const unsigned int shift = auiCount - auiPos;
            if (shift != 0) {
                const unsigned int keyBytes = static_cast<unsigned int>(shift * sizeof(Key));
                const unsigned int childBytes = static_cast<unsigned int>(shift * sizeof(uint64_t));
                Key* keys = apNode->KeyA + auiPos;
                memmove_s(keys + 1, keyBytes, keys, keyBytes);
                memmove_s(apNode->ChildA + auiPos + 2, childBytes,
                          apNode->ChildA + auiPos + 1, childBytes);
            }
        }

        // src: Reasoned name for inserting a separator without splitting the node.
        static bool TryInsert(InteriorNode* __restrict apNode, const Key& arKey,
                              uint64_t auiPageIndex, unsigned int auiPos)
        {
            const unsigned int count = apNode->uiCount;
            const bool hasRoom = count < InteriorCapacity;
            if (hasRoom) {
                ShiftForInsert(apNode, auiPos, count);
                struct KeySlot { Key* p; };
                KeySlot destination = { apNode->KeyA + auiPos };
                if (destination.p) {
                    new (destination.p) Key(arKey);
                }
                apNode->ChildA[auiPos + 1] = auiPageIndex;
                apNode->uiCount = count + 1;
            }
            return hasRoom;
        }

        static void InsertSplit(InteriorNode* __restrict apRight, InteriorNode* __restrict apLeft,
                                Key& arKey, uint64_t auiPageIndex, unsigned int auiPos);
        static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode,
                                     const Key& arKey, uint64_t auiPageIndex, unsigned int auiPos,
                                     InteriorNode* __restrict apParent, unsigned int auiParentPos);
        static bool TryOverflowLeft(InteriorNode* __restrict apLeft, InteriorNode* __restrict apNode,
                                    const Key& arKey, uint64_t auiPageIndex, unsigned int auiPos,
                                    InteriorNode* __restrict apParent, unsigned int auiParentPos);
    };

    // src: PC_PDB_2019 0x141cb79b0
    template <class Entry, class Key, unsigned int PageSize>
    struct PGFSEDL : PageBasics<Key, PageSize> {
        typedef Entry EntryType;
        typedef Key KeyType;
        typedef PageBasics<Key, PageSize> Basics;
        enum { PageBytes = PageSize };

        struct LeafNode;
        static void InsertSplit(LeafNode* __restrict apRight, LeafNode* __restrict apLeft,
                                const Entry& arEntry, unsigned int auiPos, Key& arKey);
    };
}

namespace BSTextureStreamer {
    class Pager : public BSBTreeFile::MemoryPager {};  // src: PC_PDB_2019
}

namespace BSBTreeFile {
    // src: PC_PDB_2019 0x141cb5840
    template <class Pager, class PagePolicy, unsigned int MaxDepth>
    class BPTree : public PagePolicy {
        typedef typename PagePolicy::Basics Basics;
        typedef typename Basics::InteriorNode InteriorNode;
        typedef typename PagePolicy::LeafNode LeafNode;
        typedef typename PagePolicy::EntryType Entry;
        typedef typename PagePolicy::KeyType Key;

        union PagePtr {
            void* pPage;
            LeafNode* pLeaf;
            InteriorNode* pInterior;
        };

        struct Cursor {
            struct PageEntry {
                PagePtr pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MaxDepth];
            unsigned int uiPosA[MaxDepth];
            unsigned int uiDepth;
        };

        bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry,
                                      unsigned int auiLeafPos, unsigned int auiParentIndex);

        // src: PC_PDB_2019 0x141cb80c0
        void NewRoot(const Key& arKey, uint64_t auiPageIndex)
        {
            uint64_t rootCopyIndex = 0;
            void* rootCopy = 0;
            if (pFPol->AllocatePage(rootCopy, rootCopyIndex)) {
                memcpy_s(rootCopy, PagePolicy::PageBytes, pRoot.pPage, PagePolicy::PageBytes);
                struct ChildHandle { uint64_t v; };
                PagePtr root = pRoot;
                ChildHandle oldRootPage = { rootCopyIndex };
                new (root.pInterior->KeyA) Key(arKey);
                root.pInterior->ChildA[0] = oldRootPage.v;
                root.pInterior->ChildA[1] = auiPageIndex;
                root.pInterior->uiCount = 1;
                ++uiDepth;
            }
        }

        Pager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };

    // src: PC_PDB_2019 0x141cb5840
    template <class Pager, class PagePolicy, unsigned int MaxDepth>
    bool BPTree<Pager, PagePolicy, MaxDepth>::CursorInsertSplitNonRoot(
        Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry,
        unsigned int auiLeafPos, unsigned int auiParentIndex)
    {
        uint64_t uinewPage = 0;
        void* newLeaf = 0;
        if (pFPol->AllocatePage(newLeaf, uinewPage)) {
            Key keysplit;
            unsigned int level = auiParentIndex + 1;
            unsigned int nodeIndex = auiParentIndex;
            unsigned int pending = 1;
            uint64_t splitPage = uinewPage;
            PagePolicy::InsertSplit(static_cast<LeafNode*>(newLeaf), apLeaf, arEntry, auiLeafPos, keysplit);

            for (;;) {
                InteriorNode* node = arCursor.PageA[nodeIndex].pPage.pInterior;
                const unsigned int pos = arCursor.uiPosA[nodeIndex];
                if (Basics::TryInsert(node, keysplit, splitPage, pos)) {
                    pending = 0;
                } else {
                    if (nodeIndex != 0) {
                        const unsigned int parentIndex = nodeIndex - 1;
                        InteriorNode* parent = arCursor.PageA[parentIndex].pPage.pInterior;
                        const unsigned int parentPos = arCursor.uiPosA[parentIndex];
                        if (parentPos + 1 <= parent->uiCount &&
                            Basics::TryOverflowRight(
                                reinterpret_cast<InteriorNode*>(parent->ChildA[parentPos + 1]),
                                node, keysplit, splitPage, pos, parent, parentPos)) {
                            pending = 0;
                        }
                        if (pending && parentPos != 0 &&
                            Basics::TryOverflowLeft(
                                reinterpret_cast<InteriorNode*>(parent->ChildA[parentPos - 1]),
                                node, keysplit, splitPage, pos, parent, parentPos)) {
                            pending = 0;
                        }
                    }

                    if (pending) {
                        void* newInterior = 0;
                        if (pFPol->AllocatePage(newInterior, uinewPage)) {
                            Basics::InsertSplit(static_cast<InteriorNode*>(newInterior), node, keysplit, splitPage, pos);
                            splitPage = uinewPage;
                            level = nodeIndex;
                            --nodeIndex;
                        }
                    }
                }
                if (level == 0) {
                    break;
                }
                if (pending == 0) {
                    return true;
                }
            }

            if (pending) {
                NewRoot(keysplit, splitPage);
            }
            return true;
        }
        return false;
    }

    typedef PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>
        TexturePagePolicy;

    template bool BPTree<BSTextureStreamer::Pager, TexturePagePolicy, 16>::CursorInsertSplitNonRoot(
        Cursor&, TexturePagePolicy::LeafNode*, const TexturePagePolicy::EntryType&,
        unsigned int, unsigned int);
}
}   // namespace f4m_141cb5840

// @f4 0x141cb5bb0
namespace f4m_141cb5bb0 {
// Source: disassembly of 0x141cb5bb0 (and of 0x141cbae70 for TryRemoveAt) + PDB facts: pdb_function names/params,
// pdb_class layouts of BPTree, Cursor, PageEntry, PGFSEDL LeafNode, NativeDesc, TextureDescHeader, TextureHeader,
// ChunkDesc, BSResource::ID / FileID (bstbtreefile.h, bstexturestreamertypes.h, bsgraphicsrenderer_win32.h)

namespace BSStringPool {
class Entry;
}

// BSFixedString.h layout; private copy only to declare the destructor the header does not declare yet
class BSFixedString {
public:
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x00
};

namespace BSResource {
struct FileID {
    unsigned int uiFile;   // 0x00
    unsigned int uiExt;    // 0x04
};

struct ID : public FileID {
    unsigned int uiDir;    // 0x08
};
}

namespace BSGraphics {
struct TextureHeader {
    union {
        unsigned __int64 ui64;          // 0x00
        struct {
            unsigned short uiHeight;    // 0x00
            unsigned short uiWidth;     // 0x02
            unsigned char uiMipCount;   // 0x04
            unsigned char uiFormat;     // 0x05
            unsigned char uiFlags;      // 0x06
            unsigned char uiTilemode;   // 0x07
        };
    };
};
}

namespace BSTextureStreamer {
struct ChunkDesc {
    unsigned __int64 uiDataFileOffset;   // 0x00
    unsigned int uiSize;                 // 0x08
    unsigned int uiUncompressedSize;     // 0x0c
    unsigned short usMipFirst;           // 0x10
    unsigned short usMipLast;            // 0x12
};

struct TextureDescHeader {
    BSResource::ID ID;                // 0x00
    unsigned char ucDataFileIndex;    // 0x0c
    unsigned char ucChunkCount;       // 0x0d
    unsigned short usChunkOffset;     // 0x0e
};

template <class T>
struct NativeDesc : public TextureDescHeader {
    const NativeDesc& operator=(const NativeDesc& arRHS);

    T Info;                     // 0x10
    ChunkDesc ChunkA[4];        // 0x18
    BSFixedString StreamName;   // 0x78
};
}

namespace BSBTreeFile {
class MemoryPager {
public:
    unsigned int uiPageSize;   // 0x00
};

template <class Key, unsigned int PageSize>
struct PageBasics {
};

template <class Value, class Key, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    struct LeafNode {
        Value EntryA[PageSize / sizeof(Value) - 2];   // 0x000
    };

    // @f4-second-body 0x141cbae70
    // Q14: __forceinline, the game inlines this body here and keeps an out-of-line copy too
    static __forceinline bool TryRemoveAt(LeafNode* __restrict apNode, Value& arPrev, unsigned int auiPos, unsigned int& aruiUnderflow)
    {
        // a leaf page keeps its entry count in the page's last word, top bit set
        bool bResult = false;
        unsigned int uiCount = ((unsigned int*)apNode)[PageSize / 4 - 1] & 0x7FFFFFFF;
        if (auiPos < uiCount) {
            unsigned int uiNewCount = uiCount - 1;
            // Q14: the copy-out comes before the entry pointer local, which gives the game's register choice
            arPrev = apNode->EntryA[auiPos];
            Value* pEntry = &apNode->EntryA[auiPos];
            pEntry->~Value();
            unsigned int uiMove = uiNewCount - auiPos;
            if (uiMove) {
                memmove_s(pEntry, uiMove * (unsigned int)sizeof(Value), pEntry + 1, uiMove * (unsigned int)sizeof(Value));
            }
            ((unsigned int*)apNode)[PageSize / 4 - 1] = uiNewCount | 0x80000000;
            aruiUnderflow = uiNewCount < (PageSize / sizeof(Value) - 2) / 2;
            bResult = true;
        }
        return bResult;
    }
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree : public Policy {
public:
    class PagePtr {
    public:
        union {
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;                    // 0x00
            unsigned __int64 uiPageIndex;     // 0x08
        };

        PageEntry PageA[Depth];   // 0x000
        unsigned int uiPosA[Depth];   // 0x100
        unsigned int uiDepth;     // 0x140
    };

    bool CursorRemoveAt(Cursor& arCursor, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arPrev);

private:
    bool CursorUnderflow(Cursor& arCursor, typename Policy::LeafNode* apLeaf, unsigned int auiParentIndex);

    Pager* pFPol;                         // 0x00
    PagePtr pRoot;                        // 0x08
    unsigned __int64 uiRootPageIndex;     // 0x10
    unsigned int uiActive;                // 0x18
    unsigned int uiDepth;                 // 0x1c
};
}

namespace BSTextureStreamer {
class Pager : public BSBTreeFile::MemoryPager {
};
}

typedef BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16> TextureTree;  // src: reasoned (short name for the target tree instance, disasm 0x141cb5bb0)

// src: PC_PDB_2019 0x141cb5bb0
template <>
bool TextureTree::CursorRemoveAt(Cursor& arCursor, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arPrev)
{
    bool bResult = false;
    if (arCursor.uiDepth == uiDepth) {
        unsigned int uiLevel = arCursor.uiDepth - 1;
        unsigned int uiUnderflow = 0;
        PagePtr pPage = arCursor.PageA[uiLevel].pPage;
        bResult = TryRemoveAt(pPage.pLN, arPrev, arCursor.uiPosA[uiLevel], uiUnderflow);
        // Q14: compared with true, as the game's cmp against 1 shows
        if (bResult == true) {
            --uiActive;
            if (uiUnderflow) {
                if (uiLevel) {
                    bResult = CursorUnderflow(arCursor, pPage.pLN, uiLevel - 1);
                } else if (!(((unsigned int*)pPage.pLN)[4096 / 4 - 1] & 0x7FFFFFFF)) {
                    ((unsigned int*)pRoot.pLN)[4096 / 4 - 1] = 0x80000000;
                    uiDepth = 1;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_141cb5bb0

// @f4 0x141cb5d00
namespace f4m_141cb5d00 {
namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };

}

namespace BSGraphics
{
    struct TextureHeader;
}

namespace BSTextureStreamer
{
    class Pager;
    template <class T> struct NativeDesc;
}

namespace BSBTreeFile
{
    template <class TKey, unsigned int PAGE_SIZE>
    struct PageBasics
    {
        struct InteriorNode
        {
            TKey KeyA[204];
            void* ChildA[205];
            uint32_t uiReserved;
            uint32_t uiKeyCount;
        };
    };

    template <class TEntry, class TKey, unsigned int PAGE_SIZE>
    struct PGFSEDL
    {
        typedef typename PageBasics<TKey, PAGE_SIZE>::InteriorNode InteriorNode;

        struct LeafNode;

        static bool BalancedInsert(
            LeafNode* __restrict apLeft,
            LeafNode* __restrict apRight,
            LeafNode* __restrict apLeaf,
            const TEntry& arEntry,
            unsigned int auiLeafPos,
            InteriorNode* __restrict apParent,
            unsigned int auiParentPos,
            unsigned int& aruiDirtyMask);
    };

    template <class TPager, class TPageLayout, unsigned int MAX_DEPTH>
    class BPTree : public TPageLayout
    {
    public:
        typedef typename TPageLayout::LeafNode LeafNode;
        typedef typename TPageLayout::InteriorNode InteriorNode;

        struct PagePtr
        {
            PagePtr() : pPage(0) {}
            PagePtr(void* apPage) : pPage(apPage) {}
            void* pPage;
        };

        struct Cursor
        {
            struct PageEntry
            {
                InteriorNode* pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MAX_DEPTH];
            unsigned int uiPosA[MAX_DEPTH];
            unsigned int uiDepth;
        };

    private:
        bool CursorTrySiblingOverflow(
            const Cursor& arCursor,
            LeafNode* apLeaf,
            const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arEntry,
            unsigned int auiLeafPos,
            unsigned int auiParentIndex) const;

        TPager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };
}

// src: PC_PDB_2019 0x141cb5d00
template <>
bool BSBTreeFile::BPTree<
    BSTextureStreamer::Pager,
    BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>,
    16>::CursorTrySiblingOverflow(
    const Cursor& arCursor,
    LeafNode* apLeaf,
    const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arEntry,
    unsigned int auiLeafPos,
    unsigned int auiParentIndex) const
{
    InteriorNode* pParent = arCursor.PageA[auiParentIndex].pPage;
    PagePtr kLeft;
    PagePtr kRight;
    unsigned int uiParentPos = arCursor.uiPosA[auiParentIndex];

    unsigned int uiSiblings = (uiParentPos != 0)
        ? (kLeft.pPage = pParent->ChildA[uiParentPos - 1], true)
        : false;
    uiSiblings += (uiParentPos + 1 <= pParent->uiKeyCount)
        ? (kRight.pPage = pParent->ChildA[uiParentPos + 1], true)
        : false;
    if (uiSiblings != 0)
    {
        unsigned int uidirtyMask;
        return BalancedInsert(
            static_cast<LeafNode*>(kLeft.pPage),
            static_cast<LeafNode*>(kRight.pPage),
            apLeaf,
            arEntry,
            auiLeafPos,
            pParent,
            uiParentPos,
            uidirtyMask);
    }

    return false;
}
}   // namespace f4m_141cb5d00

// @f4 0x141cb5db0
namespace f4m_141cb5db0 {
namespace BSResource {
struct ID {
    unsigned int uiRaw;
    unsigned int unk04;
    unsigned int unk08;
};
}

namespace BSGraphics {
struct TextureHeader {
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiMipLevels;
};
}

namespace BSTextureStreamer {
template <class T>
struct NativeDesc {
    T Header;
    void* pValue;
};
}

namespace BSBTreeFile {
class MemoryPager {
public:
    void DeallocatePage(void* apPage);
};

template <class TKey, unsigned int uiPageSize>
struct PageBasics {
    enum {
        kPageSize = uiPageSize,
        kKeyCount = (uiPageSize - 32) / (sizeof(TKey) + sizeof(unsigned __int64))
    };
    struct InteriorNode {
        TKey KeyA[kKeyCount];
        __declspec(align(16)) unsigned __int64 uiPageIndexA[kKeyCount + 1];
    };
    static unsigned int* QFlagsAddr(void* apPage)
    {
        return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(apPage) + uiPageSize -
                                               sizeof(unsigned int));
    }
    static const unsigned int* QFlagsAddr(const void* apPage)
    {
        return reinterpret_cast<const unsigned int*>(reinterpret_cast<const unsigned char*>(apPage) +
                                                     uiPageSize - sizeof(unsigned int));
    }
    static unsigned int QActiveCount(const InteriorNode* apNode) { return *QFlagsAddr(apNode); }
    static void SetActiveCount(InteriorNode* apNode, unsigned int auiCount) { *QFlagsAddr(apNode) = auiCount; }
    static InteriorNode* Underflow(InteriorNode* __restrict apLeft, InteriorNode* __restrict apRight, InteriorNode* __restrict apNode,
                                   unsigned int auiPos, InteriorNode* __restrict apParent,
                                   unsigned int auiParentPos, unsigned int& aruiDirtyMask);
    static void ShiftLeft(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class TEntry, class TKey, unsigned int uiPageSize>
struct PGFSEDL : public PageBasics<TKey, uiPageSize> {
    typedef PageBasics<TKey, uiPageSize> TPageBasics;
    struct LeafNode {
        TEntry EntryA[(uiPageSize - 32) / sizeof(TEntry)];
    };
    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                               typename TPageBasics::InteriorNode* __restrict apParent, unsigned int auiPos,
                               unsigned int& aruiDirtyMask);
};

template <class TFPol, class TPolicy, int iMaxDepth>
class BPTree : public TPolicy {
public:
    class PagePtr {
    public:
        PagePtr() : pV(0) {}
        PagePtr(void* apPage) : pV(apPage) {}
        PagePtr(typename TPolicy::LeafNode* apLeafNode) : pLN(apLeafNode) {}
        PagePtr(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) : pIN(apInteriorNode) {}
        ~PagePtr() {}
        operator typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator const typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator typename TPolicy::LeafNode*() const { return pLN; }
        operator const typename TPolicy::LeafNode*() const { return pLN; }
        operator void*() const { return pV; }
        operator const void*() const { return pV; }
        operator bool() const { return pV != 0; }
        bool operator!() const { return pV == 0; }
        const PagePtr& operator=(void* apPage) { pV = apPage; return *this; }
        const PagePtr& operator=(typename TPolicy::LeafNode* apLeafNode) { pLN = apLeafNode; return *this; }
        const PagePtr& operator=(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode)
        {
            pIN = apInteriorNode;
            return *this;
        }
        bool operator==(const typename TPolicy::LeafNode* apLeafNode) const { return pLN == apLeafNode; }
        bool operator==(const typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) const
        {
            return pIN == apInteriorNode;
        }
        bool operator==(const void* apPage) const { return pV == apPage; }
        bool operator==(const PagePtr& arPagePtr) const { return pV == arPagePtr.pV; }
        union {
            typename TPolicy::TPageBasics::InteriorNode* pIN;
            typename TPolicy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            union {
                unsigned __int64 uiPageIndex;
                struct {
                    unsigned int uiLow;
                    unsigned int uiHigh;
                };
            };
        };
        PageEntry PageA[iMaxDepth];
        unsigned int uiPosA[iMaxDepth];
        unsigned int uiDepth;
    };

private:
    bool GetLeftSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                        unsigned int auiPos) const
    {
        if (auiPos != 0) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos - 1]);
            return true;
        }
        return false;
    }
    bool GetRightSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                         unsigned int auiPos) const
    {
        if (auiPos + 1 <= TPolicy::TPageBasics::QActiveCount(apParent)) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos + 1]);
            return true;
        }
        return false;
    }
    unsigned int GetSiblings(PagePtr& arpLeft, PagePtr& arpRight,
                             const typename TPolicy::TPageBasics::InteriorNode* apParent,
                             unsigned int auiPos) const
    {
        return GetLeftSibling(arpLeft, apParent, auiPos) + GetRightSibling(arpRight, apParent, auiPos);
    }

    bool CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf, unsigned int auiParentIndex);

public:
    TFPol* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

// src: PC_PDB_2019 0x141cb5db0
template <class TFPol, class TPolicy, int iMaxDepth>
bool BPTree<TFPol, TPolicy, iMaxDepth>::CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf,
                                                       unsigned int auiParentIndex)
{
    typedef typename TPolicy::TPageBasics TPageBasics;
    typedef typename TPageBasics::InteriorNode InteriorNode;

    PagePtr apNode = apLeaf;
    InteriorNode* apParent = arCursor.PageA[auiParentIndex].pPage;
    unsigned int uiChildPos;
    unsigned int uiPos = arCursor.uiPosA[auiParentIndex];
    PagePtr pleft;
    PagePtr pright;
    unsigned int uiSiblings = uiPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos - 1]), true) : false;
    uiSiblings += uiPos + 1 <= TPageBasics::QActiveCount(apParent)
                      ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos + 1]), true)
                      : false;
    if (uiSiblings != 0) {
        unsigned int uidirtyMask;
        PagePtr pPage = TPolicy::Underflow(pleft, pright, apLeaf, apParent, uiPos, uidirtyMask);
        unsigned int uiParentPos = uiPos;
        unsigned int uiLevel = auiParentIndex + 1;
        unsigned int bDone = 0;

        do {
            if (!pPage)
                return true;

            uiChildPos = uiParentPos;
            if (pPage == apNode) {
                arCursor.PageA[uiLevel].pPage = (void*)0;
                arCursor.PageA[uiLevel].uiPageIndex = 0;
                arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
            } else if (pPage == pright) {
                uiChildPos = uiParentPos + 1;
            }

            pFPol->DeallocatePage(pPage);
            pleft = PagePtr();
            pright = PagePtr();
            apNode = apParent;

            if (auiParentIndex != 0) {
                if (TPageBasics::QActiveCount(apParent) > 102) {
                    unsigned int uiCount = TPageBasics::QActiveCount(apParent) - 1;
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount);
                    TPageBasics::SetActiveCount(apParent, uiCount);
                    return true;
                }
                --auiParentIndex;
                uiParentPos = arCursor.uiPosA[auiParentIndex];
                apParent = arCursor.PageA[auiParentIndex].pPage;
                uiSiblings = uiParentPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos - 1]), true) : false;
                uiSiblings += uiParentPos + 1 <= TPageBasics::QActiveCount(apParent)
                                  ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos + 1]), true)
                                  : false;
                if (uiSiblings != 0)
                    pPage = TPageBasics::Underflow(pleft, pright, static_cast<InteriorNode*>(apNode), uiChildPos,
                                                   apParent, uiParentPos, uidirtyMask);
                --uiLevel;
            } else {
                unsigned int uiCount = TPageBasics::QActiveCount(apParent);
                if (uiCount > 1) {
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount - 1);
                    TPageBasics::SetActiveCount(apParent, uiCount - 1);
                } else {
                    PagePtr pnewRoot = reinterpret_cast<void*>(apParent->uiPageIndexA[0]);
                    memcpy_s(pRoot, 4096, pnewRoot, 4096);
                    pFPol->DeallocatePage(pnewRoot);
                    // Keep the null sibling available across the cursor shift (L0339).
                    pright = PagePtr();
                    bDone = 1;
                    unsigned int i = uiDepth - 1;
                    while (i > 1) {
                        unsigned int prev = i - 1;
                        arCursor.uiPosA[prev] = arCursor.uiPosA[i];
                        arCursor.PageA[prev].pPage = arCursor.PageA[i].pPage;
                        arCursor.PageA[prev].uiPageIndex = arCursor.PageA[i].uiPageIndex;
                        i = prev;
                    }
                    uiLevel = uiDepth - 1;
                    arCursor.PageA[uiLevel].pPage = (void*)0;
                    // L0236: clear both halves so VC2012 can share the zero before combining stores.
                    arCursor.PageA[uiLevel].uiLow = 0;
                    arCursor.PageA[uiLevel].uiHigh = 0;
                    arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
                    uiDepth = uiLevel;
                }
                pPage = pright;
            }
        } while (!bDone);
        return true;
    }
    return false;
}
}

namespace BSTextureStreamer {
class Pager : public BSBTreeFile::MemoryPager {};
}

template class BSBTreeFile::BPTree<BSTextureStreamer::Pager,
                                   BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,
                                                        BSResource::ID, 4096>,
                                   16>;
}   // namespace f4m_141cb5db0
