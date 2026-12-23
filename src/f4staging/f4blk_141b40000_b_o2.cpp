// src/f4staging/f4blk_141b40000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include <atomic>

// @f4 0x141b4b560
namespace f4m_141b4b560 {
namespace BSSystemFileStreamer {

struct ControlRequest;

namespace ControlRequestTree {
    // src: PC_PDB_2019 (class key)
    struct Node {
        ControlRequest* pChildren[3];
        unsigned __int64 uiColor;
    };

    // The file tree's key: an offset within a file.  src: PC_PDB_2019 (class key; field order from the code)
    struct FileKey {
        unsigned __int64 uiOffset;    // 0x00
        unsigned int uiID;            // 0x08
    };
}

// src: PC_PDB_2019 (layout)
struct ControlRequest {
    ControlRequestTree::Node TRPrio;  // 0x00
    ControlRequestTree::Node TRFile;  // 0x20
    void* pEventFlag;                 // 0x40
    unsigned __int64 uiSize;          // 0x48
    unsigned __int64 uiOffset;        // 0x50
    ControlRequest* pLeft;            // 0x58
    ControlRequest* pRight;           // 0x60
    const void* pFile;                // 0x68
    volatile unsigned int* puiSignal; // 0x70
    unsigned __int64* puiRead;        // 0x78
    void* pDest;                      // 0x80
    unsigned int uiID;                // 0x88
    unsigned int uiPriority;          // 0x8c
    unsigned int ArrivalID;           // 0x90
    bool bCache;                      // 0x94
    bool bFileTreeNode;               // 0x95
};

// BSTIntrusiveRBTree<ControlRequest, ControlRequestTree::FileKey, ControlRequestTree::FileAccess>::Search
ControlRequest* FUN_141b4e000(ControlRequest* apRoot, const ControlRequestTree::FileKey& arKey);

// src: PC_PDB_2019 (layout of the fields this function uses)
class Streamer {
public:
    ControlRequest* FindBestRequest(unsigned int aLastID, unsigned __int64 aLastFileOffset);

    char acUnknown[0x248];                // 0x000 (fields not needed here)
    ControlRequest* pActiveControl;       // 0x248
    ControlRequest* pPrioTree;            // 0x250
    ControlRequest* pLowestPrio;          // 0x258
    ControlRequest* pFileTree;            // 0x260
};

// The request to serve next: keep reading the same file near the last offset when that request is as urgent as the
// most urgent one, else start that one's file from the beginning.
// src: PC_PDB_2019 0x141b4b560
ControlRequest* Streamer::FindBestRequest(unsigned int aLastID, unsigned __int64 aLastFileOffset)
{
    ControlRequest* pBest = pLowestPrio;
    if (pBest) {
        ControlRequestTree::FileKey key;
        key.uiID = aLastID;
        key.uiOffset = aLastFileOffset;
        ControlRequest* pNext = FUN_141b4e000(pFileTree, key);
        if (pNext && pNext->uiID == aLastID
            && (pNext->uiPriority == pBest->uiPriority || pNext->uiOffset - aLastFileOffset < 0x10000)) {
            pBest = pNext;
        } else {
            aLastID = pBest->uiID;   // Q14: the parameter is reused for the second search, as the game's register use shows
            key.uiID = aLastID;
            key.uiOffset = 0;
            ControlRequest* pFirst = FUN_141b4e000(pFileTree, key);
            if (pFirst->uiID == aLastID && pFirst->uiPriority == pBest->uiPriority)
                pBest = pFirst;
        }
    }
    pActiveControl = pBest;
    return pBest;
}

} // namespace BSSystemFileStreamer
}   // namespace f4m_141b4b560

