// src/f4staging/f4blk_141b40000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141b4e000
namespace f4m_141b4e000 {
// src: PC_PDB_2019 0x141b4e000 (BSSystem/BSSystemFileStreamer.cpp)
// BSTIntrusiveRBTree<ControlRequest, FileKey, FileAccess>::Search: walks the file-ordered request tree and returns the
// request with the smallest (file, offset) key that is not below the given key, stopping early on an exact hit.

namespace BSSystemFileStreamer
{
    struct ControlRequest;

    namespace ControlRequestTree
    {
        // src: PC_PDB_2019 (ControlRequestTree::Node: the links of one tree)
        struct Node
        {
            ControlRequest* pLeft;     // 00
            ControlRequest* pRight;    // 08
            ControlRequest* pParent;   // 10
            unsigned int uiColor;      // 18
        };

        // src: PC_PDB_2019 (ControlRequestTree::FileKey): ordered by file, then offset
        struct FileKey
        {
            FileKey& operator=(const FileKey& arKey) { Offset = arKey.Offset; FileID = arKey.FileID; return *this; }
            bool operator==(const FileKey& arKey) const { return (Offset == arKey.Offset) & (FileID == arKey.FileID); }
            bool operator<(const FileKey& arKey) const
            {
                return (Offset < arKey.Offset) & (FileID == arKey.FileID) | (FileID < arKey.FileID);
            }
            bool operator>(const FileKey& arKey) const
            {
                return (Offset > arKey.Offset) & (FileID == arKey.FileID) | (FileID > arKey.FileID);
            }

            unsigned __int64 Offset;   // 00
            unsigned int FileID;       // 08
        };

        struct FileAccess;
    }

    // src: PC_PDB_2019 (BSSystemFileStreamer::ControlRequest, the fields the file tree uses)
    struct ControlRequest
    {
        ControlRequestTree::Node TRPrio;   // 00
        ControlRequestTree::Node TRFile;   // 20
        void* pEventFlag;                  // 40
        unsigned __int64 uiSize;           // 48
        unsigned __int64 uiOffset;         // 50
        ControlRequest* pLeft;             // 58
        ControlRequest* pRight;            // 60
        const void* pFile;                 // 68
        volatile unsigned int* puiSignal;  // 70
        unsigned __int64* puiRead;         // 78
        void* pDest;                       // 80
        unsigned int uiID;                 // 88
    };

    namespace ControlRequestTree
    {
        // src: PC_PDB_2019 (ControlRequestTree::FileAccess): the file tree's links and key of a request
        struct FileAccess
        {
            static ControlRequest* GetLeft(const ControlRequest* apNode) { return apNode->TRFile.pLeft; }
            static ControlRequest* GetRight(const ControlRequest* apNode) { return apNode->TRFile.pRight; }
            static FileKey GetKey(const ControlRequest* apNode)
            {
                FileKey kKey;
                kKey.Offset = apNode->uiOffset;
                kKey.FileID = apNode->uiID;
                return kKey;
            }
        };
    }
}

// src: PC_PDB_2019 (BSTIntrusiveRBTree<T, Key, Access>)
template <class T, class Key, class Access>
class BSTIntrusiveRBTree : public Access
{
public:
    static T* Search(T* apTreeRoot, const Key& arKey);
};

// src: PC_PDB_2019 0x141b4e000
template <class T, class Key, class Access>
T* BSTIntrusiveRBTree<T, Key, Access>::Search(T* apTreeRoot, const Key& arKey)
{
    T* pBest = 0;
    Key kBestKey;
    kBestKey.Offset = (unsigned __int64)-1;
    kBestKey.FileID = (unsigned int)-1;
    T* pNode = apTreeRoot;
    while (pNode && !(kBestKey == arKey))
    {
        Key kNodeKey = Access::GetKey(pNode);
        if (!(kNodeKey < arKey) && kNodeKey < kBestKey)
        {
            pBest = pNode;
            kBestKey = kNodeKey;
        }
        if (arKey < kNodeKey)
            pNode = Access::GetLeft(pNode);
        else if (arKey > kNodeKey)
            pNode = Access::GetRight(pNode);
    }
    return pBest;
}

template class BSTIntrusiveRBTree<BSSystemFileStreamer::ControlRequest, BSSystemFileStreamer::ControlRequestTree::FileKey,
    BSSystemFileStreamer::ControlRequestTree::FileAccess>;
}   // namespace f4m_141b4e000

