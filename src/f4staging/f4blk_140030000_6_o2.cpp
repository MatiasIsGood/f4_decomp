// src/f4staging/f4blk_140030000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>

// @f4 0x1400360a0
namespace f4m_1400360a0 {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[8];
        Entry* next;
    };

    Entry* FUN_1400360a0(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::FUN_1400360a0(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1400360a0

// @f4 0x1400360f0
namespace f4m_1400360f0 {
struct Entry_1400360f0 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
};

Entry_1400360f0* FUN_1400360f0(Entry_1400360f0* base, uint32_t index, uint8_t flag)
{
    uint32_t combined = (index << 1) | flag;
    return (Entry_1400360f0*)((uint8_t*)base + ((uint64_t)combined * 48));
}
}   // namespace f4m_1400360f0

// @f4 0x140036110
namespace f4m_140036110 {
struct Entry_140036110 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
};

Entry_140036110* FUN_140036110(Entry_140036110* base, uint32_t index, uint8_t flag)
{
    uint32_t combined = (index << 1) | flag;
    return (Entry_140036110*)((uint8_t*)base + ((uint64_t)combined * 48));
}
}   // namespace f4m_140036110

// @f4 0x140036130
namespace f4m_140036130 {
void FUN_141b107a0(void*, uint32_t, int);
uint32_t FUN_140036130(void*, uint32_t* p)
{
    uint32_t out;
    FUN_141b107a0(&out, *p, 0);
    return out;
}
}   // namespace f4m_140036130

// @f4 0x1400361b0
namespace f4m_1400361b0 {
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator;

extern "C" void FUN_141b10d50(
    BSTArrayBase* array,
    BSTArrayBase::IAllocatorFunctor& allocator,
    uint32_t count,
    uint32_t itemSize);

// src: BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> vtable.
void UpdateSmallArray8(BSTSmallArrayHeapAllocator<8>* allocator, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> functor(allocator);
    BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(
        reinterpret_cast<unsigned char*>(allocator) + 0x10);
    FUN_141b10d50(array, functor, count, 8);
}
}   // namespace f4m_1400361b0

// @f4 0x1400361f0
namespace f4m_1400361f0 {
class BSScrapArrayAllocator {};
uint32_t FUN_141b10d50(void*, void*, uint32_t, uint32_t);
struct S { uint64_t f0; uint32_t f8; uint32_t f12; uint32_t count; uint32_t pad; BSTArrayBase array; };
uint32_t FUN_1400361f0(S* self, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f((BSScrapArrayAllocator*)self);
    return FUN_141b10d50((char*)self + 0x18, &f, count, 8);
}
}   // namespace f4m_1400361f0

// @f4 0x140036250
namespace f4m_140036250 {
void FUN_140036250(char* self, uint32_t a, uint32_t b, uint32_t c)
{
    ((BSTArrayBase*)(self + 0x18))->MoveItems(*(void**)(self + 8), a, b, c, 8);
}
}   // namespace f4m_140036250

// @f4 0x140036280
namespace f4m_140036280 {
struct SubGraphData;  // SubGraphData

// BSTArray<SubGraphData, BSTArrayHeapAllocator>
struct SubGraphDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SubGraphDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 112  /* sizeof(SubGraphData) */);
}
}   // namespace f4m_140036280

// @f4 0x1400362b0
namespace f4m_1400362b0 {
// Empty stub: performs no work and returns to the caller.
void __stdcall FUN_1400362b0() {}
}   // namespace f4m_1400362b0

// @f4 0x1400362c0
namespace f4m_1400362c0 {
// Addresses the table area sitting behind the block header.
void* FUN_1400362c0(char* block)
{
    return block + 0x100;
}
}   // namespace f4m_1400362c0

// @f4 0x1400362d0
namespace f4m_1400362d0 {
// Object with an embedded member block at +0x100.
struct Owner1400362d0 {
    uint8_t unk000[0x100];
    uint8_t member100[8];

    void* FUN_1400362d0();
};

// Returns the address of the embedded member at +0x100.
void* Owner1400362d0::FUN_1400362d0()
{
    return member100;
}
}   // namespace f4m_1400362d0