// @f4 0x141b4b640
namespace f4m_141b4b640 {
// Cache entry of the system file streamer. // src: PDB 1.10.155
struct StreamerEntry
{
    void* pLeft;            // 0x00
    void* pRight;           // 0x08
    uint64_t uiPageNo;      // 0x10
    uint64_t uiTotalBytes;  // 0x18
    void** ppTableSlot;     // 0x20
    void* pBuffer;          // 0x28
    void* pWaiting;         // 0x30
    uint64_t uiFileVersion; // 0x38
    void* pReloadRight;     // 0x40
    uint32_t uiID;          // 0x48
    uint32_t uiBusy;        // 0x4C
    uint32_t PinCtrl;       // 0x50
    uint32_t Referenced;    // 0x54
    uint32_t IsHot;         // 0x58
};

// Streamer state used by the cache lookup. // src: PDB 1.10.155
struct StreamerState
{
    char Reserved[0x1F8];
    StreamerEntry** CacheTable;      // 0x1F8
    StreamerEntry* pAlloc;           // 0x200
    StreamerEntry* pAllocEnd;        // 0x208
    StreamerEntry* pTombstone;       // 0x210
    StreamerEntry** ppTombstoneSlot; // 0x218
};

// Finds the cache slot for a file/page pair, reusing a free slot if present. // src: PDB 1.10.155
StreamerEntry** FUN_141b4b640(StreamerState* streamer, unsigned int auiID, uint64_t auiPageNo)
{
    StreamerEntry** result = nullptr;
    if (auiID == 0xFFFFFFFFu)
        return streamer->ppTombstoneSlot;

    char found = 0;
    uint64_t index = auiPageNo & 0x3FFF;
    uint64_t count = 0x4000;
    do
    {
        if (found)
            return result;

        StreamerEntry* entry = streamer->CacheTable[index];
        if (entry == nullptr)
        {
            if (result == nullptr)
                result = &streamer->CacheTable[index];
            found = true;
        }
        else if (entry == streamer->pTombstone)
        {
            if (result == nullptr)
                result = &streamer->CacheTable[index];
        }
        else if (entry->uiID == auiID && entry->uiPageNo == auiPageNo)
        {
            result = &streamer->CacheTable[index];
            found = true;
        }
        index = (5 * index + 1) & 0x3FFF;
    } while (--count);

    return result;
}
}   // namespace f4m_141b4b640

