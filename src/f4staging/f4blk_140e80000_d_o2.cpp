// src/f4staging/f4blk_140e80000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140e8d000
namespace f4m_140e8d000 {
struct CommandedActorData;  // CommandedActorData

// BSTArray<CommandedActorData, BSTArrayHeapAllocator>
struct CommandedActorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CommandedActorDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(CommandedActorData) */);
}
}   // namespace f4m_140e8d000

// @f4 0x140e8d040
namespace f4m_140e8d040 {
struct SubGraphIdleRootData;  // SubGraphIdleRootData

// BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>
struct SubGraphIdleRootDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SubGraphIdleRootDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(SubGraphIdleRootData) */);
}
}   // namespace f4m_140e8d040

// @f4 0x140e8d080
namespace f4m_140e8d080 {
struct NiPointerActor;  // NiPointer<Actor>
class ScrapHeap;

// BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>
struct NiPointerActorArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerActorArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<Actor>) */);
}
}   // namespace f4m_140e8d080

// @f4 0x140e8d0c0
namespace f4m_140e8d0c0 {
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
Cursor* FUN_140e8d0c0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140e8d0c0

// @f4 0x140e8d130
namespace f4m_140e8d130 {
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
Cursor* FUN_140e8d130(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140e8d130

// @f4 0x140e8d1b0
namespace f4m_140e8d1b0 {
struct BSTEventSinkActorInventoryEvent;  // BSTEventSink<ActorInventoryEvent>

// BSTArray<BSTEventSink<ActorInventoryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorInventoryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorInventoryEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140e8d1b0

// @f4 0x140e8d1e0
namespace f4m_140e8d1e0 {
struct BSClothExtraData;  // BSClothExtraData

// BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>
struct BSClothExtraDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSClothExtraDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140e8d1e0

// @f4 0x140e8d210
namespace f4m_140e8d210 {
extern "C" void FUN_1416afe80(void* member);

struct _140e8d210_Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x28];
    ~_140e8d210_Elem() { FUN_1416afe80(member); }
};

struct _ElementArray_140e8d210 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_140e8d210_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_140e8d210_Elem();
            ++p;
        }
    }

    void ClearElements_140e8d210(bool dealloc);
};

// Destroys all array elements via FUN_1416afe80 and optionally frees the buffer.
// src: reasoned name
void _ElementArray_140e8d210::ClearElements_140e8d210(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_140e8d210_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140e8d210

// @f4 0x140e8d280
namespace f4m_140e8d280 {
struct CommandedActorData;  // CommandedActorData

// BSTArray<CommandedActorData, BSTArrayHeapAllocator>
struct CommandedActorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CommandedActorDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140e8d280

// @f4 0x140e8d2b0
namespace f4m_140e8d2b0 {
extern "C" void FUN_141b41e60(void* member);

struct _140e8d2b0_Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x10];
    ~_140e8d2b0_Elem() { FUN_141b41e60(member); }
};

struct _ElementArray_140e8d2b0 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_140e8d2b0_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_140e8d2b0_Elem();
            ++p;
        }
    }

    void ClearElements_140e8d2b0(bool dealloc);
};

