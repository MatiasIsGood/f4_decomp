// src/f4staging/f4blk_140150000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x14015e050
namespace f4m_14015e050 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_14015e050(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14015e050

// @f4 0x14015e2b0
namespace f4m_14015e2b0 {
// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14015e2b0ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14015e2b0Functor {
    const void* const* vtable;
    Unknown14015e2b0ScrapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown14015e2b0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// One 16-byte entry of the array.
struct Unknown14015e2b0Entry {
    Unknown14015e2b0Entry(const Unknown14015e2b0Entry& other) : unk00(other.unk00), unk08(other.unk08) {}
    Unknown14015e2b0Entry& operator=(const Unknown14015e2b0Entry& other)
    {
        if (&other != this) {
            unk00 = other.unk00;
            unk08 = other.unk08;
        }
        return *this;
    }

    uint64_t unk00;
    uint32_t unk08;
};

// A position in the array.
class Unknown14015e2b0Iterator {
public:
    explicit Unknown14015e2b0Iterator(Unknown14015e2b0Entry* item) : item(item) {}
    Unknown14015e2b0Entry& operator*() const { return *item; }
    Unknown14015e2b0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown14015e2b0Iterator& other) const { return item != other.item; }

    Unknown14015e2b0Entry* item;
};

struct Unknown14015e2b0Array;

void FUN_14015fb70(Unknown14015e2b0Array* array, uint32_t size);

// A BSScrapArray of entries.
struct Unknown14015e2b0Array {
    Unknown14015e2b0Iterator begin()
    {
        Unknown14015e2b0Entry* first = nullptr;
        if (base.size) {
            first = static_cast<Unknown14015e2b0Entry*>(allocator.data);
        }
        return Unknown14015e2b0Iterator(first);
    }
    Unknown14015e2b0Iterator end()
    {
        Unknown14015e2b0Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown14015e2b0Entry*>(allocator.data) + base.size;
        }
        return Unknown14015e2b0Iterator(last);
    }

    Unknown14015e2b0Entry& operator[](uint32_t index) { return static_cast<Unknown14015e2b0Entry*>(allocator.data)[index]; }

    // Copies every entry of this array into other; false when other cannot grow.
    bool FUN_14015e2b0(Unknown14015e2b0Array& other);

    Unknown14015e2b0ScrapAllocator allocator;
    BSTArrayBase base;
};

bool Unknown14015e2b0Array::FUN_14015e2b0(Unknown14015e2b0Array& other)
{
    if (other.base.size >= base.size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            other[index++] = item;
        }
        FUN_14015fb70(&other, base.size);
        return true;
    } else {
        if (other.allocator.capacity < base.size) {
            Unknown14015e2b0Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &other.allocator;
            if (!FUN_141b10f40(&other.base, functor, other.allocator.capacity, base.size, sizeof(Unknown14015e2b0Entry))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = other.base.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                other[index++] = item;
            } else {
                Unknown14015e2b0Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &other.allocator;
                uint32_t added = other.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), other.allocator.capacity, sizeof(Unknown14015e2b0Entry));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&other[added]) Unknown14015e2b0Entry(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_14015e2b0

// @f4 0x14015e440
namespace f4m_14015e440 {
struct Data
{
    uint8_t unknown000[8];
    uint8_t* bytes;
    uint8_t unknown010[8];
    uint32_t count;
};

int FUN_14015e440(Data* object, uint8_t* value, unsigned int startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    unsigned int index = startIndex;
    for (; index < count; ++index)
    {
        if (result != -1)
            break;
        if (object->bytes[index] == *value)
            result = (int)index;
    }
    return result;
}
}   // namespace f4m_14015e440

// @f4 0x14015e4d0
namespace f4m_14015e4d0 {
struct Keyword_14015e4d0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint32_t unk10;      
    uint32_t unk14;      
    uint8_t unk18;       
    uint8_t unk19;       
    uint8_t unk1a;       
};

struct Object_14015e4d0
{
    Keyword_14015e4d0* keyword;  
    uint32_t value;              
};

struct PairArray_14015e4d0 : BSTArrayHeapAllocator, BSTArrayBase
{
    Object_14015e4d0* begin() const { if (!size) return 0; return (Object_14015e4d0*)data; }
    Object_14015e4d0* end() const { if (!size) return 0; return (Object_14015e4d0*)data + size; }
};

struct KeywordPair_14015e4d0
{
    Keyword_14015e4d0* keyword;
    uint32_t value;
};

struct KeywordAlloc_14015e4d0
{
    void* scrapHeap;
    KeywordPair_14015e4d0* items;
    uint32_t capacity;
};

struct KeywordArray_14015e4d0 : KeywordAlloc_14015e4d0, BSTArrayBase
{
};

struct KeywordHolder_14015e4d0
{
    void* unk00;                 
    KeywordArray_14015e4d0 array;
};

struct ForEachFunc_14015e4d0
{
    KeywordHolder_14015e4d0* holder; 
};

uint32_t FUN_14015deb0(KeywordArray_14015e4d0* array, Keyword_14015e4d0* keyword, uint32_t value);

static inline void TryAdd_14015e4d0(KeywordHolder_14015e4d0* holder, Keyword_14015e4d0* keyword, uint32_t value)
{
    uint32_t found = UINT32_MAX;
    uint32_t index = 0;
    uint32_t itemCount = holder->array.size;
    KeywordArray_14015e4d0* array = &holder->array;

    while (index < itemCount)
    {
        if (found != UINT32_MAX)
            break;
        if (keyword == array->items[index].keyword)
            found = index;
        ++index;
    }
    if (found == UINT32_MAX)
        FUN_14015deb0(array, keyword, value);
}

void FUN_14015e4d0(ForEachFunc_14015e4d0* func, PairArray_14015e4d0* pairs)
{
    if (pairs == 0)
        return;

    for (Object_14015e4d0& pair : *pairs)
    {
        Keyword_14015e4d0* keyword = pair.keyword;
        if (keyword == 0)
            continue;
        if (keyword->unk1a != 4)
            continue;

        TryAdd_14015e4d0(func->holder, keyword, pair.value);
    }
}
}   // namespace f4m_14015e4d0

