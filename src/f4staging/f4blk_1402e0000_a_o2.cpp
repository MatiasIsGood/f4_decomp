// src/f4staging/f4blk_1402e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>

// @f4 0x1402ea020
namespace f4m_1402ea020 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402e7720(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402ea020(void* object, uint32_t flags)
{
    FUN_1402e7720(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402ea020

// @f4 0x1402ea080
namespace f4m_1402ea080 {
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

// BSTScatterTableEntry<BGSConstructibleObject*, BGSArtObject*>: one slot of the hash table.
struct BGSConstructibleObjectBGSArtObjectEntry {
    void* key;
    void* value;
    BGSConstructibleObjectBGSArtObjectEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject*, BGSArtObject*>>
struct BGSConstructibleObjectBGSArtObjectEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1402ea080(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSConstructibleObjectBGSArtObjectEntryAllocator::FUN_1402ea080(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BGSConstructibleObjectBGSArtObjectEntry), 0, false);
}
}   // namespace f4m_1402ea080

// @f4 0x1402ea0e0
namespace f4m_1402ea0e0 {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(unsigned char* manager, int* counter);
void FUN_141b0f2e0(unsigned char* manager, void* link, void* context);

void FUN_1402ea0e0(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace f4m_1402ea0e0

// @f4 0x1402ea160
namespace f4m_1402ea160 {
class MemoryManager;
class BGSConstructibleObject;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSConstructibleObject* FUN_1402e7690(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSConstructibleObject, static_cast<ENUM_FORM_ID>(143)> {
public:
    virtual BGSConstructibleObject* FUN_1402ea160();
};

// src: RTTI identifies the form factory specialization.
BGSConstructibleObject* ConcreteFormFactory<BGSConstructibleObject, static_cast<ENUM_FORM_ID>(143)>::FUN_1402ea160()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x88;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1402e7690(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402ea160

// @f4 0x1402ea1b0
namespace f4m_1402ea1b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402ea1b0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402ea1b0

// @f4 0x1402ea220
namespace f4m_1402ea220 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1402ea220(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1402ea220(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace f4m_1402ea220

// @f4 0x1402ea280
namespace f4m_1402ea280 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1402ea280
{
    uint64_t key;
    uint64_t value;
    HashEntry_1402ea280* next;
};

struct HashMap_1402ea280
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1402ea280* sentinel;
    uint64_t unk18;
    HashEntry_1402ea280* entries;
};

bool FUN_1402ea280(HashMap_1402ea280* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1402ea280* found = nullptr;
    if (map->entries) {
        HashEntry_1402ea280* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_1402ea280

// @f4 0x1402ea320
namespace f4m_1402ea320 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSConstructibleObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSConstructibleObjectFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8f);
}
}   // namespace f4m_1402ea320

// @f4 0x1402ea330
namespace f4m_1402ea330 {
struct Object_1402ea330
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_1402ea330(const Object_1402ea330* object)
{
    return object->value;
}
}   // namespace f4m_1402ea330

// @f4 0x1402ea340
namespace f4m_1402ea340 {
// BSTScatterTableEntry<BGSConstructibleObject*, BGSArtObject*>: one slot of the hash table.
struct BGSConstructibleObjectBGSArtObjectEntry {
    void* key;
    void* value;
    BGSConstructibleObjectBGSArtObjectEntry* next;
};

// BSTScatterTableKernel for keys BGSConstructibleObject* and values BGSArtObject*: the counts of a hash table.
struct BGSConstructibleObjectBGSArtObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSConstructibleObjectBGSArtObjectEntry* FUN_1402ea340(BGSConstructibleObjectBGSArtObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSConstructibleObjectBGSArtObjectEntry* BGSConstructibleObjectBGSArtObjectEntryKernel::FUN_1402ea340(BGSConstructibleObjectBGSArtObjectEntry* entries)
{
    BGSConstructibleObjectBGSArtObjectEntry* entry = nullptr;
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
}   // namespace f4m_1402ea340

// @f4 0x1402ea3a0
namespace f4m_1402ea3a0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSConstructibleObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSConstructibleObjectFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_1402ea3a0

// @f4 0x1402ea3b0
namespace f4m_1402ea3b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402ea3b0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402ea3b0

// @f4 0x1402ea3c0
namespace f4m_1402ea3c0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSConstructibleObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSConstructibleObjectFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x3f);
}
}   // namespace f4m_1402ea3c0

// @f4 0x1402ea3d0
namespace f4m_1402ea3d0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1402ea3d0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1402ea3d0

// @f4 0x1402ea470
namespace f4m_1402ea470 {
// FUN_1402ea470: resolves a keyword form ID read from a file (adjusted for the file) and stores
// the keyword's type-9 index in this record. The raw ID doubles as the keyword pointer until it is
// resolved (the original keeps both in one form-or-ID slot).

class BGSKeyword : public TESForm
{
};

class TESFile;

void* FUN_140153690(TESFile* a_file, int a_index);
void FUN_1401549f0(uint32_t* a_formID, void* a_fileInfo);
TESForm* FUN_140152c90(uint32_t a_formID);
uint16_t FUN_140568ff0(BGSKeyword* a_keyword, uint32_t a_type);

struct KeywordIndexRecord
{
    void FUN_1402ea470(uint32_t a_formID, TESFile* a_file);

    uint16_t index;
};

void KeywordIndexRecord::FUN_1402ea470(uint32_t a_formID, TESFile* a_file)
{
    BGSKeyword* keyword = reinterpret_cast<BGSKeyword*>(static_cast<uint64_t>(a_formID));
    uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uint64_t>(keyword));
    if (formID && a_file) {
        FUN_1401549f0(&formID, FUN_140153690(a_file, -1));
        keyword = dynamic_cast<BGSKeyword*>(FUN_140152c90(formID));
    }
    if (keyword) {
        index = FUN_140568ff0(keyword, 9);
    }
}
}   // namespace f4m_1402ea470

// @f4 0x1402ea690
namespace f4m_1402ea690 {
void FUN_1402ea690()
{
}
}   // namespace f4m_1402ea690

// @f4 0x1402ea6a0
namespace f4m_1402ea6a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402ea6a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402ea6a0

// @f4 0x1402ea6b0
namespace f4m_1402ea6b0 {
struct Obj {
    char m_pad_0x0[0x1c];
    int m_value;
};

bool FUN_1402ea6b0(Obj* self) { return self->m_value == 0; }
}   // namespace f4m_1402ea6b0

// @f4 0x1402ea6c0
namespace f4m_1402ea6c0 {
// Returns the pointer it is given, unchanged.
void* FUN_1402ea6c0(void* object)
{
    return object;
}
}   // namespace f4m_1402ea6c0

// @f4 0x1402ea6d0
namespace f4m_1402ea6d0 {
// Returns the pointer it is given, unchanged.
void* FUN_1402ea6d0(void* object)
{
    return object;
}
}   // namespace f4m_1402ea6d0

// @f4 0x1402ea6e0
namespace f4m_1402ea6e0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402ea6e0 {
    uint8_t unknown0[28];
    int value;
};

// Reads the value through argument 1.
int FUN_1402ea6e0(Owner_1402ea6e0* p) { return p->value; }
}   // namespace f4m_1402ea6e0

// @f4 0x1402ea6f0
namespace f4m_1402ea6f0 {
// src: reasoned name

extern unsigned char DAT_1436e1850[];

void* FUN_1402ea6f0()
{
    return DAT_1436e1850;
}
}   // namespace f4m_1402ea6f0

// @f4 0x1402ea700
namespace f4m_1402ea700 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402ea700(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402ea700

// @f4 0x1402ea710
namespace f4m_1402ea710 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402ea710(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402ea710

// @f4 0x1402ea720
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402ea720 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1402ea920(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1402ea720(unsigned char* table)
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
                FUN_1402ea920(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402ea720
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402ea830
namespace f4m_1402ea830 {
struct StringTableEntry;

struct StringTable
{
    uint32_t storageFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    StringTableEntry* chainEnd;
    void* allocator;
    StringTableEntry* entries;
};

struct StringRegistry
{
    void* owner;
    StringTable table;
};

void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);
bool FUN_1402e8f70(StringTable* table, StringTableEntry* entries, uint32_t hash,
                  const char* const* key, bool* removed);

bool FUN_1402ea830(StringRegistry* registry, const char* const* key)
{
    StringTable* table = &registry->table;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    bool removed;
    return FUN_1402e8f70(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_1402ea830

// @f4 0x1402ea880
namespace f4m_1402ea880 {
uintptr_t FUN_1402e8f70(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1402ea880(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1402e8f70(self, a, b, c, scratch);
}
}   // namespace f4m_1402ea880

// @f4 0x1402ea8a0
namespace f4m_1402ea8a0 {
// Helpers from the engine, bound by their addresses.
void FUN_141b10830(uint64_t* out, uint64_t value, uint32_t seed);
bool FUN_1402e8f70(void* self, void* buckets, uint32_t hash, const uint64_t* key, void* out);

// Layout of the map-like object: the bucket array lives at offset 0x20.
struct MapLike {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* buckets;
};

// Removes the entry for a key and reports whether it was present.
bool FUN_1402ea8a0(MapLike* self, const uint64_t* key) {
    uint32_t removed;
    uint64_t hash;
    FUN_141b10830(&hash, *key, 0);
    return FUN_1402e8f70(self, self->buckets, (uint32_t)hash, key, &removed);
}
}   // namespace f4m_1402ea8a0

// @f4 0x1402ea920
namespace f4m_1402ea920 {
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

extern HashEntry* FUN_1402ea340(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1402ea920(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1402ea340(table, entries);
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
}   // namespace f4m_1402ea920

// @f4 0x1402eaa70
namespace f4m_1402eaa70 {
struct HashMap_1402eaa70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1402e9610(HashMap_1402eaa70* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1402ea720(HashMap_1402eaa70* map);

void FUN_1402eaa70(HashMap_1402eaa70* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402e9610(map, map->entries, keyHash, key, value, &result))
        FUN_1402ea720(map);
}
}   // namespace f4m_1402eaa70

// @f4 0x1402eaba0
namespace f4m_1402eaba0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402eaba0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402eaba0

// @f4 0x1402eabf0
namespace f4m_1402eabf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402eabf0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402eabf0

// @f4 0x1402eac40
namespace f4m_1402eac40 {
extern uint8_t DAT_1438cc980[];
extern int32_t DAT_1438cce00;
void FUN_141b0f450( void* mem, int32_t* initFlag );
void FUN_141b0f2e0( void* mem, void* ptr, uint32_t align );
void* FUN_141b0efd0( void* mem, size_t size, uint32_t align, bool zeroed );

struct StringHolder  // src: reasoned
{
	uint64_t unk00[9];
	char* text;

	void FUN_1402eac40( const char* str );  // src: reasoned
};

void StringHolder::FUN_1402eac40( const char* str )
{
	char* prev = text;
	if ( prev )
	{
		if ( DAT_1438cce00 != 2 )
		{
			FUN_141b0f450( DAT_1438cc980, &DAT_1438cce00 );
		}
		FUN_141b0f2e0( DAT_1438cc980, prev, 0 );
	}
	text = nullptr;
	if ( str )
	{
		size_t size = strlen( str ) + 1;
		if ( DAT_1438cce00 != 2 )
		{
			FUN_141b0f450( DAT_1438cc980, &DAT_1438cce00 );
		}
		char* copy = static_cast<char*>( FUN_141b0efd0( DAT_1438cc980, size, 0, false ) );
		text = copy;
		strcpy_s( copy, size, str );
	}
}
}   // namespace f4m_1402eac40

// @f4 0x1402ead10
namespace f4m_1402ead10 {
extern "C" void FUN_1402eac40(void* self, void* ptr);

extern "C" void FUN_1402ead10(void* self, void* other)
{
    if (other == nullptr) {
        return;
    }
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* src = reinterpret_cast<uint8_t*>(other);
    dst[0x51] = src[0x51];
    FUN_1402eac40(self, *reinterpret_cast<void**>(src + 0x48));
    dst[0x52] = src[0x52];
}
}   // namespace f4m_1402ead10

// @f4 0x1402ead50
namespace f4m_1402ead50 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	volatile unsigned char u1a;
	char pad1b[0x5];
	void** pVtable20;
	volatile unsigned __int64 u28;
	volatile unsigned __int64 u30;
};
extern void* DAT_142c6fda8[];
void FUN_140151e30(Object* apThis);
extern void* DAT_142c70008[];

Object* FUN_1402ead50(Object* apThis)
{
	FUN_140151e30(apThis);
	apThis->pVtable = DAT_142c6fda8;
	apThis->pVtable20 = DAT_142c70008;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u1a = 0x5b;
	return apThis;
}
}   // namespace f4m_1402ead50

// @f4 0x1402ead90
namespace f4m_1402ead90 {
extern "C" void* DAT_142c6fda8;
extern "C" void* DAT_142c70008;
extern "C" void* DAT_142c4bf38;
extern "C" void FUN_1402eb2b0(void* self);
extern "C" void FUN_1402ebf10(void* self);
extern "C" void FUN_140152030(void* self);

extern "C" void FUN_1402ead90(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142c6fda8;
    *reinterpret_cast<void**>(p + 0x20) = &DAT_142c70008;
    FUN_1402eb2b0(p);
    FUN_1402ebf10(p + 0x28);
    *reinterpret_cast<void**>(p + 0x20) = &DAT_142c4bf38;
    FUN_140152030(p);
}
}   // namespace f4m_1402ead90

// @f4 0x1402eade0
namespace f4m_1402eade0 {
// Does nothing (an empty override or callback).
void FUN_1402eade0()
{
}
}   // namespace f4m_1402eade0
