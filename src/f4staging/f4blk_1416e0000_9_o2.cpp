// src/f4staging/f4blk_1416e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x1416e93c0
namespace f4m_1416e93c0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1416e93c0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1416e93c0

// @f4 0x1416e9450
namespace f4m_1416e9450 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1416e9450(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416e9450

// @f4 0x1416e94a0
namespace f4m_1416e94a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1416e94a0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416e94a0

// @f4 0x1416e9500
namespace f4m_1416e9500 {
extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vftable
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable

// Constructs a fixed string from a C string.  // src: PDB 1.10.155
void FUN_141b41d40(void* aString, const char* aText);

// A fixed string held in one array slot.  // src: PDB 1.10.155
struct BSFixedStringSlot
{
    void* data;
};

// BSTArray<BSFixedString,BSTArrayHeapAllocator>: allocator at 0, common base at 0x10.  // src: PDB 1.10.155
struct FixedStringArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Allocation callback passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const unsigned char* vftable;
    FixedStringArray* allocator;

    HeapAllocatorFunctor(FixedStringArray* a)
        : vftable(DAT_142c4a948), allocator(a) {}
};

// BSTArray<BSFixedString,BSTArrayHeapAllocator>::Add<char *>  // src: PDB 1.10.155
uint32_t FUN_1416e9500(FixedStringArray* aArray, char* aValue)
{
    HeapAllocatorFunctor functor(aArray);
    uint32_t capacity = aArray->allocator.capacity;
    uint32_t index = aArray->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 8);
    functor.vftable = DAT_142c496c8;

    if (index != 0xFFFFFFFFu)
    {
        BSFixedStringSlot* slot = reinterpret_cast<BSFixedStringSlot*>(aArray->allocator.data) + index;
        if (slot != nullptr)
            FUN_141b41d40(slot, aValue);
    }
    return index;
}
}   // namespace f4m_1416e9500

// @f4 0x1416e9750
namespace f4m_1416e9750 {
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

