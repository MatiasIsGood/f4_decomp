// src/f4staging/f4blk_141030000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141039050
namespace f4m_141039050 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// An element of the array; its fields are not identified yet.
class CombatMember
{
    uint64_t unk00;
    uint64_t unk08;
    NiPointer<NiRefObject> unk10;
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
// src: PC_PDB_2019 0x141039050
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

template BSTArray<CombatMember, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_141039050

// @f4 0x1410390d0
namespace f4m_1410390d0 {
struct CombatSearchLocation;  // CombatSearchLocation
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1410390d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatSearchLocationArray::FUN_1410390d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1410390d0

// @f4 0x141039110
namespace f4m_141039110 {
struct CombatTarget;  // CombatTarget
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatTarget, BSTArrayHeapAllocator>
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141039110();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatTargetArray::FUN_141039110()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141039110

// @f4 0x141039200
namespace f4m_141039200 {
// One queued 12-byte message.
struct QueuedItem {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct QueueBlock {
    QueuedItem items[128];
    QueueBlock* next;
};

struct ScrapBlockAllocator {
    void* heap;

    void FUN_141b138c0(QueueBlock* block);
    void FUN_141b13890();
};

// A block-linked message queue whose blocks come from the scrap heap.
struct BlockMessageQueue {
    ScrapBlockAllocator allocator;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* freeBlocks;
    QueuedItem* writePos;
    QueuedItem* readPos;
    uint32_t count;

    void ReleaseHeadBlock() {
        QueueBlock* next = head->next;
        if (head == tail) {
            writePos = 0;
            readPos = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readPos = next->items;
        }
        allocator.FUN_141b138c0(head);
        head = next;
    }

