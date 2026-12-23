// src/f4staging/f4blk_1401b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1401b7040
namespace f4m_1401b7040 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1401b7040
{
    uint64_t key;
    uint64_t value;
    HashEntry_1401b7040* next;
};

struct HashMap_1401b7040
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1401b7040* sentinel;
    uint64_t unk18;
    HashEntry_1401b7040* entries;
};

bool FUN_1401b7040(HashMap_1401b7040* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1401b7040* found = nullptr;
    if (map->entries) {
        HashEntry_1401b7040* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_1401b7040

// @f4 0x1401b70e0
namespace f4m_1401b70e0 {
struct SortedEntry {
    uint32_t key;
    uint32_t value;
};

struct SortedArray {
    uint32_t FUN_1401b70e0(uint32_t key);

    SortedEntry* data;
    uint32_t size;
};

// Binary search; index of key or -1.
uint32_t SortedArray::FUN_1401b70e0(uint32_t key) {
    uint32_t found = 0xffffffff;
    if (size) {
        uint32_t low = 0;
        uint32_t high = size;
        do {
            uint32_t mid = (high + low) >> 1;
            uint32_t current = data[mid].key;
            if (key < current) {
                high = mid;
            } else if (key > current) {
                low = mid + 1;
            } else {
                found = mid;
            }
        } while (low < high && found == 0xffffffff);
    }
    return found;
}
}   // namespace f4m_1401b70e0

// @f4 0x1401b7140
namespace f4m_1401b7140 {
// BSTScatterTableEntry<uint, BSFixedStringCS>: one slot of the hash table.
struct UintBSFixedStringCSEntry {
    uint32_t key;
    void* value;
    UintBSFixedStringCSEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSFixedStringCS: the counts of a hash table.
struct UintBSFixedStringCSEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSFixedStringCSEntry* FUN_1401b7140(UintBSFixedStringCSEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSFixedStringCSEntry* UintBSFixedStringCSEntryKernel::FUN_1401b7140(UintBSFixedStringCSEntry* entries)
{
    UintBSFixedStringCSEntry* entry = nullptr;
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
}   // namespace f4m_1401b7140

// @f4 0x1401b71a0
namespace f4m_1401b71a0 {
// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::PersistentStringInfo*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_PersistentStringInfoEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values `anonymous_namespace'::PersistentStringInfo*: the counts of a hash table.
struct BSFixedStringAnonymous_namespace_PersistentStringInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* FUN_1401b71a0(BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* BSFixedStringAnonymous_namespace_PersistentStringInfoEntryKernel::FUN_1401b71a0(BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* entries)
{
    BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* entry = nullptr;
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
}   // namespace f4m_1401b71a0

// @f4 0x1401b7200
namespace f4m_1401b7200 {
// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::StringFileInfo*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_StringFileInfoEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_StringFileInfoEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values `anonymous_namespace'::StringFileInfo*: the counts of a hash table.
struct BSFixedStringAnonymous_namespace_StringFileInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringAnonymous_namespace_StringFileInfoEntry* FUN_1401b7200(BSFixedStringAnonymous_namespace_StringFileInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringAnonymous_namespace_StringFileInfoEntry* BSFixedStringAnonymous_namespace_StringFileInfoEntryKernel::FUN_1401b7200(BSFixedStringAnonymous_namespace_StringFileInfoEntry* entries)
{
    BSFixedStringAnonymous_namespace_StringFileInfoEntry* entry = nullptr;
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
}   // namespace f4m_1401b7200

// @f4 0x1401b73b0
namespace f4m_1401b73b0 {
// src: localization IDs begin with the four characters "<ID=".
bool HasLocalizationIdPrefix(const char* text)
{
    if (text)
        return strncmp(text, "<ID=", 4) == 0;
    return false;
}
}   // namespace f4m_1401b73b0

// @f4 0x1401b73e0
namespace f4m_1401b73e0 {
// Does nothing (an empty override or callback).
void FUN_1401b73e0()
{
}
}   // namespace f4m_1401b73e0

// @f4 0x1401b73f0
namespace f4m_1401b73f0 {
// Does nothing (an empty override or callback).
void FUN_1401b73f0()
{
}
}   // namespace f4m_1401b73f0

// @f4 0x1401b7400
namespace f4m_1401b7400 {
// Does nothing (an empty override or callback).
void FUN_1401b7400()
{
}
}   // namespace f4m_1401b7400

// @f4 0x1401b7410
namespace f4m_1401b7410 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Writes a form ID tag in front of a text.  src: STRING "<ID="
int FUN_1401b7410(char* buffer, unsigned int bufferSize, unsigned int formID, const char* text)
{
    return FormatTextBuffer(buffer, bufferSize, "%s%08X%c%s", "<ID=", formID, '>', text);
}
}   // namespace f4m_1401b7410

// @f4 0x1401b7540
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1401b7540 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_1401b81a0(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1401b7540(unsigned char* table)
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
                FUN_1401b81a0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1401b7540
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401b7650
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1401b7650 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1401b82f0(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1401b7650(unsigned char* table)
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
                FUN_1401b82f0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1401b7650
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401b7760
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1401b7760 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1401b8440(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1401b7760(unsigned char* table)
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
                FUN_1401b8440(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1401b7760
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401b7880
namespace f4m_1401b7880 {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void FUN_1401b7880(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Slot* slots = static_cast<Slot*>(DAT_1438cc980.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace f4m_1401b7880

// @f4 0x1401b7940
namespace f4m_1401b7940 {
extern unsigned char DAT_142b543f0[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d0680[];
extern unsigned char DAT_1458d0688[];
extern unsigned char DAT_1458d4ad8[];
__declspec(noalias) unsigned char FUN_1401b6f00(__int64, void* __restrict);
void FUN_141b42740(__int64, __int64);
void FUN_141b42850(__int64, __int64);
void FUN_142936bcc(__int64);

void FUN_1401b7940(__int64 a0, int a1, __int64 a2)
{
    __int64 v1002;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1020;
    __int64 v1034;
    __int64 v1035;
    __int64 v1037;
    __int64 v1038;
    unsigned char v1043;
    __int64 v1052;
    __int64 v1053;
    unsigned char t2;
    v1002 = (__int64)((__int64)(a2));
    if ((unsigned int)(a1) == (unsigned int)0) {
        v1003 = (unsigned int)((int)(*(int*)DAT_1458d0688));
        t2 = (unsigned char)((unsigned char)(v1003) & (unsigned char)1);
        if (t2 == (unsigned char)0) {
            v1004 = (unsigned int)(v1003 | (unsigned int)1);
            v1005 = (__int64)((__int64)DAT_142c4bb83);
            v1006 = (__int64)((__int64)DAT_1458d0680);
            *(int*)DAT_1458d0688 = (int)(v1004);
            FUN_141b42740((__int64)(v1006), (__int64)(v1005));
            v1020 = (__int64)((__int64)DAT_142b543f0);
            FUN_142936bcc((__int64)(v1020));
        }
        v1034 = (__int64)((__int64)DAT_1458d0680);
        v1035 = (__int64)(v1002);
        FUN_141b42850((__int64)(v1035), (__int64)(v1034));
        return;
    }
    v1037 = (__int64)((__int64)&a1);
    v1038 = (__int64)((__int64)(a0) + (__int64)8);
    v1043 = (unsigned char)FUN_1401b6f00((__int64)(v1038), (void*)((__int64)(v1037)));
    if (v1043 == (unsigned char)0) {
        v1052 = (__int64)((__int64)DAT_1458d4ad8);
        v1053 = (__int64)(v1002);
        FUN_141b42850((__int64)(v1053), (__int64)(v1052));
        return;
    }
    return;
}
}   // namespace f4m_1401b7940
