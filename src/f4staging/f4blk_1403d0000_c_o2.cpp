// src/f4staging/f4blk_1403d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"

// @f4 0x1403dc250
namespace f4m_1403dc250 {
// FUN_1403dc250: grows a hash map. Doubles its capacity (8 when empty), allocates and clears a
// new entry block, re-inserts every occupied entry of the old block by its key's hash, and
// frees the old block.

struct HashCode
{
    unsigned int value;
};

void FUN_141b10830(HashCode* a_out, void* a_key, int a_unk);

struct ScrapAllocator;

void* FUN_141b13f70(ScrapAllocator* a_allocator, unsigned __int64 a_size, unsigned int a_alignment);
void FUN_141b14580(ScrapAllocator* a_allocator, void* a_block);

struct MapEntry
{
    void* key;
    void* value;
    MapEntry* next;
};

struct ScrapMap
{
    void FUN_1403dc250();
    void FUN_1403dd940(MapEntry* a_entries, unsigned int a_hash, MapEntry* a_entry);

    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    void* sentinel;
    ScrapAllocator* allocator;
    MapEntry* entries;
};

void ScrapMap::FUN_1403dc250()
{
    unsigned int oldCapacity = capacity;
    MapEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    MapEntry* newEntries = static_cast<MapEntry*>(FUN_141b13f70(allocator, newCapacity * sizeof(MapEntry), 0x10));
    capacity = newCapacity;
    free = newCapacity;
    entries = newEntries;
    good = newCapacity;
    if (newEntries) {
        MapEntry* entry = newEntries;
        for (unsigned int i = newCapacity; i != 0; --i) {
            entry->next = 0;
            ++entry;
        }
    }
    if (oldEntries) {
        MapEntry* entry = oldEntries;
        unsigned int remaining = oldCapacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                HashCode hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1403dd940(entries, hash.value, entry);
            }
            ++entry;
        }
        FUN_141b14580(allocator, oldEntries);
    }
}
}   // namespace f4m_1403dc250

// @f4 0x1403dc320
namespace f4m_1403dc320 {
// Element of the hashed array (0x18 bytes).
struct Node1403dc320 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls1403dc320 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node1403dc320* f20;     // +0x20 data

    void FUN_1403dc320();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_1403dda90(Cls1403dc320*, Node1403dc320*, int, Node1403dc320*);
extern void FUN_141b14580(void*, void*);

void Cls1403dc320::FUN_1403dc320()
{
    uint32_t count = f04;
    Node1403dc320* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node1403dc320* data = (Node1403dc320*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node1403dc320), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node1403dc320* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node1403dc320* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_1403dda90(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_1403dc320

// @f4 0x1403dc3f0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403dc3f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1403ddbe0(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1403dc3f0(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 8> Slot;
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
                FUN_141b10830(&hash, slot->key, 0);
                FUN_1403ddbe0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1403dc3f0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403dc5c0
namespace f4m_1403dc5c0 {
void FUN_1403dc5c0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1403dc5c0

// @f4 0x1403dc620
namespace f4m_1403dc620 {
void FUN_1403dc620(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 8), index, index + count, base->size - index - count, 0x10);
        base->size -= count;
    }
}
}   // namespace f4m_1403dc620

// @f4 0x1403dc690
namespace f4m_1403dc690 {
struct RefCounted_1403dc690 {
    virtual void Vfunc0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Counted_1403dc690 {
    char pad[0x20];
    RefCounted_1403dc690 ref;
};

static void Release(RefCounted_1403dc690* r)
{
    if ((_InterlockedDecrement(&r->refCount) & 0x3ff) == 0) {
        r->DeleteThis();
    }
}

struct PtrArray_1403dc690 {
    void FUN_1403dc690(uint32_t index, uint32_t count);

