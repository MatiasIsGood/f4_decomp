// src/f4staging/f4blk_140cf0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140cfe260
namespace f4m_140cfe260 {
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

void FUN_140cfeb70(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140cfe260(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140cfeb70(entry, &entry->owner);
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
}   // namespace f4m_140cfe260

// @f4 0x140cfe320
namespace f4m_140cfe320 {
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

void FUN_140cfeb80(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140cfe320(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140cfeb80(entry, &entry->owner);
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
}   // namespace f4m_140cfe320

// @f4 0x140cfe460
namespace f4m_140cfe460 {
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Alloc_1403774c0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int FUN_140cfe460(Alloc_1403774c0* self, void* unused, Alloc_1403774c0* obj)
{
    if (obj != nullptr) {
        if (obj->data != nullptr) {
            FUN_141b111f0(reinterpret_cast<BSTArrayHeapAllocator*>(obj));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x10) = 0;
        }
        FUN_141b10fc0(reinterpret_cast<uint8_t*>(obj) + 0x10);
        FUN_141b11250(obj);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, obj, false);
    }
    return 1;
}
}   // namespace f4m_140cfe460

// @f4 0x140cfe4d0
namespace f4m_140cfe4d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_140cfc910(char*);
void FUN_140cfe260(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140cfe4d0(char* arg0, char* arg1, char* arg2)
{
    if (arg2 != 0) {
        FUN_140cfc910(arg2);
        FUN_140cfe260((arg2 + 0x8));
        int value3 = DAT_1438cce00;
        if (value3 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg2, false);
    }
    return 1;
}
}   // namespace f4m_140cfe4d0

// @f4 0x140cfe540
namespace f4m_140cfe540 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_140cfe540(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140cfe540

// @f4 0x140cfe590
namespace f4m_140cfe590 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

struct Object140cfe590 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object140cfe590* FUN_140cfe590(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object140cfe590* Object140cfe590::FUN_140cfe590(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140cfe590

// @f4 0x140cfe5e0
namespace f4m_140cfe5e0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
};
void FUN_140cfc910(Object* apThis);
void FUN_140cfe260(void* apThis);

Object* FUN_140cfe5e0(Object* apThis, unsigned int auiFlags)
{
	FUN_140cfc910(apThis);
	FUN_140cfe260(&apThis->k8);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140cfe5e0

// @f4 0x140cfe640
namespace f4m_140cfe640 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cfe640(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cfe640

// @f4 0x140cfe690
namespace f4m_140cfe690 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cfe690(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cfe690

// @f4 0x140cfe720
namespace f4m_140cfe720 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cfe720(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cfe720

// @f4 0x140cfe760
namespace f4m_140cfe760 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cfe760(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cfe760

// @f4 0x140cfe7e0
namespace f4m_140cfe7e0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140cfe7e0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140cfe7e0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cfe7e0

// @f4 0x140cfe840
namespace f4m_140cfe840 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140cfe840(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140cfe840(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cfe840

// @f4 0x140cfe8a0
namespace f4m_140cfe8a0 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_140cfe8a0(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140cfe8a0

// @f4 0x140cfe930
namespace f4m_140cfe930 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140cfe930
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140cfe930* next;
};

struct HashMap_140cfe930
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140cfe930* sentinel;
    uint64_t unk18;
    HashMapEntry_140cfe930* entries;
};

bool FUN_140cfe930(const HashMap_140cfe930* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_140cfe930* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140cfe930* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_140cfe930

// @f4 0x140cfe9d0
namespace f4m_140cfe9d0 {
// BSTScatterTableEntry<uint, BSTArray<uint,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayUintBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTArray<uint,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UintBSTArrayUintBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTArrayUintBSTArrayHeapAllocatorEntry* GetNewEntry(UintBSTArrayUintBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTArrayUintBSTArrayHeapAllocatorEntry* UintBSTArrayUintBSTArrayHeapAllocatorEntryKernel::GetNewEntry(UintBSTArrayUintBSTArrayHeapAllocatorEntry* entries)
{
    UintBSTArrayUintBSTArrayHeapAllocatorEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cfe9d0

// @f4 0x140cfea30
namespace f4m_140cfea30 {
// BSTScatterTableEntry<uint, BGSCellNumericIDArrayMap*>: one slot of the hash table.
struct UintBGSCellNumericIDArrayMapEntry {
    uint32_t key;
    void* value;
    UintBGSCellNumericIDArrayMapEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSCellNumericIDArrayMap*: the counts of a hash table.
struct UintBGSCellNumericIDArrayMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSCellNumericIDArrayMapEntry* GetNewEntry(UintBGSCellNumericIDArrayMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSCellNumericIDArrayMapEntry* UintBGSCellNumericIDArrayMapEntryKernel::GetNewEntry(UintBGSCellNumericIDArrayMapEntry* entries)
{
    UintBGSCellNumericIDArrayMapEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cfea30

// @f4 0x140cfeb70
namespace f4m_140cfeb70 {
// Does nothing (an empty override or callback).
void FUN_140cfeb70()
{
}
}   // namespace f4m_140cfeb70

// @f4 0x140cfeb80
namespace f4m_140cfeb80 {
// Does nothing (an empty override or callback).
void FUN_140cfeb80()
{
}
}   // namespace f4m_140cfeb80

// @f4 0x140cfeb90
namespace f4m_140cfeb90 {
void* FUN_140cfeb90(void* value)
{
    return value;
}
}   // namespace f4m_140cfeb90

// @f4 0x140cfeba0
namespace f4m_140cfeba0 {
void* FUN_140cfeba0(void* value)
{
    return value;
}
}   // namespace f4m_140cfeba0

// @f4 0x140cfebb0
namespace f4m_140cfebb0 {
void* FUN_140cfebb0(void* value)
{
    return value;
}
}   // namespace f4m_140cfebb0

// @f4 0x140cfebc0
namespace f4m_140cfebc0 {
void* FUN_140cfebc0(void* value)
{
    return value;
}
}   // namespace f4m_140cfebc0

// @f4 0x140cfebd0
namespace f4m_140cfebd0 {
extern char DAT_143789f00;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140cfebd0() const;
};

const void* BGSProcedureRangeExecState::FUN_140cfebd0() const
{
    return &DAT_143789f00;
}
}   // namespace f4m_140cfebd0

// @f4 0x140cfebe0
namespace f4m_140cfebe0 {
extern char DAT_143789f04;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140cfebe0() const;
};

const void* BGSProcedureRangeExecState::FUN_140cfebe0() const
{
    return &DAT_143789f04;
}
}   // namespace f4m_140cfebe0

// @f4 0x140cfebf0
namespace f4m_140cfebf0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140cfebf0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cfebf0

// @f4 0x140cfec00
namespace f4m_140cfec00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140cfec00(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cfec00

// @f4 0x140cfec10
namespace f4m_140cfec10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140cfec10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cfec10

// @f4 0x140cfec20
namespace f4m_140cfec20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140cfec20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cfec20

// @f4 0x140cfec30
namespace f4m_140cfec30 {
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
extern "C" void FUN_140cfef60(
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
    void FUN_140cfec30();
};

void BSTScatterTable::FUN_140cfec30() {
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
                FUN_140cfef60(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cfec30

// @f4 0x140cfed40
namespace f4m_140cfed40 {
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
extern "C" void FUN_140cff0b0(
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
    void FUN_140cfed40();
};

void BSTScatterTable::FUN_140cfed40() {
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
                FUN_140cff0b0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cfed40

// @f4 0x140cfee50
namespace f4m_140cfee50 {
// FUN_140cfee50: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140cfee50
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140cfd670(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140cfee50
{
	void*           vtbl;   // 00
	Table_140cfee50 table;  // 08

	void FUN_140cfee50(const uint32_t& a_key, void* a_value);
};
void Owner_140cfee50::FUN_140cfee50(const uint32_t& a_key, void* a_value)
{
	Table_140cfee50* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140cfd670(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cfee50

// @f4 0x140cfeeb0
namespace f4m_140cfeeb0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140cfd670(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140cfeeb0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140cfd670(a, b, c, d, &value);
}
}   // namespace f4m_140cfeeb0

// @f4 0x140cfeee0
namespace f4m_140cfeee0 {
// FUN_140cfeee0: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140cfeee0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140cfd670(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_140cfeee0(const uint32_t& a_key, void* a_value);
};

void Table_140cfeee0::FUN_140cfeee0(const uint32_t& a_key, void* a_value)
{
	Table_140cfeee0* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140cfd670(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cfeee0

// @f4 0x140cfef60
namespace f4m_140cfef60 {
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

extern ScatterEntry* FUN_140cfe9d0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140cfef60(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140cfe9d0(table, entries);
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
}   // namespace f4m_140cfef60
