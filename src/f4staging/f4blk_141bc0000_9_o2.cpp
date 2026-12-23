// src/f4staging/f4blk_141bc0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141bc90b0
namespace f4m_141bc90b0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ResourceOwner
{
    void* dispatch;
    void* resourceState;
    void* resource;

    ResourceOwner* FUN_141bc90b0(uint32_t deletionFlags);
};

ResourceOwner* ResourceOwner::FUN_141bc90b0(uint32_t deletionFlags)
{
    resource = 0;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141bc90b0

// @f4 0x141bc9100
namespace f4m_141bc9100 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141bc6e80(void*, int);

void* FUN_141bc9100(void* apArg1, int apArg2)
{
    FUN_141bc6e80(apArg1, apArg2);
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
}   // namespace f4m_141bc9100

// @f4 0x141bc9180
namespace f4m_141bc9180 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141bc9180(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141bc9180

// @f4 0x141bc9280
namespace f4m_141bc9280 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141bc9280(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141bc9280

// @f4 0x141bc9370
namespace f4m_141bc9370 {
// One entry of the hash map: key, value, chain link.
struct Entry141bc9370 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry141bc9370* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable141bc9370 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry141bc9370* sentinel;   // 10 (end of chain)

    Entry141bc9370* FUN_141bc9370(Entry141bc9370* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry141bc9370* ScatterTable141bc9370::FUN_141bc9370(Entry141bc9370* entries, uint32_t hash, const uint32_t& key)
{
    Entry141bc9370* result = NULL;
    if (entries != NULL)
    {
        Entry141bc9370* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_141bc9370

// @f4 0x141bc9400
namespace f4m_141bc9400 {
struct Value_141bc9400
{
    uint32_t a, b, c;
};

struct Entry_141bc9400
{
    uint32_t key;               // 0x00
    Value_141bc9400 value;      // 0x04
    Entry_141bc9400* next;      // 0x10
};

struct Table_141bc9400
{
    char pad00[4];
    uint32_t capacity;          // 0x04
    char pad08[8];
    Entry_141bc9400* sentinel;  // 0x10
    char pad18[8];
    Entry_141bc9400* entries;   // 0x20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static inline Entry_141bc9400* Find_141bc9400(Table_141bc9400* table, Entry_141bc9400* entries, uint32_t hash, const uint32_t* key)
{
    Entry_141bc9400* result = 0;
    if (entries)
    {
        Entry_141bc9400* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool FUN_141bc9400(Table_141bc9400* table, const uint32_t* key, Value_141bc9400* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    Entry_141bc9400* entry = Find_141bc9400(table, table->entries, hash, key);
    bool found = entry != 0;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace f4m_141bc9400

// @f4 0x141bc94c0
namespace f4m_141bc94c0 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_141bc94c0(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_141bc94c0(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace f4m_141bc94c0

// @f4 0x141bc9560
namespace f4m_141bc9560 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a3a0;

class NiGeometry {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiGeometry::GetRTTI() const
{
    return &DAT_145c0a3a0;
}
}   // namespace f4m_141bc9560

// @f4 0x141bc9570
namespace f4m_141bc9570 {
uintptr_t FUN_141bc9570(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace f4m_141bc9570

// @f4 0x141bc9580
namespace f4m_141bc9580 {
struct Inner_141bc9580 {
    char unk00[0x10];
    unsigned short value;  // 10
};

struct Object_141bc9580 {
    char unk000[0x130];
    Inner_141bc9580* inner;  // 130
};

// src: reasoned; the inner 16-bit value. Name unknown.
unsigned short FUN_141bc9580(const Object_141bc9580* object)
{
    return object->inner->value;
}
}   // namespace f4m_141bc9580

// @f4 0x141bc9590
namespace f4m_141bc9590 {
// FUN_141bc9590: returns the address of the part at +0x30 of the object held at +0x130.
// src: reasoned (name unknown)
struct Part_141bc9590 {
    uint64_t unk00;  // 00
};

struct Inner_141bc9590 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    Part_141bc9590 part;  // 30
};

struct Object_141bc9590 {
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
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    Inner_141bc9590* inner;  // 130

    Part_141bc9590* FUN_141bc9590();
};

Part_141bc9590* Object_141bc9590::FUN_141bc9590()
{
    return &inner->part;
}
}   // namespace f4m_141bc9590

// @f4 0x141bc95a0
namespace f4m_141bc95a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_141bc95a0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_141bc95a0

// @f4 0x141bc95b0
namespace f4m_141bc95b0 {
extern "C" uint64_t FUN_141bc95b0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141bc95b0

// @f4 0x141bc95d0
namespace f4m_141bc95d0 {
extern "C" uint64_t FUN_141bc95d0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141bc95d0

// @f4 0x141bc95f0
namespace f4m_141bc95f0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_141bc95f0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141bc95f0

// @f4 0x141bc9600
namespace f4m_141bc9600 {
// FUN_141bc9600: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_141bc9600 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_141bc9600 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_141bc9600(Entry_141bc9600* a_entries);
};

void Table_141bc9600::FUN_141bc9600(Entry_141bc9600* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_141bc9600

// @f4 0x141bc9620
namespace f4m_141bc9620 {
// Does nothing (an empty override or callback).
void FUN_141bc9620()
{
}
}   // namespace f4m_141bc9620

// @f4 0x141bc9630
namespace f4m_141bc9630 {
void *FUN_141bc9630(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x120);
}
}   // namespace f4m_141bc9630

// @f4 0x141bc9640
namespace f4m_141bc9640 {
// Returns its argument unchanged.
void* FUN_141bc9640(void* object)
{
    return object;
}
}   // namespace f4m_141bc9640

// @f4 0x141bc9650
namespace f4m_141bc9650 {
void* FUN_141bc9650(void* value)
{
    return value;
}
}   // namespace f4m_141bc9650

// @f4 0x141bc9660
namespace f4m_141bc9660 {
struct Obj {
    char m_pad_0x0[0x128];
    void* m_value;
};

void* FUN_141bc9660(Obj* self) { return self->m_value; }
}   // namespace f4m_141bc9660

// @f4 0x141bc9670
namespace f4m_141bc9670 {
extern char DAT_143849840;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141bc9670() const;
};

const void* BGSProcedureRangeExecState::FUN_141bc9670() const
{
    return &DAT_143849840;
}
}   // namespace f4m_141bc9670

// @f4 0x141bc9680
namespace f4m_141bc9680 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_141bc9680(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_141bc9680

// @f4 0x141bc9690
namespace f4m_141bc9690 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_141bc9690(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_141bc9690

// @f4 0x141bc96a0
namespace f4m_141bc96a0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141bc96a0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141bc96a0* next;
};

struct Table_FUN_141bc96a0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141bc96a0* entries;
};

void FUN_141bc97e0(Table_FUN_141bc96a0* table, Entry_FUN_141bc96a0* entries, unsigned int hash, Entry_FUN_141bc96a0* source);

void FUN_141bc96a0(Table_FUN_141bc96a0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141bc96a0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141bc96a0* entries = (Entry_FUN_141bc96a0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141bc96a0), 0, false);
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
        Entry_FUN_141bc96a0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_141bc97e0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141bc96a0

// @f4 0x141bc97e0
namespace f4m_141bc97e0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* FUN_141bc94c0(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

bool FUN_141bc97e0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_141bc94c0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_141bc97e0

// @f4 0x141bc9930
namespace f4m_141bc9930 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141bc9930
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_141bc8a60(HashMap_141bc9930* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141bc96a0(HashMap_141bc9930* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141bc9930(HashMap_141bc9930* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_141bc8a60(map, map->entries, hash, key, value, &existed))
    {
        FUN_141bc96a0(map);
    }
}
}   // namespace f4m_141bc9930

// @f4 0x141bc9a10
namespace f4m_141bc9a10 {
extern "C" void* FUN_141b3d6c0(uint32_t size);

struct FUN_141bc9a10_Struct {
    uint32_t unk00;
    uint32_t pad04;
    void* unk08;
    void* unk10;
    uint32_t unk18;
};

extern "C" FUN_141bc9a10_Struct* FUN_141bc9a10(FUN_141bc9a10_Struct* self, uint32_t size)
{
    self->unk00 = size;
    if (size != 0) {
        self->unk08 = FUN_141b3d6c0(size);
    } else {
        self->unk08 = nullptr;
    }
    void* data = self->unk08;
    self->unk18 = 0;
    self->unk10 = data;
    return self;
}
}   // namespace f4m_141bc9a10

// @f4 0x141bc9a60
namespace f4m_141bc9a60 {
class PinnedArrayAllocator;
void FUN_141b3d920(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_141bc9a60();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_141bc9a60()
{
    FUN_141b3d920(allocator);
}
}   // namespace f4m_141bc9a60

// @f4 0x141bc9a70
namespace f4m_141bc9a70 {
void FUN_141b949a0();

void FUN_141bc9a70(void)
{
    FUN_141b949a0();
    return;
}
}   // namespace f4m_141bc9a70

// @f4 0x141bc9a80
namespace f4m_141bc9a80 {
void FUN_141b94a40();

void FUN_141bc9a80(void)
{
    FUN_141b94a40();
    return;
}
}   // namespace f4m_141bc9a80

// @f4 0x141bc9a90
namespace f4m_141bc9a90 {
void FUN_141b94a50();

void FUN_141bc9a90(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141bc9a90

// @f4 0x141bc9aa0
namespace f4m_141bc9aa0 {
char FUN_141b94a60();

bool FUN_141bc9aa0()
{
    return FUN_141b94a60() != 0;
}
}   // namespace f4m_141bc9aa0

// @f4 0x141bc9ac0
namespace f4m_141bc9ac0 {
void FUN_141b94a80();

void FUN_141bc9ac0(void)
{
    FUN_141b94a80();
    return;
}
}   // namespace f4m_141bc9ac0

// @f4 0x141bc9ad0
namespace f4m_141bc9ad0 {
unsigned char FUN_141b94a90();

bool FUN_141bc9ad0()
{
    unsigned char result = FUN_141b94a90();
    return result != 0;
}
}   // namespace f4m_141bc9ad0

// @f4 0x141bc9af0
namespace f4m_141bc9af0 {
void FUN_141bc69c0();

void FUN_141bc9af0(void)
{
    FUN_141bc69c0();
    return;
}
}   // namespace f4m_141bc9af0

// @f4 0x141bc9b00
namespace f4m_141bc9b00 {
void FUN_141bc6a80();

void FUN_141bc9b00(void)
{
    FUN_141bc6a80();
    return;
}
}   // namespace f4m_141bc9b00

// @f4 0x141bc9b10
namespace f4m_141bc9b10 {
void FUN_141bc6b80();

void FUN_141bc9b10(void)
{
    FUN_141bc6b80();
    return;
}
}   // namespace f4m_141bc9b10

// @f4 0x141bc9b20
namespace f4m_141bc9b20 {
void FUN_141bc6c70();

void FUN_141bc9b20(void)
{
    FUN_141bc6c70();
    return;
}
}   // namespace f4m_141bc9b20

// @f4 0x141bc9b30
namespace f4m_141bc9b30 {
void FUN_141bc6d10();

void FUN_141bc9b30(void)
{
    FUN_141bc6d10();
    return;
}
}   // namespace f4m_141bc9b30

// @f4 0x141bc9b40
namespace f4m_141bc9b40 {
void FUN_141bc6df0();

void FUN_141bc9b40(void)
{
    FUN_141bc6df0();
    return;
}
}   // namespace f4m_141bc9b40

// @f4 0x141bc9b50
namespace f4m_141bc9b50 {
struct DispatchObject141bc9b50 { const void* dispatch; };
extern const char DAT_142e189c8[];
void FUN_141bc6e80(DispatchObject141bc9b50* self);

void FUN_141bc9b50(DispatchObject141bc9b50* self)
{
    self->dispatch = DAT_142e189c8;
    FUN_141bc6e80(self);
}
}   // namespace f4m_141bc9b50

// @f4 0x141bc9b70
namespace f4m_141bc9b70 {
void FUN_141bc7070();

void FUN_141bc9b70(void)
{
    FUN_141bc7070();
    return;
}
}   // namespace f4m_141bc9b70

// @f4 0x141bc9b80
namespace f4m_141bc9b80 {
class Inner_141bc9b80 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual unsigned short Slot46();
};

struct Object_141bc9b80 {
    char unk000[0x130];
    Inner_141bc9b80* inner;  // 130
};

// src: reasoned; the inner object slot 46 value, widened. Name unknown.
unsigned int FUN_141bc9b80(const Object_141bc9b80* object)
{
    return object->inner->Slot46();
}
}   // namespace f4m_141bc9b80

// @f4 0x141bc9bb0
namespace f4m_141bc9bb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e189c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141bc9bb0();
};
// Base class constructor.
void FUN_141bc8730(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141bc9bb0()
{
    FUN_141bc8730(this);
    vftable = DAT_142e189c8;
    return this;
}
}   // namespace f4m_141bc9bb0

// @f4 0x141bc9be0
namespace f4m_141bc9be0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e189c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141bc9be0();
};
// Base class constructor.
void FUN_141bc8690(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141bc9be0()
{
    FUN_141bc8690(this);
    vftable = DAT_142e189c8;
    return this;
}
}   // namespace f4m_141bc9be0

// @f4 0x141bc9c10
namespace f4m_141bc9c10 {
extern const void* const DAT_142e189c8[];
void FUN_141bc6e80(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiTriBasedGeom; REASONED; destroys the object and conditionally releases its storage.
void* DeleteNiTriBasedGeom(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e189c8;
    FUN_141bc6e80(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141bc9c10

// @f4 0x141bc9c90
namespace f4m_141bc9c90 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a3d0;

class NiTriBasedGeom {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriBasedGeom::GetRTTI() const
{
    return &DAT_145c0a3d0;
}
}   // namespace f4m_141bc9c90

// @f4 0x141bc9ca0
namespace f4m_141bc9ca0 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The base part of the object; its constructor is the shared one.  src: reasoned name
struct ObjectBase141bc9be0 {
    void** vtable;
    char unknown008[0x148];
};

void FUN_141bc9be0(ObjectBase141bc9be0* base) throw();

// src: RTTI NiTriShape
extern void* DAT_142e18c08[];

// src: RTTI NiTriShape
struct NiTriShape : ObjectBase141bc9be0 {
    NiTriShape()
    {
        FUN_141bc9be0(this);
        vtable = DAT_142e18c08;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~ContextScope() { DAT_146a8c9c0 = saved; }
};

// src: reasoned name
struct ObjectStream;
void FUN_141bc9af0(ObjectStream* stream, NiTriShape* object, void* arg) throw();

// Creates a NiTriShape with the thread context set to 0x3b and loads it from the stream.
NiTriShape* FUN_141bc9ca0(ObjectStream* stream, void* arg)
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiTriShape), 0x10, true);
    NiTriShape* object = memory ? new (memory) NiTriShape() : nullptr;
    FUN_141bc9af0(stream, object, arg);
    return object;
}
}   // namespace f4m_141bc9ca0

// @f4 0x141bc9d70
namespace f4m_141bc9d70 {
void FUN_141bc9af0();

void FUN_141bc9d70(void)
{
    FUN_141bc9af0();
    return;
}
}   // namespace f4m_141bc9d70

// @f4 0x141bc9d80
namespace f4m_141bc9d80 {
void FUN_141bc9b00();

void FUN_141bc9d80(void)
{
    FUN_141bc9b00();
    return;
}
}   // namespace f4m_141bc9d80

// @f4 0x141bc9d90
namespace f4m_141bc9d90 {
void FUN_141bc9b10();

void FUN_141bc9d90(void)
{
    FUN_141bc9b10();
    return;
}
}   // namespace f4m_141bc9d90

// @f4 0x141bc9da0
namespace f4m_141bc9da0 {
void FUN_141bc9b20();

void FUN_141bc9da0(void)
{
    FUN_141bc9b20();
    return;
}
}   // namespace f4m_141bc9da0

// @f4 0x141bc9db0
namespace f4m_141bc9db0 {
void FUN_141bc9b30();

void FUN_141bc9db0(void)
{
    FUN_141bc9b30();
    return;
}
}   // namespace f4m_141bc9db0

// @f4 0x141bc9dc0
namespace f4m_141bc9dc0 {
void FUN_141bc9b40();

void FUN_141bc9dc0(void)
{
    FUN_141bc9b40();
    return;
}
}   // namespace f4m_141bc9dc0

// @f4 0x141bc9dd0
namespace f4m_141bc9dd0 {
struct NiTriShape {
    void* vtable;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142e18c08[];
extern __declspec(thread) int DAT_146a8c9c0;
void FUN_141bc9be0(void*) throw();
void FUN_141b0f450(void*, void*) throw();
void* FUN_141b0efd0(void*, size_t, uint32_t, bool) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

void* FUN_141bc9dd0()
{
    ContextGuard guard(0x3b);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    NiTriShape* obj = (NiTriShape*)FUN_141b0efd0(DAT_1438cc980, 0x150, 0x10, true);
    if (obj)
    {
        FUN_141bc9be0(obj);
        ((void**)obj)[0] = (void*)DAT_142e18c08;
        return obj;
    }
    return obj;
}
}   // namespace f4m_141bc9dd0

// @f4 0x141bc9e80
namespace f4m_141bc9e80 {
struct Ptr {
    void* p;
};

extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern int8_t DAT_142e18c08[];

void FUN_141b0f450(void*, void*) throw();
void* FUN_141bd5f40(void*, uint16_t, Ptr, Ptr, Ptr, Ptr, uint32_t, int32_t, void*);
void FUN_141bc9bb0(void*, void*) throw();

void* FUN_141bc9e80(void* self, uint16_t usVertices, Ptr pkVertex, Ptr pkNormal, Ptr pkColor, Ptr pkTexture, uint32_t eNBTMethod, uint16_t usTriangles, void* pusTriList)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* data = DAT_1438cc980.Allocate(0x90, 0, false);
    if (0 != data)
    {
        data = FUN_141bd5f40(data, usVertices, pkVertex, pkNormal, pkColor, pkTexture, eNBTMethod, usTriangles, pusTriList);
    }
    auto t1 = (void**)self;
    FUN_141bc9bb0(self, data);
    (t1)[0] = DAT_142e18c08;
    return self;
}
}   // namespace f4m_141bc9e80
