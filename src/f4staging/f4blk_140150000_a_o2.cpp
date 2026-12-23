// src/f4staging/f4blk_140150000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x14015a080
namespace f4m_14015a080 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14015a810(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140159f10(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14015a080(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140159f10(table, table->entries, keyHash, key, value, extra)) {
        FUN_14015a810(table);
    }
}
}   // namespace f4m_14015a080

// @f4 0x14015a1c0
namespace f4m_14015a1c0 {
struct RefPtr_14015a1c0 {
    void* pointee;
};

void FUN_141b42770(RefPtr_14015a1c0* self, const RefPtr_14015a1c0* rhs);

struct RefCountedHolder_14015a1c0 {
    int64_t unk00;
    RefPtr_14015a1c0 unk08;
};

RefCountedHolder_14015a1c0* FUN_14015a1c0(RefCountedHolder_14015a1c0* self, const RefCountedHolder_14015a1c0* rhs, const RefPtr_14015a1c0* extra)
{
    self->unk00 = rhs->unk00;
    FUN_141b42770(&self->unk08, extra);
    return self;
}
}   // namespace f4m_14015a1c0

// @f4 0x14015a1f0
namespace f4m_14015a1f0 {
extern "C" void FUN_141b42770(void* self, void* src);

struct Result_14015a1f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Result_14015a1f0* FUN_14015a1f0(Result_14015a1f0* self, uint64_t value, uint64_t* src, void* arg)
{
    self->unk00 = *src;
    FUN_141b42770(reinterpret_cast<uint8_t*>(self) + 8, arg);
    self->unk10 = value;
    return self;
}
}   // namespace f4m_14015a1f0

// @f4 0x14015a260
namespace f4m_14015a260 {
void FUN_141b42770(void* apThis);

void* FUN_14015a260(void* apThis)
{
	FUN_141b42770(apThis);
	return apThis;
}
}   // namespace f4m_14015a260

// @f4 0x14015a2c0
namespace f4m_14015a2c0 {
struct MemoryManager;
struct StringEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

inline void ReleaseStorage(void* storage)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, storage, false);
}

struct WideFixedString
{
    StringEntry* entry;
};

struct Bucket
{
    uint64_t key;
    WideFixedString value;
    Bucket* next;
};

void FUN_14015a7b0(Bucket* bucket, WideFixedString* value);
void FUN_141b427e0(WideFixedString* value);

struct WideStringTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Bucket* endOfChain;
    void* allocator;
    Bucket* buckets;

    void FUN_14015a2c0();
};

void WideStringTable::FUN_14015a2c0()
{
    Bucket* bucket = buckets;
    if (bucket)
    {
        for (uint32_t remaining = capacity; remaining; )
        {
            --remaining;
            if (bucket->next)
            {
                FUN_14015a7b0(bucket, &bucket->value);
                bucket->next = 0;
                FUN_141b427e0(&bucket->value);
            }
            ++bucket;
        }
        ReleaseStorage(buckets);
        capacity = 0;
        freeCount = 0;
        buckets = 0;
        nextFree = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        nextFree = 0;
    }
}
}   // namespace f4m_14015a2c0

// @f4 0x14015a420
namespace f4m_14015a420 {
struct MemoryManager;
struct FixedString
{
    const char* text;
};

struct NamedBinding
{
    void* dispatch;
    FixedString name;
    void* target;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b427e0(FixedString* name);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

NamedBinding* FUN_14015a420(NamedBinding* binding, uint32_t flags)
{
    binding->target = 0;
    FUN_141b427e0(&binding->name);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, binding, false);
    }
    return binding;
}
}   // namespace f4m_14015a420

// @f4 0x14015a490
namespace f4m_14015a490 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESForm*, BGSLocalizedString>: one slot of the hash table.
struct TESFormBGSLocalizedStringEntry {
    void* key;
    void* value;
    TESFormBGSLocalizedStringEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm*, BGSLocalizedString>>
struct TESFormBGSLocalizedStringEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14015a490(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESFormBGSLocalizedStringEntryAllocator::FUN_14015a490(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(TESFormBGSLocalizedStringEntry), 0, false);
}
}   // namespace f4m_14015a490