// @f4 0x141b4b710
namespace f4m_141b4b710 {
extern "C" __declspec(dllimport) void *__stdcall
VirtualAlloc(void *, size_t, unsigned long, unsigned long);
extern BSFixedString DAT_145be7dc8;
extern void FUN_141b10930(BSReadWriteLock *);
extern void FUN_141b10bf0(BSReadWriteLock *);
template <class T> class BSTAtomicValue {
public:
  T Value;
  long *interlocked() { return reinterpret_cast<long *>(&Value); }
};
namespace BSSystemFileStreamer {
struct ControlRequest;
struct Entry {
  Entry *pLeft, *pRight;
  unsigned __int64 uiPageNo;
  unsigned __int64 uiTotalBytes;
  Entry **ppTableSlot;
  void *pBuffer;
  ControlRequest *pWaiting;
  unsigned __int64 uiFileVersion;
  Entry *pReloadRight;
  unsigned uiID;
  volatile unsigned uiBusy;
  BSTAtomicValue<unsigned> PinCtrl;
  BSTAtomicValue<unsigned> Referenced;
  unsigned IsHot;
  void unlock() {
    long observed = PinCtrl.Value, old;
    do {
      old = observed;
      observed = _InterlockedCompareExchange(PinCtrl.interlocked(),
                                             old + 0x80000000U, old);
    } while (observed != old);
  }
  Entry *acquire(Entry *const &pTombstone) {
    Entry *result = 0;
    if (_InterlockedCompareExchange(PinCtrl.interlocked(), 0x80000000U, 0) ==
        0) {
      if (!uiTotalBytes ||
          _InterlockedIncrement(Referenced.interlocked()) == 1) {
        *ppTableSlot = pTombstone;
        result = this;
      } else
        unlock();
    }
    return result;
  }
};
struct Streamer {
  static const size_t pageSize = 64 * 1024;
  void *vtable;
  char RegisteredPaths[0x30];
  BSTArray<unsigned __int64, BSTArrayHeapAllocator> FileVersionA;
  BSReadWriteLock FileVersionProtect;
  char Control[0x60], PhysicalRead[0x60];
  char threadState[0x1f0 - 0x118];
  Entry *Entries;
  Entry **CacheTable;
  Entry *pAlloc, *pAllocEnd, *pTombstone;
  Entry **ppTombstoneSlot;
  Entry *pOldestEntry, *pOldestHot;
  void *pPageMemAddr;
  char *pPageMemAlloc;
  char *pPageMemEnd;
  ControlRequest *pActiveControl, *pPrioTree, *pLowestPrio, *pFileTree;
  unsigned uiCurrentID, ThreadEventTls;
  unsigned HotEntryCount;

private:
  void MakeHot(Entry *);

public:
  static void append(Entry *&head, Entry *p) {
    if (head) {
      p->pRight = head;
      p->pLeft = head->pLeft;
      head->pLeft->pRight = p;
      head->pLeft = p;
    } else {
      p->pRight = p;
      p->pLeft = p;
      head = p;
    }
  }
  static void unlink(Entry *&head, Entry *p) {
    Entry *pRight = p->pRight;
    if (pRight == p)
      head = 0;
    else {
      if (p == head)
        head = pRight;
      pRight->pLeft = p->pLeft;
      p->pLeft->pRight = pRight;
    }
  }

private:
  Entry *GetEntry(unsigned, unsigned __int64, Entry **);
};
// src: PC_PDB_2019 0x141b4b710
Entry *Streamer::GetEntry(unsigned aID, unsigned __int64 aPageNo,
                          Entry **appTableSlot) {
  Entry *page = 0;
  if (aID != ~0U) {
    if (pAlloc < pAllocEnd) {
      DAT_145be7dc8.QString();
      if (VirtualAlloc(pPageMemAlloc, pageSize, 0x1000, 4)) {
        page = pAlloc++;
        void **buffer = &page->pBuffer;
        *buffer = pPageMemAlloc;
        page->PinCtrl.Value = 0x80000000U;
        page->pLeft = page->pRight = 0;
        pPageMemAlloc += pageSize;
      }
    }
    if (!page) {
      Entry *scan = pOldestEntry;
      do {
        if (HotEntryCount > 2048) {
          Entry *old = pOldestHot;
          unlink(pOldestHot, old);
          page = old->acquire(pTombstone);
          --HotEntryCount;
          old->IsHot = 0;
          if (page)
            break;
          _InterlockedExchange(old->Referenced.interlocked(), 0);
          if (scan) {
            old->pRight = scan;
            old->pLeft = scan->pLeft;
            scan->pLeft->pRight = old;
            scan->pLeft = old;
          } else {
            old->IsHot = 0;
            if (!old->uiTotalBytes)
              MakeHot(old);
            else
              append(pOldestEntry, old);
          }
        }
        if (scan) {
          page = scan->acquire(pTombstone);
          if (page) {
            unlink(pOldestEntry, page);
            pOldestEntry = page->pRight;
            break;
          }
          _InterlockedExchange(scan->Referenced.interlocked(), 0);
          scan = scan->pRight;
        }
      } while (scan != pOldestEntry);
      if (page) {
        page->pRight = 0;
        page->pLeft = 0;
      }
    }
    if (page) {
      page->uiPageNo = aPageNo;
      page->ppTableSlot = appTableSlot;
      page->uiID = aID;
      page->pWaiting = 0;
      page->uiTotalBytes = 0;
      page->uiBusy = 1;
      BSReadWriteLock *lock = &FileVersionProtect;
      FUN_141b10930(lock);
      unsigned __int64 version =
          static_cast<unsigned __int64 *>(FileVersionA.data)[aID];
      if (lock)
        FUN_141b10bf0(lock);
      page->uiFileVersion = version;
      page->Referenced.Value = page->IsHot = 0;
      _mm_mfence();
      *appTableSlot = page;
      page->unlock();
    }
  }
  return page;
}
} // namespace BSSystemFileStreamer
}   // namespace f4m_141b4b710

