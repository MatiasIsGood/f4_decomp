// src/f4staging/f4blk_140ef0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x140ef2070
namespace f4m_140ef2070 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140ef45c0(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140ef2070();
};

void BSTScatterTable::FUN_140ef2070() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_140ef45c0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140ef2070

// @f4 0x140ef2180
namespace f4m_140ef2180 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140ef4710(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140ef2180();
};

void BSTScatterTable::FUN_140ef2180() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140ef4710(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140ef2180

// @f4 0x140ef2290
namespace f4m_140ef2290 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_140ef2290
{
    unsigned __int64 key;
    void* value;
    void* value2;
    Entry_FUN_140ef2290* next;
};

struct Table_FUN_140ef2290
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140ef2290* entries;
};

void FUN_140ef4860(Table_FUN_140ef2290* table, Entry_FUN_140ef2290* entries, unsigned int hash, Entry_FUN_140ef2290* source);

void FUN_140ef2290(Table_FUN_140ef2290* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140ef2290* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140ef2290* entries = (Entry_FUN_140ef2290*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140ef2290), 0, false);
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
        Entry_FUN_140ef2290* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_140ef4860(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140ef2290

// @f4 0x140ef23a0
namespace f4m_140ef23a0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140ef4a00(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140ef23a0();
};

void BSTScatterTable::FUN_140ef23a0() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140ef4a00(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140ef23a0

// @f4 0x140ef24b0
namespace f4m_140ef24b0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140ef4b50(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140ef24b0();
};

void BSTScatterTable::FUN_140ef24b0() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140ef4b50(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140ef24b0

// @f4 0x140ef25c0
namespace f4m_140ef25c0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140ef4ca0(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140ef25c0();
};

void BSTScatterTable::FUN_140ef25c0() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_140ef4ca0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140ef25c0

// @f4 0x140ef26d0
namespace f4m_140ef26d0 {
// src: RTTI / vtable layout of the engine's hash table; grows the bucket
// array and rehashes the occupied entries into it.
struct HashBucket {
    uint32_t     hash;      // 0x00
    uint32_t     index;     // 0x04
    uint64_t     key;       // 0x08
    HashBucket*  chain;     // 0x10
};

class HashTable {
public:
    uint32_t     field00;     // 0x00
    uint32_t     capacity;    // 0x04
    uint32_t     count;       // 0x08
    uint32_t     threshold;   // 0x0c
    uint64_t     field10;     // 0x10
    void*        allocator;   // 0x18
    HashBucket*  buckets;     // 0x20
};

void* FUN_141b13f70(void* allocator, size_t bytes, uint32_t itemSize);
void  FUN_141b107a0(uint32_t* out, uint32_t hash, uint32_t flags);
void  FUN_140ef4df0(HashTable* table, HashBucket* buckets, uint32_t slot, HashBucket* node);
void  FUN_141b14580(void* allocator, void* block);

void FUN_140ef26d0(HashTable* table)
{
    uint32_t capacity = table->capacity;
    HashBucket* oldBuckets = table->buckets;
    uint32_t newCapacity = capacity ? capacity * 2 : 8;

    void* block = FUN_141b13f70(table->allocator, newCapacity * sizeof(HashBucket), 0x10);
    table->capacity = newCapacity;
    table->count = newCapacity;
    table->buckets = (HashBucket*)block;
    table->threshold = newCapacity;

    if (block) {
        if (newCapacity) {
            char* slot = (char*)block + 0x10;
            do {
                *(uint64_t*)slot = 0;
                slot += sizeof(HashBucket);
            } while (--newCapacity);
        }
    }

    if (oldBuckets) {
        HashBucket* node = oldBuckets;
        while (capacity--) {
            if (node->chain) {
                uint32_t bucket;
                FUN_141b107a0(&bucket, node->hash, 0);
                FUN_140ef4df0(table, table->buckets, bucket, node);
            }
            node = (HashBucket*)((char*)node + sizeof(HashBucket));
        }
        FUN_141b14580(table->allocator, oldBuckets);
    }
}
}   // namespace f4m_140ef26d0

// @f4 0x140ef27e0
namespace f4m_140ef27e0 {
typedef void* ArrayElement;

void FUN_141b10d10(uint32_t* size, ArrayElement* entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t elementSize);

struct SmallPointerArray
{
    uint32_t capacityAndFlags;
    union
    {
        ArrayElement entriesInline[4];
        ArrayElement* entriesHeap;
    };
    uint32_t size;

    ArrayElement* Entries()
    {
        const uint32_t inlineStorage = 0x80000000u;
        return capacityAndFlags & inlineStorage ? entriesInline : entriesHeap;
    }

    void FUN_140ef27e0(uint32_t first, uint32_t count);
};

void SmallPointerArray::FUN_140ef27e0(uint32_t first, uint32_t count)
{
    if (count == size)
    {
        if (Entries())
            size = 0;
    }
    else
    {
        const uint32_t tailLength = size - first - count;
        FUN_141b10d10(&size, Entries(), first, first + count,
                     tailLength, sizeof(ArrayElement));
        size -= count;
    }
}
}   // namespace f4m_140ef27e0

// @f4 0x140ef2860
namespace f4m_140ef2860 {
void FUN_140ef2860(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140ef2860

// @f4 0x140ef28c0
namespace f4m_140ef28c0 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class NiLight : public NiRefObject {};
template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};
typedef BSTTuple<NiPointer<NiLight>, bool> LightEntry;
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<LightEntry, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140ef28c0
void BSTArray<LightEntry, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef LightEntry Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace f4m_140ef28c0

// @f4 0x140ef29b0
namespace f4m_140ef29b0 {
struct FixedString
{
    const char* text;
    ~FixedString() throw();
};

void FUN_141b41e60(FixedString* string) throw();

inline FixedString::~FixedString() throw()
{
    FUN_141b41e60(this);
}

struct NamedRecord
{
    FixedString name;
    FixedString label;
    void* payload;
    uint32_t flags;
    uint32_t type;
};

void FUN_141b10d10(uint32_t* size, NamedRecord* data, uint32_t destination,
                   uint32_t source, uint32_t count, uint32_t elementSize);

inline void DestroyRecords(NamedRecord* first, uint32_t count)
{
    if (count)
    {
        size_t remaining = count;
        do
        {
            first->~NamedRecord();
            ++first;
        } while (--remaining);
    }
}

struct NamedRecordArray
{
    void* allocator;
    NamedRecord* data;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    void Clear()
    {
        NamedRecord* first = data;
        if (first)
        {
            DestroyRecords(first, size);
            size = 0;
        }
    }

    void FUN_140ef29b0(uint32_t first, uint32_t count);
};

void NamedRecordArray::FUN_140ef29b0(uint32_t first, uint32_t count)
{
    if (count == size)
    {
        Clear();
    }
    else
    {
        DestroyRecords(data + first, count);
        FUN_141b10d10(&size, data, first, first + count, size - first - count, sizeof(NamedRecord));
        size -= count;
    }
}
}   // namespace f4m_140ef29b0

// @f4 0x140ef2a90
namespace f4m_140ef2a90 {
struct UnkMap_140ef2a90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140ef2a90
{
    uint64_t unk00;
    UnkMap_140ef2a90 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140ecac60(UnkMap_140ef2a90* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_140ef2a90(UnkOwner_140ef2a90* a_this, const uint32_t* a_key)
{
    UnkMap_140ef2a90* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140ecac60(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140ef2a90

// @f4 0x140ef2ae0
namespace f4m_140ef2ae0 {
struct UnkTable_140ef2ae0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140ef2ae0
{
    uint64_t unk00;
    UnkTable_140ef2ae0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140ecad30(UnkTable_140ef2ae0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_140ef2ae0(UnkOwner_140ef2ae0* owner, uint64_t* key)
{
    UnkTable_140ef2ae0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140ecad30(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140ef2ae0

// @f4 0x140ef2b30
namespace f4m_140ef2b30 {
// Computes the CRC32 of a 32-bit key (BSCRC32<uint32_t>).
void FUN_141b107a0(uint32_t& result, uint32_t key, uint32_t seed);

struct ScatterTable;

// Policy object handed to the erase; it carries no state.
struct EntryEraser
{
};

// Unlinks the entry with this key from the table's entries; true if one was found.
bool FUN_140ecae00(ScatterTable* table, void* entries, uint32_t hash, const uint32_t& key, const EntryEraser& eraser);

// A BSTScatterTable keyed by uint32_t: its entry array sits at +0x20.
struct ScatterTable
{
    bool Erase(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(hash, key, 0);
        EntryEraser eraser;
        return FUN_140ecae00(this, entries, hash, key, eraser);
    }

    char unknown[0x20];
    void* entries;  // 20
};

struct KeyedTableOwner
{
    bool FUN_140ef2b30(const uint32_t& key);

    void* vtable;        // 00
    ScatterTable table;  // 08
};

// Removes a key from the owner's table.
bool KeyedTableOwner::FUN_140ef2b30(const uint32_t& key)
{
    return table.Erase(key);
}
}   // namespace f4m_140ef2b30

// @f4 0x140ef2b80
namespace f4m_140ef2b80 {
struct UnkMap_140ef2b80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140ef2b80
{
    uint64_t unk00;
    UnkMap_140ef2b80 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140ecaef0(UnkMap_140ef2b80* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_140ef2b80(UnkOwner_140ef2b80* a_this, const uint32_t* a_key)
{
    UnkMap_140ef2b80* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140ecaef0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140ef2b80

// @f4 0x140ef2bd0
namespace f4m_140ef2bd0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140ecac60(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140ef2bd0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140ecac60(table, entries, count, key, &removed);
}
}   // namespace f4m_140ef2bd0

// @f4 0x140ef2bf0
namespace f4m_140ef2bf0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140ecad30(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140ef2bf0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140ecad30(table, entries, count, key, &removed);
}
}   // namespace f4m_140ef2bf0

// @f4 0x140ef2c10
namespace f4m_140ef2c10 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140ecae00(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140ef2c10(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140ecae00(table, entries, count, key, &removed);
}
}   // namespace f4m_140ef2c10

// @f4 0x140ef2c30
namespace f4m_140ef2c30 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140ecaef0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140ef2c30(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140ecaef0(table, entries, count, key, &removed);
}
}   // namespace f4m_140ef2c30

// @f4 0x140ef2c50
namespace f4m_140ef2c50 {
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

    void __thiscall FUN_140ef2c50();
};
void __thiscall PointerMap::FUN_140ef2c50()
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
}   // namespace f4m_140ef2c50

// @f4 0x140ef2d00
namespace f4m_140ef2d00 {
class MagicItem;

// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->GetData())); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140ef2d00
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->GetData()) + index);
}

template BSTArrayIterator<MagicItem*> BSTArray<MagicItem*, BSTSmallArrayHeapAllocator<32 > >::RemoveAt(BSTArrayIterator<MagicItem*>);
}   // namespace f4m_140ef2d00

// @f4 0x140ef2d80
namespace f4m_140ef2d80 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
struct BGSBehaviorRootData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140ef2d80
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BGSBehaviorRootData> BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<BGSBehaviorRootData>);
}   // namespace f4m_140ef2d80

// @f4 0x140ef2df0
namespace f4m_140ef2df0 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class BGSInstancedQuestObjective
{
    uint64_t unk00;
    uint64_t unk08;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140ef2df0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BGSInstancedQuestObjective> BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BGSInstancedQuestObjective>);
}   // namespace f4m_140ef2df0

// @f4 0x140ef2e90
namespace f4m_140ef2e90 {
void FUN_140ef2eb0(void*, void*);

void* FUN_140ef2e90(void* apArg1, void* apArg2)
{
    FUN_140ef2eb0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_140ef2e90

// @f4 0x140ef2eb0
namespace f4m_140ef2eb0 {
namespace
{
struct SayOnceTimeStampStruct
{
    unsigned int uiDate;
    float fHour;
};

struct ScatterEntry
{
    unsigned int Key;
    SayOnceTimeStampStruct Value;
    char padding[4];
    ScatterEntry* pNext;
};

struct ScatterIterator
{
    ScatterEntry* pCurr;
    ScatterEntry* pEnd;
};

struct ScatterTable
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;
    char gap18;
    ScatterEntry* pTable;
};
}

extern "C" void FUN_141b107a0(unsigned int& crc, unsigned int key, unsigned int mode);

__forceinline bool IsFreeSlot(const ScatterEntry* entry, const ScatterEntry* end)
{
    return entry < end && entry->pNext == nullptr;
}

ScatterIterator* FUN_140ef2eb0(ScatterTable* self, ScatterIterator* result, const ScatterIterator* where)
{
    ScatterEntry* pCurr = where->pCurr;
    if (pCurr == nullptr)
        goto finish;

    ScatterEntry* pNext = pCurr->pNext;
    if (pNext != nullptr)
    {
        if (pNext == self->pTerminator)
        {
            unsigned int crc;
            FUN_141b107a0(crc, pCurr->Key, 0);
            ScatterEntry* bucket = &self->pTable[crc & (self->uiSize - 1)];
            if (bucket != pCurr)
            {
                ScatterEntry* entry = bucket;
                ScatterEntry** link = &bucket->pNext;
                if (entry->pNext != pCurr)
                {
                    do
                    {
                        entry = *link;
                        link = &entry->pNext;
                    } while (*link != pCurr);
                }
                entry->pNext = self->pTerminator;
            }
            pNext = pCurr;
            ++pCurr;
        }
        else
        {
            pCurr->Key = pNext->Key;
            pCurr->Value = pNext->Value;
            pCurr->pNext = pNext->pNext;
            if (pNext < pCurr)
                ++pCurr;
        }
        pNext->pNext = nullptr;
        ++self->uiFree;
    }

    while (IsFreeSlot(pCurr, where->pEnd))
        ++pCurr;

finish:
    ScatterEntry* pEnd = where->pEnd;
    result->pCurr = pCurr;
    result->pEnd = pEnd;
    return result;
}
}   // namespace f4m_140ef2eb0

// @f4 0x140ef2fb0
namespace f4m_140ef2fb0 {
void FUN_140ef2fb0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ef2fb0