// @f4 0x14015a510
namespace f4m_14015a510 {
extern "C" void FUN_141b42770(void* self, void* src);

extern "C" void FUN_14015a510(void* self, void* a2, void** a3, void* a4)
{
    if (self == nullptr)
        return;
    uint64_t* p = reinterpret_cast<uint64_t*>(self);
    p[0] = *reinterpret_cast<uint64_t*>(a3);
    FUN_141b42770(reinterpret_cast<uint8_t*>(self) + 8, a4);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = a2;
}
}   // namespace f4m_14015a510

// @f4 0x14015a550
namespace f4m_14015a550 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_14015a550(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14015a550

// @f4 0x14015a5c0
namespace f4m_14015a5c0 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_14015a5c0(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_14015a5c0

// @f4 0x14015a620
namespace f4m_14015a620 {
// Looks a 64-bit key up in a scatter table; when it is there, assigns its value to the given one. Returns whether
// it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// A value assigned through a call (a string-like handle); a private stand-in.
class TableValue
{
public:
    void FUN_141b42850(const TableValue& other);  // assigns another value

    void* handle;
};

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        TableValue value;
        Entry* next;
    };

    bool FUN_14015a620(const uint64_t& key, TableValue& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::FUN_14015a620(const uint64_t& key, TableValue& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value.FUN_141b42850(result->value);
    return found;
}
}   // namespace f4m_14015a620

// @f4 0x14015a6c0
namespace f4m_14015a6c0 {
// BSTScatterTableEntry<TESForm*, BGSLocalizedString>: one slot of the hash table.
struct TESFormBGSLocalizedStringEntry {
    void* key;
    void* value;
    TESFormBGSLocalizedStringEntry* next;
};

// BSTScatterTableKernel for keys TESForm* and values BGSLocalizedString: the counts of a hash table.
struct TESFormBGSLocalizedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESFormBGSLocalizedStringEntry* FUN_14015a6c0(TESFormBGSLocalizedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESFormBGSLocalizedStringEntry* TESFormBGSLocalizedStringEntryKernel::FUN_14015a6c0(TESFormBGSLocalizedStringEntry* entries)
{
    TESFormBGSLocalizedStringEntry* entry = nullptr;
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
}   // namespace f4m_14015a6c0

// @f4 0x14015a720
namespace f4m_14015a720 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_14015a720(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14015a720

// @f4 0x14015a7b0
namespace f4m_14015a7b0 {
void FUN_14015a7b0()
{
}
}   // namespace f4m_14015a7b0

// @f4 0x14015a7c0
namespace f4m_14015a7c0 {
// Returns the object itself.
void* FUN_14015a7c0(void* self) { return self; }
}   // namespace f4m_14015a7c0

// @f4 0x14015a7d0
namespace f4m_14015a7d0 {
// Returns the object itself.
void* FUN_14015a7d0(void* self) { return self; }
}   // namespace f4m_14015a7d0

// @f4 0x14015a7e0
namespace f4m_14015a7e0 {
extern uint32_t DAT_1436d78b8;

// Returns the address of a static data block (first word 0xDEADBEEF).
uint32_t* FUN_14015a7e0()
{
    return &DAT_1436d78b8;
}
}   // namespace f4m_14015a7e0

// @f4 0x14015a7f0
namespace f4m_14015a7f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14015a7f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14015a7f0

// @f4 0x14015a800
namespace f4m_14015a800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14015a800(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14015a800

// @f4 0x14015a810
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14015a810 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_14015a9f0(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_14015a810(unsigned char* table)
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
                FUN_14015a9f0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14015a810
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14015a920
namespace f4m_14015a920 {
struct UnkTable_14015a920
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14015a920
{
    uint64_t unk00;
    UnkTable_14015a920 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140159cc0(UnkTable_14015a920* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14015a920(UnkOwner_14015a920* owner, uint64_t* key)
{
    UnkTable_14015a920* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140159cc0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14015a920

// @f4 0x14015a970
namespace f4m_14015a970 {
uintptr_t FUN_140159cc0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14015a970(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140159cc0(self, a, b, c, scratch);
}
}   // namespace f4m_14015a970

// @f4 0x14015a990
namespace f4m_14015a990 {
struct StringEntry;
struct InternedString;
struct StringErasePolicy {};

struct StringTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    StringEntry* chainEnd;
    void* allocator;
    StringEntry* entries;

    bool FUN_14015a990(InternedString* const& key);
};

void FUN_141b10830(uint32_t* hash, uintptr_t key, uint32_t seed);
bool FUN_140159cc0(StringTable* table, StringEntry* entries, uint32_t hash,
                   InternedString* const& key, StringErasePolicy* policy);

bool StringTable::FUN_14015a990(InternedString* const& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, reinterpret_cast<uintptr_t>(key), 0);
    StringErasePolicy policy;
    return FUN_140159cc0(this, entries, hash, key, &policy);
}
}   // namespace f4m_14015a990

// @f4 0x14015a9f0
namespace f4m_14015a9f0 {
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

extern HashEntry* FUN_14015a6c0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14015a9f0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14015a6c0(table, entries);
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
}   // namespace f4m_14015a9f0

// @f4 0x14015ab40
namespace f4m_14015ab40 {
struct HashMap_14015ab40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140159f10(HashMap_14015ab40* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14015a810(HashMap_14015ab40* map);

void FUN_14015ab40(HashMap_14015ab40* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140159f10(map, map->entries, keyHash, key, value, &result))
        FUN_14015a810(map);
}
}   // namespace f4m_14015ab40

// @f4 0x14015ac40
namespace f4m_14015ac40 {
struct Object_14015ac40
{
    void FUN_14015ac40();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0x64.
void Object_14015ac40::FUN_14015ac40()
{
    value = 0x64;
}
}   // namespace f4m_14015ac40

// @f4 0x14015ac50
namespace f4m_14015ac50 {
// Does nothing (an empty override or callback).
void FUN_14015ac50()
{
}
}   // namespace f4m_14015ac50

// @f4 0x14015ac60
namespace f4m_14015ac60 {
// Copies the health of another health component.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class TESForm;

// src: CommonLibF4 FormComponents.h (BaseFormComponent slots 00-06)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent() = 0;                                    // 02
    virtual void ClearDataComponent() = 0;                                         // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (TESHealthForm), health after CommonLibF4 FormComponents.h
class TESHealthForm : public BaseFormComponent
{
public:
    void InitializeDataComponent();
    void ClearDataComponent();
    void CopyComponent(BaseFormComponent* copy);   // src: CommonLibF4 FormComponents.h (BaseFormComponent slot 06; vtable from the f4decomp symbol map)

    uint32_t health;   // 08
};

void TESHealthForm::CopyComponent(BaseFormComponent* copy)
{
    TESHealthForm* other = dynamic_cast<TESHealthForm*>(copy);
    if (other)
        health = other->health;
}
}   // namespace f4m_14015ac60

// @f4 0x14015acb0
namespace f4m_14015acb0 {
// src: RTTI
class TESForm {
public:
    virtual ~TESForm();

    uint8_t unk08[0x12];
    uint8_t formType;  // +0x1a

    uint32_t GetFormType() const { return formType; }
};

// src: RTTI
class TESHealthForm {
public:
    virtual ~TESHealthForm();

    uint32_t health;  // +0x08
};

// src: RTTI
class TESObjectARMO : public TESForm {
public:
    uint8_t unk020[0x29c - 0x20];
    uint32_t health;  // +0x29c
};

// src: RTTI
class TESAmmo : public TESForm {
public:
    uint8_t unk020[0x168 - 0x20];
    uint32_t health;  // +0x168
};

// src: RTTI
class TBO_InstanceData {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual uint32_t GetHealth();
};

uint32_t FUN_14015acb0(TESForm* form, TBO_InstanceData* instance) {
    uint32_t health = instance ? instance->GetHealth() : 0;
    if (!health && form) {
        switch (form->GetFormType()) {
        case 0x1d:  // ARMO
            health = static_cast<TESObjectARMO*>(form)->health;
            break;
        case 0x2c:  // AMMO
            health = static_cast<TESAmmo*>(form)->health;
            break;
        default: {
            TESHealthForm* healthForm = dynamic_cast<TESHealthForm*>(form);
            if (healthForm)
                health = healthForm->health;
        }
        }
    }
    return health;
}
}   // namespace f4m_14015acb0

// @f4 0x14015ad70
namespace f4m_14015ad70 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14015ad70(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14015ad70

// @f4 0x14015ae00
namespace f4m_14015ae00 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_14015ae00(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14015ae00

// @f4 0x14015ae20
namespace f4m_14015ae20 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14015ae20(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14015ae20

// @f4 0x14015ae50
namespace f4m_14015ae50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bf38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14015ae50(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bf38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14015ae50

// @f4 0x14015aed0
namespace f4m_14015aed0 {
extern char DAT_142c59b68;

struct VtableObject {
    void* vtable;
};

void FUN_140169080(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14015aed0(VtableObject* object)
{
    FUN_140169080(object);
    object->vtable = &DAT_142c59b68;
    return object;
}
}   // namespace f4m_14015aed0

// @f4 0x14015af00
namespace f4m_14015af00 {
class TESIcon;

// src: TESIcon vtable slot 9 and its default texture directory literal.
const char* GetIconDefaultPath(const TESIcon*)
{
    return "Textures";
}
}   // namespace f4m_14015af00

// @f4 0x14015af10
namespace f4m_14015af10 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1401690c0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14015af10(void* object, uint32_t flags)
{
    FUN_1401690c0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14015af10

// @f4 0x14015af70
namespace f4m_14015af70 {
extern void* DAT_142c59bc8[];

void** FUN_14015af70(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142c59bc8;
	return apThis;
}
}   // namespace f4m_14015af70

// @f4 0x14015af90
namespace f4m_14015af90 {
void FUN_14015af90(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_14015af90

// @f4 0x14015afa0
namespace f4m_14015afa0 {
// Does nothing (an empty override or callback).
void FUN_14015afa0()
{
}
}   // namespace f4m_14015afa0

// @f4 0x14015afb0
namespace f4m_14015afb0 {
struct File_14015afb0;

struct Form_14015afb0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unkA0() = 0;
    virtual void unkA8() = 0;
    virtual void unkB0() = 0;
    virtual void unkB8() = 0;
    virtual void unkC0() = 0;
    virtual void unkC8() = 0;
    virtual void unkD0() = 0;
    virtual void unkD8() = 0;
    virtual void unkE0() = 0;
    virtual void unkE8() = 0;
    virtual void unkF0() = 0;
    virtual void unkF8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1A0() = 0;
    virtual void unk1A8() = 0;
    virtual void unk1B0() = 0;
    virtual void unk1B8() = 0;
    virtual void unk1C0() = 0;
    virtual void unk1C8() = 0;
};

struct Object_14015afb0 {
    uint64_t unk00;    
    uint64_t formRef;  
};

extern "C" uint8_t DAT_1436cb140;
extern "C" uint8_t DAT_1436cfb18;

File_14015afb0* FUN_140153690(Form_14015afb0* form, int index);
void FUN_1401549f0(uint32_t& formId, File_14015afb0* file);
void* FUN_140152c90(uint32_t formId);

void FUN_14015afb0(Object_14015afb0* obj, Form_14015afb0* form)
{
    if (obj->formRef != 0)
    {
        uint32_t formId = (uint32_t)obj->formRef;
        if (form != 0)
        {
            FUN_1401549f0(formId, FUN_140153690(form, -1));
        }
        void* cast = __RTDynamicCast(FUN_140152c90(formId), 0, &DAT_1436cb140, &DAT_1436cfb18, 0);
        obj->formRef = (uint64_t)cast;
        if (cast == 0 && form != 0)
            form->unk1C8();
    }
}
}   // namespace f4m_14015afb0
