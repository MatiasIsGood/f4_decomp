// src/f4staging/f4blk_1401d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1401d4020
namespace f4m_1401d4020 {
struct KeyedEntry
{
    void* key;
    void* value;
};

struct KeyedArray
{
    KeyedEntry* data;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    uint32_t Find(const KeyedEntry& entry) const
    {
        uint32_t found = UINT32_MAX;
        uint32_t index = 0;
        for (; index < size && found == UINT32_MAX; ++index)
        {
            if (data[index].key == entry.key)
                found = index;
        }
        return found;
    }
};

uint32_t FUN_1401d4800(KeyedArray* entries, KeyedEntry* entry);

uint32_t FUN_1401d4020(KeyedArray* entries, KeyedEntry* entry)
{
    uint32_t found = entries->Find(*entry);
    if (found == UINT32_MAX)
        found = FUN_1401d4800(entries, entry);
    return found;
}
}   // namespace f4m_1401d4020

// @f4 0x1401d4080
namespace f4m_1401d4080 {
// Keyed slot: the key and its value.
struct KeyedSlot
{
    void* key;
    void* value;  // 0x08
};

// Array of keyed slots.
struct KeyedSlotArray
{
    KeyedSlot* data;
    uint64_t capacity;  // 0x08
    uint32_t size;      // 0x10

    int Find(void* const& key) const
    {
        int index = -1;
        for (uint32_t i = 0; i < size && index == -1; ++i)
        {
            if (data[i].key == key)
                index = i;
        }
        return index;
    }

    int FUN_1401d4080(void* const& key);
};

int FUN_1401d4870(KeyedSlotArray* slots, void* const& key);

// Index of the slot with the key, adding one when there is none.
int KeyedSlotArray::FUN_1401d4080(void* const& key)
{
    int index = Find(key);
    if (index == -1)
        index = FUN_1401d4870(this, key);
    return index;
}
}   // namespace f4m_1401d4080

// @f4 0x1401d4140
namespace f4m_1401d4140 {
struct SearchEntry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_1401d4140(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_1401d4140

// @f4 0x1401d4190
namespace f4m_1401d4190 {
struct ArrayKey;

struct KeyEntry
{
    ArrayKey* key;
    void* value;
};

struct KeyArray
{
    KeyEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

uint32_t FUN_1401d4190(const KeyArray* array, ArrayKey* const* key, uint32_t first)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = first; index < array->count && found == UINT32_MAX; ++index)
    {
        if (array->entries[index].key == *key)
            found = index;
    }

    return found;
}
}   // namespace f4m_1401d4190

// @f4 0x1401d41e0
namespace f4m_1401d41e0 {
struct Entry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_1401d41e0(SearchArray* array, SearchValue* target)
{
    int found = -1;
    uint32_t count = array->count;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i].value == target->value)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_1401d41e0

// @f4 0x1401d4230
namespace f4m_1401d4230 {
struct KeyedEntry
{
    const void* key;
    void* value;
};

struct KeyedArray
{
    const KeyedEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

uint32_t FUN_1401d4230(const KeyedArray* array, const void* const& key, uint32_t start)
{
    uint32_t found = UINT32_MAX;
    const uint32_t count = array->count;
    for (uint32_t index = start; index < count && found == UINT32_MAX; ++index)
    {
        if (array->entries[index].key == key)
        {
            found = index;
        }
    }
    return found;
}
}   // namespace f4m_1401d4230

// @f4 0x1401d4280
namespace f4m_1401d4280 {
struct Entry_1401d4280
{
    void* key;
    void* value;
};

struct Array_1401d4280 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

uint32_t FUN_1401d4280(Array_1401d4280* array, void** key)
{
    uint32_t result = 0xffffffff;
    for (uint32_t i = 0; i < array->base.size && result == 0xffffffff; ++i)
    {
        if (((Entry_1401d4280*)array->data)[i].key == *key)
            result = i;
    }
    return result;
}
}   // namespace f4m_1401d4280

// @f4 0x1401d42d0
namespace f4m_1401d42d0 {
// FUN_1401d42d0: removes the pair whose key is the given one from an array of key/value pairs and says whether one was
// there: the first matching pair is found, and the pairs after it move down one place (an array of one pair is just
// emptied). The array uses include/ BSTArray.h; the pair is a private stand-in in own words.

struct KeyValuePair
{
    void* key;
    void* value;
};

struct PairArray
{
    bool FUN_1401d42d0(void* const& key);

