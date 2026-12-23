// src/f4staging/f4blk_141710000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141718020
namespace f4m_141718020 {
// A Havok reference-counted object.  src: modding community (hkReferencedObject)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject();

    void removeReference() {
        if (memSizeAndFlags != 0) {
            long old;
            long updated;
            do {
                old = referenceCount;
                updated = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&referenceCount, updated, old) != old);
            if (static_cast<uint16_t>(updated) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        volatile long referenceCount;
        struct {
            uint16_t count;
            uint16_t memSizeAndFlags;
        };
    };
};

struct RefSlot {
    hkReferencedObject* object;
};

void FUN_141884380(RefSlot* slot, hkReferencedObject* object);

// A small array block: inline storage when the top capacity bit is set.
struct SmallRefArray {
    RefSlot* GetData() { return (capacity & 0x80000000) != 0 ? reinterpret_cast<RefSlot*>(&heap) : heap; }

    uint32_t capacity;
    uint32_t unk04;
    RefSlot* heap;
};

// Fills count slots from index with object, then drops the caller's reference.
void FUN_141718020(SmallRefArray* array, uint32_t index, uint32_t count, hkReferencedObject** object) {
    RefSlot* slot = &array->GetData()[index];
    if (count) {
        size_t remaining = count;
        do {
            if (slot) {
                FUN_141884380(slot, *object);
            }
            ++slot;
        } while (--remaining);
    }
    if (*object) {
        (*object)->removeReference();
    }
    *object = 0;
}
}   // namespace f4m_141718020

// @f4 0x1417180d0
namespace f4m_1417180d0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_1417180d0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_1417180d0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1417180d0

// @f4 0x141718140
namespace f4m_141718140 {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool FUN_141718140(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->size - 1) & hash];
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->value;
    }
    return hit;
}
}   // namespace f4m_141718140

// @f4 0x1417181b0
namespace f4m_1417181b0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_1417181b0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1417181b0