// @f4 0x14015e590
namespace f4m_14015e590 {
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

    bool FUN_14015e590(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_14015e590(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_14015e590

// @f4 0x14015e600
namespace f4m_14015e600 {
bool FUN_14015e600(uint8_t* arr, const uint8_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 0x18);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* buf = *reinterpret_cast<const uint8_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_14015e600

// @f4 0x14015e660
namespace f4m_14015e660 {
bool FUN_14015e660(uint8_t* arr, const uint8_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* buf = *reinterpret_cast<const uint8_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_14015e660

// @f4 0x14015e6c0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14015e6c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_14015e6c0(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14015e6c0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14015e780
namespace f4m_14015e780 {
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

extern "C" ScatterTableEntry* FUN_14015f500(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_14015e780(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_14015e780(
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
                ScatterTableEntry* freeEntry = FUN_14015f500(this, entries);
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
}   // namespace f4m_14015e780

// @f4 0x14015e8f0
namespace f4m_14015e8f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14015f710(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14015e780(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14015e8f0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14015e780(table, table->entries, keyHash, key, value, extra)) {
        FUN_14015f710(table);
    }
}
}   // namespace f4m_14015e8f0

// @f4 0x14015e980
namespace f4m_14015e980 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14015e980 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14015e980* FUN_14015e980();
};

extern void FUN_141b10d00(void*);

Cls14015e980* Cls14015e980::FUN_14015e980()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14015e980

// @f4 0x14015e9b0
namespace f4m_14015e9b0 {
void FUN_14015ea00(void* apThis);

void* FUN_14015e9b0(void* apThis)
{
	FUN_14015ea00(apThis);
	return apThis;
}
}   // namespace f4m_14015e9b0

// @f4 0x14015e9d0
namespace f4m_14015e9d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14015e9d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14015e9d0* FUN_14015e9d0();
};

extern void FUN_141b10d00(void*);

Cls14015e9d0* Cls14015e9d0::FUN_14015e9d0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14015e9d0

// @f4 0x14015ea00
namespace f4m_14015ea00 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class BGSKeyword;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14015ea00Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown14015ea00Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTTuple<BGSKeyword*, unsigned int>.  src: PC_PDB_2019 0x14015ea00 (element type)
struct Unknown14015ea00Tuple {
    Unknown14015ea00Tuple(const Unknown14015ea00Tuple& other) : first(other.first), second(other.second) {}

    BGSKeyword* first;
    uint32_t second;
};

// A BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x14015ea00
class Unknown14015ea00 : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // The copy constructor.  src: PC_PDB_2019 0x14015ea00
    Unknown14015ea00* FUN_14015ea00(const Unknown14015ea00& aCopy);

    const Unknown14015ea00Tuple* begin() const
    {
        const Unknown14015ea00Tuple* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown14015ea00Tuple*>(pBuffer);
        }
        return first;
    }
    const Unknown14015ea00Tuple* end() const
    {
        const Unknown14015ea00Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown14015ea00Tuple*>(pBuffer) + size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown14015ea00Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, count, sizeof(Unknown14015ea00Tuple));
    }

    void Add(const Unknown14015ea00Tuple& item)
    {
        Unknown14015ea00Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown14015ea00Tuple));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown14015ea00Tuple*>(pBuffer) + index) Unknown14015ea00Tuple(item);
        }
    }
};