    uint32_t Find(void* const& key) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<KeyValuePair*>(allocator.data)[i].key == key)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(KeyValuePair));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool PairArray::FUN_1401d42d0(void* const& key)
{
    uint32_t index = Find(key);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1401d42d0

// @f4 0x1401d4370
namespace f4m_1401d4370 {
// Removes the first 16-byte entry whose key equals *key from a BSTArray; returns whether one was found.
// src: reasoned name unknown; kept as the placeholder.

struct ArrayEntry1401d4370 {
    void* key;
    void* value;
};

struct EntryArray1401d4370 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_1401d4370(EntryArray1401d4370* array, void* const* key)
{
    int index = -1;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == -1; ++i) {
        if (static_cast<ArrayEntry1401d4370*>(array->allocator.data)[i].key == *key)
            index = i;
    }
    if (index != -1) {
        if (array->base.size == 1) {
            if (array->allocator.data)
                array->base.size = 0;
        } else {
            array->base.MoveItems(array->allocator.data, index, index + 1, array->base.size - index - 1, sizeof(ArrayEntry1401d4370));
            --array->base.size;
        }
    }
    return index != -1;
}
}   // namespace f4m_1401d4370

// @f4 0x1401d4410
namespace f4m_1401d4410 {
// FUN_1401d4410: removes the pair whose key is the given one from an array of key/value pairs and says whether one was
// there: the first matching pair is found, and the pairs after it move down one place (an array of one pair is just
// emptied). The array uses include/ BSTArray.h; the pair is a private stand-in in own words.

struct KeyValuePair
{
    void* key;
    void* value;
};

struct PairArray
{
    bool FUN_1401d4410(void* const& key);

