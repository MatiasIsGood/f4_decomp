// src/f4staging/f4blk_140c90000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140c96090
namespace f4m_140c96090 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140c95500(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140c9d7f0(Object* object);

// Retries an operation until it succeeds.
void FUN_140c96090(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140c95500(object, object->field_20, value, id, arg, extra))
        FUN_140c9d7f0(object);
}
}   // namespace f4m_140c96090

// @f4 0x140c96120
namespace f4m_140c96120 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140c9d900(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140c95670(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140c96120(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c95670(table, table->entries, keyHash, key, value, extra)) {
        FUN_140c9d900(table);
    }
}
}   // namespace f4m_140c96120

// @f4 0x140c961b0
namespace f4m_140c961b0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140c9da10(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140c957a0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140c961b0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c957a0(table, table->entries, keyHash, key, value, extra)) {
        FUN_140c9da10(table);
    }
}
}   // namespace f4m_140c961b0

// @f4 0x140c96240
namespace f4m_140c96240 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140c9db20(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140c95910(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140c96240(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c95910(table, table->entries, keyHash, key, value, extra)) {
        FUN_140c9db20(table);
    }
}
}   // namespace f4m_140c96240

// @f4 0x140c962d0
namespace f4m_140c962d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140c9dbf0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140c95a80(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140c962d0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c95a80(table, table->entries, keyHash, key, value, extra)) {
        FUN_140c9dbf0(table);
    }
}
}   // namespace f4m_140c962d0

// @f4 0x140c96360
namespace f4m_140c96360 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140c95bf0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140c9dd00(Object* object);

// Retries an operation until it succeeds.
void FUN_140c96360(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140c95bf0(object, object->field_20, value, id, arg, extra))
        FUN_140c9dd00(object);
}
}   // namespace f4m_140c96360

// @f4 0x140c963f0
namespace f4m_140c963f0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140c95dd0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140c9de10(Object* object);

// Retries an operation until it succeeds.
void FUN_140c963f0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140c95dd0(object, object->field_20, value, id, arg, extra))
        FUN_140c9de10(object);
}
}   // namespace f4m_140c963f0

// @f4 0x140c96480
namespace f4m_140c96480 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140c95f60(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140c9df20(Object* object);

// Retries an operation until it succeeds.
void FUN_140c96480(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140c95f60(object, object->field_20, value, id, arg, extra))
        FUN_140c9df20(object);
}
}   // namespace f4m_140c96480

// @f4 0x140c96510
namespace f4m_140c96510 {
extern uint16_t DAT_145a6b0e0;
extern uint16_t DAT_145a6b0e4;
void FUN_140c92600(void* target, uint16_t value, uint16_t extra);

void FUN_140c96510(uint16_t* current, uint16_t value, void* target)
{
    if (*current != value)
    {
        uint16_t extra = value > *current ? DAT_145a6b0e0 : DAT_145a6b0e4;
        FUN_140c92600(target, value, extra);
        *current = value;
    }
}
}   // namespace f4m_140c96510

// @f4 0x140c96560
namespace f4m_140c96560 {
extern "C" uint16_t DAT_145a6b0e0;
extern "C" uint16_t DAT_145a6b0e4;
extern "C" void FUN_140c927c0(void* self, uint16_t value, uint16_t limit);

extern "C" void FUN_140c96560(uint16_t* self, uint16_t value, void* arg)
{
    uint16_t current = *self;
    if (current != value) {
        uint16_t limit = DAT_145a6b0e4;
        if (value > current) {
            limit = DAT_145a6b0e0;
        }
        FUN_140c927c0(arg, value, limit);
        *self = value;
    }
}
}   // namespace f4m_140c96560

// @f4 0x140c965b0
namespace f4m_140c965b0 {
extern uint16_t DAT_145a6b0e0;   // id used when the value rises
extern uint16_t DAT_145a6b0e4;   // id used when the value falls
extern char DAT_143787e60;

struct Notifier_140c965b0
{
    void* handle;