// @f4 0x141b4e0f0
namespace f4m_141b4e0f0 {
// src: PC_PDB_2019 0x141b4e0f0

namespace BSSystemFileStreamer
{
    struct ControlRequest
    {
        unsigned char pad0[0x40];              // +0x00
        HANDLE*       pEventFlag;              // +0x40
        unsigned __int64 uiSize;               // +0x48
        unsigned __int64 uiOffset;             // +0x50
        unsigned char pad1[0x18];              // +0x58
        volatile unsigned int* puiSignal;      // +0x70
        __int64*      puiRead;                 // +0x78
        char*         pDest;                   // +0x80
        unsigned char pad2[0x10];              // +0x88
    };

    struct Entry
    {
        Entry*        pLeft;                   // +0x00
        Entry*        pRight;                  // +0x08
        unsigned __int64 uiPageNo;             // +0x10
        unsigned __int64 uiTotalBytes;         // +0x18
        Entry**       ppTableSlot;             // +0x20
        void*         pBuffer;                 // +0x28
        unsigned char pad0[0x38];              // +0x30
    };

    class Streamer
    {
    public:
        bool ServiceRequestFromCache(ControlRequest*& apReq, Entry* apEntry);

        unsigned char pad0[0x1a8];             // +0x000
        unsigned __int64 ServicedFromCache;    // +0x1a8
        unsigned char pad1[0x28];              // +0x1b0
        void*         pControlRequestQueue;    // +0x1d8
    };
}

typedef volatile unsigned int* SignalPtr;

extern "C" void FUN_141b4aab0(void* queue, BSSystemFileStreamer::ControlRequest* req);

bool BSSystemFileStreamer::Streamer::ServiceRequestFromCache(
    BSSystemFileStreamer::ControlRequest*& apReq,
    BSSystemFileStreamer::Entry* apEntry)
{
    unsigned __int64 remaining = apEntry->uiTotalBytes;
    unsigned __int16 off = (unsigned __int16)apReq->uiOffset;

    if (remaining >= off)
        remaining -= off;
    else
        remaining = 0;

    unsigned __int64 uiSize = apReq->uiSize;
    unsigned __int64 count = remaining >= uiSize ? uiSize : remaining;

    if (count != 0)
    {
        apReq->uiSize = uiSize - count;
        apReq->uiOffset += count;

        __int64* puiRead = apReq->puiRead;
        if (puiRead)
            _InterlockedExchangeAdd64(puiRead, (__int64)count);

        char* pDest = apReq->pDest;
        if (pDest)
        {
            memcpy_s(pDest, (size_t)count, (char*)apEntry->pBuffer + off, (size_t)count);
            apReq->pDest += count;
        }
    }
    else
        apReq->uiSize = 0;

    ++ServicedFromCache;

    if (apReq->uiSize != 0 && (apEntry->uiTotalBytes >= 0x10000 || count != remaining))
        return false;

    SignalPtr signal = apReq->puiSignal;
    HANDLE* event = apReq->pEventFlag;
    FUN_141b4aab0((char*)pControlRequestQueue + 0x150200, apReq);

    if (signal)
    {
        unsigned int v = *signal;
        *signal = v + 1;
    }
    if (event)
        SetEvent(*event);

    apReq = 0;
    return true;
}
}   // namespace f4m_141b4e0f0

