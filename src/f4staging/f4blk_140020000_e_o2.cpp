// src/f4staging/f4blk_140020000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x14002e050
namespace f4m_14002e050 {
extern void* DAT_1458cec78;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void FUN_14002d910(void* registration);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* FUN_14002e050(EventSinkObject* object, uint32_t flags)
{
    FUN_14002d910(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_1458cec78 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14002e050

// @f4 0x14002e0c0
namespace f4m_14002e0c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b41e60(void* object);

void* FUN_14002e0c0(void* object, unsigned int flags)
{
    FUN_141b41e60(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14002e0c0

// @f4 0x14002e120
namespace f4m_14002e120 {
struct ArrayOwner {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
    uint32_t padding;
    BSSpinLock lock;
};

extern "C" {
void FUN_141b41e60(BSSpinLock* lock);
void FUN_14002e8e0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
}

// src: scalar deleting destructor for the array owner.
ArrayOwner* DestroyArrayOwner(ArrayOwner* self, uint32_t flags)
{
    FUN_141b41e60(&self->lock);
    if (self->allocator.data) {
        FUN_14002e8e0(&self->allocator, 0, self->array.size);
        self->allocator.Deallocate();
        self->array.size = 0;
    }
    FUN_141b10fc0(&self->array);
    FUN_141b11250(&self->allocator);

    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14002e120

// @f4 0x14002e1b0
namespace f4m_14002e1b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_14002b110(void* object);

void* FUN_14002e1b0(void* object, unsigned int flags)
{
    FUN_14002b110(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14002e1b0

// @f4 0x14002e210
#pragma push_macro("IAnimationEventDataForEachFunctor_DESTRUCTOR_DECLARED")
namespace f4m_14002e210 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef IAnimationEventDataForEachFunctor_DESTRUCTOR_DECLARED
#define IAnimationEventDataForEachFunctor_DESTRUCTOR_DECLARED
class IAnimationEventDataForEachFunctor {
public:
    virtual ~IAnimationEventDataForEachFunctor() {}
};
#endif

IAnimationEventDataForEachFunctor* FUN_14002e210(IAnimationEventDataForEachFunctor* object, unsigned int flags)
{
    object->IAnimationEventDataForEachFunctor::~IAnimationEventDataForEachFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14002e210
#pragma pop_macro("IAnimationEventDataForEachFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14002e260
namespace f4m_14002e260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14002d770(void*, int);
void FUN_141b41e60(void*);

void* FUN_14002e260(void* apArg1, int apArg2)
{
    FUN_14002d770((char*)apArg1 + 8, apArg2);
    FUN_141b41e60(apArg1);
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
}   // namespace f4m_14002e260

// @f4 0x14002e2d0
namespace f4m_14002e2d0 {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14002e2d0(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_14002e2d0(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_14002e2d0

// @f4 0x14002e330
namespace f4m_14002e330 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14002e330(BSTEventSinkAnimationDataSetupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataSetupEventPtrArray::FUN_14002e330(BSTEventSinkAnimationDataSetupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataSetupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataSetupEvent**>(data)[index]) BSTEventSinkAnimationDataSetupEvent*(item);
    }
    return index;
}
}   // namespace f4m_14002e330

// @f4 0x14002e390
namespace f4m_14002e390 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14002e390(BSTEventSinkBSTGlobalEvent_KillSDMEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::FUN_14002e390(BSTEventSinkBSTGlobalEvent_KillSDMEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSTGlobalEvent_KillSDMEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSTGlobalEvent_KillSDMEvent**>(data)[index]) BSTEventSinkBSTGlobalEvent_KillSDMEvent*(item);
    }
    return index;
}
}   // namespace f4m_14002e390

// @f4 0x14002e480
namespace f4m_14002e480 {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
}
}   // namespace f4m_14002e480

// @f4 0x14002e4c0
namespace f4m_14002e4c0 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkAnimationDataSetupEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkAnimationDataSetupEvent*));
}
}   // namespace f4m_14002e4c0

// @f4 0x14002e500
namespace f4m_14002e500 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTGlobalEvent_KillSDMEvent*));
}
}   // namespace f4m_14002e500

