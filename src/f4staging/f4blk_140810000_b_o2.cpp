// src/f4staging/f4blk_140810000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>

// @f4 0x14081b040
namespace f4m_14081b040 {
struct _14081b040_Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct _14081b040_Ptr {
    _14081b040_Ref* p;
    ~_14081b040_Ptr() {
        _14081b040_Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct _14081b040_Arr {
    _14081b040_Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall _14081b040_Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    _14081b040_Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~_14081b040_Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}
}   // namespace f4m_14081b040

// @f4 0x14081b100
namespace f4m_14081b100 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b14580(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->FUN_141b14580(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData> (96 bytes, read from the page size).  src: reasoned
struct BSTTupleSubgraphIdentifierBGSSynchronizedAnimationManager_SceneEventDataItem {
    uint8_t bytes[0x60];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleSubgraphIdentifierBGSSynchronizedAnimationManager_SceneEventDataItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_14081b100

// @f4 0x14081b180
namespace f4m_14081b180 {
// addr: 0x14081b180

class MemoryManager_14081b180
{
protected:
    static void FUN_141b0f450(char* apInstance, unsigned int* apState);
public:
    void FUN_141b0f2e0(void* apMemory, bool abAligned);
    static void FreeAligned(void* apMemory)
    {
        if (apMemory)
        {
            extern unsigned int DAT_1438cce00;
            extern MemoryManager_14081b180 DAT_1438cc980;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450((char*)&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.FUN_141b0f2e0(apMemory, true);
        }
    }
};

struct SceneEventPage_14081b180
{
    char data[0xc00];
    SceneEventPage_14081b180* pNext;
};

class SceneEventArena_14081b180
{
public:
    void FUN_14081b180(bool abFreeMemory);

    SceneEventPage_14081b180* pHead;
    SceneEventPage_14081b180** ppTail;
    SceneEventPage_14081b180* pCurr;
    SceneEventPage_14081b180* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: Fallout object arena page removal (PC_PDB_2019 0x14081b180)
void SceneEventArena_14081b180::FUN_14081b180(bool abFreeMemory)
{
    SceneEventPage_14081b180* head = pHead;
    SceneEventPage_14081b180* next = pHead->pNext;
    if (head == pCurr)
    {
        ppTail = &pHead;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        pCurr = 0;
    }
    else
    {
        pCurrHeadPos = (char*)next;
    }
    if (abFreeMemory)
    {
        MemoryManager_14081b180::FreeAligned(head);
    }
    else
    {
        head->pNext = pAvail;
        pAvail = pHead;
    }
    pHead = next;
}
}   // namespace f4m_14081b180

// @f4 0x14081b230
namespace f4m_14081b230 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b14580(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->FUN_141b14580(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData> (96 bytes, read from the page size).  src: reasoned
struct BSTTupleBSFixedStringBGSSynchronizedAnimationManager_SceneEventDataItem {
    uint8_t bytes[0x60];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleBSFixedStringBGSSynchronizedAnimationManager_SceneEventDataItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_14081b230

// @f4 0x14081b2b0
namespace f4m_14081b2b0 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b14580(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->FUN_141b14580(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// class key unknown (no RTTI)
class CharacterData {
public:
    uint8_t bytes[0x150];  // src: reasoned (the page holds 32 items)
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<CharacterData, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_14081b2b0

// @f4 0x14081b330
namespace f4m_14081b330 {
// src: reasoned name. The heap the pool takes its blocks from; 0x141b13f70 is its Allocate(size, alignment).
class PoolHeap {
public:
    void* FUN_141b13f70(size_t size, uint32_t alignment);
};

// src: reasoned name. One pool block: 32 items of 0x60 bytes, then the link to the next block.
struct PoolBlock60 {
    char items[0xc00];  // 000
    PoolBlock60* next;  // c00
};

// src: reasoned name. A pool of 0x60-byte items carved out of linked blocks.
struct ItemPool60 {
    PoolHeap* heap;            // 00
    void* unk08;               // 08
    PoolBlock60** tail;        // 10  link field of the last block
    PoolBlock60* current;      // 18  block items are taken from
    PoolBlock60* freeBlocks;   // 20  blocks to reuse
    char* cursor;              // 28  next free item in the current block
    PoolBlock60* first;        // 30
    uint32_t count;            // 38
};

// src: reasoned name. Returns room for one more item, starting a new block (reused or from the heap) when the
// current one is full.
void* FUN_14081b330(ItemPool60* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0xc00) {
        PoolBlock60* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock60*>(pool->heap->FUN_141b13f70(sizeof(PoolBlock60), 0x10));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 0x60;
    return item;
}
}   // namespace f4m_14081b330

// @f4 0x14081b3c0
namespace f4m_14081b3c0 {
struct MemoryManager;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name (the global memory manager and its init state)
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

// src: reasoned name
struct Item {
    char unknown000[0x60];
};

// 32 items plus a link to the next block.  src: reasoned name
struct Block {
    Item items[32];
    Block* next;
};

// src: reasoned name
struct ItemPool {
    void* unknown000;
    Block** tail;
    Block* current;
    Block* free;
    Item* next;
    Block* first;
    uint32_t count;
};

// Hands out the next item, taking a new block when the current one is full.  src: reasoned name
Item* FUN_14081b3c0(ItemPool* pool)
{
    if (!pool->current || pool->next == (Item*)&pool->current->next) {
        Block* block = pool->free;
        if (block) {
            pool->free = block->next;
        } else {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            block = (Block*)FUN_141b0efd0(&DAT_1438cc980, sizeof(Block), 0x10, true);
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->next = (Item*)block;
        if (!pool->first)
            pool->first = block;
    }
    Item* item = pool->next;
    ++pool->count;
    pool->next = item + 1;
    return item;
}
}   // namespace f4m_14081b3c0

// @f4 0x14081b480
namespace f4m_14081b480 {
// src: reasoned name. The heap the pool takes its blocks from; 0x141b13f70 is its Allocate(size, alignment).
class PoolHeap {
public:
    void* FUN_141b13f70(size_t size, uint32_t alignment);
};

// src: reasoned name. One pool block: 32 items of 0x60 bytes, then the link to the next block.
struct PoolBlock60 {
    char items[0xc00];  // 000
    PoolBlock60* next;  // c00
};

// src: reasoned name. A pool of 0x60-byte items carved out of linked blocks.
struct ItemPool60 {
    PoolHeap* heap;            // 00
    void* unk08;               // 08
    PoolBlock60** tail;        // 10  link field of the last block
    PoolBlock60* current;      // 18  block items are taken from
    PoolBlock60* freeBlocks;   // 20  blocks to reuse
    char* cursor;              // 28  next free item in the current block
    PoolBlock60* first;        // 30
    uint32_t count;            // 38
};

// src: reasoned name. Returns room for one more item, starting a new block (reused or from the heap) when the
// current one is full.
void* FUN_14081b480(ItemPool60* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0xc00) {
        PoolBlock60* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock60*>(pool->heap->FUN_141b13f70(sizeof(PoolBlock60), 0x10));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 0x60;
    return item;
}
}   // namespace f4m_14081b480

// @f4 0x14081b510
namespace f4m_14081b510 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object6* m10; // +0x10
    Object2* m18; // +0x18
    Object3* m20; // +0x20
    Object7* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x2a00];
    unsigned char m2a00; // +0x2a00
};

struct Object3
{
    uint8_t pad0[0x2a00];
    void* m2a00; // +0x2a00
};

struct Object4
{
    uint8_t pad0[0x2a00];
    unsigned char m2a00; // +0x2a00
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x150];
    unsigned char m150; // +0x150
};

void* FUN_141b13f70(void*, int, int);

void* FUN_14081b510(Object* apArg1)
{
    void* value;
    void* result;
    Object5* sub;
    void* value6;
    Object7* value8;
    if (apArg1->m18 != 0)
    {
        if ((void*)apArg1->m28 != (void*)&apArg1->m18->m2a00)
        {
            goto L_7b;
        }
    }
    Object4* value3;
    void* value4;
    if (apArg1->m20 != 0)
    {
        value = apArg1->m20;
        apArg1->m20 = (Object3*)apArg1->m20->m2a00;
        value3 = (Object4*)value;
        value4 = apArg1->m20->m2a00;
    }
    else
    {
        result = FUN_141b13f70(apArg1->m0, 0x2a08, 0x10);
        value3 = (Object4*)result;
        value4 = result;
    }
    if (value3 != 0)
    {
        sub = (Object5*)&value3->m2a00;
        sub->m0 = 0;
        value6 = apArg1->m10;
        apArg1->m10->m0 = value3;
        apArg1->m10 = (Object6*)sub;
    }
    apArg1->m18 = (Object2*)value3;
    apArg1->m28 = (Object7*)value3;
    if (apArg1->m30 == 0)
    {
        apArg1->m30 = value3;
    }
    L_7b: ;
    value8 = apArg1->m28;
    ++apArg1->m38;
    apArg1->m28 = (Object7*)&value8->m150;
    return value8;
}
}   // namespace f4m_14081b510

// @f4 0x14081b5b0
namespace f4m_14081b5b0 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x8-byte items to 0x141b10f40 with a heap-allocator functor.
void FUN_14081b5b0(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    FUN_141b10f40(&static_cast<BSTArrayBase&>(*array), allocator, capacity, count, 0x8);
}
}   // namespace f4m_14081b5b0

// @f4 0x14081b620
namespace f4m_14081b620 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_14081a0a0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14081b620(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_14081a0a0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14081b620

// @f4 0x14081b770
namespace f4m_14081b770 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_14081b770(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_14081a100(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_14081b770(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_14081a100(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_14081b770

// @f4 0x14081b8c0
namespace f4m_14081b8c0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_14081b8c0(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_14081a160(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_14081b8c0(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_14081a160(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_14081b8c0

// @f4 0x14081ba10
namespace f4m_14081ba10 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14081ba10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140815c50(HashMap_14081ba10* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14081aac0(HashMap_14081ba10* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14081ba10(HashMap_14081ba10* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140815c50(map, map->entries, hash, key, value, &existed))
    {
        FUN_14081aac0(map);
    }
}
}   // namespace f4m_14081ba10

// @f4 0x14081baa0
namespace f4m_14081baa0 {
struct HashMap_14081baa0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140815dc0(HashMap_14081baa0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14081abd0(HashMap_14081baa0* map);

void FUN_14081baa0(HashMap_14081baa0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140815dc0(map, map->entries, keyHash, key, value, &result))
        FUN_14081abd0(map);
}
}   // namespace f4m_14081baa0

// @f4 0x14081bb30
namespace f4m_14081bb30 {
struct HashMap_14081bb30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140815f30(HashMap_14081bb30* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14081ace0(HashMap_14081bb30* map);

void FUN_14081bb30(HashMap_14081bb30* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140815f30(map, map->entries, keyHash, key, value, &result))
        FUN_14081ace0(map);
}
}   // namespace f4m_14081bb30

// @f4 0x14081bd00
namespace f4m_14081bd00 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_14081af70(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_14081bd00(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_14081af70(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_14081bd00
