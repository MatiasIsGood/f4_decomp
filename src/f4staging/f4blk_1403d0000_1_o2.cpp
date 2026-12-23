// src/f4staging/f4blk_1403d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <atomic>
#include <string.h>
#include <new>

// @f4 0x1403d10a0
namespace f4m_1403d10a0 {
extern "C" void FUN_141b14580(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void FUN_1403d10a0(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            FUN_141b14580(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_1403d10a0

// @f4 0x1403d1140
namespace f4m_1403d1140 {
extern "C" void FUN_141b14580(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void FUN_1403d1140(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            FUN_141b14580(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_1403d1140

// @f4 0x1403d11e0
namespace f4m_1403d11e0 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void FUN_1403d11e0(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1403d11e0

// @f4 0x1403d12a0
namespace f4m_1403d12a0 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void FUN_1403d12a0(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1403d12a0

// @f4 0x1403d1360
namespace f4m_1403d1360 {
struct RefCounted_1403d1360
{
    virtual void unk00();
    virtual void unk08();
    long refCount;              
};

struct HashEntry_1403d1360
{
    uint32_t key;               
    uint32_t unk04;
    RefCounted_1403d1360* value; 
    RefCounted_1403d1360* unk10; 
};

struct HashTable_1403d1360
{
    int unk00;
    uint32_t count;      
    uint32_t limit;      
    uint32_t unk0C;      
    void* end;           
    int unk18;
    HashEntry_1403d1360* buckets;   
};

typedef void (*ReleaseEntryFn_1403d1360)(uint32_t* key, RefCounted_1403d1360** value);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void*, int*);
void FUN_141b0f2e0(uint64_t*, void*, int);

void FUN_1403d1360(HashTable_1403d1360* table, ReleaseEntryFn_1403d1360 release, bool freeBuckets)
{
    HashEntry_1403d1360* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->unk10 != 0)
            {
                uint32_t key = entry->key;
                release(&key, &entry->value);
                RefCounted_1403d1360* value = entry->value;
                entry->unk10 = 0;
                if (value != 0 && _InterlockedDecrement(&value->refCount) == 0)
                    value->unk08();
            }
            ++entry;
        }
        if (freeBuckets)
        {
            HashEntry_1403d1360* block = table->buckets;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(reinterpret_cast<uint64_t*>(&DAT_1438cc980), &DAT_1438cce00);
            FUN_141b0f2e0(reinterpret_cast<uint64_t*>(&DAT_1438cc980), block, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace f4m_1403d1360

// @f4 0x1403d1440
namespace f4m_1403d1440 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class TableValue {
public:
    virtual ~TableValue();

    volatile long refCount;
};

struct TableEntry {
    TableValue* value;
    TableEntry* next;
};

typedef void (*EntryCallback)(TableEntry* entry, TableEntry* same);

struct ScatterTable {
    void FUN_1403d1440(EntryCallback callback, bool release);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    TableEntry* entries;
};

// Clears every entry (optionally freeing the storage).
void ScatterTable::FUN_1403d1440(EntryCallback callback, bool release) {
    TableEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                callback(entry, entry);
                TableValue* value = entry->value;
                entry->next = 0;
                if (value && _InterlockedDecrement(&value->refCount) == 0) {
                    delete value;
                }
            }
            ++entry;
        }
        if (release) {
            TableEntry* block = entries;
            GetMemoryManager()->Deallocate(block, false);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    uint32_t size = capacity;
    free = size;
    unk0c = size;
}
}   // namespace f4m_1403d1440

// @f4 0x1403d1550
namespace f4m_1403d1550 {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void FUN_1403dc690(PointerArray* array, uint32_t index, uint32_t count);

bool FUN_1403d1550(PointerArray* array, void* const* item)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->heap.data)[i] == *item) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        FUN_1403dc690(array, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace f4m_1403d1550

// @f4 0x1403d15c0
namespace f4m_1403d15c0 {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void FUN_1403dc690(PointerArray* array, uint32_t index, uint32_t count);

bool FUN_1403d15c0(PointerArray* array, void* const* item)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->heap.data)[i] == *item) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        FUN_1403dc690(array, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace f4m_1403d15c0

// @f4 0x1403d1630
namespace f4m_1403d1630 {
unsigned char FUN_1403d1630(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned int v1010;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1001;
    unsigned char v1016;
    __int64 v1019;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1025;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    v1004 = (__int64)((__int64)(a1));
    v1005 = (__int64)((__int64)(a0));
    do {
        v1006 = (unsigned int)(*(int*)((char*)(v1005) + 248));
        v1007 = (unsigned int)((unsigned int)0);
        v1008 = (unsigned int)(v1006);
        if (v1006 != (unsigned int)0) {
            v1009 = (unsigned int)(*(int*)((char*)(v1004)));
            do {
                v1010 = (unsigned int)(v1008 + v1007);
                v1011 = (unsigned int)(v1010 >> (int)1);
                v1012 = (unsigned int)(v1011);
                v1013 = (__int64)(v1012 + v1012);
                if (v1009 <= (unsigned int)*(int*)((char*)(v1005) + (v1013)*8)) {
                    v1008 = (unsigned int)(v1011);
                } else {
                    v1007 = (unsigned int)(v1011 + (unsigned int)1);
                }
            } while (v1007 < v1008);
            if (v1008 < v1006) {
                v1014 = (unsigned int)(v1008);
                v1015 = (__int64)(v1014 + v1014);
                if ((int)*(int*)((char*)(v1005) + (v1015)*8) == (int)(v1009)) goto L1403d16ad;
            }
        }
        v1001 = (unsigned int)(v1008);
        v1005 = (__int64)(*(__int64*)((char*)(v1005) + (v1001)*8 + 160));
    } while (v1005 != (__int64)0);
    v1016 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1016);
    L1403d16ad:;
    v1019 = (__int64)(*(__int64*)((char*)((__int64)(a2))));
    v1022 = (unsigned int)(v1008);
    v1023 = (__int64)(v1022 + v1022);
    v1024 = (__int64)(*(__int64*)((char*)(v1005) + (v1023)*8 + 8));
    *(__int64*)((char*)(v1019)) = (__int64)(v1024);
    v1025 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1025);
}
}   // namespace f4m_1403d1630

// @f4 0x1403d16d0
namespace f4m_1403d16d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

// A node of a B-tree keyed by unsigned 32-bit hashes.
struct BTreeNode
{
    uint32_t keys[8];        // 0x00
    BTreeNode* children[9];  // 0x20
    uint32_t count;          // 0x68

    bool FUN_1403d16d0(const uint32_t* key);
};

// Looks a key up in a B-tree, descending through the child at the lower bound.
bool BTreeNode::FUN_1403d16d0(const uint32_t* key)
{
    BTreeNode* node = this;
    do
    {
        uint32_t count = node->count;
        uint32_t low = 0;
        uint32_t index = node->count;
        if (count != 0)
        {
            uint32_t target = *key;
            while (low < index)
            {
                uint32_t mid = (low + index) / 2;
                if (target <= node->keys[mid])
                    index = mid;
                else
                    low = mid + 1;
            }
            if (index < count && node->keys[index] == target)
                return true;
        }
        node = node->children[index];
    } while (node);
    return false;
}
}   // namespace f4m_1403d16d0

// @f4 0x1403d1760
namespace f4m_1403d1760 {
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

extern "C" ScatterTableEntry* FUN_1403db0f0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_1403d1760(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_1403d1760(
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
                ScatterTableEntry* freeEntry = FUN_1403db0f0(this, entries);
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
}   // namespace f4m_1403d1760

// @f4 0x1403d18d0
namespace f4m_1403d18d0 {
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

extern "C" ScatterTableEntry* FUN_1403db150(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_1403d18d0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_1403d18d0(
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
                ScatterTableEntry* freeEntry = FUN_1403db150(this, entries);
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
}   // namespace f4m_1403d18d0

// @f4 0x1403d1a40
namespace f4m_1403d1a40 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct WaterUpdate {
    void* vftable;
    volatile long refCount;
};
struct WaterUpdatePtr {
    WaterUpdate* pPtr;
    WaterUpdatePtr(const WaterUpdatePtr& arOther) : pPtr(arOther.pPtr) {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->refCount);
    }
    WaterUpdatePtr& operator=(const WaterUpdatePtr& arOther) {
        pPtr = arOther.pPtr;
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->refCount);
        return *this;
    }
};
struct HandleEntry {
    WaterUpdatePtr key;
    HandleEntry* next;
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* FUN_1403db1b0(HandleEntry* apEntries);
    bool FUN_1403d1a40(HandleEntry* apTable, unsigned int auiHashValue, const WaterUpdatePtr& aKey, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403d1a40
bool HandleKernel::FUN_1403d1a40(HandleEntry* apTable, unsigned int auiHashValue, const WaterUpdatePtr& aKey, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            new (&pEntry->key) WaterUpdatePtr(aKey);
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key.pPtr == aKey.pPtr) {
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = FUN_1403db1b0(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->key.pPtr), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        new (&pFree->key) WaterUpdatePtr(aKey);
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        new (&pEntry->key) WaterUpdatePtr(aKey);
                                    pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1403d1a40

// @f4 0x1403d1ba0
namespace f4m_1403d1ba0 {
struct Arg;
void FUN_1403d0cf0(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_1403d1ba0(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_1403d0cf0(a, b, c, d, false);
}
}   // namespace f4m_1403d1ba0

// @f4 0x1403d1bc0
namespace f4m_1403d1bc0 {
struct Arg;
void FUN_1400a68f0(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_1403d1bc0(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_1400a68f0(a, b, c, d, false);
}
}   // namespace f4m_1403d1bc0

// @f4 0x1403d1be0
namespace f4m_1403d1be0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1403dc250(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1403d1760(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1403d1be0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1403d1760(table, table->entries, keyHash, key, value, extra)) {
        FUN_1403dc250(table);
    }
}
}   // namespace f4m_1403d1be0

// @f4 0x1403d1c70
namespace f4m_1403d1c70 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1403dc320(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1403d18d0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1403d1c70(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1403d18d0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1403dc320(table);
    }
}
}   // namespace f4m_1403d1c70

// @f4 0x1403d1d00
namespace f4m_1403d1d00 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1403dc3f0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1403d1a40(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1403d1d00(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1403d1a40(table, table->entries, keyHash, key, value, extra)) {
        FUN_1403dc3f0(table);
    }
}
}   // namespace f4m_1403d1d00

// @f4 0x1403d1d90
namespace f4m_1403d1d90 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_1403cc300(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1403d1d90(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1403cc300(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1403d1d90(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403d1d90

// @f4 0x1403d1e60
namespace f4m_1403d1e60 {
struct Node_1403d1e60;
struct Leaf_1403d1e60;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1403d1e60 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1403d1e60* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1403d1e60* AsLeaf();
};

struct Node_1403d1e60 {
    uint8_t unk00[0x128];
    Object_1403d1e60** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1403ca2c0(void* visitor, Leaf_1403d1e60* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1403d1e60(Object_1403d1e60* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1403d1e60* leaf = object->AsLeaf()) {
            result = FUN_1403ca2c0(visitor, leaf);
        } else if (Node_1403d1e60* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1403d1e60* child = node->children[i];
                result = FUN_1403d1e60(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1403d1e60

// @f4 0x1403d1f20
namespace f4m_1403d1f20 {
struct Node_1403d1f20;
struct Leaf_1403d1f20;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1403d1f20 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1403d1f20* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1403d1f20* AsLeaf();
};

struct Node_1403d1f20 {
    uint8_t unk00[0x128];
    Object_1403d1f20** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1403cc3e0(void* visitor, Leaf_1403d1f20* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1403d1f20(Object_1403d1f20* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1403d1f20* leaf = object->AsLeaf()) {
            result = FUN_1403cc3e0(visitor, leaf);
        } else if (Node_1403d1f20* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1403d1f20* child = node->children[i];
                result = FUN_1403d1f20(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1403d1f20

// @f4 0x1403d1fe0
namespace f4m_1403d1fe0 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_1403c84b0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1403d1fe0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1403c84b0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1403d1fe0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403d1fe0
