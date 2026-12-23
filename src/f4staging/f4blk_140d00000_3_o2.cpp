// src/f4staging/f4blk_140d00000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <string.h>
#include <cstdint>

// @f4 0x140d031c0
namespace f4m_140d031c0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140d02e60(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140d058a0(Object* object);

// Retries an operation until it succeeds.
void FUN_140d031c0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140d02e60(object, object->field_20, value, id, arg, extra))
        FUN_140d058a0(object);
}
}   // namespace f4m_140d031c0

// @f4 0x140d03250
namespace f4m_140d03250 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140d05970(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140d03010(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140d03250(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140d03010(table, table->entries, keyHash, key, value, extra)) {
        FUN_140d05970(table);
    }
}
}   // namespace f4m_140d03250

// @f4 0x140d032f0
namespace f4m_140d032f0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BGSSaveLoadBaseObjectStats>: a BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>.
class BGSSaveLoadBaseObjectStatsScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSSaveLoadBaseObjectStatsScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSSaveLoadBaseObjectStatsScrapArray* BGSSaveLoadBaseObjectStatsScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 24  /* sizeof(BGSSaveLoadBaseObjectStats) */);
    return this;
}
}   // namespace f4m_140d032f0

// @f4 0x140d033c0
namespace f4m_140d033c0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayForCByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0xc);
    return fields;
}
}   // namespace f4m_140d033c0

// @f4 0x140d03420
namespace f4m_140d03420 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>
class BGSSaveLoadBaseObjectStatsScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSSaveLoadBaseObjectStatsScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSSaveLoadBaseObjectStatsScrapBSTArray* BGSSaveLoadBaseObjectStatsScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 24  /* sizeof(BGSSaveLoadBaseObjectStats) */);
    return this;
}
}   // namespace f4m_140d03420