// @f4 0x141b4e220
namespace f4m_141b4e220 {
struct ReqNode
{
    char pad00[0x20];
    ReqNode* left;          // 0x20
    ReqNode* right;         // 0x28
    char pad30[8];
    uint64_t parentAndBlack;// 0x38
    char pad40[0x10];
    uint64_t uiOffset;      // 0x50
    char pad58[8];
    ReqNode* nextWaiting;   // 0x60
    char pad68[0x20];
    uint32_t uiID;          // 0x88
};

struct CacheEntry
{
    char pad00[0x10];
    uint64_t uiPageNo;      // 0x10
    char pad18[0x18];
    ReqNode* pWaiting;      // 0x30
    char pad38[0x10];
    uint32_t uiID;          // 0x48
};

struct FileStreamer
{
    char pad00[0x260];
    ReqNode* pFileTree;     // 0x260
};

struct FileKey
{
    uint64_t offset;
    uint32_t fileID;
};

bool FUN_141b4e0f0(FileStreamer* streamer, ReqNode** request, CacheEntry* entry);
void FUN_141b4def0(FileStreamer* streamer, ReqNode* request);
ReqNode* FUN_141b4e000(ReqNode* fileTree, const FileKey* key);
ReqNode* FUN_141b4e800(FileStreamer* streamer, ReqNode* request);

unsigned int FUN_141b4e220(FileStreamer* self, CacheEntry* apEntry)
{
    unsigned int count = 0;
    ReqNode* pWaiting = apEntry->pWaiting;
    ReqNode* found;
    ReqNode* preq = pWaiting;

    for (; pWaiting != nullptr; preq = pWaiting)
    {
        pWaiting = pWaiting->nextWaiting;
        if (!FUN_141b4e0f0(self, &preq, apEntry))
            FUN_141b4def0(self, preq);
        ++count;
    }

    uint64_t pageKey = apEntry->uiPageNo << 16;
    uint32_t fileID = apEntry->uiID;
    apEntry->pWaiting = nullptr;

    FileKey key;
    key.offset = pageKey;
    key.fileID = fileID;
    found = FUN_141b4e000(self->pFileTree, &key);
    preq = found;

    while (found != nullptr)
    {
        if (found->uiID != fileID || (found->uiOffset & 0xffffffffffff0000ull) != pageKey)
            break;

        ReqNode* successor = nullptr;
        ReqNode* node = found;
        ReqNode* right = found->right;
        if (right != nullptr)
        {
            successor = right;
            for (ReqNode* i = right->left; i != nullptr; i = i->left)
                successor = i;
        }
        else
        {
            uint64_t parentBits = found->parentAndBlack & ~1ull;
            while (parentBits != 0)
            {
                if (successor != nullptr)
                    break;
                ReqNode* parent = (ReqNode*)parentBits;
                if (parent->left == node)
                    successor = parent;
                else
                {
                    node = parent;
                    parentBits = parent->parentAndBlack & ~1ull;
                }
            }
        }

        do
        {
            found = FUN_141b4e800(self, found);
            if (!FUN_141b4e0f0(self, &preq, apEntry))
                FUN_141b4def0(self, preq);
            ++count;
            preq = found;
        } while (found != nullptr);

        if ((int)successor & 1)
        {
            found = successor;
            preq = successor;
        }
        else
        {
            found = successor;
            preq = successor;
        }
    }
    return count;
}
}   // namespace f4m_141b4e220

// @f4 0x141b4e3b0
namespace f4m_141b4e3b0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141b4baa0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141b4e3b0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141b4baa0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141b4e3b0

// @f4 0x141b4e680
namespace f4m_141b4e680 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_141b4e680 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_141b4e680(PointerArray_141b4e680* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_141b4e680

// @f4 0x141b4e770
namespace f4m_141b4e770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(uint32_t dwTlsIndex, void* lpTlsValue);

struct FUN_141b4e770_Struct {
    uint8_t unk00[0x26c];
    uint32_t tlsIndex;
};

extern "C" void* FUN_141b4e770(FUN_141b4e770_Struct* self, void* value)
{
    void* old = TlsGetValue(self->tlsIndex);
    TlsSetValue(self->tlsIndex, value);
    return old;
}
}   // namespace f4m_141b4e770

// @f4 0x141b4e800
namespace f4m_141b4e800 {
class BSEventFlag;
class BSSystemFile;

namespace BSSystemFileStreamer
{
    struct ControlRequest;

    namespace ControlRequestTree
    {
        // A request's links in one intrusive red-black tree.  src: PC_PDB_2019 (Node, 0x20 bytes); fields reasoned from use
        struct Node
        {
            // The parent pointer keeps the node's colour in bit 0.
            bool IsRed() const { return (uiParentAndColor & 1) != 0; }
            void SetRed(bool abRed) { uiParentAndColor = abRed ? (uiParentAndColor | 1) : (uiParentAndColor & ~1ULL); }
            ControlRequest* GetParent() const { return reinterpret_cast<ControlRequest*>(uiParentAndColor & ~1ULL); }
            void SetParent(ControlRequest* apParent) { uiParentAndColor = (uiParentAndColor & 1) | reinterpret_cast<unsigned __int64>(apParent); }

            ControlRequest* pLeft;                // 0x00
            ControlRequest* pRight;               // 0x08
            ControlRequest** ppRoot;              // 0x10 the tree's root slot
            unsigned __int64 uiParentAndColor;    // 0x18
        };

        struct FileKey;
        struct FileAccess;
        struct PrioAccess;
    }

