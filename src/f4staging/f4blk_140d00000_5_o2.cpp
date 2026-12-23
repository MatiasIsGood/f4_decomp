// src/f4staging/f4blk_140d00000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stddef.h>
#include <stdint.h>
#include "BSSimpleList.h"

// @f4 0x140d050b0
namespace f4m_140d050b0 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* FUN_140d050b0(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_140d050b0

// @f4 0x140d05100
namespace f4m_140d05100 {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* FUN_140d05100(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::FUN_140d05100(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140d05100

// @f4 0x140d05180
namespace f4m_140d05180 {
// src: New Vegas Hash-map iterator advance and key/value output reference.
struct MapEntry
{
    MapEntry* next;
    unsigned int key;
    void* value;
};
struct PointerMap
{
    virtual void unknownVirtual();
    virtual unsigned int GetBucket(unsigned int key);
    unsigned int bucketCount;
    MapEntry** buckets;
    void __thiscall FUN_140d05180(MapEntry** position, unsigned int* outKey, void** outValue);
};
void PointerMap::FUN_140d05180(MapEntry** position, unsigned int* outKey, void** outValue)
{
    unsigned int bucket;
    {
        MapEntry* current = *position;
        *outKey = current->key;
        *outValue = current->value;
        if (current->next != 0)
        {
            *position = current->next;
        }
        else
        {
            bucket = GetBucket(current->key);
            ++bucket;
            for (; bucket < bucketCount; ++bucket)
            {
                current = buckets[bucket];
                if (current != 0)
                {
                    *position = current;
                    return;
                }
            }
            *position = 0;
        }
    }
}
}   // namespace f4m_140d05180

// @f4 0x140d053a0
namespace f4m_140d053a0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140d053a0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140d053a0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 12);
}
}   // namespace f4m_140d053a0

// @f4 0x140d053e0
namespace f4m_140d053e0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_140d053e0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140d053e0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 24);
}
}   // namespace f4m_140d053e0

// @f4 0x140d05460
namespace f4m_140d05460 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* initState);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool alignAligned);

typedef int32_t (*CmpFn_140d05460)(void* a, void* b);
typedef BSSimpleList<void*>* (*AllocFn_140d05460)(void* item, void* userData);

extern "C" void FUN_140d04610(BSSimpleList<void*>* self, void* const* item, AllocFn_140d05460 alloc, void* userData);

namespace sl_140d05460 {

struct ListNode : BSSimpleList<void*> {
    __forceinline ListNode(void* item) {
        m_item = item;
        m_pkNext = 0;
    }
    __forceinline static void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
};

} // namespace sl_140d05460

extern "C" void FUN_140d05460(BSSimpleList<void*>* self, void* const item, CmpFn_140d05460 cmp, AllocFn_140d05460 alloc, void* userData) {
    if (!item) {
        return;
    }
    void* val = item;
    bool inserted = false;
    BSSimpleList<void*>* prev = 0;
    BSSimpleList<void*>* cur = self;
    while (cur && !inserted) {
        if (!cur->m_item) {
            cur->m_item = val;
            inserted = true;
        } else if (cmp(val, cur->m_item) <= 0) {
            if (!prev) {
                FUN_140d04610(self, &item, alloc, userData);
            } else {
                BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05460::ListNode(val));
                prev->m_pkNext = n;
                n->m_pkNext = cur;
            }
            inserted = true;
        } else if (!cur->m_pkNext) {
            BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05460::ListNode(val));
            cur->m_pkNext = n;
            inserted = true;
        }
        prev = cur;
        cur = cur->m_pkNext;
    }
}
}   // namespace f4m_140d05460

// @f4 0x140d05600
namespace f4m_140d05600 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* initState);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool alignAligned);

typedef int32_t (*CmpFn_140d05600)(void* a, void* b);
typedef BSSimpleList<void*>* (*AllocFn_140d05600)(void* item, void* userData);

extern "C" void FUN_140d046b0(BSSimpleList<void*>* self, void* const* item, AllocFn_140d05600 alloc, void* userData);

namespace sl_140d05600 {

struct ListNode : BSSimpleList<void*> {
    __forceinline ListNode(void* item) {
        m_item = item;
        m_pkNext = 0;
    }
    __forceinline static void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
};

} // namespace sl_140d05600

extern "C" void FUN_140d05600(BSSimpleList<void*>* self, void* const item, CmpFn_140d05600 cmp, AllocFn_140d05600 alloc, void* userData) {
    if (!item) {
        return;
    }
    void* val = item;
    bool inserted = false;
    BSSimpleList<void*>* prev = 0;
    BSSimpleList<void*>* cur = self;
    while (cur && !inserted) {
        if (!cur->m_item) {
            cur->m_item = val;
            inserted = true;
        } else if (cmp(val, cur->m_item) <= 0) {
            if (!prev) {
                FUN_140d046b0(self, &item, alloc, userData);
            } else {
                BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05600::ListNode(val));
                prev->m_pkNext = n;
                n->m_pkNext = cur;
            }
            inserted = true;
        } else if (!cur->m_pkNext) {
            BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05600::ListNode(val));
            cur->m_pkNext = n;
            inserted = true;
        }
        prev = cur;
        cur = cur->m_pkNext;
    }
}
}   // namespace f4m_140d05600

