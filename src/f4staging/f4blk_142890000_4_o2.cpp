// src/f4staging/f4blk_142890000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142894030
namespace f4m_142894030 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

struct Object142894030 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object142894030* FUN_142894030(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object142894030* Object142894030::FUN_142894030(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142894030

// @f4 0x142894080
namespace f4m_142894080 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142894080(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142894080

// @f4 0x1428940d0
namespace f4m_1428940d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1428940d0(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428940d0

// @f4 0x142894120
namespace f4m_142894120 {
struct MemoryManager;
struct ResourceLink {
    void* owner;
    void* resource;
};

extern "C" {
    extern int32_t DAT_1438cce00;
    extern MemoryManager DAT_1438cc980;
    void FUN_141b0f450(MemoryManager*, int32_t*);
    void FUN_141b0f2e0(MemoryManager*, void*, bool);
}

ResourceLink* FUN_142894120(ResourceLink* link, unsigned flags)
{
    link->resource = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, link, false);
    }
    return link;
}
}   // namespace f4m_142894120

// @f4 0x142894170
namespace f4m_142894170 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142890d10(void*, int);

void* FUN_142894170(void* apArg1, int apArg2)
{
    FUN_142890d10(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142894170

// @f4 0x1428941d0
namespace f4m_1428941d0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1428941d0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1428941d0

// @f4 0x142894220
namespace f4m_142894220 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_142894220(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142894220

// @f4 0x142894270
namespace f4m_142894270 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_142894270(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142894270

// @f4 0x1428942c0
namespace f4m_1428942c0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1428942c0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1428942c0

// @f4 0x142894310
namespace f4m_142894310 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_142894310(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142894310

// @f4 0x142894400
namespace f4m_142894400 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142894400(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142894400

// @f4 0x142894440
namespace f4m_142894440 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142894440(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142894440

// @f4 0x142894480
namespace f4m_142894480 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142894480(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142894480

// @f4 0x1428944c0
namespace f4m_1428944c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1428944c0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1428944c0

// @f4 0x142894500
namespace f4m_142894500 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142894500(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142894500

// @f4 0x142894700
namespace f4m_142894700 {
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

    TableEntry* FUN_142894700(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_142894700(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_142894700

// @f4 0x142894760
namespace f4m_142894760 {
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

    TableEntry* FUN_142894760(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_142894760(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_142894760

// @f4 0x1428948e0
namespace f4m_1428948e0 {
struct HashEntry_1428948e0
{
    uint64_t value;     // 00
    HashEntry_1428948e0* next;    // 08
};

struct HashTable_1428948e0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1428948e0* FUN_1428948e0(HashTable_1428948e0* table, HashEntry_1428948e0* entries)
{
    HashEntry_1428948e0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1428948e0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1428948e0

// @f4 0x142894930
namespace f4m_142894930 {
// BSTScatterTableEntry<uint, BSGraphics::DomainShader*>: one slot of the hash table.
struct UintBSGraphics_DomainShaderEntry {
    uint32_t key;
    void* value;
    UintBSGraphics_DomainShaderEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSGraphics::DomainShader*: the counts of a hash table.
struct UintBSGraphics_DomainShaderEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSGraphics_DomainShaderEntry* GetNewEntry(UintBSGraphics_DomainShaderEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSGraphics_DomainShaderEntry* UintBSGraphics_DomainShaderEntryKernel::GetNewEntry(UintBSGraphics_DomainShaderEntry* entries)
{
    UintBSGraphics_DomainShaderEntry* entry = nullptr;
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
}   // namespace f4m_142894930

// @f4 0x142894990
namespace f4m_142894990 {
// BSTScatterTableEntry<uint, BSGraphics::HullShader*>: one slot of the hash table.
struct UintBSGraphics_HullShaderEntry {
    uint32_t key;
    void* value;
    UintBSGraphics_HullShaderEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSGraphics::HullShader*: the counts of a hash table.
struct UintBSGraphics_HullShaderEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSGraphics_HullShaderEntry* GetNewEntry(UintBSGraphics_HullShaderEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSGraphics_HullShaderEntry* UintBSGraphics_HullShaderEntryKernel::GetNewEntry(UintBSGraphics_HullShaderEntry* entries)
{
    UintBSGraphics_HullShaderEntry* entry = nullptr;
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
}   // namespace f4m_142894990

// @f4 0x1428949f0
namespace f4m_1428949f0 {
struct HashEntry
{
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* FUN_1428949f0(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = 0;
    uint32_t freeCount = table->freeCount;
    if (freeCount)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == 0 ? entry : freeEntry;
        }
        while (!freeEntry);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace f4m_1428949f0

// @f4 0x142894a40
namespace f4m_142894a40 {
struct HashEntry_142894a40
{
    uint64_t value;     // 00
    HashEntry_142894a40* next;    // 08
};

struct HashTable_142894a40
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_142894a40* FUN_142894a40(HashTable_142894a40* table, HashEntry_142894a40* entries)
{
    HashEntry_142894a40* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_142894a40* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_142894a40

// @f4 0x142894a90
namespace f4m_142894a90 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_142894a90 {
    int value;
};

// Reads the value through the second argument.
int FUN_142894a90(void*, Owner_142894a90* p)
{
    return p->value;
}
}   // namespace f4m_142894a90

// @f4 0x142894aa0
namespace f4m_142894aa0 {
int FUN_142894aa0(void* self, int* value)
{
    return *value;
}
}   // namespace f4m_142894aa0

// @f4 0x142894ab0
namespace f4m_142894ab0 {
int FUN_142894ab0(void* self, int* value)
{
    return *value;
}
}   // namespace f4m_142894ab0

// @f4 0x142894ac0
namespace f4m_142894ac0 {
void FUN_1400431d0(void* buffer, uint32_t size, const char* format, uint32_t value);

// Writes "BSShader - Unspecified: <value>" into the buffer.
void FUN_142894ac0(void* unused, uint32_t value, void* buffer, uint32_t size)
{
    FUN_1400431d0(buffer, size, "BSShader - Unspecified: %u", value);
}
}   // namespace f4m_142894ac0

// @f4 0x142894ae0
namespace f4m_142894ae0 {
void *FUN_142894ae0(const void *object, void *base, uint32_t mask) {
  const char *bytes = static_cast<const char *>(object);
  uint64_t index = (*reinterpret_cast<const uint32_t *>(bytes + 4) - 1) & mask;
  return static_cast<char *>(base) + index * 16;
}
}   // namespace f4m_142894ae0

// @f4 0x142894b00
namespace f4m_142894b00 {
extern "C" uint64_t FUN_142894b00(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_142894b00

// @f4 0x142894b20
namespace f4m_142894b20 {
extern "C" uint64_t FUN_142894b20(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_142894b20

// @f4 0x142894b40
namespace f4m_142894b40 {
extern "C" uint64_t FUN_142894b40(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_142894b40

// @f4 0x142894b60
namespace f4m_142894b60 {
// One 24-byte slot of a scatter table.
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;      // 0x08
    ScatterEntry* next;  // 0x10
};

// Scatter table bookkeeping (BSTScatterTable layout).
struct ScatterTable
{
    uint32_t pad;
    uint32_t capacity;  // 0x04

    ScatterEntry* FUN_142894b60(ScatterEntry* entries, uint32_t hash) const;
};

// The home slot of a hash.
ScatterEntry* ScatterTable::FUN_142894b60(ScatterEntry* entries, uint32_t hash) const
{
    return &entries[hash & (capacity - 1)];
}
}   // namespace f4m_142894b60

// @f4 0x142894b80
namespace f4m_142894b80 {
struct HashEntry
{
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;

    HashEntry* FUN_142894b80(HashEntry* entries, uint32_t hash) const;
};

HashEntry* HashTable::FUN_142894b80(HashEntry* entries, uint32_t hash) const
{
    const size_t mask = capacity - 1;
    const size_t bucket = mask & static_cast<size_t>(hash);
    return &entries[bucket];
}
}   // namespace f4m_142894b80

// @f4 0x142894ba0
namespace f4m_142894ba0 {
extern "C" uint64_t FUN_142894ba0(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_142894ba0

// @f4 0x142894bc0
namespace f4m_142894bc0 {
extern "C" uint64_t FUN_142894bc0(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_142894bc0

// @f4 0x142894be0
namespace f4m_142894be0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_142894be0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_142894be0

// @f4 0x142894bf0
namespace f4m_142894bf0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_142894bf0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_142894bf0

// @f4 0x142894c00
namespace f4m_142894c00 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_142894c00(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_142894c00

// @f4 0x142894c10
namespace f4m_142894c10 {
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
void ScatterTable_ClearSlots_142894c10(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_142894c10

// @f4 0x142894c30
namespace f4m_142894c30 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_142894c30(ArrayObject* obj, void** data)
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
}   // namespace f4m_142894c30

// @f4 0x142894c50
namespace f4m_142894c50 {
// FUN_142894c50: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_142894c50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_142894c50 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_142894c50(Entry_142894c50* a_entries);
};

void Table_142894c50::FUN_142894c50(Entry_142894c50* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_142894c50

// @f4 0x142894c70
namespace f4m_142894c70 {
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
void ScatterTable_ClearSlots_142894c70(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_142894c70

// @f4 0x142894c90
namespace f4m_142894c90 {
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
void ScatterTable_ClearSlots_142894c90(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_142894c90

// @f4 0x142894cb0
namespace f4m_142894cb0 {
// Does nothing (an empty override or callback).
void FUN_142894cb0()
{
}
}   // namespace f4m_142894cb0

// @f4 0x142894cc0
namespace f4m_142894cc0 {
// Does nothing (an empty override or callback).
void FUN_142894cc0()
{
}
}   // namespace f4m_142894cc0

// @f4 0x142894cd0
namespace f4m_142894cd0 {
// Does nothing (an empty override or callback).
void FUN_142894cd0()
{
}
}   // namespace f4m_142894cd0

// @f4 0x142894ce0
namespace f4m_142894ce0 {
// Does nothing (an empty override or callback).
void FUN_142894ce0()
{
}
}   // namespace f4m_142894ce0

// @f4 0x142894cf0
namespace f4m_142894cf0 {
// Does nothing (an empty override or callback).
void FUN_142894cf0()
{
}
}   // namespace f4m_142894cf0

// @f4 0x142894d00
namespace f4m_142894d00 {
// FUN_142894d00: hands its argument back unchanged.
void* FUN_142894d00(void* self)
{
    return self;
}
}   // namespace f4m_142894d00

// @f4 0x142894d10
namespace f4m_142894d10 {
void* FUN_142894d10(void* self) {
    return self;
}
}   // namespace f4m_142894d10

// @f4 0x142894d20
namespace f4m_142894d20 {
struct Self142894d20 {
    int* ptr;
};

// src: reasoned - reads the dword behind the pointer field
int FUN_142894d20(Self142894d20* self)
{
    return *self->ptr;
}
}   // namespace f4m_142894d20

// @f4 0x142894d30
namespace f4m_142894d30 {
void* FUN_142894d30(void* self) {
    return self;
}
}   // namespace f4m_142894d30

// @f4 0x142894d40
namespace f4m_142894d40 {
void* FUN_142894d40(void* self) {
    return self;
}
}   // namespace f4m_142894d40

// @f4 0x142894d50
namespace f4m_142894d50 {
struct Self142894d50 {
    int* ptr;
};

// src: reasoned - reads the dword behind the pointer field
int FUN_142894d50(Self142894d50* self)
{
    return *self->ptr;
}
}   // namespace f4m_142894d50

// @f4 0x142894d60
namespace f4m_142894d60 {
extern char DAT_1438ca420;

char *FUN_142894d60() { return &DAT_1438ca420; }
}   // namespace f4m_142894d60

// @f4 0x142894d70
namespace f4m_142894d70 {
extern char DAT_1438ca418;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142894d70() const;
};

const void* BGSProcedureRangeExecState::FUN_142894d70() const
{
    return &DAT_1438ca418;
}
}   // namespace f4m_142894d70

// @f4 0x142894d80
namespace f4m_142894d80 {
extern char DAT_1438ca414;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142894d80() const;
};

const void* BGSProcedureRangeExecState::FUN_142894d80() const
{
    return &DAT_1438ca414;
}
}   // namespace f4m_142894d80

// @f4 0x142894d90
namespace f4m_142894d90 {
extern char DAT_1438ca41c;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142894d90() const;
};

const void* BGSProcedureRangeExecState::FUN_142894d90() const
{
    return &DAT_1438ca41c;
}
}   // namespace f4m_142894d90

// @f4 0x142894da0
namespace f4m_142894da0 {
extern char DAT_1438ca410;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142894da0() const;
};

const void* BGSProcedureRangeExecState::FUN_142894da0() const
{
    return &DAT_1438ca410;
}
}   // namespace f4m_142894da0

// @f4 0x142894db0
namespace f4m_142894db0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142894db0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142894db0

// @f4 0x142894dc0
namespace f4m_142894dc0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142894dc0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142894dc0

// @f4 0x142894dd0
namespace f4m_142894dd0 {
struct UnkObject {
    void* unk00;
};

void* FUN_142894dd0(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142894dd0

// @f4 0x142894de0
namespace f4m_142894de0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142894de0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142894de0

// @f4 0x142894df0
namespace f4m_142894df0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142894df0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142894df0

// @f4 0x142894e00
namespace f4m_142894e00 {
struct UnkObject {
    void* unk00;
};

void* FUN_142894e00(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142894e00

// @f4 0x142894e10
namespace f4m_142894e10 {
extern unsigned int DAT_1438cce00;      // pool state word
extern unsigned char DAT_1438cc980[];   // pool lock storage

// Private stand-ins (Q5 debt): intrusive hash chain cells.
struct MapEntry {
    unsigned int hash;
};

struct MapBucket {
    MapEntry* entry;
    MapBucket* next;
};

// Private stand-in (Q5 debt): hash table header with the bucket array.
struct HashMap {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    MapBucket* buckets;         // 0x20
};

void  FUN_141b0f450(void* lock, void* state);
void* FUN_141b0efd0(void* lock, unsigned long long size, void* a3, void* a4);
void  FUN_141b0f2e0(void* lock, void* data, unsigned int flags);
void  FUN_142895360(HashMap* self, MapBucket* table, unsigned int hash,
                    MapBucket* bucket);

// Doubles the bucket table (minimum 8 slots), taking it from the guarded
// pool, clears the chain links, re-inserts the still-linked buckets of the
// old table into the new one, then hands the old block back to the pool.
void FUN_142894e10(HashMap* self)
{
    unsigned int oldCount = self->bucketCount;
    MapBucket* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    MapBucket* newTable = (MapBucket*)FUN_141b0efd0(
        &DAT_1438cc980, static_cast<unsigned long long>(newCount) << 4, NULL,
        NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        MapBucket* slot = newTable;
        do {
            slot->next = NULL;
            ++slot;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        MapBucket* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    FUN_142895360(self, self->buckets, s->entry->hash, s);
                }
                ++s;
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, oldTable, 0);
    }
}
}   // namespace f4m_142894e10

// @f4 0x142894f10
namespace f4m_142894f10 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

struct Entry_FUN_142894f10
{
    unsigned int key;
    unsigned int pad04;
    void* value[1];
    Entry_FUN_142894f10* next;
};

struct Table_FUN_142894f10
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_142894f10* entries;
};

void FUN_1428954f0(Table_FUN_142894f10* table, Entry_FUN_142894f10* entries, unsigned int hash, Entry_FUN_142894f10* source);

void FUN_142894f10(Table_FUN_142894f10* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_142894f10* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_142894f10* entries = (Entry_FUN_142894f10*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_142894f10), 0, false);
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
        Entry_FUN_142894f10* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                FUN_1428954f0(table, table->entries, e->key, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_142894f10