// @f4 0x14002e540
namespace f4m_14002e540 {
struct ImportantEventData;  // ImportantEventData

// BSTArray<ImportantEventData, BSTArrayHeapAllocator>
struct ImportantEventDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ImportantEventDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(ImportantEventData) */);
}
}   // namespace f4m_14002e540

// @f4 0x14002e580
namespace f4m_14002e580 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t FUN_14002e580(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace f4m_14002e580

// @f4 0x14002e5c0
namespace f4m_14002e5c0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_14002e5c0(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 8); }
}   // namespace f4m_14002e5c0

// @f4 0x14002e5d0
namespace f4m_14002e5d0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::BehaviorGraphSpecificData*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::BehaviorGraphSpecificData*>>
struct BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14002e5d0(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntryAllocator::FUN_14002e5d0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry), 0, false);
}
}   // namespace f4m_14002e5d0

// @f4 0x14002e650
namespace f4m_14002e650 {
// True when the string is missing or empty.
bool BSstrempty(const char* text)
{
    if (text == NULL || *text == 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_14002e650

// @f4 0x14002e660
namespace f4m_14002e660 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void FUN_14002e660(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_14002e660

// @f4 0x14002e690
namespace f4m_14002e690 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkAnimationDataSetupEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14002e690

// @f4 0x14002e6c0
namespace f4m_14002e6c0 {
extern "C" void FUN_14002e8e0(void*, uint32_t, uint32_t);
struct S { void* data; char pad[8]; uint32_t count; };
void FUN_14002e6c0(S* self, bool freeFlag)
{
    if (self->data) {
        FUN_14002e8e0(self, 0, self->count);
        if (freeFlag)
            ((BSTArrayHeapAllocator*)self)->Deallocate();
        self->count = 0;
    }
}
}   // namespace f4m_14002e6c0

// @f4 0x14002e700
namespace f4m_14002e700 {
extern "C" void FUN_141b41e60(void*);
extern "C" void FUN_141b11be0(void*);
struct S { uint32_t flags; char pad[4]; void* data; uint32_t count; };
void FUN_14002e700(S* self, bool freeFlag)
{
    uint32_t sign = self->flags >> 31;
    void** f = (void**)((uint8_t*)self + 8);
    void* data = sign ? (void*)f : *f;
    if (!data)
        return;
    uint32_t n = self->count;
    void* p = sign ? (void*)f : *f;
    if (n) {
        uint64_t cnt = n;
        while (cnt) {
            FUN_141b41e60(p);
            p = (uint8_t*)p + 8;
            --cnt;
        }
    }
    if (freeFlag)
        FUN_141b11be0(self);
    self->count = 0;
}
}   // namespace f4m_14002e700

// @f4 0x14002e780
namespace f4m_14002e780 {
// Reasoned: atomically clears flags 1-3 (0x0c) and notifies (virtual at 0x10).
class FUN_14002e780_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Changed(); // 0x10

    void FUN_14002e780();

    uint32_t      unk08;
    volatile long flags; // 0x0c
};

void FUN_14002e780_Object::FUN_14002e780()
{
    long old;
    do
    {
        old = flags;
    } while (_InterlockedCompareExchange(&flags, old & ~0xe, old) != old);
    Changed();
}
}   // namespace f4m_14002e780

// @f4 0x14002e7b0
namespace f4m_14002e7b0 {
struct ReferenceObject;
struct TaskContext;

struct ReferencePtr
{
    ReferenceObject* object;
};

struct ReferenceTask
{
    ReferencePtr target;
    ReferenceObject* source;
    TaskContext* context;
};

ReferencePtr* FUN_141b41d70(ReferencePtr* destination, const ReferencePtr* source);

void FUN_14002e7b0(ReferenceTask* task, TaskContext* context,
                   const ReferencePtr& target, const ReferencePtr& source)
{
    if (task)
    {
        FUN_141b41d70(&task->target, &target);
        task->source = source.object;
        task->context = context;
    }
}
}   // namespace f4m_14002e7b0

// @f4 0x14002e810
namespace f4m_14002e810 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_14002e810();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_14002e810()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_14002e810

// @f4 0x14002e820
namespace f4m_14002e820 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_14002e820(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14002e820

// @f4 0x14002e9c0
namespace f4m_14002e9c0 {
void FUN_141b41e60(void* element);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void FUN_14002e9c0(ElementArray* object, uint32_t index, uint32_t count)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_141b41e60(current);
        ++current;
    }
}
}   // namespace f4m_14002e9c0

// @f4 0x14002ea20
namespace f4m_14002ea20 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_14002ea20(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_14002ea20

// @f4 0x14002ea80
namespace f4m_14002ea80 {
// Looks a 64-bit key up in a scatter table; when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    bool FUN_14002ea80(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::FUN_14002ea80(const uint64_t& key, uint64_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_14002ea80

// @f4 0x14002eb40
namespace f4m_14002eb40 {
// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::BehaviorGraphSpecificData*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values `anonymous_namespace'::BehaviorGraphSpecificData*: the counts of a hash table.
struct BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* FUN_14002eb40(BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntryKernel::FUN_14002eb40(BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* entries)
{
    BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14002eb40

// @f4 0x14002ec00
namespace f4m_14002ec00 {
extern unsigned char DAT_1458cec30[];
extern void* DAT_1458cec20;
void* FUN_14002b030(void*);

void FUN_14002ec00()
{
    if (DAT_1458cec20 == 0)
    {
        DAT_1458cec20 = FUN_14002b030(DAT_1458cec30);
    }
}
}   // namespace f4m_14002ec00

// @f4 0x14002ec30
namespace f4m_14002ec30 {
extern void* DAT_1458cec20;
extern char DAT_1458cec30;
extern "C" void* FUN_14002b030(void*);
void FUN_14002ec30()
{
    if (!DAT_1458cec20)
        DAT_1458cec20 = FUN_14002b030(&DAT_1458cec30);
}
}   // namespace f4m_14002ec30

// @f4 0x14002ec60
namespace f4m_14002ec60 {
template<unsigned N> class BSTSmallArrayHeapAllocator {};
extern "C" void FUN_141b10d50(void*, void*, uint32_t, uint32_t);
struct S { char pad[0x10]; BSTArrayBase arr; };
void FUN_14002ec60(S* self, uint32_t n)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > f((BSTSmallArrayHeapAllocator<8>*)self);
    FUN_141b10d50(&self->arr, &f, n, 8);
}
}   // namespace f4m_14002ec60

// @f4 0x14002ecc0
namespace f4m_14002ecc0 {
struct I { virtual void fn(uint32_t) {} };
extern I* DAT_1458cec80;
void FUN_14002ecc0()
{
    I* p = DAT_1458cec80;
    if (p) {
        p->fn(0);
        DAT_1458cec80 = nullptr;
    }
}
}   // namespace f4m_14002ecc0

// @f4 0x14002ecf0
namespace f4m_14002ecf0 {
// BSTGlobalEvent::EventSource<AnimationDataSetupEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAnimationDataSetupEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAnimationDataSetupEvent();
};

extern BSTGlobalEvent_EventSourceAnimationDataSetupEvent* g_1458cec78;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceAnimationDataSetupEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAnimationDataSetupEventSingleton::KillSDM()
{
    if (g_1458cec78) {
        g_1458cec78->~BSTGlobalEvent_EventSourceAnimationDataSetupEvent();
        g_1458cec78 = nullptr;
    }
}
}   // namespace f4m_14002ecf0

// @f4 0x14002ed20
namespace f4m_14002ed20 {
// `anonymous_namespace'::BehaviorGraphSpecificDataLookupSingleton: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton {
public:
    virtual ~Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton();
};

extern Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton* g_1458cec20;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::BehaviorGraphSpecificDataLookupSingleton,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_BehaviorGraphSpecificDataLookupSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BehaviorGraphSpecificDataLookupSingletonSingleton::KillSDM()
{
    if (g_1458cec20) {
        g_1458cec20->~Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton();
        g_1458cec20 = nullptr;
    }
}
}   // namespace f4m_14002ed20

// @f4 0x14002ed50
namespace f4m_14002ed50 {
// BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAnimationDataCleanupEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAnimationDataCleanupEvent();
};

extern BSTGlobalEvent_EventSourceAnimationDataCleanupEvent* g_1458cec80;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>>>
struct BSTGlobalEvent_EventSourceAnimationDataCleanupEventSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAnimationDataCleanupEventSingleton::KillSDM()
{
    if (g_1458cec80) {
        g_1458cec80->~BSTGlobalEvent_EventSourceAnimationDataCleanupEvent();
        g_1458cec80 = nullptr;
    }
}
}   // namespace f4m_14002ed50

// @f4 0x14002ed80
namespace f4m_14002ed80 {
// BSTGlobalEvent::EventSource<AnimationDataSetupEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAnimationDataSetupEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAnimationDataSetupEvent();
};

extern BSTGlobalEvent_EventSourceAnimationDataSetupEvent* g_1458cec78;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>>>
struct BSTGlobalEvent_EventSourceAnimationDataSetupEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAnimationDataSetupEventSDMBase::KillSDM()
{
    if (g_1458cec78) {
        g_1458cec78->~BSTGlobalEvent_EventSourceAnimationDataSetupEvent();
        g_1458cec78 = nullptr;
    }
}
}   // namespace f4m_14002ed80

// @f4 0x14002edb0
namespace f4m_14002edb0 {
// `anonymous_namespace'::BehaviorGraphSpecificDataLookupSingleton: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton {
public:
    virtual ~Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton();
};

extern Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton* g_1458cec20;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::BehaviorGraphSpecificDataLookupSingleton,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::BehaviorGraphSpecificDataLookupSingleton>>>
struct Anonymous_namespace_BehaviorGraphSpecificDataLookupSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BehaviorGraphSpecificDataLookupSingletonSDMBase::KillSDM()
{
    if (g_1458cec20) {
        g_1458cec20->~Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton();
        g_1458cec20 = nullptr;
    }
}
}   // namespace f4m_14002edb0

// @f4 0x14002ede0
namespace f4m_14002ede0 {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAnimationDataCleanupEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
}
}   // namespace f4m_14002ede0