    void FUN_141aee0e0(void* source);                                 // binds to the source
    void FUN_141aee2b0(void* unused, uint32_t value, uint32_t id);    // sends the change
};

// Sets the 16-bit value; a change is reported with the rising or falling id.
void FUN_140c965b0(uint16_t* current, uint16_t value)
{
    if (*current == value)
        return;
    uint16_t id = value > *current ? DAT_145a6b0e0 : DAT_145a6b0e4;
    Notifier_140c965b0 notifier;
    notifier.FUN_141aee0e0(&DAT_143787e60);
    notifier.FUN_141aee2b0(0, value, id);
    *current = value;
}
}   // namespace f4m_140c965b0

// @f4 0x140c96620
namespace f4m_140c96620 {
extern uint16_t DAT_145a6b0e0;
extern uint16_t DAT_145a6b0e4;
uint64_t FUN_14082fc50(void);
void FUN_141aee0e0(uint64_t, uint64_t);
void FUN_141aee2b0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_140c96620(uint16_t *arg1,uint16_t arg2)
{
  int64_t value1;
  uint16_t value2;
  uint8_t value3 [8];
  
  if (*arg1 != arg2) {
    value2 = DAT_145a6b0e4;
    if (arg2 > *arg1) {
      value2 = DAT_145a6b0e0;
    }
    value1 = FUN_14082fc50();
    if ((value1 != 0) && (value1 + 0x30 != 0)) {
      FUN_141aee0e0((uint64_t)(value3), (uint64_t)(value1 + 0x30));
      FUN_141aee2b0((uint64_t)(value3), (uint64_t)(0), (uint64_t)(arg2), (uint64_t)(value2));
    }
    *arg1 = arg2;
  }
  return;
}
}   // namespace f4m_140c96620

// @f4 0x140c96720
namespace f4m_140c96720 {
void FUN_141b10d00(void*);

void* FUN_140c96720(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_140c96720

// @f4 0x140c96750
namespace f4m_140c96750 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140c96750(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140c96750

// @f4 0x140c96770
namespace f4m_140c96770 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_140c96770(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_140c96770

// @f4 0x140c967d0
namespace f4m_140c967d0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_140c967d0(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140c967d0

// @f4 0x140c968c0
namespace f4m_140c968c0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_140c968c0(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_140c968c0

// @f4 0x140c96920
namespace f4m_140c96920 {
// Internal helpers of the array/allocator pair, called by placeholder address.
extern "C" {
void FUN_141b10fd0(void* base);
void FUN_141b10d00(void* allocator);
bool FUN_141b10d50(void* allocator, BSTArrayBase::IAllocatorFunctor& functor,
                   uint32_t count, uint32_t itemSize);
}

// Layout of the array object: the base fields precede the embedded allocator.
struct HeapArrayObject {
    uint32_t size;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    BSTArrayHeapAllocator allocator;
};

// src: unknown; the name is a placeholder for 0x140c96920.
void* FUN_140c96920(void* array, uint32_t count)
{
    HeapArrayObject* self = (HeapArrayObject*)array;
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->allocator);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(
        (BSTArrayHeapAllocator*)self);
    FUN_141b10d50(&self->allocator, functor, count, sizeof(BSTArrayHeapAllocator));
    return self;
}
}   // namespace f4m_140c96920

// @f4 0x140c96a20
namespace f4m_140c96a20 {
void FUN_140c96d90(void* apThis);

void* FUN_140c96a20(void* apThis)
{
	FUN_140c96d90(apThis);
	return apThis;
}
}   // namespace f4m_140c96a20

// @f4 0x140c96b70
namespace f4m_140c96b70 {
void FUN_140c96d90(void*);

void* FUN_140c96b70(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140c96d90(ptr);
    return apArg1;
}
}   // namespace f4m_140c96b70

// @f4 0x140c96bf0
namespace f4m_140c96bf0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_140c96bf0(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_140c96bf0

// @f4 0x140c96d90
namespace f4m_140c96d90 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1437881fc;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_140c96d90 {
    uint64_t payload[2];
    ScrapEntry_140c96d90* next;
};

struct ScrapStorage_140c96d90 {
    ScrapHeap* heap;
    ScrapEntry_140c96d90* entries;

    ScrapStorage_140c96d90() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_140c96d90 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_140c96d90 storage;

    void ClearEntries() {
        ScrapEntry_140c96d90* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_140c96d90(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_140c96d90(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_140c96d90::ScrapTable_140c96d90(uint32_t initialSize)
    : capacity(CalcPow2Cap_140c96d90(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1437881fc),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_140c96d90*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_140c96d90), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_140c96d90
