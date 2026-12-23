// src/f4staging/f4blk_140120000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x140122090
namespace f4m_140122090 {
// src: modding community (BSTHashMap entry: a 32-bit key, the value, the chain link)
struct Entry_140122090
{
    uint32_t         key;   // 0x00
    uint32_t         unk04;
    uint64_t         value; // 0x08
    Entry_140122090* next;  // 0x10, NULL when the slot is free
};

void FUN_141b14580(void* allocator, Entry_140122090* entries); // frees the entry block

// src: modding community (BSTHashMap)
struct HashMap_140122090
{
    void FUN_140122090(void (*visit)(uint32_t* key, uint64_t* value), bool freeMemory);

    uint32_t         unk00;
    uint32_t         capacity; // 0x04
    uint32_t         free;     // 0x08
    uint32_t         size;     // 0x0C
    uint64_t         unk10;
    void*            allocator; // 0x18
    Entry_140122090* entries;   // 0x20
};

// clear: runs the visitor on every used entry and frees the slots (and the entry block when asked).
void HashMap_140122090::FUN_140122090(void (*visit)(uint32_t* key, uint64_t* value), bool freeMemory)
{
    Entry_140122090* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                uint32_t key = entry->key;
                visit(&key, &entry->value);
                entry->next = NULL;
            }
            ++entry;
        }
        if (freeMemory)
        {
            FUN_141b14580(allocator, entries);
            capacity = 0;
            entries = NULL;
        }
    }
    else
    {
        capacity = 0;
    }
    free = capacity;
    size = capacity;
}
}   // namespace f4m_140122090

// @f4 0x140122250
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140122250 {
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

void FUN_140122250(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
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
}   // namespace f4m_140122250
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140122310
namespace f4m_140122310 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_1458cec80;
extern Owner* DAT_1458cec18;
extern Pool DAT_1458ced00;
Owner* FUN_14002d460(Pool* pool, Part* part);
void FUN_140129c30(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140122310(Item* item)
{
    if (!DAT_1458cec80)
        DAT_1458cec80 = FUN_14002d460(&DAT_1458ced00, &DAT_1458cec18->part);
    FUN_140129c30(&DAT_1458cec80->part, item);
}
}   // namespace f4m_140122310

// @f4 0x140122360
namespace f4m_140122360 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_1458cec78;
extern Owner* DAT_1458cec18;
extern Pool DAT_1458cec90;
Owner* FUN_14002d510(Pool* pool, Part* part);
void FUN_140129f30(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140122360(Item* item)
{
    if (!DAT_1458cec78)
        DAT_1458cec78 = FUN_14002d510(&DAT_1458cec90, &DAT_1458cec18->part);
    FUN_140129f30(&DAT_1458cec78->part, item);
}
}   // namespace f4m_140122360

// @f4 0x1401223b0
namespace f4m_1401223b0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void FUN_140005f30(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void FUN_1401223b0(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        FUN_140005f30(sink->target, node, index);
    }
}
}   // namespace f4m_1401223b0

