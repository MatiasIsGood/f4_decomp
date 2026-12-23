// src/f4staging/f4blk_140170000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401700a0
namespace f4m_1401700a0 {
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

    TableEntry* FUN_1401700a0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1401700a0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_1401700a0

// @f4 0x140170100
namespace f4m_140170100 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140170100(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140170100(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace f4m_140170100

// @f4 0x140170160
namespace f4m_140170160 {
// Looks up a key in a scatter table keyed by 32-bit values and copies its value out; false when the key is absent.

typedef unsigned int uint32_t;

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

// The 8-byte value type (a private stand-in); FUN_14016f920 copies one into another.
struct Value
{
    unsigned char unknown000[8];
};
void FUN_14016f920(Value& target, const Value& source);

// BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        unsigned char unknown004[4];
        Value value;
        Entry* next;
    };

    bool FUN_140170160(const uint32_t& key, Value& value);

    unsigned char unknown000[4];
    uint32_t capacity;
    unsigned char unknown008[8];
    Entry* sentinel;
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::FUN_140170160(const uint32_t& key, Value& value)
{
    uint32_t hash = HashKey(key);
    Entry* found = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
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
            } while (entry && entry != sentinel);
        }
    }
    bool result = found != 0;
    if (result)
        FUN_14016f920(value, found->value);
    return result;
}
}   // namespace f4m_140170160

// @f4 0x140170200
namespace f4m_140170200 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_14016f830(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_140170200(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_14016f830(destination, &found->value);
    return result;
}
}   // namespace f4m_140170200