    // src: PC_PDB_2019 (ControlRequest, 0x98 bytes)
    struct ControlRequest
    {
        ControlRequestTree::Node TRPrio;     // 0x00
        ControlRequestTree::Node TRFile;     // 0x20
        BSEventFlag* pEventFlag;             // 0x40
        unsigned __int64 uiSize;             // 0x48
        unsigned __int64 uiOffset;           // 0x50
        ControlRequest* pLeft;               // 0x58 requests for the same file key, in a ring
        ControlRequest* pRight;              // 0x60
        const BSSystemFile* pFile;           // 0x68
        volatile unsigned int* puiSignal;    // 0x70
        unsigned __int64* puiRead;           // 0x78
        void* pDest;                         // 0x80
        unsigned int uiID;                   // 0x88
        unsigned int uiPriority;             // 0x8c
        unsigned int ArrivalID;              // 0x90
        bool bCache;                         // 0x94
        bool bFileTreeNode;                  // 0x95
    };
}

// src: PC_PDB_2019 (BSTIntrusiveRBTree<T,Key,Access>)
template <class T, class Key, class Access>
class BSTIntrusiveRBTree
{
public:
    static void Remove(T* apNode);
    static T* GetSuccessor(T* apNode);
};

namespace BSSystemFileStreamer
{
    typedef BSTIntrusiveRBTree<ControlRequest, ControlRequestTree::FileKey, ControlRequestTree::FileAccess> FileTree;   // src: reasoned name
    typedef BSTIntrusiveRBTree<ControlRequest, unsigned __int64, ControlRequestTree::PrioAccess> PrioTree;               // src: reasoned name

    // src: PC_PDB_2019 (Streamer, 0x278 bytes); only the request trees are modelled
    class Streamer
    {
    public:
        ControlRequest* Unschedule(ControlRequest* apReq);

        char cUnk000[0x248];
        ControlRequest* pActiveControl;   // 0x248
        ControlRequest* pPrioTree;        // 0x250
        ControlRequest* pLowestPrio;      // 0x258
        ControlRequest* pFileTree;        // 0x260
    };
}

// src: PC_PDB_2019 0x141b4e800
// Takes a request out of the streamer's trees. A request in the file tree with others queued for the same key hands its
// place in the tree to the next one in the ring; that next request is returned.
BSSystemFileStreamer::ControlRequest* BSSystemFileStreamer::Streamer::Unschedule(ControlRequest* apReq)
{
    ControlRequest* pResult = 0;
    ControlRequest* pNext = apReq->pRight;

    if (apReq->bFileTreeNode)
    {
        if (pNext != apReq)
        {
            // The next request takes the old one's place, colour and children in the file tree.
            ControlRequest** ppRoot = &pFileTree;
            pNext->TRFile.SetRed(apReq->TRFile.IsRed());
            ControlRequest* pParent = apReq->TRFile.GetParent();
            pNext->TRFile.SetParent(pParent);
            if (!pParent)
                *ppRoot = pNext;
            else if (pParent->TRFile.pLeft == apReq)
                pParent->TRFile.pLeft = pNext;
            else
                pParent->TRFile.pRight = pNext;

            ControlRequest* pChild = apReq->TRFile.pLeft;
            pNext->TRFile.pLeft = pChild;
            if (pChild)
                pChild->TRFile.SetParent(pNext);

            pChild = apReq->TRFile.pRight;
            pNext->TRFile.pRight = pChild;
            if (pChild)
                pChild->TRFile.SetParent(pNext);

            pNext->TRFile.ppRoot = ppRoot;
            pNext->bFileTreeNode = true;

            pNext->pLeft = apReq->pLeft;
            pResult = pNext;
            apReq->pLeft->pRight = pNext;
        }
        else
        {
            FileTree::Remove(apReq);
        }
        apReq->bFileTreeNode = false;
    }
    else
    {
        pNext->pLeft = apReq->pLeft;
        pResult = pNext;
        apReq->pLeft->pRight = pNext;
    }

    if (apReq == pLowestPrio)
        pLowestPrio = PrioTree::GetSuccessor(apReq);
    PrioTree::Remove(apReq);
    apReq->pLeft = 0;
    apReq->pRight = 0;
    if (apReq == pActiveControl)
        pActiveControl = 0;
    return pResult;
}
}   // namespace f4m_141b4e800

// @f4 0x141b4e950
namespace f4m_141b4e950 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
void FUN_141b10930(void*);
void FUN_141b10bf0(void*);
}