// @f4 0x140d057a0
namespace f4m_140d057a0 {
// FUN_140d057a0: whether the two 32-bit values passed in are equal (the object itself is not used).
// src: reasoned (name unknown)
struct Object_140d057a0 {
    uint64_t unk00;  // 00

    bool FUN_140d057a0(uint32_t a_lhs, uint32_t a_rhs);
};

bool Object_140d057a0::FUN_140d057a0(uint32_t a_lhs, uint32_t a_rhs)
{
    return a_lhs == a_rhs;
}
}   // namespace f4m_140d057a0

// @f4 0x140d057b0
namespace f4m_140d057b0 {
// Reasoned: the bucket of a signed key (key modulo the bucket count at 0x08).
struct FUN_140d057b0_Table
{
    uint32_t FUN_140d057b0(int32_t key) const;

    uint64_t unk00;
    uint32_t bucketCount; // 0x08
};

uint32_t FUN_140d057b0_Table::FUN_140d057b0(int32_t key) const
{
    return (uint32_t)((uint64_t)(int64_t)key % (uint64_t)bucketCount);
}
}   // namespace f4m_140d057b0

// @f4 0x140d057c0
namespace f4m_140d057c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140d057c0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_140d057c0

// @f4 0x140d05800
namespace f4m_140d05800 {
// Does nothing (an empty override or callback).
void FUN_140d05800()
{
}
}   // namespace f4m_140d05800

// @f4 0x140d05810
namespace f4m_140d05810 {
// Does nothing (an empty override or callback).
void FUN_140d05810()
{
}
}   // namespace f4m_140d05810

// @f4 0x140d05820
namespace f4m_140d05820 {
void* FUN_140d05820(void* value)
{
    return value;
}
}   // namespace f4m_140d05820

// @f4 0x140d05830
namespace f4m_140d05830 {
void* FUN_140d05830(void* value)
{
    return value;
}
}   // namespace f4m_140d05830

