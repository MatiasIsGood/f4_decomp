// src/f4staging/f4blk_140380000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14038b180
namespace f4m_14038b180 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_14038b180(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14038b180

// @f4 0x14038b330
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14038b330 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14038c1a0(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_14038b330(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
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
                FUN_14038c1a0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14038b330
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14038b440
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14038b440 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14038c2f0(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_14038b440(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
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
                FUN_14038c2f0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14038b440
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14038b550
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14038b550 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14038c440(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_14038b550(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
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
                FUN_14038c440(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14038b550
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14038b660
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14038b660 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14038c590(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_14038b660(unsigned char* table)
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
                FUN_14038c590(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14038b660
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14038b790
namespace f4m_14038b790 {
void FUN_14038b790(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14038b790

// @f4 0x14038b7f0
namespace f4m_14038b7f0 {
void FUN_14038b7f0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14038b7f0

// @f4 0x14038b850
namespace f4m_14038b850 {
void FUN_14038b850(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 24);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14038b850

// @f4 0x14038b8b0
namespace f4m_14038b8b0 {
void FUN_14038b8b0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 24);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14038b8b0

// @f4 0x14038b910
namespace f4m_14038b910 {
struct UnkMap_14038b910
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14038b910
{
    uint64_t unk00;
    UnkMap_14038b910 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140383fb0(UnkMap_14038b910* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_14038b910(UnkOwner_14038b910* a_this, const uint32_t* a_key)
{
    UnkMap_14038b910* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140383fb0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14038b910

// @f4 0x14038b960
namespace f4m_14038b960 {
struct UnkMap_14038b960
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14038b960
{
    uint64_t unk00;
    UnkMap_14038b960 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140384080(UnkMap_14038b960* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_14038b960(UnkOwner_14038b960* a_this, const uint32_t* a_key)
{
    UnkMap_14038b960* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140384080(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14038b960

// @f4 0x14038b9b0
namespace f4m_14038b9b0 {
struct UnkMap_14038b9b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14038b9b0
{
    uint64_t unk00;
    UnkMap_14038b9b0 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140384150(UnkMap_14038b9b0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_14038b9b0(UnkOwner_14038b9b0* a_this, const uint32_t* a_key)
{
    UnkMap_14038b9b0* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140384150(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14038b9b0

// @f4 0x14038ba00
namespace f4m_14038ba00 {
uintptr_t FUN_140383fb0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14038ba00(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140383fb0(self, a, b, c, scratch);
}
}   // namespace f4m_14038ba00

// @f4 0x14038ba20
namespace f4m_14038ba20 {
uintptr_t FUN_140384080(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14038ba20(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140384080(self, a, b, c, scratch);
}
}   // namespace f4m_14038ba20

// @f4 0x14038ba40
namespace f4m_14038ba40 {
uintptr_t FUN_140384150(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14038ba40(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140384150(self, a, b, c, scratch);
}
}   // namespace f4m_14038ba40

// @f4 0x14038ba60
namespace f4m_14038ba60 {
class BGSLocationRefType;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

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
// src: PC_PDB_2019 0x14038ba60
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTTuple<BGSLocationRefType*, uint32_t> > BSTArray<BSTTuple<BGSLocationRefType*, uint32_t>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<BGSLocationRefType*, uint32_t> >);
}   // namespace f4m_14038ba60

// @f4 0x14038bb00
namespace f4m_14038bb00 {
struct ColorValue {
    uint32_t a; // +0x0
    uint32_t b; // +0x4
    uint32_t c; // +0x8
    uint32_t d; // +0xc
    uint32_t e; // +0x10
    uint32_t f; // +0x14
};

struct VoltIter {
    __int64 volatile ptr; // +0x0
};

struct Iter {
    ColorValue* ptr; // +0x0
    Iter(ColorValue* p) : ptr(p) {}
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Iter FUN_14038bb00(const VoltIter& it);
};

Iter NodeArray::FUN_14038bb00(const VoltIter& it)
{
    uint32_t index = (uint32_t)(((__int64)it.ptr - (__int64)data) / (__int64)sizeof(ColorValue));
    if (size == 1) {
        if (data) size = 0;
    } else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(ColorValue));
        --size;
    }
    return Iter(size == 0 ? 0 : (ColorValue*)data + index);
}
}   // namespace f4m_14038bb00

// @f4 0x14038bbc0
namespace f4m_14038bbc0 {
struct BSTEventSinkLocationCleared_Event;  // BSTEventSink<LocationCleared::Event>

// BSTArray<BSTEventSink<LocationCleared::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationCleared_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14038bbc0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkLocationCleared_EventPtrArray::FUN_14038bbc0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkLocationCleared_Event*));
    size -= count;
}
}   // namespace f4m_14038bbc0

// @f4 0x14038bc20
namespace f4m_14038bc20 {
struct BSTEventSinkLocationLinked_Event;  // BSTEventSink<LocationLinked::Event>

// BSTArray<BSTEventSink<LocationLinked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationLinked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14038bc20(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkLocationLinked_EventPtrArray::FUN_14038bc20(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkLocationLinked_Event*));
    size -= count;
}
}   // namespace f4m_14038bc20

// @f4 0x14038bc80
namespace f4m_14038bc80 {
class BGSLocationRefType;
template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<BGSLocationRefType*, unsigned> LocationEntry;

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
typedef BSTArray<LocationEntry, BSTArrayHeapAllocator> LocationEntryArray;
typedef BSTArrayIterator<LocationEntry> LocationEntryIterator;

template<>
// src: PC_PDB_2019 0x14038bc80
LocationEntryIterator LocationEntryArray::RemoveFast(LocationEntryIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(LocationEntry));
    --size;
    return LocationEntryIterator(*this, index);
}
}   // namespace f4m_14038bc80

// @f4 0x14038bd10
namespace f4m_14038bd10 {
struct BSTTupleBGSLocationRefTypeUint;  // BSTTuple<BGSLocationRefType*,uint>

// BSTArray<BSTTuple<BGSLocationRefType*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSLocationRefTypeUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14038bd10(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTTupleBGSLocationRefTypeUintArray::FUN_14038bd10(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 16  /* sizeof(BSTTuple<BGSLocationRefType*,uint>) */);
    size -= count;
}
}   // namespace f4m_14038bd10

// @f4 0x14038bd70
namespace f4m_14038bd70 {
// A 0x18-byte element.
struct Item_14038bd70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// An iterator over the array: a pointer to the current item, NULL at the end.
struct Iterator_14038bd70
{
    Iterator_14038bd70(Item_14038bd70* item) : item(item) {}

    Item_14038bd70* item;
};

struct Array_14038bd70 : BSTArrayHeapAllocator, BSTArrayBase
{
    Iterator_14038bd70 FUN_14038bd70(const Iterator_14038bd70& position);
};

// Removes the item by moving the last item into its place; returns an iterator to that place, or the end when the array is now empty.
Iterator_14038bd70 Array_14038bd70::FUN_14038bd70(const Iterator_14038bd70& position)
{
    Item_14038bd70* items = static_cast<Item_14038bd70*>(data);
    uint32_t index = static_cast<uint32_t>(position.item - items);
    uint32_t after = size - index - 1;
    uint32_t count = after < 1 ? after : 1;
    MoveItems(items, index, size - count, count, sizeof(Item_14038bd70));
    if (--size == 0)
    {
        return Iterator_14038bd70(NULL);
    }
    return Iterator_14038bd70(static_cast<Item_14038bd70*>(data) + index);
}
}   // namespace f4m_14038bd70

// @f4 0x14038be20
namespace f4m_14038be20 {
struct SpecialRefData;  // SpecialRefData

// BSTArray<SpecialRefData, BSTArrayHeapAllocator>
struct SpecialRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14038be20(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void SpecialRefDataArray::FUN_14038be20(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 24  /* sizeof(SpecialRefData) */);
    size -= count;
}
}   // namespace f4m_14038be20

// @f4 0x14038be80
namespace f4m_14038be80 {
struct UniqueNPCData;  // UniqueNPCData

// BSTArray<UniqueNPCData, BSTArrayHeapAllocator>
struct UniqueNPCDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14038be80(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void UniqueNPCDataArray::FUN_14038be80(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 24  /* sizeof(UniqueNPCData) */);
    size -= count;
}
}   // namespace f4m_14038be80

// @f4 0x14038bee0
namespace f4m_14038bee0 {
struct UnkMap_14038bee0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140383fb0(UnkMap_14038bee0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_14038bee0(UnkMap_14038bee0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140383fb0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14038bee0

// @f4 0x14038bf30
namespace f4m_14038bf30 {
struct ScatterEntry;
struct ScatterTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ScatterEntry* endOfChain;
    void* allocator;
    ScatterEntry* entries;

    bool FUN_14038bf30(const uint32_t& formId);
};

void FUN_141b107a0(uint32_t* hash, uint32_t formId, uint32_t seed);
bool FUN_140384080(ScatterTable* table, ScatterEntry* entries,
                   uint32_t hash, const uint32_t& formId, bool* removed);

bool ScatterTable::FUN_14038bf30(const uint32_t& formId)
{
    uint32_t hash;
    FUN_141b107a0(&hash, formId, 0);
    bool removed;
    return FUN_140384080(this, entries, hash, formId, &removed);
}
}   // namespace f4m_14038bf30

// @f4 0x14038bf80
namespace f4m_14038bf80 {
struct UnkMap_14038bf80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140384150(UnkMap_14038bf80* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_14038bf80(UnkMap_14038bf80* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140384150(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14038bf80

// @f4 0x14038bfd0
namespace f4m_14038bfd0 {
struct Object;
struct Local8;
struct Type2_78;

struct Member40_Object
{
	char data[0x38];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	Type2_78* p78;
};

struct Local8
{
	Object* p0;
};

struct Memberb8_Type2_78
{
	char data[0x8];
};

struct Type2_78
{
	char pad00[0xb8];
	Memberb8_Type2_78 kb8;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14037f3d0(Type2_78*, void*);
void FUN_14018b710(Object*);
void FUN_140384ad0(void*, void*);

void FUN_14038bfd0(Object* apThis)
{
	Local8 kLocal8;
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x64;
	FUN_14037f3d0(apThis->p78, &apThis->k40);
	FUN_14018b710(apThis);
	kLocal8.p0 = apThis;
	FUN_140384ad0(&apThis->p78->kb8, &kLocal8);
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_14038bfd0