struct ReadLockGuard {
    void* lock;
    ReadLockGuard(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadLockGuard() { if (lock) FUN_141b10bf0(lock); }
};

struct CacheNode {
    CacheNode* prev;
    CacheNode* next;
    uint64_t pad10;
    void* field18;
    uint8_t pad20[0x18];
    void* field38;
    uint64_t pad40;
    uint32_t index;
    uint32_t field4c;
    volatile long lockWord;
    volatile long counter54;
    uint32_t listKind;
};

struct CacheManager {
    uint8_t pad0[0x38];
    void** table;
    uint8_t pad40[0x10];
    uint64_t rwLock;
    uint8_t pad58[0x1c8];
    CacheNode* list0;
    CacheNode* list1;
    uint8_t pad230[0x40];
    int32_t list1Count;
};

extern "C" bool FUN_141b4e950(CacheManager* self, CacheNode* node) {
    uint32_t idx = node->index;
    void* entry;
    {
        ReadLockGuard guard(&self->rwLock);
        entry = self->table[idx];
    }

    bool changed = (entry != node->field38);
    if (changed) {
        uint32_t spin = 0;
        while (_InterlockedCompareExchange(&node->lockWord, 0x80000000L, 0) == 0) {
            if (spin < 10000) {
                ++spin;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }

        CacheNode* next = node->next;
        if (next) {
            if (node->listKind != 0) {
                CacheNode*& head = self->list1;
                if (next == node) {
                    head = 0;
                    self->list1Count--;
                } else {
                    if (node == head) {
                        head = next;
                    }
                    next->prev = node->prev;
                    node->prev->next = next;
                    self->list1Count--;
                }
            } else {
                if (next == node) {
                    self->list0 = 0;
                } else {
                    if (node == self->list0) {
                        self->list0 = next;
                    }
                    next->prev = node->prev;
                    node->prev->next = next;
                }
            }
            node->next = 0;
            node->prev = 0;
        }

        _InterlockedIncrement(&node->counter54);
        node->field38 = entry;
        node->field18 = 0;
        node->field4c = 1;
        _mm_mfence();
        long cur = node->lockWord;
        long prev;
        do {
            prev = cur;
            cur = _InterlockedCompareExchange(&node->lockWord, cur - 0x80000000L, cur);
        } while (cur != prev);
    }
    return changed;
}
}   // namespace f4m_141b4e950

// @f4 0x141b4eab0
namespace f4m_141b4eab0 {
extern void FUN_141b10930(uint64_t);
extern void FUN_141b10bf0(uint64_t);

void FUN_141b4eab0(int64_t argument1,uint32_t *argument2)
{
  int64_t value1;
  int64_t *value2;

  if (*argument2 != 0xffffffff) {
    value1 = argument1 + 0x50;
    FUN_141b10930((uint64_t)(value1));
    value2 = (int64_t *)(*(int64_t *)(argument1 + 0x38) + (uint64_t)*argument2 * 8);
_InterlockedIncrement64((__int64 *)(value2));
    if (value1 != 0) {
      FUN_141b10bf0((uint64_t)(value1));
    }
  }
  return;
}
}   // namespace f4m_141b4eab0

// @f4 0x141b4eb00
namespace f4m_141b4eb00 {
// The Win32 functions used here (kernel32), declared by hand: the build has no Windows SDK headers.
struct CRITICAL_SECTION
{
    uint8_t opaque[0x28];
};
typedef void*         HANDLE;
typedef unsigned long DWORD;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) int __stdcall SetEvent(HANDLE event);
extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObjectEx(HANDLE handle, DWORD milliseconds, int alertable);

// Holds a critical section for its scope.
struct CriticalSectionLock_141b4eb00
{
    CriticalSectionLock_141b4eb00(CRITICAL_SECTION* cs) : section(cs) { EnterCriticalSection(section); }
    ~CriticalSectionLock_141b4eb00()
    {
        if (section)
            LeaveCriticalSection(section);
    }

    CRITICAL_SECTION* section;
};

// src: reasoned (a worker thread controller)
struct Worker_141b4eb00
{
    void FUN_141b4eb00(DWORD timeout);

