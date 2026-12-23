// src/f4staging/f4blk_1407f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x1407f0040
namespace f4m_1407f0040 {
struct BGSStoryManagerTreeForm;  // BGSStoryManagerTreeForm
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSStoryManagerTreeForm*, BSTArrayHeapAllocator>
struct BGSStoryManagerTreeFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1407f0040();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSStoryManagerTreeFormPtrArray::FUN_1407f0040()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1407f0040

// @f4 0x1407f0110
namespace f4m_1407f0110 {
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

void FUN_1407f0c30(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1407f0110(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1407f0c30(entry, &entry->owner);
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
}   // namespace f4m_1407f0110

// @f4 0x1407f01d0
namespace f4m_1407f01d0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_1407f0c40(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_1407f01d0(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_1407f0c40(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1407f01d0

// @f4 0x1407f0290
namespace f4m_1407f0290 {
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

void FUN_1407f0c50(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1407f0290(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1407f0c50(entry, &entry->owner);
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
}   // namespace f4m_1407f0290

// @f4 0x1407f0470
namespace f4m_1407f0470 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class Array_1407f0470 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Array_1407f0470() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct Member68_FUN_1407f0110
{
    ~Member68_FUN_1407f0110() throw();
    char pad[0x30];
};

struct Member98_FUN_1407f01d0
{
    ~Member98_FUN_1407f01d0() throw();
    char pad[0x30];
};

// src: RTTI (vtable ??_7BGSStoryManagerTreeVisitor@@6B@)
class BGSStoryManagerTreeVisitor
{
public:
    virtual ~BGSStoryManagerTreeVisitor() throw() {}

    char pad08[0x20 - 0x8];
    Array_1407f0470 array;          // 0x20
    char pad38[0x68 - 0x38];
};

class StoryTreeVisitor_1407f0470 : public BGSStoryManagerTreeVisitor
{
public:
    void FUN_1407f0470();

    Member68_FUN_1407f0110 m68;     // 0x68
    Member98_FUN_1407f01d0 m98;     // 0x98
};


void StoryTreeVisitor_1407f0470::FUN_1407f0470()
{
    this->StoryTreeVisitor_1407f0470::~StoryTreeVisitor_1407f0470();
}
}   // namespace f4m_1407f0470

// @f4 0x1407f04d0
namespace f4m_1407f04d0 {
extern void* DAT_142d03810;
void FUN_141b10fc0(void* functor);
void FUN_141b11250(void* array);

struct VisitorArray_1407f04d0 {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

struct StoryVisitor_1407f04d0 {
    void* vtable;
    uint8_t unk08[0x18];
    VisitorArray_1407f04d0 array;
};

void FUN_1407f04d0(StoryVisitor_1407f04d0* visitor)
{
    visitor->vtable = &DAT_142d03810;
    VisitorArray_1407f04d0* array = &visitor->array;

    if (array->allocator.data != 0)
    {
        array->allocator.Deallocate();
        array->size = 0;
    }

    FUN_141b10fc0(&array->size);
    FUN_141b11250(array);
}
}   // namespace f4m_1407f04d0

// @f4 0x1407f0570
namespace f4m_1407f0570 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

struct Object1407f0570 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object1407f0570* FUN_1407f0570(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object1407f0570* Object1407f0570::FUN_1407f0570(uint32_t flags)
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
}   // namespace f4m_1407f0570

// @f4 0x1407f05c0
namespace f4m_1407f05c0 {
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

void* FUN_1407f05c0(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1407f05c0

// @f4 0x1407f0610
namespace f4m_1407f0610 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_1407f0610(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407f0610

// @f4 0x1407f0660
namespace f4m_1407f0660 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1407ee6b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1407f0660(void* object, uint32_t flags)
{
    FUN_1407ee6b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407f0660

// @f4 0x1407f06c0
namespace f4m_1407f06c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x8];
    int m30; // +0x30
    uint8_t pad34[0x34];
    unsigned char m68; // +0x68
    uint8_t pad69[0x2f];
    unsigned char m98; // +0x98
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d03810[];
extern unsigned char DAT_1438cc980[];
void* FUN_1407f0110(void*);
void* FUN_1407f01d0(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

void* FUN_1407f06c0(Object* apArg1, int apArg2)
{
    FUN_1407f01d0(&apArg1->m98, apArg2);
    FUN_1407f0110(&apArg1->m68);
    apArg1->m0 = DAT_142d03810;
    if ((&apArg1->m20)[0] != 0)
    {
        FUN_141b111f0(&apArg1->m20);
        apArg1->m30 = 0;
    }
    FUN_141b10fc0(&apArg1->m30);
    FUN_141b11250(&apArg1->m20);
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
}   // namespace f4m_1407f06c0

// @f4 0x1407f0770
namespace f4m_1407f0770 {
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);

struct ItemArray_1407f0770 : BSTArrayHeapAllocator {
    BSTArrayBase items;              

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        FUN_141b10fc0(&items);
        FUN_141b11250(this);
    }
};

struct Visitor_1407f0770 {
    void* vtable;                    
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    ItemArray_1407f0770 items;       
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_142d03810;

void FUN_141b0f450(uint64_t*, int*);

Visitor_1407f0770* FUN_1407f0770(Visitor_1407f0770* visitor, int flags)
{
    visitor->vtable = reinterpret_cast<void**>(&DAT_142d03810);
    visitor->items.Destroy();

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(visitor, false);
    }

    return visitor;
}
}   // namespace f4m_1407f0770

// @f4 0x1407f0800
namespace f4m_1407f0800 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141cf38f0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1407f0800(void* object, uint32_t flags)
{
    FUN_141cf38f0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407f0800

// @f4 0x1407f0860
namespace f4m_1407f0860 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1407f0860(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1407f0860

// @f4 0x1407f08b0
namespace f4m_1407f08b0 {
struct BGSStoryManagerTreeForm;  // BGSStoryManagerTreeForm

// BSTArray<BGSStoryManagerTreeForm*, BSTArrayHeapAllocator>
struct BGSStoryManagerTreeFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSStoryManagerTreeFormPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407f08b0

// @f4 0x1407f0930
namespace f4m_1407f0930 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1407f0930(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1407f0930

// @f4 0x1407f0970
namespace f4m_1407f0970 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1407f0970(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1407f0970

// @f4 0x1407f09b0
namespace f4m_1407f09b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1407f09b0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1407f09b0

// @f4 0x1407f0a40
namespace f4m_1407f0a40 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_1407f0a40(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1407f0a40

// @f4 0x1407f0aa0
namespace f4m_1407f0aa0 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_1407f0aa0(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1407f0aa0

// @f4 0x1407f0b40
namespace f4m_1407f0b40 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1407f0b40(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407f0b40

// @f4 0x1407f0ba0
namespace f4m_1407f0ba0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1407f0ba0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1407f0ba0

// @f4 0x1407f0c30
namespace f4m_1407f0c30 {
// Empty stub: performs no work and returns to the caller.
void __stdcall FUN_1407f0c30() {}
}   // namespace f4m_1407f0c30

// @f4 0x1407f0c40
namespace f4m_1407f0c40 {
// Does nothing (an empty override or callback).
void FUN_1407f0c40()
{
}
}   // namespace f4m_1407f0c40

// @f4 0x1407f0c50
namespace f4m_1407f0c50 {
// Does nothing (an empty override or callback).
void FUN_1407f0c50()
{
}
}   // namespace f4m_1407f0c50

// @f4 0x1407f0c60
namespace f4m_1407f0c60 {
// Reads the 32-bit value the pointer refers to.
int32_t FUN_1407f0c60(const int32_t* value)
{
    return *value;
}
}   // namespace f4m_1407f0c60

// @f4 0x1407f0c70
namespace f4m_1407f0c70 {
// Returns the object pointer it is given.
void* FUN_1407f0c70(void* object)
{
    return object;
}
}   // namespace f4m_1407f0c70

// @f4 0x1407f0c80
namespace f4m_1407f0c80 {
// Returns the object pointer it is given.
void* FUN_1407f0c80(void* object)
{
    return object;
}
}   // namespace f4m_1407f0c80

// @f4 0x1407f0c90
namespace f4m_1407f0c90 {
// Returns the object pointer it is given.
void* FUN_1407f0c90(void* object)
{
    return object;
}
}   // namespace f4m_1407f0c90

// @f4 0x1407f0ca0
namespace f4m_1407f0ca0 {
// Hands back the object pointer it was given.
// src: reasoned name from the returned pointer
void* FUN_1407f0ca0(void* object)
{
    return object;
}
}   // namespace f4m_1407f0ca0

// @f4 0x1407f0cb0
namespace f4m_1407f0cb0 {
// Returns the object it was handed unchanged.
void* FUN_1407f0cb0(void* object)
{
    return object;
}
}   // namespace f4m_1407f0cb0

// @f4 0x1407f0cc0
namespace f4m_1407f0cc0 {
// Returns the object pointer it is given.
void* FUN_1407f0cc0(void* object)
{
    return object;
}
}   // namespace f4m_1407f0cc0

// @f4 0x1407f0cd0
namespace f4m_1407f0cd0 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t FUN_1407f0cd0(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_1407f0cd0

// @f4 0x1407f0ce0
namespace f4m_1407f0ce0 {
// src: reasoned name

extern unsigned char DAT_14374ac30[];

void* FUN_1407f0ce0()
{
    return DAT_14374ac30;
}
}   // namespace f4m_1407f0ce0

// @f4 0x1407f0cf0
namespace f4m_1407f0cf0 {
// src: reasoned name

extern unsigned char DAT_14374ac28[];

void* FUN_1407f0cf0()
{
    return DAT_14374ac28;
}
}   // namespace f4m_1407f0cf0

// @f4 0x1407f0d00
namespace f4m_1407f0d00 {
// src: reasoned name

extern unsigned char DAT_14374ac2c[];

void* FUN_1407f0d00()
{
    return DAT_14374ac2c;
}
}   // namespace f4m_1407f0d00

// @f4 0x1407f0d10
namespace f4m_1407f0d10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1407f0d10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f0d10

// @f4 0x1407f0d20
namespace f4m_1407f0d20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1407f0d20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f0d20

// @f4 0x1407f0d30
namespace f4m_1407f0d30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1407f0d30(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f0d30

// @f4 0x1407f0d40
namespace f4m_1407f0d40 {
// Returns the object it is given unchanged.
void* FUN_1407f0d40(void* self)
{
    return self;
}
}   // namespace f4m_1407f0d40

// @f4 0x1407f0d50
namespace f4m_1407f0d50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1407f0d50(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f0d50

// @f4 0x1407f0d60
namespace f4m_1407f0d60 {
// Returns the object it is given unchanged.
void* FUN_1407f0d60(void* self)
{
    return self;
}
}   // namespace f4m_1407f0d60

// @f4 0x1407f0d70
namespace f4m_1407f0d70 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_1407f0f50(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_1407f0d70();
};

void BSTScatterTable::FUN_1407f0d70() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1407f0f50(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1407f0d70

// @f4 0x1407f0e80
namespace f4m_1407f0e80 {
struct UnkTable_1407f0e80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1407f0e80
{
    uint64_t unk00;
    UnkTable_1407f0e80 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1407ef660(UnkTable_1407f0e80* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1407f0e80(UnkOwner_1407f0e80* owner, uint64_t* key)
{
    UnkTable_1407f0e80* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1407ef660(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1407f0e80

// @f4 0x1407f0ed0
namespace f4m_1407f0ed0 {
uintptr_t FUN_1407ef660(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1407f0ed0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1407ef660(self, a, b, c, scratch);
}
}   // namespace f4m_1407f0ed0

// @f4 0x1407f0ef0
namespace f4m_1407f0ef0 {
struct HashMap_1407f0ef0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1407ef660(HashMap_1407f0ef0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1407f0ef0(HashMap_1407f0ef0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1407ef660(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1407f0ef0

// @f4 0x1407f0f50
namespace f4m_1407f0f50 {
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

extern HashEntry* FUN_1407f0b40(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1407f0f50(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1407f0b40(table, entries);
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
}   // namespace f4m_1407f0f50
