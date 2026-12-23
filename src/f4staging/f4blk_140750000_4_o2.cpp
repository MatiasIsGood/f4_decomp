// src/f4staging/f4blk_140750000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140754060
namespace f4m_140754060 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_140754060(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_140754060

// @f4 0x140754090
namespace f4m_140754090 {
// Does nothing (an empty override or callback).
void FUN_140754090()
{
}
}   // namespace f4m_140754090

// @f4 0x1407540a0
namespace f4m_1407540a0 {
// Does nothing (an empty override or callback).
void FUN_1407540a0()
{
}
}   // namespace f4m_1407540a0

// @f4 0x1407540b0
namespace f4m_1407540b0 {
// An object whose word at 0x50 is handed out by address.
struct Word50Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t unk30; // 030
    uint64_t unk38; // 038
    uint64_t unk40; // 040
    uint64_t unk48; // 048
    uint64_t unk50; // 050
};

uint64_t* FUN_1407540b0(Word50Holder* object)
{
    return &object->unk50;
}
}   // namespace f4m_1407540b0

// @f4 0x1407540c0
namespace f4m_1407540c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

void* FUN_1407540c0(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1407540c0

// @f4 0x1407540d0
namespace f4m_1407540d0 {
// An object with a 32-bit field at 0x04; the words above it are not read here.
struct Word04Holder
{
    uint32_t unk00;
    uint32_t word04;   // 0x04
};

// Reads the object's 32-bit field at 0x04.
uint32_t FUN_1407540d0(Word04Holder* target)
{
    return target->word04;
}
}   // namespace f4m_1407540d0

// @f4 0x1407540e0
namespace f4m_1407540e0 {
struct FUN_1407540e0_Entry
{
    uint64_t data;
};

// Reasoned: the entry at a 16-bit index (entries at 0x10).
struct FUN_1407540e0_Table
{
    FUN_1407540e0_Entry* FUN_1407540e0(uint16_t index);

    uint8_t              unk00[0x10];
    FUN_1407540e0_Entry* entries; // 0x10
};

FUN_1407540e0_Entry* FUN_1407540e0_Table::FUN_1407540e0(uint16_t index)
{
    return &entries[index];
}
}   // namespace f4m_1407540e0

// @f4 0x1407540f0
namespace f4m_1407540f0 {
struct Object_1407540f0
{
    uint32_t FUN_1407540f0() const;

    uint8_t unk00[0x5A];
    uint8_t unkBits : 6; // 0x5A
    uint8_t flag : 1;    // bit 6
};

// Returns flag bit 6.
uint32_t Object_1407540f0::FUN_1407540f0() const
{
    return flag;
}
}   // namespace f4m_1407540f0

// @f4 0x140754100
namespace f4m_140754100 {
// Returns the object it was given.
void* FUN_140754100(void* self)
{
    return self;
}
}   // namespace f4m_140754100

// @f4 0x140754110
namespace f4m_140754110 {
// Returns the object it was given.
void* FUN_140754110(void* self)
{
    return self;
}
}   // namespace f4m_140754110

// @f4 0x140754120
namespace f4m_140754120 {
// Returns the object it was given.
void* FUN_140754120(void* self)
{
    return self;
}
}   // namespace f4m_140754120

// @f4 0x140754130
namespace f4m_140754130 {
// Returns the object it was given.
void* FUN_140754130(void* self)
{
    return self;
}
}   // namespace f4m_140754130

// @f4 0x140754140
namespace f4m_140754140 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_140754140(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_140754140

// @f4 0x140754150
namespace f4m_140754150 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_140754150(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_140754150

// @f4 0x140754160
namespace f4m_140754160 {
// Stand-in for the pair of counters whose difference is reported.
struct CounterPair_140754160
{
    uint32_t unk00;                 // 0x00
    int32_t unk04;                  // 0x04
    int32_t unk08;                  // 0x08
};

// Returns the difference between the two counters.
int32_t FUN_140754160(const CounterPair_140754160* self)
{
    return self->unk04 - self->unk08;
}
}   // namespace f4m_140754160

// @f4 0x140754170
namespace f4m_140754170 {
// Stand-in for the pair of counters whose difference is reported.
struct CounterPair_140754170
{
    uint32_t unk00;                 // 0x00
    int32_t unk04;                  // 0x04
    int32_t unk08;                  // 0x08
};

// Returns the difference between the two counters.
int32_t FUN_140754170(const CounterPair_140754170* self)
{
    return self->unk04 - self->unk08;
}
}   // namespace f4m_140754170

// @f4 0x140754180
namespace f4m_140754180 {
// src: reasoned name

extern unsigned char DAT_143744060[];

void* FUN_140754180()
{
    return DAT_143744060;
}
}   // namespace f4m_140754180

// @f4 0x140754190
namespace f4m_140754190 {
// src: reasoned name

extern unsigned char DAT_143744064[];

void* FUN_140754190()
{
    return DAT_143744064;
}
}   // namespace f4m_140754190

// @f4 0x1407541a0
namespace f4m_1407541a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1407541a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407541a0

// @f4 0x1407541b0
namespace f4m_1407541b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1407541b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407541b0

// @f4 0x1407541c0
namespace f4m_1407541c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1407541c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407541c0

// @f4 0x1407541d0
namespace f4m_1407541d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1407541d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407541d0

// @f4 0x1407541e0
namespace f4m_1407541e0 {
struct MemoryManager;
extern "C" void  FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void FUN_140754920(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_1407541e0();
};

void BSTScatterTable::FUN_1407541e0() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(FUN_141b0efd0(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_140754920(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1407541e0

// @f4 0x1407542f0
namespace f4m_1407542f0 {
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
extern "C" void FUN_140754a70(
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
    void FUN_1407542f0();
};

void BSTScatterTable::FUN_1407542f0() {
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
                FUN_140754a70(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1407542f0

// @f4 0x140754400
namespace f4m_140754400 {
void FUN_140754400(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140754400

// @f4 0x140754460
namespace f4m_140754460 {
void FUN_1407545c0(void*, void*);

void* FUN_140754460(void* apArg1, void* apArg2)
{
    FUN_1407545c0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_140754460

// @f4 0x140754480
namespace f4m_140754480 {
// FUN_140754480: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140754480
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140751650(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140754480
{
	void*           vtbl;   // 00
	Table_140754480 table;  // 08

	void FUN_140754480(const uint32_t& a_key, void* a_value);
};
void Owner_140754480::FUN_140754480(const uint32_t& a_key, void* a_value)
{
	Table_140754480* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140751650(t->entries, hash, a_key, value);
}
}   // namespace f4m_140754480

// @f4 0x1407544e0
namespace f4m_1407544e0 {
void FUN_140754720(void*, void*);

void* FUN_1407544e0(void* apArg1, void* apArg2)
{
    FUN_140754720(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_1407544e0

// @f4 0x140754500
namespace f4m_140754500 {
// FUN_140754500: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140754500
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140751720(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140754500
{
	void*           vtbl;   // 00
	Table_140754500 table;  // 08

	void FUN_140754500(void* const& a_key, void* a_value);
};
void Owner_140754500::FUN_140754500(void* const& a_key, void* a_value)
{
	Table_140754500* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140751720(t->entries, hash, a_key, value);
}
}   // namespace f4m_140754500

// @f4 0x140754560
namespace f4m_140754560 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140751650(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140754560(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140751650(a, b, c, d, &value);
}
}   // namespace f4m_140754560

// @f4 0x140754590
namespace f4m_140754590 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140751720(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140754590(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140751720(a, b, c, d, &value);
}
}   // namespace f4m_140754590

// @f4 0x1407545c0
namespace f4m_1407545c0 {
struct HashEntry {
    uint32_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t field_0c;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator {
    HashEntry* current;
    HashEntry* end;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, int flags);

static bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry at a position of a chained hash table and returns the next occupied position.
HashIterator* FUN_1407545c0(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* link = entry->next;
        if (link) {
            if (link == table->sentinel) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                HashEntry* slot = &table->entries[(table->capacity - 1) & hash];
                if (slot != entry) {
                    while (slot->next != entry)
                        slot = slot->next;
                    slot->next = table->sentinel;
                }
                link = entry;
                ++entry;
            } else {
                entry->key = link->key;
                entry->value = link->value;
                entry->next = link->next;
                if (link < entry)
                    ++entry;
            }
            link->next = 0;
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* end = position->end;
    result->current = entry;
    result->end = end;
    return result;
}
}   // namespace f4m_1407545c0

// @f4 0x1407546c0
namespace f4m_1407546c0 {
// FUN_1407546c0: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1407546c0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140751650(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_1407546c0(const uint32_t& a_key, void* a_value);
};

void Table_1407546c0::FUN_1407546c0(const uint32_t& a_key, void* a_value)
{
	Table_1407546c0* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140751650(t->entries, hash, a_key, value);
}
}   // namespace f4m_1407546c0

// @f4 0x140754720
namespace f4m_140754720 {
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry
{
    uint64_t key;
    void* value;
    Entry* next;
};

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->next == nullptr;
}

struct Iterator
{
    Entry* current;
    Entry* end;

    Iterator(Entry* currentEntry, Entry* endEntry) : current(currentEntry), end(endEntry) {}
};

struct ScatterTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    Iterator FUN_140754720(const Iterator& position);
};

Iterator ScatterTable::FUN_140754720(const Iterator& position) // src: PC_PDB_2019 0x140754720
{
    Entry* current = position.current;
    if (current)
    {
        Entry* successor = current->next;
        if (successor)
        {
            if (successor == chainEnd)
            {
                uint32_t hash;
                FUN_141b10830(&hash, current->key, 0);
                Entry* bucket = &entries[(capacity - 1) & hash];
                if (bucket != current)
                {
                    while (bucket->next != current)
                        bucket = bucket->next;
                    bucket->next = chainEnd;
                }
                successor = current;
                ++current;
            }
            else
            {
                current->key = successor->key;
                current->value = successor->value;
                current->next = successor->next;
                if (successor < current)
                    ++current;
            }
            successor->next = nullptr;
            ++freeCount;
        }

        while (IsEmpty(current, position.end))
            ++current;
    }
    return Iterator(current, position.end);
}
}   // namespace f4m_140754720

// @f4 0x140754820
namespace f4m_140754820 {
// FUN_140754820: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140754820
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140751720(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_140754820(void* const& a_key, void* a_value);
};

void Table_140754820::FUN_140754820(void* const& a_key, void* a_value)
{
	Table_140754820* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140751720(t->entries, hash, a_key, value);
}
}   // namespace f4m_140754820

// @f4 0x1407548c0
namespace f4m_1407548c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1407548c0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1407548c0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1407548c0

// @f4 0x140754920
namespace f4m_140754920 {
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

extern ScatterEntry* FUN_140753bd0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140754920(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140753bd0(table, entries);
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
}   // namespace f4m_140754920

// @f4 0x140754a70
namespace f4m_140754a70 {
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

extern HashEntry* FUN_140753c30(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140754a70(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140753c30(table, entries);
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
}   // namespace f4m_140754a70

// @f4 0x140754bc0
namespace f4m_140754bc0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140754bc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140751d50(HashMap_140754bc0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1407541e0(HashMap_140754bc0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140754bc0(HashMap_140754bc0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140751d50(map, map->entries, hash, key, value, &existed))
    {
        FUN_1407541e0(map);
    }
}
}   // namespace f4m_140754bc0

// @f4 0x140754c50
namespace f4m_140754c50 {
struct HashMap_140754c50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140751ec0(HashMap_140754c50* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1407542f0(HashMap_140754c50* map);

void FUN_140754c50(HashMap_140754c50* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140751ec0(map, map->entries, keyHash, key, value, &result))
        FUN_1407542f0(map);
}
}   // namespace f4m_140754c50

// @f4 0x140754cf0
namespace f4m_140754cf0 {
struct Entry;

struct EntryArray
{
    Entry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;
};

bool FUN_141b10ff0(EntryArray* array, uint32_t capacity, uint32_t entrySize);
bool FUN_141b11070(EntryArray* array, uint32_t capacity, uint32_t size,
                   uint32_t start, uint32_t offset, uint32_t entrySize);

bool FUN_140754cf0(EntryArray* array, uint32_t requestedSize)
{
    const uint32_t entrySize = sizeof(*array->entries);
    bool success = true;
    if (!requestedSize)
    {
        if (array->entries)
        {
            array->size = requestedSize;
        }
    }
    else
    {
        const uint32_t size = array->size;
        if (requestedSize == size)
        {
            success = requestedSize == size;
        }
        else if (requestedSize > array->capacity)
        {
            if (!array->capacity)
            {
                success = FUN_141b10ff0(array, requestedSize, entrySize);
            }
            else
            {
                success = FUN_141b11070(array, requestedSize, size, 0, 0, entrySize);
            }
        }
    }
    if (success)
    {
        array->size = requestedSize;
    }
    return success;
}
}   // namespace f4m_140754cf0

// @f4 0x140754f70
namespace f4m_140754f70 {
void FUN_142515090();

void *FUN_140754f70(void *object) {
  FUN_142515090();
  return object;
}
}   // namespace f4m_140754f70

// @f4 0x140754f90
namespace f4m_140754f90 {
void FUN_1425150e0(void*);
void FUN_142515570(void*);

void FUN_140754f90(void* apArg1)
{
    FUN_142515570(apArg1);
    FUN_1425150e0(apArg1);
}
}   // namespace f4m_140754f90
