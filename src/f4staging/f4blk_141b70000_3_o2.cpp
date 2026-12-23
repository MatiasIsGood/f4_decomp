// src/f4staging/f4blk_141b70000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141b73030
namespace f4m_141b73030 {
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t GetItemIndex(void* const& item) const;
};

int32_t BSTPointerArray::GetItemIndex(void* const& item) const
{
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b73030

// @f4 0x141b73080
namespace f4m_141b73080 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141b73080(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b73080

// @f4 0x141b730d0
namespace f4m_141b730d0 {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray& array, BSTEventSinkBSResource_Archive2_ClearRegistryEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_Archive2_ClearRegistryEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b730d0

// @f4 0x141b73120
namespace f4m_141b73120 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141b73120(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b73120

// @f4 0x141b73170
namespace f4m_141b73170 {
struct BSTEventSinkBSResource_Archive2_RegisteredEvent;  // BSTEventSink<BSResource::Archive2::RegisteredEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray& array, BSTEventSinkBSResource_Archive2_RegisteredEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_Archive2_RegisteredEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b73170

// @f4 0x141b731c0
namespace f4m_141b731c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141b731c0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b731c0

// @f4 0x141b73210
namespace f4m_141b73210 {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray& array, BSTEventSinkBSResource_Archive2_StreamOpenedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_Archive2_StreamOpenedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b73210

// @f4 0x141b73260
namespace f4m_141b73260 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141b73260(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b73260

// @f4 0x141b732b0
namespace f4m_141b732b0 {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSResource_SDirectory2_CursorPtrArray& array, BSResource_SDirectory2_Cursor*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSResource_SDirectory2_Cursor**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b732b0

// @f4 0x141b733b0
namespace f4m_141b733b0 {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTEventSink<BSResource::ArchiveRegisteredEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSResource_ArchiveRegisteredEventEqualFunctor {
    bool operator()(const BSTEventSinkBSResource_ArchiveRegisteredEvent* a, const BSTEventSinkBSResource_ArchiveRegisteredEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray& array, BSTEventSinkBSResource_ArchiveRegisteredEvent*& key, BSTEventSinkBSResource_ArchiveRegisteredEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSResource_ArchiveRegisteredEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b733b0

// @f4 0x141b73410
namespace f4m_141b73410 {
namespace BSResource
{
// An archive that has just been registered with the resource manager.
struct ArchiveRegisteredEvent
{
};
}

// Base of every event sink; only a vtable and the event type matter here.  src: PDB 1.10.155
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

typedef BSTEventSink<BSResource::ArchiveRegisteredEvent> ArchiveSink;

// Heap-backed array of archive event sinks; the shared base supplies the element count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// IsInArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>  // src: PDB 1.10.155
bool FUN_141b73410(const SinkArray* arArray, ArchiveSink* const* arValue)
{
    uint32_t iSize = arArray->size;
    int foundIndex = -1;
    uint32_t index = 0;

    if (iSize == 0)
        goto done;
    size_t byteOffset = 0;
scan:
    if (foundIndex != -1)
        goto done;
    if (*(ArchiveSink**)((char*)arArray->data + byteOffset) == *arValue)
        foundIndex = (int)index;
    ++index;
    byteOffset += sizeof(ArchiveSink*);
    if (index < iSize)
        goto scan;
done:
    return foundIndex != -1;
}
}   // namespace f4m_141b73410

// @f4 0x141b73470
namespace f4m_141b73470 {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventEqualFunctor {
    bool operator()(const BSTEventSinkBSResource_Archive2_ClearRegistryEvent* a, const BSTEventSinkBSResource_Archive2_ClearRegistryEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray& array, BSTEventSinkBSResource_Archive2_ClearRegistryEvent*& key, BSTEventSinkBSResource_Archive2_ClearRegistryEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSResource_Archive2_ClearRegistryEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b73470

// @f4 0x141b734d0
namespace f4m_141b734d0 {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray& array, BSTEventSinkBSResource_Archive2_ClearRegistryEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_Archive2_ClearRegistryEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b734d0

// @f4 0x141b73530
namespace f4m_141b73530 {
struct Entry;
struct EntryArray
{
    Entry** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    bool FUN_141b73530(Entry* const& entry) const;
};

bool EntryArray::FUN_141b73530(Entry* const& entry) const
{
    uint32_t position = uint32_t(-1);
    for (uint32_t index = 0; index < count && position == uint32_t(-1); ++index)
    {
        if (entries[index] == entry)
            position = index;
    }
    return position != uint32_t(-1);
}
}   // namespace f4m_141b73530

// @f4 0x141b73590
namespace f4m_141b73590 {
struct BSTEventSinkBSResource_Archive2_RegisteredEvent;  // BSTEventSink<BSResource::Archive2::RegisteredEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray& array, BSTEventSinkBSResource_Archive2_RegisteredEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_Archive2_RegisteredEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b73590

// @f4 0x141b735f0
namespace f4m_141b735f0 {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventEqualFunctor {
    bool operator()(const BSTEventSinkBSResource_Archive2_StreamOpenedEvent* a, const BSTEventSinkBSResource_Archive2_StreamOpenedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray& array, BSTEventSinkBSResource_Archive2_StreamOpenedEvent*& key, BSTEventSinkBSResource_Archive2_StreamOpenedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSResource_Archive2_StreamOpenedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b735f0

// @f4 0x141b73650
namespace f4m_141b73650 {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray& array, BSTEventSinkBSResource_Archive2_StreamOpenedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_Archive2_StreamOpenedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b73650

// @f4 0x141b73980
namespace f4m_141b73980 {
// src: reasoned name
struct Owner;

// A 0x1000-byte block whose last dword holds flags.  src: reasoned name
struct Block {
    char unknown000[0xffc];
    uint32_t flags;
};

bool FUN_141b59db0(Owner* owner, Block** block, void** cursor, uint32_t* isNew);

// The walk position.  src: reasoned name
struct WalkState141b73980 {
    Block* block;
    void* cursor;
    WalkState141b73980() : block(0) {}
};

// Walks an owner's blocks.  src: reasoned name
struct BlockWalker141b73980 {
    Owner* owner;
    WalkState141b73980 state;
    uint32_t index;
    uint32_t count;

    BlockWalker141b73980(Owner* owner);
};

BlockWalker141b73980::BlockWalker141b73980(Owner* owner)
    : owner(owner), index(0), count(0)
{
    state.cursor = 0;
    Block* first = 0;
    uint32_t isNew = 0;
    bool found = FUN_141b59db0(this->owner, &first, &state.cursor, &isNew);
    state.block = first;
    if (isNew)
        first->flags = 0x80000000;
    count += found;
}
}   // namespace f4m_141b73980

// @f4 0x141b739f0
namespace f4m_141b739f0 {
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
RecordArray* FUN_141b739f0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141b739f0

// @f4 0x141b73a10
namespace f4m_141b73a10 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b73a10: construct the array allocator and base, then return it.
void* FUN_141b73a10(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b73a10

// @f4 0x141b73a30
namespace f4m_141b73a30 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b73a30: construct the array allocator and base, then return it.
void* FUN_141b73a30(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b73a30

// @f4 0x141b73a50
namespace f4m_141b73a50 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b73a50: construct the array allocator and base, then return it.
void* FUN_141b73a50(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b73a50

// @f4 0x141b73a70
namespace f4m_141b73a70 {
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
PointerEntryArray* FUN_141b73a70(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_141b73a70

// @f4 0x141b73b60
namespace f4m_141b73b60 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B73B60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B73B60();
};

// Starts unlocked with empty lists.
LockedLists141B73B60::LockedLists141B73B60() : flag(false)
{
}
}   // namespace f4m_141b73b60

// @f4 0x141b73bd0
namespace f4m_141b73bd0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B73BD0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B73BD0();
};

// Starts unlocked with empty lists.
LockedLists141B73BD0::LockedLists141B73BD0() : flag(false)
{
}
}   // namespace f4m_141b73bd0

// @f4 0x141b73c40
namespace f4m_141b73c40 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B73C40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B73C40();
};

// Starts unlocked with empty lists.
LockedLists141B73C40::LockedLists141B73C40() : flag(false)
{
}
}   // namespace f4m_141b73c40

// @f4 0x141b73cb0
namespace f4m_141b73cb0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B73CB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B73CB0();
};

// Starts unlocked with empty lists.
LockedLists141B73CB0::LockedLists141B73CB0() : flag(false)
{
}
}   // namespace f4m_141b73cb0

// @f4 0x141b73d20
namespace f4m_141b73d20 {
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

void* FUN_141b73d20(void* apArg1)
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
}   // namespace f4m_141b73d20

// @f4 0x141b73e00
namespace f4m_141b73e00 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern char DAT_143845978;      // shared empty bucket storage

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b16980(void* data, uint32_t count);
uint32_t RoundUpToPowerOfTwo(uint32_t v);

inline void* Allocate_141b73e00(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

inline uint32_t Capacity_141b73e00(uint32_t n)
{
    return n > 2 ? RoundUpToPowerOfTwo(n) : 2;
}

struct Table_141b73e00
{
    uint64_t pad0;
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
    uint32_t mask;      // 0x14
    uint32_t capacity2; // 0x18
    uint32_t mask2;     // 0x1c
};

Table_141b73e00* FUN_141b73e00(Table_141b73e00* self, uint16_t count)
{
    void* storage;
    if (count != 0) {
        uint32_t n = Capacity_141b73e00(count);
        storage = Allocate_141b73e00((uint64_t)n * 4);
    } else {
        storage = &DAT_143845978;
    }
    self->data = storage;
    uint32_t cap = Capacity_141b73e00(count);
    self->capacity = cap;
    self->mask = cap - 1;
    self->capacity2 = cap;
    self->mask2 = cap - 1;
    if (self->data != &DAT_143845978)
        FUN_141b16980(self->data, cap);
    return self;
}
}   // namespace f4m_141b73e00

// @f4 0x141b73f60
namespace f4m_141b73f60 {
struct BSFixedString;
void FUN_141b41ca0(BSFixedString* string) throw();

struct BSFixedString {
    BSFixedString() throw() { FUN_141b41ca0(this); }

    const char* data;
};

namespace BSResource {

// A file that can hand out another reference to itself through its sixth virtual function.
class OpenFile {
public:
    virtual ~OpenFile() throw();
    virtual void Unk01() throw();
    virtual void Unk02() throw();
    virtual void Unk03() throw();
    virtual void Unk04() throw();
    virtual void Duplicate(OpenFile** result) throw();
};

class StreamBase {
public:
    StreamBase(const StreamBase& other) throw() : size(other.size), flags(other.flags & 1) {}
    virtual ~StreamBase() throw();

    uint32_t size;
    uint32_t flags;
};

class AsyncStream : public StreamBase {
public:
    AsyncStream(const AsyncStream& other) throw() : StreamBase(other), priority(other.priority) {}
    virtual ~AsyncStream() throw();

    uint32_t priority;
};

namespace Archive2 {

class AsyncReaderStream : public AsyncStream {
public:
    AsyncReaderStream(const AsyncReaderStream& other) throw();
    virtual ~AsyncReaderStream() throw();

    OpenFile* file;
    uint64_t offset;
    uint64_t unk28;
    BSFixedString name;
};

// Copies the stream, asking the open file for its own reference to the same data.
AsyncReaderStream::AsyncReaderStream(const AsyncReaderStream& other) throw()
    : AsyncStream(other), file(0), offset(other.offset), unk28(0), name()
{
    other.file->Duplicate(&file);
}

} // namespace Archive2

} // namespace BSResource
}   // namespace f4m_141b73f60