    void FUN_141039200();
};

void BlockMessageQueue::FUN_141039200() {
    while (count != 0) {
        ++readPos;
        if (readPos >= head->items + 128)
            ReleaseHeadBlock();
        --count;
    }
    while (head)
        ReleaseHeadBlock();
    tail = 0;
    writePos = 0;
    readPos = 0;
    tailLink = &head;
    while (freeBlocks) {
        QueueBlock* next = freeBlocks->next;
        allocator.FUN_141b138c0(freeBlocks);
        freeBlocks = next;
    }
    allocator.FUN_141b13890();
}
}   // namespace f4m_141039200

// @f4 0x141039320
namespace f4m_141039320 {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_141039320(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_141039320

// @f4 0x141039450
namespace f4m_141039450 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_14103bcf0(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_141039450(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_14103bcf0(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_141039450

// @f4 0x1410395d0
namespace f4m_1410395d0 {
extern void FUN_14108a530(uint64_t);
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b111f0(uint64_t);
extern void FUN_141b11250(uint64_t);

void FUN_1410395d0(uint64_t argument1)
{
  uint64_t allocPtr = argument1 + 0x10;
  if (*(int64_t *)allocPtr != 0) {
    FUN_141b111f0(allocPtr);
    *(uint32_t *)(allocPtr + 0x10) = 0;
  }
  FUN_141b10fc0((uint64_t)(allocPtr + 0x10));
  FUN_141b11250(allocPtr);
  FUN_14108a530(argument1);
  return;
}
}   // namespace f4m_1410395d0

// @f4 0x141039670
namespace f4m_141039670 {
// A reference-counted object with a virtual destructor; the count lives at +0x80.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x78];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_141039670(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_141039670(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_141039670

// @f4 0x1410396c0
namespace f4m_1410396c0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1410396c0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1410396c0

// @f4 0x141039700
namespace f4m_141039700 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141039700(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141039700

// @f4 0x141039740
namespace f4m_141039740 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141039740(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141039740

// @f4 0x141039810
namespace f4m_141039810 {
uint32_t * FUN_141039810(uint32_t *argument1,uint32_t *argument2)



{

  *argument1 = *argument2;

  argument1[1] = argument2[1];

  argument1[2] = argument2[2];

  argument1[3] = argument2[3];

  argument1[4] = argument2[4];

  argument1[5] = argument2[5];

  argument1[6] = argument2[6];

  argument1[7] = argument2[7];

  argument1[8] = argument2[8];

  *(uint64_t *)(argument1 + 10) = *(uint64_t *)(argument2 + 10);

  argument1[0xc] = argument2[0xc];

  argument1[0xd] = argument2[0xd];

  argument1[0xe] = argument2[0xe];

  *(uint64_t *)(argument1 + 0x10) = *(uint64_t *)(argument2 + 0x10);

  argument1[0x12] = argument2[0x12];

  argument1[0x13] = argument2[0x13];

  argument1[0x14] = argument2[0x14];

  *(uint64_t *)(argument1 + 0x16) = *(uint64_t *)(argument2 + 0x16);

  argument1[0x18] = argument2[0x18];

  argument1[0x19] = argument2[0x19];

  argument1[0x1a] = argument2[0x1a];

  *(uint64_t *)(argument1 + 0x1c) = *(uint64_t *)(argument2 + 0x1c);

  argument1[0x1e] = argument2[0x1e];

  argument1[0x1f] = argument2[0x1f];

  argument1[0x20] = argument2[0x20];

  *(uint64_t *)(argument1 + 0x22) = *(uint64_t *)(argument2 + 0x22);

  argument1[0x24] = argument2[0x24];

  argument1[0x25] = argument2[0x25];

  argument1[0x26] = argument2[0x26];

  *(uint64_t *)(argument1 + 0x28) = *(uint64_t *)(argument2 + 0x28);

  argument1[0x2a] = argument2[0x2a];

  argument1[0x2b] = argument2[0x2b];

  argument1[0x2c] = argument2[0x2c];

  argument1[0x2d] = argument2[0x2d];

  argument1[0x2e] = argument2[0x2e];

  argument1[0x2f] = argument2[0x2f];

  argument1[0x30] = argument2[0x30];

  argument1[0x31] = argument2[0x31];

  *(uint16_t *)(argument1 + 0x32) = *(uint16_t *)(argument2 + 0x32);

  return argument1;

}
}   // namespace f4m_141039810

// @f4 0x141039970
namespace f4m_141039970 {
// Does nothing (an empty override or callback).
void FUN_141039970()
{
}
}   // namespace f4m_141039970

// @f4 0x141039980
namespace f4m_141039980 {
class NiObject {
public:
    bool FUN_141039980(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_141039980(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_141039980

// @f4 0x141039990
namespace f4m_141039990 {
class NiObject {
public:
    bool FUN_141039990(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_141039990(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_141039990

// @f4 0x1410399a0
namespace f4m_1410399a0 {
class NiObject {
public:
    bool FUN_1410399a0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1410399a0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1410399a0

// @f4 0x1410399b0
namespace f4m_1410399b0 {
class NiObject {
public:
    bool FUN_1410399b0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1410399b0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1410399b0

// @f4 0x1410399c0
namespace f4m_1410399c0 {
class NiObject {
public:
    bool FUN_1410399c0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1410399c0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1410399c0

// @f4 0x1410399d0
namespace f4m_1410399d0 {
class NiObject {
public:
    bool FUN_1410399d0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1410399d0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1410399d0

// @f4 0x1410399e0
namespace f4m_1410399e0 {
class NiObject {
public:
    bool FUN_1410399e0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1410399e0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1410399e0

// @f4 0x1410399f0
namespace f4m_1410399f0 {
class NiObject {
public:
    bool FUN_1410399f0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1410399f0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1410399f0

// @f4 0x141039a00
namespace f4m_141039a00 {
bool FUN_141039a00(const unsigned __int64* value, unsigned __int64 expected)
{
    return *value != expected;
}
}   // namespace f4m_141039a00

// @f4 0x141039a10
namespace f4m_141039a10 {
class NiObject {
public:
    bool FUN_141039a10(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_141039a10(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_141039a10

// @f4 0x141039a20
namespace f4m_141039a20 {
class NiObject {
public:
    bool FUN_141039a20(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_141039a20(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_141039a20

// @f4 0x141039a30
namespace f4m_141039a30 {
class NiObject {
public:
    bool FUN_141039a30(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_141039a30(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_141039a30

// @f4 0x141039a40
namespace f4m_141039a40 {
struct Item_141039a40
{
    uint8_t unk00[0x20];
};

struct Object_141039a40
{
    Item_141039a40* FUN_141039a40(uint32_t index) const;

    uint8_t unk00[0x8];
    Item_141039a40* items; // 0x08
};

// The address of the item at the index.
Item_141039a40* Object_141039a40::FUN_141039a40(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_141039a40

// @f4 0x141039a50
namespace f4m_141039a50 {
struct Item_141039a50
{
    uint8_t unk00[0x10];
};

struct Object_141039a50
{
    Item_141039a50* FUN_141039a50(uint32_t index) const;

    uint8_t unk00[0x8];
    Item_141039a50* items; // 0x08
};

// The address of the item at the index.
Item_141039a50* Object_141039a50::FUN_141039a50(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_141039a50

// @f4 0x141039a60
namespace f4m_141039a60 {
struct Item_141039a60
{
    uint8_t unk00[0x20];
};

struct Object_141039a60
{
    Item_141039a60* FUN_141039a60(uint32_t index) const;

    uint8_t unk00[0x8];
    Item_141039a60* items; // 0x08
};

// The address of the item at the index.
Item_141039a60* Object_141039a60::FUN_141039a60(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_141039a60

// @f4 0x141039a70
namespace f4m_141039a70 {
struct Item_141039a70
{
    uint8_t unk00[0x20];
};

struct Object_141039a70
{
    Item_141039a70* FUN_141039a70(uint32_t index) const;

    uint8_t unk00[0x8];
    Item_141039a70* items; // 0x08
};

// The address of the item at the index.
Item_141039a70* Object_141039a70::FUN_141039a70(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_141039a70

// @f4 0x141039a80
namespace f4m_141039a80 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint32_t* GetDwordArrayEntryAt0StrideC(const uint32_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_141039a80

// @f4 0x141039a90
namespace f4m_141039a90 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint32_t* GetDwordArrayEntryAt0StrideC_141039a90(const uint32_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_141039a90

// @f4 0x141039aa0
namespace f4m_141039aa0 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt8Stride18(const uint64_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_141039aa0

// @f4 0x141039ab0
namespace f4m_141039ab0 {
// FUN_141039ab0: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_141039ab0 {
    uint64_t* data;  // 00

    uint64_t* FUN_141039ab0(uint32_t a_index);
};

uint64_t* Object_141039ab0::FUN_141039ab0(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_141039ab0

// @f4 0x141039ac0
namespace f4m_141039ac0 {
// FUN_141039ac0: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_141039ac0 {
    uint64_t* data;  // 00

    uint64_t* FUN_141039ac0(uint32_t a_index);
};

uint64_t* Object_141039ac0::FUN_141039ac0(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_141039ac0

// @f4 0x141039ad0
namespace f4m_141039ad0 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt0Stride18_141039ad0(const uint64_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_141039ad0

// @f4 0x141039ae0
namespace f4m_141039ae0 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt0Stride18_141039ae0(const uint64_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_141039ae0

// @f4 0x141039af0
namespace f4m_141039af0 {
struct Item
{
    uint8_t unknown000[0x30];
};

Item* FUN_141039af0(Item** items, uint32_t index)
{
    return &(*items)[index];
}
}   // namespace f4m_141039af0

// @f4 0x141039b00
namespace f4m_141039b00 {
struct Item
{
    uint8_t unknown000[0x30];
};

Item* FUN_141039b00(Item** items, uint32_t index)
{
    return &(*items)[index];
}
}   // namespace f4m_141039b00

// @f4 0x141039b10
namespace f4m_141039b10 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt0StrideD0(const uint8_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 0xd0;
}
}   // namespace f4m_141039b10

// @f4 0x141039b20
namespace f4m_141039b20 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt0StrideD0_141039b20(const uint8_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 0xd0;
}
}   // namespace f4m_141039b20

// @f4 0x141039b30
namespace f4m_141039b30 {
extern "C" void FUN_141b45660();

void* FUN_141039b30(void** object)
{
    void* function = &FUN_141b45660;
    if (*object == nullptr)
        function = nullptr;
    return function;
}
}   // namespace f4m_141039b30

// @f4 0x141039b50
namespace f4m_141039b50 {
__int64 FUN_141039b50(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039b50

// @f4 0x141039b60
namespace f4m_141039b60 {
__int64 FUN_141039b60(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039b60

// @f4 0x141039b70
namespace f4m_141039b70 {
__int64 FUN_141039b70(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039b70

// @f4 0x141039b80
namespace f4m_141039b80 {
__int64 FUN_141039b80(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039b80

// @f4 0x141039b90
namespace f4m_141039b90 {
__int64 FUN_141039b90(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039b90

// @f4 0x141039ba0
namespace f4m_141039ba0 {
__int64 FUN_141039ba0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039ba0

// @f4 0x141039bb0
namespace f4m_141039bb0 {
__int64 FUN_141039bb0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039bb0

// @f4 0x141039bc0
namespace f4m_141039bc0 {
__int64 FUN_141039bc0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039bc0

// @f4 0x141039bd0
namespace f4m_141039bd0 {
__int64 FUN_141039bd0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039bd0

// @f4 0x141039be0
namespace f4m_141039be0 {
__int64 FUN_141039be0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039be0

// @f4 0x141039bf0
namespace f4m_141039bf0 {
__int64 FUN_141039bf0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039bf0

// @f4 0x141039c00
namespace f4m_141039c00 {
__int64 FUN_141039c00(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039c00

// @f4 0x141039c10
namespace f4m_141039c10 {
__int64 FUN_141039c10(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039c10

// @f4 0x141039c20
namespace f4m_141039c20 {
__int64 FUN_141039c20(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039c20

// @f4 0x141039c30
namespace f4m_141039c30 {
__int64 FUN_141039c30(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039c30

// @f4 0x141039c40
namespace f4m_141039c40 {
__int64 FUN_141039c40(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039c40

// @f4 0x141039c50
namespace f4m_141039c50 {
__int64 FUN_141039c50(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141039c50

// @f4 0x141039c60
namespace f4m_141039c60 {
// FUN_141039c60: add 0xc to the qword field and return self.
// src: reasoned â€” increment-field-return-self shape.
struct Self141039c60 { long long value; };
Self141039c60* FUN_141039c60(Self141039c60* self) { self->value += 0xc; return self; }
}   // namespace f4m_141039c60

// @f4 0x141039c70
namespace f4m_141039c70 {
uint64_t *FUN_141039c70(uint64_t *value) {
  *value += 0x18;
  return value;
}
}   // namespace f4m_141039c70

// @f4 0x141039c80
namespace f4m_141039c80 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_141039c80(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_141039c80

// @f4 0x141039c90
namespace f4m_141039c90 {
// FUN_141039c90: add 0x30 to the qword field and return self.
// src: reasoned â€” increment-field-return-self shape.
struct Self141039c90 { long long value; };
Self141039c90* FUN_141039c90(Self141039c90* self) { self->value += 0x30; return self; }
}   // namespace f4m_141039c90

// @f4 0x141039ca0
namespace f4m_141039ca0 {
struct Object_141039ca0
{
    Object_141039ca0& FUN_141039ca0();

    uint64_t value; // 0x00
};

// Advances the value by 0xd0 and returns the object.
Object_141039ca0& Object_141039ca0::FUN_141039ca0()
{
    value += 0xd0;
    return *this;
}
}   // namespace f4m_141039ca0

// @f4 0x141039cb0
namespace f4m_141039cb0 {
// FUN_141039cb0: add 0x18 to the qword field and return self.
// src: reasoned â€” increment-field-return-self shape.
struct Self141039cb0 { long long value; };
Self141039cb0* FUN_141039cb0(Self141039cb0* self) { self->value += 0x18; return self; }
}   // namespace f4m_141039cb0

// @f4 0x141039cc0
namespace f4m_141039cc0 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_141039cc0(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_141039cc0

// @f4 0x141039cd0
namespace f4m_141039cd0 {
// FUN_141039cd0: add 0x18 to the qword field and return self.
// src: reasoned â€” increment-field-return-self shape.
struct Self141039cd0 { long long value; };
Self141039cd0* FUN_141039cd0(Self141039cd0* self) { self->value += 0x18; return self; }
}   // namespace f4m_141039cd0

// @f4 0x141039ce0
namespace f4m_141039ce0 {
struct Object_141039ce0
{
    Object_141039ce0& FUN_141039ce0();

    uint64_t value; // 0x00
};

// Advances the value by 0xd0 and returns the object.
Object_141039ce0& Object_141039ce0::FUN_141039ce0()
{
    value += 0xd0;
    return *this;
}
}   // namespace f4m_141039ce0

// @f4 0x141039cf0
namespace f4m_141039cf0 {
struct Item
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Range
{
    Item* current;
    Item* end;
};

Range* FUN_141039cf0(Range* object)
{
    Item* end = object->end;
    do
    {
        ++object->current;
    } while (object->current < end && object->current->unknown008 == 0);
    return object;
}
}   // namespace f4m_141039cf0

// @f4 0x141039d10
namespace f4m_141039d10 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorByCToBoundary600(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0xc;
    const uintptr_t end = chunk + 0x600;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_141039d10

// @f4 0x141039d40
namespace f4m_141039d40 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy10ToBoundary200(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x10;
    const uintptr_t end = chunk + 0x200;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_141039d40

// @f4 0x141039d70
namespace f4m_141039d70 {
void FUN_141039d70(__int64 a0)
{
    ((void (*)(__int64))(*(__int64*)((char*)((__int64)(a0)) + 16)))((__int64)((__int64)(a0)));
    return;
}
}   // namespace f4m_141039d70

// @f4 0x141039d80
namespace f4m_141039d80 {
class CombatGroupMergedEvent;

template <class Signature>
class CombatDelegate;

template <>
class CombatDelegate<void (CombatGroupMergedEvent const&)>
{
public:
    typedef void (*Callback)(CombatDelegate*, CombatGroupMergedEvent const&);
    Callback callback;
    unsigned char padding[8];
    Callback target;

    void operator()(CombatGroupMergedEvent const& aArgument1) const;
};

// src: PC_PDB_2019 0x141039d80
void CombatDelegate<void (CombatGroupMergedEvent const&)>::operator()(CombatGroupMergedEvent const& aArgument1) const
{
    target(const_cast<CombatDelegate*>(this), aArgument1);
}
}   // namespace f4m_141039d80

// @f4 0x141039d90
namespace f4m_141039d90 {
void FUN_14103c880(void* apThis, void* apA, void* apB);

int FUN_141039d90(char** apThis, void* apA)
{
	FUN_14103c880(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace f4m_141039d90

// @f4 0x141039e00
namespace f4m_141039e00 {
// Minimal stand-in for the object reached through the receiver: its first
// field is a pointer to an array of eight-byte elements.
struct FUN_141039e00_Node {
    void** items;
};

// Stand-in for the receiver: it holds a pointer to that node.
struct FUN_141039e00_Receiver {
    FUN_141039e00_Node* node;
};

extern "C" void FUN_14103c880(void* obj, int* arg2, void* arg3);

int FUN_141039e00(FUN_141039e00_Receiver* self, int* arg)
{
    FUN_141039e00_Node* node = self->node;
    FUN_14103c880(&node->items[1], arg, arg);
    return 1;
}
}   // namespace f4m_141039e00

// @f4 0x141039e20
namespace f4m_141039e20 {
struct Target;

void FUN_141032b80(Target* target, const uint32_t* value);

// Holder of the target the value is forwarded to.
struct TargetRef
{
    Target* target;
};

// Forwards a copy of the value to the referenced target.
void FUN_141039e20(TargetRef* ref, const uint32_t* value)
{
    uint32_t copy = *value;
    FUN_141032b80(ref->target, &copy);
}
}   // namespace f4m_141039e20

// @f4 0x141039e40
namespace f4m_141039e40 {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void FUN_14103c880(uint8_t* field, void* source, void* other);

int FUN_141039e40(Outer* object, void* source)
{
    Inner* inner = object->unknown000;
    FUN_14103c880(&inner->unknown000->unknown008, source, source);
    return 1;
}
}   // namespace f4m_141039e40

// @f4 0x141039e60
namespace f4m_141039e60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCluster;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCluster, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCluster, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatCluster@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatCluster@@@@)
template <>
class AutoRegisterCombatObject<CombatCluster> : public AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatCluster>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatCluster>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatCluster>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141039e60

// @f4 0x141039eb0
namespace f4m_141039eb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCluster;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCluster, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCluster, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatCluster@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141039eb0

// @f4 0x141039f00
namespace f4m_141039f00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCluster;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCluster, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCluster, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141039f00

// @f4 0x141039f50
namespace f4m_141039f50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCluster;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCluster, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatCluster, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatCluster, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatCluster, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141039f50

// @f4 0x141039fa0
namespace f4m_141039fa0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141039fa0(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141039fa0

// @f4 0x141039ff0
namespace f4m_141039ff0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141039450(void*, int);

void* FUN_141039ff0(void* apArg1, int apArg2)
{
    FUN_141039450((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141039ff0
