// src/f4staging/f4blk_1405f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x1405f1010
namespace f4m_1405f1010 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cbb948[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESQuest; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESQuest(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cbb948;
    FUN_140151c30(80);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405f1010

// @f4 0x1405f1080
namespace f4m_1405f1080 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_1405f1080 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_1405f1080() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_1405f1080
{
public:
    void* FUN_1405f1080(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    void* unknown00;                    // 0x00
    BSTArray_1405f1080<void*> items;    // 0x08
};

void* Holder_1405f1080::FUN_1405f1080(uint32_t flags)
{
    this->Holder_1405f1080::~Holder_1405f1080();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1405f1080

// @f4 0x1405f1110
namespace f4m_1405f1110 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140574810(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405f1110(void* object, uint32_t flags)
{
    FUN_140574810(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405f1110

// @f4 0x1405f1170
namespace f4m_1405f1170 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140577380(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405f1170(void* object, uint32_t flags)
{
    FUN_140577380(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405f1170

// @f4 0x1405f11d0
namespace f4m_1405f11d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c51f90;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1405f11d0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c51f90;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1405f11d0

// @f4 0x1405f1220
namespace f4m_1405f1220 {
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: reasoned name (scalar deleting destructor of a pooled object with an empty destructor)
void* PooledObject1405f1220_DeletingDestructor(void* object, unsigned int flags)
{
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405f1220

// @f4 0x1405f1270
namespace f4m_1405f1270 {
void FUN_1405eea10(void* subobject);
void FUN_14018b680(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI QueuedPromoteQuestTask; REASONED; destroys the object and conditionally releases its storage.
void* DeleteQueuedPromoteQuestTask(void* object, uint32_t flags) {
    FUN_1405eea10(static_cast<unsigned char*>(object) + 0x80);
    FUN_14018b680(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405f1270

// @f4 0x1405f12e0
namespace f4m_1405f12e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1405ef5c0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405f12e0(void* object, uint32_t flags)
{
    FUN_1405ef5c0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405f12e0

// @f4 0x1405f1340
namespace f4m_1405f1340 {
// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class TESQuest
{
public:
    void* FUN_1405f1340(uint32_t flags);
};

void FUN_1405d4500(TESQuest* object); // the destructor proper

// The deleting destructor (vtable slot 0), written out by hand.
void* TESQuest::FUN_1405f1340(uint32_t flags)
{
    FUN_1405d4500(this);
    if (flags & 1)
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    return this;
}
}   // namespace f4m_1405f1340

// @f4 0x1405f13a0
namespace f4m_1405f13a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1405f8e40(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405f13a0(void* object, uint32_t flags)
{
    FUN_1405f8e40(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405f13a0

// @f4 0x1405f1410
namespace f4m_1405f1410 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1405f1410(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1405f1410

// @f4 0x1405f1470
namespace f4m_1405f1470 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1405f1470(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1405f1470

// @f4 0x1405f14d0
namespace f4m_1405f14d0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1405f14d0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1405f14d0

// @f4 0x1405f1530
namespace f4m_1405f1530 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1405f1530(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1405f1530

// @f4 0x1405f1590
namespace f4m_1405f1590 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1405f1590(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1405f1590

// @f4 0x1405f15f0
namespace f4m_1405f15f0 {
// BGSQuestInstanceText  // src: PDB 1.10.155
struct BGSQuestInstanceText;

// BSTArray<BGSQuestInstanceText *,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct QuestTextArray
{
    BGSQuestInstanceText** pBuffer; // +0x00
    uint32_t iAllocSize;            // +0x08
    uint32_t pad;                   // +0x0c
    BSTArrayBase base;              // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    QuestTextArray* owner;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t FUN_141b10d80(BSTArrayBase* base, HeapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<BGSQuestInstanceText *,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t FUN_1405f15f0(QuestTextArray* array, BGSQuestInstanceText** value)
{
    HeapAllocatorFunctor functor;
    functor.vftable = (const void*)DAT_142c4a948;
    functor.owner = array;
    uint32_t index = FUN_141b10d80(&array->base, &functor, array->iAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        BGSQuestInstanceText** dest = &array->pBuffer[index];
        if (dest != nullptr)
            *dest = *value;
    }
    return index;
}
}   // namespace f4m_1405f15f0

// @f4 0x1405f1650
namespace f4m_1405f1650 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1405f1650(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1405f1650

// @f4 0x1405f16b0
namespace f4m_1405f16b0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_1405f16b0(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_1405f16b0

// @f4 0x1405f1710
namespace f4m_1405f1710 {
// A scrap-heap array of pointers, laid out as the engine's dynamic array.
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t FUN_1405f1710(void* const& item);
};

// Appends the item and returns its index, or -1 when the array could not grow.
uint32_t ScrapPointerArray::FUN_1405f1710(void* const& item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xFFFFFFFF) {
        new (&static_cast<void**>(data)[index]) void*(item);
    }
    return index;
}
}   // namespace f4m_1405f1710

// @f4 0x1405f1770
namespace f4m_1405f1770 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1405f1770(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1405f1770

// @f4 0x1405f17d0
namespace f4m_1405f17d0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1405f17d0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1405f17d0

// @f4 0x1405f1830
namespace f4m_1405f1830 {
extern uint8_t DAT_142c496c8;
extern uint8_t DAT_142c4a948;
uint8_t FUN_140362210(uint8_t *, uint8_t *);
uint32_t FUN_141b10d80(uint8_t *, uint8_t *, uint32_t, uint32_t);

uint32_t FUN_1405f1830(uint8_t *self, uint8_t *a1)
{
    uint32_t v1;
    uint64_t *v2;
    struct { uint8_t **f0; uint8_t *f1; } m_s18;

    m_s18.f0 = (uint8_t **)(&DAT_142c4a948);
    m_s18.f1 = self;
    v1 = FUN_141b10d80((uint8_t *)(self + 0x10),(uint8_t *)&m_s18.f0, *(uint32_t *)(self + 8),0x20);
    m_s18.f0 = (uint8_t **)(&DAT_142c496c8);
    if ((v1 != 0xffffffff) && (v2 = (uint64_t *)((uint64_t)v1 * 0x20 + *(int64_t *)self), v2 != (uint64_t *)0x0)) {
        *v2 = *(uint64_t *)a1;
        FUN_140362210((uint8_t *)(v2 + 1),(uint8_t *)(a1 + 8));
    }
    return v1;
}
}   // namespace f4m_1405f1830

// @f4 0x1405f18c0
namespace f4m_1405f18c0 {
// `anonymous_namespace'::UNLOADED_NPC_DATA
struct Anonymous_namespace_UNLOADED_NPC_DATA {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
    uint64_t value3;
};

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const Anonymous_namespace_UNLOADED_NPC_DATA& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t Anonymous_namespace_UNLOADED_NPC_DATAArray::Add(const Anonymous_namespace_UNLOADED_NPC_DATA& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_UNLOADED_NPC_DATA));
    if (index != (uint32_t)-1) {
        new (&static_cast<Anonymous_namespace_UNLOADED_NPC_DATA*>(data)[index]) Anonymous_namespace_UNLOADED_NPC_DATA(item);
    }
    return index;
}
}   // namespace f4m_1405f18c0

// @f4 0x1405f1940
namespace f4m_1405f1940 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray1405f1940 {
    BSTSmallArrayHeapAllocator<4> allocator;  // 00
    BSTArrayBase base;                        // 10

    uint32_t FUN_1405f1940(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray1405f1940::FUN_1405f1940(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace f4m_1405f1940

// @f4 0x1405f19c0
namespace f4m_1405f19c0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_1405f7040(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_1405f19c0(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_1405f7040(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1405f19c0

// @f4 0x1405f19f0
namespace f4m_1405f19f0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_1405f70d0(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_1405f19f0(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_1405f70d0(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1405f19f0

// @f4 0x1405f1a20
namespace f4m_1405f1a20 {
struct Object;

struct Object
{
	char pad00[0xb8];
	unsigned __int64 ub8;
	char padc0[0x1f0];
	unsigned int u2b0;
};

void FUN_1405f1940(unsigned __int64, unsigned __int64);

void FUN_1405f1a20(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	FUN_1405f1940(apThis->ub8 + (((unsigned __int64)((unsigned int)auiArg1) * 3) * 8), auiArg2);
	++apThis->u2b0;
}
}   // namespace f4m_1405f1a20

// @f4 0x1405f1a60
namespace f4m_1405f1a60 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_1405f1a60(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1405f1a60

// @f4 0x1405f1ca0
namespace f4m_1405f1ca0 {
struct ListItem;
struct NodeFactoryContext;
struct MemoryManager;

struct ListNode
{
    ListItem* item;
    ListNode* next;

    explicit ListNode(ListItem* const& value) : item(value), next(0)
    {
    }
};

typedef ListNode* (*CreateNode)(ListItem* item, NodeFactoryContext* context);

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void FUN_1405f1ca0(ListNode* node, ListItem* const& value, CreateNode create,
                   NodeFactoryContext* context)
{
    ListItem* item = value;
    if (item)
    {
        while (node->next)
            node = node->next;

        if (node->item)
        {
            if (create)
            {
                node->next = create(item, context);
            }
            else
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ListNode), 0, false);
                node->next = memory ? new (memory) ListNode(value) : 0;
            }
        }
        else
        {
            node->item = item;
        }
    }
}
}   // namespace f4m_1405f1ca0

// @f4 0x1405f1d70
namespace f4m_1405f1d70 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_1405f1d70(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_1405f1d70

// @f4 0x1405f1db0
namespace f4m_1405f1db0 {
struct BSTEventSinkQuestStatus_Event;  // BSTEventSink<QuestStatus::Event>

// BSTArray<BSTEventSink<QuestStatus::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuestStatus_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkQuestStatus_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkQuestStatus_Event*));
}
}   // namespace f4m_1405f1db0

// @f4 0x1405f1df0
namespace f4m_1405f1df0 {
struct BSTEventSinkTESQuestEvent_Event;  // BSTEventSink<TESQuestEvent::Event>

// BSTArray<BSTEventSink<TESQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESQuestEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESQuestEvent_Event*));
}
}   // namespace f4m_1405f1df0

// @f4 0x1405f1e30
namespace f4m_1405f1e30 {
struct BGSBaseAlias;  // BGSBaseAlias

// BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>
struct BGSBaseAliasPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSBaseAliasPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSBaseAlias*));
}
}   // namespace f4m_1405f1e30

// @f4 0x1405f1e70
namespace f4m_1405f1e70 {
struct BGSQuestInstanceText;  // BGSQuestInstanceText

// BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator>
struct BGSQuestInstanceTextPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSQuestInstanceTextPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSQuestInstanceText*));
}
}   // namespace f4m_1405f1e70

// @f4 0x1405f1eb0
namespace f4m_1405f1eb0 {
struct BGSScene;  // BGSScene

// BSTArray<BGSScene*, BSTArrayHeapAllocator>
struct BGSScenePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSScenePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSScene*));
}
}   // namespace f4m_1405f1eb0

// @f4 0x1405f1ef0
namespace f4m_1405f1ef0 {
struct TESGlobal;  // TESGlobal

// BSTArray<TESGlobal*, BSTArrayHeapAllocator>
struct TESGlobalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESGlobalPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESGlobal*));
}
}   // namespace f4m_1405f1ef0

// @f4 0x1405f1f30
namespace f4m_1405f1f30 {
struct TESQuest;  // TESQuest
class ScrapHeap;

// BSTArray<TESQuest*, BSScrapArrayAllocator>
struct TESQuestPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuest*));
}
}   // namespace f4m_1405f1f30

// @f4 0x1405f1f70
namespace f4m_1405f1f70 {
struct TESQuestStage;  // TESQuestStage

// BSTArray<TESQuestStage*, BSTArrayHeapAllocator>
struct TESQuestStagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestStagePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuestStage*));
}
}   // namespace f4m_1405f1f70

// @f4 0x1405f1fb0
namespace f4m_1405f1fb0 {
struct TESTopic;  // TESTopic

// BSTArray<TESTopic*, BSTArrayHeapAllocator>
struct TESTopicPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESTopicPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESTopic*));
}
}   // namespace f4m_1405f1fb0

// @f4 0x1405f1ff0
namespace f4m_1405f1ff0 {
struct TESCondition;  // TESCondition
class ScrapHeap;

// BSTArray<TESCondition*, BSScrapArrayAllocator>
struct TESConditionPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESConditionPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESCondition*));
}
}   // namespace f4m_1405f1ff0