    uint8_t          unk000[0x118];
    HANDLE           wakeEvent; // 0x118
    uint8_t          unk120[8];
    HANDLE           doneEvent; // 0x128
    uint8_t          unk130[0x50];
    CRITICAL_SECTION lock;      // 0x180
};

// Wakes the worker and waits (up to the timeout) for it to finish, holding the lock.
void Worker_141b4eb00::FUN_141b4eb00(DWORD timeout)
{
    CriticalSectionLock_141b4eb00 locker(&lock);
    SetEvent(wakeEvent);
    WaitForSingleObjectEx(doneEvent, timeout, 0);
}
}   // namespace f4m_141b4eb00

// @f4 0x141b4eb70
namespace f4m_141b4eb70 {
extern uint32_t DAT_1438469f0;

struct CriticalSectionLocker
{
	CRITICAL_SECTION* section;
	explicit CriticalSectionLocker(CRITICAL_SECTION* a_section) : section(a_section) { EnterCriticalSection(section); }
	~CriticalSectionLocker()
	{
		if (section) {
			LeaveCriticalSection(section);
		}
	}
};

struct WaitOwner
{
	uint8_t unk000[0x118];
	HANDLE unk118;
	uint64_t unk120;
	HANDLE unk128;
	uint8_t unk130[0x50];
	CRITICAL_SECTION unk180;
	uint8_t unk1a8[0xce];
	volatile bool unk276;

	void FUN_141b4eb70(volatile uint32_t* a_counter, uint32_t a_target, bool a_useLock, HANDLE* a_event);
};

// Waits until *a_counter reaches a_target, by event, locked condition wait, or spinning sleep.
void WaitOwner::FUN_141b4eb70(volatile uint32_t* a_counter, uint32_t a_target, bool a_useLock, HANDLE* a_event)
{
	if (a_event) {
		if (*a_counter < a_target) {
			SetEvent(unk118);
			while (*a_counter < a_target) {
				WaitForSingleObjectEx(*a_event, INFINITE, FALSE);
			}
		}
	} else if (a_useLock) {
		while (*a_counter < a_target) {
			CriticalSectionLocker locker(&unk180);
			if (*a_counter < a_target) {
				if (!unk276) {
					unk276 = true;
					SetEvent(unk118);
				}
				WaitForSingleObjectEx(unk128, DAT_1438469f0, FALSE);
			}
		}
	} else {
		uint32_t spins = 0;
		while (*a_counter < a_target) {
			if (spins < 10000) {
				++spins;
				Sleep(0);
			} else {
				Sleep(1);
			}
		}
	}
}
}   // namespace f4m_141b4eb70

// @f4 0x141b4ec90
namespace f4m_141b4ec90 {
// The singleton being built: two base subobjects.  src: reasoned name
struct SingletonObject {
    uint8_t m_pad00[0x10];      // 0x00
    uint8_t m_kSecond[0x08];    // 0x10
};

// The thread-local allocation tag the singleton construction switches.
// src: reasoned name (.tls 0x9c0)
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;

// The singleton and the flag published with it.  src: reasoned name
extern "C" void* DAT_145be8060;
extern "C" bool DAT_145be8068;

// Initialises the two base subobjects.  src: traced callee
extern "C" void FUN_141b10fd0(void* object);
extern "C" void FUN_141b10d00(void* object);

// Registers a teardown function.  src: traced callee
extern "C" void FUN_141b405b0(void* function);
extern "C" void FUN_141b405e0(void* function);

// The registered teardown functions.  src: traced callee
extern "C" char DAT_141b4ef00[];
extern "C" char DAT_141b4ee20[];

// Builds the singleton, registers its teardown and publishes the flag.
// src: reasoned name
void* FUN_141b4ec90(void* self, void* unused1, void* unused2, bool flag)
{
    SingletonObject* object = (SingletonObject*)self;
    FUN_141b10fd0(object);
    FUN_141b10d00(object->m_kSecond);

    int32_t savedTag = DAT_146a8c9c0;
    DAT_146a8c9c0 = 9;

    if (DAT_145be8060 == NULL)
        DAT_145be8060 = self;

    FUN_141b405b0(DAT_141b4ef00);
    FUN_141b405e0(DAT_141b4ee20);
    DAT_145be8068 = flag;

    DAT_146a8c9c0 = savedTag;
    return self;
}
}   // namespace f4m_141b4ec90

// @f4 0x141b4ef00
namespace f4m_141b4ef00 {
void FUN_141b4ef20(void*, void*, void*, int);

void FUN_141b4ef00(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b4ef20(apArg1, apArg2, apArg3, 0xffff);
}
}   // namespace f4m_141b4ef00
