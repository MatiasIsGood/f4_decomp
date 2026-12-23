// src/f4staging/f4blk_140b00000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140b04080
namespace f4m_140b04080 {
extern int DAT_145a66db8;
extern unsigned char DAT_145a66db0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcba20();

void* FUN_140b04080()
{
    if ((DAT_145a66db8 & 1) == 0)
    {
        DAT_145a66db8 = DAT_145a66db8 | 1;
        FUN_141b41d40(DAT_145a66db0, "XButton");
        FUN_142936bcc(FUN_142bcba20);
    }
    return DAT_145a66db0;
}
}   // namespace f4m_140b04080

// @f4 0x140b040e0
namespace f4m_140b040e0 {
extern int DAT_145a66dc8;
extern unsigned char DAT_145a66dc0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcba30();

void* FUN_140b040e0()
{
    if ((DAT_145a66dc8 & 1) == 0)
    {
        DAT_145a66dc8 = DAT_145a66dc8 | 1;
        FUN_141b41d40(DAT_145a66dc0, "YButton");
        FUN_142936bcc(FUN_142bcba30);
    }
    return DAT_145a66dc0;
}
}   // namespace f4m_140b040e0

// @f4 0x140b04140
namespace f4m_140b04140 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140b04140
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_140b04140* next;
};

struct Table_FUN_140b04140
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140b04140* entries;
};

void FUN_140b046b0(Table_FUN_140b04140* table, Entry_FUN_140b04140* entries, unsigned int hash, Entry_FUN_140b04140* source);

void FUN_140b04140(Table_FUN_140b04140* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140b04140* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140b04140* entries = (Entry_FUN_140b04140*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140b04140), 0, false);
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
        Entry_FUN_140b04140* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_140b046b0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140b04140

// @f4 0x140b04250
namespace f4m_140b04250 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140b04250
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_140b04250* next;
};

struct Table_FUN_140b04250
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140b04250* entries;
};

void FUN_140b04800(Table_FUN_140b04250* table, Entry_FUN_140b04250* entries, unsigned int hash, Entry_FUN_140b04250* source);

void FUN_140b04250(Table_FUN_140b04250* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140b04250* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140b04250* entries = (Entry_FUN_140b04250*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140b04250), 0, false);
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
        Entry_FUN_140b04250* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_140b04800(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140b04250

// @f4 0x140b04360
namespace f4m_140b04360 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize2(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x2);
    entries->size -= count;
}
}   // namespace f4m_140b04360

// @f4 0x140b043e0
namespace f4m_140b043e0 {
// FUN_140b043e0: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140b043e0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140affd20(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140b043e0
{
	void*           vtbl;   // 00
	Table_140b043e0 table;  // 08

	void FUN_140b043e0(const uint32_t& a_key, void* a_value);
};
void Owner_140b043e0::FUN_140b043e0(const uint32_t& a_key, void* a_value)
{
	Table_140b043e0* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140affd20(t->entries, hash, a_key, value);
}
}   // namespace f4m_140b043e0

// @f4 0x140b04440
namespace f4m_140b04440 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140affd20(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140b04440(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140affd20(a, b, c, d, &value);
}
}   // namespace f4m_140b04440

// @f4 0x140b04470
namespace f4m_140b04470 {
// FUN_140b04470: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140b04470
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140affd20(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_140b04470(const uint32_t& a_key, void* a_value);
};

void Table_140b04470::FUN_140b04470(const uint32_t& a_key, void* a_value)
{
	Table_140b04470* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140affd20(t->entries, hash, a_key, value);
}
}   // namespace f4m_140b04470

