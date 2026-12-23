// src/f4staging/f4blk_1407c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <string.h>

// @f4 0x1407cf0f0
namespace f4m_1407cf0f0 {
// Lock-free ring of 128 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing1407cf0f0 {
    void* slots[128];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_1407cf0f0(LockFreePointerRing1407cf0f0* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x7f];
    ring->slots[reserved & 0x7f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x7f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_1407cf0f0

// @f4 0x1407cf1a0
namespace f4m_1407cf1a0 {
// Empty stub: performs no work and returns to the caller.
void __stdcall FUN_1407cf1a0() {}
}   // namespace f4m_1407cf1a0

// @f4 0x1407cf1b0
namespace f4m_1407cf1b0 {
void* FUN_1407cf1b0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1407cf1b0

// @f4 0x1407cf1c0
namespace f4m_1407cf1c0 {
void* FUN_1407cf1c0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1407cf1c0

// @f4 0x1407cf1d0
namespace f4m_1407cf1d0 {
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
bool FUN_1407cf1d0(LockedQueue* queue, QueueNode** out)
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
}   // namespace f4m_1407cf1d0

// @f4 0x1407cf6f0
namespace f4m_1407cf6f0 {
// src: PC_PDB_2019 0x1407cf6f0

struct TerrainVisibilityEntry {
    uint8_t unk00[0x0c];
    uint32_t flags; // +0x0c
};

struct TerrainStreamRequest {
    uint8_t unk00[0x10];
    TerrainStreamRequest* left;      // +0x10
    TerrainStreamRequest* right;     // +0x18
    uint8_t unk20[0x08];
    uintptr_t parent;                // +0x28
    void** unk30;                    // +0x30
    TerrainVisibilityEntry* pEntry;  // +0x38
};

extern "C" void FUN_1407cfd60(TerrainStreamRequest* pReq);

struct TerrainVisibilityStreamer {
    uint8_t unk00[0x2490];
    TerrainStreamRequest* root; // +0x2490
    void* unk2498;              // +0x2498
    uint32_t count;             // +0x24a0

    TerrainStreamRequest* PruneHeadProcessed(TerrainStreamRequest** ppOut);
};

TerrainStreamRequest* TerrainVisibilityStreamer::PruneHeadProcessed(TerrainStreamRequest** ppOut) {
    TerrainStreamRequest* cur = root;
    while (cur != nullptr) {
        if (cur->pEntry != nullptr) {
            uint32_t st = cur->pEntry->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u)
                break;
        }
        TerrainStreamRequest* c = cur;
        TerrainStreamRequest* next = nullptr;
        if (cur->right != nullptr) {
            next = cur->right;
            while (next->left != nullptr) {
                next = next->left;
            }
        } else {
            uintptr_t p = cur->parent & ~uintptr_t(1);
            while (p != 0 && next == nullptr) {
                TerrainStreamRequest* pNode = reinterpret_cast<TerrainStreamRequest*>(p);
                if (pNode->left == c) {
                    next = pNode;
                } else {
                    c = pNode;
                    p = pNode->parent & ~uintptr_t(1);
                }
            }
        }
        if (cur == root) {
            root = next;
        }
        FUN_1407cfd60(cur);
        *cur->unk30 = unk2498;
        cur->unk30 = nullptr;
        --count;
        cur->right = *ppOut;
        *ppOut = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_1407cf6f0

// @f4 0x1407cfa10
namespace f4m_1407cfa10 {
// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    BSFixedString(const BSFixedString& arString) throw();
    ~BSFixedString() throw();

    const char* pData;   // 00
};

class BGSTerrainVisibilityData;

namespace BSResource {

// src: PC_PDB_2019 (BSResource::ErrorCode)
enum ErrorCode
{
    RC_OK = 0,
    RC_FAILED = 1,
    RC_QUEUED = 6
};

template <class Traits>
class EntryDB;

// src: PC_PDB_2019 (BSResource::Entry<T, CArgs>, reduced to the state flags)
template <class T, class CArgsT>
class Entry
{
public:
    typedef CArgsT CArgs;

    enum
    {
        STATE_MASK = 0x70000000,
        STATE_LOADED = 0x30000000
    };

    bool IsLoaded() const { return (uiFlags & STATE_MASK) == STATE_LOADED; }

    void* pUnk00;            // 00
    unsigned int uiUnk08;    // 08
    unsigned int uiFlags;    // 0c
};

// src: PC_PDB_2019 (BSResource::EntryDBTraits<Traits, DB>)
template <class Traits, class DB>
struct EntryDBTraits
{
    // src: PC_PDB_2019 (CArgs: the user arguments and the entry name)
    struct CArgs
    {
        CArgs(const BSFixedString& arName, const typename Traits::ArgsType& arUserArgs) :
            UserArgs(arUserArgs),
            Name(arName)
        {
        }

        typename Traits::ArgsType UserArgs;   // 00
        BSFixedString Name;                   // 08
    };

    typedef Entry<typename Traits::T, CArgs> EntryType;
    typedef DB DBType;
    typedef typename Traits::ArgsType UserArgsType;
};

// src: PC_PDB_2019 (BSResource::RHandleType<Entry, DB>)
template <class E, class DB>
class RHandleType
{
public:
    typedef E EntryType;
};

// src: PC_PDB_2019 (BSResource::Streamer<Handle, N>, reduced to Request)
template <class Handle, int N>
class Streamer
{
public:
    typedef typename Handle::EntryType EntryType;

    bool Request(EntryType* apEntry, unsigned int aPriority, const typename EntryType::CArgs& arArgs) throw();
};

// src: PC_PDB_2019 (BSResource::EntryDBBaseUtil)
class EntryDBBaseUtil
{
public:
    void* pUnk00;   // 00
    void* pUnk08;   // 08
};

// src: PC_PDB_2019 (BSResource::EntryDBBase<Traits>, reduced)
template <class DBTraitsT>
struct EntryDBBase : public EntryDBBaseUtil
{
public:
    typedef typename DBTraitsT::EntryType EntryType;
    typedef typename DBTraitsT::CArgs CArgs;

    ErrorCode QueueToStreamer(const char* apNameText, EntryType* apEntry, unsigned int aPriority,
                              const typename DBTraitsT::UserArgsType& arUserArgs);

protected:
    bool PopIfSameOrBetter(unsigned int aPriority, bool abForce) throw();

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const CArgs& arArgs, bool abBlocking) throw();

public:
    void* ECacheData[30];   // 10 (DBTraits base and entry cache, not used here)
    Streamer<RHandleType<EntryType, typename DBTraitsT::DBType>, 64> EStreamer;   // 100
};

}   // namespace BSResource

// src: PC_PDB_2019 (BGSTerrainVisibilityDataDB)
namespace BGSTerrainVisibilityDataDB {

struct DBTraits
{
    typedef BGSTerrainVisibilityData* T;

    struct ArgsType
    {
    };
};

}   // namespace BGSTerrainVisibilityDataDB

namespace BSResource {

template <class Traits>
class EntryDB
{
};

}   // namespace BSResource

typedef BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,
                                  BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > TerrainVisibilityEntryDBTraits;

// src: PC_PDB_2019 0x1407cfa10
// Hands an entry to the streamer; when the streamer is full, drops queued requests of the same or lower priority
// and, if none can be dropped, loads the entry right away.
template <>
BSResource::ErrorCode BSResource::EntryDBBase<TerrainVisibilityEntryDBTraits>::QueueToStreamer(
    const char* apNameText, EntryType* apEntry, unsigned int aPriority,
    const BGSTerrainVisibilityDataDB::DBTraits::ArgsType& arUserArgs)
{
    CArgs cargs(BSFixedString(apNameText), arUserArgs);
    unsigned int popPriority = aPriority ? aPriority - 1 : 0;
    ErrorCode result = RC_QUEUED;
    while (!EStreamer.Request(apEntry, aPriority, cargs)) {
        if (!PopIfSameOrBetter(popPriority, true)) {
            LoadEntryFromQueue(apEntry, cargs, false);
            result = apEntry->IsLoaded() ? RC_OK : RC_FAILED;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1407cfa10

// @f4 0x1407cfb00
namespace f4m_1407cfb00 {
// BSResource::EntryDBBase<...>::FUN_1407cfb00
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool FUN_141b6e100(Entry *apEntry);
extern "C" void FUN_1400051e0(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];         // +0x0000
    unsigned int m_uiCount;             // +0xc00
};

struct EntryDBBase
{
    char             m_pad00[0x2600];
    EntryBucketQueue ReleaseQueue;      // +0x2600

    void FUN_1407cfb00(Entry *apEntry);
};

void EntryDBBase::FUN_1407cfb00(Entry *apEntry)
{
    if (!FUN_141b6e100(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 127;

    Bucket *bucket = &queue.m_Buckets[a[0] & 127];
    FUN_1400051e0(bucket, apEntry);
}
}   // namespace f4m_1407cfb00

// @f4 0x1407cfb50
namespace f4m_1407cfb50 {
class TESForm;

struct HistoryEntry {
    void* unk00;
    void* unk08;
    void* unk10;

    void FUN_1400051e0(TESForm* form);
};

// 128-entry ring of history entries followed by the current frame index.
struct HistoryRing {
    HistoryEntry entries[128];
    uint32_t frame;   // +0xC00
};

struct HistoryManager {
    // The ring lives at +0x2700 of the manager.
    HistoryRing& GetRing() { return *reinterpret_cast<HistoryRing*>(reinterpret_cast<uint8_t*>(this) + 0x2700); }
};

extern HistoryManager* DAT_145a545b8;
bool FUN_141b6e100(TESForm* form);

// Records the form in the previous frame's history entry when it qualifies.
void FUN_1407cfb50(TESForm* form)
{
    if (form) {
        HistoryManager* manager = DAT_145a545b8;
        if (FUN_141b6e100(form)) {
            HistoryRing& ring = manager->GetRing();
            uint32_t previous = ring.frame + 127;
            const uint32_t* index = &previous;
            ring.entries[*index & 127].FUN_1400051e0(form);
        }
    }
}
}   // namespace f4m_1407cfb50

// @f4 0x1407cfd60
namespace f4m_1407cfd60 {
struct _1407cfd60_Node;
extern "C" bool FUN_1407cc920(_1407cfd60_Node** root, _1407cfd60_Node** fixNode, _1407cfd60_Node** fixParent);
extern "C" bool FUN_1407cca60(_1407cfd60_Node** root, _1407cfd60_Node** fixNode, _1407cfd60_Node** fixParent);

struct _1407cfd60_Node {
    uint8_t pad_0[0x10];
    _1407cfd60_Node* left;
    _1407cfd60_Node* right;
    _1407cfd60_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode_1407cfd60(_1407cfd60_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _1407cfd60_Node** rootPtr = z->root;
    _1407cfd60_Node* leftNode = z->left;
    _1407cfd60_Node* y = z;
    _1407cfd60_Node* fixNode;
    _1407cfd60_Node* fixParent;
    _1407cfd60_Node* fn;
    _1407cfd60_Node* fp;
    _1407cfd60_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_1407cfd60_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_1407cfd60_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _1407cfd60_Node* zParent = (_1407cfd60_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? FUN_1407cc920(rootPtr, &fixNode, &fixParent)
                : FUN_1407cca60(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace f4m_1407cfd60

// @f4 0x1407cff00
namespace f4m_1407cff00 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void FUN_141b138c0(List* list, Entry* entry);

void FUN_1407cff00(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        FUN_141b138c0(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_1407cff00

// @f4 0x1407cff80
namespace f4m_1407cff80 {
extern "C" void FUN_141b13830(void* q);
extern "C" void* FUN_141b138a0(void* q, size_t size);
extern "C" void FUN_1407cd680(void* q);
extern "C" uint8_t DAT_1436cb104;

struct _1407cff80_Entry {
    uint32_t hash;
};

struct BSTScatterTable_1407cff80 {
    uint64_t f00;
    _1407cff80_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _1407cff80_Page {
    _1407cff80_Entry* items[128];
    _1407cff80_Page* next;
};

struct _1407cff80_Iter {
    _1407cff80_Entry** cur;
    _1407cff80_Page* page;

    _1407cff80_Iter(_1407cff80_Entry** c, _1407cff80_Page* p) : cur(c), page(p) {}
    bool operator!=(const _1407cff80_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _1407cff80_Alloc {
    uint64_t unk00;
    _1407cff80_Alloc() { FUN_141b13830(this); }
};

struct _1407cff80_ChunkQueue {
    _1407cff80_Alloc alloc;
    _1407cff80_Page* head;
    _1407cff80_Page** tailNext;
    _1407cff80_Page* tail;
    _1407cff80_Page* freeList;
    _1407cff80_Entry** tailEnd;
    _1407cff80_Entry** headPtr;
    uint32_t count;

    _1407cff80_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_1407cff80_ChunkQueue() {
        FUN_1407cd680(this);
    }

    _1407cff80_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _1407cff80_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_1407cff80_Page*)FUN_141b138a0(this, sizeof(_1407cff80_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_1407cff80_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _1407cff80_Entry** EndPtr() const {
        _1407cff80_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _1407cff80_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _1407cff80_Iter(EndPtr(), NULL)
            : _1407cff80_Iter(head ? headPtr : NULL, head);
    }

    _1407cff80_Iter End() const {
        return _1407cff80_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_1407cff80::RehashClearTombstones() {
    if (count != 0) {
        _1407cff80_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _1407cff80_Entry* const* slot = &buckets[i];
            _1407cff80_Entry* e = *slot;
            if (e && e != (_1407cff80_Entry*)&DAT_1436cb104) {
                _1407cff80_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _1407cff80_Iter it = queue.Begin();
        _1407cff80_Iter end = queue.End();
        while (it != end) {
            _1407cff80_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _1407cff80_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_1407cff80
