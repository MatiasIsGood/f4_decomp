// src/f4staging/f4blk_1424b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>

// @f4 0x1424bd020
namespace f4m_1424bd020 {
extern "C" void FUN_142510070(void* elem, void* dst);

uint8_t FUN_1424bd020(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            FUN_142510070(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 16;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424bd020

// @f4 0x1424bd080
namespace f4m_1424bd080 {
// Source object whose fifth virtual method prepares a destination for the elements.
struct SourceObject {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void prepare(uint32_t count) = 0;
};

// Array of 12-byte elements: data pointer, capacity and element count.
struct ElementArray {
    void* data;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t count;
};

extern "C" void FUN_14255afc0(void* element, SourceObject* source);

// FUN_1424bd080: prepares the source for count elements, then constructs each element.
bool FUN_1424bd080(SourceObject* source, ElementArray* elements) {
    uint32_t count = elements->count;
    source->prepare(count);
    for (uint32_t i = 0; i < count; ++i) {
        FUN_14255afc0(static_cast<char*>(elements->data) + i * 12, source);
    }
    return true;
}
}   // namespace f4m_1424bd080

// @f4 0x1424bd0f0
namespace f4m_1424bd0f0 {
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(uint32_t count) = 0;
};

struct ItemList
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void FUN_1424f9e90(void** entry, Object* object);

bool FUN_1424bd0f0(Object* object, ItemList* list)
{
    uint32_t count = list->count;
    object->unknown020(count);
    for (uint32_t i = 0; i < count; ++i)
        FUN_1424f9e90(&list->entries[i], object);
    return true;
}
}   // namespace f4m_1424bd0f0

// @f4 0x1424bd160
namespace f4m_1424bd160 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1424bd160(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1424bd160

// @f4 0x1424bd180
namespace f4m_1424bd180 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424bd180: construct the array allocator and base, then return it.
void* FUN_1424bd180(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424bd180

// @f4 0x1424bd1a0
namespace f4m_1424bd1a0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424bd1a0: construct the array allocator and base, then return it.
void* FUN_1424bd1a0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424bd1a0

// @f4 0x1424bd1c0
namespace f4m_1424bd1c0 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

struct DynamicArray
{
    ArrayStorage storage;
    ArraySize size;

    DynamicArray* FUN_1424bd1c0();
};

ArrayStorage* FUN_141b10fd0(ArrayStorage* storage);
ArraySize* FUN_141b10d00(ArraySize* size);

DynamicArray* DynamicArray::FUN_1424bd1c0()
{
    FUN_141b10fd0(&storage);
    FUN_141b10d00(&size);
    return this;
}
}   // namespace f4m_1424bd1c0

// @f4 0x1424bd1e0
namespace f4m_1424bd1e0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424bd1e0: construct the array allocator and base, then return it.
void* FUN_1424bd1e0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424bd1e0

// @f4 0x1424bd200
namespace f4m_1424bd200 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424bd200: construct the array allocator and base, then return it.
void* FUN_1424bd200(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424bd200

// @f4 0x1424bd220
namespace f4m_1424bd220 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424bd220: construct the array allocator and base, then return it.
void* FUN_1424bd220(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424bd220

// @f4 0x1424bd240
namespace f4m_1424bd240 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424bd240: construct the array allocator and base, then return it.
void* FUN_1424bd240(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424bd240

// @f4 0x1424bd260
namespace f4m_1424bd260 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424bd260: construct the array allocator and base, then return it.
void* FUN_1424bd260(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424bd260

// @f4 0x1424bd280
namespace f4m_1424bd280 {
// FUN_141b13830: base subobject constructor (stores an allocator at offset 0).
extern "C" void FUN_141b13830(void* self);

// FUN_141b138a0: allocates a block via the object's allocator (src: call graph).
extern "C" void* FUN_141b138a0(void* self, uint32_t count);

struct AllocBlock {
    char pad00[0x18];
    void* field18;
    char pad20[0x50];
    uint32_t field70;
};

struct TargetObject {
    void* allocator;
    uint32_t field08;
    uint32_t field0C;
    AllocBlock* field10;
    void* field18;
};

// FUN_1424bd280: constructor of an object owning an allocated block.
TargetObject* FUN_1424bd280(TargetObject* self)
{
    FUN_141b13830(self);
    self->field0C = 10;
    self->field08 = 0;
    self->field10 = 0;
    self->field18 = 0;
    AllocBlock* block = (AllocBlock*)FUN_141b138a0(self, 0x80);
    block->field70 = 0;
    block->field18 = 0;
    self->field10 = block;
    return self;
}
}   // namespace f4m_1424bd280

// @f4 0x1424bd2d0
namespace f4m_1424bd2d0 {
struct Heap;
struct ScratchBlock
{
    size_t capacity;
    void* begin;
    void* end;
    ScratchBlock* next;
    uint8_t storage[0x50];
    uint32_t used;
};

struct ScratchAllocator
{
    Heap* heap;
    uint32_t allocationCount;
    uint32_t growthLimit;
    ScratchBlock* first;
    ScratchBlock* last;
};

ScratchAllocator* FUN_141b13830(ScratchAllocator* allocator);
ScratchBlock* FUN_141b138a0(ScratchAllocator* allocator, uint32_t size);

ScratchAllocator* FUN_1424bd2d0(ScratchAllocator* allocator)
{
    FUN_141b13830(allocator);
    allocator->growthLimit = 10;
    allocator->allocationCount = 0;
    allocator->first = 0;
    allocator->last = 0;
    ScratchBlock* block = FUN_141b138a0(allocator, 0x80);
    block->used = 0;
    block->next = 0;
    allocator->first = block;
    return allocator;
}
}   // namespace f4m_1424bd2d0

// @f4 0x1424bd380
namespace f4m_1424bd380 {
void FUN_1424bd690(void* apThis);

void* FUN_1424bd380(void* apThis)
{
	FUN_1424bd690(apThis);
	return apThis;
}
}   // namespace f4m_1424bd380

// @f4 0x1424bd420
namespace f4m_1424bd420 {
struct Result
{
    uint8_t unknown000[0x18];
    void* unknown018;
    uint8_t unknown020[0x50];
    uint32_t unknown070;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_1424bd420(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 0xa;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown070 = 0;
    result->unknown018 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1424bd420

// @f4 0x1424bd470
namespace f4m_1424bd470 {
void FUN_1424bd690(void*);

void* FUN_1424bd470(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1424bd690(ptr);
    return apArg1;
}
}   // namespace f4m_1424bd470

// @f4 0x1424bd4d0
namespace f4m_1424bd4d0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1424bd4d0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1424bd4d0

// @f4 0x1424bd530
namespace f4m_1424bd530 {
void FUN_1424bd5b0(void* apThis);

void* FUN_1424bd530(void* apThis)
{
	FUN_1424bd5b0(apThis);
	return apThis;
}
}   // namespace f4m_1424bd530

// @f4 0x1424bd5b0
namespace f4m_1424bd5b0 {
struct HashEntry
{
    uint64_t key;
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

extern char DAT_1438a3a90;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(void* heap, int* state);
extern void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* FUN_1424bd5b0(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&DAT_1438a3a90);
    HashEntry* entries;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<HashEntry*>(FUN_141b0efd0(&DAT_1438cc980, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace f4m_1424bd5b0

// @f4 0x1424bd690
namespace f4m_1424bd690 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438a3a8c;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_1424bd690 {
    uint64_t payload[1];
    ScrapEntry_1424bd690* next;
};

struct ScrapStorage_1424bd690 {
    ScrapHeap* heap;
    ScrapEntry_1424bd690* entries;

    ScrapStorage_1424bd690() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_1424bd690 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_1424bd690 storage;

    void ClearEntries() {
        ScrapEntry_1424bd690* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x10)
    ScrapTable_1424bd690(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_1424bd690(uint32_t initialSize) {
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

ScrapTable_1424bd690::ScrapTable_1424bd690(uint32_t initialSize)
    : capacity(CalcPow2Cap_1424bd690(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438a3a8c),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_1424bd690*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_1424bd690), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_1424bd690

// @f4 0x1424bd940
namespace f4m_1424bd940 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1424bd940(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1424bd940

// @f4 0x1424bd980
namespace f4m_1424bd980 {
void FUN_1424bd690(void*);

void* FUN_1424bd980(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1424bd690(ptr);
    return apArg1;
}
}   // namespace f4m_1424bd980

// @f4 0x1424bd9a0
namespace f4m_1424bd9a0 {
struct Result
{
    uint8_t unknown000[0x18];
    void* unknown018;
    uint8_t unknown020[0x50];
    uint32_t unknown070;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_1424bd9a0(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 0xa;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown070 = 0;
    result->unknown018 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1424bd9a0

// @f4 0x1424bd9f0
namespace f4m_1424bd9f0 {
void FUN_1424bd5b0(void*);

void* FUN_1424bd9f0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1424bd5b0(ptr);
    return apArg1;
}
}   // namespace f4m_1424bd9f0

// @f4 0x1424bda10
namespace f4m_1424bda10 {
void FUN_1424bd5b0(void*);

void* FUN_1424bda10(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1424bd5b0(ptr);
    return apArg1;
}
}   // namespace f4m_1424bda10

// @f4 0x1424bdb60
namespace f4m_1424bdb60 {
class Object_1424bdb60
{
public:
    void* data;
    uint32_t capacity;
};

struct Result_1424bdb60
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase base;
};

struct Source_1424bdb60
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t begin;
    uint32_t end;
};

extern uint8_t DAT_142c49db8;

void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* reserve, uint32_t capacity, uint32_t elementSize);
void FUN_1424baca0(void*,void**);

Result_1424bdb60* FUN_1424bdb60(Result_1424bdb60* result, Source_1424bdb60* source)
{
    Source_1424bdb60* range = (Source_1424bdb60*)((uint8_t*)source + 8);
    uint32_t count = source->end - range->begin;

    result->unk00 = 0;
    result->unk08 = 0;
    result->unk10 = 0;

    FUN_141b10d00(&result->base);

    BSTArrayAllocatorFunctor<Object_1424bdb60> reserve((Object_1424bdb60*)result);
    *(void**)&reserve = &DAT_142c49db8;
    FUN_141b10d50(&result->base, &reserve, count, 2);

    Result_1424bdb60* temp = result;
    FUN_1424baca0((void*)range, (void**)&temp);

    return result;
}
}   // namespace f4m_1424bdb60

// @f4 0x1424bdc50
namespace f4m_1424bdc50 {
// A reference-counted object that deletes itself on the last release; the class is not identified yet.
class Unknown1424bdc50Object
{
public:
    virtual ~Unknown1424bdc50Object();

    long refCount;
};

// The reference-count policy of BSTSmartPointer for objects that count their own references.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount
{
};

// A counted reference to an object, released through its policy.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    T* object;
};

// An element of the array; its fields are not identified yet.
struct BSNavmeshClosedDoorInfo
{
    BSTSmartPointer<Unknown1424bdc50Object> unk00;
    uint64_t unk08;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1424bdc50
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

template BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_1424bdc50

// @f4 0x1424bdcd0
namespace f4m_1424bdcd0 {
struct BSNavmeshEdgeExtraInfo;  // BSNavmeshEdgeExtraInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>
struct BSNavmeshEdgeExtraInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1424bdcd0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshEdgeExtraInfoArray::FUN_1424bdcd0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1424bdcd0

// @f4 0x1424bdd10
namespace f4m_1424bdd10 {
struct BSNavmeshTriangle;  // BSNavmeshTriangle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1424bdd10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshTriangleArray::FUN_1424bdd10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1424bdd10

// @f4 0x1424bdd50
namespace f4m_1424bdd50 {
// A reference-counted object that deletes itself on the last release; the class is not identified yet.
class Unknown1424bdd50Object
{
public:
    virtual ~Unknown1424bdd50Object();

    long refCount;
};

// The reference-count policy of BSTSmartPointer for objects that count their own references.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount
{
};

// A counted reference to an object, released through its policy.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    T* object;
};

// An element of the array; its fields are not identified yet.
struct BSNavmeshTriangleDoorPortal
{
    BSTSmartPointer<Unknown1424bdd50Object> unk00;
    uint64_t unk08;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1424bdd50
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

template BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_1424bdd50

// @f4 0x1424bddd0
namespace f4m_1424bddd0 {
struct BSNavmeshVertex;  // BSNavmeshVertex
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1424bddd0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshVertexArray::FUN_1424bddd0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1424bddd0

// @f4 0x1424bde10
namespace f4m_1424bde10 {
struct BSNavmeshWaypoint;  // BSNavmeshWaypoint
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>
struct BSNavmeshWaypointArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1424bde10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshWaypointArray::FUN_1424bde10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1424bde10

// @f4 0x1424bde50
namespace f4m_1424bde50 {
struct BSNavmesh_DisabledLink;  // BSNavmesh::DisabledLink
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>
struct BSNavmesh_DisabledLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1424bde50();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmesh_DisabledLinkArray::FUN_1424bde50()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1424bde50

// @f4 0x1424bde90
namespace f4m_1424bde90 {
struct RefBase_1424bde90 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1424bde90 { RefBase_1424bde90* obj; };

struct ScrapArr_1424bde90 {
    Elem_1424bde90* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1424bde90();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1424bde90::FUN_1424bde90() {
    Elem_1424bde90* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_1424bde90

// @f4 0x1424bdf00
namespace f4m_1424bdf00 {
struct BSNavmeshCoverEdge;  // BSNavmeshCoverEdge
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>
struct BSNavmeshCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1424bdf00();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshCoverEdgeArray::FUN_1424bdf00()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1424bdf00

// @f4 0x1424bdf50
namespace f4m_1424bdf50 {
struct Node_1424bdf50 {
    uint8_t unk00[0x18];
    union {
        void* children[11];
        Node_1424bdf50* next;
    };
    uint32_t count;
};

struct Tree_1424bdf50;
extern "C" void FUN_1424b9cd0(Tree_1424bdf50* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_1424bdf50* self, void* node);
extern "C" void FUN_141b13890(Tree_1424bdf50* self);

struct Tree_1424bdf50 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1424bdf50* root;
    Node_1424bdf50* freeList;

    void FUN_1424bdf50();
};

void Tree_1424bdf50::FUN_1424bdf50() {
    Node_1424bdf50* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_1424b9cd0(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_1424b9cd0(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 10;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1424bdf50* cur = freeList; cur != nullptr; ) {
        Node_1424bdf50* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_1424bdf50