// @f4 0x141718270
namespace f4m_141718270 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_141718270(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141718270

// @f4 0x141718330
namespace f4m_141718330 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_14171a350(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_141718330(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_141718330(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_14171a350(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141718330

// @f4 0x1417184a0
namespace f4m_1417184a0 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_14171a3b0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_1417184a0(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_14171a3b0(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1417184a0

// @f4 0x141718610
namespace f4m_141718610 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14171b300(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141718330(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141718610(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141718330(table, table->entries, keyHash, key, value, extra)) {
        FUN_14171b300(table);
    }
}
}   // namespace f4m_141718610

// @f4 0x1417186a0
namespace f4m_1417186a0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14171b410(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1417184a0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1417186a0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1417184a0(table, table->entries, keyHash, key, value, extra)) {
        FUN_14171b410(table);
    }
}
}   // namespace f4m_1417186a0

// @f4 0x141718a60
namespace f4m_141718a60 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142dc2078;   // CleanupQueue vftable
extern void* DAT_145b05780;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void FUN_141718b30(ItemQueue_140d261c0* queue);
void FUN_141b66d40(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        FUN_141718b30(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* FUN_141718a60();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::FUN_141718a60()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145b05780 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142dc2078;
    queue.Init();
    if (DAT_145a73d10)
        FUN_141b66d40(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_141718a60

// @f4 0x141718b10
namespace f4m_141718b10 {
void FUN_141718b30(void* apThis);

void* FUN_141718b10(void* apThis)
{
	FUN_141718b30(apThis);
	return apThis;
}
}   // namespace f4m_141718b10

// @f4 0x141718b30
namespace f4m_141718b30 {
struct BehaviorGraphQueueItem {
    void* object;

    BehaviorGraphQueueItem() : object(0) {}
};

struct BehaviorGraphPointerQueue {
    BehaviorGraphQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    BehaviorGraphPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void FUN_141719880(BehaviorGraphPointerQueue* queue, BehaviorGraphQueueItem* item);

// src: Reasoned from the BehaviorGraphQueuePolicy caller and the BSTLocklessQueue object layout.
struct BehaviorGraphObjectQueue {
    BehaviorGraphQueueItem data[64];
    BehaviorGraphPointerQueue queued;
    BehaviorGraphPointerQueue free;

    BehaviorGraphObjectQueue();
};

BehaviorGraphObjectQueue::BehaviorGraphObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        FUN_141719880(&free, &data[i]);
}
}   // namespace f4m_141718b30

// @f4 0x141718d40
namespace f4m_141718d40 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* FUN_141718d40(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_141718d40

// @f4 0x141718d80
namespace f4m_141718d80 {
extern "C" void __fastcall FUN_141718b30(void* self);

struct _141718d80_Base {
    _141718d80_Base() { FUN_141718b30(this); }
    uint8_t pad[0xe00];
};

struct _141718d80_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _141718d80_Lock() : threadId(0), lockCount(0) {}
};

struct _141718d80_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _141718d80_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _141718d80_Cls : public _141718d80_Base {
public:
    // src: reasoned name
    _141718d80_Cls();
private:
    _141718d80_Lock lock_;
    _141718d80_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_141718d80_Cls::_141718d80_Cls() : _141718d80_Base(), lock_(), sub_() {}
}   // namespace f4m_141718d80

// @f4 0x141718e90
namespace f4m_141718e90 {
void FUN_141719bd0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_141718e90(void* apArg1)
{
    FUN_141719bd0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_141718e90

// @f4 0x141718eb0
namespace f4m_141718eb0 {
void FUN_141719bd0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_141718eb0(void* apArg1)
{
    FUN_141719bd0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_141718eb0

// @f4 0x141718f30
namespace f4m_141718f30 {
// src: PC_PDB_2019 0x141718f30

class hkbBehaviorGraph : public hkReferencedObject {};
struct BSTSmartPointerHavokRefCount {
    __forceinline static void Release(hkReferencedObject* p) {
        p->removeReference();
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* ptr;
    __forceinline ~BSTSmartPointer() {
        if (ptr) {
            RefCount::Release(ptr);
        }
    }
};

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t align);
    void Deallocate(void* p);
};

class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
    ~BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void* Allocate(uint32_t auiSize) const;
    void Deallocate(void* apMemory) const;
};

template <uint32_t Align>
struct BSTObjectArenaScrapAlignAlloc : public BSTObjectArenaScrapAllocBase {
    __forceinline void Deallocate(void* apMemory) const {
        pScrapHeap->Deallocate(apMemory);
    }
};

struct BSTObjectArenaHeapAlloc {
    void* Allocate(uint32_t auiSize) const;
    void Deallocate(void* apMemory) const;
};

template <class T, class AllocT, uint32_t PageCount>
class BSTObjectArena : public AllocT {
public:
    static const size_t BufferSizeC = PageCount * sizeof(T);

    struct Page {
        char cBuffer[BufferSizeC];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    __forceinline void FreeHeadPage(bool abFreeMemory) {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (abFreeMemory) {
            this->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    __forceinline void PopFront(bool abFreeMemory = false) {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        char* endBuf = pHead->cBuffer + BufferSizeC;
        if (pCurrHeadPos >= endBuf) {
            FreeHeadPage(abFreeMemory);
        }
        --Size;
    }

    __forceinline void ClearImpl(bool abFreeMemory) {
        while (Size != 0) {
            PopFront(abFreeMemory);
        }
        while (pHead != 0) {
            FreeHeadPage(abFreeMemory);
        }
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        if (abFreeMemory) {
            while (pAvail != 0) {
                Page* next = pAvail->pNext;
                this->Deallocate(pAvail);
                pAvail = next;
            }
        }
    }

    void Clear(bool abFreeMemory = false);

    __forceinline char* ObtainAddPosition() {
        if (!pCurr || pCurrAddPos == pCurr->cBuffer + BufferSizeC) {
            Page* page = pAvail;
            if (page) {
                pAvail = page->pNext;
            } else {
                page = static_cast<Page*>(this->Allocate(sizeof(Page)));
            }
            if (page) {
                page->pNext = 0;
                *ppTail = page;
                ppTail = &page->pNext;
            } else {
                page = 0;
            }
            pCurr = page;
            pCurrAddPos = reinterpret_cast<char*>(page);
            if (!pCurrHeadPos) {
                pCurrHeadPos = reinterpret_cast<char*>(page);
            }
        }
        char* pos = pCurrAddPos;
        ++Size;
        pCurrAddPos = pos + sizeof(T);
        return pos;
    }

    __forceinline void AddInline(const T& arItem) {
        char* pos = ObtainAddPosition();
        if (pos) {
            ::new (pos) T(arItem);
        }
    }

    ~BSTObjectArena();
};

template <>
BSTObjectArena<BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>, BSTObjectArenaHeapAlloc, 256>::~BSTObjectArena() {
    ClearImpl(true);
}
}   // namespace f4m_141718f30
