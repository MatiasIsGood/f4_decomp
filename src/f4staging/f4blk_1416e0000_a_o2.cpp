// src/f4staging/f4blk_1416e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1416ea0b0
namespace f4m_1416ea0b0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1416ea0b0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1416ea0b0

// @f4 0x1416ea100
namespace f4m_1416ea100 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1416ea100(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1416ea100(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1416ea100

// @f4 0x1416ea290
namespace f4m_1416ea290 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1416ead40(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1416ea290(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1416ead40(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1416ea290

// @f4 0x1416ea350
namespace f4m_1416ea350 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_1416ead50(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_1416ea350(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_1416ead50(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1416ea350

// @f4 0x1416ea4e0
namespace f4m_1416ea4e0 {
void FUN_1416ea530(void*, int, void*);

int FUN_1416ea4e0(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        FUN_1416ea530(apArg3, 1, apArg3);
    }
    return 1;
}
}   // namespace f4m_1416ea4e0

// @f4 0x1416ea500
namespace f4m_1416ea500 {
void FUN_1416ea530(void*, int, void*);

int FUN_1416ea500(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        FUN_1416ea530(apArg3, 1, apArg3);
    }
    return 1;
}
}   // namespace f4m_1416ea500

// @f4 0x1416ea520
namespace f4m_1416ea520 {
struct PrimaryBase_1416ea520 {
    virtual ~PrimaryBase_1416ea520();
};

struct SecondaryBase_1416ea520 {
    virtual ~SecondaryBase_1416ea520();
};

namespace {
class AnimationFileLookupSingletonHelper : public PrimaryBase_1416ea520, public SecondaryBase_1416ea520 {
public:
    // src: RTTI 0x1416ea520
    virtual ~AnimationFileLookupSingletonHelper();
};
}

template <int>
void InstantiateVtable_1416ea520() {
    AnimationFileLookupSingletonHelper obj;
    (void)&obj;
}

template void InstantiateVtable_1416ea520<0>();
}   // namespace f4m_1416ea520

// @f4 0x1416ea530
namespace f4m_1416ea530 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(Object*);
void* FUN_141b11250(Object*);
void* FUN_141b41e60(void*);

Object* FUN_1416ea530(Object* apArg1, int apArg2)
{
    void* value8 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value6 = apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            void* cur = value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                FUN_141b41e60(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b111f0(apArg1);
        apArg1->m10 = 0;
        value8 = value6;
    }
    FUN_141b10fc0(&apArg1->m10);
    FUN_141b11250(apArg1);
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
}   // namespace f4m_1416ea530

// @f4 0x1416ea5e0
namespace f4m_1416ea5e0 {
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

void* FUN_1416ea5e0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1416ea5e0

// @f4 0x1416ea630
namespace f4m_1416ea630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1416ea630(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_1416ea630

// @f4 0x1416ea690
namespace f4m_1416ea690 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1416e8920(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1416ea690(void* apArg1, int apArg2)
{
    FUN_1416e8920(apArg1, apArg2);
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
}   // namespace f4m_1416ea690

// @f4 0x1416ea6f0
namespace f4m_1416ea6f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1416ea6f0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1416ea6f0

// @f4 0x1416ea740
namespace f4m_1416ea740 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1416ea740(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1416ea740

// @f4 0x1416ea7b0
namespace f4m_1416ea7b0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_1416ea7b0(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1416ea7b0

// @f4 0x1416ea810
namespace f4m_1416ea810 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1416ea810(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1416ea810

// @f4 0x1416ea850
namespace f4m_1416ea850 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1416ea850(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1416ea850

// @f4 0x1416ea8e0
namespace f4m_1416ea8e0 {
struct Bucket
{
    const void* key;
    void* value;
    Bucket* next;
};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    Bucket* buckets;
    Bucket* end;
};

Bucket* FUN_1416ea8e0(const HashTable* table, Bucket* buckets, uint32_t hash, const void* const& key)
{
    Bucket* found = 0;
    if (buckets)
    {
        const size_t index = (table->capacity - 1) & static_cast<size_t>(hash);
        Bucket* bucket = buckets + index;
        if (bucket && bucket->next)
        {
            do
            {
                if (bucket->key == key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket && bucket != table->end);
        }
    }
    return found;
}
}   // namespace f4m_1416ea8e0

// @f4 0x1416ea940
namespace f4m_1416ea940 {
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

    TableEntry* FUN_1416ea940(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1416ea940(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1416ea940

// @f4 0x1416ea9a0
namespace f4m_1416ea9a0 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1416ea9a0
{
    uint64_t key;
    uint64_t value;
    HashEntry_1416ea9a0* next;
};

struct HashMap_1416ea9a0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1416ea9a0* sentinel;
    uint64_t unk18;
    HashEntry_1416ea9a0* entries;
};

bool FUN_1416ea9a0(HashMap_1416ea9a0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1416ea9a0* found = nullptr;
    if (map->entries) {
        HashEntry_1416ea9a0* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_1416ea9a0

// @f4 0x1416eaa40
namespace f4m_1416eaa40 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1416eaa40
{
    uint64_t key;
    uint64_t value;
    HashEntry_1416eaa40* next;
};

struct HashMap_1416eaa40
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1416eaa40* sentinel;
    uint64_t unk18;
    HashEntry_1416eaa40* entries;
};

bool FUN_1416eaa40(HashMap_1416eaa40* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1416eaa40* found = nullptr;
    if (map->entries) {
        HashEntry_1416eaa40* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_1416eaa40

// @f4 0x1416eaae0
namespace f4m_1416eaae0 {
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
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_1416eaae0(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_1416eaae0(BSFixedStringIBSTCreatorIProcedureEntry* entries)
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
}   // namespace f4m_1416eaae0

// @f4 0x1416eab40
namespace f4m_1416eab40 {
// One entry of the animation file lookup scatter table: the interned file name, the
// file's animation list and the chain link used by the free-entry search.
// src: PDB 1.10.155 BSTScatterTableEntry<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const *, BSTScatterTableDefaultKVStorage>
struct AnimationFileLookupEntry {
    void* Key;                                  // BSFixedString
    const void* Value;                          // animation list of the file
    AnimationFileLookupEntry* pNext;            // next entry of the bucket chain
};

// The animated-file map itself: bucket count, number of free buckets and where the
// probe for a free bucket starts. The leading gap is taken by the empty traits and
// hash-policy bases.
// src: PDB 1.10.155 BSTScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const *>
struct AnimationFileLookupScatterTable {
    unsigned char gap0[4];                      // empty traits and hash policy bases
    unsigned int uiSize;                        // bucket count
    unsigned int uiFree;                        // buckets left to hand out
    unsigned int uiLastFree;                    // probe start of the next search
};

// Hands out the next free bucket, stepping backwards over the buckets that are taken.
// src: PDB 1.10.155 BSTScatterTableKernel<...>::GetNewEntry
AnimationFileLookupEntry* FUN_1416eab40(AnimationFileLookupScatterTable* thisptr, AnimationFileLookupEntry* apTable)
{
    unsigned int uiFree = thisptr->uiFree;
    AnimationFileLookupEntry* result = nullptr;
    if (uiFree != 0)
    {
        unsigned int uiMask = thisptr->uiSize - 1;
        do
        {
            thisptr->uiLastFree = (thisptr->uiLastFree - 1) & uiMask;
            if (apTable[thisptr->uiLastFree].pNext == nullptr)
                result = &apTable[thisptr->uiLastFree];
        } while (result == nullptr);
        thisptr->uiFree = uiFree - 1;
    }
    return result;
}
}   // namespace f4m_1416eab40

// @f4 0x1416eac40
namespace f4m_1416eac40 {
extern unsigned char DAT_145b03170[];
extern void* DAT_145b03168;
void* FUN_1416e8830(void*);

void FUN_1416eac40()
{
    if (DAT_145b03168 == 0)
    {
        DAT_145b03168 = FUN_1416e8830(DAT_145b03170);
    }
}
}   // namespace f4m_1416eac40

// @f4 0x1416eac70
namespace f4m_1416eac70 {
// Creates the animation file lookup singleton helper in its static storage on first use.
struct AnimationFileLookupSingletonHelper;

AnimationFileLookupSingletonHelper* FUN_1416e8830(void* storage);

extern AnimationFileLookupSingletonHelper* DAT_145b03168;
extern uint8_t DAT_145b03170;

void FUN_1416eac70()
{
    if (!DAT_145b03168)
        DAT_145b03168 = FUN_1416e8830(&DAT_145b03170);
}
}   // namespace f4m_1416eac70

// @f4 0x1416eace0
namespace f4m_1416eace0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b03168;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_1416eace0() {
    if (DAT_145b03168) {
        DAT_145b03168->Destroy(false);
        DAT_145b03168 = nullptr;
    }
}
}   // namespace f4m_1416eace0

// @f4 0x1416ead10
namespace f4m_1416ead10 {
// `anonymous_namespace'::AnimationFileLookupSingletonHelper: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_AnimationFileLookupSingletonHelper {
public:
    virtual ~Anonymous_namespace_AnimationFileLookupSingletonHelper();
};

extern Anonymous_namespace_AnimationFileLookupSingletonHelper* g_145b03168;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::AnimationFileLookupSingletonHelper,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::AnimationFileLookupSingletonHelper>>>
struct Anonymous_namespace_AnimationFileLookupSingletonHelperSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_AnimationFileLookupSingletonHelperSDMBase::KillSDM()
{
    if (g_145b03168) {
        g_145b03168->~Anonymous_namespace_AnimationFileLookupSingletonHelper();
        g_145b03168 = nullptr;
    }
}
}   // namespace f4m_1416ead10

// @f4 0x1416ead40
namespace f4m_1416ead40 {
// Does nothing (an empty override or callback).
void FUN_1416ead40()
{
}
}   // namespace f4m_1416ead40

// @f4 0x1416ead50
namespace f4m_1416ead50 {
// Does nothing (an empty override or callback).
void FUN_1416ead50()
{
}
}   // namespace f4m_1416ead50

// @f4 0x1416ead60
namespace f4m_1416ead60 {
extern char DAT_145b03170;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1416ead60() const;
};

const void* BGSProcedureRangeExecState::FUN_1416ead60() const
{
    return &DAT_145b03170;
}
}   // namespace f4m_1416ead60

// @f4 0x1416ead70
namespace f4m_1416ead70 {
extern void* DAT_145b03168;

void* FUN_1416ead70()
{
    return DAT_145b03168;
}
}   // namespace f4m_1416ead70

// @f4 0x1416ead80
namespace f4m_1416ead80 {
extern void* DAT_145b03168;

void* FUN_1416ead80()
{
    return DAT_145b03168;
}
}   // namespace f4m_1416ead80

// @f4 0x1416ead90
namespace f4m_1416ead90 {
extern char DAT_145b03168;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1416ead90() const;
};

const void* BGSProcedureRangeExecState::FUN_1416ead90() const
{
    return &DAT_145b03168;
}
}   // namespace f4m_1416ead90

// @f4 0x1416eada0
namespace f4m_1416eada0 {
void* FUN_1416eada0(void* value)
{
    return value;
}
}   // namespace f4m_1416eada0

// @f4 0x1416eadb0
namespace f4m_1416eadb0 {
void* FUN_1416eadb0(void* value)
{
    return value;
}
}   // namespace f4m_1416eadb0

// @f4 0x1416eadc0
namespace f4m_1416eadc0 {
void* FUN_1416eadc0(void* value)
{
    return value;
}
}   // namespace f4m_1416eadc0

// @f4 0x1416eadd0
namespace f4m_1416eadd0 {
void* FUN_1416eadd0(void* value)
{
    return value;
}
}   // namespace f4m_1416eadd0

// @f4 0x1416eade0
namespace f4m_1416eade0 {
extern char DAT_14382c9e0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1416eade0() const;
};

const void* BGSProcedureRangeExecState::FUN_1416eade0() const
{
    return &DAT_14382c9e0;
}
}   // namespace f4m_1416eade0

// @f4 0x1416eadf0
namespace f4m_1416eadf0 {
extern char DAT_14382c9dc;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1416eadf0() const;
};

const void* BGSProcedureRangeExecState::FUN_1416eadf0() const
{
    return &DAT_14382c9dc;
}
}   // namespace f4m_1416eadf0

// @f4 0x1416eae00
namespace f4m_1416eae00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1416eae00(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1416eae00

// @f4 0x1416eae10
namespace f4m_1416eae10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1416eae10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1416eae10

// @f4 0x1416eae20
namespace f4m_1416eae20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1416eae20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1416eae20

// @f4 0x1416eae30
namespace f4m_1416eae30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1416eae30(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1416eae30

// @f4 0x1416eae40
namespace f4m_1416eae40 {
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
void FUN_1416eb080(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1416eae40(ScatterTable* table)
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
			FUN_1416eb080(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1416eae40

// @f4 0x1416eaf50
namespace f4m_1416eaf50 {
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
void FUN_1416eb1d0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1416eaf50(ScatterTable* table)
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
			FUN_1416eb1d0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1416eaf50
