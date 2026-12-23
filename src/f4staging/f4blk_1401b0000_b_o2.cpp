// src/f4staging/f4blk_1401b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x1401bb000
namespace f4m_1401bb000 {
// FUN_1401bb000: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1401bb000
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1401b98e0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void FUN_1401bb000(const uint32_t& a_key, void* a_value);
};

void Table_1401bb000::FUN_1401bb000(const uint32_t& a_key, void* a_value)
{
	Table_1401bb000* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_1401b98e0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1401bb000

// @f4 0x1401bb050
namespace f4m_1401bb050 {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* FUN_1401bb050(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::FUN_1401bb050(Entry* entries)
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
}   // namespace f4m_1401bb050

// @f4 0x1401bb0b0
namespace f4m_1401bb0b0 {
// One hash-table slot.
struct Slot
{
    unsigned char pad80[0x80];
    void* field80;            // 0x80
    unsigned char pad88[8];   // 0x88
};

// The table state.
struct Self
{
    uint32_t field0;          // 0x00
    uint32_t mask;            // 0x04
    uint32_t count;           // 0x08
    uint32_t cursor;          // 0x0c
};

// Takes the next free slot from the table.
extern "C" void* FUN_1401bb0b0(Self* self, void* base)
{
    uint32_t count = self->count;
    void* result = 0;

    if (count != 0)
    {
        uint32_t limit = self->mask - 1;
        size_t cursor = self->cursor;
        do
        {
            uint32_t index = (uint32_t)((cursor - 1) & limit);
            cursor = index;
            self->cursor = (uint32_t)cursor;

            Slot* slot = (Slot*)((char*)base + (size_t)index * 0x90);
            if (slot->field80 == 0)
                result = slot;
        }
        while (result == 0);

        self->count = count - 1;
    }

    return result;
}
}   // namespace f4m_1401bb0b0

// @f4 0x1401bb110
namespace f4m_1401bb110 {
// FUN_1401bb110: the first entry in [a_begin, a_end) whose pointer at +0x20 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1401bb110 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void*    value;  // 20
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1401bb110(const Entry_1401bb110* a_it, const Entry_1401bb110* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1401bb110* FUN_1401bb110(Entry_1401bb110* a_begin, Entry_1401bb110* a_end)
{
    while (IsEmpty_1401bb110(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1401bb110

// @f4 0x1401bb130
namespace f4m_1401bb130 {
// FUN_1401bb130: the first entry in [a_begin, a_end) whose pointer at +0x80 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1401bb130 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    void*    value;  // 80
    uint64_t unk88;  // 88
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1401bb130(const Entry_1401bb130* a_it, const Entry_1401bb130* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1401bb130* FUN_1401bb130(Entry_1401bb130* a_begin, Entry_1401bb130* a_end)
{
    while (IsEmpty_1401bb130(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1401bb130

// @f4 0x1401bb150
namespace f4m_1401bb150 {
extern "C" uint64_t FUN_1401bb150(void* a1, uint64_t a2, uint32_t a3)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a1) + 4);
    uint64_t masked = static_cast<uint64_t>(val - 1) & a3;
    uint64_t offset = masked + (masked * 4);
    return a2 + (offset * 8);
}
}   // namespace f4m_1401bb150

// @f4 0x1401bb170
namespace f4m_1401bb170 {
extern "C" uint64_t FUN_1401bb170(void* a1, uint64_t a2, uint32_t a3)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a1) + 4);
    uint64_t masked = static_cast<uint64_t>(val - 1) & a3;
    uint64_t offset = masked + (masked * 4);
    return a2 + (offset * 8);
}
}   // namespace f4m_1401bb170

// @f4 0x1401bb190
namespace f4m_1401bb190 {
// One 0x90-byte bucket.  src: reasoned name
struct Bucket {
    char unknown000[0x90];
};

// A hash table with its capacity at +0x04.  src: reasoned name
struct Table {
    uint32_t unknown000;
    uint32_t capacity;

    Bucket* FUN_1401bb190(Bucket* buckets, uint32_t hash) const;
};

// The bucket a hash falls in.
Bucket* Table::FUN_1401bb190(Bucket* buckets, uint32_t hash) const
{
    return &buckets[(capacity - 1) & hash];
}
}   // namespace f4m_1401bb190

// @f4 0x1401bb1b0
namespace f4m_1401bb1b0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1401bb1b0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1401bb1b0

// @f4 0x1401bb1c0
namespace f4m_1401bb1c0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1401bb1c0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1401bb1c0

// @f4 0x1401bb1d0
namespace f4m_1401bb1d0 {
struct Object_1401bb1d0;
struct Object2_1401bb1d0;
struct Object3_1401bb1d0;

struct Object_1401bb1d0
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

struct Object2_1401bb1d0
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3_1401bb1d0
{
    void* m0; // +0x0
};


void FUN_1401bb1d0(Object_1401bb1d0* apArg1, Object2_1401bb1d0* apArg2)
{
    if (apArg2 != 0 && apArg1->m4 != 0)
    {
        int value = apArg1->m4;
        int cur = value;
        Object3_1401bb1d0* cur2 = (Object3_1401bb1d0*)&apArg2->m20;
        do
        {
            cur2->m0 = 0;
            cur = cur - 1;
            cur2 = (Object3_1401bb1d0*)((uint8_t*)cur2 + 0x28);
        } while ((cur) != 0);
    }
}
}   // namespace f4m_1401bb1d0

// @f4 0x1401bb1f0
namespace f4m_1401bb1f0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class TESObjectREFR;
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle;
template <class T, class Handle>
class BSPointerHandle;
namespace CombatMathUtilities {
class Box;
}
template <class A, class B>
struct BSTTuple;
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;
template <class Key>
struct BSTScatterTableDefaultHashPolicy;
template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
    uint8_t pad0[0x80];
    BSTScatterTableEntry* pNext;
    uint8_t pad88[0x8];
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::EntryType EntryType;
    void InitializeTable(EntryType* apTable);
    uint8_t pad0[0x4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;
typedef BSTTuple<CombatMathUtilities::Box, float> BoxTuple;
typedef BSTScatterTableTraits<RefrHandle, BoxTuple, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<RefrHandle>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<RefrHandle, BoxTuple, BSTScatterTableDefaultKVStorage> >, 8> RefrBoxTraits;

// src: PC_PDB_2019 0x1401bb1f0
template <>
void BSTScatterTableKernel<RefrBoxTraits>::InitializeTable(EntryType* apTable)
{
    if (apTable != 0 && uiSize != 0)
    {
        unsigned int count = uiSize;
        EntryType* entry = apTable;
        do
        {
            entry->pNext = 0;
            --count;
            ++entry;
        } while (count != 0);
    }
}
}   // namespace f4m_1401bb1f0

// @f4 0x1401bb220
namespace f4m_1401bb220 {
// Does nothing (an empty override or callback).
void FUN_1401bb220()
{
}
}   // namespace f4m_1401bb220

// @f4 0x1401bb230
namespace f4m_1401bb230 {
void FUN_1401bb230()
{
}
}   // namespace f4m_1401bb230

// @f4 0x1401bb240
namespace f4m_1401bb240 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* FUN_1401bb240(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_1401bb240

// @f4 0x1401bb250
namespace f4m_1401bb250 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401bb250 {
    uint16_t value;
};

// Reads the value through argument 1.
uint16_t FUN_1401bb250(Owner_1401bb250* p) { return p->value; }
}   // namespace f4m_1401bb250

// @f4 0x1401bb260
namespace f4m_1401bb260 {
// src: REASONED copies one 32-bit value and returns the destination.
uint32_t* CopyDwordAndReturnDestination(const uint32_t* source, uint32_t* destination) {
    *destination = *source;
    return destination;
}
}   // namespace f4m_1401bb260

// @f4 0x1401bb270
namespace f4m_1401bb270 {
// Returns the object itself.
void* FUN_1401bb270(void* self) { return self; }
}   // namespace f4m_1401bb270

// @f4 0x1401bb280
namespace f4m_1401bb280 {
// Returns the object itself.
void* FUN_1401bb280(void* self) { return self; }
}   // namespace f4m_1401bb280

// @f4 0x1401bb290
namespace f4m_1401bb290 {
// Copies a 32-bit value from src to dst and returns dst.
int* FUN_1401bb290(const int* src, int* dst)
{
    *dst = *src;
    return dst;
}
}   // namespace f4m_1401bb290

// @f4 0x1401bb2a0
namespace f4m_1401bb2a0 {
// Returns the object itself.
void* FUN_1401bb2a0(void* self) { return self; }
}   // namespace f4m_1401bb2a0

// @f4 0x1401bb2b0
namespace f4m_1401bb2b0 {
// src: reasoned name

extern unsigned char DAT_1436d9614[];

void* FUN_1401bb2b0()
{
    return DAT_1436d9614;
}
}   // namespace f4m_1401bb2b0

// @f4 0x1401bb2c0
namespace f4m_1401bb2c0 {
// src: reasoned name

extern unsigned char DAT_1436d9618[];

void* FUN_1401bb2c0()
{
    return DAT_1436d9618;
}
}   // namespace f4m_1401bb2c0

// @f4 0x1401bb2d0
namespace f4m_1401bb2d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_1401bb2d0(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1401bb2d0

// @f4 0x1401bb2e0
namespace f4m_1401bb2e0 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_1401bb2e0(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_1401bb2e0

// @f4 0x1401bb2f0
namespace f4m_1401bb2f0 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_1401bb2f0(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_1401bb2f0

// @f4 0x1401bb300
namespace f4m_1401bb300 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_1401bb300(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1401bb300

// @f4 0x1401bb310
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1401bb310 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_1401bb6c0(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1401bb310(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 32> Slot;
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
                FUN_1401bb6c0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1401bb310
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401bb420
namespace f4m_1401bb420 {
struct MemoryManager;
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct MemoryManager {
    static MemoryManager* GetSingleton();
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;

MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct ScatterEntry {
    uint32_t key;
    uint8_t valueData[0x7C];
    ScatterEntry* next;
    uint64_t trailingData;
};

struct BSTScatterTable;
extern "C" void FUN_1401bb810(BSTScatterTable* table,
                              ScatterEntry* entries,
                              uint32_t hash,
                              ScatterEntry* sourceEntry);

// BSTScatterTable<uint32_t, ...>::Grow  // src: reasoned
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    void FUN_1401bb420();
};

void BSTScatterTable::FUN_1401bb420() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(MemoryManager::GetSingleton(),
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
                FUN_1401bb810(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1401bb420

// @f4 0x1401bb540
namespace f4m_1401bb540 {
struct UnkMap_1401bb540
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1401bb540
{
    uint64_t unk00;
    UnkMap_1401bb540 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_1401b9650(UnkMap_1401bb540* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_1401bb540(UnkOwner_1401bb540* a_this, const uint32_t* a_key)
{
    UnkMap_1401bb540* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_1401b9650(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1401bb540

// @f4 0x1401bb590
namespace f4m_1401bb590 {
uintptr_t FUN_1401b9650(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1401bb590(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1401b9650(self, a, b, c, scratch);
}
}   // namespace f4m_1401bb590

// @f4 0x1401bb5b0
namespace f4m_1401bb5b0 {
// Turns the packed key into a 64-bit id, then reports it together with its entry slot in the owner's list.
void FUN_141b107a0(unsigned long long* id, unsigned int raw, int mode);
void FUN_1401b9650(void* self, void* list, unsigned int id, const unsigned int* key, unsigned int* entry);

struct Owner {
    char unk00[0x20];
    void* list;                // 0x20

    void FUN_1401bb5b0(const unsigned int* key);
};

void Owner::FUN_1401bb5b0(const unsigned int* key)
{
    unsigned int entry;
    unsigned long long id;
    FUN_141b107a0(&id, *key, 0);
    FUN_1401b9650(this, this->list, (unsigned int)id, key, &entry);
}
}   // namespace f4m_1401bb5b0

// @f4 0x1401bb6c0
namespace f4m_1401bb6c0 {
struct ScatterEntry_1401bb6c0 {
    uint32_t key;
    uint8_t valueBytes[0x1c];
    ScatterEntry_1401bb6c0* next;
};

struct ScatterTable_1401bb6c0;
extern ScatterEntry_1401bb6c0* FUN_1401bb050(ScatterTable_1401bb6c0* table, ScatterEntry_1401bb6c0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1401bb6c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1401bb6c0* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_1401bb6c0* entries, uint32_t hash, const ScatterEntry_1401bb6c0* entry);
};

bool ScatterTable_1401bb6c0::InsertEntry(ScatterEntry_1401bb6c0* entries, uint32_t hash, const ScatterEntry_1401bb6c0* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_1401bb6c0* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_1401bb6c0), entry, sizeof(ScatterEntry_1401bb6c0));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_1401bb6c0* freeSlot = FUN_1401bb050(this, entries);
            uint32_t existingHash;
            FUN_141b107a0(&existingHash, bucket->key, 0);
            ScatterEntry_1401bb6c0* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_1401bb6c0), entry, sizeof(ScatterEntry_1401bb6c0));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_1401bb6c0), bucket, sizeof(ScatterEntry_1401bb6c0));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_1401bb6c0), entry, sizeof(ScatterEntry_1401bb6c0));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1401bb6c0

// @f4 0x1401bb810
namespace f4m_1401bb810 {
struct ScatterEntry_1401bb810 {
    uint32_t key;
    uint8_t data[0x7c];
    ScatterEntry_1401bb810* next;
    uint64_t pad88;
};

extern "C" {
    ScatterEntry_1401bb810* FUN_1401bb0b0(void* table, ScatterEntry_1401bb810* entries);
    void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct ScatterTable_1401bb810 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_1401bb810* sentinel;

    // Inserts a pre-built entry into the scatter table, resolving bucket collisions.
    // src: PC_PDB_2019 0x1401bb810
    bool SetAt(ScatterEntry_1401bb810* entries, uint32_t hash, const ScatterEntry_1401bb810& entry);
};

bool ScatterTable_1401bb810::SetAt(ScatterEntry_1401bb810* entries, uint32_t hash, const ScatterEntry_1401bb810& entry) {
    bool inserted = false;
    if (entries) {
        ScatterEntry_1401bb810* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(ScatterEntry_1401bb810), &entry, sizeof(ScatterEntry_1401bb810));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry_1401bb810* spare = FUN_1401bb0b0(this, entries);
            uint32_t homeHash;
            FUN_141b107a0(&homeHash, slot->key, 0);
            ScatterEntry_1401bb810* home = &entries[(capacity - 1) & homeHash];
            if (slot == home) {
                memcpy_s(spare, sizeof(ScatterEntry_1401bb810), &entry, sizeof(ScatterEntry_1401bb810));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                ScatterEntry_1401bb810* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(ScatterEntry_1401bb810), slot, sizeof(ScatterEntry_1401bb810));
                prev->next = spare;
                memcpy_s(slot, sizeof(ScatterEntry_1401bb810), &entry, sizeof(ScatterEntry_1401bb810));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1401bb810

// @f4 0x1401bb9a0
namespace f4m_1401bb9a0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1401bb9a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1401b9bc0(HashMap_1401bb9a0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1401bb310(HashMap_1401bb9a0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1401bb9a0(HashMap_1401bb9a0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1401b9bc0(map, map->entries, hash, key, value, &existed))
    {
        FUN_1401bb310(map);
    }
}
}   // namespace f4m_1401bb9a0

// @f4 0x1401bba30
namespace f4m_1401bba30 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1401bba30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1401b9d60(HashMap_1401bba30* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1401bb420(HashMap_1401bba30* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1401bba30(HashMap_1401bba30* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1401b9d60(map, map->entries, hash, key, value, &existed))
    {
        FUN_1401bb420(map);
    }
}
}   // namespace f4m_1401bba30

// @f4 0x1401bbb90
namespace f4m_1401bbb90 {
struct Object;
struct Localm18;
struct Localm28;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	float fc;
	float f10;
	float f14;
};

struct Localm18
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Localm28
{
	float f0;
	float f4;
	float f8;
};

extern unsigned int DAT_143848cb0;
extern unsigned int DAT_143848cb4;
extern unsigned int DAT_143848cb8;
extern unsigned int DAT_143848cbc;
void FUN_1401bbc00(unsigned int, void*, void*);

void FUN_1401bbb90(Object* apThis)
{
	Localm28 kLocalm28;
	Localm18 kLocalm18;
	float v0 = apThis->fc;
	float v1 = apThis->f10;
	kLocalm18.u0 = DAT_143848cb0;
	unsigned int v2 = DAT_143848cb4;
	kLocalm28.f0 = v0;
	float v3 = apThis->f14;
	kLocalm28.f4 = v1;
	unsigned int v4 = apThis->u8;
	kLocalm18.u4 = v2;
	unsigned int v5 = DAT_143848cb8;
	kLocalm28.f8 = v3;
	kLocalm18.u8 = v5;
	kLocalm18.uc = DAT_143848cbc;
	FUN_1401bbc00(v4, &kLocalm28, &kLocalm18);
}
}   // namespace f4m_1401bbb90

// @f4 0x1401bbc00
namespace f4m_1401bbc00 {
// src: PC_PDB_2019 0x1401bbc00

struct NiPoint3_1401bbc00 {
    float x;
    float y;
    float z;
};

struct NiPoint2_1401bbc00 {
    float x;
    float y;
};

struct NiColorA_1401bbc00 {
    float r;
    float g;
    float b;
    float a;
};

extern "C" {
void* FUN_1401bbe40(const NiPoint3_1401bbc00& extents, const NiColorA_1401bbc00& color);
void* FUN_1401bbf60(float radius, const NiColorA_1401bbc00& color);
void* FUN_1401bbd40(const NiPoint2_1401bbc00& extents, const NiColorA_1401bbc00& color);
void* FUN_1401bc060(float radius, const NiColorA_1401bbc00& color);
void* FUN_1401bc170(const NiPoint3_1401bbc00& extents, const NiColorA_1401bbc00& color);
}


extern "C" void* FUN_1401bbc00(int eType, const NiPoint3_1401bbc00& aRadii, const NiColorA_1401bbc00& aColor)
{
    void* result = 0;
    switch (eType) {
    case 1: {
        NiPoint3_1401bbc00 extents;
        extents.x = aRadii.x * 2.0f;
        extents.y = aRadii.y * 2.0f;
        extents.z = aRadii.z * 2.0f;
        result = FUN_1401bbe40(extents, aColor); break;
    }
    case 2:
        result = FUN_1401bbf60(aRadii.x, aColor); break;
    case 3: {
        NiPoint2_1401bbc00 initial;
        initial.x = aRadii.x;
        initial.y = aRadii.z;
        NiPoint2_1401bbc00 extents = initial;
        extents.x = extents.x * 2.0f;
        extents.y = extents.y * 2.0f;
        result = FUN_1401bbd40(extents, aColor); break;
    }
    case 4:
        result = FUN_1401bc060(aRadii.x, aColor); break;
    case 5: {
        NiPoint3_1401bbc00 extents;
        extents.x = aRadii.x * 2.0f;
        extents.y = aRadii.y * 2.0f;
        extents.z = aRadii.z * 2.0f;
        result = FUN_1401bc170(extents, aColor); break;
    }
    default:
        break;
    }
    return result;
}
}   // namespace f4m_1401bbc00

// @f4 0x1401bbd40
namespace f4m_1401bbd40 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, uint32_t* apState);

// Thread's memory-context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct SavedContext {
    uint32_t value;
};

class NiPoint2 {
public:
    float x;
    float y;
};

class NiColorA {
public:
    float r;
    float g;
    float b;
    float a;
};

class BSFadeNode;
class BGSPrimitivePlane;

class BGSPrimitive {
public:
    enum PRIMITIVE_TYPE {
        NONE = 0,
        PLANE = 3
    };

    BGSPrimitive() : spNode(0) {}

    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA& aColor);

    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(auiSize, 0, false);
    }
    static void operator delete(void* apMemory);

    static BGSPrimitivePlane* CreatePlane(const NiPoint2& aSize, const NiColorA& aColor);

    PRIMITIVE_TYPE eType;  // 08
    NiPoint3 Radii;        // 0C
    BSFadeNode* spNode;    // 18
};

class BGSPrimitivePlane : public BGSPrimitive {
public:
    BGSPrimitivePlane() { eType = PLANE; }

    virtual ~BGSPrimitivePlane();
};

// Creates a plane primitive of the given size (half extents in x and z) and colour.
// src: PC_PDB_2019 0x1401bbd40
BGSPrimitivePlane* BGSPrimitive::CreatePlane(const NiPoint2& aSize, const NiColorA& aColor)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x1d;
    BGSPrimitivePlane* pPlane = new BGSPrimitivePlane();
    pPlane->Radii.x = aSize.x * 0.5f;
    pPlane->Radii.y = 1.0f;
    pPlane->Radii.z = aSize.y * 0.5f;
    pPlane->SetColor(aColor);
    pPlane->eType = PLANE;
    DAT_146a8c9c0 = saved.value;
    return pPlane;
}
}   // namespace f4m_1401bbd40
