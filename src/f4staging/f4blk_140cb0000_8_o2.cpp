// src/f4staging/f4blk_140cb0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140cb8010
namespace f4m_140cb8010 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140cb8010(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140cb8010

// @f4 0x140cb8070
namespace f4m_140cb8070 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140cb8070(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140cb8070

// @f4 0x140cb80d0
namespace f4m_140cb80d0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140cb80d0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140cb80d0

// @f4 0x140cb8130
namespace f4m_140cb8130 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_140cbacd0(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_140cb8130(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_140cbacd0(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140cb8130

// @f4 0x140cb81a0
namespace f4m_140cb81a0 {
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocator;  // BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*

// BSTArray<BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*) */);
}
}   // namespace f4m_140cb81a0

// @f4 0x140cb81e0
namespace f4m_140cb81e0 {
// Element type of the array; only its pointer is ever stored.
struct BGSCharacterMorph_Group;

// A BSTArray of BGSCharacterMorph::Group pointers: the heap block followed by the element count.
struct BGSCharacterMorphGroupArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_140cb81e0(BGSCharacterMorphGroupArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterMorph_Group*));
}
}   // namespace f4m_140cb81e0

// @f4 0x140cb8220
namespace f4m_140cb8220 {
// Element type of the array; only its pointer is ever stored.
struct BGSCharacterTint_Template_Entry;

// A BSTArray of BGSCharacterTint::Template::Entry pointers: the heap block followed by the element count.
struct BGSCharacterTintEntryArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_140cb8220(BGSCharacterTintEntryArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Entry*));
}
}   // namespace f4m_140cb8220

// @f4 0x140cb8260
namespace f4m_140cb8260 {
// Element type of the array; only its pointer is ever stored.
struct BGSCharacterTint_Template_Group;

// A BSTArray of BGSCharacterTint::Template::Group pointers: the heap block followed by the element count.
struct BGSCharacterTintGroupArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_140cb8260(BGSCharacterTintGroupArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Group*));
}
}   // namespace f4m_140cb8260

// @f4 0x140cb82a0
namespace f4m_140cb82a0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cb82a0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb82a0

// @f4 0x140cb82f0
namespace f4m_140cb82f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cb82f0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb82f0