// @f4 0x1400362e0
namespace f4m_1400362e0 {
unsigned int FUN_1400362e0(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_1400362e0

// @f4 0x1400362f0
namespace f4m_1400362f0 {
unsigned int FUN_1400362f0(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_1400362f0

// @f4 0x140036300
namespace f4m_140036300 {
// Object read by this accessor: the word it reports sits at 0x10.
struct WordAt10
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

uint32_t FUN_140036300(WordAt10* self)
{
    return self->unk10;
}
}   // namespace f4m_140036300

// @f4 0x140036310
namespace f4m_140036310 {
struct Object_140036310
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_140036310(const Object_140036310* object)
{
    return object->value;
}
}   // namespace f4m_140036310

// @f4 0x140036320
namespace f4m_140036320 {
bool FUN_140036320(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1f8);
    return value1 > static_cast<uint8_t>(0);
}
}   // namespace f4m_140036320

// @f4 0x140036330
namespace f4m_140036330 {
extern uint8_t DAT_1458ced70[];

// Returns the address of a static object.
void* FUN_140036330()
{
    return DAT_1458ced70;
}
}   // namespace f4m_140036330

// @f4 0x140036340
namespace f4m_140036340 {
void* FUN_140036340(void* value)
{
    return value;
}
}   // namespace f4m_140036340

// @f4 0x140036350
namespace f4m_140036350 {
void* FUN_140036350(void* self)
{
    return self;
}
}   // namespace f4m_140036350

// @f4 0x140036360
namespace f4m_140036360 {
// src: target disassembly
uint32_t GetFirstIndex(const void* self)
{
    const uint8_t* bytes = static_cast<const uint8_t*>(self);
    if (*reinterpret_cast<const uint32_t*>(bytes + 0x1f0) != 0) {
        const uint32_t* first =
            (*reinterpret_cast<const uint32_t*>(bytes + 0x1e0) & 0x80000000u)
                ? reinterpret_cast<const uint32_t*>(bytes + 0x1e8)
                : *reinterpret_cast<const uint32_t* const*>(bytes + 0x1e8);
        return *first;
    }
    return 0xffffffffu;
}
}   // namespace f4m_140036360

// @f4 0x140036390
namespace f4m_140036390 {
// A read-only word at offset 0x38.
struct DwordAt38
{
    uint64_t unk00;   // 00
    uint64_t unk08;   // 08
    uint64_t unk10;   // 10
    uint64_t unk18;   // 18
    uint64_t unk20;   // 20
    uint64_t unk28;   // 28
    uint64_t unk30;   // 30
    uint32_t unk38;   // 38
};

uint32_t FUN_140036390(DwordAt38* self)
{
    return self->unk38;
}
}   // namespace f4m_140036390

// @f4 0x1400363a0
namespace f4m_1400363a0 {
extern uint8_t DAT_1436cdad4[];

// Returns the address of a static object.
void* FUN_1400363a0()
{
    return DAT_1436cdad4;
}
}   // namespace f4m_1400363a0

// @f4 0x1400363b0
namespace f4m_1400363b0 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_1400363b0(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_1400363b0

// @f4 0x1400363c0
namespace f4m_1400363c0 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_1400363c0(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_1400363c0

// @f4 0x1400363d0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1400363d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_140036ba0(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1400363d0(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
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
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_140036ba0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1400363d0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400364e0
namespace f4m_1400364e0 {
// A dynamic array of pointers: the heap block followed by the element count.
struct PointerArray_1400364e0 : BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

// An object whose array of pointers starts after one word.
struct ArrayOwner_1400364e0
{
    void* unk00;
    PointerArray_1400364e0 array;
};

// Removes count elements starting at first, shifting the rest down.
void FUN_1400364e0(ArrayOwner_1400364e0* owner, uint32_t first, uint32_t count)
{
    PointerArray_1400364e0* array = &owner->array;
    if (count == array->base.size)
    {
        if (array->data != 0)
            array->base.size = 0;
    }
    else
    {
        array->base.MoveItems(array->data, first, first + count,
                              array->base.size - first - count, 8);
        array->base.size -= count;
    }
}
}   // namespace f4m_1400364e0

// @f4 0x140036550
namespace f4m_140036550 {
extern "C" void FUN_140035ce0(BSTArrayHeapAllocator* array, uint32_t index, uint32_t count);

// src: Fallout 4 1.10.163 disassembly
void RemoveRange(BSTArrayHeapAllocator* array, uint32_t index, uint32_t count)
{
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(array + 1);
    const uint32_t size = base->size;

    if (count == size) {
        if (array->data) {
            FUN_140035ce0(array, 0, size);
            base->size = 0;
        }
    } else {
        FUN_140035ce0(array, index, count);
        base->MoveItems(array->data, index, index + count,
                        base->size - index - count, 0x70);
        base->size -= count;
    }
}
}   // namespace f4m_140036550

// @f4 0x1400365e0
namespace f4m_1400365e0 {
class BGSKeyword;

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1400365e0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<const BGSKeyword*> BSTArray<const BGSKeyword*, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<const BGSKeyword*>);
}   // namespace f4m_1400365e0

// @f4 0x140036680
namespace f4m_140036680 {
typedef uint8_t ArrayElement[0x70];

struct EraseArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern "C" void FUN_140036550(EraseArray* array, uint32_t index, uint32_t count);

ArrayElement** FUN_140036550_erase_iterator(EraseArray* array, ArrayElement** result,
                                           ArrayElement* const* position)
{
    const uint32_t index = static_cast<uint32_t>(
        *position - static_cast<ArrayElement*>(array->allocator.data));

    FUN_140036550(array, index, 1);
    if (array->base.size == 0) {
        *result = 0;
        return result;
    }

    *result = static_cast<ArrayElement*>(array->allocator.data) + index;
    return result;
}
}   // namespace f4m_140036680

// @f4 0x140036710
namespace f4m_140036710 {
extern "C" {
    void FUN_141b107a0(uint32_t* out, uint32_t v, uint32_t z);
    void FUN_140033c50(void* a, void* b, uint32_t c, void* d, void* e);
}

void FUN_140036710(char* self, uint32_t* p, void* v)
{
    char* q = self + 8;
    uint32_t out;
    FUN_141b107a0(&out, *p, 0);
    void* local = v;
    FUN_140033c50(q, *(void**)(q + 0x20), out, p, &local);
}
}   // namespace f4m_140036710

// @f4 0x140036770
namespace f4m_140036770 {
void FUN_140033c50(void* object, void* source, void* count, void* context, void*& value);

void FUN_140036770(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    FUN_140033c50(object, source, count, context, copy);
}
}   // namespace f4m_140036770

// @f4 0x1400367a0
namespace f4m_1400367a0 {
extern "C" {
    void FUN_141b107a0(uint32_t* out, uint32_t v, uint32_t z);
    void FUN_140033c50(void* a, void* b, uint32_t c, void* d, void* e);
}

void FUN_1400367a0(char* self, uint32_t* p, void* v)
{
    uint32_t out;
    FUN_141b107a0(&out, *p, 0);
    void* local = v;
    FUN_140033c50(self, *(void**)(self + 0x20), out, p, &local);
}
}   // namespace f4m_1400367a0

// @f4 0x140036800
namespace f4m_140036800 {
class ScrapHeap;
class BGSKeyword;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<const BGSKeyword*, BSScrapArrayAllocator> KeywordArray;
typedef BSTArrayIterator<const BGSKeyword*> KeywordIterator;

template<>
// src: PC_PDB_2019 0x140036800
KeywordIterator KeywordArray::RemoveFast(KeywordIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(const BGSKeyword*));
    --size;
    return KeywordIterator(*this, index);
}
}   // namespace f4m_140036800

// @f4 0x140036890
namespace f4m_140036890 {
struct PointerArrayOwner {
    uint64_t prefix;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

// src: BSTArrayBase::MoveItems call and element count update.
void RemovePointerArrayItems(PointerArrayOwner* self, uint32_t index, uint32_t count)
{
    BSTArrayBase& array = self->array;
    const uint32_t size = array.size;
    const uint32_t remaining = size - index - count;
    const uint32_t moveCount = remaining < count ? remaining : count;
    array.MoveItems(self->allocator.data, index, size - moveCount, moveCount, 8);
    array.size -= count;
}
}   // namespace f4m_140036890

// @f4 0x1400368f0
namespace f4m_1400368f0 {
extern "C" void FUN_140036980(BSTArrayHeapAllocator* array, uint32_t index, uint32_t count);

// src: inserts an element at the supplied position and returns its address through result.
uint8_t** InsertArrayElement(BSTArrayHeapAllocator* array, uint8_t** result, uint8_t* const* position)
{
    const uint32_t index = static_cast<uint32_t>(
        (*position - static_cast<uint8_t*>(array->data)) / 0x70);
    FUN_140036980(array, index, 1);

    if (reinterpret_cast<const BSTArrayBase*>(array + 1)->size == 0) {
        *result = 0;
        return result;
    }

    *result = static_cast<uint8_t*>(array->data) + static_cast<uint64_t>(index) * 0x70;
    return result;
}
}   // namespace f4m_1400368f0

// @f4 0x140036980
namespace f4m_140036980 {
extern "C" void FUN_140035ce0(void* array, uint32_t index, uint32_t count);

void FUN_140036980(void* array, uint32_t index, uint32_t count)
{
    BSTArrayHeapAllocator* heap = static_cast<BSTArrayHeapAllocator*>(array);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(heap + 1);

    const uint32_t remaining = base->size - index - count;
    const uint32_t moveCount = remaining < count ? remaining : count;

    FUN_140035ce0(array, index, count);
    base->MoveItems(heap->data, index, base->size - moveCount, moveCount, 0x70);
    base->size -= count;
}
}   // namespace f4m_140036980

// @f4 0x140036a00
namespace f4m_140036a00 {
// FUN_140036a00: hands out the next free slot of a pool that keeps its slots in linked blocks of 32, taking a block
// from the free list or the allocator when the current one is full. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void** FUN_140036a00();

    uint8_t unknown000[0x10];
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** cursor;
    SlotBlock* first;
    uint32_t count;
};

void* FUN_141b138a0(SlotPool* pool, uint32_t size);

void** SlotPool::FUN_140036a00()
{
    if (!current || cursor == current->slots + 32)
    {
        SlotBlock* block = freeBlocks;
        if (block)
            freeBlocks = block->next;
        else
            block = static_cast<SlotBlock*>(FUN_141b138a0(this, sizeof(SlotBlock)));
        if (block)
        {
            block->next = 0;
            *tail = block;
            tail = &block->next;
        }
        current = block;
        cursor = block->slots;
        if (!first)
            first = block;
    }
    ++count;
    return cursor++;
}
}   // namespace f4m_140036a00

// @f4 0x140036a90
namespace f4m_140036a90 {
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void UintArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 4  /* sizeof(uint) */);
}
}   // namespace f4m_140036a90

// @f4 0x140036ad0
namespace f4m_140036ad0 {
template<int N> class BSTSmallArrayHeapAllocator {};

extern "C" void FUN_141b10f40(void* a, void* b, uint32_t c, uint32_t d, uint32_t e);

void FUN_140036ad0(char* self, uint32_t v)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > f((BSTSmallArrayHeapAllocator<8>*)self);
    FUN_141b10f40(self + 0x10, &f, *(uint32_t*)self & 0x7fffffff, v, 8);
}
}   // namespace f4m_140036ad0