// Destroys all array elements via FUN_141b41e60 and optionally frees the buffer.
// src: reasoned name
void _ElementArray_140e8d2b0::ClearElements_140e8d2b0(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_140e8d2b0_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140e8d2b0

// @f4 0x140e8d320
namespace f4m_140e8d320 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void FUN_141b138c0(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        FUN_141b138c0(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void FUN_140e8d320(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            FUN_141b138c0(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140e8d320

// @f4 0x140e8d470
namespace f4m_140e8d470 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void FUN_141b138c0(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        FUN_141b138c0(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void FUN_140e8d470(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            FUN_141b138c0(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140e8d470

// @f4 0x140e8d5c0
namespace f4m_140e8d5c0 {
// FUN_140e8d5c0: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_140e8d5c0(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_140e8d5c0(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140e8d5c0

// @f4 0x140e8d650
namespace f4m_140e8d650 {
// FUN_140e8d650: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_140e8d650(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_140e8d650(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140e8d650

// @f4 0x140e8d710
namespace f4m_140e8d710 {
extern "C" void FUN_1416afe80(void* aElem);

struct Self
{
    char* m_p0;
};

struct Elem
{
    char m_a[0x08];
    char m_sub8[0x28];
};

void FUN_140e8d710(Self* self, unsigned int index, unsigned int count)
{
    Elem* e = (Elem*)self->m_p0 + index;
    for (unsigned int i = 0; i < count; ++i)
    {
        FUN_1416afe80(&e->m_sub8);
        ++e;
    }
}
}   // namespace f4m_140e8d710

// @f4 0x140e8d760
namespace f4m_140e8d760 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct Element_140e8d760
{
    uint64_t pad00;
    BSFixedString_FUN_141b41e60 name;
    uint64_t pad10;
};

struct Array_140e8d760
{
    Element_140e8d760* data;
};

void FUN_140e8d760(Array_140e8d760* array, uint32_t first, uint32_t count)
{
    Element_140e8d760* element = &array->data[first];
    if (count) {
        uint64_t i = count;
        do {
            element->name.~BSFixedString_FUN_141b41e60();
            ++element;
            --i;
        } while (i != 0);
    }
}
}   // namespace f4m_140e8d760

// @f4 0x140e8d830
namespace f4m_140e8d830 {
extern "C" uint32_t DAT_145ac7a04;
extern "C" uint32_t DAT_145ac7a00;
extern "C" void FUN_141b10470(void* out, const char* name, uint32_t r8, uint32_t r9);

extern "C" uint32_t FUN_140e8d830()
{
    uint32_t flags = DAT_145ac7a04;
    if ((flags & 1) == 0) {
        DAT_145ac7a04 = flags | 1;
        uint32_t result;
        FUN_141b10470(&result, "EquippedWeaponData", 0, 0);
        DAT_145ac7a00 = result;
        return result;
    }
    return DAT_145ac7a00;
}
}   // namespace f4m_140e8d830

// @f4 0x140e8db20
namespace f4m_140e8db20 {
struct BSTEventSinkActorInventoryEvent;  // BSTEventSink<ActorInventoryEvent>

// BSTArray<BSTEventSink<ActorInventoryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorInventoryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorInventoryEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkActorInventoryEvent*));
}
}   // namespace f4m_140e8db20

// @f4 0x140e8db50
namespace f4m_140e8db50 {
struct CommandedActorData;  // CommandedActorData

// BSTArray<CommandedActorData, BSTArrayHeapAllocator>
struct CommandedActorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CommandedActorDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(CommandedActorData) */);
}
}   // namespace f4m_140e8db50

// @f4 0x140e8db80
namespace f4m_140e8db80 {
struct SubGraphIdleRootData;  // SubGraphIdleRootData

// BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>
struct SubGraphIdleRootDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SubGraphIdleRootDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(SubGraphIdleRootData) */);
}
}   // namespace f4m_140e8db80

// @f4 0x140e8dbb0
namespace f4m_140e8dbb0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140e8dbb0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140e8dbb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140e8dbb0;
class Unknown140e8dbb0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140e8dbb0 {
public:
    virtual ~UnknownSink140e8dbb0();
    virtual int ProcessEvent(const UnknownEvent140e8dbb0* event, Unknown140e8dbb0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140e8dbb0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140e8dbb0*> sinks;
    BSTArray<UnknownSink140e8dbb0*> pendingRegisters;
    BSTArray<UnknownSink140e8dbb0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140e8dbb0(const UnknownEvent140e8dbb0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140e8dbb0::FUN_140e8dbb0(const UnknownEvent140e8dbb0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140e8dbb0