// @f4 0x140b044d0
namespace f4m_140b044d0 {
struct ScatterEntry {
    uint32_t key;
    uint32_t value;
    ScatterEntry* next;
};

struct ScatterRange {
    ScatterEntry* current;
    ScatterEntry* end;
};

struct ScatterTable {
    uint32_t field_00;
    uint32_t hashSize;
    uint32_t count;
    uint32_t field_0c;
    ScatterEntry* sentinel;
    uint64_t field_18;
    ScatterEntry* entries;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static bool IsEmptyEntry(const ScatterEntry* entry, const ScatterEntry* end) {
    return entry < end && entry->next == 0;
}

// Removes the current entry from its chain (or moves a later entry into its place), then advances the range
// past empty slots.
ScatterRange* FUN_140b044d0(ScatterTable* table, ScatterRange* __restrict result, ScatterRange* __restrict in) {
    ScatterEntry* current = in->current;
    if (current != 0) {
        ScatterEntry* next = current->next;
        if (next != 0) {
            ScatterEntry* vacated;
            if (next == table->sentinel) {
                uint32_t hash;
                FUN_141b107a0(&hash, current->key, 0);
                ScatterEntry* bucket = &table->entries[(table->hashSize - 1) & hash];
                if (bucket != current) {
                    ScatterEntry* previous = bucket;
                    while (previous->next != current) {
                        previous = previous->next;
                    }
                    previous->next = table->sentinel;
                }
                vacated = current;
                ++current;
            } else {
                current->key = next->key;
                current->value = next->value;
                current->next = next->next;
                if (next < current) {
                    ++current;
                }
                vacated = next;
            }
            vacated->next = 0;
            ++table->count;
        }
        while (IsEmptyEntry(current, in->end)) {
            ++current;
        }
    }
    result->current = current;
    result->end = in->end;
    return result;
}
}   // namespace f4m_140b044d0

// @f4 0x140b045c0
namespace f4m_140b045c0 {
// Small-buffer allocator holding a 31-bit allocation size, a 1-bit inline flag,
// and either a heap buffer pointer or an inline byte buffer.
// src: PC_PDB_2019 BSTSmallArrayHeapAllocator<N>
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const
    {
        return bLocal ? static_cast<const void*>(cLocalBuffer) : pHeapBuffer;
    }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

// Dynamic array combining an allocator base with the shared element count base.
// src: PC_PDB_2019 BSTArray<T, Allocator>
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const
    {
        return static_cast<const T*>(Allocator::QBuffer())[auiIndex];
    }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
};

// Default ascending ordering predicate used for sorted BSTArray searches.
// src: PC_PDB_2019 ArrayQuickSortFunctor<T>
template <class T>
struct ArrayQuickSortFunctor
{
    bool operator()(const T& arLeft, const T& arRight) const
    {
        return arRight > arLeft;
    }
};

// Binary-searches a sorted BSTArray for arValue, returning either the exact
// match index (setting arbFoundExact) or the insertion index of the first
// element greater than arValue.
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor,
    bool& arbFoundExact)
{
    int iFound = -1;
    arbFoundExact = false;
    if (arArray.size == 0)
    {
        iFound = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1)
        {
            const unsigned int iMid = ((iHigh - iLow) >> 1) + iLow;
            const T& arItem = arArray[iMid];
            if (!arFunctor(arItem, arValue))
            {
                if (arFunctor(arValue, arItem))
                {
                    iHigh = iMid - 1;
                }
                else
                {
                    iFound = iMid;
                    arbFoundExact = true;
                }
            }
            else
            {
                iLow = iMid + 1;
            }
        }
        if (iFound == -1)
        {
            iFound = iLow;
        }
    }
    return iFound;
}

// Finds arValue in a sorted BSTArray, returning its index or 0xFFFFFFFF if absent.
template <class T, class Functor, class Allocator, class Value>
unsigned int SortedFind(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor)
{
    bool bFoundExact = false;
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFoundExact);
    return bFoundExact ? uiIndex : 0xFFFFFFFFu;
}

template <class T, class Allocator>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    return SortedFind(arArray, arValue, ArrayQuickSortFunctor<T>());
}

// Inventory UI entry mapping an inventory handle to its sorted list of stack IDs.
// src: PC_PDB_2019 InventoryUserUIInterfaceEntry
class InventoryUserUIInterfaceEntry
{
public:
    void RemoveStackID(unsigned int aStackID);

    unsigned int hInvHandle;
    unsigned int uiPadding;
    BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> > usStackIndexA;
};

// Removes aStackID from the entry's sorted stack index array if present.
// src: PC_PDB_2019 0x140b045c0
void InventoryUserUIInterfaceEntry::RemoveStackID(unsigned int aStackID)
{
    unsigned short usStackID = static_cast<unsigned short>(aStackID);
    unsigned int uiIndex = SortedFind(usStackIndexA, usStackID);
    if (uiIndex < 0xFFFFFFFFu)
    {
        usStackIndexA.Remove(uiIndex, 1);
    }
}
}   // namespace f4m_140b045c0

// @f4 0x140b046b0
namespace f4m_140b046b0 {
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

extern ScatterEntry* FUN_140b039b0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140b046b0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140b039b0(table, entries);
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
}   // namespace f4m_140b046b0