    bool FUN_1416e9750(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_1416e9750(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_1416e9750

// @f4 0x1416e97c0
namespace f4m_1416e97c0 {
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

    bool FUN_1416e97c0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_1416e97c0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_1416e97c0

// @f4 0x1416e9830
namespace f4m_1416e9830 {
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

void FUN_1416e9830(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_1416e9830

// @f4 0x1416e98f0
namespace f4m_1416e98f0 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_1416e98f0(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1416e98f0

// @f4 0x1416e99b0
namespace f4m_1416e99b0 {
struct HeldObject_1416e99b0;
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_1416e99b0
{
    void* key;                      // 0x00
    HeldObject_1416e99b0* value;    // 0x08
    HashEntry_1416e99b0* next;      // 0x10
};

// The table: bucket array at 0x20.
struct HashTable_1416e99b0
{
    int unk00;
    uint32_t count;      // 0x04
    uint32_t limit;      // 0x08
    uint32_t unk0C;      // 0x0C
    void* end;           // 0x10
    int unk18;
    HashEntry_1416e99b0* buckets;   // 0x20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1416ea530(HeldObject_1416e99b0* object, uint32_t flags);
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

// Releases every node of the table and optionally frees its bucket array.
void FUN_1416e99b0(HashTable_1416e99b0* table, void* unused, bool freeBuckets)
{
    HashEntry_1416e99b0* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                if (entry->value != 0)
                    FUN_1416ea530(entry->value, 1);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeBuckets)
        {
            HashEntry_1416e99b0* block = table->buckets;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)block, 0);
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
}   // namespace f4m_1416e99b0

// @f4 0x1416e9a80
namespace f4m_1416e9a80 {
struct MemoryManager;
struct StringData;
struct StringArray;

struct FixedString {
    StringData* data;
};

StringArray* FUN_1416ea530(StringArray* array, uint32_t destructionFlags);
void FUN_141b41e60(FixedString* string);

struct StringBucket {
    FixedString key;
    StringArray* values;
    StringBucket* next;

    void Clear()
    {
        if (values)
            FUN_1416ea530(values, 1);
        next = 0;
        FUN_141b41e60(&key);
    }
};

struct StringTable {
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    StringBucket* chainEnd;
    void* allocator;
    StringBucket* buckets;

    void FUN_1416e9a80(void*, bool releaseBuckets);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void ReleaseBuckets(StringBucket* buckets)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, buckets, false);
}

void StringTable::FUN_1416e9a80(void*, bool releaseBuckets)
{
    StringBucket* bucket = buckets;
    if (bucket)
    {
        for (uint32_t remaining = capacity; remaining; ++bucket)
        {
            --remaining;
            if (bucket->next)
                bucket->Clear();
        }
        if (releaseBuckets)
        {
            ReleaseBuckets(buckets);
            capacity = 0;
            buckets = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeHint = capacity;
}
}   // namespace f4m_1416e9a80

// @f4 0x1416e9b50
namespace f4m_1416e9b50 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_1416eaae0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable::InsertEntry  // src: reasoned
    bool InsertEntry(
        ScatterTableEntry* entries,
        uint32_t hash,
        const uint64_t* key,
        const uint64_t* value);
};

bool BSTScatterTable::InsertEntry(
    ScatterTableEntry* entries,
    uint32_t hash,
    const uint64_t* key,
    const uint64_t* value) {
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
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_1416eaae0(this, entries);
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
                        memcpy_s(freeEntry, sizeof(ScatterTableEntry), entry, sizeof(ScatterTableEntry));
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
}   // namespace f4m_1416e9b50

// @f4 0x1416e9cc0
namespace f4m_1416e9cc0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1416e9cc0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1416e9cc0* m_next;     // 10

	ScatterEntry_1416e9cc0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1416e9cc0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1416ea7b0(ScatterEntry_1416e9cc0* a_entry, ScatterEntry_1416e9cc0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1416e9cc0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1416e9cc0* m_eolPtr;   // 10

	ScatterEntry_1416e9cc0* FUN_1416eab40(ScatterEntry_1416e9cc0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1416e9cc0* Find(ScatterEntry_1416e9cc0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1416e9cc0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1416e9cc0(ScatterEntry_1416e9cc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1416e9cc0::FUN_1416e9cc0(ScatterEntry_1416e9cc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1416e9cc0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1416e9cc0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1416e9cc0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1416e9cc0* freeEntry = FUN_1416eab40(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1416e9cc0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1416ea7b0(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1416e9cc0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1416e9cc0), entry, sizeof(ScatterEntry_1416e9cc0));
						prev->m_next = freeEntry;
						FUN_1416ea7b0(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1416e9cc0

// @f4 0x1416e9e30
namespace f4m_1416e9e30 {
struct ScatterTableEntry;

struct FUN_1416e9e30_Table {
    uint8_t base[0x20];
    ScatterTableEntry* entries;
};

struct FUN_1416e9e30_Hash {
    uint32_t value;
};

void FUN_141b10830(FUN_1416e9e30_Hash* result, uint64_t key, int seed);
bool FUN_1416e9b50(FUN_1416e9e30_Table* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* value, const uint64_t* extra);
void FUN_1416eae40(FUN_1416e9e30_Table* table);

// Hashes the key and inserts it into the scatter table, growing the table until the insert succeeds.
void FUN_1416e9e30(FUN_1416e9e30_Table* table, const uint64_t* key, const uint64_t* value, const uint64_t* extra)
{
    FUN_1416e9e30_Hash result;
    FUN_141b10830(&result, *key, 0);
    uint32_t hash = result.value;
    while (!FUN_1416e9b50(table, table->entries, hash, key, value, extra)) {
        FUN_1416eae40(table);
    }
}
}   // namespace f4m_1416e9e30

// @f4 0x1416e9ec0
namespace f4m_1416e9ec0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1416eaf50(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1416e9cc0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1416e9ec0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1416e9cc0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1416eaf50(table);
    }
}
}   // namespace f4m_1416e9ec0
