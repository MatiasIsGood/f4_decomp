// src/f4staging/f4blk_140320000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14032c020
namespace f4m_14032c020 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14032c020(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14032c020

// @f4 0x14032c060
namespace f4m_14032c060 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14032c060(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14032c060

// @f4 0x14032c130
namespace f4m_14032c130 {
// One entry of the hash map: key, value, chain link.
struct Entry14032c130 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry14032c130* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable14032c130 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry14032c130* sentinel;   // 10 (end of chain)

    Entry14032c130* FUN_14032c130(Entry14032c130* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry14032c130* ScatterTable14032c130::FUN_14032c130(Entry14032c130* entries, uint32_t hash, const uint32_t& key)
{
    Entry14032c130* result = NULL;
    if (entries != NULL)
    {
        Entry14032c130* entry = &entries[hash & (capacity - 1)];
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
}   // namespace f4m_14032c130

// @f4 0x14032c190
namespace f4m_14032c190 {
struct StringEntry
{
    uint32_t key;
    const wchar_t* text;
    StringEntry* next;
};

struct WideStringTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    StringEntry* endOfChain;
};

StringEntry* FUN_14032c190(const WideStringTable* table, StringEntry* entries,
    uint32_t hash, const uint32_t& key)
{
    StringEntry* found = 0;
    if (entries)
    {
        StringEntry* entry = entries + (size_t(table->capacity - 1) & size_t(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->endOfChain);
        }
    }
    return found;
}
}   // namespace f4m_14032c190

// @f4 0x14032c1f0
namespace f4m_14032c1f0 {
// One entry of the hash map: key, value, chain link.
struct Entry14032c1f0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry14032c1f0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable14032c1f0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry14032c1f0* sentinel;   // 10 (end of chain)

    Entry14032c1f0* FUN_14032c1f0(Entry14032c1f0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry14032c1f0* ScatterTable14032c1f0::FUN_14032c1f0(Entry14032c1f0* entries, uint32_t hash, const uint32_t& key)
{
    Entry14032c1f0* result = NULL;
    if (entries != NULL)
    {
        Entry14032c1f0* entry = &entries[hash & (capacity - 1)];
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
}   // namespace f4m_14032c1f0

// @f4 0x14032c250
namespace f4m_14032c250 {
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
bool FUN_14032c250(HashTable* table, const uint32_t* key, uint64_t* out)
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
}   // namespace f4m_14032c250

// @f4 0x14032c2e0
namespace f4m_14032c2e0 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14032c2e0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14032c2e0* next;
};

struct HashMap_14032c2e0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14032c2e0* sentinel;
    uint64_t unk18;
    HashMapEntry_14032c2e0* entries;
};

bool FUN_14032c2e0(const HashMap_14032c2e0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_14032c2e0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14032c2e0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_14032c2e0

// @f4 0x14032c370
namespace f4m_14032c370 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern void FUN_141b42850(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool FUN_14032c370(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        FUN_141b42850(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_14032c370

// @f4 0x14032c410
namespace f4m_14032c410 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectACTI factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectACTIFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1b);
}
}   // namespace f4m_14032c410

// @f4 0x14032c420
namespace f4m_14032c420 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14032c420(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14032c420

// @f4 0x14032c430
namespace f4m_14032c430 {
// BSTScatterTableEntry<uint, TESObjectACTIDefs::RadioReceiverData*>: one slot of the hash table.
struct UintTESObjectACTIDefs_RadioReceiverDataEntry {
    uint32_t key;
    void* value;
    UintTESObjectACTIDefs_RadioReceiverDataEntry* next;
};

// BSTScatterTableKernel for keys uint and values TESObjectACTIDefs::RadioReceiverData*: the counts of a hash table.
struct UintTESObjectACTIDefs_RadioReceiverDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintTESObjectACTIDefs_RadioReceiverDataEntry* FUN_14032c430(UintTESObjectACTIDefs_RadioReceiverDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintTESObjectACTIDefs_RadioReceiverDataEntry* UintTESObjectACTIDefs_RadioReceiverDataEntryKernel::FUN_14032c430(UintTESObjectACTIDefs_RadioReceiverDataEntry* entries)
{
    UintTESObjectACTIDefs_RadioReceiverDataEntry* entry = nullptr;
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
}   // namespace f4m_14032c430

// @f4 0x14032c490
namespace f4m_14032c490 {
// BSTScatterTableEntry<uint, TESCondition*>: one slot of the hash table.
struct UintTESConditionEntry {
    uint32_t key;
    void* value;
    UintTESConditionEntry* next;
};

// BSTScatterTableKernel for keys uint and values TESCondition*: the counts of a hash table.
struct UintTESConditionEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintTESConditionEntry* FUN_14032c490(UintTESConditionEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintTESConditionEntry* UintTESConditionEntryKernel::FUN_14032c490(UintTESConditionEntry* entries)
{
    UintTESConditionEntry* entry = nullptr;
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
}   // namespace f4m_14032c490

// @f4 0x14032c4f0
namespace f4m_14032c4f0 {
// BSTScatterTableEntry<uint, BGSLocalizedString>: one slot of the hash table.
struct UintBGSLocalizedStringEntry {
    uint32_t key;
    void* value;
    UintBGSLocalizedStringEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSLocalizedString: the counts of a hash table.
struct UintBGSLocalizedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSLocalizedStringEntry* FUN_14032c4f0(UintBGSLocalizedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSLocalizedStringEntry* UintBGSLocalizedStringEntryKernel::FUN_14032c4f0(UintBGSLocalizedStringEntry* entries)
{
    UintBGSLocalizedStringEntry* entry = nullptr;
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
}   // namespace f4m_14032c4f0

// @f4 0x14032c550
namespace f4m_14032c550 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectACTI factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectACTIFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_14032c550

// @f4 0x14032c560
namespace f4m_14032c560 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14032c560(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14032c560

// @f4 0x14032c570
namespace f4m_14032c570 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI and CommonLibF4, activator factory GetObjectType, slot 5.
// The activator factory specializes the object-type template argument to zero.
extern "C" OBJECT_TYPE FUN_14032c570(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0);
}
}   // namespace f4m_14032c570

// @f4 0x14032c580
namespace f4m_14032c580 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_14032c580(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14032c580

// @f4 0x14032c5a0
namespace f4m_14032c5a0 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_14032c5a0(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14032c5a0

// @f4 0x14032c5c0
namespace f4m_14032c5c0 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_14032c5c0(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14032c5c0

// @f4 0x14032c5e0
namespace f4m_14032c5e0 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_14032c5e0(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14032c5e0

// @f4 0x14032c600
namespace f4m_14032c600 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_14032c600(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14032c600

// @f4 0x14032c620
namespace f4m_14032c620 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_14032c620(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14032c620

// @f4 0x14032c640
namespace f4m_14032c640 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14032c640(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14032c640

// @f4 0x14032c650
namespace f4m_14032c650 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14032c650(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14032c650

// @f4 0x14032c660
namespace f4m_14032c660 {
class DecrementAndMask {
public:
    uint32_t FUN_14032c660(uint32_t mask) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::FUN_14032c660(uint32_t mask) const
{
    return (count - 1) & mask;
}
}   // namespace f4m_14032c660

// @f4 0x14032c670
namespace f4m_14032c670 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_14032c670(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_14032c670

// @f4 0x14032c690
namespace f4m_14032c690 {
// FUN_14032c690: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14032c690 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14032c690 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_14032c690(Entry_14032c690* a_entries);
};

void Table_14032c690::FUN_14032c690(Entry_14032c690* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14032c690

// @f4 0x14032c6b0
namespace f4m_14032c6b0 {
// FUN_14032c6b0: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14032c6b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14032c6b0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_14032c6b0(Entry_14032c6b0* a_entries);
};

void Table_14032c6b0::FUN_14032c6b0(Entry_14032c6b0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14032c6b0

// @f4 0x14032c6d0
namespace f4m_14032c6d0 {
// Does nothing (an empty override or callback).
void FUN_14032c6d0()
{
}
}   // namespace f4m_14032c6d0

// @f4 0x14032c6e0
namespace f4m_14032c6e0 {
// Does nothing (an empty override or callback).
void FUN_14032c6e0()
{
}
}   // namespace f4m_14032c6e0

// @f4 0x14032c6f0
namespace f4m_14032c6f0 {
// Does nothing (an empty override or callback).
void FUN_14032c6f0()
{
}
}   // namespace f4m_14032c6f0

// @f4 0x14032c700
namespace f4m_14032c700 {
void FUN_14032c700()
{
}
}   // namespace f4m_14032c700

// @f4 0x14032c710
namespace f4m_14032c710 {
// src: reasoned name

extern unsigned char DAT_1458d4e68[];

void* FUN_14032c710()
{
    return DAT_1458d4e68;
}
}   // namespace f4m_14032c710

// @f4 0x14032c720
namespace f4m_14032c720 {
struct Object;

struct Object
{
	char pad00[0x140];
	unsigned short u140;
};



unsigned int FUN_14032c720(Object* apThis)
{

	return (apThis->u140 >> 4) & 1;
}
}   // namespace f4m_14032c720

// @f4 0x14032c730
namespace f4m_14032c730 {
// Returns the pointer it is given, unchanged.
void* FUN_14032c730(void* object)
{
    return object;
}
}   // namespace f4m_14032c730

// @f4 0x14032c740
namespace f4m_14032c740 {
// Returns the object itself.
void* FUN_14032c740(void* self) { return self; }
}   // namespace f4m_14032c740

// @f4 0x14032c750
namespace f4m_14032c750 {
// Returns the object itself.
void* FUN_14032c750(void* self) { return self; }
}   // namespace f4m_14032c750

// @f4 0x14032c760
namespace f4m_14032c760 {
// Returns the object itself.
void* FUN_14032c760(void* self) { return self; }
}   // namespace f4m_14032c760

// @f4 0x14032c770
namespace f4m_14032c770 {
// Returns the object itself.
void* FUN_14032c770(void* self) { return self; }
}   // namespace f4m_14032c770

// @f4 0x14032c780
namespace f4m_14032c780 {
// Returns the object itself.
void* FUN_14032c780(void* self) { return self; }
}   // namespace f4m_14032c780

// @f4 0x14032c790
namespace f4m_14032c790 {
// Returns the object itself.
void* FUN_14032c790(void* self) { return self; }
}   // namespace f4m_14032c790

// @f4 0x14032c7a0
namespace f4m_14032c7a0 {
// Returns the object itself.
void* FUN_14032c7a0(void* self) { return self; }
}   // namespace f4m_14032c7a0

// @f4 0x14032c7b0
namespace f4m_14032c7b0 {
// src: reasoned name

extern unsigned char DAT_1436e3e70[];

void* FUN_14032c7b0()
{
    return DAT_1436e3e70;
}
}   // namespace f4m_14032c7b0

// @f4 0x14032c7c0
namespace f4m_14032c7c0 {
// src: reasoned name

extern unsigned char DAT_1436e3e6c[];

void* FUN_14032c7c0()
{
    return DAT_1436e3e6c;
}
}   // namespace f4m_14032c7c0

// @f4 0x14032c7d0
namespace f4m_14032c7d0 {
// src: reasoned name

extern unsigned char DAT_1436e3e74[];

void* FUN_14032c7d0()
{
    return DAT_1436e3e74;
}
}   // namespace f4m_14032c7d0

// @f4 0x14032c7e0
namespace f4m_14032c7e0 {
// src: reasoned name

extern unsigned char DAT_1436e3e68[];

void* FUN_14032c7e0()
{
    return DAT_1436e3e68;
}
}   // namespace f4m_14032c7e0

// @f4 0x14032c7f0
namespace f4m_14032c7f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14032c7f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c7f0

// @f4 0x14032c800
namespace f4m_14032c800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14032c800(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c800

// @f4 0x14032c810
namespace f4m_14032c810 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14032c810(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c810

// @f4 0x14032c820
namespace f4m_14032c820 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14032c820(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c820

// @f4 0x14032c830
namespace f4m_14032c830 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14032c830(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c830

// @f4 0x14032c840
namespace f4m_14032c840 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14032c840(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c840

// @f4 0x14032c850
namespace f4m_14032c850 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14032c850(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c850

// @f4 0x14032c860
namespace f4m_14032c860 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14032c860(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14032c860

// @f4 0x14032c870
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14032c870 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14032ce80(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14032c870(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_14032ce80(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14032c870
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14032c980
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14032c980 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14032cfd0(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14032c980(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_14032cfd0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14032c980
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14032ca90
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14032ca90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14032d120(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14032ca90(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_14032d120(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14032ca90
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14032cba0
namespace f4m_14032cba0 {
struct UnkMap_14032cba0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14032cba0
{
    uint64_t unk00;
    UnkMap_14032cba0 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_14032a020(UnkMap_14032cba0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_14032cba0(UnkOwner_14032cba0* a_this, const uint32_t* a_key)
{
    UnkMap_14032cba0* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_14032a020(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14032cba0

// @f4 0x14032cbf0
namespace f4m_14032cbf0 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool FUN_14032a020(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool FUN_14032cbf0(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::FUN_14032cbf0(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return FUN_14032a020(table, hash, key, removed);
}
}   // namespace f4m_14032cbf0

// @f4 0x14032cc10
namespace f4m_14032cc10 {
// FUN_14032cc10: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_14032cc10
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140329e80(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_14032cc10
{
	void*           vtbl;   // 00
	Table_14032cc10 table;  // 08

	void FUN_14032cc10(const uint32_t& a_key, void* a_value);
};
void Owner_14032cc10::FUN_14032cc10(const uint32_t& a_key, void* a_value)
{
	Table_14032cc10* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140329e80(t->entries, hash, a_key, value);
}
}   // namespace f4m_14032cc10

// @f4 0x14032cc70
namespace f4m_14032cc70 {
// FUN_14032cc70: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_14032cc70
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140329f50(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_14032cc70
{
	void*           vtbl;   // 00
	Table_14032cc70 table;  // 08

	void FUN_14032cc70(const uint32_t& a_key, void* a_value);
};
void Owner_14032cc70::FUN_14032cc70(const uint32_t& a_key, void* a_value)
{
	Table_14032cc70* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140329f50(t->entries, hash, a_key, value);
}
}   // namespace f4m_14032cc70

// @f4 0x14032ccd0
namespace f4m_14032ccd0 {
void FUN_140329e80(void* object, void* source, void* count, void* context, void*& value);

void FUN_14032ccd0(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    FUN_140329e80(object, source, count, context, copy);
}
}   // namespace f4m_14032ccd0

// @f4 0x14032cd00
namespace f4m_14032cd00 {
void FUN_140329f50(void* object, void* source, void* count, void* context, void*& value);

void FUN_14032cd00(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    FUN_140329f50(object, source, count, context, copy);
}
}   // namespace f4m_14032cd00

// @f4 0x14032cd30
namespace f4m_14032cd30 {
// FUN_14032cd30: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_14032cd30
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140329e80(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_14032cd30(const uint32_t& a_key, void* a_value);
};

void Table_14032cd30::FUN_14032cd30(const uint32_t& a_key, void* a_value)
{
	Table_14032cd30* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140329e80(t->entries, hash, a_key, value);
}
}   // namespace f4m_14032cd30

// @f4 0x14032cd90
namespace f4m_14032cd90 {
// FUN_14032cd90: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_14032cd90
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140329f50(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_14032cd90(const uint32_t& a_key, void* a_value);
};

void Table_14032cd90::FUN_14032cd90(const uint32_t& a_key, void* a_value)
{
	Table_14032cd90* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140329f50(t->entries, hash, a_key, value);
}
}   // namespace f4m_14032cd90

// @f4 0x14032cdf0
namespace f4m_14032cdf0 {
struct Bucket;

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct WideStringTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Bucket* endOfChain;
    void* allocator;
    Bucket* buckets;

    bool FUN_14032a020(Bucket* storage, uint32_t hash, const uint32_t& key, bool* movedEntry);
    bool FUN_14032cdf0(const uint32_t& key);
};

bool WideStringTable::FUN_14032cdf0(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    bool movedEntry;
    return FUN_14032a020(buckets, hash, key, &movedEntry);
}
}   // namespace f4m_14032cdf0

// @f4 0x14032ce80
namespace f4m_14032ce80 {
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

extern ScatterEntry* FUN_14032c430(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14032ce80(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_14032c430(table, entries);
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
}   // namespace f4m_14032ce80

// @f4 0x14032cfd0
namespace f4m_14032cfd0 {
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

extern ScatterEntry* FUN_14032c490(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14032cfd0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_14032c490(table, entries);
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
}   // namespace f4m_14032cfd0
