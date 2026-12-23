// src/f4staging/f4blk_140750000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x140753010
namespace f4m_140753010 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14074c1d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140753010(void* apArg1, int apArg2)
{
    FUN_14074c1d0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140753010

// @f4 0x140753070
namespace f4m_140753070 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14074da80(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140753070(void* apArg1, int apArg2)
{
    FUN_14074da80(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140753070

// @f4 0x1407530d0
namespace f4m_1407530d0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1407530d0(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1407530d0

// @f4 0x140753130
namespace f4m_140753130 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_140753130(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_140753130

// @f4 0x140753190
namespace f4m_140753190 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140753190(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140753190

// @f4 0x1407531f0
namespace f4m_1407531f0 {
class ScrapHeap;    // src: PDB 1.10.155
class NavMeshInfo;  // src: PDB 1.10.155

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    NavMeshInfo** pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t FUN_141b10d80(BSTArrayBase* base, ScrapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<NavMeshInfo *, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct NavMeshInfoScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<NavMeshInfo *, BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
uint32_t FUN_1407531f0(NavMeshInfoScrapArray* array, NavMeshInfo* const* value)
{
    ScrapAllocatorFunctor functor;
    functor.vftable = DAT_142c49db8;
    functor.pAllocator = &array->allocator;
    uint32_t index = FUN_141b10d80(&array->base, &functor, array->allocator.uiAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        NavMeshInfo** dest = &array->allocator.pBuffer[index];
        if (dest != nullptr)
        {
            *dest = *value;
        }
    }
    return index;
}
}   // namespace f4m_1407531f0

// @f4 0x140753250
namespace f4m_140753250 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_140753250(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_140753250

// @f4 0x1407532b0
namespace f4m_1407532b0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t FUN_1407532b0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1407532b0()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1407532b0

// @f4 0x1407532f0
namespace f4m_1407532f0 {
struct BSNavmeshInfo;  // BSNavmeshInfo
class ScrapHeap;

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
struct BSNavmeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshInfo*));
}
}   // namespace f4m_1407532f0

// @f4 0x140753330
namespace f4m_140753330 {
struct BSNavmeshInfo;  // BSNavmeshInfo

// BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>
struct BSNavmeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshInfoPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshInfo*));
}
}   // namespace f4m_140753330

// @f4 0x140753370
namespace f4m_140753370 {
struct NavMeshInfo;  // NavMeshInfo
class ScrapHeap;

// BSTArray<NavMeshInfo*, BSScrapArrayAllocator>
struct NavMeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NavMeshInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NavMeshInfo*));
}
}   // namespace f4m_140753370

// @f4 0x1407533b0
namespace f4m_1407533b0 {
struct UInt64;  // unsigned___int64
class ScrapHeap;

// BSTArray<unsigned___int64, BSScrapArrayAllocator>
struct UInt64ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UInt64ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(unsigned___int64) */);
}
}   // namespace f4m_1407533b0

// @f4 0x1407533f0
namespace f4m_1407533f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1407533f0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1407533f0

// @f4 0x140753440
namespace f4m_140753440 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140753440(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140753440

// @f4 0x140753590
namespace f4m_140753590 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140753590(bool enable);
};

void NiCamera::FUN_140753590(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140753590

// @f4 0x1407535c0
namespace f4m_1407535c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1407535c0(bool enable);
};

void NiCamera::FUN_1407535c0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1407535c0

// @f4 0x1407535f0
namespace f4m_1407535f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1407535f0(bool enable);
};

void NiCamera::FUN_1407535f0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1407535f0

// @f4 0x140753620
namespace f4m_140753620 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140753620(bool enable);
};