// @f4 0x1401702a0
namespace f4m_1401702a0 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<`anonymous_namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<`anonymous_namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* FUN_1401702a0(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntryKernel::FUN_1401702a0(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_1401702a0

// @f4 0x140170300
namespace f4m_140170300 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<`anonymous_namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<`anonymous_namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* FUN_140170300(BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel::FUN_140170300(BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_140170300

// @f4 0x140170480
namespace f4m_140170480 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_140170480()
{
}
}   // namespace f4m_140170480

// @f4 0x140170490
namespace f4m_140170490 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_140170490()
{
}
}   // namespace f4m_140170490

// @f4 0x140170560
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140170560 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_140170ca0(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_140170560(unsigned char* table)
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
                FUN_140170ca0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140170560
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140170670
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140170670 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_140170df0(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_140170670(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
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
                FUN_141b10830(&hash, slot->key, 0);
                FUN_140170df0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140170670
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140170780
namespace f4m_140170780 {
struct SharedPayload
{
    void* data;
};

struct SharedAllocation
{
    long references;
    uint64_t unidentified08;
    SharedPayload payload;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b41e60(SharedPayload* payload);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

void FUN_140170780(SharedAllocation* allocation)
{
    if (allocation && _InterlockedDecrement(&allocation->references) == 0)
    {
        FUN_141b41e60(&allocation->payload);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
    }
}
}   // namespace f4m_140170780

// @f4 0x1401707d0
namespace f4m_1401707d0 {
extern "C" void FUN_14016e550(void* self, void* a, bool flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_140170490;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1401707d0 {
    uint8_t unk00[8];
    uint8_t unk08[0x28];
    volatile long refCount;
};

extern "C" void FUN_1401707d0(Cls_1401707d0* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        FUN_14016e550(&self->unk08, &DAT_140170490, true);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_1401707d0

// @f4 0x140170830
namespace f4m_140170830 {
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct FormScatterTable
{
    void* FUN_14016da90(void* entries, uint32_t hash, const uint32_t& key, void** value);
    void* Insert(const uint32_t& key, void* value)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        void* item = value;
        return FUN_14016da90(entries, hash, key, &item);
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t grow;
    void* sentinel;
    void* unk18;
    void* entries;
};

struct FormScatterMap
{
    void* InsertForm(const uint32_t& key, void* value);

    void* vtable;
    FormScatterTable table;
};

// src: reasoned name (hashes the key and inserts the value into the scatter table)
void* FormScatterMap::InsertForm(const uint32_t& key, void* value)
{
    return table.Insert(key, value);
}
}   // namespace f4m_140170830

// @f4 0x140170890
namespace f4m_140170890 {
// FUN_140170890: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140170890
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_14016dba0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140170890
{
	void*           vtbl;   // 00
	Table_140170890 table;  // 08

	void FUN_140170890(void* const& a_key, void* a_value);
};
void Owner_140170890::FUN_140170890(void* const& a_key, void* a_value)
{
	Table_140170890* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_14016dba0(t->entries, hash, a_key, value);
}
}   // namespace f4m_140170890

// @f4 0x1401708f0
namespace f4m_1401708f0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_14016da90(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_1401708f0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_14016da90(a, b, c, d, &value);
}
}   // namespace f4m_1401708f0

// @f4 0x140170920
namespace f4m_140170920 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_14016dba0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140170920(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_14016dba0(a, b, c, d, &value);
}
}   // namespace f4m_140170920

// @f4 0x140170950
namespace f4m_140170950 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<RefAnimSounds>, ...>
struct ScatterEntry
{
    unsigned int Key;      // +0
    void* Value;           // +8
    ScatterEntry* pNext;   // +0x10
};

// BSTScatterTableBase for animation-sound references
struct ScatterTable
{
    unsigned char gap0;
    unsigned int uiSize;               // +4
    unsigned int uiFree;               // +8
    unsigned int uiLastFree;           // +0xC
    ScatterEntry* pTerminator;         // +0x10
    unsigned char gap18;
    ScatterEntry* pTable;              // +0x20
};

// Iterator of the same table
struct ScatterIterator
{
    ScatterEntry* pCurr;
    ScatterEntry* pEnd;
};

static bool IsEmpty(const ScatterEntry* entry, const ScatterEntry* end)
{
    return entry < end && entry->pNext == nullptr;
}

extern "C" void FUN_141b107a0(unsigned int* aiCRC, unsigned int key, int seed);
extern "C" void FUN_14016f920(void* destination, const void* source);
extern "C" void FUN_14016f560(ScatterEntry* entry);

// BSTScatterTableBase<...>::RemoveAtImpl  // src: PC_PDB_2019 0x140170950
ScatterIterator* FUN_140170950(ScatterTable* table, ScatterIterator* result, const ScatterIterator* where)
{
    ScatterEntry* pCurr = where->pCurr;
    if (pCurr != nullptr)
    {
        ScatterEntry* pNext = pCurr->pNext;
        if (pNext != nullptr)
        {
            if (pNext == table->pTerminator)
            {
                unsigned int aiCRC;
                FUN_141b107a0(&aiCRC, pCurr->Key, 0);
                ScatterEntry* bucket = &table->pTable[aiCRC & (unsigned __int64)(table->uiSize - 1)];
                if (bucket != pCurr)
                {
                    ScatterEntry* predecessor = bucket;
                    ScatterEntry** link = &bucket->pNext;
                    if (predecessor->pNext != pCurr)
                    {
                        do
                        {
                            predecessor = *link;
                            link = &predecessor->pNext;
                        } while (predecessor->pNext != pCurr);
                    }
                    predecessor->pNext = table->pTerminator;
                }
                pNext = pCurr;
                ++pCurr;
            }
            else
            {
                pCurr->Key = pNext->Key;

                FUN_14016f920(&pCurr->Value, &pNext->Value);
                pCurr->pNext = pNext->pNext;
                if (pNext < pCurr)
                    ++pCurr;
            }
            FUN_14016f560(pNext);
            ++table->uiFree;
        }
        while (IsEmpty(pCurr, where->pEnd))
            ++pCurr;
    }
    ScatterEntry* pEnd = where->pEnd;
    result->pCurr = pCurr;
    result->pEnd = pEnd;
    return result;
}
}   // namespace f4m_140170950

// @f4 0x140170a40
namespace f4m_140170a40 {
struct MapEntry;
struct MapValue;

// Hash map keyed by a 32-bit id (BSTHashMap-style); only the entry table pointer is named.
struct IdMap
{
    uint8_t headerData[0x20];
    MapEntry* entries;  // 0x20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, int seed);
void FUN_14016da90(IdMap* map, MapEntry* entries, uint32_t hash, const uint32_t* key, MapValue** value);

// Inserts value under key: hashes the key, then hands both to the map's insert.
void FUN_140170a40(IdMap* map, const uint32_t* key, MapValue* value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    MapValue* entryValue = value;
    FUN_14016da90(map, map->entries, hash, key, &entryValue);
}
}   // namespace f4m_140170a40

// @f4 0x140170aa0
namespace f4m_140170aa0 {
struct FixedString {
    const char* text;
};

struct EntryValue;
struct EntryReference {
    EntryValue* pointer;
};

struct TableEntry {
    FixedString key;
    EntryReference value;
    TableEntry* next;
};

extern void FUN_141b10830(uint32_t* hash, uintptr_t value, uint32_t seed);
extern void FUN_141b41ed0(FixedString* destination, const FixedString* source);
extern void FUN_14016f830(EntryReference* destination, const EntryReference* source);
extern void FUN_14016f5d0(TableEntry* entry);

struct TableIterator {
    TableEntry* current;
    TableEntry* end;

    TableIterator(TableEntry* entry, TableEntry* limit) : current(entry), end(limit) {}

    void SkipEmpty() {
        bool found = false;
        while (!found && current < end) {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }
};

struct ResourceTable {
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TableEntry* endOfChain;
    void* allocator;
    TableEntry* entries;

    TableIterator FUN_140170aa0(const TableIterator& position);
};

TableIterator ResourceTable::FUN_140170aa0(const TableIterator& position) {
    TableEntry* current = position.current;
    if (current) {
        TableEntry* removed = current->next;
        if (removed) {
            if (removed == endOfChain) {
                uint32_t hash;
                FUN_141b10830(&hash, reinterpret_cast<uintptr_t>(current->key.text), 0);
                TableEntry* first = entries + ((capacity - 1) & hash);
                if (first != current) {
                    TableEntry* previous = first;
                    while (previous->next != current)
                        previous = previous->next;
                    previous->next = endOfChain;
                }
                removed = current;
                ++current;
            } else {
                FUN_141b41ed0(&current->key, &removed->key);
                FUN_14016f830(&current->value, &removed->value);
                current->next = removed->next;
                if (removed < current)
                    ++current;
            }
            FUN_14016f5d0(removed);
            ++freeCount;
        }

        TableIterator next(current, position.end);
        next.SkipEmpty();
        current = next.current;
    }
    return TableIterator(current, position.end);
}
}   // namespace f4m_140170aa0

// @f4 0x140170ba0
namespace f4m_140170ba0 {
struct MapEntry;
struct MapValue;

// Checksum of a 64-bit key.
void FUN_141b10830(uint32_t* checksum, uint64_t key, uint32_t seed);

// Hash map keyed by 64-bit values.
struct KeyedMap
{
    uint64_t reserved00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t growth;
    uint32_t reserved14;
    MapEntry* sentinel;
    MapEntry* entries;

    bool FUN_14016dba0(MapEntry* table, uint32_t hash, const uint64_t& key, MapValue* const& value);
    bool FUN_140170ba0(const uint64_t& key, MapValue* value);
};

// Inserts or replaces the value stored under key.
bool KeyedMap::FUN_140170ba0(const uint64_t& key, MapValue* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    MapValue* inserted = value;
    return FUN_14016dba0(entries, hash, key, inserted);
}
}   // namespace f4m_140170ba0

// @f4 0x140170c20
namespace f4m_140170c20 {
extern "C" {
    void FUN_141b41ed0(void* param);
    void FUN_14016f830(void* param1, void* param2);
}

void FUN_140170c20(void* param, void* param2) {
    FUN_141b41ed0(param);
    FUN_14016f830((uint8_t*)param + 8, (uint8_t*)param2 + 8);
}
}   // namespace f4m_140170c20

// @f4 0x140170c50
namespace f4m_140170c50 {
extern "C" {
    void FUN_141b41ed0(void* param);
    void FUN_14016f830(void* param1, void* param2);
}

void FUN_140170c50(void* param_rcx, void* param_rdx, void* param_r8) {
    void* rbx = param_rcx;
    void* rdi = param_r8;

    FUN_141b41ed0(rbx);

    void* arg_rcx = (uint8_t*)rbx + 0x8;
    void* arg_rdx = rdi;

    FUN_14016f830(arg_rcx, arg_rdx);
}
}   // namespace f4m_140170c50

// @f4 0x140170ca0
namespace f4m_140170ca0 {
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

extern ScatterEntry* FUN_1401702a0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140170ca0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1401702a0(table, entries);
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
}   // namespace f4m_140170ca0

// @f4 0x140170df0
namespace f4m_140170df0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* FUN_140170300(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140170df0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140170300(table, entries);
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
}   // namespace f4m_140170df0

// @f4 0x140170f40
namespace f4m_140170f40 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140170f40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14016e790(HashMap_140170f40* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140170560(HashMap_140170f40* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140170f40(HashMap_140170f40* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14016e790(map, map->entries, hash, key, value, &existed))
    {
        FUN_140170560(map);
    }
}
}   // namespace f4m_140170f40

// @f4 0x140170fd0
namespace f4m_140170fd0 {
struct HashMap_140170fd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14016e920(HashMap_140170fd0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140170670(HashMap_140170fd0* map);

void FUN_140170fd0(HashMap_140170fd0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14016e920(map, map->entries, keyHash, key, value, &result))
        FUN_140170670(map);
}
}   // namespace f4m_140170fd0