    uint32_t Find(void* const& key) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<KeyValuePair*>(allocator.data)[i].key == key)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(KeyValuePair));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool PairArray::FUN_1401d4410(void* const& key)
{
    uint32_t index = Find(key);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1401d4410

// @f4 0x1401d44b0
namespace f4m_1401d44b0 {
// FUN_1401d44b0: removes the pair whose key is the given one from an array of key/value pairs and says whether one was
// there: the first matching pair is found, and the pairs after it move down one place (an array of one pair is just
// emptied). The array uses include/ BSTArray.h; the pair is a private stand-in in own words.

struct KeyValuePair
{
    void* key;
    void* value;
};

struct PairArray
{
    bool FUN_1401d44b0(void* const& key);

    uint32_t Find(void* const& key) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<KeyValuePair*>(allocator.data)[i].key == key)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(KeyValuePair));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool PairArray::FUN_1401d44b0(void* const& key)
{
    uint32_t index = Find(key);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1401d44b0

// @f4 0x1401d4550
namespace f4m_1401d4550 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1401d4550(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1401d4550

// @f4 0x1401d4570
namespace f4m_1401d4570 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1401d4570(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1401d4570

// @f4 0x1401d45f0
namespace f4m_1401d45f0 {
struct GridCellArray_QueuedAttach;  // GridCellArray::QueuedAttach
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedAttachArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401d45f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void GridCellArray_QueuedAttachArray::FUN_1401d45f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1401d45f0

// @f4 0x1401d4630
namespace f4m_1401d4630 {
struct GridCellArray_QueuedDetach;  // GridCellArray::QueuedDetach
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedDetachArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401d4630();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void GridCellArray_QueuedDetachArray::FUN_1401d4630()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1401d4630

// @f4 0x1401d47a0
namespace f4m_1401d47a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1401d2c30(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1401d47a0(void* object, uint32_t flags)
{
    FUN_1401d2c30(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401d47a0

// @f4 0x1401d4800
namespace f4m_1401d4800 {
// The stored pair.
struct ArrayEntry {
    uint64_t key;
    uint64_t value;
};

// A BSTArray of 16-byte entries: the heap block followed by the element count.
struct EntryArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Appends a copy of the entry, growing the block when needed; returns its index, or -1.
uint32_t FUN_1401d4800(EntryArray* array, const ArrayEntry* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    uint32_t index = array->base.AddUninitialized(allocator, array->heap.capacity, sizeof(ArrayEntry));
    if (index != uint32_t(-1)) {
        ArrayEntry* slot = static_cast<ArrayEntry*>(array->heap.data) + index;
        if (slot)
            *slot = *value;
    }
    return index;
}
}   // namespace f4m_1401d4800

// @f4 0x1401d4870
namespace f4m_1401d4870 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1401d4870(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_1401d4870

// @f4 0x1401d48e0
namespace f4m_1401d48e0 {
struct GridCellArray_QueuedAttach;  // GridCellArray::QueuedAttach

// BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedAttachArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GridCellArray_QueuedAttachArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GridCellArray::QueuedAttach) */);
}
}   // namespace f4m_1401d48e0

// @f4 0x1401d4920
namespace f4m_1401d4920 {
struct GridCellArray_QueuedDetach;  // GridCellArray::QueuedDetach

// BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedDetachArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GridCellArray_QueuedDetachArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GridCellArray::QueuedDetach) */);
}
}   // namespace f4m_1401d4920

// @f4 0x1401d4960
namespace f4m_1401d4960 {
struct GridCellArray_QueuedAttach;  // GridCellArray::QueuedAttach

// BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedAttachArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void GridCellArray_QueuedAttachArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401d4960

// @f4 0x1401d4990
namespace f4m_1401d4990 {
struct GridCellArray_QueuedDetach;  // GridCellArray::QueuedDetach

// BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedDetachArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void GridCellArray_QueuedDetachArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401d4990

// @f4 0x1401d49e0
namespace f4m_1401d49e0 {
struct GridCellArray_QueuedAttach;  // GridCellArray::QueuedAttach

// BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedAttachArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void GridCellArray_QueuedAttachArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(GridCellArray::QueuedAttach) */);
}
}   // namespace f4m_1401d49e0

// @f4 0x1401d4a10
namespace f4m_1401d4a10 {
struct GridCellArray_QueuedDetach;  // GridCellArray::QueuedDetach

// BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedDetachArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void GridCellArray_QueuedDetachArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(GridCellArray::QueuedDetach) */);
}
}   // namespace f4m_1401d4a10

// @f4 0x1401d4a40
namespace f4m_1401d4a40 {
struct ArrayEntry;

struct EntryArray
{
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void FUN_1401d4a40(uint32_t first, uint32_t removeCount);
};

void FUN_141b10d10(uint32_t* count, ArrayEntry* entries, uint32_t destination,
    uint32_t source, uint32_t moveCount, uint32_t entrySize);

void EntryArray::FUN_1401d4a40(uint32_t first, uint32_t removeCount)
{
    uint32_t* countField = &count;
    if (removeCount == *countField)
    {
        if (entries)
            *countField = 0;
    }
    else
    {
        FUN_141b10d10(countField, entries, first, first + removeCount,
            *countField - first - removeCount, 16);
        *countField -= removeCount;
    }
}
}   // namespace f4m_1401d4a40

// @f4 0x1401d4aa0
namespace f4m_1401d4aa0 {
void FUN_1401d4aa0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1401d4aa0

// @f4 0x1401d4bf0
namespace f4m_1401d4bf0 {
void FUN_1401d4ed0();

void FUN_1401d4bf0(void)
{
    FUN_1401d4ed0();
    return;
}
}   // namespace f4m_1401d4bf0

// @f4 0x1401d4c00
namespace f4m_1401d4c00 {
struct BSReadWriteLock {
    void FUN_141b10930();
    void FUN_141b10bf0();
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    long refCount;
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

struct HandleEntry {
    uint32_t flags;
    uint32_t unk04;
    BSHandleRefObject* object;
};

extern BSReadWriteLock DAT_1438cd028;
extern HandleEntry DAT_1438cd030[0x200000];

// Visits every live reference in the handle table under the read lock.
void FUN_1401d4c00()
{
    DAT_1438cd028.FUN_141b10930();
    HandleEntry* entry = DAT_1438cd030;
    for (int i = 0; i < 0x200000; ++i) {
        const HandleEntry& e = *entry;
        if (e.flags & 0x4000000) {
            BSHandleRefObject* object = e.object;
            if (object) {
                TESObjectREFR* ref = reinterpret_cast<TESObjectREFR*>(reinterpret_cast<uint8_t*>(object) - 0x20);
                if (ref) {
                    ref->Slot58();
                }
            }
        }
        ++entry;
    }
    DAT_1438cd028.FUN_141b10bf0();
}
}   // namespace f4m_1401d4c00

// @f4 0x1401d4c80
namespace f4m_1401d4c80 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401d4c80(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401d4c80

// @f4 0x1401d4d00
namespace f4m_1401d4d00 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401d4d00(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401d4d00

// @f4 0x1401d4d90
namespace f4m_1401d4d90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401d4d90(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401d4d90

// @f4 0x1401d4de0
namespace f4m_1401d4de0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401d4de0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401d4de0

// @f4 0x1401d4e60
namespace f4m_1401d4e60 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1401d4e60(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401d4e60

// @f4 0x1401d4e80
namespace f4m_1401d4e80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1401d4e80(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401d4e80

// @f4 0x1401d4ed0
namespace f4m_1401d4ed0 {
extern "C" void FUN_141b109b0(void*);
extern "C" void FUN_141b10c00(void*);

struct RefObject_1401d4ed0 {
    virtual void Unused();
    virtual void Delete();
    volatile long m_refCount;
};

struct HandleEntry_1401d4ed0 {
    unsigned int m_flags;
    unsigned int m_pad;
    RefObject_1401d4ed0* m_pObject;
};

struct HalfEntry_1401d4ed0 {
    unsigned int m_flags;
    unsigned int m_pad;
};

extern char DAT_1438cd028;
extern int DAT_1438cd020;
extern volatile unsigned int DAT_1438cd024;
extern HandleEntry_1401d4ed0 DAT_1438cd030[];

// addr: 0x1401d4ed0
// src: Fallout PC_PDB_2019 0x1401d4ed0
void FUN_1401d4ed0()
{
    FUN_141b109b0(&DAT_1438cd028);

    for (unsigned int i = 0; i < 0x200000; ++i) {
        HandleEntry_1401d4ed0& entry = DAT_1438cd030[i];
        if (entry.m_flags & 0x4000000) {
            RefObject_1401d4ed0* pObject = entry.m_pObject;
            pObject->m_refCount &= 0x3ff;
            RefObject_1401d4ed0* pObject2 = entry.m_pObject;
            if (pObject2 != 0) {
                entry.m_pObject = 0;
                long now = _InterlockedDecrement(&pObject2->m_refCount);
                if ((now & 0x3ff) == 0)
                    pObject2->Delete();
            }

            unsigned int next = DAT_1438cd024;
            entry.m_flags &= 0xfbffffff;
            if (next == 0xffffffff) {
                DAT_1438cd020 = (int)i;
            } else {
                unsigned long long n = DAT_1438cd024;
                HalfEntry_1401d4ed0* p = (HalfEntry_1401d4ed0*)DAT_1438cd030;
                p[n * 2].m_flags = (p[n * 2].m_flags & 0xffe00000) | (i & 0x1fffff);
            }
            entry.m_flags = (entry.m_flags & 0xffe00000) | (i & 0x1fffff);
            DAT_1438cd024 = i;
        }
    }

    FUN_141b10c00(&DAT_1438cd028);
}
}   // namespace f4m_1401d4ed0

// @f4 0x1401d4fe0
namespace f4m_1401d4fe0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1401d4fe0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1401d4fe0
