// src/f4staging/f4blk_140040000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140048000
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSKeyword_DEFINED")
namespace f4m_140048000 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSKeyword_DEFINED
#define F4_FORM_REFERENCE_BGSKeyword_DEFINED
class BGSKeyword : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140048000(FormReference<BGSKeyword>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSKeyword*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140048000
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSKeyword_DEFINED")

// @f4 0x140048080
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140048080 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_140048080(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140048080
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140048140
namespace f4m_140048140 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_140048e70(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140048140(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140048140(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_140048e70(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140048140

// @f4 0x1400482b0
namespace f4m_1400482b0 {
struct HashEntry
{
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_140048140(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t& key,
                  void* const& value, bool* inserted);
void FUN_140049460(HashTable* table);

inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

void FUN_1400482b0(HashTable* table, const uint64_t& key, void* const& value, bool* inserted)
{
    const uint32_t hash = HashKey(key);
    while (!FUN_140048140(table, table->entries, hash, key, value, inserted))
    {
        FUN_140049460(table);
    }
}
}   // namespace f4m_1400482b0

// @f4 0x140048360
namespace f4m_140048360 {
struct Task
{
    uint8_t unknown000[0x10];
    uint64_t state;
};

void FUN_141b10fd0(Task* task);
void FUN_141b10d00(uint64_t* state);

Task* FUN_140048360(Task* task)
{
    FUN_141b10fd0(task);
    FUN_141b10d00(&task->state);
    return task;
}
}   // namespace f4m_140048360

// @f4 0x1400484f0
namespace f4m_1400484f0 {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(unsigned char* manager, int* counter);
void FUN_141b0f2e0(unsigned char* manager, void* link, void* context);

void FUN_1400484f0(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace f4m_1400484f0

// @f4 0x140048550
namespace f4m_140048550 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140048550();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSKeywordUintArray::FUN_140048550()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140048550

// @f4 0x1400485f0
namespace f4m_1400485f0 {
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

void FUN_1400493a0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1400485f0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1400493a0(entry, &entry->owner);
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
}   // namespace f4m_1400485f0

// @f4 0x140048790
namespace f4m_140048790 {
// FUN_140048790: looks up the form for *a_formID and returns it if it is a BGSKeyword.

class BGSKeyword : public TESForm
{
};

TESForm* FUN_140152c90(uint32_t a_formID);

struct KeywordLookup
{
    BGSKeyword* FUN_140048790(const uint32_t* a_formID);
};

BGSKeyword* KeywordLookup::FUN_140048790(const uint32_t* a_formID)
{
    return dynamic_cast<BGSKeyword*>(FUN_140152c90(*a_formID));
}
}   // namespace f4m_140048790

// @f4 0x1400487e0
namespace f4m_1400487e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_1400487e0(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400487e0

// @f4 0x140048860
namespace f4m_140048860 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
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

// BSTScatterTableEntry<BGSAttachParentArray*, BSTArray<BSTTuple<BGSKeyword*,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* FUN_140048860(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry::FUN_140048860(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140048860

// @f4 0x1400488b0
namespace f4m_1400488b0 {
class BGSAttachParentArray {
public:
    void* FUN_1400488b0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140046df0(void* object);

void* BGSAttachParentArray::FUN_1400488b0(unsigned int flags)
{
    FUN_140046df0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400488b0

// @f4 0x140048910
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_140048910 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* FUN_140048910(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140048910
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x140048960
namespace f4m_140048960 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_140048960(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_140048960

// @f4 0x1400489c0
namespace f4m_1400489c0 {
class BSScrapArrayAllocator;

struct Outer {
    uint64_t f0;
    uint64_t f8;
    uint32_t count;
    uint32_t pad;
    BSTArrayBase array;
};

uint32_t FUN_1400489c0(Outer* self)
{
    uint32_t count = self->count;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f((BSScrapArrayAllocator*)self);
    return self->array.AddUninitialized(f, count, 8);
}
}   // namespace f4m_1400489c0

// @f4 0x140048a00
namespace f4m_140048a00 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSKeywordUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSKeyword*,uint>) */);
}
}   // namespace f4m_140048a00

// @f4 0x140048a40
namespace f4m_140048a40 {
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

// BSTScatterTableEntry<BGSAttachParentArray*, BSTArray<BSTTuple<BGSKeyword*,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSAttachParentArray*, BSTArray<BSTTuple<BGSKeyword*,uint>,BSTArrayHeapAllocator>*>>
struct BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140048a40(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntryAllocator::FUN_140048a40(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace f4m_140048a40

// @f4 0x140048aa0
namespace f4m_140048aa0 {
extern "C" {
    extern int DAT_1438cce00;
    extern char DAT_1438cc980;
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}

void FUN_140048aa0(void* self)
{
    void* p = *(void**)self;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    *(uint64_t*)self = 0;
    *(uint32_t*)((char*)self + 8) = 0;
}
}   // namespace f4m_140048aa0

// @f4 0x140048b00
namespace f4m_140048b00 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSKeywordUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140048b00

// @f4 0x140048cb0
namespace f4m_140048cb0 {
// Does nothing (an empty override or callback).
void FUN_140048cb0()
{
}
}   // namespace f4m_140048cb0

// @f4 0x140048cc0
namespace f4m_140048cc0 {
struct MemoryManager;
struct ContainerAllocator;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

void FUN_140048cc0(ContainerAllocator*, void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}
}   // namespace f4m_140048cc0

// @f4 0x140048d40
namespace f4m_140048d40 {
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

HashNode* FUN_140048d40(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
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
}   // namespace f4m_140048d40

// @f4 0x140048da0
namespace f4m_140048da0 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t nextFree;
    uint32_t allocatorFlags;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

inline bool FindEntry(const ScatterTable* table, const uint32_t& hash,
                      const void* const& key, Entry*& found)
{
    Entry* entries = table->entries;
    found = 0;
    if (entries)
    {
        const size_t mask = table->capacity - 1;
        Entry* entry = entries + (mask & hash);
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
            } while (entry && entry != table->chainEnd);
        }
    }
    return found != 0;
}

bool FUN_140048da0(const ScatterTable* table, const void* const& key, void*& value)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);

    Entry* found;
    const bool exists = FindEntry(table, hash, key, found);
    if (exists)
        value = found->value;
    return exists;
}
}   // namespace f4m_140048da0

// @f4 0x140048e50
namespace f4m_140048e50 {
class BGSAttachParentArray;

unsigned int FUN_140048e50(const BGSAttachParentArray*)
{
    return 0x41505041u;
}
}   // namespace f4m_140048e50

// @f4 0x140048e60
namespace f4m_140048e60 {
// Base class of the form data components (RTTI). Only the virtuals this
// function needs are declared here.
class BaseFormComponent
{
public:
	virtual ~BaseFormComponent();
	virtual int FUN_140048e60();
};

// Base implementation: returns zero.
int BaseFormComponent::FUN_140048e60()
{
	return 0;
}
}   // namespace f4m_140048e60

// @f4 0x140048e70
namespace f4m_140048e70 {
// BSTScatterTableEntry<BGSAttachParentArray*, BSTArray<BSTTuple<BGSKeyword*,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys BGSAttachParentArray* and values BSTArray<BSTTuple<BGSKeyword*,uint>,BSTArrayHeapAllocator>*: the counts of a hash table.
struct BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* FUN_140048e70(BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntryKernel::FUN_140048e70(BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* entries)
{
    BGSAttachParentArrayBSTArrayBSTTupleBGSKeywordUintBSTArrayHeapAllocatorEntry* entry = nullptr;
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
}   // namespace f4m_140048e70

// @f4 0x140048ed0
namespace f4m_140048ed0 {
extern "C" void FUN_141b10830(void* out, uint64_t x, int zero);
int FUN_140048ed0(void* a, uint64_t* b)
{
    int x;
    FUN_141b10830(&x, *b, 0);
    return x;
}
}   // namespace f4m_140048ed0

// @f4 0x140048f40
namespace f4m_140048f40 {
// Does nothing (an empty override or callback).
void FUN_140048f40()
{
}
}   // namespace f4m_140048f40

// @f4 0x140048f50
namespace f4m_140048f50 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_140048f50(ArrayObject* obj, void** data)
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
}   // namespace f4m_140048f50

// @f4 0x140048f70
namespace f4m_140048f70 {
struct Record_140048f70
{
    unsigned short unk00;
    unsigned short unk02;
    unsigned short unk04;
    unsigned short unk06;
    unsigned short unk08;
    unsigned short unk0a;
    unsigned short unk0c;
    unsigned short unk0e;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short unk18;
};
bool FUN_140048f70(const Record_140048f70* record, unsigned short expected)
{
    return record->unk18 >= expected;
}
}   // namespace f4m_140048f70

// @f4 0x140048f80
namespace f4m_140048f80 {
struct SaveReader;

class BGSKeyword : public TESForm
{
};

void* FUN_140153690(SaveReader* reader, int32_t index);
void FUN_1401549f0(uint32_t* formId, void* mapping);
TESForm* FUN_140152c90(uint32_t formId);
uint16_t FUN_140568ff0(const BGSKeyword* keyword, int32_t category);

void FUN_140048f80(uint16_t* keywordIndex, uint32_t formId, SaveReader* reader)
{
    BGSKeyword* keyword = reinterpret_cast<BGSKeyword*>(static_cast<uintptr_t>(formId));
    uint32_t adjustedFormId = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(keyword));
    if (formId && reader)
    {
        FUN_1401549f0(&adjustedFormId, FUN_140153690(reader, -1));
        keyword = dynamic_cast<BGSKeyword*>(FUN_140152c90(adjustedFormId));
    }
    if (keyword)
        *keywordIndex = FUN_140568ff0(keyword, 2);
}
}   // namespace f4m_140048f80