// @f4 0x1401224b0
namespace f4m_1401224b0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_14011f850(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_14011f940(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_1401224b0(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_14011f850(list, key, 0, last);
            if (found != 0) {
                FUN_14011f940(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_14011f940(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1401224b0

// @f4 0x140122530
namespace f4m_140122530 {
// Removes the first occurrence of an item from an array of pointers; returns whether it was there.


class Item;

// A BSTArray of item pointers; a private stand-in until include/ has the BSTArray template.
class ItemArray
{
public:
    Item** data() const { return static_cast<Item**>(allocator.data); }

    void clear()
    {
        if (data())
            items.size = 0;
    }

    bool FUN_140122530(Item* const& item);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

bool ItemArray::FUN_140122530(Item* const& item)
{
    uint32_t index = static_cast<uint32_t>(-1);
    for (int32_t i = 0; static_cast<uint32_t>(i) < items.size && index == static_cast<uint32_t>(-1); ++i)
    {
        if (data()[i] == item)
            index = i;
    }

    if (index != static_cast<uint32_t>(-1))
    {
        if (items.size == 1)
        {
            clear();
        }
        else
        {
            items.MoveItems(data(), index, index + 1, items.size - index - 1, sizeof(Item*));
            --items.size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace f4m_140122530

// @f4 0x1401225d0
namespace f4m_1401225d0 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_1401225d0(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1401225d0

// @f4 0x140122670
namespace f4m_140122670 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_140122670(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_140122670

// @f4 0x140122710
namespace f4m_140122710 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_140122710(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_140122710

// @f4 0x1401227b0
namespace f4m_1401227b0 {
struct ScatterEntry_1401227b0 {
    uint32_t key;
    uint8_t value;
    ScatterEntry_1401227b0* next;

    void Set(const uint32_t& newKey, const uint8_t& newValue, ScatterEntry_1401227b0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1401227b0;
extern ScatterEntry_1401227b0* FUN_140128e10(ScatterTable_1401227b0* table, ScatterEntry_1401227b0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1401227b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1401227b0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1401227b0* entries, uint32_t hash, const uint32_t* key, const uint8_t* value);
};

bool ScatterTable_1401227b0::InsertEntry(ScatterEntry_1401227b0* entries, uint32_t hash, const uint32_t* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1401227b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1401227b0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1401227b0* freeEntry = FUN_140128e10(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1401227b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1401227b0), entry, sizeof(ScatterEntry_1401227b0));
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
}   // namespace f4m_1401227b0

// @f4 0x140122920
namespace f4m_140122920 {
struct ScatterEntry_140122920 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_140122920* next;

    ScatterEntry_140122920(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_140122920* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140122920;
extern ScatterEntry_140122920* FUN_140128e60(ScatterTable_140122920* table, ScatterEntry_140122920* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140122920 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140122920* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_140122920* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_140122920::InsertEntry(ScatterEntry_140122920* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140122920* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140122920(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140122920* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140122920* freeEntry = FUN_140128e60(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140122920* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140122920(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140122920), entry, sizeof(ScatterEntry_140122920));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140122920(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140122920

// @f4 0x140122a90
namespace f4m_140122a90 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_140122a90
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_140122a90* m_next;     // 10

	ScatterEntry_140122a90(const BSFixedString& a_key, void* const& a_value, ScatterEntry_140122a90* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_140127c70(ScatterEntry_140122a90* a_entry, ScatterEntry_140122a90* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_140122a90
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_140122a90* m_eolPtr;   // 10

	ScatterEntry_140122a90* FUN_140128ec0(ScatterEntry_140122a90* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_140122a90* Find(ScatterEntry_140122a90* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_140122a90* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_140122a90(ScatterEntry_140122a90* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_140122a90::FUN_140122a90(ScatterEntry_140122a90* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_140122a90* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_140122a90(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_140122a90* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_140122a90* freeEntry = FUN_140128ec0(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_140122a90* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_140127c70(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_140122a90* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_140122a90), entry, sizeof(ScatterEntry_140122a90));
						prev->m_next = freeEntry;
						FUN_140127c70(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_140122a90

// @f4 0x140122c00
namespace f4m_140122c00 {
struct FixedStr_140122c00 {
    const void* pData;
};

struct StreamObj_140122c00 {
    virtual ~StreamObj_140122c00();
    uint32_t totalSize;
    volatile long refFlags;
};

struct StreamPtr_140122c00 {
    StreamObj_140122c00* ptr;

    __forceinline void Assign(const StreamPtr_140122c00& o) {
        StreamObj_140122c00* old = ptr;
        StreamObj_140122c00* np = o.ptr;
        if (np != old) {
            if (np) {
                long cur = np->refFlags;
                long prev;
                do {
                    prev = cur;
                    cur = _InterlockedCompareExchange(&np->refFlags, cur + 0x1000, cur);
                } while (cur != prev);
            }
            ptr = np;
            if (old) {
                long cur = old->refFlags;
                long prev;
                long nextVal;
                do {
                    prev = cur;
                    nextVal = cur - 0x1000;
                    cur = _InterlockedCompareExchange(&old->refFlags, nextVal, cur);
                } while (cur != prev);
                if ((nextVal & 0xFFFFF000) == 0) {
                    delete old;
                }
            }
        }
    }
};

struct ScatterEntry_140122c00;
struct ScatterTable_140122c00;

extern "C" void FUN_140127cc0(ScatterEntry_140122c00* dst, ScatterEntry_140122c00* next, const FixedStr_140122c00* key, const StreamPtr_140122c00* value);
extern ScatterEntry_140122c00* FUN_140128f20(ScatterTable_140122c00* table, ScatterEntry_140122c00* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_140122c00 {
    FixedStr_140122c00 key;
    StreamPtr_140122c00 value;
    ScatterEntry_140122c00* next;
};

struct ScatterTable_140122c00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140122c00* sentinel;

    bool SetAt(ScatterEntry_140122c00* entries, uint32_t hash, const FixedStr_140122c00* key, const StreamPtr_140122c00* value);
};

// src: PC_PDB_2019 0x140122c00
bool ScatterTable_140122c00::SetAt(ScatterEntry_140122c00* entries, uint32_t hash, const FixedStr_140122c00* key, const StreamPtr_140122c00* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140122c00* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            FUN_140127cc0(entry, sentinel, key, value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140122c00* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140122c00* freeEntry = FUN_140128f20(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_140122c00* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_140127cc0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140122c00), entry, sizeof(ScatterEntry_140122c00));
                        home->next = freeEntry;
                        FUN_140127cc0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140122c00

// @f4 0x140122dd0
namespace f4m_140122dd0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1401227b0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14012b300(Object* object);

// Retries an operation until it succeeds.
void FUN_140122dd0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1401227b0(object, object->field_20, value, id, arg, extra))
        FUN_14012b300(object);
}
}   // namespace f4m_140122dd0

// @f4 0x140122e60
namespace f4m_140122e60 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140122920(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14012b410(Object* object);

// Retries an operation until it succeeds.
void FUN_140122e60(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140122920(object, object->field_20, value, id, arg, extra))
        FUN_14012b410(object);
}
}   // namespace f4m_140122e60

// @f4 0x140122ef0
namespace f4m_140122ef0 {
struct TableEntry;
struct Value;

struct ScatterTable
{
    void* allocator;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    TableEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_14012b4e0(ScatterTable* table);
bool FUN_140122a90(ScatterTable* table, TableEntry* entries, uint32_t hash,
                   const uint64_t* key, const Value* value, bool* inserted);

void FUN_140122ef0(ScatterTable* table, const uint64_t& key, const Value& value, bool* inserted)
{
    uint32_t computedHash;
    FUN_141b10830(&computedHash, key, 0);
    const uint32_t hash = computedHash;
    while (!FUN_140122a90(table, table->entries, hash, &key, &value, inserted))
    {
        FUN_14012b4e0(table);
    }
}
}   // namespace f4m_140122ef0

// @f4 0x140122f80
namespace f4m_140122f80 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14012b5f0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140122c00(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140122f80(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140122c00(table, table->entries, keyHash, key, value, extra)) {
        FUN_14012b5f0(table);
    }
}
}   // namespace f4m_140122f80
