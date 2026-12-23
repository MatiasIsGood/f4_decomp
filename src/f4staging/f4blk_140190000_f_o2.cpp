// src/f4staging/f4blk_140190000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14019f0a0
namespace f4m_14019f0a0 {
struct SearchEntry
{
    void* subject;
    void* owner;
    void* payload;
    void* context;
    uint64_t identifier;
    uint64_t flags;
};

struct SearchCollection
{
    const void* vtable;
    SearchEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

typedef bool (*EntryPredicate)(SearchEntry* entry, void* context);

uint32_t FUN_14019f0a0(SearchCollection* collection, void* context,
                       uint32_t startIndex, EntryPredicate predicate)
{
    const uint32_t count = collection->count;
    const uint32_t invalidIndex = static_cast<uint32_t>(-1);
    uint32_t found = invalidIndex;
    for (uint32_t index = startIndex; index < count && found == invalidIndex; ++index)
    {
        if (predicate(&collection->entries[index], context))
        {
            found = index;
        }
    }
    return found;
}
}   // namespace f4m_14019f0a0

// @f4 0x14019f110
namespace f4m_14019f110 {
int32_t FUN_14019f110(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_14019f110

// @f4 0x14019f160
namespace f4m_14019f160 {
struct PointerArray
{
    const void* allocatorDispatch;
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t FUN_14019f160(void* const& value) const;
};

int32_t PointerArray::FUN_14019f160(void* const& value) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == value)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex;
}
}   // namespace f4m_14019f160

// @f4 0x14019f1b0
namespace f4m_14019f1b0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock14019f1b0 {
    void* items[32];
    PointerBlock14019f1b0* next;
};

struct SegmentIterator14019f1b0 {
    void** current;
    PointerBlock14019f1b0* block;

