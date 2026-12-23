// src/f4staging/f4blk_140cd0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdarg.h>

// @f4 0x140cd90c0
namespace f4m_140cd90c0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140cd8f10(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140cd9920(Object* object);

// Retries an operation until it succeeds.
void FUN_140cd90c0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140cd8f10(object, object->field_20, value, id, arg, extra))
        FUN_140cd9920(object);
}
}   // namespace f4m_140cd90c0

// @f4 0x140cd9320
namespace f4m_140cd9320 {
extern "C" {
void FUN_140cd97e0(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_140cd9320(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                FUN_140cd97e0(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_140cd9320

// @f4 0x140cd9450
namespace f4m_140cd9450 {
struct MemoryManager;
struct ReleaseContext;
struct ReleaseEvent;

struct OwnedBuffer
{
    uint64_t metadata;
    void* allocation;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, uint32_t options);

inline void ReleaseAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, allocation, 0);
}

void FUN_140cd9450(ReleaseContext* context, const ReleaseEvent* event, OwnedBuffer* buffer)
{
    ReleaseAllocation(buffer->allocation);
    buffer->allocation = 0;
}
}   // namespace f4m_140cd9450

// @f4 0x140cd94b0
namespace f4m_140cd94b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* FUN_140cd94b0(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_140cd94b0

// @f4 0x140cd9500
namespace f4m_140cd9500 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cd9500(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd9500

// @f4 0x140cd9580
namespace f4m_140cd9580 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cd9580(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cd9580

// @f4 0x140cd95c0
namespace f4m_140cd95c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140cd95c0(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_140cd95c0

// @f4 0x140cd9680
namespace f4m_140cd9680 {
// One 0x20-byte chain node: the dword key, two qword payloads and the chain
// link.  src: reasoned name
struct HashEntry {
    uint32_t m_uiKey;    // +0x00
    char pad04[4];       // +0x04
    void* m_pValue0;     // +0x08
    void* m_pValue1;     // +0x10
    HashEntry* m_pNext;  // +0x18
};

// The hash table: the mask at +0x04, the end sentinel at +0x10 and the bucket
// array at +0x20.  src: reasoned name
struct HashTable {
    uint32_t m_uiCount;      // +0x00
    uint32_t m_uiMask;       // +0x04
    char pad08[8];           // +0x08
    HashEntry* m_pSentinel;  // +0x10
    char pad18[8];           // +0x18
    HashEntry* m_pData;      // +0x20
};

// The two qwords copied out of a found node.  src: reasoned name
struct LookupOut {
    void* m_pValue0;  // +0x00
    void* m_pValue1;  // +0x08
};

// Hashes the 32-bit key.  src: reasoned name
extern "C" void FUN_141b107a0(uint32_t* puiHash, uint32_t uiKey, uint32_t uiSeed);

// Looks the key up and copies its two payload pointers out.  src: reasoned name
bool FUN_140cd9680(HashTable* pTable, uint32_t* pKey, LookupOut* pOut)
{
    uint32_t uiHash;
    FUN_141b107a0(&uiHash, *pKey, 0);

    HashEntry* pFound = NULL;
    HashEntry* pData = pTable->m_pData;
    if (pData != NULL)
    {
        HashEntry* pEntry = &pData[((size_t)(pTable->m_uiMask - 1)) & (size_t)uiHash];
        if (pEntry != NULL && pEntry->m_pNext != NULL)
        {
            while (pEntry != NULL)
            {
                if (pEntry->m_uiKey == *pKey)
                {
                    pFound = pEntry;
                    break;
                }

                pEntry = pEntry->m_pNext;
                if (pEntry == NULL)
                    break;
                if (pEntry == pTable->m_pSentinel)
                    break;
            }
        }
    }

    bool bFound = pFound != NULL;
    if (bFound)
    {
        pOut->m_pValue0 = pFound->m_pValue0;
        pOut->m_pValue1 = pFound->m_pValue1;
    }
    return bFound;
}
}   // namespace f4m_140cd9680

// @f4 0x140cd9720
namespace f4m_140cd9720 {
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
Entry* FUN_140cd9720(Table* t, Entry* entries) {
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
}   // namespace f4m_140cd9720

// @f4 0x140cd9770
namespace f4m_140cd9770 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_140cd9770(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_140cd9770

// @f4 0x140cd9790
namespace f4m_140cd9790 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_140cd9790(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_140cd9790

// @f4 0x140cd97b0
namespace f4m_140cd97b0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140cd97b0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140cd97b0

// @f4 0x140cd97c0
namespace f4m_140cd97c0 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void FUN_140cd97c0(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace f4m_140cd97c0

// @f4 0x140cd97e0
namespace f4m_140cd97e0 {
// Does nothing (an empty override or callback).
void FUN_140cd97e0()
{
}
}   // namespace f4m_140cd97e0

// @f4 0x140cd97f0
namespace f4m_140cd97f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140cd9850(void*);

void FUN_140cd97f0(Object* apArg1)
{
    FUN_140cd9850(&apArg1->m8);
}
}   // namespace f4m_140cd97f0

// @f4 0x140cd9800
namespace f4m_140cd9800 {
struct BGSFormChanges;

struct BSTScatterTableDefaultKVStorage {};

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

struct BSTScatterTableEntry_140cd9800 {
    uint32_t key;
    uint8_t pad04[0x14];
    BSTScatterTableEntry_140cd9800* next;
};

template <class T>
struct BSTScatterTableHeapAllocator {};

template <class Traits>
struct BSTScatterTableKernel_140cd9800 {
    uint8_t pad00[0x4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_140cd9800* pTerminator;

    bool QContainsKey(BSTScatterTableEntry_140cd9800 const* apTable, uint32_t auiHashValue, uint32_t const& aKey) const;
};

// src: PC_PDB_2019 0x140cd9800
bool BSTScatterTableKernel_140cd9800<int>::QContainsKey(BSTScatterTableEntry_140cd9800 const* apTable, uint32_t auiHashValue, uint32_t const& aKey) const
{
    BSTScatterTableEntry_140cd9800 const* found = 0;
    if (apTable) {
        BSTScatterTableEntry_140cd9800 const* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140cd9800

// @f4 0x140cd9850
namespace f4m_140cd9850 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct BGSFormChanges_140cd9850
{
	uint8_t pad0[0x10];
};

struct BSTScatterTableEntry_140cd9850
{
	uint32_t key;
	uint8_t pad04[0x14];
	BSTScatterTableEntry_140cd9850* next;
};

struct BSTScatterTableBase_140cd9850
{
	uint8_t pad0[0x4];
	uint32_t capacity;
	uint8_t pad08[0x8];
	BSTScatterTableEntry_140cd9850* sentinel;
	uint8_t pad18[0x8];
	BSTScatterTableEntry_140cd9850* pTable;

	bool QContainsKeyImpl(const uint32_t& aKey) const;
};

// src: PC_PDB_2019 0x140cd9850
bool BSTScatterTableBase_140cd9850::QContainsKeyImpl(const uint32_t& aKey) const
{
	uint32_t hash;
	FUN_141b107a0(&hash, aKey, 0);
	BSTScatterTableEntry_140cd9850* result = 0;
	if (pTable) {
		BSTScatterTableEntry_140cd9850* entry = &pTable[hash & (capacity - 1)];
		if (entry && entry->next) {
			do {
				if (entry->key == aKey) { result = entry; break; }
				entry = entry->next;
			} while (entry && entry != sentinel);
		}
	}
	return result ? true : false;
}
}   // namespace f4m_140cd9850

// @f4 0x140cd9920
namespace f4m_140cd9920 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140cd9920
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    void* value2;
    Entry_FUN_140cd9920* next;
};

struct Table_FUN_140cd9920
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140cd9920* entries;
};

void FUN_140cd9b30(Table_FUN_140cd9920* table, Entry_FUN_140cd9920* entries, unsigned int hash, Entry_FUN_140cd9920* source);

void FUN_140cd9920(Table_FUN_140cd9920* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140cd9920* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140cd9920* entries = (Entry_FUN_140cd9920*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140cd9920), 0, false);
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
        Entry_FUN_140cd9920* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_140cd9b30(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140cd9920

// @f4 0x140cd9a30
namespace f4m_140cd9a30 {
// FUN_140cd9a30: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140cd9a30
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140cd8bd0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140cd9a30
{
	void*           vtbl;   // 00
	Table_140cd9a30 table;  // 08

	void FUN_140cd9a30(const uint32_t& a_key, void* a_value);
};
void Owner_140cd9a30::FUN_140cd9a30(const uint32_t& a_key, void* a_value)
{
	Table_140cd9a30* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140cd8bd0(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd9a30

// @f4 0x140cd9a90
namespace f4m_140cd9a90 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140cd8bd0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140cd9a90(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140cd8bd0(a, b, c, d, &value);
}
}   // namespace f4m_140cd9a90

// @f4 0x140cd9ac0
namespace f4m_140cd9ac0 {
// FUN_140cd9ac0: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140cd9ac0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140cd8bd0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_140cd9ac0(const uint32_t& a_key, void* a_value);
};

void Table_140cd9ac0::FUN_140cd9ac0(const uint32_t& a_key, void* a_value)
{
	Table_140cd9ac0* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140cd8bd0(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd9ac0

// @f4 0x140cd9b30
namespace f4m_140cd9b30 {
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
bool FUN_140cd9b30(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_140cd9b30

// @f4 0x140cd9cc0
namespace f4m_140cd9cc0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cd9cc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140cd8f10(HashMap_140cd9cc0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140cd9920(HashMap_140cd9cc0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140cd9cc0(HashMap_140cd9cc0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140cd8f10(map, map->entries, hash, key, value, &existed))
    {
        FUN_140cd9920(map);
    }
}
}   // namespace f4m_140cd9cc0

// @f4 0x140cd9da0
namespace f4m_140cd9da0 {
struct Log;
extern Log* DAT_145a73360;

void FUN_141b15d70(int channel, const char* format, va_list* args);
void FUN_140cde3d0(Log* log, const char* format, va_list args);

// Logs a message on channel 6 and to the open log, if any.
void SaveGameWarning(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    FUN_141b15d70(6, format, &args);
    if (DAT_145a73360)
        FUN_140cde3d0(DAT_145a73360, format, args);
}
}   // namespace f4m_140cd9da0

// @f4 0x140cd9e00
namespace f4m_140cd9e00 {
void FUN_140cda410();

void FUN_140cd9e00(void)
{
    FUN_140cda410();
    return;
}
}   // namespace f4m_140cd9e00

// @f4 0x140cd9e10
namespace f4m_140cd9e10 {
void FUN_140cda3e0();

void FUN_140cd9e10(void)
{
    FUN_140cda3e0();
    return;
}
}   // namespace f4m_140cd9e10

// @f4 0x140cd9e20
namespace f4m_140cd9e20 {
// Returns 0 when the value fits in 8 bits, 1 when it fits in 16 bits, and 2 otherwise.  src: reasoned name
int GetUnsignedWidthClass(unsigned int value)
{
    if (value <= 0xFF) {
        return 0;
    }
    return value > 0xFFFF ? 2 : 1;
}
}   // namespace f4m_140cd9e20

// @f4 0x140cd9e40
namespace f4m_140cd9e40 {
extern const uint32_t DAT_143789868[]; // a global table

// Reasoned: entry i of the global table.
uint32_t FUN_140cd9e40(int32_t index)
{
    return DAT_143789868[index];
}
}   // namespace f4m_140cd9e40

// @f4 0x140cd9e60
namespace f4m_140cd9e60 {
struct ByteWriter;
void FUN_140cda410(ByteWriter* writer, const void* data, uint32_t size);

// Writes value as 1, 2 or 4 bytes for size codes 0, 1 and 2.
void FUN_140cd9e60(ByteWriter* writer, uint32_t value, uint32_t sizeCode) {
    switch (sizeCode) {
    case 0: {
        uint8_t byteValue = static_cast<uint8_t>(value);
        FUN_140cda410(writer, &byteValue, 1);
        break;
    }
    case 1: {
        uint16_t wordValue = static_cast<uint16_t>(value);
        FUN_140cda410(writer, &wordValue, 2);
        break;
    }
    case 2:
        FUN_140cda410(writer, &value, 4);
        break;
    }
}
}   // namespace f4m_140cd9e60

// @f4 0x140cd9ed0
namespace f4m_140cd9ed0 {
// Reasoned: writes a value of 1, 2 or 4 bytes (size code 0, 1, 2).
void FUN_140cd9ed0(void* destination, uint32_t value, int32_t sizeCode)
{
    switch (sizeCode)
    {
    case 0:
        *(uint8_t*)destination = (uint8_t)value;
        break;
    case 1:
        *(uint16_t*)destination = (uint16_t)value;
        break;
    case 2:
        *(uint32_t*)destination = value;
        break;
    }
}
}   // namespace f4m_140cd9ed0

// @f4 0x140cd9ef0
namespace f4m_140cd9ef0 {
extern "C" void FUN_140cda3e0(void* self, void* out, uint32_t size);

extern "C" uint32_t FUN_140cd9ef0(void* self, uint32_t* out, uint32_t type)
{
    switch (type) {
    case 0: {
        uint8_t buf = 0;
        FUN_140cda3e0(self, &buf, 1);
        *out = buf;
        return 1;
    }
    case 1: {
        uint16_t buf = 0;
        FUN_140cda3e0(self, &buf, 2);
        *out = buf;
        return 2;
    }
    case 2:
        FUN_140cda3e0(self, out, 4);
        return 4;
    default:
        return 0;
    }
}
}   // namespace f4m_140cd9ef0

// @f4 0x140cd9f80
namespace f4m_140cd9f80 {
uint32_t FUN_140cd9f80(const void* source, uint32_t* destination, uint32_t size)
{
    switch (size)
    {
    case 2:
        *destination = *static_cast<const uint32_t*>(source);
        return 4;
    case 1:
        *destination = *static_cast<const uint16_t*>(source);
        return 2;
    case 0:
        *destination = *static_cast<const uint8_t*>(source);
        return 1;
    }
    return 0;
}
}   // namespace f4m_140cd9f80

// @f4 0x140cd9fc0
namespace f4m_140cd9fc0 {
// Returns how many bytes a value takes in an encoding with a 2-bit length prefix: 1 below 2^6, 2 below 2^14,
// 4 below 2^30, and 0 when the value does not fit.  src: reasoned name
int GetPackedUIntSize(unsigned int value)
{
    int size = 0;
    if (value < 0x40) {
        size = 1;
    } else if (value < 0x4000) {
        size = 2;
    } else if (value < 0x40000000) {
        size = 4;
    }
    return size;
}
}   // namespace f4m_140cd9fc0

// @f4 0x140cd9ff0
namespace f4m_140cd9ff0 {
extern void* DAT_142d36990;

void FUN_140cd9da0(void* errorContext);

void FUN_140cd9ff0(void* out, uint32_t value)
{
    if (value < 0x40)
    {
        *(uint8_t*)out = (uint8_t)(value << 2);
        return;
    }

    if (value < 0x4000)
    {
        *(uint16_t*)out = (uint16_t)((value << 2) | 1);
        return;
    }

    if (value < 0x40000000)
    {
        *(uint32_t*)out = (value << 2) | 2;
        return;
    }

    FUN_140cd9da0(&DAT_142d36990);
}
}   // namespace f4m_140cd9ff0