// @f4 0x141b4ba50
namespace f4m_141b4ba50 {
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

struct ScopedReadLock_141b4ba50
{
    ScopedReadLock_141b4ba50(void* lock) : held(lock)
    {
        FUN_141b10930(lock);
    }

    ~ScopedReadLock_141b4ba50()
    {
        if (held != 0)
            FUN_141b10bf0(held);
    }

    void* held;
};

struct LookupTable_141b4ba50
{
    char pad00[0x38];
    void** entries;
};

struct Owner_141b4ba50
{
    char pad00[0x38];
    void** entries;
    char pad40[0x10];
    void* lock;
};

void* FUN_141b4ba50(Owner_141b4ba50* self, uint32_t index)
{
    ScopedReadLock_141b4ba50 guard(&self->lock);

    return self->entries[index];
}
}   // namespace f4m_141b4ba50

// @f4 0x141b4baa0
namespace f4m_141b4baa0 {
// BSTScatterTableEntry<BSFixedString, uint>: one slot of the hash table.
struct BSFixedStringUintEntry {
    void* key;
    uint32_t value;
    BSFixedStringUintEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values uint: the counts of a hash table.
struct BSFixedStringUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringUintEntry* GetNewEntry(BSFixedStringUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringUintEntry* BSFixedStringUintEntryKernel::GetNewEntry(BSFixedStringUintEntry* entries)
{
    BSFixedStringUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141b4baa0

// @f4 0x141b4bb10
namespace f4m_141b4bb10 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt18(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[1]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[0]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[0]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[3] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[0] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[3] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_141b4bb10

// @f4 0x141b4bb80
namespace f4m_141b4bb80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: reasoned layout: a TLS slot index at +0x26c
struct Context_141b4bb80 {
    char unk000[0x26c];
    unsigned long tlsIndex;  // 26c
};

// src: Windows import (TlsGetValue); this thread value for the context TLS slot. Name unknown.
void* FUN_141b4bb80(const Context_141b4bb80* context)
{
    return TlsGetValue(context->tlsIndex);
}
}   // namespace f4m_141b4bb80

// @f4 0x141b4bb90
namespace f4m_141b4bb90 {
extern "C" uint64_t FUN_141b4bb90(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141b4bb90

// @f4 0x141b4bbb0
namespace f4m_141b4bbb0 {
// src: reasoned; atomically increments the 64-bit counter and returns the new value. Name unknown.
long long FUN_141b4bbb0(volatile long long* counter)
{
    return _InterlockedIncrement64(counter);
}
}   // namespace f4m_141b4bbb0

// @f4 0x141b4bbc0
namespace f4m_141b4bbc0 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_141b4bbc0(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_141b4bbc0

// @f4 0x141b4bbe0
namespace f4m_141b4bbe0 {

// src: PC_PDB_2019 0x141b4bbe0
struct BSEventFlag;
struct BSSystemFile;

namespace BSSystemFileStreamer
{
    struct ControlRequest;
    namespace ControlRequestTree
    {
        struct FileKey
        {
            uint64_t uiOffset;
            unsigned int uiID;
        };
        struct FileAccess;
        // src: reasoned from the two child links, root reference, and tagged parent.
        struct Node
        {
            ControlRequest* pLeft;
            ControlRequest* pRight;
            ControlRequest** ppTreeRoot;
            uintptr_t parentAndColor;
        };
    }

    struct ControlRequest
    {
        ControlRequestTree::Node TRPrio;
        ControlRequestTree::Node TRFile;
        BSEventFlag* pEventFlag;
        uint64_t uiSize;
        uint64_t uiOffset;
        ControlRequest* pLeft;
        ControlRequest* pRight;
        const BSSystemFile* pFile;
        volatile unsigned int* puiSignal;
        uint64_t* puiRead;
        void* pDest;
        unsigned int uiID;
        unsigned int uiPriority;
        unsigned int ArrivalID;
        bool bCache;
        bool bFileTreeNode;
    };
}

template<class T, class Key, class Access>
class BSTIntrusiveRBTree
{
public:
    static void Insert(T*& arpTreeRoot, T* apInsertNode, T*& arpCurrent);

private:
    struct LeftRight;
    struct RightLeft;

    template<class Direction>
    static bool ResolveInsertUpwards(T*&, T*&, T*&, T*);
};

using BSSystemFileStreamer::ControlRequest;
namespace ControlRequestTree = BSSystemFileStreamer::ControlRequestTree;

// A duplicate sets arpCurrent. Otherwise retain the parent for linking and rebalancing.
static __forceinline bool FindParent(ControlRequest*& parent, ControlRequest*& rebalanceParent,
    ControlRequest*& arpCurrent, ControlRequest* pnode, ControlRequest* apInsertNode, unsigned int uiID)
{
    unsigned __int64 uiOffset = apInsertNode->uiOffset;
    bool found = false;
    while (true)
    {
        parent = pnode;
        unsigned int uiNodeID = pnode->uiID;
        unsigned __int64 uiNodeOffset = pnode->uiOffset;

        rebalanceParent = parent;

        bool isLess = ((uiID == uiNodeID) & (uiOffset < uiNodeOffset)) | (uiID < uiNodeID); // Q14: Keep both key comparisons eager.

        if (isLess)
        {
            pnode = pnode->TRFile.pLeft;
        }
        else
        {
            bool isGreater = ((uiID == uiNodeID) & (uiOffset > uiNodeOffset)) | (uiID > uiNodeID); // Q14: Keep both key comparisons eager.

            if (isGreater)
            {
                pnode = pnode->TRFile.pRight;
            }
            else
            {
                arpCurrent = pnode;
                found = true;
            }
        }

        if (!pnode)
            break;
        if (found)
            return true;
    }
    return found;
}

// src: PC_PDB_2019 0x141b4bbe0
template<>
void BSTIntrusiveRBTree<ControlRequest, ControlRequestTree::FileKey, ControlRequestTree::FileAccess>::Insert(
    ControlRequest*& arpTreeRoot, ControlRequest* apInsertNode, ControlRequest*& arpCurrent)
{
    ControlRequest* pnode = arpTreeRoot;
    ControlRequest* rebalanceParent;

    if (!arpTreeRoot)
    {
        apInsertNode->TRFile.pLeft = nullptr;
        apInsertNode->TRFile.pRight = nullptr;
        // Q14: Bind the tagged parent and root link before writing them.
        uintptr_t* taggedParent = &apInsertNode->TRFile.parentAndColor;
        ControlRequest*** treeLink = &apInsertNode->TRFile.ppTreeRoot;
        *taggedParent = 1;
        *treeLink = &arpTreeRoot;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    unsigned int uiID = apInsertNode->uiID;
    unsigned __int64 uiOffset = apInsertNode->uiOffset;
    ControlRequest* parent;
    bool found = FindParent(parent, rebalanceParent, arpCurrent, pnode, apInsertNode, uiID);
    if (found)
        return;

    ControlRequest* pcurrent = apInsertNode;
    apInsertNode->TRFile.pLeft = nullptr;
    apInsertNode->TRFile.pRight = nullptr;
    apInsertNode->TRFile.parentAndColor = reinterpret_cast<uintptr_t>(parent) & ~uintptr_t(1);
    // Q14: Use the same root link as in the empty-tree case.
    ControlRequest*** treeLink = &apInsertNode->TRFile.ppTreeRoot;
    *treeLink = &arpTreeRoot;

    // File keys sort by ID, then offset.
    const ControlRequestTree::FileKey parentKey = {parent->uiOffset, parent->uiID}; // Q14: Preserve the final comparison order.
    bool isBefore = ((uiID == parentKey.uiID) & (uiOffset < parentKey.uiOffset)) | (uiID < parentKey.uiID); // Q14: Keep both key comparisons eager.

    if (isBefore)
    {
        parent->TRFile.pLeft = apInsertNode;
    }
    else
    {
        parent->TRFile.pRight = apInsertNode;
    }

    // The low bit of the parent word is set on black nodes.
    if (~parent->TRFile.parentAndColor & 1) // Q14: Complement the color word before testing its low bit.
    {
        while (true)
        {
            ControlRequest* grandparent = reinterpret_cast<ControlRequest*>(parent->TRFile.parentAndColor & ~uintptr_t(1));
            bool resolved = parent == grandparent->TRFile.pLeft
                ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, pcurrent, rebalanceParent, grandparent)
                : ResolveInsertUpwards<RightLeft>(arpTreeRoot, pcurrent, rebalanceParent, grandparent);
            if (resolved)
            {
                break;
            }
            parent = rebalanceParent;
        }
    }

    arpCurrent = apInsertNode;
}
}   // namespace f4m_141b4bbe0

// @f4 0x141b4bd50
namespace f4m_141b4bd50 {
namespace BSSystemFileStreamer
{
    struct ControlRequest;
}

struct RequestNode
{
    BSSystemFileStreamer::ControlRequest* pLeft;
    BSSystemFileStreamer::ControlRequest* pRight;
    BSSystemFileStreamer::ControlRequest** volatile ppRoot;
    unsigned __int64 ParentAndBlack;
};

namespace BSSystemFileStreamer
{
    struct ControlRequest
    {
        RequestNode TRPrio;
        RequestNode TRFile;
        void* pEventFlag;
        unsigned __int64 uiSize;
        unsigned __int64 uiOffset;
        ControlRequest* pLeft;
        ControlRequest* pRight;
        void* pFile;
        volatile unsigned int* puiSignal;
        unsigned __int64* puiRead;
        void* pDest;
        unsigned int uiID;
        unsigned int uiPriority;
        unsigned int ArrivalID;
        bool bCache;
        bool bFileTreeNode;
    };
}

extern "C"
{
    bool FUN_141b49340(BSSystemFileStreamer::ControlRequest*& arpTreeRoot,
                       BSSystemFileStreamer::ControlRequest*& pcurrent,
                       BSSystemFileStreamer::ControlRequest*& pparent,
                       BSSystemFileStreamer::ControlRequest* apNode);
    bool FUN_141b495c0(BSSystemFileStreamer::ControlRequest*& arpTreeRoot,
                       BSSystemFileStreamer::ControlRequest*& pcurrent,
                       BSSystemFileStreamer::ControlRequest*& pparent,
                       BSSystemFileStreamer::ControlRequest* apNode);
}

// src: PC_PDB_2019 0x141b4bd50
void FUN_141b4bd50(BSSystemFileStreamer::ControlRequest*& arpTreeRoot,
                   BSSystemFileStreamer::ControlRequest* apInsertNode,
                   BSSystemFileStreamer::ControlRequest*& arpCurrent)
{
    BSSystemFileStreamer::ControlRequest* pRight = arpTreeRoot;
    if (arpTreeRoot == nullptr)
    {
        apInsertNode->TRPrio.pLeft = nullptr;
        apInsertNode->TRPrio.pRight = nullptr;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        apInsertNode->TRPrio.ParentAndBlack = 1;
        apInsertNode->TRPrio.ppRoot = &arpTreeRoot;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    unsigned __int64 insertKey = ((unsigned __int64)apInsertNode->uiPriority << 32) | apInsertNode->ArrivalID;
    bool found = false;
    BSSystemFileStreamer::ControlRequest* pparent;
    BSSystemFileStreamer::ControlRequest* parent;
    while (true)
    {
        unsigned __int64 nodeKey = ((unsigned __int64)pRight->uiPriority << 32) | pRight->ArrivalID;
        pparent = pRight;
        if (insertKey < nodeKey)
            pRight = pRight->TRPrio.pLeft;
        else if (insertKey > nodeKey)
            pRight = pRight->TRPrio.pRight;
        else
        {
            arpCurrent = pRight;
            found = true;
        }
        if (pRight == nullptr)
            break;
        if (found)
            return;
    }

    parent = pparent;
    if (!found)
    {
        BSSystemFileStreamer::ControlRequest* pcurrent = apInsertNode;
        apInsertNode->TRPrio.pLeft = nullptr;
        apInsertNode->TRPrio.pRight = nullptr;
        apInsertNode->TRPrio.ParentAndBlack = (unsigned __int64)parent & 0xFFFFFFFFFFFFFFFEuLL;
        apInsertNode->TRPrio.ppRoot = &arpTreeRoot;
        unsigned __int64 parentKey = ((unsigned __int64)parent->uiPriority << 32) | parent->ArrivalID;
        if (insertKey < parentKey)
            parent->TRPrio.pLeft = apInsertNode;
        else
            parent->TRPrio.pRight = apInsertNode;

        bool isBlack = !(parent->TRPrio.ParentAndBlack & 1);
        if (isBlack)
        {
            while (true)
            {
                BSSystemFileStreamer::ControlRequest* grandparent =
                    (BSSystemFileStreamer::ControlRequest*)(parent->TRPrio.ParentAndBlack & 0xFFFFFFFFFFFFFFFEuLL);
                bool rebalanced = (parent == grandparent->TRPrio.pLeft)
                    ? FUN_141b49340(arpTreeRoot, pcurrent, pparent, grandparent)
                    : FUN_141b495c0(arpTreeRoot, pcurrent, pparent, grandparent);
                if (rebalanced)
                    break;
                parent = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_141b4bd50

// @f4 0x141b4bf60
namespace f4m_141b4bf60 {
// BSSystemFileStreamer::Entry layout.
struct StreamEntry
{
	StreamEntry* pLeft;
	StreamEntry* pRight;
	char gap10[8];
	uint64_t uiTotalBytes;
	char gap20[0x38];
	int IsHot;
};

// BSSystemFileStreamer::Streamer layout.
struct FileStreamer
{
	char gap0[0x228];
	StreamEntry* pOldestHot;
	char gap230[0x40];
	int HotEntryCount;
};

// src: PDB 1.10.155 BSSystemFileStreamer::Streamer::MakeHot
void FUN_141b4bf60(FileStreamer* self, StreamEntry* apEntry)
{
	StreamEntry* pOldestHot = self->pOldestHot;
	++self->HotEntryCount;
	if (pOldestHot != nullptr)
	{
		apEntry->pRight = pOldestHot;
		apEntry->pLeft = self->pOldestHot->pLeft;
		self->pOldestHot->pLeft->pRight = apEntry;
		self->pOldestHot->pLeft = apEntry;
		if (apEntry->uiTotalBytes == 0)
			self->pOldestHot = apEntry;
		apEntry->IsHot = 1;
	}
	else
	{
		apEntry->pRight = apEntry;
		apEntry->pLeft = apEntry;
		self->pOldestHot = apEntry;
		apEntry->IsHot = 1;
	}
}
}   // namespace f4m_141b4bf60

// @f4 0x141b4bfd0
namespace f4m_141b4bfd0 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_141b4bfd0 {
    void* slots[16384];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_141b4bfd0(RingQueue_141b4bfd0* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x3fff);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x3fff] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_141b4bfd0