// @f4 0x140d05840
namespace f4m_140d05840 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_140d05840(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140d05840

// @f4 0x140d05850
namespace f4m_140d05850 {
struct Record_140d05850
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_140d05850(const Record_140d05850* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_140d05850

// @f4 0x140d05860
namespace f4m_140d05860 {
extern char DAT_14378a010;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140d05860() const;
};

const void* BGSProcedureRangeExecState::FUN_140d05860() const
{
    return &DAT_14378a010;
}
}   // namespace f4m_140d05860

// @f4 0x140d05870
namespace f4m_140d05870 {
extern char DAT_14378a014;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140d05870() const;
};

const void* BGSProcedureRangeExecState::FUN_140d05870() const
{
    return &DAT_14378a014;
}
}   // namespace f4m_140d05870

// @f4 0x140d05880
namespace f4m_140d05880 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140d05880(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140d05880

// @f4 0x140d05890
namespace f4m_140d05890 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140d05890(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140d05890

// @f4 0x140d058a0
namespace f4m_140d058a0 {
// Table implementation of the form-change map held while a save is loaded.
// Real name: BSTScatterTableBase<...unsigned int,BGSFormChanges...>::Rehash  // src: PDB 1.10.155

struct ScrapHeap;  // src: PDB 1.10.155

struct BGSFormChanges
{
    int iChangeFlags;         // BGSChangeFlags
    char* pUnloadedFormBuffer;  // BGSSaveLoadBuffer holds only this pointer
};

struct BSTScatterTableEntry
{
    unsigned int uiKey;
    BGSFormChanges Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
    unsigned char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    BSTScatterTableEntry* pTable;

    void FUN_140d058a0();
};

void* FUN_141b13f70(ScrapHeap* pThreadScrapHeap, uint64_t uiSize, unsigned int uiAlignment);
void FUN_141b14580(ScrapHeap* pThreadScrapHeap, void* pMemory);
void FUN_141b107a0(unsigned int* pOut, unsigned int uiKey, unsigned int uiInitial);
void FUN_140d05ce0(BSTScatterTableBase* pOwner, BSTScatterTableEntry* pEntries, unsigned int uiHash,
                   BSTScatterTableEntry* pEntry);

void BSTScatterTableBase::FUN_140d058a0()
{
    unsigned int uiSize = this->uiSize;
    BSTScatterTableEntry* pOldTable = this->pTable;
    unsigned int uiNewSize = uiSize ? 2 * uiSize : 8;
    BSTScatterTableEntry* pNewTable =
        (BSTScatterTableEntry*)FUN_141b13f70(this->pThreadScrapHeap, 32LL * uiNewSize, 0x10u);
    this->uiSize = uiNewSize;
    this->uiFree = uiNewSize;
    this->pTable = pNewTable;
    this->uiLastFree = uiNewSize;
    if (pNewTable != nullptr && uiNewSize != 0)
    {
        BSTScatterTableEntry** ppNext = &pNewTable->pNext;
        do
        {
            *ppNext = nullptr;
            ppNext += 4;
            --uiNewSize;
        } while (uiNewSize != 0);
    }
    if (pOldTable != nullptr)
    {
        unsigned int uiHash;
        BSTScatterTableEntry* pEntry = pOldTable;
        for (; uiSize != 0; ++pEntry)
        {
            --uiSize;
            if (pEntry->pNext != nullptr)
            {
                FUN_141b107a0(&uiHash, pEntry->uiKey, 0);
                FUN_140d05ce0(this, this->pTable, uiHash, pEntry);
            }
        }
        FUN_141b14580(this->pThreadScrapHeap, pOldTable);
    }
}
}   // namespace f4m_140d058a0

// @f4 0x140d05970
namespace f4m_140d05970 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_140d05970
{
    unsigned __int64 key;
    void* value[3];
    Entry_FUN_140d05970* next;
};

struct Table_FUN_140d05970
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140d05970* entries;
};

void FUN_140d05e70(Table_FUN_140d05970* table, Entry_FUN_140d05970* entries, unsigned int hash, Entry_FUN_140d05970* source);

void FUN_140d05970(Table_FUN_140d05970* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140d05970* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140d05970* entries = (Entry_FUN_140d05970*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140d05970), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140d05970* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_140d05e70(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140d05970

// @f4 0x140d05a80
namespace f4m_140d05a80 {
struct UnkMap_140d05a80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140d05a80
{
    uint64_t unk00;
    UnkMap_140d05a80 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140d027c0(UnkMap_140d05a80* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_140d05a80(UnkOwner_140d05a80* a_this, const uint32_t* a_key)
{
    UnkMap_140d05a80* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140d027c0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140d05a80

// @f4 0x140d05ad0
namespace f4m_140d05ad0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140d027c0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140d05ad0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140d027c0(table, entries, count, key, &removed);
}
}   // namespace f4m_140d05ad0

// @f4 0x140d05af0
namespace f4m_140d05af0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140d05af0(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    FUN_140d05af0(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_140d05af0

// @f4 0x140d05bc0
namespace f4m_140d05bc0 {
// src: New Vegas Hash-map clear / remove all entries reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10(MapEntry*);
    virtual void vf14();
    virtual void vf18(MapEntry*);

    unsigned int unk04;
    MapEntry** unk08;
    int unk0C;

    void __thiscall FUN_140d05bc0();
};
void __thiscall PointerMap::FUN_140d05bc0()
{
    unsigned int index;

    for (index = 0; index < this->unk04; ++index)
    {
        while (this->unk08[index] != 0)
        {
            MapEntry* item = this->unk08[index];
            this->unk08[index] = this->unk08[index]->next;
            this->vf10(item);
            this->vf18(item);
        }
    }

    this->unk0C = 0;
}
}   // namespace f4m_140d05bc0

// @f4 0x140d05c70
namespace f4m_140d05c70 {
struct UnkMap_140d05c70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140d027c0(UnkMap_140d05c70* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_140d05c70(UnkMap_140d05c70* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140d027c0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140d05c70

// @f4 0x140d05ce0
namespace f4m_140d05ce0 {
struct SetEntry
{
    uint32_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_140d05ce0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b107a0(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140d05ce0

// @f4 0x140d05e70
namespace f4m_140d05e70 {
struct HashEntry
{
    uint64_t key;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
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

extern HashEntry* FUN_140d05100(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts an entry into a chained scatter table, moving the resident entry when it is not in its home bucket.
bool FUN_140d05e70(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140d05100(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140d05e70

// @f4 0x140d05fc0
namespace f4m_140d05fc0 {
// src: New Vegas Hash-map insert or update; second address reference.
struct AnimSequenceBase;
struct MapEntry
{
    MapEntry* m_pkNext;
    unsigned int m_uiKey;
    AnimSequenceBase* m_pkValue;
};

struct PointerMap
{
    virtual void Slot0();
    virtual unsigned int Hash(unsigned int key);
    virtual bool Equal(unsigned int key, unsigned int usKey);
    virtual void Slot3(MapEntry* node, unsigned int key, AnimSequenceBase* value);
    virtual void Slot4();
    virtual MapEntry* Slot5();
    unsigned int m_uiHashSize;
    MapEntry** m_ppkHashTable;
    unsigned int m_uiCount;
    void FUN_140d05fc0(unsigned int key, AnimSequenceBase* value);
};


void PointerMap::FUN_140d05fc0(unsigned int key, AnimSequenceBase* value)
{
    unsigned int index = Hash(key);
    MapEntry* item = m_ppkHashTable[index];
    unsigned int n = 0;
    while (item != 0)
    {
        n++;
        if (Equal(key, item->m_uiKey))
        {
            item->m_pkValue = value;
            return;
        }
        item = item->m_pkNext;
    }
    item = Slot5();
    Slot3(item, key, value);
    item->m_pkNext = m_ppkHashTable[index];
    m_ppkHashTable[index] = item;
    m_uiCount++;
}
}   // namespace f4m_140d05fc0