    Counted_1403dc690** data;
    uint32_t capacity;
    char pad0c[4];
    uint32_t size;
};

void PtrArray_1403dc690::FUN_1403dc690(uint32_t index, uint32_t count)
{
    if (count == size) {
        Counted_1403dc690** p = data;
        if (p) {
        if (size) {
            uint64_t n = size;
            do {
                if (*p) { Release(&(*p)->ref); }
                ++p;
            } while (--n);
        }
            size = 0;
        }
    } else {
        Counted_1403dc690** q = data + index;
        if (count) {
            uint64_t n = count;
            do {
                if (*q) { Release(&(*q)->ref); }
                ++q;
            } while (--n);
        }
        ((BSTArrayBase*)&size)->MoveItems(data, index, index + count, size - index - count, 8);
        size -= count;
    }
}
}   // namespace f4m_1403dc690

// @f4 0x1403dc790
namespace f4m_1403dc790 {
uintptr_t FUN_1403cdf00(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1403dc790(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1403cdf00(self, a, b, c, scratch);
}
}   // namespace f4m_1403dc790

// @f4 0x1403dc7b0
namespace f4m_1403dc7b0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct List_14012ba60 {
    void* head;
    void* unk08;
    uint32_t count;
};

struct Node_14012ba60 {
    Node_14012ba60* next;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1403dc7b0(List_14012ba60* self)
{
    Node_14012ba60* node = static_cast<Node_14012ba60*>(self->head);
    if (node != nullptr) {
        do {
            Node_14012ba60* cur = node;
            node = node->next;
            cur->unk10 = 0;
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, cur, false);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk08 = nullptr;
}
}   // namespace f4m_1403dc7b0

// @f4 0x1403dc830
namespace f4m_1403dc830 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1403dc830(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1403dc830(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1403dc830

// @f4 0x1403dc8d0
namespace f4m_1403dc8d0 {
void FUN_141b10d10(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t, uint32_t);

uint8_t * FUN_1403dc8d0(uint8_t *self,uint8_t *a1,int64_t *a3)
{
    uint8_t *v1;
    uint32_t v2;
    struct { uint64_t v; } w_v3;

    v1 = *(uint8_t **)(self + 8);
    w_v3.v = (*a3 - (int64_t)v1) >> 4;
    v2 = (uint32_t)w_v3.v;
    if (*(int *)(self + 0x18) == 1) {
        if (v1 != (uint8_t *)0x0) {
            *(uint32_t *)(self + 0x18) = 0;
        }
    }
    else {
        FUN_141b10d10((uint8_t *)(self + 0x18),v1,v2,v2 + 1, (*(int *)(self + 0x18) - v2) - 1,0x10);
        *(int *)(self + 0x18) = *(int *)(self + 0x18) + -1;
    }
    if (*(int *)(self + 0x18) == 0) {
        *(int64_t *)a1 = 0;
    }
    else {
        *(uint64_t *)a1 = (w_v3.v & 0xffffffff) * 0x10 + *(int64_t *)(self + 8);
    }
    return a1;
}
}   // namespace f4m_1403dc8d0

// @f4 0x1403dc970
namespace f4m_1403dc970 {
class TESObjectREFR;

// The packed index and age of a handle.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

// A handle to an object.  src: PC_PDB_2019 (class name)
template <class T, class Handle>
class BSPointerHandle
{
public:
    Handle handle;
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
// src: PC_PDB_2019 0x1403dc970
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >);
}   // namespace f4m_1403dc970

// @f4 0x1403dca10
namespace f4m_1403dca10 {
class TESObjectREFR;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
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
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1403dca10
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<TESObjectREFR> > BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<TESObjectREFR> >);
}   // namespace f4m_1403dca10

// @f4 0x1403dca90
namespace f4m_1403dca90 {
struct UnkTable_1403dca90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1403dca90
{
    uint64_t unk00;
    UnkTable_1403dca90 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1403cdf00(UnkTable_1403dca90* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1403dca90(UnkOwner_1403dca90* owner, uint64_t* key)
{
    UnkTable_1403dca90* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1403cdf00(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1403dca90

// @f4 0x1403dcae0
namespace f4m_1403dcae0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1403dcae0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1403dcae0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1403dcae0

// @f4 0x1403dcb70
namespace f4m_1403dcb70 {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1403dcb70(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void LOADED_CELL_DATA_AnimatedRefObjectArray::FUN_1403dcb70(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 8  /* sizeof(LOADED_CELL_DATA::AnimatedRefObject) */);
    size -= count;
}
}   // namespace f4m_1403dcb70

// @f4 0x1403dcbd0
namespace f4m_1403dcbd0 {
class ScrapHeap;
namespace {
struct AttachedRefData {
    unsigned char storage[16];
};
}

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
typedef BSTArray<AttachedRefData, BSScrapArrayAllocator> AttachedRefDataArray;
typedef BSTArrayIterator<AttachedRefData> AttachedRefDataIterator;

template<>
// src: PC_PDB_2019 0x1403dcbd0
AttachedRefDataIterator AttachedRefDataArray::RemoveFast(AttachedRefDataIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(AttachedRefData));
    --size;
    return AttachedRefDataIterator(*this, index);
}
}   // namespace f4m_1403dcbd0

// @f4 0x1403dcc60
namespace f4m_1403dcc60 {
void FUN_1403dcc60(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 8), index, base->size - moveCount, moveCount, 0x10);
    base->size -= count;
}
}   // namespace f4m_1403dcc60

// @f4 0x1403dccc0
namespace f4m_1403dccc0 {
class TESObjectREFR;
template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
};
template<class T, class Handle> class BSPointerHandle {
    Handle handle;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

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
typedef BSTArray<ReferenceHandle, BSTArrayHeapAllocator> ReferenceHandleArray;
typedef BSTArrayIterator<ReferenceHandle> ReferenceHandleIterator;

template<>
// src: PC_PDB_2019 0x1403dccc0
ReferenceHandleIterator ReferenceHandleArray::RemoveFast(ReferenceHandleIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ReferenceHandle));
    --size;
    return ReferenceHandleIterator(*this, index);
}
}   // namespace f4m_1403dccc0

// @f4 0x1403dcd50
namespace f4m_1403dcd50 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void FUN_1403dcdc0(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 FUN_1403dcd50(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::FUN_1403dcd50(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    FUN_1403dcdc0(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_1403dcd50

// @f4 0x1403dcdc0
namespace f4m_1403dcdc0 {
struct ReferenceHandle
{
    virtual ~ReferenceHandle();
    virtual void DeleteThis();

    long references;

    void Release()
    {
        const long countMask = 0x3ff;
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & countMask) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formRuntimeData;
    ReferenceHandle handle;
};

struct ObjectReferencePtr
{
    ObjectReference* reference;

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct ReferenceArrayStorage
{
    ObjectReferencePtr* entries;
    uint32_t capacity;
};

struct ReferenceArray
{
    ReferenceArrayStorage storage;
    uint32_t size;

    void FUN_1403dcdc0(uint32_t first, uint32_t count);
};

void FUN_141b10d10(uint32_t* size, ObjectReferencePtr* entries, uint32_t first,
                   uint32_t last, uint32_t shift, uint32_t stride);

void ReferenceArray::FUN_1403dcdc0(uint32_t first, uint32_t count)
{
    const uint32_t trailing = size - first - count;
    const uint32_t shift = trailing < count ? trailing : count;
    ObjectReferencePtr* entry = storage.entries + first;
    if (count)
    {
        size_t remaining = count;
        do
        {
            entry->Release();
            ++entry;
        } while (--remaining);
    }
    FUN_141b10d10(&size, storage.entries, first, size - shift,
                  shift, sizeof(ObjectReferencePtr));
    size -= count;
}
}   // namespace f4m_1403dcdc0

// @f4 0x1403dce90
namespace f4m_1403dce90 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_1403dce90(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        FUN_141b138c0(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_1403dce90

// @f4 0x1403dcf10
namespace f4m_1403dcf10 {
// src: PDB 1.10.155
// BSTObjectArena<`anonymous namespace'::CollectedObjectData,BSTObjectArenaScrapAlloc,64>::RemoveHeadPage

void FUN_141b138c0(void* a_arena, void* a_page); // src: PDB 1.10.155 (BSTObjectArenaScrapAlloc::Deallocate)

struct FUN_1403dcf10_Page
{
	char cBuffer[0x3000]; // 00
	FUN_1403dcf10_Page* pNext; // 3000
};

struct FUN_1403dcf10_Arena
{
	void* allocator; // 00
	FUN_1403dcf10_Page* pHead; // 08
	FUN_1403dcf10_Page** ppTail; // 10
	FUN_1403dcf10_Page* pCurr; // 18
	FUN_1403dcf10_Page* pAvail; // 20
	char* pCurrAddPos; // 28
	char* pCurrHeadPos; // 30
};

void FUN_1403dcf10(FUN_1403dcf10_Arena* a_this, bool a_abFreeMemory)
{
	FUN_1403dcf10_Page** p_pHead = &a_this->pHead;
	FUN_1403dcf10_Page* pHead = a_this->pHead;
	char* cBuffer = pHead->pNext->cBuffer;

	if (pHead == a_this->pCurr)
	{
		a_this->ppTail = p_pHead;
		a_this->pCurrAddPos = 0;
		a_this->pCurrHeadPos = 0;
		a_this->pCurr = 0;
	}
	else
	{
		a_this->pCurrHeadPos = cBuffer;
	}

	if (a_abFreeMemory)
	{
		FUN_141b138c0(a_this, pHead);
		*p_pHead = (FUN_1403dcf10_Page*)cBuffer;
	}
	else
	{
		pHead->pNext = a_this->pAvail;
		FUN_1403dcf10_Page* v6 = *p_pHead;
		*p_pHead = (FUN_1403dcf10_Page*)cBuffer;
		a_this->pAvail = v6;
	}
}
}   // namespace f4m_1403dcf10

// @f4 0x1403dcf90
namespace f4m_1403dcf90 {
struct Page_1403dcf90 {
    char data[0xc00];
    Page_1403dcf90* next;
};

struct Pool_1403dcf90 {
    void* alloc;
    Page_1403dcf90* cur;
    Page_1403dcf90** tail;
    Page_1403dcf90* last;
    Page_1403dcf90* freeList;
    void* p28;
    Page_1403dcf90* p30;

    void FUN_1403dcf90(bool release);
};

void FUN_141b14580(void* alloc, void* page) throw();

void Pool_1403dcf90::FUN_1403dcf90(bool release)
{
    Page_1403dcf90* page = cur;
    Page_1403dcf90* next = page->next;
    if (page == last) {
        tail = &cur;
        p28 = 0;
        p30 = 0;
        last = 0;
    } else {
        p30 = next;
    }
    if (release) {
        FUN_141b14580(alloc, page);
        cur = next;
    } else {
        page->next = freeList;
        Page_1403dcf90* old = cur;
        cur = next;
        freeList = old;
    }
}
}   // namespace f4m_1403dcf90
