// src/f4staging/f4blk_140d10000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140d18150
namespace f4m_140d18150 {
// Computes the hash of a 32-bit key into an out parameter.
extern void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);

// One slot of the hash table: a 4-byte key, a 16-byte value and the next
// slot in the same bucket.
struct HashEntry {
    uint32_t key;        // +0x00
    uint32_t hash;       // +0x04
    void*    first;      // +0x08
    void*    second;     // +0x10
    HashEntry* next;     // +0x18
};

struct HashTable {
    uint32_t size;       // +0x00
    uint32_t capacity;   // +0x04
    uint32_t freeCount;  // +0x08
    uint32_t unk0C;      // +0x0C
    HashEntry* end;      // +0x10
    uint32_t unk18;      // +0x18
    uint32_t unk1C;      // +0x1C
    HashEntry* entries;  // +0x20
};

struct HashValue {
    void* first;
    void* second;
};

bool FUN_140d18150(HashTable* table, const uint32_t& key, HashValue* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool ok = found != 0;
    if (ok) {
        out->first = found->first;
        out->second = found->second;
    }
    return ok;
}
}   // namespace f4m_140d18150

// @f4 0x140d181f0
namespace f4m_140d181f0 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* FUN_140d181f0(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_140d181f0

// @f4 0x140d18240
namespace f4m_140d18240 {
struct HashEntry_140d18240
{
    uint64_t value;     // 00
    HashEntry_140d18240* next;    // 08
};

struct HashTable_140d18240
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140d18240* FUN_140d18240(HashTable_140d18240* table, HashEntry_140d18240* entries)
{
    HashEntry_140d18240* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140d18240* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140d18240

// @f4 0x140d18290
namespace f4m_140d18290 {
// FUN_140d18290: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140d18290 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140d18290(const Entry_140d18290* a_it, const Entry_140d18290* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140d18290* FUN_140d18290(Entry_140d18290* a_begin, Entry_140d18290* a_end)
{
    while (IsEmpty_140d18290(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140d18290

// @f4 0x140d182b0
namespace f4m_140d182b0 {
// FUN_140d182b0: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140d182b0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140d182b0(const Entry_140d182b0* a_it, const Entry_140d182b0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140d182b0* FUN_140d182b0(Entry_140d182b0* a_begin, Entry_140d182b0* a_end)
{
    while (IsEmpty_140d182b0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140d182b0

// @f4 0x140d182d0
namespace f4m_140d182d0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_140d182d0(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_140d182d0

// @f4 0x140d182f0
namespace f4m_140d182f0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_140d182f0(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_140d182f0

// @f4 0x140d18310
namespace f4m_140d18310 {
void *FUN_140d18310(const void *object, void *base, uint32_t mask) {
  const char *bytes = static_cast<const char *>(object);
  uint64_t index = (*reinterpret_cast<const uint32_t *>(bytes + 4) - 1) & mask;
  return static_cast<char *>(base) + index * 16;
}
}   // namespace f4m_140d18310

// @f4 0x140d18330
namespace f4m_140d18330 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140d18330(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140d18330

// @f4 0x140d18340
namespace f4m_140d18340 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140d18340(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140d18340

// @f4 0x140d18350
namespace f4m_140d18350 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void FUN_140d18350(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace f4m_140d18350

// @f4 0x140d18370
namespace f4m_140d18370 {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots_140d18370(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_140d18370

// @f4 0x140d18390
namespace f4m_140d18390 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10_140d18390(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}
}   // namespace f4m_140d18390

// @f4 0x140d183c0
namespace f4m_140d183c0 {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem, BSTArrayHeapAllocator>
struct EffectItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EffectItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(EffectItem) */);
}
}   // namespace f4m_140d183c0

// @f4 0x140d183f0
namespace f4m_140d183f0 {
// Does nothing (an empty override or callback).
void FUN_140d183f0()
{
}
}   // namespace f4m_140d183f0

// @f4 0x140d18400
namespace f4m_140d18400 {
// Does nothing (an empty override or callback).
void FUN_140d18400()
{
}
}   // namespace f4m_140d18400

// @f4 0x140d18410
namespace f4m_140d18410 {
// Identity accessor: hands the object pointer back unchanged.
void* FUN_140d18410(void* object)
{
    return object;
}
}   // namespace f4m_140d18410

// @f4 0x140d18420
namespace f4m_140d18420 {
// Identity accessor: hands the object pointer back unchanged.
void* FUN_140d18420(void* object)
{
    return object;
}
}   // namespace f4m_140d18420

// @f4 0x140d18430
namespace f4m_140d18430 {
// Identity accessor: hands the object pointer back unchanged.
void* FUN_140d18430(void* object)
{
    return object;
}
}   // namespace f4m_140d18430

// @f4 0x140d18440
namespace f4m_140d18440 {
// Returns its argument unchanged; the identity accessor.
void* FUN_140d18440(void* object)
{
    return object;
}
}   // namespace f4m_140d18440

// @f4 0x140d18450
namespace f4m_140d18450 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_140d18450(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140d18450

// @f4 0x140d18460
namespace f4m_140d18460 {
struct Record_140d18460
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_140d18460(const Record_140d18460* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_140d18460

// @f4 0x140d18470
namespace f4m_140d18470 {
extern char DAT_14378a7a4;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140d18470() const;
};

const void* BGSProcedureRangeExecState::FUN_140d18470() const
{
    return &DAT_14378a7a4;
}
}   // namespace f4m_140d18470

// @f4 0x140d18480
namespace f4m_140d18480 {
extern char DAT_14378a7a0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140d18480() const;
};

const void* BGSProcedureRangeExecState::FUN_140d18480() const
{
    return &DAT_14378a7a0;
}
}   // namespace f4m_140d18480

// @f4 0x140d18490
namespace f4m_140d18490 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140d18490(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140d18490

// @f4 0x140d184a0
namespace f4m_140d184a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140d184a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140d184a0

// @f4 0x140d184b0
namespace f4m_140d184b0 {
// Returns its argument unchanged; the identity accessor.
void* FUN_140d184b0(void* object)
{
    return object;
}
}   // namespace f4m_140d184b0

// @f4 0x140d184c0
namespace f4m_140d184c0 {
void* FUN_140d184c0(void* value)
{
    return value;
}
}   // namespace f4m_140d184c0

// @f4 0x140d184d0
namespace f4m_140d184d0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140d184d0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    void* value2;
    Entry_FUN_140d184d0* next;
};

struct Table_FUN_140d184d0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140d184d0* entries;
};

void FUN_140d18a10(Table_FUN_140d184d0* table, Entry_FUN_140d184d0* entries, unsigned int hash, Entry_FUN_140d184d0* source);

void FUN_140d184d0(Table_FUN_140d184d0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140d184d0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140d184d0* entries = (Entry_FUN_140d184d0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140d184d0), 0, false);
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
        Entry_FUN_140d184d0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_140d18a10(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140d184d0

// @f4 0x140d185e0
namespace f4m_140d185e0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_140d185e0
{
    unsigned __int64 key;
    Entry_FUN_140d185e0* next;
};

struct Table_FUN_140d185e0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140d185e0* entries;
};

void FUN_140d18ba0(Table_FUN_140d185e0* table, Entry_FUN_140d185e0* entries, unsigned int hash, Entry_FUN_140d185e0* source);

void FUN_140d185e0(Table_FUN_140d185e0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140d185e0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140d185e0* entries = (Entry_FUN_140d185e0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140d185e0), 0, false);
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
        Entry_FUN_140d185e0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_140d18ba0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140d185e0

// @f4 0x140d186f0
namespace f4m_140d186f0 {
struct FormRegistry;

extern FormRegistry* DAT_1458d0788;

bool FUN_140153cc0(TESForm* form);
void FUN_140d14c30(FormRegistry* registry, TESForm* form);

// Hands a form of type 0x30 that passes the check to the registry.
void FUN_140d186f0(TESForm* form)
{
    if (form && FUN_140153cc0(form) && form->cFormType == 0x30)
        FUN_140d14c30(DAT_1458d0788, form);
}
}   // namespace f4m_140d186f0

// @f4 0x140d18730
namespace f4m_140d18730 {
// FUN_140d18730: removes `count` elements starting at `index` from an array of
// DualBufferContext.  This unit only needs the element size, not its fields.

struct DualBufferContext {
    uint8_t bytes[0x28];
};

void DestroyDualBufferContext(DualBufferContext* context);

struct DualBufferContextArray : BSTArrayHeapAllocator, BSTArrayBase {
};

void FUN_140d18730(DualBufferContextArray* array, uint32_t index, uint32_t count)
{
    if (count == array->size) {
        if (array->data) {
            DualBufferContext* item = static_cast<DualBufferContext*>(array->data);
            uint32_t n = array->size;
            for (uint32_t i = 0; i < n; ++i) {
                DestroyDualBufferContext(&item[i]);
            }
            array->size = 0;
        }
    } else {
        DualBufferContext* item = static_cast<DualBufferContext*>(array->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            DestroyDualBufferContext(&item[i]);
        }
        array->MoveItems(array->data, index, index + count, array->size - index - count,
                         sizeof(DualBufferContext));
        array->size -= count;
    }
}
}   // namespace f4m_140d18730

// @f4 0x140d187f0
namespace f4m_140d187f0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140d164d0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140d187f0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140d164d0(table, entries, count, key, &removed);
}
}   // namespace f4m_140d187f0

// @f4 0x140d18810
namespace f4m_140d18810 {
// FUN_140d18810: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140d18810
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140d163f0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140d18810
{
	void*           vtbl;   // 00
	Table_140d18810 table;  // 08

	void FUN_140d18810(const uint32_t& a_key, void* a_value);
};
void Owner_140d18810::FUN_140d18810(const uint32_t& a_key, void* a_value)
{
	Table_140d18810* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140d163f0(t->entries, hash, a_key, value);
}
}   // namespace f4m_140d18810

// @f4 0x140d18870
namespace f4m_140d18870 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140d163f0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140d18870(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140d163f0(a, b, c, d, &value);
}
}   // namespace f4m_140d18870

// @f4 0x140d188a0
namespace f4m_140d188a0 {
// FUN_140d188a0: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140d188a0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140d163f0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_140d188a0(const uint32_t& a_key, void* a_value);
};

void Table_140d188a0::FUN_140d188a0(const uint32_t& a_key, void* a_value)
{
	Table_140d188a0* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140d163f0(t->entries, hash, a_key, value);
}
}   // namespace f4m_140d188a0

// @f4 0x140d18900
namespace f4m_140d18900 {
struct UnkTable_140d18900
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140d18900
{
    uint64_t unk00;
    UnkTable_140d18900 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140d164d0(UnkTable_140d18900* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_140d18900(UnkOwner_140d18900* owner, uint64_t* key)
{
    UnkTable_140d18900* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140d164d0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140d18900

// @f4 0x140d18950
namespace f4m_140d18950 {
void FUN_140d18950(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 16);
    array->elements.size -= count;
}
}   // namespace f4m_140d18950

// @f4 0x140d189b0
namespace f4m_140d189b0 {
struct HashMap_140d189b0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140d164d0(HashMap_140d189b0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_140d189b0(HashMap_140d189b0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140d164d0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140d189b0

// @f4 0x140d18a10
namespace f4m_140d18a10 {
struct SetEntry
{
    uint32_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_140d18a10(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b107a0(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140d18a10

// @f4 0x140d18ba0
namespace f4m_140d18ba0 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_140d18ba0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140d18ba0

// @f4 0x140d18d40
namespace f4m_140d18d40 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140d18d40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140d16cc0(HashMap_140d18d40* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140d184d0(HashMap_140d18d40* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140d18d40(HashMap_140d18d40* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140d16cc0(map, map->entries, hash, key, value, &existed))
    {
        FUN_140d184d0(map);
    }
}
}   // namespace f4m_140d18d40

// @f4 0x140d18dd0
namespace f4m_140d18dd0 {
struct HashMap_140d18dd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140d16e60(HashMap_140d18dd0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140d185e0(HashMap_140d18dd0* map);

void FUN_140d18dd0(HashMap_140d18dd0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140d16e60(map, map->entries, keyHash, key, value, &result))
        FUN_140d185e0(map);
}
}   // namespace f4m_140d18dd0

// @f4 0x140d18e60
namespace f4m_140d18e60 {
// src: PC_PDB_2019 0x140d18e60

class EffectItem
{
public:
    uint8_t aucData[0x28];
};

void FUN_14006cda0(EffectItem* apItem);
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount, uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

template <class T, class Allocator>
class BSTArray;

void FUN_140d17e20(BSTArray<EffectItem, BSTArrayHeapAllocator>* apArray, uint32_t auiStart, uint32_t auiCount);
void FUN_140d17f60(BSTArray<EffectItem, BSTArrayHeapAllocator>* apArray, uint32_t auiStart, uint32_t auiCount);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);
};

template <>
bool BSTArray<EffectItem, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        EffectItem* items = static_cast<EffectItem*>(data);
        if (items)
        {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                FUN_14006cda0(&items[i]);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else if (aiNewSize > capacity)
    {
        if (capacity == 0)
            bResult = FUN_141b10ff0(this, aiNewSize, sizeof(EffectItem));
        else
            bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(EffectItem));
        if (bResult)
            FUN_140d17e20(this, size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        FUN_140d17f60(this, aiNewSize, size - aiNewSize);
    }
    else
    {
        FUN_140d17e20(this, size, aiNewSize - size);
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace f4m_140d18e60