Unknown14015ea00* Unknown14015ea00::FUN_14015ea00(const Unknown14015ea00& aCopy)
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    FUN_141b10d00(this);
    InitialReserve(aCopy.size);
    const Unknown14015ea00Tuple* item = aCopy.begin();
    const Unknown14015ea00Tuple* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_14015ea00

// @f4 0x14015ec30
namespace f4m_14015ec30 {
uint64_t FUN_14007e920(uint64_t);
uint64_t FUN_141b10d00(uint64_t);
uint64_t FUN_14007eac0(uint64_t, uint64_t);
uint64_t FUN_14015e2b0(uint64_t, uint64_t);

uint64_t FUN_14015ec30(uint64_t arg1, uint64_t arg2)
{
    FUN_14007e920((arg1 + 0x18));
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    *reinterpret_cast<uint16_t*>(arg1 + 0x34) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x36) = static_cast<uint8_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = 0;
    FUN_141b10d00(arg1 + 0x50);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value9;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value13;
    FUN_14007eac0(arg1 + 0x18, arg2 + 0x18);
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value16;
    const uint8_t value18 = *reinterpret_cast<const uint8_t*>(arg2 + 0x34);
    *reinterpret_cast<uint8_t*>(arg1 + 0x34) = static_cast<uint8_t>(static_cast<uint32_t>(value18));
    const uint8_t value20 = *reinterpret_cast<const uint8_t*>(arg2 + 0x35);
    *reinterpret_cast<uint8_t*>(arg1 + 0x35) = static_cast<uint8_t>(static_cast<uint32_t>(value20));
    FUN_14015e2b0(arg2 + 0x38, arg1 + 0x38);
    const uint8_t value23 = *reinterpret_cast<const uint8_t*>(arg2 + 0x36);
    *reinterpret_cast<uint8_t*>(arg1 + 0x36) = static_cast<uint8_t>(static_cast<uint32_t>(value23));
    return arg1;
}
}   // namespace f4m_14015ec30

// @f4 0x14015ece0
namespace f4m_14015ece0 {
// A composite record built from a counter pair, a scaled block, a flag triple,
// an indexed block and a tail counter. The scaled block and the tail counter are
// constructed by their own entry points; the remaining members are zeroed as
// they are brought up.
//
// src: reasoned name from the member layout
void FUN_14007e920(void* block);
void FUN_141b10d00(void* block);

struct CompositeBlock {
    struct CounterPair {
        uint64_t first;
        uint64_t second;
        uint32_t count;

        CounterPair() : first(0), second(0), count(0) {}
    };

    struct ScaledBlock {
        uint64_t first;
        uint64_t second;
        float scale;

        ScaledBlock() { FUN_14007e920(this); }
    };

    struct FlagTriple {
        uint32_t wide;
        uint16_t narrow;
        uint8_t tiny;

        FlagTriple() : wide(0), narrow(0), tiny(0) {}
    };

    struct IndexedBlock {
        uint64_t first;
        uint64_t second;
        uint32_t count;

        IndexedBlock() : first(0), second(0), count(0) {}
    };

    struct TailBlock {
        uint32_t count;

        TailBlock() { FUN_141b10d00(this); }
    };

    CounterPair counters;
    ScaledBlock scaled;
    FlagTriple flags;
    IndexedBlock indexed;
    TailBlock tail;

    CompositeBlock();
};

CompositeBlock::CompositeBlock() {}
}   // namespace f4m_14015ece0

// @f4 0x14015ed30
namespace f4m_14015ed30 {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	char pad07[0x1];
	Member8_Arg1 k8;
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	char pad07[0x1];
	Member8_Object k8;
};

void FUN_14015ea00(void*, void*);

Object* FUN_14015ed30(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = (unsigned char)apArg1->u4;
	apThis->u5 = (unsigned char)apArg1->u5;
	apThis->u6 = (unsigned char)apArg1->u6;
	FUN_14015ea00(&apThis->k8, &apArg1->k8);
	return apThis;
}
}   // namespace f4m_14015ed30

// @f4 0x14015edc0
namespace f4m_14015edc0 {
struct Uchar;  // uchar
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<uchar, BSScrapArrayAllocator>
struct UcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_14015edc0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void UcharArrayScrap::FUN_14015edc0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_14015edc0

// @f4 0x14015edf0
namespace f4m_14015edf0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14015edf0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14015edf0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14015edf0

// @f4 0x14015ee60
namespace f4m_14015ee60 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14015f640(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14015ee60(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14015f640(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14015ee60