void NiCamera::FUN_140753620(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140753620

// @f4 0x140753740
namespace f4m_140753740 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140753740(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140753740

// @f4 0x140753780
namespace f4m_140753780 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140753780(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140753780

// @f4 0x140753960
namespace f4m_140753960 {
// One entry of the hash map: key, value, chain link.
struct Entry140753960 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140753960* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140753960 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140753960* sentinel;   // 10 (end of chain)

    Entry140753960* FUN_140753960(Entry140753960* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140753960* ScatterTable140753960::FUN_140753960(Entry140753960* entries, uint32_t hash, const uint32_t& key)
{
    Entry140753960* result = NULL;
    if (entries != NULL)
    {
        Entry140753960* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140753960

// @f4 0x1407539c0
namespace f4m_1407539c0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_1407539c0(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1407539c0

// @f4 0x140753a40
namespace f4m_140753a40 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140753a40
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140753a40* next;
};

struct HashMap_140753a40
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140753a40* sentinel;
    uint64_t unk18;
    HashMapEntry_140753a40* entries;
};

bool FUN_140753a40(const HashMap_140753a40* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_140753a40* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140753a40* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140753a40

// @f4 0x140753af0
namespace f4m_140753af0 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_140753af0(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140753af0

// @f4 0x140753ba0
namespace f4m_140753ba0 {
uint64_t FUN_140776490(uint64_t);

uint32_t FUN_140753ba0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    const uint64_t callResult1 = FUN_140776490(value1);
    if (callResult1 != 0) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x14);
        return value3;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x14);
    return value4;
}
}   // namespace f4m_140753ba0

// @f4 0x140753bd0
namespace f4m_140753bd0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_140753bd0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140753bd0

// @f4 0x140753c30
namespace f4m_140753c30 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_140753c30(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140753c30

// @f4 0x140753da0
namespace f4m_140753da0 {
struct DispatchView140753da0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView140753da0* view, uint32_t index, uint32_t width);

void FUN_140753da0(void* self, uint32_t index)
{
    DispatchView140753da0 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_140753da0

// @f4 0x140753de0
namespace f4m_140753de0 {
struct DispatchView140753de0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView140753de0* view, uint32_t index, uint32_t width);

void FUN_140753de0(void* self, uint32_t index)
{
    DispatchView140753de0 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_140753de0

// @f4 0x140753e20
namespace f4m_140753e20 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140753e20 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140753e20(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140753e20::FUN_140753e20(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140753e20

// @f4 0x140753e60
namespace f4m_140753e60 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140753e60 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140753e60(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140753e60::FUN_140753e60(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140753e60

// @f4 0x140753ea0
namespace f4m_140753ea0 {
class ScrapHeap;

// src: PDB 1.10.155
struct BSTArrayAllocatorFunctor_BSScrapArrayAllocator
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
bool FUN_141b10d50(BSTArrayBase* apBase, BSTArrayAllocatorFunctor_BSScrapArrayAllocator* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

// BSTArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct BSTArray_NavmeshInfoArray_BSScrapArrayAllocator
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> *,BSScrapArrayAllocator>::InitialSetup  // src: PDB 1.10.155
bool FUN_140753ea0(BSTArray_NavmeshInfoArray_BSScrapArrayAllocator* this_, unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    BSTArrayBase* base = &this_->base;
    unsigned int initialSize = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        aiInitialSize = aiReserveSize;

    BSTArrayAllocatorFunctor_BSScrapArrayAllocator arFunctor;
    arFunctor.pAllocator = &this_->allocator;
    base->size = 0;
    arFunctor.__vftable = (const void*)DAT_142c49db8;

    bool result = FUN_141b10d50(base, &arFunctor, aiInitialSize, 8);
    if (result && initialSize != 0)
        base->size = initialSize;
    return result;
}
}   // namespace f4m_140753ea0

// @f4 0x140753f00
namespace f4m_140753f00 {
struct ScrapHeap;

bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// BSScrapArray<T*>.
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
    void FUN_140753f00(uint32_t capacity, uint32_t count);
};

// Empties the array and allocates room for at least count pointers; then takes count as the size.
void ScrapPointerArray::FUN_140753f00(uint32_t capacity, uint32_t count)
{
    size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    if (FUN_141b10d50(this, allocator, capacity > count ? capacity : count, sizeof(void*)) && count)
        size = count;
}
}   // namespace f4m_140753f00

// @f4 0x140753f60
namespace f4m_140753f60 {
extern const void* const DAT_142c49db8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries_140753f60(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0x8) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_140753f60

// @f4 0x140753fc0
namespace f4m_140753fc0 {
extern const void* const DAT_142c49db8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries_140753fc0(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0x8) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_140753fc0
