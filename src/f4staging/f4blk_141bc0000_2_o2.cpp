// src/f4staging/f4blk_141bc0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141bc2040
namespace f4m_141bc2040 {
// BSTScatterTableEntry<BSFixedString, char*>: one slot of the hash table.
struct BSFixedStringCharEntry {
    void* key;
    void* value;
    BSFixedStringCharEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values char*: the counts of a hash table.
struct BSFixedStringCharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCharEntry* GetNewEntry(BSFixedStringCharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCharEntry* BSFixedStringCharEntryKernel::GetNewEntry(BSFixedStringCharEntry* entries)
{
    BSFixedStringCharEntry* entry = nullptr;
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
}   // namespace f4m_141bc2040

// @f4 0x141bc20e0
namespace f4m_141bc20e0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a3b8;

class NiAVObjectPalette {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAVObjectPalette::GetRTTI() const
{
    return &DAT_145c0a3b8;
}
}   // namespace f4m_141bc20e0

// @f4 0x141bc20f0
namespace f4m_141bc20f0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a268;

class NiDefaultAVObjectPalette {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiDefaultAVObjectPalette::GetRTTI() const
{
    return &DAT_145c0a268;
}
}   // namespace f4m_141bc20f0

// @f4 0x141bc2100
namespace f4m_141bc2100 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_141bc2100(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_141bc2100

// @f4 0x141bc2110
namespace f4m_141bc2110 {
extern "C" uint64_t FUN_141bc2110(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141bc2110

// @f4 0x141bc2130
namespace f4m_141bc2130 {
extern "C" uint64_t FUN_141bc2130(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141bc2130

// @f4 0x141bc2150
namespace f4m_141bc2150 {
extern "C" uint64_t FUN_141bc2150(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141bc2150

// @f4 0x141bc2170
namespace f4m_141bc2170 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_141bc2170(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141bc2170

// @f4 0x141bc2180
namespace f4m_141bc2180 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_141bc2180(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141bc2180

// @f4 0x141bc2190
namespace f4m_141bc2190 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_141bc2190(ArrayObject* obj, void** data)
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
}   // namespace f4m_141bc2190

// @f4 0x141bc21b0
namespace f4m_141bc21b0 {
// FUN_141bc21b0: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_141bc21b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_141bc21b0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_141bc21b0(Entry_141bc21b0* a_entries);
};

void Table_141bc21b0::FUN_141bc21b0(Entry_141bc21b0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_141bc21b0

// @f4 0x141bc21d0
namespace f4m_141bc21d0 {
// Does nothing (an empty override or callback).
void FUN_141bc21d0()
{
}
}   // namespace f4m_141bc21d0

// @f4 0x141bc21e0
namespace f4m_141bc21e0 {
// Does nothing (an empty override or callback).
void FUN_141bc21e0()
{
}
}   // namespace f4m_141bc21e0

// @f4 0x141bc21f0
namespace f4m_141bc21f0 {
// Returns its argument unchanged.
void* FUN_141bc21f0(void* object)
{
    return object;
}
}   // namespace f4m_141bc21f0

// @f4 0x141bc2200
namespace f4m_141bc2200 {
// Returns its argument unchanged.
void* FUN_141bc2200(void* object)
{
    return object;
}
}   // namespace f4m_141bc2200

// @f4 0x141bc2210
namespace f4m_141bc2210 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141bc2210(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141bc2210

// @f4 0x141bc2220
namespace f4m_141bc2220 {
// A container header: a count at 0x04 and a capacity at 0x08.
struct ContainerHeader
{
    int unk00;
    int count;
    int capacity;
};

// src: reasoned name (how many slots are still free).
int FUN_141bc2220(ContainerHeader* self)
{
    return self->count - self->capacity;
}
}   // namespace f4m_141bc2220

// @f4 0x141bc2230
namespace f4m_141bc2230 {
extern char DAT_14384965c;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141bc2230() const;
};

const void* BGSProcedureRangeExecState::FUN_141bc2230() const
{
    return &DAT_14384965c;
}
}   // namespace f4m_141bc2230

// @f4 0x141bc2240
namespace f4m_141bc2240 {
extern char DAT_143849660;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141bc2240() const;
};

const void* BGSProcedureRangeExecState::FUN_141bc2240() const
{
    return &DAT_143849660;
}
}   // namespace f4m_141bc2240

// @f4 0x141bc2250
namespace f4m_141bc2250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141bc2250(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141bc2250

// @f4 0x141bc2260
namespace f4m_141bc2260 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141bc2260(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141bc2260

// @f4 0x141bc2270
namespace f4m_141bc2270 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_141bc26d0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141bc2270(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_141bc26d0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141bc2270

// @f4 0x141bc2380
namespace f4m_141bc2380 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_141bc2820(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141bc2380(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_141bc2820(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141bc2380

// @f4 0x141bc2490
namespace f4m_141bc2490 {
// FUN_141bc2490: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141bc2490
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141bc0950(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_141bc2490
{
	void*           vtbl;   // 00
	Table_141bc2490 table;  // 08

	void FUN_141bc2490(void* const& a_key, void* a_value);
};
void Owner_141bc2490::FUN_141bc2490(void* const& a_key, void* a_value)
{
	Table_141bc2490* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141bc0950(t->entries, hash, a_key, value);
}
}   // namespace f4m_141bc2490

// @f4 0x141bc24f0
namespace f4m_141bc24f0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_141bc0950(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_141bc24f0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_141bc0950(a, b, c, d, &value);
}
}   // namespace f4m_141bc24f0

// @f4 0x141bc2520
namespace f4m_141bc2520 {
// FUN_141bc2520: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141bc2520
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141bc0950(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_141bc2520(void* const& a_key, void* a_value);
};

void Table_141bc2520::FUN_141bc2520(void* const& a_key, void* a_value)
{
	Table_141bc2520* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141bc0950(t->entries, hash, a_key, value);
}
}   // namespace f4m_141bc2520

// @f4 0x141bc2580
namespace f4m_141bc2580 {
class NiAVObjectPalette;

void FUN_141bc2580(NiAVObjectPalette*)
{
}
}   // namespace f4m_141bc2580

// @f4 0x141bc2590
namespace f4m_141bc2590 {
uint32_t FUN_141bc2590(uint32_t count)
{
    uint32_t result = 1;
    uint32_t attempts = result + 30;
    if (count > result)
    {
        while (attempts-- != 0 && (result += result) < count)
        {
        }
    }
    return result;
}
}   // namespace f4m_141bc2590

// @f4 0x141bc25c0
namespace f4m_141bc25c0 {
class NiAVObject;

void FUN_141b10830(uint32_t& ruiCRC, uint64_t auiValue, uint32_t auiSeed);

struct ScatterTableEntry
{
    BSFixedString kKey;
    NiAVObject* pValue;
    ScatterTableEntry* pNext;
};

// Receives the value an erased entry held.
struct PreviousValueReceiver
{
    NiAVObject** ppPrevious;
};

struct NoOpPreviousValueFunctor
{
};

class ScatterTableKernel;

bool FUN_141bc0950(ScatterTableKernel* apTable, ScatterTableEntry* apEntries, uint32_t auiHash, const BSFixedString& arKey,
                   PreviousValueReceiver& arPrevious);
bool FUN_141bc0c50(ScatterTableKernel* apTable, ScatterTableEntry* apEntries, uint32_t auiHash, const BSFixedString& arKey,
                   NiAVObject* const& arValue, NoOpPreviousValueFunctor& arPrevious);
void FUN_141bc2270(ScatterTableKernel* apTable);

class ScatterTableKernel
{
public:
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterTableEntry* pSentinel;
    void* pAllocatorReserved;
    ScatterTableEntry* pEntries;

    static uint32_t CalculateHash(const BSFixedString& arKey)
    {
        uint32_t uiHash;
        FUN_141b10830(uiHash, reinterpret_cast<uint64_t>(arKey.pData), 0);
        return uiHash;
    }

    bool Remove(const BSFixedString& arKey, NiAVObject*& arPrevious)
    {
        uint32_t uiHash = CalculateHash(arKey);
        PreviousValueReceiver kReceiver = {&arPrevious};
        return FUN_141bc0950(this, pEntries, uiHash, arKey, kReceiver);
    }

    void SetAt(const BSFixedString& arKey, NiAVObject* const& arValue)
    {
        uint32_t uiHash = CalculateHash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!FUN_141bc0c50(this, pEntries, uiHash, arKey, arValue, kFunctor))
        {
            FUN_141bc2270(this);
        }
    }
};

class BSTHashMap
{
public:
    void* pVTable;
    ScatterTableKernel kTable;
};

class NiDefaultAVObjectPalette
{
public:
    virtual void SetAVObject(BSFixedString const& arName, NiAVObject* pkObj);

    void* pReserved08;
    BSTHashMap m_kHash;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bc25c0
void NiDefaultAVObjectPalette::SetAVObject(BSFixedString const& arName, NiAVObject* pkObj)
{
    if (!pkObj)
    {
        m_kHash.kTable.Remove(arName, pkObj);
    }
    else
    {
        ScatterTableKernel& rTable = m_kHash.kTable;
        uint32_t uiHash = ScatterTableKernel::CalculateHash(arName);
        NoOpPreviousValueFunctor kFunctor;
        while (!FUN_141bc0c50(&rTable, rTable.pEntries, uiHash, arName, pkObj, kFunctor))
        {
            FUN_141bc2270(&rTable);
        }
    }
}
}   // namespace f4m_141bc25c0

// @f4 0x141bc26d0
namespace f4m_141bc26d0 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* FUN_141bc1fe0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141bc26d0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_141bc1fe0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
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
}   // namespace f4m_141bc26d0

// @f4 0x141bc2820
namespace f4m_141bc2820 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* FUN_141bc2040(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141bc2820(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_141bc2040(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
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
}   // namespace f4m_141bc2820

// @f4 0x141bc2970
namespace f4m_141bc2970 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

struct PointerTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool FUN_141bc0c50(Entry* storage, uint32_t hash, const void* const& key,
                       void* const& value, bool* inserted);
    void FUN_141bc2270();
    void FUN_141bc2970(const void* const& key, void* const& value);
};

void PointerTable::FUN_141bc2970(const void* const& key, void* const& value)
{
    uint32_t hashValue;
    FUN_141b10830(&hashValue, key, 0);
    const uint32_t hash = hashValue;
    bool inserted;
    while (!FUN_141bc0c50(entries, hash, key, value, &inserted))
        FUN_141bc2270();
}
}   // namespace f4m_141bc2970

// @f4 0x141bc2a00
namespace f4m_141bc2a00 {
struct HashMap_141bc2a00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141bc0dc0(HashMap_141bc2a00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141bc2380(HashMap_141bc2a00* map);

void FUN_141bc2a00(HashMap_141bc2a00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141bc0dc0(map, map->entries, keyHash, key, value, &result))
        FUN_141bc2380(map);
}
}   // namespace f4m_141bc2a00

// @f4 0x141bc2a90
namespace f4m_141bc2a90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void FUN_141bc2a90(UnkObject* self, void* value) {
    self->unk40 = value;
}
}   // namespace f4m_141bc2a90

// @f4 0x141bc2aa0
namespace f4m_141bc2aa0 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void FUN_141bc2aa0(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_141bc2aa0

// @f4 0x141bc2ab0
namespace f4m_141bc2ab0 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void FUN_141bc2ab0(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_141bc2ab0

// @f4 0x141bc2ac0
namespace f4m_141bc2ac0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_141bc2ac0(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_141bc2ac0

// @f4 0x141bc2ad0
namespace f4m_141bc2ad0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_141bc2ad0(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_141bc2ad0

// @f4 0x141bc2c00
namespace f4m_141bc2c00 {
extern "C" void FUN_141bb57d0(void* self, void* other);

struct Object_141ba84d0 {
    uint8_t unk00[0x170];
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
};

extern "C" void FUN_141bc2c00(Object_141ba84d0* self, Object_141ba84d0* other)
{
    FUN_141bb57d0(self, other);
    other->unk170 = self->unk170;
    other->unk174 = self->unk174;
    other->unk178 = self->unk178;
}
}   // namespace f4m_141bc2c00

// @f4 0x141bc2c50
namespace f4m_141bc2c50 {
void FUN_141bb58b0();

void FUN_141bc2c50(void)
{
    FUN_141bb58b0();
    return;
}
}   // namespace f4m_141bc2c50

// @f4 0x141bc2c60
namespace f4m_141bc2c60 {
void FUN_141bb5930();

void FUN_141bc2c60(void)
{
    FUN_141bb5930();
    return;
}
}   // namespace f4m_141bc2c60

// @f4 0x141bc2c70
namespace f4m_141bc2c70 {
void FUN_141bb5940();

void FUN_141bc2c70(void)
{
    FUN_141bb5940();
    return;
}
}   // namespace f4m_141bc2c70

// @f4 0x141bc2c80
namespace f4m_141bc2c80 {
void FUN_141bb5950();

void FUN_141bc2c80(void)
{
    FUN_141bb5950();
    return;
}
}   // namespace f4m_141bc2c80

// @f4 0x141bc2c90
namespace f4m_141bc2c90 {
void FUN_141bb59d0();

void FUN_141bc2c90(void)
{
    FUN_141bb59d0();
    return;
}
}   // namespace f4m_141bc2c90

// @f4 0x141bc2d70
namespace f4m_141bc2d70 {
// src: RTTI
struct NiDirectionalLight;

void FUN_141bb5ae0(NiDirectionalLight* light);

extern const char DAT_142e17998;

// src: RTTI
struct NiDirectionalLight {
    const void* vtable;
    uint8_t unk08[0x170 - 0x08];
    uint64_t unk170;
    uint32_t unk178;
    uint8_t unk17c[0x184 - 0x17c];
    uint32_t unk184;
};

NiDirectionalLight* FUN_141bc2d70(NiDirectionalLight* light)
{
    FUN_141bb5ae0(light);
    light->vtable = &DAT_142e17998;
    *(uint64_t*)&light->unk17c[0] = 0;
    light->unk184 = 0;
    light->unk178 = 0;
    light->unk170 = 0x3f800000;
    return light;
}
}   // namespace f4m_141bc2d70

// @f4 0x141bc2dc0
namespace f4m_141bc2dc0 {
// Updates the light's world data as any object does, then copies the first row of its world rotation to +0x170.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class NiUpdateData;

struct NiMatrix3
{
    float entry[3][4];
};

struct NiTransform
{
    NiMatrix3 rotate;     // 00
    NiPoint3 translate;   // 30
    float scale;          // 3C
};

// src: RTTI (NiAVObject); world after CommonLibF4 NiAVObject.h
class NiAVObject
{
public:
    virtual ~NiAVObject();
    void FUN_141ba40f0(NiUpdateData* data);   // NiAVObject's UpdateWorldData (src: CommonLibF4 NiAVObject.h, slot 34)

    unsigned char unknown008[0x68];
    NiTransform world;   // 070
};

// src: RTTI (NiDirectionalLight; bases NiLight, NiAVObject); its field is named by its offset
class NiDirectionalLight : public NiAVObject
{
public:
    void FUN_141bc2dc0(NiUpdateData* data);   // NiDirectionalLight's UpdateWorldData

    unsigned char unknown0B0[0xC0];
    NiPoint3 unknown170;   // 170
};

void NiDirectionalLight::FUN_141bc2dc0(NiUpdateData* data)
{
    NiAVObject::FUN_141ba40f0(data);
    unknown170.x = world.rotate.entry[0][0];
    unknown170.y = world.rotate.entry[0][1];
    unknown170.z = world.rotate.entry[0][2];
}
}   // namespace f4m_141bc2dc0

// @f4 0x141bc2e20
namespace f4m_141bc2e20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141bb5c10(void*, int);

void* FUN_141bc2e20(void* apArg1, int apArg2)
{
    FUN_141bb5c10(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bc2e20

// @f4 0x141bc2e80
namespace f4m_141bc2e80 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a280;

class NiDirectionalLight {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiDirectionalLight::GetRTTI() const
{
    return &DAT_145c0a280;
}
}   // namespace f4m_141bc2e80

// @f4 0x141bc2e90
namespace f4m_141bc2e90 {
extern __declspec(thread) int DAT_146a8c9c0;

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
extern "C" void FUN_141b0f450(char* buffer, unsigned int* fence);
extern "C" void* FUN_141b0efd0(char* manager, unsigned __int64 size, unsigned int alignment, bool aligned);
extern "C" void* FUN_141bc3320(void* address);
extern "C" void FUN_141bc2f60(void* self, void* clone, void* proc);

struct NiObject;
struct NiCloningProcess;
struct BSDynamicTriShape
{
    NiObject* CreateClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141bc2e90
NiObject* BSDynamicTriShape::CreateClone(NiCloningProcess& kCloning)
{

struct StateGuard
{
    int saved;
    StateGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x3b; }
    ~StateGuard() { DAT_146a8c9c0 = saved; }
};
    StateGuard guard;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(DAT_1438cc980, 0x1b0, 0x10, true);
    NiObject* clone;
    if (memory)
        clone = (NiObject*)FUN_141bc3320(memory);
    else
        clone = 0;
    FUN_141bc2f60(this, clone, &kCloning);
    return clone;
}
}   // namespace f4m_141bc2e90

// @f4 0x141bc2f60
namespace f4m_141bc2f60 {
class NiCloningProcess;

class NiObject {
public:
    virtual void vf00();
    virtual void vf08();
    long refCount_08;
    NiObject* Clone();
};

class BSGeometry {
public:
    void CopyMembers(BSGeometry* dst, NiCloningProcess& proc);
};

struct Mgr_141bc2f60 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50(void*);
    virtual void vf58(void*);
};

extern "C" {
    void FUN_141bb15e0(void* dst, void* u148);
    extern Mgr_141bc2f60* DAT_145c08f08;
}

class BSDynamicTriShape : public BSGeometry {
public:
    uint64_t unk00[0x29];  // +0x00..0x147
    void* unk148;          // +0x148
    uint64_t unk150[2];    // +0x150..0x15f
    uint32_t unk160;       // +0x160
    uint16_t unk164;       // +0x164
    uint16_t unk166;
    uint64_t unk168;
    uint32_t size_170;     // +0x170
    uint32_t unk174;
    BSSpinLock lock_178;   // +0x178
    void* data_180;        // +0x180
    NiObject* obj_188;     // +0x188
    void SetDynamicDataSize(uint32_t size);
    void CopyMembers(BSDynamicTriShape* dst, NiCloningProcess& proc);
};

void BSDynamicTriShape::CopyMembers(BSDynamicTriShape* dst, NiCloningProcess& proc) {
    BSGeometry::CopyMembers(dst, proc);
    if (dst->unk148 != unk148) {
        if (unk148) {
            DAT_145c08f08->vf50(unk148);
        }
        if (dst->unk148) {
            DAT_145c08f08->vf58(dst->unk148);
        }
        FUN_141bb15e0(dst, unk148);
    }
    dst->unk160 = unk160;
    dst->unk164 = unk164;
    dst->SetDynamicDataSize(size_170);
    lock_178.Lock(nullptr);
    memcpy_s(dst->data_180, size_170, data_180, size_170);
    lock_178.Unlock();
    NiObject* cloned = obj_188 ? obj_188->Clone() : nullptr;
    NiObject* cur = dst->obj_188;
    if (cur != cloned) {
        if (cloned) {
            _InterlockedIncrement(&cloned->refCount_08);
        }
        dst->obj_188 = cloned;
        if (cur) {
            long c = _InterlockedDecrement(&cur->refCount_08);
            if (c == 0) {
                cur->vf08();
            }
        }
    }
}
}   // namespace f4m_141bc2f60