// @f4 0x140b04800
namespace f4m_140b04800 {
struct SetEntry
{
    uint32_t key;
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
bool FUN_140b04800(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_140b04800

// @f4 0x140b04990
namespace f4m_140b04990 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140b04990
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140b01a70(HashMap_140b04990* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140b04140(HashMap_140b04990* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140b04990(HashMap_140b04990* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140b01a70(map, map->entries, hash, key, value, &existed))
    {
        FUN_140b04140(map);
    }
}
}   // namespace f4m_140b04990

// @f4 0x140b04a20
namespace f4m_140b04a20 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140b04a20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140b01be0(HashMap_140b04a20* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140b04250(HashMap_140b04a20* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140b04a20(HashMap_140b04a20* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140b01be0(map, map->entries, hash, key, value, &existed))
    {
        FUN_140b04250(map);
    }
}
}   // namespace f4m_140b04a20

// @f4 0x140b04c70
namespace f4m_140b04c70 {
extern void* DAT_1458d0ac8;

void* FUN_14204a950();
void FUN_14204cb90(void*, void*, int);

void FUN_140b04c70()
{
    void* value = DAT_1458d0ac8;
    FUN_14204cb90(value, FUN_14204a950(), 1);
}
}   // namespace f4m_140b04c70

// @f4 0x140b04ca0
namespace f4m_140b04ca0 {
extern void* DAT_1458d0ac8;

void* FUN_14204a950();
void FUN_14204cb90(void*, void*, int);

void FUN_140b04ca0()
{
    void* value = DAT_1458d0ac8;
    FUN_14204cb90(value, FUN_14204a950(), 3);
}
}   // namespace f4m_140b04ca0

// @f4 0x140b04cd0
namespace f4m_140b04cd0 {
extern void* DAT_145a67030;
extern char DAT_145a67040;
extern char* DAT_1458cec18;

void* FUN_140b07200(char* registry, char* base);
void FUN_140b08750(void* target, void* value);

struct ValueHolder_140b04cd0 {
    void* value;
    uint32_t flags;
};

void FUN_140b04cd0(void* value)
{
    ValueHolder_140b04cd0 holder;
    holder.value = value;
    holder.flags = 0;

    void* instance = DAT_145a67030;

    if (instance == 0)
    {
        instance = FUN_140b07200(&DAT_145a67040, DAT_1458cec18 + 0x10);
        DAT_145a67030 = instance;
    }

    FUN_140b08750((char*)instance + 0x10, &holder);
}
}   // namespace f4m_140b04cd0

// @f4 0x140b04d30
namespace f4m_140b04d30 {
extern "C" void* DAT_145a67030;
extern "C" void* DAT_1458cec18;
extern "C" char DAT_145a67040;
extern "C" void* FUN_140b07200(void* a, void* b);
extern "C" void FUN_140b08750(void* a, void* b);

struct Cls_140b04d30 {
    void* ptr;
    uint32_t flag;
};

extern "C" void FUN_140b04d30(void* self)
{
    void* p = DAT_145a67030;
    Cls_140b04d30 local;
    local.ptr = self;
    local.flag = 1;
    if (p == nullptr) {
        p = FUN_140b07200(&DAT_145a67040, static_cast<uint8_t*>(DAT_1458cec18) + 0x10);
        DAT_145a67030 = p;
    }
    FUN_140b08750(static_cast<uint8_t*>(p) + 0x10, &local);
}
}   // namespace f4m_140b04d30

// @f4 0x140b04d90
namespace f4m_140b04d90 {
struct Object;

struct Member40_Object
{
	char data[0x51];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	unsigned char u91;
	unsigned char u92;
	unsigned char u93;
	unsigned char u94;
};

extern char DAT_142d1ad68[];
extern char DAT_142d1ae18[];
extern char DAT_142d1ae28[];
extern char DAT_142d1ae40[];
extern char DAT_142d1ae50[];
unsigned __int64 FUN_1420f0e30(Object*, void*);
unsigned __int64 FUN_141b427f0(void*, unsigned __int64);
unsigned char FUN_1420f0ea0(Object*, void*);

void FUN_140b04d90(Object* apThis)
{
	unsigned __int64 r0 = FUN_1420f0e30(apThis, DAT_142d1ad68);
	unsigned __int64 r1 = FUN_141b427f0(&apThis->k40, r0);
	unsigned __int64 v0 = r1;
	unsigned char r2 = FUN_1420f0ea0(apThis, DAT_142d1ae18);
	apThis->u91 = (unsigned char)r2;
	unsigned __int64 v1 = r2;
	unsigned char r3 = FUN_1420f0ea0(apThis, DAT_142d1ae28);
	apThis->u92 = (unsigned char)r3;
	unsigned __int64 v2 = r3;
	unsigned char r4 = FUN_1420f0ea0(apThis, DAT_142d1ae40);
	apThis->u93 = (unsigned char)r4;
	unsigned __int64 v3 = r4;
	unsigned char r5 = FUN_1420f0ea0(apThis, DAT_142d1ae50);
	unsigned __int64 v4 = r5;
	apThis->u94 = (unsigned char)v4;
}
}   // namespace f4m_140b04d90

// @f4 0x140b04e20
namespace f4m_140b04e20 {
void FUN_1420f0780();
char* FUN_1420f0e30(char*, const char*);
void FUN_141b42740(char*, char*);
uint32_t FUN_1420f0f90(char*, const char*);
void FUN_141b426a0(char*);
uint8_t FUN_1420f0ea0(char*, const char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140b04e20(char* arg0)
{
    FUN_1420f0780();
    char* result2 = FUN_1420f0e30(arg0, "PCKey");
    FUN_141b42740((arg0 + 0x38), result2);
    char* result4 = FUN_1420f0e30(arg0, "ButtonText");
    FUN_141b42740((arg0 + 0x40), result4);
    char* result6 = FUN_1420f0e30(arg0, "XenonButton");
    FUN_141b42740((arg0 + 0x48), result6);
    char* result8 = FUN_1420f0e30(arg0, "PSNButton");
    FUN_141b42740((arg0 + 0x50), result8);
    char* result10 = FUN_1420f0e30(arg0, "SecondaryPCKey");
    FUN_141b42740((arg0 + 0x58), result10);
    char* result12 = FUN_1420f0e30(arg0, "SecondaryXenonButton");
    FUN_141b42740((arg0 + 0x60), result12);
    char* result14 = FUN_1420f0e30(arg0, "SecondaryPSNButton");
    FUN_141b42740((arg0 + 0x68), result14);
    uint32_t result16 = FUN_1420f0f90(arg0, "Justification");
    *reinterpret_cast<uint32_t*>((arg0 + 0x70)) = result16;
    FUN_141b426a0((arg0 + 0x78));
    FUN_141b426a0((arg0 + 0x80));
    char* result19 = FUN_1420f0e30(arg0, "DynamicMovieClipName");
    FUN_141b42740((arg0 + 0x88), result19);
    uint8_t result21 = FUN_1420f0ea0(arg0, "hasSecondaryButton");
    *reinterpret_cast<uint8_t*>((arg0 + 0x90)) = result21;
    uint8_t result22 = FUN_1420f0ea0(arg0, "ButtonDisabled");
    *reinterpret_cast<uint8_t*>((arg0 + 0x91)) = result22;
    uint8_t result23 = FUN_1420f0ea0(arg0, "SecondaryButtonDisabled");
    *reinterpret_cast<uint8_t*>((arg0 + 0x92)) = result23;
    uint8_t result24 = FUN_1420f0ea0(arg0, "ButtonVisible");
    *reinterpret_cast<uint8_t*>((arg0 + 0x93)) = result24;
    uint8_t result25 = FUN_1420f0ea0(arg0, "ButtonFlashing");
    *reinterpret_cast<uint8_t*>((arg0 + 0x94)) = result25;
    return arg0;
}
}   // namespace f4m_140b04e20

// @f4 0x140b04fb0
namespace f4m_140b04fb0 {
struct ButtonInfo_140b04fb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* text;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint8_t unk90;
    uint8_t buttonDisabled;
    uint8_t secondaryDisabled;
    uint8_t buttonVisible;
    uint8_t buttonFlashing;
};

void FUN_141b42850(void** dest, void** source);
const char* FUN_141b42900(void** text);
void FUN_1420f10c0(ButtonInfo_140b04fb0* info, const char* name, const char* value);
void FUN_1420f1130(ButtonInfo_140b04fb0* info, const char* name, uint8_t value);

void FUN_140b04fb0(ButtonInfo_140b04fb0* dest, ButtonInfo_140b04fb0* source)
{
    FUN_141b42850(&dest->text, &source->text);
    FUN_1420f10c0(dest, "ButtonText", FUN_141b42900(&dest->text));
    dest->buttonDisabled = source->buttonDisabled;
    FUN_1420f1130(dest, "ButtonDisabled", dest->buttonDisabled);
    dest->secondaryDisabled = source->secondaryDisabled;
    FUN_1420f1130(dest, "SecondaryButtonDisabled", dest->secondaryDisabled);
    dest->buttonVisible = source->buttonVisible;
    FUN_1420f1130(dest, "ButtonVisible", dest->buttonVisible);
    dest->buttonFlashing = source->buttonFlashing;
    FUN_1420f1130(dest, "ButtonFlashing", dest->buttonFlashing);
}
}   // namespace f4m_140b04fb0
