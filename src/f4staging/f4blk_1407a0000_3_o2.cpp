// src/f4staging/f4blk_1407a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x1407a31c0
namespace f4m_1407a31c0 {
struct PathBuilderFlight_ActionInfo;  // PathBuilderFlight::ActionInfo
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>
struct PathBuilderFlight_ActionInfoArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1407a31c0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void PathBuilderFlight_ActionInfoArrayScrap::FUN_1407a31c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1407a31c0

// @f4 0x1407a31f0
namespace f4m_1407a31f0 {
extern "C" void FUN_1407a3ec0(void* self);
extern "C" void FUN_141b0f450(void* lock, void* owner);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void FUN_141b14580(void* heap, void* ptr);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void FUN_1407a31f0(void* self)
{
    FUN_1407a3ec0(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = FUN_141b0e470(&DAT_1438cc980);
        FUN_141b14580(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace f4m_1407a31f0

// @f4 0x1407a3250
namespace f4m_1407a3250 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1407a3250();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1407a3250()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1407a3250

// @f4 0x1407a3280
namespace f4m_1407a3280 {
extern "C" void FUN_1407a3ec0(void* self);
extern "C" void FUN_141b0f450(void* lock, void* owner);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void FUN_141b14580(void* heap, void* ptr);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void FUN_1407a3280(void* self)
{
    FUN_1407a3ec0(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = FUN_141b0e470(&DAT_1438cc980);
        FUN_141b14580(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace f4m_1407a3280

// @f4 0x1407a3340
namespace f4m_1407a3340 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct HandleList {
    void FUN_1407a3340();

    void Clear() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Destroys the list.
void HandleList::FUN_1407a3340() {
    Clear();
    Clear();
    FUN_141b10fc0(&base);
    FUN_141b11250(&allocator);
}
}   // namespace f4m_1407a3340

// @f4 0x1407a3430
namespace f4m_1407a3430 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407a3430(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_1407a3430

// @f4 0x1407a3480
namespace f4m_1407a3480 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407a3480(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_1407a3480

// @f4 0x1407a34d0
namespace f4m_1407a34d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407a34d0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_1407a34d0

// @f4 0x1407a3520
namespace f4m_1407a3520 {
struct MemoryManager;
struct PathBuilderFactoryVTable;

struct FlyLandPathBuilderFactory
{
    const PathBuilderFactoryVTable* vtable;

    FlyLandPathBuilderFactory* FUN_1407a3520(uint32_t deletionFlags);
};

extern const PathBuilderFactoryVTable DAT_142c69d00;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

FlyLandPathBuilderFactory* FlyLandPathBuilderFactory::FUN_1407a3520(uint32_t deletionFlags)
{
    vtable = &DAT_142c69d00;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1407a3520

// @f4 0x1407a3570
namespace f4m_1407a3570 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407a3570(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_1407a3570

// @f4 0x1407a35c0
namespace f4m_1407a35c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407a35c0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_1407a35c0

// @f4 0x1407a3610
namespace f4m_1407a3610 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);
void FUN_1424cae30(void*);

// BSPathingNode scalar deleting destructor  // src: PDB 1.10.155
void* FUN_1407a3610(void* self, unsigned int flags)
{
    FUN_1424cae30(self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((__int64)DAT_1438cc980, (__int64)&DAT_1438cce00);
        FUN_141b0f2e0((__int64)DAT_1438cc980, (__int64)self, 0);
    }
    return self;
}
}   // namespace f4m_1407a3610

// @f4 0x1407a3680
namespace f4m_1407a3680 {
// The same machine code as BSTArray<uint,BSScrapArrayAllocator>::Add(uint&&) (0x140126580); the declarations below are named after that copy's types.

class ScrapHeap;

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t FUN_1407a3680(uint32_t&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t UintArrayScrap::FUN_1407a3680(uint32_t&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint32_t));
    new (&static_cast<uint32_t*>(data)[index]) uint32_t(static_cast<uint32_t&&>(item));
    return index;
}
}   // namespace f4m_1407a3680

// @f4 0x1407a36e0
namespace f4m_1407a36e0 {
extern "C" void* DAT_142c49db8;
extern "C" void FUN_1407a2450(void* self, uint32_t index, uint32_t count, void* item);

struct BSScrapArrayAllocator {
    uint8_t unk00[0x10];
    uint32_t size;
    uint32_t pad14;
    BSTArrayBase array;
};

extern "C" uint32_t FUN_1407a36e0(BSScrapArrayAllocator* self, void* item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    *(void**)&functor = &DAT_142c49db8;
    uint32_t index = self->array.AddUninitialized(functor, self->size, 0x30);
    if (index != 0xFFFFFFFFU) {
        FUN_1407a2450(self, index, 1, item);
    }
    return index;
}
}   // namespace f4m_1407a36e0

// @f4 0x1407a3780
namespace f4m_1407a3780 {
extern "C" bool FUN_1407a4050(void* self);
extern "C" void* FUN_1407a40c0(void* self, void* value);

// One node of the circular doubly linked list.  src: reasoned name
struct LinkNode
{
    LinkNode* m_pNext;       // 0x00
    LinkNode* m_pPrev;       // 0x08
};

// An entry of the list.  src: reasoned name
struct LinkEntry
{
    LinkNode m_kNode;        // 0x00
};

// The list head holder.  src: reasoned name
struct LinkList
{
    LinkNode* m_pHead;       // 0x00
};

// src: reasoned name — appends the new entry before the head.
bool FUN_1407a3780(LinkList* self, LinkEntry* value)
{
    if (self->m_pHead || FUN_1407a4050(self))
    {
        LinkNode* node = (LinkNode*)FUN_1407a40c0(self, value);
        if (node)
        {
            node->m_pNext = self->m_pHead;
            node->m_pPrev = self->m_pHead->m_pPrev;
            self->m_pHead->m_pPrev->m_pNext = node;
            self->m_pHead->m_pPrev = node;
            return true;
        }
    }

    return false;
}
}   // namespace f4m_1407a3780

// @f4 0x1407a37f0
namespace f4m_1407a37f0 {
class ScrapHeap;

// BSTArray<float, BSScrapArrayAllocator>
struct FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(float) */);
}
}   // namespace f4m_1407a37f0

// @f4 0x1407a3830
namespace f4m_1407a3830 {
struct PathBuilderFlight_ActionInfo;  // PathBuilderFlight::ActionInfo
class ScrapHeap;

// BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>
struct PathBuilderFlight_ActionInfoArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PathBuilderFlight_ActionInfoArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(PathBuilderFlight::ActionInfo) */);
}
}   // namespace f4m_1407a3830

// @f4 0x1407a3870
namespace f4m_1407a3870 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1407a3870()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, 72, 8);
}
}   // namespace f4m_1407a3870

// @f4 0x1407a3e20
namespace f4m_1407a3e20 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1407a3e20(bool enable);
};

void NiCamera::FUN_1407a3e20(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1407a3e20

// @f4 0x1407a3e50
namespace f4m_1407a3e50 {
extern "C" void FUN_1424cae30(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_1407a3e50(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_1424cae30(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1407a3e50

// @f4 0x1407a3ec0
namespace f4m_1407a3ec0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0e470(uint64_t);
void FUN_141b14580(uint64_t, uint64_t);

void FUN_1407a3ec0(int64_t *argument1)

{
  int64_t *value1;
  uint64_t value2;
  int64_t *value3;
  
  value1 = (int64_t *)*argument1;
  if (value1 != (int64_t *)0x0) {
    value3 = (int64_t *)*value1;
    if (value3 != value1) {
      do {
        value1 = (int64_t *)*value3;
        if (DAT_1438cce00 != 2) {
          FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
        }
        value2 = FUN_141b0e470((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)));
        FUN_141b14580((uint64_t)(value2),(uint64_t)(value3));
        value3 = value1;
      } while (value1 != (int64_t *)*argument1);
    }
    *(int64_t *)(*argument1 + 8) = *argument1;
    *(int64_t *)*argument1 = *argument1;
  }
  return;
}
}   // namespace f4m_1407a3ec0

// @f4 0x1407a3f40
namespace f4m_1407a3f40 {
struct Element_1407a3f40 {
    uint8_t unk00[0x48];
};

struct Owner_1407a3f40 {
    uint8_t unk00[0x88];
    uint64_t unk88;
    BSTArrayHeapAllocator allocator;
    uint32_t count;
};

void FUN_1424cae30(Element_1407a3f40* element);
void FUN_141b111f0(BSTArrayHeapAllocator* allocator);

void FUN_1407a3f40(Owner_1407a3f40* owner)
{
    Element_1407a3f40* data = (Element_1407a3f40*)owner->allocator.data;
    if (data != 0)
    {
        uint32_t count = owner->count;
        for (uint32_t i = 0; i < count; i++)
            FUN_1424cae30(&data[i]);
        FUN_141b111f0(&owner->allocator);
        owner->count = 0;
    }
    owner->unk88 = 0xffffffffffffffff;
}
}   // namespace f4m_1407a3f40