// @f4 0x14002ee10
namespace f4m_14002ee10 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAnimationDataSetupEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkAnimationDataSetupEvent*));
}
}   // namespace f4m_14002ee10

// @f4 0x14002ee40
namespace f4m_14002ee40 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTGlobalEvent_KillSDMEvent*));
}
}   // namespace f4m_14002ee40

// @f4 0x14002ee70
namespace f4m_14002ee70 {
// Does nothing (an empty override or callback).
void FUN_14002ee70()
{
}
}   // namespace f4m_14002ee70

// @f4 0x14002ee80
namespace f4m_14002ee80 {
struct GlobalService
{
    virtual void unknown000(bool releaseMemory) = 0;
};

extern GlobalService* DAT_1458cec80;

void FUN_14002fe80(void* source, void* destination);

int FUN_14002ee80(void* destination, void* flags, void* source)
{
    FUN_14002fe80(source, destination);
    GlobalService* service = DAT_1458cec80;
    if (service != NULL)
    {
        service->unknown000(false);
        DAT_1458cec80 = NULL;
    }
    return 0;
}
}   // namespace f4m_14002ee80

// @f4 0x14002eec0
namespace f4m_14002eec0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct AnimationDataSetupEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_14002fe80(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<AnimationDataSetupEvent >* g_1458cec78;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<AnimationDataSetupEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_1458cec78) {
        g_1458cec78->~EventSource();
        g_1458cec78 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_14002eec0