// @f4 0x140cb8340
namespace f4m_140cb8340 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cb8340(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb8340

// @f4 0x140cb8390
namespace f4m_140cb8390 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cb8390(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 40;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb8390

// @f4 0x140cb83e0
namespace f4m_140cb83e0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cb83e0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb83e0

// @f4 0x140cb8430
namespace f4m_140cb8430 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cb8430(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb8430

// @f4 0x140cb8480
namespace f4m_140cb8480 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cb8480(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb8480

// @f4 0x140cb84d0
namespace f4m_140cb84d0 {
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
        char* limit = container->field_18 + 0x400;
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
Cursor* FUN_140cb84d0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140cb84d0

// @f4 0x140cb8580
namespace f4m_140cb8580 {
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocator;  // BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*

// BSTArray<BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cb8580

// @f4 0x140cb85b0
namespace f4m_140cb85b0 {
struct BSTEventSinkChargenCharacterUpdateEvent;  // BSTEventSink<ChargenCharacterUpdateEvent>

// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkChargenCharacterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkChargenCharacterUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cb85b0

// @f4 0x140cb85e0
namespace f4m_140cb85e0 {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void FUN_140cb85e0(BSTArrayOfPointers* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_140cb85e0

// @f4 0x140cb8610
namespace f4m_140cb8610 {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfIdPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void FUN_140cb8610(BSTArrayOfIdPointers* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_140cb8610

// @f4 0x140cb8640
namespace f4m_140cb8640 {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfFormPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void FUN_140cb8640(BSTArrayOfFormPointers* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_140cb8640

// @f4 0x140cb86b0
namespace f4m_140cb86b0 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_140cb86b0(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_140cb86b0

// @f4 0x140cb8800
namespace f4m_140cb8800 {
// FUN_140cb8800: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_140cb8800(bool releaseBlock);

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

void SlotPool::FUN_140cb8800(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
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
}   // namespace f4m_140cb8800

// @f4 0x140cb8910
namespace f4m_140cb8910 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cb8910(char* arg0, char* arg1, char* arg2, char* arg3)
{
    if (arg0 != 0) {
        uint32_t value1 = *reinterpret_cast<uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg0) = value1;
        uint32_t value2 = *reinterpret_cast<uint32_t*>(arg3);
        *reinterpret_cast<uint32_t*>((arg0 + 0x4)) = value2;
        uint32_t value3 = *reinterpret_cast<uint32_t*>((arg3 + 0x4));
        *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = value3;
        uint32_t value4 = *reinterpret_cast<uint32_t*>((arg3 + 0x8));
        *reinterpret_cast<uint32_t*>((arg0 + 0xC)) = value4;
        uint32_t value5 = *reinterpret_cast<uint32_t*>((arg3 + 0xC));
        *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = value5;
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arg3 + 0x10));
        *reinterpret_cast<uint32_t*>((arg0 + 0x14)) = value6;
        uint32_t value7 = *reinterpret_cast<uint32_t*>((arg3 + 0x14));
        *reinterpret_cast<char**>((arg0 + 0x20)) = arg1;
        *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = value7;
    }
}
}   // namespace f4m_140cb8910

// @f4 0x140cb8950
namespace f4m_140cb8950 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cb8950(char* arg0, char* arg1, char* arg2, char* arg3)
{
    if (arg0 != 0) {
        uint32_t value1 = *reinterpret_cast<uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg0) = value1;
        uint32_t value2 = *reinterpret_cast<uint32_t*>(arg3);
        *reinterpret_cast<char**>((arg0 + 0x8)) = arg1;
        *reinterpret_cast<uint32_t*>((arg0 + 0x4)) = value2;
    }
}
}   // namespace f4m_140cb8950

// @f4 0x140cb8970
namespace f4m_140cb8970 {
void FUN_140cb8970(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_140cb8970

// @f4 0x140cb8990
namespace f4m_140cb8990 {
void FUN_140cb8990(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_140cb8990

// @f4 0x140cb89b0
namespace f4m_140cb89b0 {
// Clears the live entries of a slot array and resets its counters, then lets the owner's tracker know.
struct SlotEntry {
    uint32_t unk00;
    uint32_t key;
    void* held;
};

struct SlotArray {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t count;
    uint32_t used;
    uint32_t peak;
    uint64_t unk18;
    uint64_t unk20;
    SlotEntry* entries;
};

struct SlotOwner {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* tracker2f8;
};

void FUN_1405d0a20(SlotEntry* entry, uint32_t* key);
void FUN_1405c5420(void* tracker, SlotArray* array);

void FUN_140cb89b0(SlotOwner* self, SlotArray* array)
{
    SlotEntry* e = array->entries;
    if (e) {
        uint32_t n = array->count;
        if (n) {
            do {
                --n;
                if (e->held) {
                    FUN_1405d0a20(e, &e->key);
                    e->held = 0;
                }
                ++e;
            } while (n);
        }
    } else {
        array->count = 0;
    }
    array->used = array->count;
    array->peak = array->count;
    if (self->tracker2f8) {
        FUN_1405c5420(self->tracker2f8, array);
    }
}
}   // namespace f4m_140cb89b0

// @f4 0x140cb8a50
namespace f4m_140cb8a50 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(char* heap, int* state);
void* FUN_141b0efd0(char* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b6cfb0(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* FUN_140cb8a50(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        FUN_141b6cfb0(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_140cb8a50

// @f4 0x140cb8ad0
namespace f4m_140cb8ad0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cb8ad0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8ad0

// @f4 0x140cb8b10
namespace f4m_140cb8b10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cb8b10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8b10

// @f4 0x140cb8b50
namespace f4m_140cb8b50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cb8b50(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8b50

// @f4 0x140cb8b90
namespace f4m_140cb8b90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cb8b90(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8b90

// @f4 0x140cb8bd0
namespace f4m_140cb8bd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cb8bd0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8bd0

// @f4 0x140cb8c10
namespace f4m_140cb8c10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cb8c10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8c10

// @f4 0x140cb8c50
namespace f4m_140cb8c50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cb8c50(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8c50

// @f4 0x140cb8e00
namespace f4m_140cb8e00 {
// FUN_140cb8e00: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140cb8e00
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140cb4890(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_140cb8e00
{
	void*           vtbl;   // 00
	Table_140cb8e00 table;  // 08

	void FUN_140cb8e00(const uint32_t& a_key, void* a_value);
};
void Owner_140cb8e00::FUN_140cb8e00(const uint32_t& a_key, void* a_value)
{
	Table_140cb8e00* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_140cb4890(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140cb8e00

// @f4 0x140cb8ea0
namespace f4m_140cb8ea0 {
struct HashEntry_140cb8ea0 {
    void** key;       
    void* value;      
    HashEntry_140cb8ea0* next;  
};

struct HashTable_140cb8ea0 {
    uint32_t unk00;       
    uint32_t bucketCount; 
    uint32_t unk08;       
    uint32_t unk0c;       
    HashEntry_140cb8ea0* end;       
};

HashEntry_140cb8ea0* FUN_140cb8ea0(HashTable_140cb8ea0* table, HashEntry_140cb8ea0* buckets, uint32_t hash, void** key)
{
    HashEntry_140cb8ea0* found = 0;
    if (buckets != 0) {
        HashEntry_140cb8ea0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (*entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_140cb8ea0

// @f4 0x140cb8f00
namespace f4m_140cb8f00 {
// One entry of the hash map: key, value, chain link.
struct Entry140cb8f00 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140cb8f00* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140cb8f00 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140cb8f00* sentinel;   // 10 (end of chain)

    Entry140cb8f00* FUN_140cb8f00(Entry140cb8f00* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140cb8f00* ScatterTable140cb8f00::FUN_140cb8f00(Entry140cb8f00* entries, uint32_t hash, const uint32_t& key)
{
    Entry140cb8f00* result = NULL;
    if (entries != NULL)
    {
        Entry140cb8f00* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140cb8f00

// @f4 0x140cb8f60
namespace f4m_140cb8f60 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140cb8f60(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140cb8f60(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cb8f60

// @f4 0x140cb8fc0
namespace f4m_140cb8fc0 {
struct Table
{
    uint8_t unknown000[4];
    uint32_t mask;
    uint8_t unknown008[8];
    void* sentinel;
};

struct Entry
{
    uint32_t key;
    uint8_t unknown004[0x1c];
    void* next;
};

Entry* FUN_140cb8fc0(Table* table, Entry* buckets, uint32_t hash, uint32_t* key)
{
    Entry* result = NULL;
    if (buckets != NULL)
    {
        uint32_t index = (table->mask - 1) & hash;
        Entry* entry = &buckets[index];
        if (entry != NULL && entry->next != NULL)
        {
            uint32_t target = *key;
            do
            {
                if (entry->key == target)
                {
                    result = entry;
                    break;
                }
                entry = (Entry*)entry->next;
            }
            while (entry != NULL && entry != (Entry*)table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140cb8fc0