    SegmentIterator14019f1b0(void** position, PointerBlock14019f1b0* owner) : current(position), block(owner) {}
    SegmentIterator14019f1b0(const SegmentIterator14019f1b0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray14019f1b0 {
    void* unk00;
    PointerBlock14019f1b0* readBlock;
    void* unk10;
    PointerBlock14019f1b0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock14019f1b0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator14019f1b0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator14019f1b0(Normalize(writeCursor), 0)
                                         : SegmentIterator14019f1b0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_14019f1b0(SegmentedPointerArray14019f1b0* array, void* const* value)
{
    int index = 0;
    SegmentIterator14019f1b0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock14019f1b0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_14019f1b0

// @f4 0x14019f290
namespace f4m_14019f290 {
struct Entry_14019f290
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
};

struct Visitor_14019f290
{
    void* a;
    void* b;
    void* c;
};

struct EntryList_14019f290
{
    void* unknown00;            // 0x00
    Entry_14019f290* data;      // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    Entry_14019f290* begin() { return size == 0 ? 0 : data; }
    Entry_14019f290* end() { return size == 0 ? 0 : data + size; }
};

void FUN_14019e4a0(void* a, void* b, uint64_t* field08, void* c, uint64_t* field10);

int FUN_14019f290(EntryList_14019f290* list, Visitor_14019f290* visitor)
{
    Entry_14019f290* it = list->begin();
    Entry_14019f290* last = list->end();
    for (; it != last; ++it)
        FUN_14019e4a0(visitor->a, visitor->b, &it->field08, visitor->c, &it->field10);
    return 1;
}
}   // namespace f4m_14019f290

// @f4 0x14019f310
namespace f4m_14019f310 {
extern uint32_t FUN_14019cf10(uint64_t, uint32_t, uint64_t);
extern uint32_t FUN_140315170(uint64_t, uint32_t);

void FUN_14019f310(int64_t argument1,uint64_t argument2)
{
  char value1;
  uint32_t value2 = 1;
  uint32_t value3 = 0;

  do {
    if (value3 >= *(uint32_t *)(argument1 + 0x198)) {
      return;
    }
    value1 = FUN_140315170((uint64_t)(argument1), (uint32_t)(value3));
    if (value1 != '\0') {
      value2 = FUN_14019cf10((uint64_t)(argument2), (uint32_t)(value3), (uint64_t)((uint64_t)value3 * 0x20 + *(int64_t *)(argument1 + 0x188)));
    }
    value3 = value3 + 1;
  } while (value2 == 1);
  return;
}
}   // namespace f4m_14019f310

// @f4 0x14019f860
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019f860 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_14019f860(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_14019f860
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019f8d0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019f8d0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_14019f8d0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_14019f8d0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019f940
namespace f4m_14019f940 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* FUN_141b10d00(uint32_t* size);
bool FUN_141b10d50(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of 32-byte records taken from a scrap heap.
class RecordScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
RecordScrapArray* FUN_14019f940(RecordScrapArray* array, uint32_t capacity)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    FUN_141b10d00(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    FUN_141b10d50(&array->size, &functor, capacity, 0x20);
    return array;
}
}   // namespace f4m_14019f940

// @f4 0x14019f9b0
namespace f4m_14019f9b0 {
// FUN_14019f9b0: sets up an empty scrap array of 32-byte entries and reserves room for
// a_capacity of them. Returns the array.

class BSTArrayBase
{
public:
    class IAllocatorFunctor
    {
    public:
        virtual bool Allocate(unsigned int a_num, unsigned int a_valueSize);
    };

    unsigned int size;
};

class BSScrapArrayAllocator
{
public:
    void* allocator;
    void* data;
    unsigned int capacity;
};

template <class Allocator>
class BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
{
public:
    BSTArrayAllocatorFunctor(Allocator* a_allocator) : allocator(a_allocator) {}

    virtual bool Allocate(unsigned int a_num, unsigned int a_valueSize);

    Allocator* allocator;
};

void FUN_141b10d00(BSTArrayBase* a_base);
void FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor* a_functor, unsigned int a_capacity,
                   unsigned int a_valueSize);

struct Entry32
{
    unsigned char pad00[0x20];
};

struct ScrapEntry32Array
{
    ScrapEntry32Array* FUN_14019f9b0(unsigned int a_capacity);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

ScrapEntry32Array* ScrapEntry32Array::FUN_14019f9b0(unsigned int a_capacity)
{
    allocator.allocator = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, &functor, a_capacity, sizeof(Entry32));
    return this;
}
}   // namespace f4m_14019f9b0

// @f4 0x14019fa20
namespace f4m_14019fa20 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fa20 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fa20* FUN_14019fa20();
};

extern void FUN_141b10d00(void*);

Cls14019fa20* Cls14019fa20::FUN_14019fa20()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14019fa20

// @f4 0x14019fa50
namespace f4m_14019fa50 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fa50 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fa50* FUN_14019fa50();
};

extern void FUN_141b10d00(void*);

Cls14019fa50* Cls14019fa50::FUN_14019fa50()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14019fa50

// @f4 0x14019fa80
namespace f4m_14019fa80 {
struct ScrapHeap;

class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void* storage;
    uint32_t capacity;
};

struct BSTArrayCount
{
    uint32_t count;
};

template <class Allocator>
struct BSTArrayAllocatorFunctor
{
    virtual bool Reserve(uint32_t count, uint32_t elementSize);
    Allocator* allocator;

    explicit BSTArrayAllocatorFunctor(Allocator* heap) : allocator(heap) {}
};

struct ScrapArray : BSScrapArrayAllocator
{
    BSTArrayCount count;
    ScrapArray* FUN_14019fa80(uint32_t capacity);
};

void FUN_141b10d00(BSTArrayCount* count);
bool FUN_141b10d50(BSTArrayCount* count, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* reserve,
                   uint32_t capacity, uint32_t elementSize);

ScrapArray* ScrapArray::FUN_14019fa80(uint32_t capacity)
{
    heap = 0;
    storage = 0;
    this->capacity = 0;
    FUN_141b10d00(&count);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> reserve(this);
    const uint32_t elementSize = 56;
    FUN_141b10d50(&count, &reserve, capacity, elementSize);
    return this;
}
}   // namespace f4m_14019fa80

// @f4 0x14019faf0
namespace f4m_14019faf0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019faf0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019faf0* FUN_14019faf0();
};

extern void FUN_141b10d00(void*);

Cls14019faf0* Cls14019faf0::FUN_14019faf0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14019faf0

// @f4 0x14019fb20
namespace f4m_14019fb20 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fb20 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fb20* FUN_14019fb20();
};

