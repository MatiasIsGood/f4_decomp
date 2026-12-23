// src/f4staging/f4blk_1407b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1407b6000
namespace f4m_1407b6000 {
// Does nothing (an empty override or callback).
void FUN_1407b6000()
{
}
}   // namespace f4m_1407b6000

// @f4 0x1407b6010
namespace f4m_1407b6010 {
// Does nothing (an empty override or callback).
void FUN_1407b6010()
{
}
}   // namespace f4m_1407b6010

// @f4 0x1407b6020
namespace f4m_1407b6020 {
void* FUN_1407b6020(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1407b6020

// @f4 0x1407b6030
namespace f4m_1407b6030 {
void* FUN_1407b6030(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1407b6030

// @f4 0x1407b6040
namespace f4m_1407b6040 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool FUN_1407b6040(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_1407b6040

// @f4 0x1407b62a0
namespace f4m_1407b62a0 {
struct ResourceEntry;
struct ResourceStream;

struct StreamReference
{
    ResourceStream* stream;

    void FUN_141b41ca0();
    void FUN_141b41e60();
};

struct ResourceScan
{
    ResourceEntry* cursor;
    uint32_t index;
    StreamReference stream;

    void Initialize()
    {
        cursor = 0;
        index = 0;
        stream.FUN_141b41ca0();
    }

    void Release() { stream.FUN_141b41e60(); }
};

struct ResourceIndex
{
    ResourceEntry* FUN_1407b6390(uint32_t key, ResourceScan& scan);
};

struct ResourceManager
{
    ResourceIndex& Index()
    {
        return *reinterpret_cast<ResourceIndex*>(reinterpret_cast<char*>(this) + 0x100);
    }

    bool FUN_1407b5d90(ResourceEntry* entry, ResourceScan& scan, bool option);
    bool FUN_1407b62a0(uint32_t key, bool option);
};

bool ResourceManager::FUN_1407b62a0(uint32_t key, bool option)
{
    ResourceScan scan;
    scan.Initialize();

    ResourceEntry* entry = Index().FUN_1407b6390(key, scan);
    bool found = entry ? true : false;
    if (found)
    {
        if (!FUN_1407b5d90(entry, scan, option))
        {
            while ((entry = Index().FUN_1407b6390(key, scan)) != 0)
            {
                if (FUN_1407b5d90(entry, scan, option))
                    break;
            }
        }
    }

    scan.Release();
    return found;
}
}   // namespace f4m_1407b62a0

// @f4 0x1407b6580
namespace f4m_1407b6580 {
struct TrackedTreeObj_1407b6580 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_1407b6580 {
    uint64_t fields0[2];
    TaggedRBNode_1407b6580* left;
    TaggedRBNode_1407b6580* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_1407b6580* obj;

    TaggedRBNode_1407b6580* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1407b6580*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_1407b6580 {
    uint8_t headerData[0x22490];
    TaggedRBNode_1407b6580* minNode;
    void* sentinel;
    uint32_t count;
};

extern void FUN_1407b6f50(TaggedRBNode_1407b6580* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_1407b6580* PruneExpiredTreeNodes_1407b6580(RBTreeOwner_1407b6580* owner, TaggedRBNode_1407b6580** freeList) {
    TaggedRBNode_1407b6580* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_1407b6580* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_1407b6580* child = cur;
        TaggedRBNode_1407b6580* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_1407b6580* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        FUN_1407b6f50(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_1407b6580

// @f4 0x1407b69a0
namespace f4m_1407b69a0 {
namespace BSResource {

struct Entry_1407b69a0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString_1407b69a0 {
    const char* pData;
};

struct CArgs_1407b69a0 {
    uint64_t f0;
    uint32_t f8;
    BSFixedString_1407b69a0 str;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString_1407b69a0* FUN_141b41d40(BSResource::BSFixedString_1407b69a0* dst, const char* src);
BSResource::BSFixedString_1407b69a0* FUN_141b41d70(BSResource::BSFixedString_1407b69a0* dst, const BSResource::BSFixedString_1407b69a0* src);
void FUN_141b41e60(BSResource::BSFixedString_1407b69a0* str);
bool FUN_1407b75f0(void* streamer, BSResource::Entry_1407b69a0* entry, uint32_t prio, const BSResource::CArgs_1407b69a0* args);
bool FUN_1407b62a0(void* db, uint32_t prio, bool flag);
void FUN_1407b5d90(void* db, BSResource::Entry_1407b69a0* entry, const BSResource::CArgs_1407b69a0* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase_1407b69a0 {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry_1407b69a0* apEntry, uint32_t auiPriority, const CArgs_1407b69a0& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x1407b69a0
uint32_t EntryDBBase_1407b69a0::QueueToStreamer(const char* apPath, Entry_1407b69a0* apEntry, uint32_t auiPriority, const CArgs_1407b69a0& arArgs) {
    BSFixedString_1407b69a0 tmp;
    BSFixedString_1407b69a0* pTmp = FUN_141b41d40(&tmp, apPath);

    CArgs_1407b69a0 local;
    local.f0 = arArgs.f0;
    local.f8 = arArgs.f8;
    FUN_141b41d70(&local.str, pTmp);
    FUN_141b41e60(&tmp);

    uint32_t minPrio = auiPriority ? (auiPriority - 1) : 0;
    uint32_t res = 6;
    while (!FUN_1407b75f0(kStreamer, apEntry, auiPriority, &local)) {
        if (!FUN_1407b62a0(this, minPrio, true)) {
            FUN_1407b5d90(this, apEntry, &local, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    FUN_141b41e60(&local.str);
    return res;
}

} // namespace BSResource
}   // namespace f4m_1407b69a0

// @f4 0x1407b6ab0
namespace f4m_1407b6ab0 {
struct MemoryManager;
extern "C" void  FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void FUN_1407b7fa0(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_1407b6ab0();
};

void BSTScatterTable::FUN_1407b6ab0() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(FUN_141b0efd0(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_1407b7fa0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1407b6ab0

// @f4 0x1407b6bc0
namespace f4m_1407b6bc0 {
struct MemoryManager;
extern "C" void  FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void FUN_1407b80f0(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_1407b6bc0();
};

void BSTScatterTable::FUN_1407b6bc0() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(FUN_141b0efd0(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_1407b80f0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1407b6bc0

// @f4 0x1407b6cd0
namespace f4m_1407b6cd0 {
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits, ...> >::FUN_1407b6cd0
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool FUN_141b6e100(Entry *apEntry);
extern "C" void FUN_14010b470(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];         // +0x0000
    unsigned int m_uiCount;             // +0x0c00
};

struct EntryDBBase
{
    char             m_pad00[0x22600];
    EntryBucketQueue ReleaseQueue;      // +0x22600

    void FUN_1407b6cd0(Entry *apEntry);
};

void EntryDBBase::FUN_1407b6cd0(Entry *apEntry)
{
    if (!FUN_141b6e100(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 127;

    Bucket *bucket = &queue.m_Buckets[a[0] & 127];
    FUN_14010b470(bucket, apEntry);
}
}   // namespace f4m_1407b6cd0

// @f4 0x1407b6d40
namespace f4m_1407b6d40 {
struct EntryNode_1407b6d40 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1407b6d40* apEntry);
extern "C" void FUN_14010b470(void* apQueue, EntryNode_1407b6d40* apEntry);

struct QueueSlot_1407b6d40 {
    EntryNode_1407b6d40* pHead;
    EntryNode_1407b6d40** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407b6d40* apEntry) {
        FUN_14010b470(this, apEntry);
    }
};

struct BucketQueue_1407b6d40 {
    QueueSlot_1407b6d40 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407b6d40* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407b6d40 {
    uint64_t aHeader[17632];
    BucketQueue_1407b6d40 ReleaseQueue;
};

extern "C" EntryDBMgr_1407b6d40* DAT_145a1cc18;

// src: PC_PDB_2019 0x1407b6d40
void ReleaseHandle_1407b6d40(EntryNode_1407b6d40* apEntry) {
    if (apEntry) {
        EntryDBMgr_1407b6d40* db = DAT_145a1cc18;
        if (FUN_141b6e100(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_1407b6d40

// @f4 0x1407b6db0
namespace f4m_1407b6db0 {
// addr: 0x1407b6db0
// src: PC_PDB_2019 0x1407b6db0
// src: reasoned

struct Entry_1407b6db0;
struct Request_1407b6db0;

void FUN_141b41e60(void* apThis) throw();
void FUN_1407b4a40(void* apThis, Request_1407b6db0* apReq) throw();
bool FUN_141b6e100(Entry_1407b6db0* apEntry) throw();
void FUN_14010b470(void* apThis, Entry_1407b6db0* apEntry) throw();

class BSFixedString_1407b6db0
{
public:
    ~BSFixedString_1407b6db0() { FUN_141b41e60(this); }
    const char* pData;
};

// database entry creation arguments
struct CArgs_1407b6db0
{
    uint64_t uiA;
    uint64_t uiB;
    BSFixedString_1407b6db0 kName;
};

struct Request_1407b6db0
{
    uint8_t pad00[0x38];
    Entry_1407b6db0* pEntry;
};

struct EntryQueue_1407b6db0
{
    void* pItems[3];
    void Push(Entry_1407b6db0* apEntry) { FUN_14010b470(this, apEntry); }
};

struct EntryDB_1407b6db0
{
    uint8_t pad00[0x22700];
    EntryQueue_1407b6db0 kQueues[128];
    volatile uint32_t uiQueueIndex;
    EntryQueue_1407b6db0& GetQueue(uint32_t auiOffset)
    {
        uint32_t i = uiQueueIndex + auiOffset; return kQueues[i % 128];
    }
    void Release(Entry_1407b6db0* apEntry)
    {
        if (FUN_141b6e100(apEntry))
        {
            GetQueue(127).Push(apEntry);
        }
    }
};

extern EntryDB_1407b6db0* DAT_145a1cc18;

// owning reference to a database entry
class RHandle_1407b6db0
{
public:
    RHandle_1407b6db0(Entry_1407b6db0* apEntry) : pEntry(apEntry) {}
    ~RHandle_1407b6db0()
    {
        if (pEntry)
        {
            DAT_145a1cc18->Release(pEntry);
        }
    }
    Entry_1407b6db0* pEntry;
};

struct FreeQueue_1407b6db0
{
    void Add(Request_1407b6db0* apReq) { FUN_1407b4a40(this, apReq); }
};

// resource streamer with 1024 request slots
struct Streamer_1407b6db0
{
    uint8_t pHeader[0x4000];
    Request_1407b6db0 kRequests[1024];
    uint8_t pad14000[0x4200];
    FreeQueue_1407b6db0 kFreeQueue;
    uint8_t pad18201[0x41FF];
    CArgs_1407b6db0 kArgs[1024];

    // ReleaseRequest
    void FUN_1407b6db0(Request_1407b6db0* apReq);
};

void Streamer_1407b6db0::FUN_1407b6db0(Request_1407b6db0* apReq)
{
    RHandle_1407b6db0 kHandle(apReq->pEntry);
    apReq->pEntry = 0;
    uint32_t uiIndex = (uint32_t)(apReq - kRequests);
    kArgs[uiIndex].~CArgs_1407b6db0();
    kFreeQueue.Add(apReq);
}
}   // namespace f4m_1407b6db0

// @f4 0x1407b6f50
namespace f4m_1407b6f50 {
struct TaggedRBNode_1407b6f50 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_1407b6f50* left;
    TaggedRBNode_1407b6f50* right;
    TaggedRBNode_1407b6f50** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_1407b6f50* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1407b6f50*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_1407b6f50* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool FUN_1407b2400(TaggedRBNode_1407b6f50** rootPtr, TaggedRBNode_1407b6f50*& x, TaggedRBNode_1407b6f50*& xParent);
extern bool FUN_1407b2540(TaggedRBNode_1407b6f50** rootPtr, TaggedRBNode_1407b6f50*& x, TaggedRBNode_1407b6f50*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_1407b6f50(TaggedRBNode_1407b6f50* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_1407b6f50** rootPtr = node->rootPtr;
    TaggedRBNode_1407b6f50* x;
    TaggedRBNode_1407b6f50* xParent;
    TaggedRBNode_1407b6f50* y = node;
    TaggedRBNode_1407b6f50* cx;
    TaggedRBNode_1407b6f50* cp;

    TaggedRBNode_1407b6f50* left = node->left;
    TaggedRBNode_1407b6f50* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_1407b6f50* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = FUN_1407b2400(rootPtr, x, xParent);
            } else {
                done = FUN_1407b2540(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_1407b6f50
