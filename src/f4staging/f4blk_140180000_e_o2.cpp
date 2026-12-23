// src/f4staging/f4blk_140180000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x14018e050
namespace f4m_14018e050 {
// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask
{
public:
    virtual ~QueuedPromoteReferencesTask();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            uint32_t newRefCount = _InterlockedDecrement(&held->refCount);
            if (newRefCount == 0) {
                delete held;
            }
        }
    }

    T* object;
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
// src: PC_PDB_2019 0x14018e050
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

template BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_14018e050

// @f4 0x14018e110
namespace f4m_14018e110 {
struct BTree;

struct BTreePage
{
    uint32_t keys[8];
    union
    {
        BTreePage* children[9];
        BTreePage* nextFree;
    };
    uint32_t keyCount;
};

struct PageReleasePolicy {};

void FUN_14018d460(BTree* tree, BTreePage** child, const PageReleasePolicy* policy, bool freeStorage);
void FUN_141b138c0(BTree* tree, BTreePage* page);
void FUN_141b13890(BTree* tree);

struct BTree
{
    void* allocator;
    uint32_t size;
    uint32_t activeSlots;
    BTreePage* root;
    BTreePage* freePages;

    void FUN_14018e110();
};

void BTree::FUN_14018e110()
{
    BTreePage* page = root;
    if (page)
    {
        PageReleasePolicy policy;
        uint32_t remaining = page->keyCount;
        if (remaining)
        {
            BTreePage** child = page->children;
            do
            {
                FUN_14018d460(this, child, &policy, true);
                ++child;
            } while (--remaining);
            FUN_14018d460(this, child, &policy, true);
        }
        FUN_141b138c0(this, page);
        activeSlots -= 8;
    }
    root = 0;
    BTreePage* const& head = freePages;
    BTreePage* freePage = head;
    if (freePage)
    {
        do
        {
            BTreePage* pageToFree = freePage;
            freePage = freePage->nextFree;
            FUN_141b138c0(this, pageToFree);
        } while (freePage);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_14018e110

// @f4 0x14018e1e0
namespace f4m_14018e1e0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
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
void FUN_14018e1e0(ObjectArena* arena)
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
}   // namespace f4m_14018e1e0

// @f4 0x14018e500
namespace f4m_14018e500 {
// FUN_14018e500: deleting destructor of a holder that keeps one reference to a counted object.
// Drops the reference, deleting the object with the last one, then returns the holder to its
// pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class CountedObject
{
public:
    virtual ~CountedObject();

    unsigned char pad08[0x28];
    volatile long refCount;
};

struct CountedHolder
{
    CountedHolder* FUN_14018e500(unsigned int a_flags);

    CountedObject* object;
};

CountedHolder* CountedHolder::FUN_14018e500(unsigned int a_flags)
{
    CountedObject* counted = object;
    if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
        delete counted;
    }
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14018e500

// @f4 0x14018e570
namespace f4m_14018e570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458d0888;
void FUN_14018e050(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14018e570(void* apArg1, int apArg2)
{
    FUN_14018e050(apArg1, apArg2);
    DAT_1458d0888 = 0;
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
}   // namespace f4m_14018e570

// @f4 0x14018e5d0
namespace f4m_14018e5d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14018e5d0(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_14018e5d0

// @f4 0x14018e620
namespace f4m_14018e620 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14018b680(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14018e620(void* object, uint32_t flags)
{
    FUN_14018b680(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14018e620

// @f4 0x14018e690
namespace f4m_14018e690 {
// UnloadedRefData
struct UnloadedRefData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<UnloadedRefData, BSTArrayHeapAllocator>
struct UnloadedRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const UnloadedRefData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t UnloadedRefDataArray::Add(const UnloadedRefData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(UnloadedRefData));
    if (index != (uint32_t)-1) {
        new (&static_cast<UnloadedRefData*>(data)[index]) UnloadedRefData(item);
    }
    return index;
}
}   // namespace f4m_14018e690

// @f4 0x14018e710
namespace f4m_14018e710 {
// A reference-counted object; the count sits at +0x30.  src: reasoned name
struct ReferenceObject
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    long referenceCount;
};

// A pointer that keeps its object alive.  src: reasoned name (copy increments the count)
struct ObjectPointer
{
    ReferenceObject* object;

    ObjectPointer(const ObjectPointer& source) : object(source.object)
    {
        Attach(source.object);
    }

    void Attach(ReferenceObject* value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
        object = value;
    }
};

// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<ObjectPointer, BSScrapArrayAllocator>
struct ObjectArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends a copy of value, sharing its object, and hands back its index or -1.
uint32_t FUN_14018e710(ObjectArray* array, const ObjectPointer& value)
{
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        ::new (array->entries + index) ObjectPointer(value);
    return index;
}
}   // namespace f4m_14018e710

// @f4 0x14018e780
namespace f4m_14018e780 {
extern void* DAT_142c4a948;

struct QueuedPromoteReferencesTask;

struct NiPointerQueuedPromoteReferencesTask
{
    QueuedPromoteReferencesTask* m_pObject;
};

struct QueuedPromoteReferencesTask
{
    char pad00[0x30];
    unsigned int m_refCount;
};

unsigned int FUN_141b10d80(void*, void*, unsigned int, unsigned int);

template <class T, class Allocator>
class BSTArrayAdd
{
public:
    unsigned int Add(const T& aValue);
    Allocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x14018e780
unsigned int BSTArrayAdd<NiPointerQueuedPromoteReferencesTask, BSTArrayHeapAllocator>::Add(const NiPointerQueuedPromoteReferencesTask& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    unsigned int index = FUN_141b10d80(&base, &functor, allocator.capacity, sizeof(NiPointerQueuedPromoteReferencesTask));
    if (index != 0xFFFFFFFF) {
        NiPointerQueuedPromoteReferencesTask* slot = (NiPointerQueuedPromoteReferencesTask*)allocator.data + index;
        if (slot) {
            QueuedPromoteReferencesTask* object = aValue.m_pObject;
            slot->m_pObject = object;
            object = aValue.m_pObject;
            if (object) {
                _InterlockedIncrement((long*)&object->m_refCount);
            }
            slot->m_pObject = object;
        }
    }
    return index;
}
}   // namespace f4m_14018e780

// @f4 0x14018e7f0
namespace f4m_14018e7f0 {
struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct SourceObject
{
    void* unknown000;
};

struct DestinationObject
{
    void* unknown000;
};

DestinationObject* FUN_14018f300(TargetObject* object, SourceObject* source);

uint32_t FUN_14018e7f0(TargetObject* object, SourceObject* source)
{
    DestinationObject* result = FUN_14018f300(object, source);
    if (result != NULL)
        result->unknown000 = source->unknown000;
    return object->unknown038 - 1;
}
}   // namespace f4m_14018e7f0

// @f4 0x14018e830
namespace f4m_14018e830 {
struct Anonymous_namespace_QueuedDemote;  // `anonymous_namespace'::QueuedDemote

// BSTArray<`anonymous_namespace'::QueuedDemote, BSTArrayHeapAllocator>
struct Anonymous_namespace_QueuedDemoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_QueuedDemoteArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`anonymous_namespace'::QueuedDemote) */);
}
}   // namespace f4m_14018e830

// @f4 0x14018e870
namespace f4m_14018e870 {
struct UnloadedRefData;  // UnloadedRefData

// BSTArray<UnloadedRefData, BSTArrayHeapAllocator>
struct UnloadedRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UnloadedRefDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(UnloadedRefData) */);
}
}   // namespace f4m_14018e870

// @f4 0x14018e8b0
namespace f4m_14018e8b0 {
struct NiPointerQueuedPromoteReferencesTask;  // NiPointer<QueuedPromoteReferencesTask>
class ScrapHeap;

// BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>
struct NiPointerQueuedPromoteReferencesTaskArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerQueuedPromoteReferencesTaskArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<QueuedPromoteReferencesTask>) */);
}
}   // namespace f4m_14018e8b0

// @f4 0x14018e8f0
namespace f4m_14018e8f0 {
struct NiPointerQueuedPromoteReferencesTask;  // NiPointer<QueuedPromoteReferencesTask>

// BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>
struct NiPointerQueuedPromoteReferencesTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerQueuedPromoteReferencesTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<QueuedPromoteReferencesTask>) */);
}
}   // namespace f4m_14018e8f0

// @f4 0x14018e930
namespace f4m_14018e930 {
extern void (*DAT_142c18048)(void*, size_t, const void*, size_t);

struct Stream_14018e930 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Buf_14018e930 {
    uint32_t vals[8];
    uint64_t ptrs[1];
};

// src: reasoned name (copy 4-byte value and update stream pointer)
void FUN_14018e930(Stream_14018e930* dst, Buf_14018e930* buf, uint32_t idx) {
    DAT_142c18048(dst, 4, &buf->vals[idx], 4);
    dst->unk08 = buf->ptrs[idx + 1];
}
}   // namespace f4m_14018e930

// @f4 0x14018e980
namespace f4m_14018e980 {
// A two-pointer value: the position a chunk cursor reports and the queue it
// belongs to.
struct QueuePosition {
    void* first;
    void* second;

    QueuePosition() {}
    QueuePosition(const QueuePosition& other)
    {
        first = other.first;
        second = other.second;
    }
};

// Queue storage: the element marker, the block pointer, its block links and
// the position inside the current block.
struct ChunkedQueueState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

// The two markers are equal, so the walk stays on the current block: report
// the block's position, or the link stored at the end of the block when the
// position has reached it.
static QueuePosition AtBlockEnd(ChunkedQueueState* cursor)
{
    QueuePosition position;
    void* value = cursor->unk28;

    if (cursor->unk18) {
        char* blockEnd = (char*)cursor->unk18 + 0x100;
        if (value >= (void*)blockEnd) {
            void* link = *(void**)blockEnd;
            if (link)
                value = link;
        }
    }
    position.first = value;
    position.second = 0;
    return position;
}

// The two markers differ, so the walk reports the element marker together
// with the pointer the cursor holds at 0x08; a null element yields a null
// position.
static QueuePosition AtElement(ChunkedQueueState* cursor)
{
    QueuePosition position;
    void* element = cursor->unk08;

    position.second = element;
    position.first = element ? cursor->unk30 : 0;
    return position;
}

// Writes the position the walk reached into out and returns out.
QueuePosition* FUN_14018e980(ChunkedQueueState* cursor, QueuePosition* out)
{
    *out = (cursor->unk30 == cursor->unk28) ? AtBlockEnd(cursor) : AtElement(cursor);
    return out;
}
}   // namespace f4m_14018e980

// @f4 0x14018e9f0
namespace f4m_14018e9f0 {
struct Anonymous_namespace_QueuedDemote;  // `anonymous_namespace'::QueuedDemote

// BSTArray<`anonymous_namespace'::QueuedDemote, BSTArrayHeapAllocator>
struct Anonymous_namespace_QueuedDemoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_QueuedDemoteArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14018e9f0

// @f4 0x14018ea20
namespace f4m_14018ea20 {
struct UnloadedRefData;  // UnloadedRefData

// BSTArray<UnloadedRefData, BSTArrayHeapAllocator>
struct UnloadedRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UnloadedRefDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14018ea20

// @f4 0x14018ea50
namespace f4m_14018ea50 {
// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask
{
public:
    virtual ~QueuedPromoteReferencesTask();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            uint32_t newRefCount = _InterlockedDecrement(&held->refCount);
            if (newRefCount == 0) {
                delete held;
            }
        }
    }

    T* object;
};

// The block of a BSTArray taken from a thread's scrap heap.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x14018ea50
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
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

template void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::Clear(bool);
}   // namespace f4m_14018ea50

// @f4 0x14018ead0
namespace f4m_14018ead0 {
// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask
{
public:
    virtual ~QueuedPromoteReferencesTask();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            uint32_t newRefCount = _InterlockedDecrement(&held->refCount);
            if (newRefCount == 0) {
                delete held;
            }
        }
    }

    T* object;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x14018ead0
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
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

template void BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace f4m_14018ead0

// @f4 0x14018eb50
namespace f4m_14018eb50 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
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
void FUN_14018eb50(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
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
}   // namespace f4m_14018eb50

// @f4 0x14018eca0
namespace f4m_14018eca0 {
// FUN_14018eca0: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_14018eca0(bool releaseBlock);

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

void SlotPool::FUN_14018eca0(bool releaseBlock)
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
}   // namespace f4m_14018eca0

// @f4 0x14018ed30
namespace f4m_14018ed30 {
extern void FUN_14018d460(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_14018ed30(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_14018d460(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x20);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 8) = 0;
}
}   // namespace f4m_14018ed30

// @f4 0x14018ed90
namespace f4m_14018ed90 {
extern "C" void FUN_141b138c0(void* self);

struct Node_14018ed90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct List_14018ed90 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    Node_14018ed90* head;
};

extern "C" void FUN_14018ed90(List_14018ed90* self, Node_14018ed90* node, uint8_t flag)
{
    if (flag) {
        FUN_141b138c0(self);
        self->unk0c += 0xFFFFFFF8;
        return;
    }
    Node_14018ed90* head = self->head;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(node) + 0x68) = 0;
    *reinterpret_cast<Node_14018ed90**>(reinterpret_cast<uint8_t*>(node) + 0x20) = head;
    self->head = node;
}
}   // namespace f4m_14018ed90

// @f4 0x14018edd0
namespace f4m_14018edd0 {
// Does nothing (an empty override or callback).
void FUN_14018edd0()
{
}
}   // namespace f4m_14018edd0

// @f4 0x14018ede0
namespace f4m_14018ede0 {
// Does nothing (an empty override or callback).
void FUN_14018ede0()
{
}
}   // namespace f4m_14018ede0

// @f4 0x14018edf0
namespace f4m_14018edf0 {
struct RefCountedObject
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

struct RefArray_14018edf0
{
    uint64_t unk00;
    RefCountedObject** items;
};

void FUN_14018edf0(RefArray_14018edf0* array, uint32_t startIndex, uint32_t count)
{
    RefCountedObject** slot = &array->items[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = *slot;
        if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
        ++slot;
    }
}
}   // namespace f4m_14018edf0

// @f4 0x14018ee40
namespace f4m_14018ee40 {
// Releases a_count ref-counted pointers of an array, starting at index a_start (deleting each that drops to zero).

class RefCounted30
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	uint64_t unk08;              // 08
	uint64_t unk10;              // 10
	uint64_t unk18;              // 18
	uint64_t unk20;              // 20
	uint64_t unk28;              // 28
	long refCount;               // 30
};

struct PointerArray
{
	void FUN_14018ee40(uint32_t a_start, uint32_t a_count);

	RefCounted30** data;  // 00
};

void PointerArray::FUN_14018ee40(uint32_t a_start, uint32_t a_count)
{
	RefCounted30** entry = data + a_start;
	for (uint32_t i = 0; i < a_count; ++i) {
		RefCounted30* object = entry[i];
		if (object && _InterlockedDecrement(&object->refCount) == 0)
			object->DeleteThis(1);
	}
}
}   // namespace f4m_14018ee40

// @f4 0x14018ef30
namespace f4m_14018ef30 {
struct DispatchView14018ef30 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView14018ef30* view, uint32_t index, uint32_t width);

void FUN_14018ef30(void* self, uint32_t index)
{
    DispatchView14018ef30 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_14018ef30

// @f4 0x14018ef70
namespace f4m_14018ef70 {
struct Anonymous_namespace_QueuedDemote;  // `anonymous_namespace'::QueuedDemote

// BSTArray<`anonymous_namespace'::QueuedDemote, BSTArrayHeapAllocator>
struct Anonymous_namespace_QueuedDemoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_QueuedDemoteArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(`anonymous_namespace'::QueuedDemote) */);
}
}   // namespace f4m_14018ef70

// @f4 0x14018efa0
namespace f4m_14018efa0 {
struct NiPointerQueuedPromoteReferencesTask;  // NiPointer<QueuedPromoteReferencesTask>

// BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator>
struct NiPointerQueuedPromoteReferencesTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerQueuedPromoteReferencesTaskArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<QueuedPromoteReferencesTask>) */);
}
}   // namespace f4m_14018efa0

// @f4 0x14018efd0
namespace f4m_14018efd0 {
// Parallel record table: 32-bit words from the start, 64-bit entries from offset 0x28.
struct ParallelTable
{
    uint32_t words[1];
    uint8_t unk_04[0x24];
    uint64_t entries[1];
};

// Copies a run of words and a run of 64-bit entries between two tables.
void FUN_14018efd0(ParallelTable* dest, uint32_t destIndex, ParallelTable* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0)
    {
        memcpy_s(&dest->words[destIndex], count * sizeof(uint32_t), &source->words[sourceIndex], count * sizeof(uint32_t));
        memcpy_s(&dest->entries[destIndex], count * sizeof(uint64_t), &source->entries[sourceIndex], count * sizeof(uint64_t));
    }
}
}   // namespace f4m_14018efd0