extern void FUN_141b10d00(void*);

Cls14019fb20* Cls14019fb20::FUN_14019fb20()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14019fb20

// @f4 0x14019fb50
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019fb50 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_14019fb50(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_14019fb50
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fbc0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019fbc0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_14019fbc0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_14019fbc0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fc30
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019fc30 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_14019fc30(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 32);
    return storage;
}
}   // namespace f4m_14019fc30
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fca0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019fca0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_14019fca0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 32);
    return storage;
}
}   // namespace f4m_14019fca0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fd10
namespace f4m_14019fd10 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fd10 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fd10* FUN_14019fd10();
};

extern void FUN_141b10d00(void*);

Cls14019fd10* Cls14019fd10::FUN_14019fd10()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14019fd10

// @f4 0x14019fd40
namespace f4m_14019fd40 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fd40 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fd40* FUN_14019fd40();
};

extern void FUN_141b10d00(void*);

Cls14019fd40* Cls14019fd40::FUN_14019fd40()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14019fd40

// @f4 0x14019fd70
namespace f4m_14019fd70 {
void FUN_141b10d00(void* base);
bool FUN_141b10d50(void* base, void* functor, uint32_t count, uint32_t elemSize);

class BSScrapArrayAllocator {  // src: RTTI
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    void Init() {
        allocator = nullptr;
        data = nullptr;
        capacity = 0;
    }
};

struct BSTArrayBase {  // src: RTTI
    struct IAllocatorFunctor {  // src: RTTI
        virtual bool Allocate(uint32_t count, uint32_t elemSize) = 0;
    };

    uint32_t size;

    void Init() {
        FUN_141b10d00(this);
    }
};

template <typename Allocator>
struct BSTArrayAllocatorFunctor : BSTArrayBase::IAllocatorFunctor {  // src: RTTI
    Allocator* allocator;

    BSTArrayAllocatorFunctor(Allocator* alloc) : allocator(alloc) {}

    virtual bool Allocate(uint32_t, uint32_t) {
        return false;
    }
};

struct Entry56 {  // src: reasoned
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct ScrapArray56 : BSScrapArrayAllocator, BSTArrayBase {  // src: reasoned
    ScrapArray56* FUN_14019fd70(uint32_t count);  // src: reasoned
};

ScrapArray56* ScrapArray56::FUN_14019fd70(uint32_t count) {
    BSScrapArrayAllocator::Init();
    BSTArrayBase::Init();
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(static_cast<BSTArrayBase*>(this), &functor, count, sizeof(Entry56));
    return this;
}
}   // namespace f4m_14019fd70

// @f4 0x14019fde0
namespace f4m_14019fde0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fde0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fde0* FUN_14019fde0();
};

extern void FUN_141b10d00(void*);

Cls14019fde0* Cls14019fde0::FUN_14019fde0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14019fde0

// @f4 0x14019fe10
namespace f4m_14019fe10 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fe10 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fe10* FUN_14019fe10();
};

extern void FUN_141b10d00(void*);

Cls14019fe10* Cls14019fe10::FUN_14019fe10()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14019fe10

// @f4 0x14019ffd0
namespace f4m_14019ffd0 {
struct Target {
    uint8_t pad0[0xe0];
    void* handle;
};

struct Info {
    void* a;
    Target* target;
    void* c;
    uint32_t d;
    uint8_t pad1c[0x4];
    void* e;
    uint8_t flag28;
    uint8_t flag29;
    uint8_t flag2a;
};

extern "C" bool FUN_14047c9a0(Target* t);
extern "C" bool FUN_1403152e0(Target* t);

Info* FUN_14019ffd0(Info* self, void* a, void* c, uint32_t d, uint8_t f1, uint8_t f2, uint8_t f3, Target* target, void* e)
{
    self->e = e;
    self->a = a;
    self->flag29 = f3;
    self->target = target;
    self->c = c;
    self->d = d;
    self->flag28 = 0;
    self->flag2a = f1;
    void* handle = FUN_14047c9a0(target) ? target->handle : 0;
    if (f2 && handle && FUN_1403152e0(target))
    {
        self->flag28 = 1;
        return self;
    }
    self->flag28 = 0;
    return self;
}
}   // namespace f4m_14019ffd0