// @f4 0x140036b10
namespace f4m_140036b10 {
template<int N> class BSTSmallArrayHeapAllocator {};

extern "C" void FUN_141b10f40(void* a, void* b, uint32_t c, uint32_t d, uint32_t e);

void FUN_140036b10(char* self, uint32_t v)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > f((BSTSmallArrayHeapAllocator<8>*)self);
    FUN_141b10f40(self + 0x10, &f, *(uint32_t*)self & 0x7fffffff, v, 8);
}
}   // namespace f4m_140036b10

// @f4 0x140036b50
namespace f4m_140036b50 {
struct BSFixedString;  // BSFixedString
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSFixedString, BSScrapArrayAllocator>
struct BSFixedStringArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSFixedStringArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 8  /* sizeof(BSFixedString) */);
}
}   // namespace f4m_140036b50

// @f4 0x140036ba0
namespace f4m_140036ba0 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_140036ba0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b107a0(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140036ba0

// @f4 0x140036d30
namespace f4m_140036d30 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140036d30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1400345a0(HashMap_140036d30* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1400363d0(HashMap_140036d30* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140036d30(HashMap_140036d30* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1400345a0(map, map->entries, hash, key, value, &existed))
    {
        FUN_1400363d0(map);
    }
}
}   // namespace f4m_140036d30

// @f4 0x140036dc0
namespace f4m_140036dc0 {
// Adds the value to the owner's small list (+0x1e0, BSTSmallArray of 32-bit values with 8 bytes inline) only
// while the list is still empty. Real names unknown.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// src: modding community (BSTSmallArray<T, N>)
template <class T, uint32_t N>
class BSTSmallArray140036dc0 : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    void push_back(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N> > functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity & 0x7FFFFFFF, sizeof(T));
        if (index != 0xFFFFFFFF) {
            T* items = (this->capacity & 0x80000000) ? (T*)this->local : (T*)this->heap;
            new (&items[index]) T(value);
        }
    }
};

struct Owner140036dc0
{
    void AddFirst(uint32_t value);

    char unk000[0x1e0];
    BSTSmallArray140036dc0<uint32_t, 8> values;   // 1e0
};

void Owner140036dc0::AddFirst(uint32_t value)
{
    if (values.empty())
        values.push_back(value);
}
}   // namespace f4m_140036dc0

// @f4 0x140036e70
namespace f4m_140036e70 {
extern "C" void FUN_141b11260(void* a, void* b, void* c, uint32_t d);

void FUN_140036e70(void** pp, uint32_t b, uint32_t c)
{
    char local[0x70];
    char* base = (char*)pp[0];
    FUN_141b11260(base + (uint64_t)b * 0x70, base + (uint64_t)c * 0x70, local, 0x70);
}
}   // namespace f4m_140036e70

// @f4 0x140036eb0
namespace f4m_140036eb0 {
extern void FUN_141b11260(void*, void*, void*, uint32_t);
void FUN_140036eb0(void* a, void* b)
{
    char buf[0x70];
    FUN_141b11260(a, b, buf, 0x70);
}
}   // namespace f4m_140036eb0

// @f4 0x140036fa0
namespace f4m_140036fa0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_140036fa0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140036fa0
