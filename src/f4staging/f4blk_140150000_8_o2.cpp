// src/f4staging/f4blk_140150000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>

// @f4 0x140158070
namespace f4m_140158070 {
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal;  // BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140158070

// @f4 0x140158120
namespace f4m_140158120 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_140158120(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140158120

// @f4 0x1401581b0
namespace f4m_1401581b0 {
extern void *DAT_145fff088;
void FUN_141ca39b0(void *manager, void *task);

// Forwards the load task to the task manager's queue routine.
void FUN_1401581b0(void *task)
{
    FUN_141ca39b0(DAT_145fff088, task);
}
}   // namespace f4m_1401581b0

// @f4 0x1401581c0
namespace f4m_1401581c0 {
struct Obj {
    char m_pad_0x0[0xfa8];
    void* m_value;
};

void* FUN_1401581c0(Obj* self) { return self->m_value; }
}   // namespace f4m_1401581c0

// @f4 0x1401581d0
namespace f4m_1401581d0 {
struct Item_1401581d0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object_1401581d0
{
    Item_1401581d0* FUN_1401581d0(uint32_t index) const;

    Item_1401581d0* items; // 0x00
};

// The address of the item at the index.
Item_1401581d0* Object_1401581d0::FUN_1401581d0(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1401581d0

// @f4 0x1401581e0
namespace f4m_1401581e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140158380(void*);

void FUN_1401581e0(Object* apArg1)
{
    FUN_140158380(&apArg1->m8);
}
}   // namespace f4m_1401581e0

// @f4 0x1401581f0
namespace f4m_1401581f0 {
struct HashEntry1581f0_1401581f0 {
    uint32_t key;                  
    uint32_t unk04;                
    HashEntry1581f0_1401581f0* next;         
};

struct HashTable1581f0_1401581f0 {
    uint32_t unk00;                
    uint32_t bucketCount;          
    uint32_t unk08;                
    uint32_t unk0c;                
    HashEntry1581f0_1401581f0* end;          
};

HashEntry1581f0_1401581f0* FUN_1401581f0(HashTable1581f0_1401581f0* table, HashEntry1581f0_1401581f0* buckets, uint32_t hash, uint32_t* key)
{
    HashEntry1581f0_1401581f0* found = 0;
    if (buckets != 0) {
        HashEntry1581f0_1401581f0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_1401581f0

// @f4 0x140158240
namespace f4m_140158240 {
// One slot of the scatter table; an unused slot has no next pointer.
struct TableEntry
{
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct ScatterTable
{
    uint32_t reserved00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t growth;
    TableEntry* sentinel;

    TableEntry* FUN_140158240(TableEntry* entries, uint32_t hash, const uint64_t& key);
};

// Returns the entry holding key in the chain that starts at the hash's slot, or null.
TableEntry* ScatterTable::FUN_140158240(TableEntry* entries, uint32_t hash, const uint64_t& key)
{
    TableEntry* found = 0;
    if (entries)
    {
        TableEntry* entry = &entries[hash & (capacity - 1)];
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
    return found;
}
}   // namespace f4m_140158240

// @f4 0x1401582a0
namespace f4m_1401582a0 {
extern "C" void* FUN_141b41d40(void* self, const char* str);
extern "C" void FUN_141b41e60(void* self);
extern "C" bool FUN_140158380(void* self, void* str, void* arg);

extern "C" bool FUN_1401582a0(void* self, const char* str, void* arg)
{
    uint8_t buffer[8];
    void* result = FUN_141b41d40(buffer, str);
    bool ok = FUN_140158380(reinterpret_cast<uint8_t*>(self) + 8, result, arg);
    FUN_141b41e60(buffer);
    return ok;
}
}   // namespace f4m_1401582a0

// @f4 0x1401582f0
namespace f4m_1401582f0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_1401582f0(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace f4m_1401582f0

// @f4 0x140158380
namespace f4m_140158380 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140158380
{
    uint64_t key;
    uint64_t value;
    HashEntry_140158380* next;
};

struct HashMap_140158380
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140158380* sentinel;
    uint64_t unk18;
    HashEntry_140158380* entries;
};

bool FUN_140158380(HashMap_140158380* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_140158380* found = nullptr;
    if (map->entries) {
        HashEntry_140158380* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140158380

// @f4 0x140158420
namespace f4m_140158420 {
// Describes the virtual machine's load task for the IO system's task list: copies its name into the caller's
// buffer.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (BSVMLoadTask)
class BSVMLoadTask
{
public:
    virtual ~BSVMLoadTask();
    bool FUN_140158420(char* buffer, uint32_t size) const;
};

bool BSVMLoadTask::FUN_140158420(char* buffer, uint32_t size) const
{
    strcpy_s(buffer, size, "VMLoadTask");
    return true;
}
}   // namespace f4m_140158420

// @f4 0x1401584b0
namespace f4m_1401584b0 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_1401584b0 { uint32_t key; Entry_1401584b0* next; };

struct Table_1401584b0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1401584b0* sentinel;
    uint8_t pad18[0x8];
    Entry_1401584b0* entries;

    __forceinline Entry_1401584b0* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_1401584b0* result = 0;
        if (entries) {
            Entry_1401584b0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1401584b0 {
    uint8_t pad0[0x8];
    Table_1401584b0 table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_1401584b0(Owner_1401584b0* table, const uint32_t& key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace f4m_1401584b0

// @f4 0x140158530
namespace f4m_140158530 {
// BSTScatterTableEntry<uint, TESForm*>: one slot of the hash table.
struct UintTESFormEntry {
    uint32_t key;
    void* value;
    UintTESFormEntry* next;
};

// BSTScatterTableKernel for keys uint and values TESForm*: the counts of a hash table.
struct UintTESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintTESFormEntry* FUN_140158530(UintTESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintTESFormEntry* UintTESFormEntryKernel::FUN_140158530(UintTESFormEntry* entries)
{
    UintTESFormEntry* entry = nullptr;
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
}   // namespace f4m_140158530

// @f4 0x140158590
namespace f4m_140158590 {
// BSTScatterTableEntry<TESForm*, TESForm*>: one slot of the hash table.
struct TESFormTESFormEntry {
    void* key;
    void* value;
    TESFormTESFormEntry* next;
};

// BSTScatterTableKernel for keys TESForm* and values TESForm*: the counts of a hash table.
struct TESFormTESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESFormTESFormEntry* FUN_140158590(TESFormTESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESFormTESFormEntry* TESFormTESFormEntryKernel::FUN_140158590(TESFormTESFormEntry* entries)
{
    TESFormTESFormEntry* entry = nullptr;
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
}   // namespace f4m_140158590

// @f4 0x140158650
namespace f4m_140158650 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_140158650(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140158650

// @f4 0x1401586e0
namespace f4m_1401586e0 {
uint64_t FUN_142936d38(uint64_t, uint32_t, uint32_t);

extern uint8_t DAT_1458d36c3;
extern unsigned char DAT_1458d3bf0[];

void FUN_1401586e0()
{
    const uint8_t value1 = DAT_1458d36c3;
    if (value1 != 0) {
        return;
    }
    FUN_142936d38(reinterpret_cast<uintptr_t>(DAT_1458d3bf0), 0, 0x4f8);
    DAT_1458d36c3 = 1;
    return;
}
}   // namespace f4m_1401586e0

// @f4 0x140158750
namespace f4m_140158750 {
// A BSTArray of 16-byte elements: the heap block first, then the element count.  src: modding community (BSTArray layout)
struct Item16 {
    uint64_t a;
    uint64_t b;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140158750(uint32_t destIndex, uint32_t srcIndex, uint32_t count);
};

// Moves count elements from srcIndex to destIndex inside the array's own block.
template <class T>
void BSTArray<T>::FUN_140158750(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(T));
}

template class BSTArray<Item16>;
}   // namespace f4m_140158750

// @f4 0x140158780
namespace f4m_140158780 {
// Does nothing (an empty override or callback).
void FUN_140158780()
{
}
}   // namespace f4m_140158780

// @f4 0x140158790
namespace f4m_140158790 {
extern "C" void FUN_141b0f450(void* self, void* arg);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void FUN_141b14580(void* heap, void* ptr);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void FUN_140158790(void* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x40);
    FUN_141b14580(heap, ptr);
}
}   // namespace f4m_140158790

// @f4 0x140158810
namespace f4m_140158810 {
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b57d10();

void* FUN_140158810()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    return DAT_1458d4170;
}
}   // namespace f4m_140158810

// @f4 0x140158960
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140158960 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_1401590e0(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_140158960(unsigned char* table)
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
                FUN_1401590e0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140158960
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140158a70
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140158a70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_140159230(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_140158a70(unsigned char* table)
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
                FUN_140159230(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140158a70
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140158b80
namespace f4m_140158b80 {
void FUN_140158b80(void* storage, uint32_t first, uint32_t count)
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
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140158b80

// @f4 0x140158be0
namespace f4m_140158be0 {
uintptr_t FUN_1401562e0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140158be0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1401562e0(self, a, b, c, scratch);
}
}   // namespace f4m_140158be0

// @f4 0x140158c00
namespace f4m_140158c00 {
// src: PC_PDB_2019 0x140158c00
// Shared/FormComponents/TESForm.cpp

class TESForm;

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t uiValue;
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(BSTArrayIterator const& arOther) : pEntry(arOther.pEntry) {}

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);

    uint32_t GetIndex(BSTArrayIterator<T> aWhere) const
    {
        return static_cast<uint32_t>(aWhere.pEntry - static_cast<T*>(data));
    }
};

template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = GetIndex(aWhere);
    if (size == 1)
    {
        if (data)
        {
            size = 0;
        }
    }
    else
    {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
        --size;
    }

    if (size == 0)
    {
        return BSTArrayIterator<T>(nullptr);
    }

    return BSTArrayIterator<T>(static_cast<T*>(data) + index);
}

typedef BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> FormValuePair;
template BSTArrayIterator<FormValuePair> BSTArray<FormValuePair, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<FormValuePair> aWhere);
}   // namespace f4m_140158c00

// @f4 0x140158ca0
namespace f4m_140158ca0 {
struct Entry
{
    uint32_t key;
    void* value;
    Entry* next;
};

struct EntryTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeSearchIndex;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct RemovedValue
{
    void** destination;
};

struct EntryMap
{
    void* owner;
    EntryTable table;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140156210(EntryTable* table, Entry* entries, uint32_t hash,
    const uint32_t* key, RemovedValue* removed);

bool FUN_140158ca0(EntryMap* map, const uint32_t* key, void** value)
{
    EntryTable* table = &map->table;
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    RemovedValue removed = { value };
    return FUN_140156210(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_140158ca0

// @f4 0x140158d00
namespace f4m_140158d00 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140156210(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140158d00(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140156210(a, b, c, d, &value);
}
}   // namespace f4m_140158d00

// @f4 0x140158d30
namespace f4m_140158d30 {
struct Result {
    unsigned int value;
};

struct Owner {
    char field_00[0x20];
    void* table;
};

void FUN_141b107a0(Result* out, unsigned int key, int flag);
void FUN_140156210(Owner* owner, void* table, unsigned int hash, unsigned int* key, void** value);

// Hashes the key, then forwards the owner's table, key and value to a lookup.
void FUN_140158d30(Owner* owner, unsigned int* key, void* value) {
    Result hash;
    FUN_141b107a0(&hash, *key, 0);
    void* argument = value;
    FUN_140156210(owner, owner->table, hash.value, key, &argument);
}
}   // namespace f4m_140158d30

// @f4 0x140158d90
namespace f4m_140158d90 {
struct UnkMap_140158d90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140158d90
{
    uint64_t unk00;
    UnkMap_140158d90 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_1401562e0(UnkMap_140158d90* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_140158d90(UnkOwner_140158d90* a_this, const uint32_t* a_key)
{
    UnkMap_140158d90* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_1401562e0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140158d90

// @f4 0x140158de0
namespace f4m_140158de0 {
class TESForm;
namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned i;
    float f;
};
}
template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> FormValue;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<FormValue, BSTArrayHeapAllocator> FormValueArray;
typedef BSTArrayIterator<FormValue> FormValueIterator;

template<>
// src: PC_PDB_2019 0x140158de0
FormValueIterator FormValueArray::RemoveFast(FormValueIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(FormValue));
    --size;
    return FormValueIterator(*this, index);
}
}   // namespace f4m_140158de0

// @f4 0x140158e70
namespace f4m_140158e70 {
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal;  // BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140158e70(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::FUN_140158e70(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 16  /* sizeof(BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>) */);
    size -= count;
}
}   // namespace f4m_140158e70

// @f4 0x140158ed0
namespace f4m_140158ed0 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1401562e0(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint32_t* key, bool* removal);

bool FUN_140158ed0(HashTable* table, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    bool removal;
    return FUN_1401562e0(table, table->entries, hash, key, &removal);
}
}   // namespace f4m_140158ed0

// @f4 0x140158f20
namespace f4m_140158f20 {
uint64_t FUN_140150b70(uint64_t, uint64_t);

void FUN_140158f20(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>((value2 - 1)) * 8));
    const uint64_t callResult1 = FUN_140150b70(value1, value4);
    *reinterpret_cast<uint64_t*>(arg1) = callResult1;
    return;
}
}   // namespace f4m_140158f20

// @f4 0x140158f50
namespace f4m_140158f50 {
struct Obj { void* p0; };
void* FUN_140150de0(void* p);
// Refreshes the held pointer in place when present.
void FUN_140158f50(Obj* self)
{
    if (self->p0)
        self->p0 = FUN_140150de0(self->p0);
}
}   // namespace f4m_140158f50

// @f4 0x140158fd0
namespace f4m_140158fd0 {
class BSStorage;
class BSVMLoadTask;
namespace BSScript {
struct IHandleReaderWriter;
class ObjectBindPolicy;
}
namespace BSScript {
class ObjectBindPolicy {
public:
    void LoadFromBoundInfoBuffer(unsigned __int64, BSScript::IHandleReaderWriter const &, BSStorage const &);
};
}
class BSVMLoadTask {
public:
    virtual void Run();
};

extern uint8_t DAT_142c599e8;
extern int64_t DAT_1458d3308;
uint8_t FUN_1412e4830(uint8_t *, uint8_t *, uint8_t *);
void FUN_141b58f10(uint8_t *);

void FUN_1426edab0(uint8_t *);

// src: PC_PDB_2019 0x140158fd0
void BSVMLoadTask::Run()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    uint8_t s58[24];
    struct { uint8_t **f0; uint32_t f1; uint64_t f2; uint8_t f3; uint64_t f4; uint64_t f5; uint64_t f6; } m_s40;

    m_s40.f1 = 0;
    m_s40.f2 = 0;
    m_s40.f3 = 0;
    m_s40.f0 = (uint8_t **)(&DAT_142c599e8);
    m_s40.f5 = 0;
    m_s40.f4 = (uint64_t)*(uint32_t *)(self + 0x50);
    this_00 = (uint8_t *)(DAT_1458d3308 + 0x288);
    m_s40.f6 = *(uint64_t *)(self + 0x40);
    FUN_1412e4830 (s58,*(uint8_t **)(self + 0x48),(uint8_t *)(DAT_1458d3308 + 0x1e0));
    ((BSScript::ObjectBindPolicy *)(this_00))->LoadFromBoundInfoBuffer(*(uint64_t *)(self + 0x58), *(BSScript::IHandleReaderWriter const *)((uint8_t *)s58), *(BSStorage const *)((uint8_t *)&m_s40.f0));
    FUN_1426edab0((uint8_t *)s58);
    FUN_141b58f10((uint8_t *)&m_s40.f0);
    return;
}
}   // namespace f4m_140158fd0
