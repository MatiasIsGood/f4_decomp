// src/f4staging/f4blk_141ae0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSimpleList.h"

// @f4 0x141ae4090
namespace f4m_141ae4090 {
struct ResourceKey;
struct ResourceValue;

struct ResourceEntry
{
    ResourceKey* key;
    ResourceValue* value;
    ResourceEntry* next;
};

void FUN_141b10830(uint32_t* hash, ResourceKey* key, uint32_t seed);

struct ResourceTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ResourceEntry* sentinel;
    ResourceEntry inlineEntries[8];
    ResourceEntry* entries;

    bool Find(const ResourceKey* const& key, uint32_t hash, ResourceValue*& value) const;
};

inline bool ResourceTable::Find(const ResourceKey* const& key, uint32_t hash, ResourceValue*& value) const
{
    ResourceEntry* found = 0;
    if (entries)
    {
        size_t index = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
        ResourceEntry* entry = entries + index;
        if (entry && entry->next)
        {
            const ResourceKey* expected = key;
            do
            {
                if (entry->key == expected)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool matched = found != 0;
    if (matched)
        value = found->value;
    return matched;
}

bool FUN_141ae4090(ResourceTable* table, ResourceKey* const& key, ResourceValue*& value)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return table->Find(key, hash, value);
}
}   // namespace f4m_141ae4090

// @f4 0x141ae4130
namespace f4m_141ae4130 {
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
    uint64_t field_18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern void FUN_141adf560(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool FUN_141ae4130(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        FUN_141adf560(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_141ae4130

// @f4 0x141ae4260
namespace f4m_141ae4260 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_141ae4260(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_141ae4260

// @f4 0x141ae4270
namespace f4m_141ae4270 {
struct Source_141ae4270 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual uint16_t Get(uint32_t id);
};
struct Interp_141ae4270 {
    char pad0[8];
    Source_141ae4270* from;
    Source_141ae4270* to;
    float elapsed;
    float duration;

    int64_t FUN_141ae4270();
};

int64_t Interp_141ae4270::FUN_141ae4270() {
    float b = 0.0f;
    float a = from ? (float)from->Get(6) : 0.0f;
    if (to)
        b = (float)to->Get(6);
    return (int64_t)(elapsed / duration * (b - a) + a);
}
}   // namespace f4m_141ae4270

// @f4 0x141ae4310
namespace f4m_141ae4310 {
struct Object_141ae4310
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint64_t unk28;                   
    uint64_t unk30;                   
    uint64_t unk38;                   
    uint64_t unk40;                   
    uint64_t unk48;                   
    uint64_t unk50;                   
    uint64_t unk58;                   
    uint64_t unk60;                   
};

struct Object2_141ae4310
{
    void* unk00;                      
};

extern Object2_141ae4310 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83[];
extern uint64_t DAT_142b57d10;
extern char DAT_142c52d90[];
extern char DAT_142e09200[];

void FUN_141b41d40(void* object, const char* text);
void FUN_142936bcc(void* arg);
const char* FUN_141b41fe0(void* str);
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

bool FUN_141ae4310(Object_141ae4310* task, char* buffer, uint32_t size)
{
    const char* name;
    if (task->unk60 != 0)
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }
        name = FUN_141b41fe0(&DAT_1458d4170);
    }
    else
    {
        name = DAT_142c52d90;
    }
    FormatTextBuffer(buffer, size, DAT_142e09200, name);
    return false;
}
}   // namespace f4m_141ae4310

// @f4 0x141ae43c0
namespace f4m_141ae43c0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_141ae43c0 { uint64_t key; void* value; Entry_141ae43c0* next; };

struct Table_141ae43c0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_141ae43c0* sentinel;
    uint8_t pad18[0xc0];
    Entry_141ae43c0* entries;

    __forceinline Entry_141ae43c0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_141ae43c0* result = 0;
        if (entries) {
            Entry_141ae43c0* e = &entries[hash & (capacity - 1)];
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

struct Owner_141ae43c0 {
    uint8_t pad0[0x8];
    Table_141ae43c0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_141ae43c0(Owner_141ae43c0* table, const uint64_t& key)
{
    void* value = 0;
    Entry_141ae43c0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_141ae43c0

// @f4 0x141ae4510
namespace f4m_141ae4510 {
// BSTScatterTableEntry<uint, BSGameSound*>: one slot of the hash table.
struct UintBSGameSoundEntry {
    uint32_t key;
    void* value;
    UintBSGameSoundEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSGameSound*: the counts of a hash table.
struct UintBSGameSoundEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSGameSoundEntry* GetNewEntry(UintBSGameSoundEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSGameSoundEntry* UintBSGameSoundEntryKernel::GetNewEntry(UintBSGameSoundEntry* entries)
{
    UintBSGameSoundEntry* entry = nullptr;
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
}   // namespace f4m_141ae4510

// @f4 0x141ae4570
namespace f4m_141ae4570 {
struct HashEntry
{
    uint32_t key;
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

HashEntry* FUN_141ae4570(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    if (table->freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        --table->freeCount;
    }
    return freeEntry;
}
}   // namespace f4m_141ae4570

// @f4 0x141ae45d0
namespace f4m_141ae45d0 {
// BSTScatterTableEntry<uint, BSSoundInfo*>: one slot of the hash table.
struct UintBSSoundInfoEntry {
    uint32_t key;
    void* value;
    UintBSSoundInfoEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSSoundInfo*: the counts of a hash table.
struct UintBSSoundInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSSoundInfoEntry* GetNewEntry(UintBSSoundInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSSoundInfoEntry* UintBSSoundInfoEntryKernel::GetNewEntry(UintBSSoundInfoEntry* entries)
{
    UintBSSoundInfoEntry* entry = nullptr;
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
}   // namespace f4m_141ae45d0

// @f4 0x141ae4630
namespace f4m_141ae4630 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* FUN_141ae4630(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_141ae4630

// @f4 0x141ae4680
namespace f4m_141ae4680 {
// BSTScatterTableEntry<uint, BSTSmartPointer<`anonymous_namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<`anonymous_namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141ae4680

// @f4 0x141ae46e0
namespace f4m_141ae46e0 {
// BSTScatterTableEntry<uint, BSTSmartPointer<`anonymous_namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<`anonymous_namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141ae46e0

// @f4 0x141ae4740
namespace f4m_141ae4740 {
// BSTScatterTableEntry<uint, BSTSmartPointer<`anonymous_namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<`anonymous_namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141ae4740

// @f4 0x141ae47a0
namespace f4m_141ae47a0 {
// BSTScatterTableEntry<uint, NiPointer<NiAVObject>>: one slot of the hash table.
struct UintNiPointerNiAVObjectEntry {
    uint32_t key;
    void* value;
    UintNiPointerNiAVObjectEntry* next;
};

// BSTScatterTableKernel for keys uint and values NiPointer<NiAVObject>: the counts of a hash table.
struct UintNiPointerNiAVObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintNiPointerNiAVObjectEntry* GetNewEntry(UintNiPointerNiAVObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintNiPointerNiAVObjectEntry* UintNiPointerNiAVObjectEntryKernel::GetNewEntry(UintNiPointerNiAVObjectEntry* entries)
{
    UintNiPointerNiAVObjectEntry* entry = nullptr;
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
}   // namespace f4m_141ae47a0

// @f4 0x141ae4800
namespace f4m_141ae4800 {
// BSTScatterTableEntry<BSISoundCategory*, BSTSmartPointer<`anonymous_namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSISoundCategory* and values BSTSmartPointer<`anonymous_namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141ae4800

// @f4 0x141ae4860
namespace f4m_141ae4860 {
// BSTScatterTableEntry<BSISoundOutputModel*, float>: one slot of the hash table.
struct BSISoundOutputModelFloatEntry {
    void* key;
    float value;
    BSISoundOutputModelFloatEntry* next;
};

// BSTScatterTableKernel for keys BSISoundOutputModel* and values float: the counts of a hash table.
struct BSISoundOutputModelFloatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSISoundOutputModelFloatEntry* GetNewEntry(BSISoundOutputModelFloatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSISoundOutputModelFloatEntry* BSISoundOutputModelFloatEntryKernel::GetNewEntry(BSISoundOutputModelFloatEntry* entries)
{
    BSISoundOutputModelFloatEntry* entry = nullptr;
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
}   // namespace f4m_141ae4860

// @f4 0x141ae48c0
namespace f4m_141ae48c0 {
// BSTScatterTableEntry<NiAVObject*, BSISoundOutputModel*>: one slot of the hash table.
struct NiAVObjectBSISoundOutputModelEntry {
    void* key;
    void* value;
    NiAVObjectBSISoundOutputModelEntry* next;
};

// BSTScatterTableKernel for keys NiAVObject* and values BSISoundOutputModel*: the counts of a hash table.
struct NiAVObjectBSISoundOutputModelEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiAVObjectBSISoundOutputModelEntry* GetNewEntry(NiAVObjectBSISoundOutputModelEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiAVObjectBSISoundOutputModelEntry* NiAVObjectBSISoundOutputModelEntryKernel::GetNewEntry(NiAVObjectBSISoundOutputModelEntry* entries)
{
    NiAVObjectBSISoundOutputModelEntry* entry = nullptr;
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
}   // namespace f4m_141ae48c0

// @f4 0x141ae4920
namespace f4m_141ae4920 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* FUN_141ae4920(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_141ae4920

// @f4 0x141ae4970
namespace f4m_141ae4970 {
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
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_141ae4970(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_141ae4970(BSFixedStringIBSTCreatorIProcedureEntry* entries)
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
}   // namespace f4m_141ae4970

// @f4 0x141ae4b10
namespace f4m_141ae4b10 {
extern void* DAT_1438423e8;

// src: reasoned; copies the global default handle into *result and returns result. Name unknown.
void** FUN_141ae4b10(void* unused, void** result)
{
    *result = DAT_1438423e8;
    return result;
}
}   // namespace f4m_141ae4b10

// @f4 0x141ae4b20
namespace f4m_141ae4b20 {
class Voice_141ae4b20 {
public:
    virtual void Slot00();
    virtual void* Slot01();
    unsigned int unk08;  // 08
    unsigned int flags;  // 0c
};

struct Owner_141ae4b20 {
    char unk00[0x68];
    Voice_141ae4b20* voice;  // 68
};

// src: reasoned; slot 1 of the voice when it has one of the 0x3000000 flags, else null. Name unknown.
void* FUN_141ae4b20(const Owner_141ae4b20* owner)
{
    Voice_141ae4b20* voice = owner->voice;
    if (voice && (voice->flags & 0x3000000)) {
        return voice->Slot01();
    }
    return 0;
}
}   // namespace f4m_141ae4b20

// @f4 0x141ae4b40
namespace f4m_141ae4b40 {
struct Object_141ae4b40
{
    uint8_t unk00[0x64];
    uint32_t value; // 0x64
};

// Returns the 32-bit field at offset 0x64.
uint32_t FUN_141ae4b40(const Object_141ae4b40* object)
{
    return object->value;
}
}   // namespace f4m_141ae4b40

// @f4 0x141ae4b50
namespace f4m_141ae4b50 {
// src: reasoned layout: a 64-bit id stored as two 32-bit halves
struct Object_141ae4b50 {
    char unk00[0x48];
    unsigned int low;   // 48
    unsigned int unk4c; // 4c
    unsigned int high;  // 50
};

// src: reasoned; the 64-bit id (high half at +0x50, low half at +0x48). Name unknown.
unsigned long long FUN_141ae4b50(const Object_141ae4b50* object)
{
    return ((unsigned long long)object->high << 32) | object->low;
}
}   // namespace f4m_141ae4b50

// @f4 0x141ae4b60
namespace f4m_141ae4b60 {
struct Obj {
    char m_pad[0x94];
    int m_value;
};

int FUN_141ae4b60(Obj* self) { return self->m_value; }
}   // namespace f4m_141ae4b60

// @f4 0x141ae4b70
namespace f4m_141ae4b70 {
// FUN_141ae4b70: returns the 16-bit value at +0xB4.
// src: reasoned (name unknown)
struct Object_141ae4b70 {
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
    uint32_t unkB0;  // B0
    uint16_t value;  // B4

    uint16_t FUN_141ae4b70();
};

uint16_t Object_141ae4b70::FUN_141ae4b70()
{
    return value;
}
}   // namespace f4m_141ae4b70

// @f4 0x141ae4b80
namespace f4m_141ae4b80 {
struct Object_141ae4b80
{
    uint16_t FUN_141ae4b80() const;

    uint8_t unk00[0xB6];
    uint16_t value; // 0xB6
};

// Returns the field at 0xB6.
uint16_t Object_141ae4b80::FUN_141ae4b80() const
{
    return value;
}
}   // namespace f4m_141ae4b80

// @f4 0x141ae4b90
namespace f4m_141ae4b90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_141ae4b90(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_141ae4b90

// @f4 0x141ae4ba0
namespace f4m_141ae4ba0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
};
int FUN_141ae4ba0(const UnknownRecord* record)
{
    return record->unk1c;
}
}   // namespace f4m_141ae4ba0

// @f4 0x141ae4bb0
namespace f4m_141ae4bb0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
};


void FUN_141ae4bb0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s6();
    return;
}
}   // namespace f4m_141ae4bb0

// @f4 0x141ae4bc0
namespace f4m_141ae4bc0 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4And8To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    return dest;
}
}   // namespace f4m_141ae4bc0

// @f4 0x141ae4be0
namespace f4m_141ae4be0 {
float FUN_141ae4be0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa4);
}
}   // namespace f4m_141ae4be0

// @f4 0x141ae4bf0
namespace f4m_141ae4bf0 {
// Stand-in for the object whose float field at 0x14 this getter returns.
struct FloatAt14 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    float unk14;
};

float FUN_141ae4bf0(FloatAt14* self)
{
    return self->unk14;
}
}   // namespace f4m_141ae4bf0

// @f4 0x141ae4c00
namespace f4m_141ae4c00 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t FUN_141ae4c00() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::FUN_141ae4c00() const
{
    return (bits >> 2) & 1;
}
}   // namespace f4m_141ae4c00

// @f4 0x141ae4c10
namespace f4m_141ae4c10 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t FUN_141ae4c10() const;
};

// The 1-bit field at bit 8.
uint32_t Flags::FUN_141ae4c10() const
{
    return (bits >> 8) & 1;
}
}   // namespace f4m_141ae4c10

// @f4 0x141ae4c20
namespace f4m_141ae4c20 {
namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };
}

struct MonitorRequestArray
{
    uint32_t capacity;
    void* local[3];
    uint32_t size;
};

class SoundMessage;

class SoundMessageList : public BSSimpleList<SoundMessage*>
{
public:
    bool IsEmpty() const { return m_item == 0 && m_pkNext == 0; }
};

class BSGameSound
{
public:
    virtual ~BSGameSound();

    bool HasQueuedMessages() const;

    MonitorRequestArray MonitorsA;
    NiPoint3 vBeamEnd;
    NiPoint3 BackupPosition;
    BSResource::ID File;
    SoundMessageList QueuedMessages;
};

// src: PC_PDB_2019 0x141ae4c20
bool BSGameSound::HasQueuedMessages() const
{
    return !QueuedMessages.IsEmpty();
}
}   // namespace f4m_141ae4c20

// @f4 0x141ae4c40
namespace f4m_141ae4c40 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_141ae4c40(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_141ae4c40

// @f4 0x141ae4c60
namespace f4m_141ae4c60 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_141ae4c60(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_141ae4c60

// @f4 0x141ae4c80
namespace f4m_141ae4c80 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_141ae4c80(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_141ae4c80

// @f4 0x141ae4ca0
namespace f4m_141ae4ca0 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_141ae4ca0(void* apThis, int* apValue)
{
	int iResult;
	FUN_141b107a0(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_141ae4ca0