// @f4 0x140d034b0
namespace f4m_140d034b0 {
extern const char DAT_14378a010[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_140d034b0(Entry* entry)
{
    entry->field_10 = DAT_14378a010;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140d034b0

// @f4 0x140d03530
namespace f4m_140d03530 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14378a010;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_140d03530(InitObject* self)
{
    self->vtable = &DAT_14378a010;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140d03530

// @f4 0x140d035d0
namespace f4m_140d035d0 {
extern const char DAT_14378a010[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_140d035d0(Entry* entry)
{
    entry->field_10 = DAT_14378a010;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140d035d0

// @f4 0x140d03710
namespace f4m_140d03710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_140d03710(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140d03710

// @f4 0x140d03750
namespace f4m_140d03750 {
// The two handles the object takes from the database.
struct DatabaseHandles_140d03750
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_140d03750
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_140d03750 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14378a010;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_140d03750* FUN_140d03750(InitObject_140d03750* self)
{
    self->vtable = &DAT_14378a010;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_140d03750 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140d03750

// @f4 0x140d037b0
namespace f4m_140d037b0 {
// NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*> constructor.  The two vtables below are the
// NiTMapBase and NiTMap vtables of this instantiation (src: RTTI / vtable names).
extern void* DAT_142d386b8;
extern void* DAT_142d386f8;

void* FUN_141b3d6c0(uint32_t size);

struct NiTMapImpl {
    void* vtable;
    uint32_t bucketCount;
    uint32_t padding;
    void* buckets;
    uint32_t itemCount;
};

// src: RTTI vtable symbols of NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>.
NiTMapImpl* FUN_140d037b0(NiTMapImpl* self, uint32_t count) {
    self->vtable = &DAT_142d386b8;
    self->bucketCount = count;
    self->itemCount = 0;
    self->buckets = FUN_141b3d6c0(count * 8);
    memset(self->buckets, 0, (size_t)self->bucketCount * 8);
    self->vtable = &DAT_142d386f8;
    return self;
}
}   // namespace f4m_140d037b0

// @f4 0x140d03810
namespace f4m_140d03810 {
extern "C" void *FUN_141b3d6c0(unsigned int bytes);
extern "C" char DAT_142d386b8;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *FUN_140d03810(unsigned int buckets_);
};

MapStub *MapStub::FUN_140d03810(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142d386b8;
    this->size = 0;

    void *table = FUN_141b3d6c0(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_140d03810

// @f4 0x140d038f0
namespace f4m_140d038f0 {
// The two handles the object takes from the database.
struct DatabaseHandles_140d038f0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_140d038f0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_140d038f0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14378a010;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_140d038f0* FUN_140d038f0(InitObject_140d038f0* self)
{
    self->vtable = &DAT_14378a010;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_140d038f0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140d038f0

// @f4 0x140d039a0
namespace f4m_140d039a0 {
class ScrapHeap {
public:
    void* FUN_141b13f70(size_t size, uint32_t alignment);
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct ScrapBuffer {
    __forceinline explicit ScrapBuffer(uint32_t capacity)
        : data(GetMemoryManager()->GetThreadScrapHeap()->FUN_141b13f70(capacity, 8)), capacity(capacity), size(0) {}

    ScrapBuffer* FUN_140d039a0(uint32_t capacity);

    void* data;
    uint32_t capacity;
    uint32_t size;
};

// Constructs the buffer in place on the thread's scrap heap.
ScrapBuffer* ScrapBuffer::FUN_140d039a0(uint32_t capacity) {
    this->ScrapBuffer::ScrapBuffer(capacity);
    return this;
}
}   // namespace f4m_140d039a0

// @f4 0x140d03a10
namespace f4m_140d03a10 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* self, uint32_t count, uint32_t size);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140d03a10 {
    void* data;
    uint64_t count;
};

extern "C" Cls_140d03a10* FUN_140d03a10(Cls_140d03a10* self)
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* alloc = FUN_141b0e470(&DAT_1438cc980);
    void* mem = FUN_141b13f70(alloc, 0x41720, 8);
    self->count = 0x41720;
    self->data = mem;
    return self;
}
}   // namespace f4m_140d03a10

// @f4 0x140d03a70
namespace f4m_140d03a70 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* self, uint32_t count, uint32_t size);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140d03a70 {
    void* data;
    uint64_t count;
};

extern "C" Cls_140d03a70* FUN_140d03a70(Cls_140d03a70* self)
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    void* result = FUN_141b13f70(heap, 0x9be8, 8);
    self->count = 0x9be8;
    self->data = result;
    return self;
}
}   // namespace f4m_140d03a70

// @f4 0x140d03ad0
namespace f4m_140d03ad0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140d03ad0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140d03ad0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140d03ad0

// @f4 0x140d03b00
namespace f4m_140d03b00 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_140d03b00(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_140d03b00(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140d03b00

// @f4 0x140d03ba0
namespace f4m_140d03ba0 {
struct BGSChangeFlagStats;  // BGSChangeFlagStats
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>
struct BGSChangeFlagStatsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d03ba0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSChangeFlagStatsArray::FUN_140d03ba0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d03ba0

// @f4 0x140d03be0
namespace f4m_140d03be0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140d03be0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140d03be0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140d03be0

// @f4 0x140d03c70
namespace f4m_140d03c70 {
struct Object_140d03c70
{
    uint64_t key;                 
    uint64_t value;               
    uint64_t unk10;               
    Object_140d03c70* next;        
};

struct Owner_140d03c70
{
    uint32_t unk00;               
    uint32_t count;               
    uint32_t unk08;               
    uint32_t unk0c;               
    uint64_t unk10;               
    void* allocator;              
    Object_140d03c70* buckets;     
};

void FUN_140d05800(Object_140d03c70* entry, uint64_t* value);
void FUN_141b14580(void* allocator, void* block);

void FUN_140d03c70(Owner_140d03c70* owner)
{
    Object_140d03c70* entry = owner->buckets;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_140d05800(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(owner->allocator, owner->buckets);
        owner->count = 0;
        owner->unk08 = 0;
        owner->buckets = 0;
        owner->unk0c = 0;
    } else {
        owner->count = 0;
        owner->unk08 = 0;
        owner->unk0c = 0;
    }
}
}   // namespace f4m_140d03c70

// @f4 0x140d03d10
namespace f4m_140d03d10 {
extern "C" {
void FUN_140d05810(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_140d03d10(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 32)) {
                FUN_140d05810(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 32) = nullptr;
            }
            entries += 40;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_140d03d10

// @f4 0x140d03e40
namespace f4m_140d03e40 {
// NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142d386f8[];
extern const void* const DAT_142d386b8[];
// RemoveAll of this map type
void FUN_140d05bc0(NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData* map);
// NiFree
void FUN_141b3d920(void* memory);

// src: RTTI: destructor of NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*> (NiTMapBase destructor inlined)
void DestroyNiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData(NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData* map)
{
    map->vtable = DAT_142d386f8;
    FUN_140d05bc0(map);
    map->vtable = DAT_142d386b8;
    FUN_140d05bc0(map);
    FUN_141b3d920(map->m_ppkHashTable);
}
}   // namespace f4m_140d03e40

// @f4 0x140d03e80
namespace f4m_140d03e80 {
void FUN_140d05bc0(char*);
void FUN_141b3d920(char*);
extern char DAT_142d386b8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d03e80(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d386b8;
    FUN_140d05bc0(arg0);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    FUN_141b3d920(value2);
}
}   // namespace f4m_140d03e80

// @f4 0x140d03f10
namespace f4m_140d03f10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_140d03f10(void* const* storage)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, *storage);
}
}   // namespace f4m_140d03f10

// @f4 0x140d03f60
namespace f4m_140d03f60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_140d03f60(void* const* storage)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, *storage);
}
}   // namespace f4m_140d03f60

// @f4 0x140d03fb0
namespace f4m_140d03fb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_140d03fb0(void* const* storage)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, *storage);
}
}   // namespace f4m_140d03fb0
